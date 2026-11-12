#include "common.h"
#include "alchemy/ps2layer.h"
#include "alchemy/igMemoryPool.h"

struct Ps2FracLo { unsigned short lo : 1; unsigned short exp : 15; };
struct Ps2FracHi { unsigned short mant : 15; unsigned short hi : 1; };
struct Ps2VifCmd { unsigned char cmd : 7; unsigned char irq : 1; };
union Ps2VifCode { int _w; unsigned short _imm; };
extern Ps2FracLo D_0047A434;
extern Ps2FracHi D_0047A436;
extern unsigned int D_0047A8C8;
extern int D_003F8C60;
extern int D_003F8C64;
extern int D_003F8C68;
extern int D_003F8C6C;
extern int D_003F8C70;
extern Ps2VifCode D_003F8C78;
extern unsigned char D_003F8C7A[];
extern Ps2VifCmd D_003F8C7B[];
extern int D_0047A448;
extern int D_0047A4D0;
extern "C" void func_00244560();
extern "C" void func_00244ED0(int a);
extern "C" unsigned short* func_00241EB0(unsigned short* p);

extern char D_0047A760[];
extern char D_0046EA90;
extern int D_0047A560;
extern "C" int func_00245ED0(int ch);
extern "C" void func_00246090(int ch);

extern int D_0047A420;
extern volatile int D_0047EC40;
extern volatile int D_0047EC48;

extern short D_0047A490;
extern short D_0047A492;
extern short D_0047A498;

struct Ps2NameSlot { char* _00; int _pad[15]; };
struct Ps2RegPair { int reg[2]; };
struct Ps2DrawRegs { char _00[0x88]; short _88; char _8A[2]; short _8C; char _8E[2]; short _90; char _92[2]; short _94; char _96[0xCD]; unsigned char _163; unsigned int _164; char _168[3]; unsigned char _16B; unsigned int _16C; char _170[3]; unsigned char _173; };
struct Ps2Sched { s64 _00; char _08[0x18]; int _20; char _24[4]; unsigned int _28; char _2C[4]; int _30; char _34[0xC]; unsigned char _40b0 : 1; unsigned char _40b1 : 1; };
extern Ps2Sched* D_0047A5A4;
extern Ps2DrawRegs* D_0047C420;
extern Ps2RegPair D_003F8D00;
extern int D_003F8C90;
extern short D_0047A49C;
extern char D_0043B030[];
extern "C" int printf(const char* fmt, ...);
extern "C" unsigned int strlen(const char* s);
extern "C" char* strcpy(char* dst, const char* src);
extern "C" void func_00245DA0(int a, int (*fn)(s64), s64 c);
struct Ps2Node18 { s64 _00; int _08; int _0C; int _10; Ps2Node18* _next; int _18; unsigned char _1Cb0 : 1; unsigned char _1Cb1 : 1; unsigned char _1Cb2 : 1; char _1D[0x1B]; };

struct Ps2Frac { unsigned short lo : 1; unsigned short exp : 15; unsigned short mant : 15; unsigned short hi : 1; };
extern Ps2Frac D_0047A430[];
struct Ps2Item { s64 _00; int _08; Ps2Item* _0C; int (*_10)(s64 arg); };
struct Ps2Link { int _00; Ps2Link* _04; int (*_08)(int); int _0C; };
struct Ps2DmaTag { unsigned int qwc : 16; unsigned int pad : 10; unsigned int pce : 2; unsigned int id : 3; unsigned int irq : 1; unsigned int addr; int _08[2]; };
struct Ps2Chan { s64 _00; s64 _08; Ps2Item* _10; Ps2Item* _14; Ps2Link* _18; void* _1C; Ps2DmaTag* _20; Ps2DmaTag* _24; Ps2DmaTag* _28; Ps2DmaTag* _2C; Ps2DmaTag* _30; int _34; int _38; int _3C; unsigned char _40b0 : 1; unsigned char _40b1 : 1; unsigned char _40b2 : 1; unsigned char _40b3 : 1; unsigned char _40b4 : 1; unsigned char _40b5 : 1; };
extern Ps2Chan* D_0047A600[];
extern Ps2Chan* D_0047A5A0[];
extern "C" int DIntr(void);
extern "C" int EIntr(void);
extern Ps2Item* D_0047A858;
extern int D_003F8C80;
extern char D_0043B290[];
extern "C" void func_00244CB0(Ps2Node18* node);
extern "C" int func_00246380(s64 value);
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

struct Ps2Slot64q { s64 _00; int _pad[9]; char* _2C; int _30[4]; };
extern "C" int strcmp(const char* a, const char* b);
extern Ps2Slot64q D_00474420[];
struct Ps2Slot64c { int _00; int _pad[15]; };
extern Ps2Slot64c D_00474444[];
extern Ps2Slot64c D_00474448[];

struct Ps2Slot64b { int _00; int _pad[15]; };
extern Ps2NameSlot D_0047444C[];
extern Ps2Slot64b D_0047442C[];
extern int D_0047A450;
extern int D_0047A458;
extern int D_0047A4C8;
extern short D_0047A49A;
extern int D_0047A4AC;
extern int D_003F8C88;
extern Ps2Node18* D_0047A4D8;
extern Ps2Link* D_0047A860;
extern int D_0047D508;

extern "C" void func_00241750(int i, const char* name)
{
    Ps2NameSlot* s = &D_0047444C[i];
    s->_00 = (char*)func_0018BD90(strlen(name) + 1, 4);
    if (s->_00) {
        strcpy(s->_00, name);
    }
}

extern "C" char* func_002417C0(int i)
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

extern "C" int func_00241840(const char* name)
{
    int found = -1;
    int i;
    for (i = 0; i <= D_0047A420; i++) {
        if (strcmp(D_00474420[i]._2C, name) == 0) {
            found = i;
            break;
        }
    }
    return found;
}

extern "C" int func_002418C0(s64 id, int* out)
{
    Ps2Slot64q* slot;
    int i;
    int n = 0;
    for (i = 0; i <= D_0047A420; i++) {
        slot = &D_00474420[i];
        if (id == slot->_00) {
            n++;
            out[((unsigned int)slot->_pad[8] & 0xFFFF0000) >> 16] = i;
        }
    }
    return n;
}

#ifdef NON_MATCHING
extern "C" int func_00241930(int count, int i)
{
    int found = 0;
    for (; i <= D_0047A420; i++) {
        unsigned int j;
        s64 bits;
        int n;
        n = 0;
        j = 0;
        bits = D_00474420[i]._00;
        do {
            if (bits & 1) {
                n++;
            }
            j++;
            bits >>= 1;
        } while (j < 32);
        if (n == count) {
            found = i;
            break;
        }
    }
    return found;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241930);
#endif

extern "C" void func_002419A0()
{
    char** p;
    int i;
    for (i = 0; i <= D_0047A420; i++) {
        p = &D_00474420[i]._2C;
        if (*p) {
            func_0018BDD0(*p, 4);
            *p = 0;
        }
    }
}

extern "C" void func_00241A10(int i, int lo, int mant, int exp)
{
    Ps2Frac* e = &D_0047A430[i];
    e->lo = lo;
    e->exp = exp;
    e->mant = mant;
}

extern "C" int func_00241A80(int i, int* out)
{
    Ps2Frac* e = &D_0047A430[i];
    int nz = e->lo + e->mant;
    *out = (0x96 - e->exp) << 23;
    return nz != 0;
}

#ifdef NON_MATCHING
extern "C" void func_00241AD0(int i, int* out)
{
    Ps2Frac* e = &D_0047A430[i];
    if ((e->exp + (e->lo + e->mant)) / 8) {
        *out = (1 << (23 - e->exp)) + (e->lo ? 1 << e->mant : 0);
    } else {
        *out = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241AD0);
#endif

extern int D_003F6CE0;

extern "C" int func_00241B60(int i)
{
    Ps2Frac* e = &D_0047A430[i];
    int size = (e->exp + (e->lo + e->mant)) / 8;
    switch (i) {
    case 0:
    case 1:
        size = size == 0 ? 12 : size * 3;
        break;
    case 2:
        size = size == 0 ? 8 : size * 2;
        break;
    case 3:
        size = size == 0 ? D_003F6CE0 * 4 : size * D_003F6CE0;
        break;
    case 4:
        break;
    }
    return size;
}

#ifdef NON_MATCHING
extern "C" void func_00241C40()
{
    int* p = (int*)D_0047A5A4->_30;
    int v[5];
    func_00241AD0(0, &v[0]);
    func_00241AD0(1, &v[1]);
    func_00241AD0(2, &v[2]);
    func_00241AD0(3, &v[3]);
    func_00241AD0(4, &v[4]);
    unsigned int flags = D_0047A8C8;
    if (!(flags & 0x21)) {
        v[1] = 0;
    }
    if (!(flags & 0x24)) {
        v[2] = 0;
    }
    if (!(flags & 0x28)) {
        v[3] = 0;
    }
    if (!(flags & 0xE0)) {
        v[4] = 0;
    }
    p[0] = D_003F8C60;
    p[1] = D_003F8C64;
    p[2] = D_003F8C68;
    p[3] = D_003F8C6C;
    D_003F8C78._imm = 30;
    D_003F8C7A[0] = 1;
    D_003F8C7B[0].cmd = 0x6C;
    p[4] = D_003F8C70;
    p[5] = D_0047A448;
    p[6] = D_0047A448;
    p[7] = D_003F8C78._w;
    ((float*)p)[8] = v[0];
    if (D_0047A436.mant + D_0047A434.exp) {
        ((float*)p)[9] = v[1];
    } else {
        ((float*)p)[9] = v[4];
    }
    ((float*)p)[10] = v[2];
    ((float*)p)[11] = v[3];
    D_0047A5A4->_30 = (int)p + 0x30;
    if (!(D_0047A5A4->_30 < D_0047A5A4->_28)) {
        if (D_0047A4D0) {
            func_00244560();
        } else {
            func_00244ED0(1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241C40);
#endif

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

extern "C" int func_00241F60(unsigned short* p)
{
    int saved = D_003FCC40;
    int n = 0;
    D_003FCC40 = 1;
    while (p != NULL) {
        n += *p + 1;
        p = func_00241EB0(p);
    }
    D_003FCC40 = saved;
    return n;
}

extern "C" void func_00241FD0()
{
}

extern "C" void func_00241FE0(int on)
{
    int value = on != 0;
    D_0047A4C8 = value;
    D_0047A49A = value;
}

#ifdef NON_MATCHING
extern "C" void func_00242000(int mode)
{
    switch (mode) {
    case 1:
    case 2:
        D_003F8C90 = mode;
        break;
    default:
        printf(D_0043B030, mode);
        break;
    }
    D_0047A49C = D_003F8C90;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00242000);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00242060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00243060);

extern "C" void func_00243B20(short a, short b)
{
    Ps2RegPair regs = D_003F8D00;
    D_0047C420->_88 = a;
    D_0047C420->_8C = b;
    D_0047C420->_90 = a;
    D_0047C420->_94 = b;
    func_0024D4D0(2, regs.reg);
}

extern "C" void func_00243B90(int* w, int* h, int* x, int* y)
{
    *w = D_0047A490;
    *h = D_0047A492;
    if (D_0047A49A == 0 && D_0047A498 > 0) {
        *h *= 2;
    }
    if (x) {
        *x = D_0047C420->_163 & 0x3F;
    }
    if (y) {
        *y = D_0047C420->_173 & 0xF;
    }
}

extern "C" void func_00243C10(int* out)
{
    *out = D_0047A4AC;
}

#ifdef NON_MATCHING
extern int D_003F94D8;
extern int D_0047A9D0;
extern s64 D_0047C4E8;
extern int D_0047C6F8;

extern "C" void func_00243C20(int r, int g, int b, int a)
{
    if (D_0047A9D0 == 0) {
        switch (D_0047C420->_163 & 0x3F) {
        case 0:
        case 1:
            D_0047C420->_164 = (r ? 0 : 0xFF) | (g ? 0 : 0xFF00) | (b ? 0 : 0xFF0000) | (a ? 0 : 0xFF000000);
            break;
        case 10:
        case 2:
            D_0047C420->_164 = (r ? 0 : 0xF8) | (g ? 0 : 0xF800) | (b ? 0 : 0xF80000) | (a ? 0 : 0x80000000);
            break;
        }
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x100000000000LL;
        if (D_0047C6F8) {
            D_0047C420->_16C = D_0047C420->_164;
            D_003F94D8 |= 0x40;
            D_0047C4E8 |= 0x200000000000LL;
        }
    } else {
        switch (D_0047C420->_16B & 0x3F) {
        case 0:
        case 1:
            D_0047C420->_16C = (r ? 0 : 0xFF) | (g ? 0 : 0xFF00) | (b ? 0 : 0xFF0000) | (a ? 0 : 0xFF000000);
            break;
        case 2:
        case 10:
            D_0047C420->_16C = (r ? 0 : 0x1F) | (g ? 0 : 0xF800) | (b ? 0 : 0xF80000) | (a ? 0 : 0x80000000);
            break;
        }
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x200000000000LL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00243C20);
#endif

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

extern "C" Ps2Node18* func_00244120()
{
    Ps2Node18* node;
    if (!D_0047A4D8) {
        func_00258E80(13, &D_0047A4D8);
    }
    node = D_0047A4D8;
    D_0047A4D8 = node->_next;
    node->_00 = 0;
    node->_18 = 0;
    node->_1Cb1 = 1;
    node->_1Cb2 = 0;
    return node;
}

extern "C" void func_002441B0()
{
    D_0047A4D8 = 0;
    func_00258E80(13, &D_0047A4D8);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002441D0);

union Ps2DmaTagHi { unsigned int _w; struct { unsigned int addr : 31; unsigned int spr : 1; } _b; };

#ifdef NON_MATCHING
struct Ps2Batch { char _00[0x1C]; unsigned char _1Cb0 : 1; unsigned char _1Cb1 : 1; unsigned char _1Cb2 : 1; char _1D[3]; unsigned int _20; int _24; int _28; int _2C; short _30; short _32; };
extern Ps2Batch* D_0047A540;
extern unsigned int D_004742F0[];
extern s64 D_0047A8F0;
extern s64 D_0047A8F8;
extern Ps2Sched* D_0047A4E0;
extern int D_003F94E0;
extern int D_004743C8;
extern int D_0047A8E0;
extern int D_0047A8D0;
extern unsigned int D_003F8D40;
extern unsigned int D_003F8D44;
extern unsigned int D_003F8D48;
extern unsigned int D_003F8D4C;
extern Ps2Node18* D_0047A538;
extern unsigned int D_0047A520;
extern "C" void* func_0018BE10(void* block, unsigned int size, int tag);

extern "C" void func_00244350()
{
    unsigned int bit = (D_004742F0[D_0047A9D0] >> 27) & 1;
    if (D_0047A4D0) {
        unsigned int size;
        Ps2Node18* node;
        unsigned int* pkt;
        unsigned int p;
        Ps2Batch* b = D_0047A540;
        b->_2C = D_003F94E0;
        b->_1Cb0 = D_0047A8E0;
        b->_24 = D_0047A8F0 - b->_24;
        b->_28 = D_0047A8F8 - b->_28;
        if (D_0047A8C8 & 0x10) {
            b->_30 = D_003F6CE0;
            b->_32 = D_004743C8;
        } else {
            b->_30 = 0;
            b->_32 = 0;
        }
        b->_1Cb2 = bit;
        b->_20 = D_0047A8C8;
        D_0047A8D0 = 0;
        D_0047A8C8 &= ~0x20;
        D_003F94D8 |= 0x90;
        pkt = (unsigned int*)D_0047A520;
        pkt[0] = D_003F8D40;
        pkt[1] = D_003F8D44;
        pkt[2] = D_003F8D48;
        pkt[3] = D_003F8D4C;
        node = D_0047A538;
        node->_10 = (int)(pkt + 4);
        D_0047A4D0 = 0;
        D_0047A5A4 = D_0047A4E0;
        size = node->_10 - node->_0C;
        p = (unsigned int)func_0018BE10((void*)node->_0C, size, 9);
        if (p != node->_0C) {
            Ps2Node18* prev = (Ps2Node18*)node->_18;
            if (prev) {
                ((Ps2DmaTagHi*)(prev->_10 - 12))->_b.addr = p;
            }
        }
        node->_0C = p;
        node->_10 = p + size;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244350);
#endif

#ifdef NON_MATCHING
extern Ps2Node18* D_0047A538;
extern unsigned int D_0047A520;
extern unsigned int D_0047A510;
extern unsigned int D_0047A514;
extern unsigned int D_0047A518;
extern unsigned int D_0047A51C;
extern char D_0047A4F0[];
extern unsigned int D_003F8D50;
extern Ps2DmaTagHi D_003F8D54;
extern unsigned int D_003F8D58;
extern unsigned int D_003F8D5C;
extern "C" void* memset(void* dst, int c, unsigned int n);

extern "C" void func_00244560()
{
    Ps2Node18* prev = D_0047A538;
    D_0047A538 = func_00244120();
    Ps2Node18* node = D_0047A538;
    unsigned int* pkt;
    node->_next = NULL;
    node->_18 = (int)prev;
    node->_00 = 0;
    prev->_next = node;
    pkt = (unsigned int*)D_0047A520;
    memset(D_0047A4F0, 0, 0x48);
    D_0047A510 = (unsigned int)func_0018BD90(0x8000, 9);
    D_0047A520 = D_0047A510;
    D_0047A514 = D_0047A510 + 0x7FF0;
    D_0047A518 = D_0047A514 - 0x1400;
    D_0047A51C = D_0047A518;
    node->_0C = D_0047A510;
    D_003F8D54._b.addr = D_0047A510;
    pkt[0] = D_003F8D50;
    pkt[1] = D_003F8D54._w;
    pkt[2] = D_003F8D58;
    pkt[3] = D_003F8D5C;
    prev->_10 = (int)(pkt + 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244560);
#endif

extern "C" int func_00244690(short* p)
{
    return p[0x18];
}

extern "C" short func_002446A0(short* p)
{
    return p[0x19];
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002446B0);

struct Ps2Frame { char _00[0x30]; int _30; int _34; int _38; int _3C; char _40[0x180]; };
extern Ps2Frame D_0047A9E0[];
extern int D_003F8D90;
extern "C" int func_00244BE0(Ps2Node18* node)
{
    int found = 0;
    int* p;
    int n;
    Ps2Frame* f;
    do {
        for (p = (int*)node->_0C; (unsigned int)p < (unsigned int)node->_10; p++) {
            if (p[0] == D_003F8D90 && p[2] == 0x1234) {
                n = p[1];
                if (n == p[3] && n < 16) {
                    n = (n > 1) ? n - 1 : 0;
                    f = &D_0047A9E0[n];
                    if (p[12] == 7) {
                        p[10] = f->_38;
                        p[11] = f->_3C;
                    } else {
                        p[10] = f->_30;
                        p[11] = f->_34;
                    }
                    found = 1;
                }
            }
        }
        node = node->_next;
    } while (node);
    return found;
}

extern "C" void func_00244CB0(Ps2Node18* node)
{
    if (node->_next) {
        func_00244CB0(node->_next);
    }
    func_0018BDD0((void*)node->_0C, 9);
    func_00244100(node);
}

/* The render-list handle igPsx2VertexStream keeps in its int field (alch165). */
extern "C" void func_00244D00(int handle)
{
    Ps2Node18* node = (Ps2Node18*)handle;
    func_00246550(1, node->_00);
    if (node->_1Cb1) {
        func_00244CB0(node);
    }
}

/* The render-list handle (igPsx2VertexStream::_renderListHandle, an int field): bytes in the chain. */
extern "C" int func_00244D50(int handle)
{
    Ps2Node18* node = (Ps2Node18*)handle;
    int total = node->_10 - node->_0C;
    while ((node = node->_next) != 0) {
        total -= 0x10;
        total += node->_10 - node->_0C;
    }
    return total;
}

/* The stream base of a render-list handle (igPsx2VertexStream::_stream, a raw ref). */
extern "C" void* func_00244D90(int handle)
{
    Ps2Node18* node = (Ps2Node18*)handle;
    return (void*)node->_0C;
}

/* Copies the handle's chain into dst, each later chunk over the previous one's 16-byte tail; returns the bytes. */
extern "C" int func_00244DA0(int handle, unsigned char* dst)
{
    int len;
    int total;
    Ps2Node18* node = (Ps2Node18*)handle;
    total = node->_10 - node->_0C;
    memcpy(dst, (void*)node->_0C, total);
    dst += total;
    while ((node = node->_next) != 0) {
        dst -= 0x10;
        total -= 0x10;
        len = node->_10 - node->_0C;
        memcpy(dst, (void*)node->_0C, len);
        dst += len;
        total += len;
    }
    return total;
}

/* A copy of the handle's 0x38-byte header (igPsx2VertexStream::_dmaBufferStruct, unsigned char*). */
extern "C" unsigned char* func_00244E30(int handle)
{
    Ps2Node18* node = (Ps2Node18*)handle;
    unsigned char* copy = (unsigned char*)func_0018BD90(0x38, 9);
    memcpy(copy, node, 0x38);
    return copy;
}

/* Rebuilds a handle from a saved buffer and header (_dmaBuffer, _dmaBufferStruct); returns the int handle. */
extern "C" int func_00244E80(unsigned char* buffer, unsigned char* header)
{
    Ps2Node18* node = (Ps2Node18*)header;
    int len = node->_10 - node->_0C;
    node->_00 = 0;
    node->_08 = 0;
    node->_0C = (int)buffer;
    node->_10 = (int)buffer + len;
    node->_next = 0;
    node->_18 = 0;
    node->_1Cb1 = 0;
    return (int)node;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002452B0);

extern "C" void func_002452B0(int ch, Ps2Chan* c);

extern "C" int func_002454F0(int ch)
{
    Ps2Chan* c = D_0047A600[0];
    if (c) {
        D_0047EC40 &= ~0x20;
        D_0047EC48 &= ~0x20;
        func_002452B0(ch, c);
    }
    asm("sync");
    asm("ei");
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002456F0);

extern "C" void func_00245890(Ps2Chan* c, int size, int b, int d)
{
    c->_1C = func_0018BD90(size * sizeof(Ps2DmaTag) + 0x7F, 0x13);
    c->_20 = (Ps2DmaTag*)((((unsigned int)c->_1C + 0x7F) & ~0x7F) | 0x30000000);
    c->_30 = c->_20;
    c->_24 = c->_20 + size - 1;
    c->_28 = c->_24 - b;
    c->_2C = c->_20 + d;
    c->_00 = 0;
    c->_10 = 0;
    c->_18 = 0;
    c->_40b0 = 0;
    c->_40b4 = 0;
    c->_40b5 = 0;
    c->_40b1 = 0;
    c->_40b3 = 0;
    c->_40b2 = 0;
    c->_3C = 0;
    c->_38 = 0;
    c->_08 = -1;
    c->_20->id = 7;
    c->_20->qwc = 0;
}

extern int D_003F8DF0[];
extern int D_0047A7C0[];
extern int D_0047A5D0[];
extern s64 D_0047A680[];
extern s64 D_0047A630[];
extern s64 D_0047A6E0[];
extern int D_0047A830[];
extern "C" int AddDmacHandler(int ch, int (*handler)(int), int next);
extern "C" int EnableDmac(int ch);
extern "C" int func_00245550(int ch);
extern "C" int func_002456F0(int ch);
extern "C" void func_00245A20(int ch)
{
    if (D_003F8DF0[ch] == -1) {
        D_003F8DF0[ch] = 20;
    }
    D_0047A7C0[ch] = -1;
    D_0047A5A0[ch] = 0;
    D_0047A5D0[ch] = 0;
    func_00258E80(ch, &D_0047A5A0[ch]);
    D_0047A680[ch] = -1;
    D_0047A630[ch] = -1;
    D_0047A6E0[ch] = 0;
    D_0047A600[ch] = D_0047A5A0[ch];
    D_0047A760[ch] = 1;
    if (ch == 1) {
        D_0047A830[ch] = AddDmacHandler(ch, func_00245550, 0);
    } else if (ch == 2) {
        D_0047A830[ch] = AddDmacHandler(ch, func_002456F0, 0);
    } else if (ch == 0) {
        D_0047A830[ch] = AddDmacHandler(ch, func_002454F0, 0);
    }
    EnableDmac(ch);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245BB0);

extern "C" void func_00245D50()
{
    D_0047A858 = 0;
    func_00258E80(7, &D_0047A858);
    if (D_003F8C80) {
        func_00246400(func_00246380, D_0043B290);
    }
}

#ifdef NON_MATCHING
extern "C" void func_00245DA0(int a, int (*fn)(s64), s64 c)
{
    Ps2Chan* ch = D_0047A5A0[a];
    Ps2Item* it;
    unsigned int status;
    if (!D_0047A858) {
        func_00258E80(7, &D_0047A858);
    }
    asm("mfc0 %0, $12\n\tsrl $6, %0, 16\n\tand %0, %0, $6" : "=r"(status) : : "$6");
    if (status & 1) {
        DIntr();
        it = D_0047A858;
        D_0047A858 = it->_0C;
        EIntr();
    } else {
        it = D_0047A858;
        D_0047A858 = it->_0C;
    }
    it->_10 = fn;
    it->_00 = c;
    it->_0C = ch->_10;
    if (!ch->_10) {
        ch->_14 = it;
    }
    ch->_10 = it;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245DA0);
#endif

extern "C" void func_00245E80(int i)
{
    Ps2Chan* c = D_0047A600[i];
    if (c->_10) {
        c->_14->_0C = D_0047A858;
        D_0047A858 = c->_10;
        c->_10 = 0;
    }
}

#ifdef NON_MATCHING
extern "C" int func_00245ED0(int ch)
{
    int ok = 1;
    Ps2Item* it;
    for (it = D_0047A600[ch]->_10; it; it = it->_0C) {
        ok &= it->_10(it->_00) ? 1 : 0;
        if (!ok) {
            break;
        }
    }
    return ok;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245ED0);
#endif

extern "C" void func_00245F50()
{
    D_0047A860 = 0;
    func_00258E80(8, &D_0047A860);
}

extern "C" void func_00245F70(int a, int (*fn)(int), int c)
{
    Ps2Chan* ch = D_0047A5A0[a];
    Ps2Link* l;
    unsigned int status;
    if (!D_0047A860) {
        func_00258E80(8, &D_0047A860);
    }
    asm("mfc0 %0, $12\n\tsrl $6, %0, 16\n\tand %0, %0, $6" : "=r"(status) : : "$6");
    if (status & 1) {
        DIntr();
        l = D_0047A860;
        D_0047A860 = l->_04;
        EIntr();
    } else {
        l = D_0047A860;
        D_0047A860 = l->_04;
    }
    l->_08 = fn;
    l->_0C = c;
    l->_04 = ch->_18;
    ch->_18 = l;
}

extern "C" void func_00246040(int ch)
{
    Ps2Link* next;
    Ps2Link* l;
    Ps2Chan* c;
    c = D_0047A600[ch];
    l = c->_18;
    while (l) {
        next = l->_04;
        l->_04 = D_0047A860;
        D_0047A860 = l;
        l = next;
    }
    c->_18 = 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00246090);

extern "C" void func_002462E0(int ch)
{
    Ps2Chan* c = D_0047A600[ch];
    if (D_0047A760[ch] && c->_40b0 && func_00245ED0(ch) && !D_0046EA90) {
        func_00246090(ch);
        if (ch == 1) {
            D_0047A560++;
        }
    }
}

extern "C" int func_00246380(s64 value)
{
    return D_0047D508;
}

#ifdef NON_MATCHING
extern "C" s64 func_00246390()
{
    Ps2Sched* s = D_0047A5A4;
    if (s->_40b1 != 1) {
        s->_40b1 = 1;
        func_00245DA0(1, func_00246380, 0);
    }
    return s->_00;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00246390);
#endif
