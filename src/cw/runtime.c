#include "common.h"
extern "C" {
int dpcmp(double a, double b);
typedef void (*VoidFunc)(void);
typedef struct GlobalDestructorEntry {
    struct GlobalDestructorEntry* next;
    void (*destructor)(void* object, int flags);
    void* object;
} GlobalDestructorEntry;
extern GlobalDestructorEntry* D_0046EB00;
extern char D_004253F8[];
extern char D_0046E620[];
extern VoidFunc D_0045BBD0[];
extern VoidFunc D_0045BC20[];
void func_00100A40(void);
void func_00100AC0(VoidFunc* begin, VoidFunc* end, void* begin2, void* end2);
}

INCLUDE_ASM("asm/nonmatchings/cw/runtime", _d_utod);

extern "C" int _dpfne(double a, double b) { return dpcmp(a, b) != 0; }

extern "C" int _dpflt(double a, double b) { return dpcmp(a, b) < 0; }

extern "C" int _dpfle(double a, double b) { return dpcmp(a, b) <= 0; }

extern "C" int _dpfgt(double a, double b) { return dpcmp(a, b) > 0; }

extern "C" int func_001000E0(double a, double b) { return dpcmp(a, b) >= 0; }

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100110);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100200);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100270);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001003A0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", __dl__FPv);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100530);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100580);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100590);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001005F0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100650);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100660);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100720);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100990);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001009C0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001009F0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100A20);

extern "C" void func_00100A40(void) {
    GlobalDestructorEntry* entry;
    while ((entry = D_0046EB00) != 0) {
        D_0046EB00 = entry->next;
        entry->destructor(entry->object, -1);
    }
}

extern "C" void* func_00100A90(void* object, void (*destructor)(void*, int), GlobalDestructorEntry* entry) {
    entry->next = D_0046EB00;
    entry->destructor = destructor;
    entry->object = object;
    D_0046EB00 = entry;
    return object;
}

extern "C" void func_00100AC0(VoidFunc* begin, VoidFunc* end, void* begin2, void* end2) {
    VoidFunc* p;
    for (p = begin; p < end; p++) {
        (*p)();
    }
}

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100B20);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100BC0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100C60);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100CA0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100E30);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001011A0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00101370);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001013D0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001015A0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00101E20);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102140);

extern "C" const char* func_00102300(void) { return D_004253F8; }

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102310);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102380);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102400);

extern "C" int func_00102450(char* info) {
    *(char**)(info + 0xC) = D_0046E620;
    *(char**)(info + 0x10) = D_0046E620;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102470);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102520);

extern "C" void func_00102790(void) { func_00100A40(); }

extern "C" void func_001027A0(void) { func_00100AC0(D_0045BBD0, D_0045BC20, D_0046E620, D_0046E620); }

