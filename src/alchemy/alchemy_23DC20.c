#include "common.h"
#include "alchemy/ps2layer.h"
#include "alchemy/igTypes.h"
extern int D_003F6CA0;
extern int D_003F6CA4;
extern int D_003F6CA8;
extern int D_003F6CAC;
extern int D_003F6CB0;
extern int D_003F6CB8;
extern int D_00474380;
extern float D_003F6C88;
extern float D_003F6C8C;
extern float D_003F6C90;

union Ps2VifWord { int _w; short _h; };
extern Ps2VifWord D_003F6CF0;
extern int D_003F6CF4;
extern int D_003F6CF8;
extern int D_003F6CFC;
extern Ps2VifWord D_003F6D00;
extern unsigned char D_003F6D02[];
extern int D_003F6D08;
extern int D_004743E0;
extern short D_003F9500;
extern "C" void func_0025BE80();
struct Ps2Sched { char _00[0x24]; unsigned int _24; unsigned int _28; char _2C[4]; unsigned int _30; };
extern Ps2Sched* D_0047A5A4;
extern int D_0047A4D0;
extern int D_00474330;
extern int D_00474388;
extern int D_003F6CC0;
extern int D_003F6CC4;
extern int D_003F6CC8;
extern int D_003F6CCC;
extern int D_003F6CD0;
extern int D_003F6CD8;
extern "C" void func_00244560();
extern "C" void func_00244ED0(int a);

extern short D_0047C6D0[];
extern int D_0047C6F8;

extern "C" void func_0024D190(int count);
extern "C" void func_0024D170();
extern int D_00474410[];
extern int D_0047A420;
struct Ps2Slot64 { int _00; int _04; int _08; unsigned int _0C; int _10; int _14; Ps2Slot64* _18; int _1C; int _20; int _24; unsigned int _28; int _2C[5]; };

extern int D_003F6CE0;
extern int D_003F6CE8;
extern Ps2Slot64 D_00474420[];
extern Ps2Slot64 D_00474438[];
extern Ps2Slot64 D_0047443C[];
extern Ps2Slot64 D_00474448[];

struct Ps2DrawCtx { unsigned char _000b0 : 3; char _001[7]; unsigned char _008; unsigned char _009; unsigned char _00A; unsigned char _00B; char _00C[0x1C]; short _028; short _02A; int _02C; char _030[0x30]; short _060; short _062; int _064; char _068[0x20]; short _088; char _08A[2]; short _08C; char _08E[0x12]; s64 _0A0; char _0A8[0x38]; unsigned char _0E0; unsigned char _0E1; unsigned char _0E2; char _0E3[0x1D]; union { s64 _100; struct { unsigned short _100x : 11; unsigned short : 5; unsigned short _102x : 11; unsigned short : 5; unsigned short _104x : 11; unsigned short : 5; unsigned short _106x : 11; unsigned short : 5; } _100s; }; char _108[8]; unsigned char _110a : 2; unsigned char _110b : 2; unsigned char _110c : 2; unsigned char _110d : 2; char _111[3]; unsigned char _114; char _115[3]; unsigned char _118a : 2; unsigned char _118b : 2; unsigned char _118c : 2; unsigned char _118d : 2; char _119[3]; unsigned char _11C; char _11D[3]; s64 _120; char _128[8]; unsigned char _130b0 : 1; char _131[7]; union { s64 _138; struct { unsigned short _138b0 : 1; unsigned short _138b1 : 3; unsigned short _138b4 : 8; unsigned short _138b12 : 2; unsigned short _138b14 : 1; unsigned short _139b7 : 1; unsigned char _13Ab0 : 1; unsigned char _13Ab1 : 2; } _138s; }; unsigned short _140b0 : 1; unsigned short _140b1 : 3; unsigned short _140b4 : 8; unsigned short _140b12 : 2; unsigned short _140b14 : 1; unsigned short _141b7 : 1; char _142[6]; unsigned char _148b0 : 1; char _149[7]; unsigned char _150b0 : 1; char _151[7]; unsigned char _158b0 : 1; char _159[7]; union { s64 _160; struct { int _160lo; int _164; } _160s; }; char _168[8]; union { s64 _170; struct { int _170lo; unsigned char _174b0 : 1; } _170s; }; char _178[0x48]; };
extern Ps2DrawCtx* D_0047C420;
extern short D_0047A490;
extern short D_0047A492;
extern int D_003F6D30[];
extern "C" void func_0024DB90(int count, int* regs, int flush);
extern float D_0047D8B0;
extern float D_0047D8B4;
extern float D_0047D8B8;
extern float D_0047D8BC;
extern int D_004743F8;
extern int D_003F6D58[];
extern s64 D_0047C4E8;
extern unsigned char D_00474360[];
extern unsigned char D_00474370[];
extern void* D_00474390;
extern void* D_00474398;
extern float* D_004743A0;
extern unsigned char* D_004743A8;
extern int D_004743B0;
extern "C" void func_0023DD00();

struct Ps2ListNode { int _00; Ps2ListNode* _next; void* _08; Ps2VramBlock* _0C; signed char _kind : 2; signed char _fmt : 4; short _mode : 4; };
extern unsigned int D_004742F0[];
extern int D_0047A9D0;
extern int D_004743D8;
extern int D_004743D0;
extern void* D_004743C0;
extern int D_004743C8;
extern int D_003F94D8;
extern int D_004743E8;
extern int D_004743F0;
extern int D_00474400;
extern Ps2ListNode* D_00474408;
extern Ps2Slot64 D_00474440[];
extern "C" void func_0023E060(int state, int on);

extern "C" void func_0023DC20(int state)
{
    unsigned int* flags = &D_004742F0[D_0047A9D0];
    unsigned int mask = 1 << state;
    if (!(mask & *flags)) {
        *flags |= mask;
        func_0023E060(state, 1);
    }
}

#ifdef NON_MATCHING
extern "C" void func_0023DC70(int state)
{
    unsigned int* flags = &D_004742F0[D_0047A9D0];
    unsigned int mask = 1 << state;
    if (mask & *flags) {
        *flags &= ~mask;
        func_0023E060(state, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023DC70);
#endif

extern "C" int func_0023DCD0(int state)
{
    return ((1 << state) & D_004742F0[D_0047A9D0]) != 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023DD00);

extern "C" void func_0023DFE0()
{
    int i = 0;
    int j;
    do {
        func_0024D190(i);
        j = 0;
        do {
            func_0023E060(j, 0);
            j++;
        } while (j < 28);
        D_004742F0[i] = 0;
        i++;
    } while (i < 16);
    func_0024D170();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023E060);

#ifdef NON_MATCHING
extern "C" void func_0023E8F0(int a, int b)
{
    D_00474360[D_0047A9D0] = a;
    D_00474370[D_0047A9D0] = b;
    func_0023DD00();
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023E8F0);
#endif

#ifdef NON_MATCHING
extern "C" void func_0023E920(int a, int b, int c, int d, int fix)
{
    D_0047C6D0[D_0047A9D0] = a | b << 2 | c << 4 | d << 6 | fix << 8;
    if (D_0047A9D0 == 0) {
        D_0047C420->_110a = a;
        D_0047C420->_110b = b;
        D_0047C420->_110c = c;
        D_0047C420->_110d = d;
        D_0047C420->_114 = fix;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x400000000LL;
    } else {
        D_0047C420->_118a = a;
        D_0047C420->_118b = b;
        D_0047C420->_118c = c;
        D_0047C420->_118d = d;
        D_0047C420->_11C = fix;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x800000000LL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023E920);
#endif

extern "C" void func_0023EB10(int on)
{
    if (D_0047A9D0 == 0) {
        D_0047C420->_150b0 = on;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x40000000000LL;
        if (D_0047C6F8) {
            D_0047C420->_158b0 = on;
            D_003F94D8 |= 0x40;
            D_0047C4E8 |= 0x80000000000LL;
        }
    } else {
        D_0047C420->_158b0 = on;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x80000000000LL;
    }
}

extern "C" void func_0023EC20(int on)
{
    D_0047C420->_148b0 = on;
    D_003F94D8 |= 0x40;
    D_0047C4E8 |= 0x20000000000LL;
}

extern "C" void func_0023EC80(int method, int ref, int fail)
{
    if (D_0047A9D0 == 0) {
        D_0047C420->_138s._138b1 = method;
        D_0047C420->_138s._138b4 = ref;
        D_0047C420->_138s._138b12 = fail;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x8000000000LL;
        if (D_0047C6F8) {
            D_0047C420->_140b1 = method;
            D_0047C420->_140b4 = ref;
            D_0047C420->_140b12 = fail;
            D_003F94D8 |= 0x40;
            D_0047C4E8 |= 0x10000000000LL;
        }
    } else {
        D_0047C420->_140b1 = method;
        D_0047C420->_140b4 = ref;
        D_0047C420->_140b12 = fail;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x10000000000LL;
    }
}

extern "C" void func_0023EE60(int on)
{
    if (D_0047A9D0 == 0) {
        D_0047C420->_138s._139b7 = on;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x8000000000LL;
        if (D_0047C6F8) {
            D_0047C420->_141b7 = on;
            D_003F94D8 |= 0x40;
            D_0047C4E8 |= 0x10000000000LL;
        }
    } else {
        D_0047C420->_141b7 = on;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x10000000000LL;
    }
}

#ifdef NON_MATCHING
extern "C" void func_0023EF80(float r, float g, float b)
{
    D_0047C420->_0E0 = (unsigned int)(r * 255.0f);
    D_0047C420->_0E1 = (unsigned int)(g * 255.0f);
    D_0047C420->_0E2 = (unsigned int)(b * 255.0f);
    D_003F94D8 |= 0x40;
    D_0047C4E8 |= 0x10000000;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023EF80);
#endif

extern "C" void func_0023F0C0()
{
    int* p = (int*)D_0047A5A4->_30;
    p[0] = D_003F6CA0;
    p[1] = D_003F6CA4;
    p[2] = D_003F6CA8;
    p[3] = D_003F6CAC;
    p[4] = D_003F6CB8;
    p[5] = D_00474380;
    p[6] = D_00474380;
    p[7] = D_00474380;
    p[8] = D_003F6CB0;
    ((float*)p)[9] = D_003F6C88;
    ((float*)p)[10] = D_003F6C8C;
    ((float*)p)[11] = D_003F6C90;
    D_0047A5A4->_30 = (unsigned int)p + 0x30;
    if (!(D_0047A5A4->_30 < D_0047A5A4->_28)) {
        if (D_0047A4D0) {
            func_00244560();
        } else {
            func_00244ED0(1);
        }
    }
}

extern int D_00474338;
extern "C" void func_0023F0C0();

extern "C" void func_0023F1C0(int mode, float fogNear, float fogFar, float density, float a, float b, float c)
{
    float scale;
    if (D_00474338 != mode) {
        D_00474338 = mode;
        D_003F94D8 |= 1;
    }
    switch (mode) {
    case 0:
        scale = -255.0f / (fogFar - fogNear);
        D_003F6C88 = scale;
        D_003F6C8C = 255.0f - scale * fogNear;
        break;
    case 1:
    case 2:
        D_003F6C88 = density;
        D_003F6C8C = density;
        break;
    case 3:
        break;
    }
    func_0023F0C0();
}

extern "C" void func_0023F270(s64 value)
{
    D_0047C420->_120 = value;
    D_003F94D8 |= 0x40;
    D_0047C4E8 |= 0x1000000000LL;
}

extern "C" void func_0023F2B0(int on)
{
    D_0047C420->_130b0 = on;
    D_003F94D8 |= 0x40;
    D_0047C4E8 |= 0x4000000000LL;
}

extern "C" int func_0023F310(int on, const igVec4f* color)
{
    if (on) {
        int* p = (int*)D_0047A5A4->_30;
        p[0] = D_003F6CC0;
        p[1] = D_003F6CC4;
        p[2] = D_003F6CC8;
        p[3] = D_003F6CCC;
        p[4] = D_003F6CD0;
        p[5] = D_00474388;
        p[6] = D_00474388;
        p[7] = D_003F6CD8;
        ((float*)p)[8] = color->x;
        ((float*)p)[9] = color->y;
        ((float*)p)[10] = color->z;
        ((float*)p)[11] = color->w;
        D_0047A5A4->_30 = (unsigned int)p + 0x30;
        if (!(D_0047A5A4->_30 < D_0047A5A4->_28)) {
            if (D_0047A4D0) {
                func_00244560();
            } else {
                func_00244ED0(1);
            }
        }
    }
    D_00474330 = on;
    D_003F94D8 |= 0x11;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F440);

extern "C" void func_0023F750(void* source, void* matrices, float* weights, unsigned char* indices, int weightCount)
{
    D_00474390 = source;
    D_00474398 = matrices;
    D_004743A0 = weights;
    D_004743A8 = indices;
    D_004743B0 = weightCount;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F9E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023FB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023FC10);

extern s64 D_004743B8;
extern "C" void func_0023F780(int count);
extern "C" void func_0023F880(int count, void* dest);
extern "C" void func_0023F9E0(int count, void* dest);
extern "C" void func_0023FB10(int count, void* dest);
extern "C" void func_0023FC10(int count, void* dest);

extern "C" int func_0023FCC0(int count, int weightCount, void* dest, int matrixCount)
{
    if (weightCount == 4) {
        D_004743B8 += count;
    }
    switch (weightCount) {
    case 1:
        func_0023FC10(count, dest);
        break;
    case 2:
        func_0023FB10(count, dest);
        break;
    case 3:
        func_0023F9E0(count, dest);
        break;
    case 4:
        func_0023F880(count, dest);
        break;
    default:
        func_0023F780(count);
        break;
    }
    return count;
}

extern "C" void func_0023FD90(int a, int b)
{
    if (D_003F6CE0 != a || D_003F6CE8 != b) {
        D_003F94D8 |= 0x81;
    }
    D_003F6CE0 = a;
    D_003F6CE8 = b;
}

extern "C" void func_0023FDE0(int value)
{
    D_004743D8 = value;
}

extern "C" void func_0023FDF0(int value)
{
    D_004743D0 = value;
}

extern "C" void func_0023FE00(void* data, int count)
{
    D_004743C0 = data;
    D_004743C8 = count;
    D_003F94D8 |= 0xA0;
}

#ifdef NON_MATCHING
extern "C" void func_0023FE30()
{
    unsigned int flags = D_004742F0[D_0047A9D0];
    if (((flags >> 9) & 1) && (D_003F94D8 & 0x20) && !((flags >> 22) & 1)) {
        if (D_004743C0 == 0) {
            return;
        }
        unsigned int cur = D_0047A5A4->_30;
        if (D_0047A5A4->_24 < cur + D_004743C8 * 64 + 0x30) {
            func_0025BE80();
            cur = D_0047A5A4->_30;
        }
        int* p = (int*)cur;
        unsigned int n = D_004743C8;
        unsigned int blocks = ((n - 1) >> 6) + 1;
        D_003F6CF0._h = blocks + n * 4;
        p[0] = D_003F6CF0._w;
        p[1] = D_003F6CF4;
        p[2] = D_003F6CF8;
        p[3] = D_003F6CFC;
        int addr = D_003F9500;
        __int128* src = (__int128*)D_004743C0;
        __int128* q = (__int128*)(cur + 0x10);
        while (blocks != 0) {
            unsigned int cnt;
            if (n < 64) {
                cnt = n;
            } else {
                cnt = 64;
            }
            unsigned int qw = cnt * 4;
            D_003F6D00._h = addr;
            D_003F6D02[0] = qw;
            __int128* s = src;
            unsigned int i = 0;
            ((int*)q)[0] = D_003F6D08;
            ((int*)q)[1] = D_004743E0;
            ((int*)q)[2] = D_004743E0;
            ((int*)q)[3] = D_003F6D00._w;
            q++;
            while (i < cnt) {
                q[0] = s[0];
                q[1] = s[1];
                q[2] = s[2];
                q[3] = s[3];
                i++;
                s += 4;
                q += 4;
            }
            n -= cnt;
            blocks--;
            addr += qw;
            src += qw;
        }
        D_0047A5A4->_30 = (unsigned int)q;
        if (!(D_0047A5A4->_30 < D_0047A5A4->_28)) {
            if (D_0047A4D0) {
                func_00244560();
            } else {
                func_00244ED0(1);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023FE30);
#endif

extern "C" void func_00240080(int value)
{
    D_004743E8 = value;
}

extern "C" void func_00240090(int on)
{
    D_004743F0 = on ? 2 : 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_002400B0);

extern "C" void func_00240350(int addr, int width)
{
    s64 r100;
    s64 r160;
    s64 r138;
    s64 r170;
    s64 r0A0;
    r0A0 = D_0047C420->_0A0;
    r138 = D_0047C420->_138;
    r170 = D_0047C420->_170;
    r160 = D_0047C420->_160;
    r100 = D_0047C420->_100;
    D_0047C420->_100s._106x = D_0047A492 - 1;
    D_0047C420->_100s._104x = 0;
    D_0047C420->_100s._102x = D_0047A490 - 1;
    D_0047C420->_100s._100x = 0;
    D_0047C420->_160s._164 = 0;
    D_0047C420->_170s._174b0 = 0;
    {
        Ps2DrawCtx* c = D_0047C420;
        c->_0A0 = 0;
        c->_000b0 = 6;
    }
    {
        Ps2DrawCtx* c = D_0047C420;
        c->_138 = 0;
        c->_138s._13Ab0 = 1;
    }
    D_0047C420->_138s._13Ab1 = 1;
    D_0047C420->_008 = addr;
    D_0047C420->_009 = addr >> 8;
    D_0047C420->_00A = addr >> 16;
    D_0047C420->_00B = addr >> 24;
    D_0047C420->_060 = D_0047C420->_088;
    D_0047C420->_062 = (D_0047A492 << 4) + D_0047C420->_08C;
    D_0047C420->_064 = width;
    D_0047C420->_028 = (D_0047A490 << 4) + D_0047C420->_088;
    D_0047C420->_02A = D_0047C420->_08C;
    D_0047C420->_02C = width;
    func_0024DB90(9, D_003F6D30, 0);
    func_00244ED0(2);
    {
        Ps2DrawCtx* c = D_0047C420;
        c->_0A0 = r0A0;
        c->_138 = r138;
        c->_170 = r170;
        c->_160 = r160;
        c->_100 = r100;
    }
}

#ifdef NON_MATCHING
extern "C" void func_002405C0(int w, int y, int width)
{
    int y0;
    int wd;
    int h;
    int x0;
    x0 = (int)D_0047D8B0;
    y0 = (int)D_0047D8B4;
    h = (int)D_0047D8BC;
    wd = (int)D_0047D8B8;
    if (D_004743F0 != 0) {
        if (D_004743F8 == 0) {
            x0 = 0;
            y0 = 0;
            wd = 0x280;
            h = 0x1C0;
        } else if (D_004743F8 == 1) {
            x0 = 0xA0;
            y0 = 0x70;
            wd = 0x140;
            h = 0xE0;
        } else {
            x0 = 0x11E;
            y0 = 0xC6;
            wd = 0x35;
            h = 0x25;
        }
    }
    if (w < wd && x0 == 0 && y0 == 0 && wd % w == 0) {
        int bot;
        int top;
        int n;
        n = wd / w;
        top = (y - y0) << 4;
        bot = (y - y0 - h) << 4;
        int i;
        for (i = 0; i < n; i++) {
            D_0047C420->_060 = D_0047C420->_088 + ((w * i) << 4);
            D_0047C420->_062 = D_0047C420->_08C + top;
            D_0047C420->_064 = width;
            D_0047C420->_028 = D_0047C420->_088 + ((w + w * i) << 4);
            D_0047C420->_02A = D_0047C420->_08C + bot;
            D_0047C420->_02C = width;
            func_0024D4D0(2, D_003F6D58);
        }
    } else {
        D_0047C420->_060 = D_0047C420->_088 + (x0 << 4);
        D_0047C420->_062 = D_0047C420->_08C + ((y - y0) << 4);
        D_0047C420->_064 = width;
        D_0047C420->_028 = D_0047C420->_088 + ((x0 + wd) << 4);
        D_0047C420->_02A = D_0047C420->_08C + ((y - y0 - h) << 4);
        D_0047C420->_02C = width;
        func_0024D4D0(2, D_003F6D58);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_002405C0);
#endif

extern "C" void func_00240830()
{
    D_00474408 = 0;
    D_00474400 = 0x400000;
    func_00258E80(3, &D_00474408);
}

extern "C" Ps2VramBlock* func_00240860(Ps2ListNode* node)
{
    return node->_0C;
}

static inline Ps2ListNode* Ps2ListPop()
{
    Ps2ListNode* node;
    if (D_00474408 == NULL) {
        func_00258E80(3, &D_00474408);
    }
    node = D_00474408;
    D_00474408 = node->_next;
    node->_08 = 0;
    return node;
}

extern "C" Ps2ListNode* func_00240870(int kind, int arg1, int arg2, void* data)
{
    int h;
    int w;
    int psm;
    Ps2ListNode* node;
    switch (arg2) {
    case 0:
    case 2:
    case 10:
        break;
    default:
        return NULL;
    }
    switch (kind) {
    case 0:
        w = 8;
        h = 2;
        psm = 13;
        break;
    case 1:
        h = w = 16;
        psm = 14;
        break;
    default:
        return NULL;
    }
    node = Ps2ListPop();
    node->_08 = data;
    node->_kind = kind;
    node->_fmt = arg1;
    node->_mode = arg2;
    node->_0C = func_0025FE20((int)node->_08, w, h, psm, 0);
    if (node->_0C != NULL) {
        node->_0C->_2C = node;
    }
    return node;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240A10);

extern "C" void func_00240CE0(Ps2ListNode* node)
{
    node->_next = D_00474408;
    node->_0C = 0;
    D_00474408 = node;
    node->_08 = 0;
}

extern int D_00474414;
extern int D_00474418[];
extern int D_0047441C;
extern char D_003F6D60[];
extern char vu1_entry_UCODE_BEGIN[];
extern "C" unsigned int strlen(const char* s);
extern "C" int func_00261340(int a, int b);
extern "C" void func_002413E0(int a);
extern "C" void func_002613D0();
extern "C" void func_002570B0();
extern "C" void func_00240D00(int a, int b)
{
    int i;
    int j;
    int len;
    D_00474410[0] = 0;
    D_00474414 = 0;
    D_00474418[0] = 0x200;
    D_0047441C = 0x800;
    i = 0;
    do {
        D_00474420[i]._08 = -1;
        i++;
    } while (i < 0x180);
    D_0047A420 = -1;
    len = strlen(D_003F6D60);
    for (j = 0; j < len; j++) {
        if (D_003F6D60[j] == '.') {
            D_003F6D60[j] = '\n';
        }
    }
    if (a && func_00261340(b, (int)vu1_entry_UCODE_BEGIN)) {
        func_002413E0(a);
        func_002613D0();
        func_002570B0();
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240E00);

extern "C" int func_00240FA0(int a);
extern "C" void func_00240E00(int which);
extern "C" void func_0025AF30();
extern "C" int func_00240E90(int* a, int* b, int na, int nb)
{
    int i;
    int result = 1;
    for (i = 0; i < na; i++) {
        if (!func_00240FA0(a[i])) {
            break;
        }
    }
    if (i != na) {
        func_00240E00(1);
        func_0025AF30();
        result = 0;
        for (i = 0; i < na; i++) {
            if (!func_00240FA0(a[i])) {
                return -1;
            }
        }
        for (i = 0; i < nb; i++) {
            if (!func_00240FA0(b[i])) {
                return -1;
            }
        }
    }
    return result;
}

#ifdef NON_MATCHING
union Ps2DmaAddr { int _w; struct { unsigned int addr : 31; unsigned int spr : 1; } _b; };
extern Ps2Sched* D_0047A5A0[];
extern int D_003F8C20;
extern int D_003F8C24;
extern int D_003F8C28;
extern int D_003F8C2C;
extern Ps2VifWord D_003F8C30;
extern Ps2DmaAddr D_003F8C34;
extern int D_003F8C38;
extern int D_003F8C3C;
extern int D_003F8C40;
extern Ps2VifWord D_003F8C48;
extern unsigned char D_003F8C4A[];
extern int D_003F8C50;
extern int D_0047A428;
extern "C" int func_00240FA0(int index)
{
    Ps2Slot64* slot = &D_00474420[index];
    unsigned int flags = slot->_0C;
    if (flags & 1) {
        return 1;
    }
    unsigned int mode = slot->_28;
    int dual = (mode & 1) != 0;
    int base = D_00474410[dual];
    if (mode & 2) {
        slot->_0C = flags | 1;
        Ps2Slot64* parent = slot->_18;
        if (!(parent->_0C & 1)) {
            slot->_20 = base + ((slot->_14 - parent->_14) >> 3);
            slot = slot->_18;
        } else {
            slot->_20 = parent->_20 + ((slot->_14 - parent->_14) >> 3);
        }
    }
    if (!(slot->_0C & 1)) {
        int n = slot->_08;
        D_00474410[dual] += n;
        if (D_00474418[dual] < D_00474410[dual]) {
            return 0;
        }
        unsigned int addr = slot->_14;
        slot->_20 = base;
        int* p = (int*)D_0047A5A0[dual]->_30;
        while (n > 0) {
            int cnt = 0x100;
            if (n < 0x100) {
                cnt = n;
            }
            D_003F8C4A[0] = cnt;
            D_003F8C30._h = cnt >> 1;
            n -= cnt;
            D_003F8C48._h = base;
            D_003F8C34._b.addr = addr;
            addr += cnt * 8;
            base += cnt;
            p[0] = D_003F8C20;
            p[1] = D_003F8C24;
            p[2] = D_003F8C28;
            p[3] = D_003F8C2C;
            p[4] = D_003F8C50;
            p[5] = D_003F8C40;
            p[6] = D_0047A428;
            p[7] = D_003F8C48._w;
            p += 8;
            p[0] = D_003F8C30._w;
            p[1] = D_003F8C34._w;
            p[2] = D_003F8C38;
            p[3] = D_003F8C3C;
            p += 4;
        }
        D_0047A5A0[dual]->_30 = (unsigned int)p;
        if (!(D_0047A5A0[dual]->_30 < D_0047A5A0[dual]->_28)) {
            if (D_0047A4D0) {
                func_00244560();
            } else {
                func_00244ED0(dual);
            }
        }
        slot->_0C |= 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240FA0);
#endif

extern "C" int func_00241230(int i)
{
    return D_00474440[i]._00;
}

#ifdef NON_MATCHING
extern "C" void func_00241250(int a, int b)
{
    D_00474438[a]._00 = (int)&D_00474420[b];
    D_0047443C[a]._00 = 0;
    D_00474448[a]._00 |= 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00241250);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_002412A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_002413E0);
