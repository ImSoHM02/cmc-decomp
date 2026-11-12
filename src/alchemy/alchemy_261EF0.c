#include "common.h"
#include "alchemy/ps2layer.h"

extern char D_0043B890[];
extern char D_0043B8B0[];
extern char D_0043B8D0[];
extern volatile int D_0047EC40;
extern volatile int D_0047EC48;
extern volatile int D_0047EC50;
extern "C" int printf(const char* format, ...);
extern "C" void abort(void);
extern "C" void exit(int status);
extern "C" void func_00260EF0(int ticks);
extern "C" void func_00261FD0();

struct Ps2ThreadParam { int status; void* entry; void* stack; int stackSize; void* gpReg; int initPriority; int currentPriority; unsigned int attr; unsigned int option; int waitType; int waitId; int wakeupCount; };
extern Ps2ThreadParam D_003FCC50;
extern int D_003FCC38;
extern "C" int GetThreadId(void);
extern "C" int ChangeThreadPriority(int id, int prio);
extern "C" int CreateThread(Ps2ThreadParam* p);
extern "C" int StartThread(int id, void* arg);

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

extern "C" void func_00261F30(void)
{
    Ps2ThreadParam param = D_003FCC50;
    int id = GetThreadId();
    int old = ChangeThreadPriority(id, 2);
    if (old > 2) {
        ChangeThreadPriority(id, old);
    }
    D_003FCC38 = CreateThread(&param);
    StartThread(D_003FCC38, 0);
}

#ifdef NON_MATCHING
extern char D_0043B800[];
extern char D_0043B820[];
extern char D_0043B840[];
extern char D_0043B860[];
extern char D_0043B878[];
extern char D_0043B888[];
extern char D_0043B020[];
extern int D_0047CEB0[];
extern int D_0047CFE8;
extern int D_0047CFEC;
extern int D_0047CFF0;
extern char* D_003FCC80[];
extern "C" char* func_002417C0(int i);
extern "C" int func_00241820(int i);

extern "C" void func_00261FD0()
{
    int handle = 0;
    int i;
    int j;
    int k;
    int t;
    char* name;

    printf(D_0043B800, D_0047CFE8);
    for (i = 0; i < D_0047CFE8; i++, handle++) {
        name = func_002417C0(D_0047CEB0[handle]);
        printf(D_0043B820, handle, D_0047CEB0[handle], name, func_00241820(D_0047CEB0[handle]));
    }
    printf(D_0043B840, D_0047CFEC);
    for (j = 0; j < D_0047CFEC; j++, handle++) {
        printf(D_0043B820, handle, D_0047CEB0[handle], func_002417C0(D_0047CEB0[handle]), func_00241820(D_0047CEB0[handle]));
    }
    printf(D_0043B860, D_0047CFF0);
    for (k = 0; k < D_0047CFF0; k++, handle++) {
        printf(D_0043B820, handle, D_0047CEB0[handle], func_002417C0(D_0047CEB0[handle]), func_00241820(D_0047CEB0[handle]));
    }
    printf(D_0043B878);
    t = 0;
    do {
        if (D_0047EC48 & (1 << t)) {
            printf(D_0043B888, D_003FCC80[t]);
        }
        t++;
    } while (t < 10);
    printf(D_0043B020);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_261EF0", func_00261FD0);
#endif

extern "C" void func_002621D0(void)
{
    printf(D_0043B890);
    for (;;) {
        func_00260EF0(4);
        if (D_003FCC40) {
            continue;
        }
        if (D_0047EC48) {
            printf(D_0043B8B0, D_0047EC48);
            func_00261FD0();
            abort();
        }
        D_0047EC48 = D_0047EC40;
        if (++D_0047EC50 >= 60) {
            printf(D_0043B8D0);
            abort();
            exit(1);
        }
    }
}
