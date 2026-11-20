#include "common.h"
#include "alchemy/ps2layer.h"
#include "alchemy/igTypes.h"

struct Ps2VifCode { unsigned int _0 : 16; unsigned int _2 : 8; unsigned int _3 : 8; };
struct Ps2GifTag { unsigned int _0 : 16; unsigned int _2 : 16; int _4; int _8; int _C; };
extern Ps2VifCode D_003F8F30;
extern Ps2GifTag D_003F8F40;
extern short D_003F94FA;
extern int D_0043B3A0;
struct Ps2Sched { s64 _00; char _08[8]; int _10; char _14[8]; void* _1C; int _20; char _24[4]; unsigned int _28; char _2C[4]; int _30; Ps2Sched* _34; char _38[8];
    unsigned char _40b0 : 1; unsigned char _40b1 : 1; unsigned char _40b2 : 1; unsigned char _40b3 : 1; unsigned char _40b4 : 1; };
extern Ps2Sched* D_0047A5A4;
struct Ps2Slot { int (*_00)(s64); const char* _04; };
extern Ps2Slot D_0047A870[];

extern char D_0046EA94;
extern char D_0046EA98;
extern s64 D_0047C5A0;
extern s64 D_0047CA58;
struct Ps2Res2;
extern Ps2Res2* D_0047C604;
extern int D_0047C608;
extern int D_0047C610;
extern "C" void ig_ps2_state_disable(int n);
extern "C" void func_0024E660(void);

struct Ps2Res { char _00[0x7C]; int _7C; int _80; };
struct Ps2Res2 { char _00[0x44]; int _44; };
extern Ps2Res* D_0047C5E0[];
extern Ps2Res2* D_0047C600[];
extern s64 D_0047C5C0;
extern s64 D_0047C5B8;
extern s64 D_0047C5A8;

extern void* D_0047A600[];
extern Ps2Sched* D_0047A5A0[];
extern char D_0043B3C0[];
extern "C" int printf(const char* fmt, ...);

extern int D_0047A4D0;
extern int D_0043B3B0;
extern int D_003F8C80;
extern int D_003F92E8;
extern int D_003F92E0;
extern s64 D_0047C5B0;
extern int D_0047C578;
extern char D_0047C580[];
extern "C" void func_0024C220(int a, int b, unsigned short* indices);
extern "C" void func_0024A720(int a, int b, int c);
extern "C" s64 func_0024DD50(int size);
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

extern s64 D_0047A688;
extern s64 D_0047A690;
extern s64 D_0047A680[];
extern int D_0047A6D0;
extern int D_0047A8C0;
extern int D_003F94D8;
extern int D_003F8E68;
extern int D_0047A9D0;
struct Ps2DrawCtx { s64 _000[0x24]; s64 _120; char _128[0x98]; };
extern Ps2DrawCtx D_0047A9E0[];
extern Ps2DrawCtx* D_0047C420;
extern s64 D_0047C4D8;
extern s64 D_0047C4E8;
extern int D_0047C590;
extern "C" int iSignalSema(int sema);
extern "C" void func_0024D6B0();

extern "C" void func_00246400(int (*condition)(s64), const char* name)
{
    int i = 0;
    while (i < 10 && D_0047A870[i]._00 != 0) {
        i++;
    }
    D_0047A870[i]._00 = condition;
    D_0047A870[i]._04 = name;
}

extern "C" int func_00246460(s64 value)
{
    return D_0047A688 >= value;
}

extern "C" int func_00246480(s64 value)
{
    return D_0047A690 >= value;
}

#ifdef NON_MATCHING
extern "C" int func_002464A0(int i, void* p)
{
    void* cur = D_0047A600[i];
    int r = 0;
    if (cur && p && D_0047A5A0[i] != cur && p != cur) {
        r = 1;
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002464A0);
#endif

extern "C" int func_002464F0(int i, s64 value)
{
    return value == D_0047A680[i];
}

extern "C" void func_00246510()
{
    iSignalSema(D_0047A6D0);
}

extern "C" s64 func_00246520()
{
    Ps2Sched* s = D_0047A5A4;
    s64 r = s->_00;
    s->_40b2 = 1;
    return r;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246550);

extern "C" int func_002466C0(int i, s64 value)
{
    return D_0047A680[i] >= value;
}

#ifdef NON_MATCHING
extern int D_003F8DF0[];
extern int D_0047A7C0[];
extern s64 D_0047A630[];
extern s64 D_0047A6E0[];
extern char D_0047A760[];
extern "C" int FlushCache(int mode);
extern "C" void func_00258D40(int i);
extern "C" void func_0018BDD0(void* block, int tag);
extern "C" void func_00245E80(int i);

extern "C" void func_002466E0()
{
    int i;
    Ps2Sched* cur;
    Ps2Sched* head;
    Ps2Sched* prev;
    FlushCache(0);
    i = 0;
    do {
        func_00258D40(i);
        D_003F8DF0[i] = -1;
        D_0047A7C0[i] = -1;
        cur = D_0047A5A0[i];
        do {
            func_0018BDD0(cur->_1C, 0x13);
            cur->_1C = 0;
            if (cur->_10 == 0 && i == 2) {
                func_00245E80(i);
            }
            cur = cur->_34;
        } while (cur != (head = D_0047A5A0[i]));
        while (!head->_40b4) {
            head = head->_34;
        }
        cur = head->_34;
        prev = head;
        do {
            if (prev && prev->_40b4 && !cur->_40b4) {
                prev->_34 = cur->_34;
            } else if (prev && prev->_40b4 && cur->_40b4) {
                prev = cur;
            }
            cur = cur->_34;
        } while (cur != head);
        do {
            prev = cur;
            cur = cur->_34;
            func_0018BDD0(prev, 0x13);
        } while (cur != head);
        D_0047A5A0[i] = 0;
        D_0047A680[i] = -1;
        D_0047A630[i] = -1;
        D_0047A6E0[i] = 0;
        D_0047A760[i] = 1;
        D_0047A600[i] = 0;
        i++;
    } while (i < 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002466E0);
#endif

extern "C" asm void func_002468E0(void)
{
    .set noreorder
loop:
    nop
    nop
    nop
    nop
    nop
    bc0f loop
    nop
    jr ra
    nop
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246910);

extern Ps2VifCode D_003F8F18;
extern Ps2GifTag D_003F8F20;
extern int D_0043B398;

static inline void put8(char** pp, char v)
{
    *(*pp)++ = v;
}

#ifdef NON_MATCHING
extern "C" void func_00246C40(unsigned int count, signed char* data, int first, char** pp)
{
    signed char* src = data + first * 3;
    unsigned int i = 0;
    char* start = *pp;
    *pp = start + 0x10;
    D_003F8F18._2 = count;
    D_003F8F18._0 = D_003F94FA | 0xC000;
    {
        Ps2VifCode* code = (Ps2VifCode*)*pp;
        *pp += 4;
        *code = D_003F8F18;
    }
    for (; i < count; i++) {
        *(*pp)++ = *src++;
        *(*pp)++ = *src++;
        *(*pp)++ = *src++;
    }
    while ((unsigned int)*pp & 3) {
        *(*pp)++ = 0;
    }
    while ((unsigned int)*pp & 0xF) {
        int* q = (int*)*pp;
        *pp += 4;
        *q = D_0043B398;
    }
    D_003F8F20._0 = (*pp - start) / 16 - 1;
    *(Ps2GifTag*)start = D_003F8F20;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00246C40);
#endif

extern "C" void func_00246DA0(unsigned int count, short* data, int first, char** pp)
{
    unsigned int i = 0;
    short* src = data + first;
    char* start = *pp;
    *pp = start + 0x10;
    D_003F8F30._2 = count;
    D_003F8F30._0 = D_003F94FA | 0xC000;
    {
        Ps2VifCode* code = (Ps2VifCode*)*pp;
        *pp += 4;
        *code = D_003F8F30;
    }
    for (; i < count; i++) {
        *(*(short**)pp)++ = *src++;
    }
    while ((unsigned int)*pp & 3) {
        put8(pp, 0);
    }
    while ((unsigned int)*pp & 0xF) {
        int* q = (*(int**)pp)++;
        *q = D_0043B3A0;
    }
    D_003F8F40._0 = (*pp - start) / 16 - 1;
    *(Ps2GifTag*)start = D_003F8F40;
}

extern Ps2VifCode D_003F8F50;
extern Ps2GifTag D_003F8F60;
extern int D_0043B3A8;

extern "C" void func_00246ED0(unsigned int count, signed char* data, int first, char** pp)
{
    unsigned int i = 0;
    signed char* src = data + first;
    char* start = *pp;
    *pp = start + 0x10;
    D_003F8F50._2 = count;
    D_003F8F50._0 = D_003F94FA | 0xC000;
    {
        Ps2VifCode* code = (Ps2VifCode*)*pp;
        *pp += 4;
        *code = D_003F8F50;
    }
    for (; i < count; i++) {
        put8(pp, *src++);
    }
    while ((unsigned int)*pp & 3) {
        put8(pp, 0);
    }
    while ((unsigned int)*pp & 0xF) {
        int* q = (*(int**)pp)++;
        *q = D_0043B3A8;
    }
    D_003F8F60._0 = (*pp - start) / 16 - 1;
    *(Ps2GifTag*)start = D_003F8F60;
}

extern void* D_0047A960[];
extern void* D_0047A948;
extern void* D_0047A950;
extern void* D_0047A9A0;

extern "C" void func_00246FF0(int unit, void* texCoords)
{
    D_0047A960[unit] = texCoords;
}

extern "C" void func_00247010(void* positions, void* normals, void* colors, void* texCoords)
{
    D_0047A948 = positions;
    D_0047A950 = normals;
    D_0047A960[0] = texCoords;
    D_0047A9A0 = colors;
}

extern unsigned int D_004742F0[];
extern int D_0047A8C8;
extern int D_003F94E0;
extern s64 D_0047A940;
extern s64 D_0047A938;
extern int D_0047A8E0;
extern int D_0047A8D0;
extern void (*D_0047A8D8)(int, int);
extern s64 D_0047A8F0;
extern u64 D_0047A8E8;
extern s64 D_0047A910;
extern s64 D_0047A918;
extern s64 D_0047A920;
extern s64 D_0047A928;
extern s64 D_0047A930;
extern int D_0047D0A8;
extern short D_003F9506;
extern "C" void func_0024A060(int a, int b);
extern "C" void func_00241C40();
extern "C" void func_002543B0(int mask);
extern "C" void func_002546F0(int mask);
extern "C" void func_00254F60();
extern "C" void func_002558F0();
extern "C" void func_00256930();

static inline void flushState(int mask)
{
    if (D_003F94D8) {
        func_002543B0(mask);
        func_002546F0(mask);
    }
}

static inline void setPrim(int prim)
{
    if (D_003F94E0 != prim) {
        D_003F94E0 = prim;
        D_003F94D8 |= 9;
        D_0047A940++;
    }
}

static inline void countPrims(unsigned int count)
{
    int mask;

    D_0047A8F0 += count;
    mask = D_0047D0A8;
    if (mask & 1) {
        D_0047A910 += count;
    }
    if (mask & 2) {
        D_0047A920 += count;
    }
    if (mask & 4) {
        D_0047A918 += count;
    }
    if (mask & 8) {
        D_0047A928 += count;
    }
    if (mask & 0x10) {
        D_0047A930 += count;
    }
}

extern "C" void func_00247040(unsigned int count)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int n;
    unsigned int max;
    unsigned int start;

    setPrim(0);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    countPrims(count);
    max = D_003F9506;
    start = 0;
    while (count) {
        n = count;
        if (max < count) {
            n = max;
        }
        D_0047A8D8(n, start);
        start += n;
        count -= n;
    }
}

extern "C" void func_002473E0(unsigned int count)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int max;
    unsigned int n;
    unsigned int start;

    setPrim(1);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    countPrims(count);
    max = D_003F9506 & ~1;
    start = 0;
    while (count) {
        n = count;
        if (max < count) {
            n = max;
        }
        D_0047A8D8(n, start);
        start += n;
        count -= n;
    }
}

extern "C" void func_00247790(unsigned int count)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int max;
    int n;
    int start;

    setPrim(2);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    max = D_003F9506 & ~1;
    start = 0;
    while (count >= 2) {
        n = count;
        if (max < count) {
            n = max;
        }
        D_0047A8D8(n, start);
        start += n - 1;
        countPrims(n);
        count -= n - 1;
    }
}

extern s64 D_0047A8F8;

extern "C" void func_00247B40(unsigned int count)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    int start;
    unsigned int n;
    unsigned int max;
    int mask;

    setPrim(3);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    D_0047A8F0 += count;
    D_0047A8F8 += count / 3;
    mask = D_0047D0A8;
    if (mask & 1) {
        D_0047A910 += count;
    }
    if (mask & 2) {
        D_0047A920 += count;
    }
    if (mask & 4) {
        D_0047A918 += count;
    }
    if (mask & 8) {
        D_0047A928 += count;
    }
    if (mask & 0x10) {
        D_0047A930 += count;
    }
    max = (unsigned int)D_003F9506 / 3 * 3;
    start = 0;
    while (count) {
        n = count;
        if (max < count) {
            n = max;
        }
        D_0047A8D8(n, start);
        start += n;
        count -= n;
    }
}

extern "C" void func_00247F20(unsigned int count)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int n;
    unsigned int max;
    unsigned int start;
    int mask;

    setPrim(4);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    max = D_003F9506;
    start = 0;
    while (count >= 3) {
        n = count;
        if (max < count) {
            n = max;
        }
        D_0047A8D8(n, start);
        start += n - 2u;
        D_0047A8F0 += n;
        D_0047A8F8 += n - 2u;
        mask = D_0047D0A8;
        if (mask & 1) {
            D_0047A910 += n;
        }
        if (mask & 2) {
            D_0047A920 += n;
        }
        if (mask & 4) {
            D_0047A918 += n;
        }
        if (mask & 8) {
            D_0047A928 += n;
        }
        if (mask & 0x10) {
            D_0047A930 += n;
        }
        count -= n - 2u;
    }
}

extern "C" void func_002482E0(unsigned int count)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int n;
    unsigned int max;
    int mask;

    setPrim(5);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    max = D_003F9506;
    n = max < count ? max : count;
    D_0047A8D8(n, 0);
    D_0047A8F0 += n;
    D_0047A8F8 += n - 2u;
    mask = D_0047D0A8;
    if (mask & 1) {
        D_0047A910 += n;
    }
    if (mask & 2) {
        D_0047A920 += n;
    }
    if (mask & 4) {
        D_0047A918 += n;
    }
    if (mask & 8) {
        D_0047A928 += n;
    }
    if (mask & 0x10) {
        D_0047A930 += n;
    }
}

#ifdef NON_MATCHING
extern signed char D_0046E7B0;
extern int D_003F8F80;
extern int D_003F8F90;
extern int D_003F8F94;
extern int D_003F8F98;
extern Ps2GifTag D_003F8F70;
extern int D_003F8E70;
extern Ps2GifTag D_0047A9B0;
extern "C" void func_00244560();
extern "C" void ig_ps2_packet_flush(int a);

static inline void checkSpace()
{
    if (!((unsigned int)(D_0047A5A4->_30 + 0x110) < D_0047A5A4->_28)) {
        if (D_0047A4D0) {
            func_00244560();
        } else {
            ig_ps2_packet_flush(1);
        }
    }
}

extern "C" void func_00248680(int count, int* lengths)
{
    int sizes[16];
    int used = 0;
    int first = 0;
    int flush;
    void* colors;
    int noColors;
    int max;
    int total;
    int k;
    int i;
    Ps2GifTag* p;
    int len;
    int mask;

    if (D_0046E7B0) {
        D_0046E7B0 = 0;
        *(int*)&D_0047A9B0 = D_003F8F80;
        D_0047A9B0._4 = D_003F8F90;
        D_0047A9B0._8 = D_003F8F94;
        D_0047A9B0._C = D_003F8F98;
    }
    flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    setPrim(7);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    max = D_003F9506;
    checkSpace();
    total = 0;
    k = 0;
    while (count != 0) {
        len = *lengths - used;
        if (total + len <= max) {
            total += len;
            sizes[k++] = len;
            lengths++;
            count--;
            used = 0;
        } else {
            sizes[k] = max - total;
            total = max;
            if (sizes[k] & 1) {
                sizes[k] = sizes[k] - 1;
                total = max - 1;
                if (sizes[k] > 2) {
                    used += sizes[k++] - 2;
                } else {
                    used = 0;
                    total = max - 3;
                }
            } else {
                used += sizes[k++] - 2;
            }
        }
        if (total >= max - 3 || k >= 16 || count == 0) {
            p = (Ps2GifTag*)D_0047A5A4->_30;
            D_003F8F70._0 = k;
            D_003F8E70 = k;
            *p++ = D_003F8F70;
            *(int*)&D_0047A9B0 = D_003F8F80;
            for (i = 0; i < k; i++) {
                len = sizes[i];
                D_0047A9B0._4 = len;
                *p++ = D_0047A9B0;
                D_0047A9B0._0++;
                D_0047A8F8 += len - 2;
            }
            D_0047A5A4->_30 = (int)p;
            D_0047A8D8(total, first);
            D_0047A8F0 += total;
            mask = D_0047D0A8;
            if (mask & 1) {
                D_0047A910 += total;
            }
            if (mask & 2) {
                D_0047A920 += total;
            }
            if (mask & 4) {
                D_0047A918 += total;
            }
            if (mask & 8) {
                D_0047A928 += total;
            }
            if (mask & 0x10) {
                D_0047A930 += total;
            }
            first += total;
            checkSpace();
            total = 0;
            k = 0;
            if (used) {
                first -= 2;
            }
        }
    }
    D_003F8E70 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00248680);
#endif

extern "C" void func_00248CF0(unsigned int count, unsigned short* indices)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int n;
    unsigned int max;
    int mask;

    setPrim(4);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    max = D_003F9506;
    while (count >= 3) {
        n = count;
        if (max < count) {
            n = max;
        }
        func_0024C220(n, 0, indices);
        D_0047A8F0 += n;
        D_0047A8E8 += n;
        D_0047A8F8 += n - 2u;
        mask = D_0047D0A8;
        if (mask & 1) {
            D_0047A910 += n;
        }
        if (mask & 2) {
            D_0047A920 += n;
        }
        if (mask & 4) {
            D_0047A918 += n;
        }
        if (mask & 8) {
            D_0047A928 += n;
        }
        if (mask & 0x10) {
            D_0047A930 += n;
        }
        indices += n - 2u;
        count -= n - 2u;
    }
}

extern "C" void func_002490C0(unsigned int count, unsigned short* indices)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int max;
    unsigned int n;
    int mask;

    setPrim(3);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    D_0047A8F0 += count;
    D_0047A8E8 += count;
    D_0047A8F8 += count / 3;
    mask = D_0047D0A8;
    if (mask & 1) {
        D_0047A910 += count;
    }
    if (mask & 2) {
        D_0047A920 += count;
    }
    if (mask & 4) {
        D_0047A918 += count;
    }
    if (mask & 8) {
        D_0047A928 += count;
    }
    if (mask & 0x10) {
        D_0047A930 += count;
    }
    max = (unsigned int)D_003F9506 / 3 * 3;
    while (count >= 3) {
        n = count;
        if (max < count) {
            n = max;
        }
        func_0024C220(n, 0, indices);
        count -= n;
        indices += n;
    }
}

extern "C" void func_002494B0(unsigned int count, unsigned short* indices)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int n;
    unsigned int max;
    int mask;

    setPrim(5);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        D_0047A8C8 |= D_0047A950 ? 1 : 0;
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    max = D_003F9506;
    n = max < count ? max : count;
    func_0024C220(n, 0, indices);
    D_0047A8F0 += n;
    D_0047A8E8 += n;
    D_0047A8F8 += n - 2u;
    mask = D_0047D0A8;
    if (mask & 1) {
        D_0047A910 += n;
    }
    if (mask & 2) {
        D_0047A920 += n;
    }
    if (mask & 4) {
        D_0047A918 += n;
    }
    if (mask & 8) {
        D_0047A928 += n;
    }
    if (mask & 0x10) {
        D_0047A930 += n;
    }
}

#ifdef NON_MATCHING
extern "C" void func_00249860(unsigned int count)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int n;
    unsigned int max;
    unsigned int first;

    setPrim(6);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        if (D_0047A950) {
            switch (D_0047A8C0) {
            case 0:
                D_0047A8C8 |= 0x40;
                break;
            case 1:
                D_0047A8C8 |= 0x80;
                break;
            }
        } else {
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
        }
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    countPrims(count);
    max = D_003F9506;
    first = 0;
    while (count != 0) {
        n = count;
        if (max < count) {
            n = max;
        }
        D_0047A8D8(n, first);
        first += n;
        count -= n;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00249860);
#endif

#ifdef NON_MATCHING
extern "C" void func_00249C60(unsigned int count, unsigned short* indices)
{
    void* colors;
    int noColors;
    int flush = (D_004742F0[D_0047A9D0] >> 27) & 1;
    unsigned int n;
    unsigned int max;
    int mask;

    setPrim(6);
    colors = D_0047A9A0;
    noColors = colors == 0;
    if (D_0047A8E0 ^ noColors) {
        D_0047A8E0 = noColors;
        D_003F94D8 |= 0x11;
        D_0047A938++;
    }
    if (D_0047A8C8 & 0x20) {
        D_0047A8C8 &= ~7;
        D_0047A8C8 |= colors ? 2 : 0;
        D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        if (D_0047A950) {
            switch (D_0047A8C0) {
            case 0:
                D_0047A8C8 |= 0x40;
                break;
            case 1:
                D_0047A8C8 |= 0x80;
                break;
            }
        } else {
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
        }
        func_00254F60();
        func_002558F0();
        func_00256930();
        D_0047A8D8 = func_0024A060;
    } else {
        if ((D_004742F0[D_0047A9D0] >> 22) & 1) {
            D_0047A8C8 &= ~7;
            D_0047A8C8 |= colors ? 2 : 0;
            D_0047A8C8 |= D_0047A950 ? 1 : 0;
            D_0047A8C8 |= D_0047A960[0] ? 4 : 0;
        }
        D_0047A8D0 = 0;
        D_0047A8D8 = (void (*)(int, int))func_0024A720;
        flushState(0x1FF);
    }
    if (flush) {
        func_00241C40();
    }
    D_0047A8F0 += count;
    D_0047A8E8 += count;
    mask = D_0047D0A8;
    if (mask & 1) {
        D_0047A910 += count;
    }
    if (mask & 2) {
        D_0047A920 += count;
    }
    if (mask & 4) {
        D_0047A918 += count;
    }
    if (mask & 8) {
        D_0047A928 += count;
    }
    if (mask & 0x10) {
        D_0047A930 += count;
    }
    max = D_003F9506;
    while (count != 0) {
        n = count;
        if (max < count) {
            n = max;
        }
        func_0024C220(n, 0, indices);
        count -= n;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00249C60);
#endif

#ifdef NON_MATCHING
extern "C" void func_0024A060(int a, int b)
{
    if (D_0047A4D0 == 1) {
        func_0024C220(a, b, 0);
    } else {
        func_0024A720(a, b, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A060);
#endif

#ifdef NON_MATCHING
extern "C" void func_0024A0A0(int** cursor)
{
    while (((int)*cursor & 0xF) != 0) {
        *(*cursor)++ = D_0043B3B0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A0A0);
#endif

extern int D_003F8FA0;
extern int D_003F8FA4;
extern int D_003F8FA8;
extern int D_003F8FAC;
extern "C" void func_0024A0A0(int** cursor);

extern "C" void func_0024A0E0(unsigned int count, short* index, char* data, int addr, char** cursor,
                              unsigned int size, Ps2VifCode code, signed char usn, int qword)
{
    int* start = (int*)*cursor;
    char* src = data;
    unsigned int i;
    unsigned int j;
    Ps2VifCode* vif;
    int n;

    if (qword) {
        *cursor = (char*)(start + 4);
        start[0] = D_003F8FA0;
        start[1] = D_003F8FA4;
        start[2] = D_003F8FA8;
        start[3] = D_003F8FAC;
    }
    code._0 = addr | 0x8000 | (usn ? 0x4000 : 0);
    code._2 = count;
    vif = (Ps2VifCode*)*cursor;
    *cursor = (char*)(vif + 1);
    *vif = code;
    for (i = 0; i < count; i++) {
        if (index != 0) {
            src = data + index[i] * size;
        }
        for (j = 0; j < size; j++) {
            *(*cursor)++ = *src++;
        }
    }
    while (((int)*cursor & 3) != 0) {
        *(*cursor)++ = 0;
    }
    if (qword) {
        func_0024A0A0((int**)cursor);
        n = (*cursor - (char*)start) / 16;
        *(unsigned short*)start = n - 1;
        if (*(unsigned short*)start == 0) {
            *cursor -= 16;
        }
    }
}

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
    D_0047C420 = D_0047A9E0;
}

#ifdef NON_MATCHING
extern "C" void func_0024D190(int count)
{
    int i = count < 2 ? 0 : count - 1;
    D_0047A9D0 = count;
    D_0047C420 = &D_0047A9E0[i];
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D190);
#endif

extern "C" void func_0024D1D0()
{
    s64 v = func_0024DD50(0x40);
    printf(D_0043B3C0, (int)((v >> 24) & 0xFF), (int)((v >> 16) & 0xFF));
}

extern "C" int func_0024D220(s64 value)
{
    return D_0047C4D8 >= value;
}

extern "C" void func_0024D240(s64* p)
{
    if (p[1] > D_0047C4D8) {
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

#ifdef NON_MATCHING
struct Ps2GifTagR { u64 _0 : 60; u64 _nreg : 4; s64 _regs; };
extern Ps2GifTagR D_003F9190;
extern Ps2GifTag D_003F9180;
extern Ps2Sched* D_0047A5A8;
extern unsigned char D_0047C4F0[];
extern "C" void func_00244560();
extern "C" void ig_ps2_packet_flush(int a);

extern "C" void func_0024DB90(int count, int* regs, int flush)
{
    while (count > 0) {
        int n = count < 16 ? count : 16;
        s64 mask = 0;
        char* p = (char*)D_0047A5A8->_30;
        Ps2GifTagR tag = D_003F9190;
        Ps2GifTagR* tp = (Ps2GifTagR*)(p + 0x10);
        int i;
        Ps2DrawCtx* ctx;
        D_003F9180._0 = n + 1;
        tag._nreg = n;
        *(Ps2GifTag*)p = D_003F9180;
        *tp = tag;
        ctx = D_0047C420;
        p += 0x20;
        for (i = 0; i < n; i++) {
            int r = regs[i];
            mask |= 0xELL << (i * 4);
            ((s64*)p)[0] = ctx->_000[r];
            ((s64*)p)[1] = D_0047C4F0[r];
            p += 0x10;
        }
        mask |= -1LL << (n * 4);
        tp->_regs = mask;
        D_0047A5A8->_30 = (int)p;
        if (flush) {
            if (!((unsigned int)D_0047A5A8->_30 < D_0047A5A8->_28)) {
                if (D_0047A4D0) {
                    func_00244560();
                } else {
                    ig_ps2_packet_flush(2);
                }
            }
        }
        count -= n;
        regs += n;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024DB90);
#endif

extern char D_0043B3E0[];

extern "C" s64 func_0024DD50(int reg)
{
    switch (reg) {
    case 0x00: return *(volatile s64*)0x12000000;
    case 0x02: return *(volatile s64*)0x12000020;
    case 0x07: return *(volatile s64*)0x12000070;
    case 0x08: return *(volatile s64*)0x12000080;
    case 0x09: return *(volatile s64*)0x12000090;
    case 0x0A: return *(volatile s64*)0x120000A0;
    case 0x0B: return *(volatile s64*)0x120000B0;
    case 0x0C: return *(volatile s64*)0x120000C0;
    case 0x0D: return *(volatile s64*)0x120000D0;
    case 0x0E: return *(volatile s64*)0x120000E0;
    case 0x40: return *(volatile s64*)0x12001000;
    case 0x41: return *(volatile s64*)0x12001010;
    case 0x44: return *(volatile s64*)0x12001040;
    case 0x48: return *(volatile s64*)0x12001080;
    }
    printf(D_0043B3E0, reg);
    return 0;
}

extern s64 D_0047C430;
extern s64 D_0047C438;
extern s64 D_0047C440;
extern s64 D_0047C448;
extern s64 D_0047C450;
extern s64 D_0047C458;
extern s64 D_0047C460;
extern s64 D_0047C468;
extern s64 D_0047C478;
extern s64 D_0047C480;
extern s64 D_0047C490;
extern s64 D_0047C4A0;
extern s64 D_0047C4B0;
extern s64 D_0047C4C0;

extern "C" void func_0024DE90(int reg)
{
    switch (reg) {
    case 0x00: *(volatile s64*)0x12000000 = D_0047C490; break;
    case 0x02: *(volatile s64*)0x12000020 = D_0047C4B0; break;
    case 0x07: *(volatile s64*)0x12000070 = D_0047C448; break;
    case 0x08: *(volatile s64*)0x12000080 = D_0047C458; break;
    case 0x09: *(volatile s64*)0x12000090 = D_0047C450; break;
    case 0x0A: *(volatile s64*)0x120000A0 = D_0047C460; break;
    case 0x0B: *(volatile s64*)0x120000B0 = D_0047C468; break;
    case 0x0C: *(volatile s64*)0x120000C0 = D_0047C4C0; break;
    case 0x0D: *(volatile s64*)0x120000D0 = D_0047C478; break;
    case 0x0E: *(volatile s64*)0x120000E0 = D_0047C430; break;
    case 0x40: *(volatile s64*)0x12001000 = D_0047C440; break;
    case 0x41: *(volatile s64*)0x12001010 = D_0047C480; break;
    case 0x44: *(volatile s64*)0x12001040 = D_0047C438; break;
    case 0x48: *(volatile s64*)0x12001090 = D_0047C4A0; break;
    }
}

extern "C" void func_0024E020()
{
    if (D_003F8C80 != 0) {
        func_0024DD50(0x48);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E190);

extern "C" int func_0024E430()
{
    return D_0047C590;
}

extern "C" void func_0024E440(int on)
{
    D_003F92E8 = on;
    D_003F94D8 |= 0x84;
    D_0047C5B0++;
}

extern "C" void func_0024E480(void)
{
    int i = 0;
    do {
        D_0047C5E0[i] = 0;
        i++;
    } while (i < 8);
    D_0047C600[0] = 0;
    D_0047C604 = 0;
    D_003F94D8 |= 4;
    ig_ps2_state_disable(12);
    D_003F92E0 = 1;
    D_0046EA98 = 0;
    D_0047C608 = 0;
    D_0047C610 = 0;
    func_0024E660();
}

extern "C" void func_0024E510(int i)
{
    int* used = &D_0047C5E0[i]->_80;
    if (*used == 0) {
        *used = 1;
        D_0047C590++;
    }
    D_003F92E0 = 1;
    D_0047C5C0++;
    D_003F94D8 |= 0x84;
}

extern "C" void func_0024E590(int i)
{
    int* used;
    Ps2Res** slot;
    slot = &D_0047C5E0[i];
    used = &(*slot)->_80;
    if (*used) {
        *used = 0;
        D_0047C590--;
    }
    *slot = 0;
    D_003F92E0 = 1;
    D_0047C5C0++;
    D_003F94D8 |= 0x84;
}

extern "C" void func_0024E610(void)
{
    if (D_0046EA94 != 1) {
        D_0046EA94 = 1;
        D_003F92E0 = 1;
        D_0047C5A0++;
        D_003F94D8 |= 0x97;
    }
}

extern "C" void func_0024E660(void)
{
    if (D_0046EA94) {
        D_0047C5A0++;
        D_0046EA94 = 0;
        D_0047CA58 &= ~0xE180;
        D_003F92E0 = 1;
        D_003F94D8 |= 0x97;
    }
}

extern "C" void func_0024E6D0(int index, void* light)
{
    Ps2Res* r = (Ps2Res*)light;
    if (r->_7C & 8) {
        D_003F92E0 = 1;
        r->_7C &= ~8;
    }
    D_0047C5B8++;
    D_0047C5E0[index] = r;
    D_003F94D8 |= 4;
}

extern "C" void func_0024E740(const igVec4f* color)
{
    memcpy(D_0047C580, color, 0x10);
    D_003F94D8 |= 4;
}

extern "C" void func_0024E780(int index, void* record)
{
    Ps2Res2* r = (Ps2Res2*)record;
    D_0047C5A8++;
    if (r->_44 & 2) {
        D_003F92E0 = 1;
        r->_44 &= ~2;
    }
    D_0047C600[index] = r;
    D_003F94D8 |= 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E7F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024EF10);

extern unsigned int D_004742F0[];
extern int D_0047A8C8;
extern int D_0047C630;
extern int D_0047C634;
extern int D_0047C638;
extern int D_0047C63C;
extern int D_0047C640;
extern signed char D_0047C645[];
extern signed char D_0047C646[];
extern signed char D_0047C647[];
extern signed char D_0047C648[];

extern "C" int func_002509B0()
{
    unsigned int flags = D_004742F0[D_0047A9D0];
    int b22 = (flags >> 22) & 1;
    int b12 = (flags >> 12) & 1;
    int n;
    if ((D_0047A8C8 & 0x20) || b22) {
        n = 0x4E;
    } else if (D_0047C630) {
        n = 0x11;
    } else if (D_0047C645[0] || D_0047C647[0]) {
        n = 6;
        n += 20;
        if (D_0047C646[0] || D_0047C648[0]) {
            n += 7;
        }
    } else if (b12 && D_0047C634) {
        n = D_0047C590 * 6 + 6;
    } else {
        b22 = 1;
        if (D_0047C638 || D_0047C640) {
            b22++;
        }
        b22++;
        if (D_0047C63C) {
            b22 += 3;
        }
        if (D_0047C638) {
            b22 += 2;
        }
        if (D_0047C640) {
            b22++;
        }
        n = D_0047C590 * b22 + 2;
    }
    return n;
}

extern "C" void func_00250B00(int value)
{
    D_0047C578 = value;
    D_0047C5B0++;
    D_003F92E0 = 1;
    D_003F94D8 |= 5;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00250B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00250E00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00251050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002515F0);
