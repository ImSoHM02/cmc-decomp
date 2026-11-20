/* The PS2 layer's last unit (handbook 2.10): two cached values the vertex packet writers of
   alchemy_246400 compare against before they send a state again, and the watchdog thread that
   aborts the game when a DMA transfer or the packet flushes hang, with the dump it prints. */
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
extern "C" void ig_ps2_sleep_msec(int ticks);
extern "C" void ig_ps2_watchdog_dump();

struct Ps2ThreadParam { int status; void* entry; void* stack; int stackSize; void* gpReg; int initPriority; int currentPriority; unsigned int attr; unsigned int option; int waitType; int waitId; int wakeupCount; };
extern Ps2ThreadParam D_003FCC50;
extern int D_003FCC38;
extern "C" int GetThreadId(void);
extern "C" int ChangeThreadPriority(int id, int prio);
extern "C" int CreateThread(Ps2ThreadParam* p);
extern "C" int StartThread(int id, void* arg);

extern float D_0047DC20;
extern int D_0047DC28;

/* Stores the float that 0x24A260 last wrote into a vertex packet (D_0047DC20); 0x261BB0 also
   sets it when it rebuilds the packet templates. */
extern "C" void func_00261EF0(float value)
{
    D_0047DC20 = value;
}

/* Returns that cached float, so 0x24A260 can skip writing the same value again. */
extern "C" float func_00261F00()
{
    return D_0047DC20;
}

/* Stores the flag (0 or 1) that the vertex packet writers 0x24A340 and 0x24C220 last put in
   their UNPACK headers (D_0047DC28); 0x261BB0 sets it too. */
extern "C" void func_00261F10(int value)
{
    D_0047DC28 = value;
}

/* Returns that cached flag; 0x24A720 tests it before it writes the header again. */
extern "C" int func_00261F20()
{
    return D_0047DC28;
}

/* Starts the watchdog thread (entry 0x2621D0, from the thread parameter block at D_003FCC50)
   and keeps its id in D_003FCC38. The calling thread runs at priority 2 while it creates it and
   gets its old priority back when that was a larger number. Called by setDisplayMode (0x242060). */
extern "C" void ig_ps2_watchdog_start(void)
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
extern "C" char* ig_ps2_microcode_get_name(int i);
extern "C" int ig_ps2_microcode_is_loaded(int i);

/* The watchdog's dump before it aborts: prints the three function tables (counts
   D_0047CFE8/EC/F0, microcode block numbers in D_0047CEB0), each block with its name (0x2417C0)
   and loaded flag (0x241820), then the names (D_003FCC80) of the bits 0-9 still set in
   D_0047EC48. */
extern "C" void ig_ps2_watchdog_dump()
{
    int handle = 0;
    int i;
    int j;
    int k;
    int t;
    char* name;

    printf(D_0043B800, D_0047CFE8);
    for (i = 0; i < D_0047CFE8; i++, handle++) {
        name = ig_ps2_microcode_get_name(D_0047CEB0[handle]);
        printf(D_0043B820, handle, D_0047CEB0[handle], name, ig_ps2_microcode_is_loaded(D_0047CEB0[handle]));
    }
    printf(D_0043B840, D_0047CFEC);
    for (j = 0; j < D_0047CFEC; j++, handle++) {
        printf(D_0043B820, handle, D_0047CEB0[handle], ig_ps2_microcode_get_name(D_0047CEB0[handle]), ig_ps2_microcode_is_loaded(D_0047CEB0[handle]));
    }
    printf(D_0043B860, D_0047CFF0);
    for (k = 0; k < D_0047CFF0; k++, handle++) {
        printf(D_0043B820, handle, D_0047CEB0[handle], ig_ps2_microcode_get_name(D_0047CEB0[handle]), ig_ps2_microcode_is_loaded(D_0047CEB0[handle]));
    }
    printf(D_0043B878);
    t = 0;
    do {
        if (D_0047EC48 & (1 << t)) {
            printf(D_0043B888, D_003FCC80[t]);
        }
        t++;
    } while (t <= 9);
    printf(D_0043B020);
}

/* The watchdog thread: every 4 ms (0x260EF0(4)), unless D_003FCC40 pauses it, it aborts with a
   dump when a bit of D_0047EC48 is still set (an operation pending since the last round has not
   finished; the DMA handlers clear their bits), copies the pending mask D_0047EC40 into it, and
   aborts after 60 rounds without a packet flush (0x244ED0 zeroes the count D_0047EC50). */
extern "C" void ig_ps2_watchdog_thread(void)
{
    printf(D_0043B890);
    for (;;) {
        ig_ps2_sleep_msec(4);
        if (D_003FCC40) {
            continue;
        }
        if (D_0047EC48) {
            printf(D_0043B8B0, D_0047EC48);
            ig_ps2_watchdog_dump();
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
