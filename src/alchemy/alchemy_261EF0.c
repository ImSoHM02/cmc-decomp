#include "common.h"

extern float D_0047DC20;
extern int D_0047DC28;

extern "C" void func_00261EF0(float value)
{
    D_0047DC20 = value;
}

extern "C" float func_00261F00()
{
    return D_0047DC20;
}

extern "C" void func_00261F10(int value)
{
    D_0047DC28 = value;
}

extern "C" int func_00261F20()
{
    return D_0047DC28;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_261EF0", func_00261F30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_261EF0", func_00261FD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_261EF0", func_002621D0);
