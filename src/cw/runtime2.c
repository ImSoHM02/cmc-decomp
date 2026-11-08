#include "common.h"
// CodeWarrior runtime, second file (0x102790-0x1027D0): compiled with exceptions off, since both
// functions end in a tail jump (docs/units.md, cw/runtime row).
extern "C" {
typedef void (*VoidFunc)(void);
extern char D_0046E620[];
extern VoidFunc D_0045BBD0[];
extern VoidFunc D_0045BC20[];
void func_00100A40(void);
void func_00100AC0(VoidFunc* begin, VoidFunc* end, void* begin2, void* end2);
}

extern "C" void func_00102790(void) { func_00100A40(); }

extern "C" void func_001027A0(void) { func_00100AC0(D_0045BBD0, D_0045BC20, D_0046E620, D_0046E620); }
