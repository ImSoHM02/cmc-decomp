#include "common.h"

extern s64 D_0047A688;
extern s64 D_0047A690;
extern s64 D_0047A680[];
extern int D_0047A6D0;
extern int D_0047A960[];
extern int D_0047A948;
extern int D_0047A950;
extern int D_0047A9A0;
extern int D_0047A8C0;
extern int D_003F94D8;
extern int D_003F8E68;
extern int D_0047A9D0;
extern int D_0047A9E0;
extern int* D_0047C420;
extern s64 D_0047C4D8;
extern s64 D_0047C4E8;
extern int D_0047C590;
extern "C" int iSignalSema(int sema);
extern "C" void func_0024D4D0(int count, int* values);
extern "C" void func_0024D6B0();

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246400);

extern "C" int func_00246460(s64 value)
{
    return D_0047A688 >= value;
}

extern "C" int func_00246480(s64 value)
{
    return D_0047A690 >= value;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002464A0);

extern "C" int func_002464F0(int i, s64 value)
{
    return value == D_0047A680[i];
}

extern "C" void func_00246510()
{
    iSignalSema(D_0047A6D0);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246520);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246550);

extern "C" int func_002466C0(int i, s64 value)
{
    return D_0047A680[i] >= value;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002466E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002468E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246C40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246ED0);

extern "C" void func_00246FF0(int i, int value)
{
    D_0047A960[i] = value;
}

extern "C" void func_00247010(int a, int b, int c, int d)
{
    D_0047A948 = a;
    D_0047A950 = b;
    D_0047A960[0] = d;
    D_0047A9A0 = c;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00247040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002473E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00247790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00247B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00247F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002482E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00248680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00248CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002490C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002494B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00249860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00249C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A0A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A0E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A720);

extern "C" int* func_0024C1E0(int* dst, int* src)
{
    *dst = *src;
    return dst;
}

extern "C" int* func_0024C1F0(int* dst, int* src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    return dst;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024C220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024CC30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024CF30);

extern "C" void func_0024D010()
{
}

extern "C" void func_0024D020(int value)
{
    D_0047A8C0 = value;
    D_003F94D8 |= 0x11;
}

extern "C" int func_0024D040()
{
    return D_0047A8C0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D050);

extern "C" void func_0024D150(int mode)
{
    D_003F8E68 = mode;
    D_003F94D8 |= 0x19;
}

extern "C" void func_0024D170()
{
    D_0047A9D0 = 0;
    D_0047C420 = &D_0047A9E0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D1D0);

extern "C" int func_0024D220(s64 value)
{
    return D_0047C4D8 >= value;
}

extern "C" void func_0024D240(s64* p)
{
    if (D_0047C4D8 < p[1]) {
        D_0047C4D8 = p[1];
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D270);

extern "C" void func_0024D400(int value)
{
    func_0024D4D0(1, &value);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D6B0);

extern "C" void func_0024D8B0()
{
    if (D_0047C4E8 != 0) {
        func_0024D6B0();
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D8E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024DA70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024DB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024DD50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024DE90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E190);

extern "C" int func_0024E430()
{
    return D_0047C590;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E6D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E7F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024EF10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002509B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00250B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00250B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00250E00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00251050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002515F0);
