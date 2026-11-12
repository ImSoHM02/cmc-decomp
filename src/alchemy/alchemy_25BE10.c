#include "common.h"
#include "alchemy/ps2layer.h"
#include <stdio.h>
extern int D_003F8D34;
extern int D_003F8D38;
extern int D_0047D888;
extern "C" int DisableIntc(int cause);
extern "C" int RemoveIntcHandler(int cause, int handlerId);
extern "C" int DeleteSema(int sema);

extern int D_0047A4B0;
extern int D_0047A4B8;
extern short D_0047A490;
extern short D_0047A492;
extern int D_0047D728;
extern int D_0047D730;
extern int D_0047D670[];
extern "C" void func_002525C0();

struct Ps2Delta { int _00; int _04; Ps2Delta* _08; };
extern Ps2Delta* D_0047D880;
extern Ps2VramBlock* D_0047D6D0[];
extern "C" void func_0025F640(Ps2VramBlock* block);


extern int D_0047D600[];
extern unsigned int D_004742F0[];
extern s64 D_0047C6C0;

extern int D_0047A550;
extern int D_0047D764;
extern int D_0047D898;
extern int D_003FCB48;
extern char D_003F98F0[];
extern "C" int WaitSema(int sema);
extern "C" unsigned int strlen(const char* s);

struct Ps2SemaParam { int count; int max_count; int init_count; int wait_threads; unsigned int attr; unsigned int option; };
union Ps2GsReg { s64 _v; int _w[2]; short _h[4]; };
struct Ps2Clamp { u64 WMS : 2; u64 WMT : 2; u64 MINU : 10; u64 MAXU : 10; u64 MINV : 10; u64 MAXV : 10; u64 pad : 20; };
struct Ps2DrawMode { char _00[0x34]; unsigned char _34lo : 2; unsigned char _34b2 : 1; unsigned char _34b3 : 2; char _35[7]; unsigned char _3Clo : 2; unsigned char _3Cb2 : 1; unsigned char _3Cb3 : 2; char _3D[3]; Ps2Clamp _40; Ps2Clamp _48; char _50[0x18]; unsigned short _68b0 : 1; unsigned short _68b1 : 1; unsigned short _68b2 : 3; unsigned short _68b5 : 1; unsigned short _68b6 : 3; unsigned short _68b9 : 7; unsigned char _6Alo : 3; unsigned char _6Ab3 : 2; char _6B; unsigned short _6Clo : 12; char _6E[2]; unsigned short _70b0 : 1; unsigned short _70b1 : 1; unsigned short _70b2 : 3; unsigned short _70b5 : 1; unsigned short _70b6 : 3; unsigned short _70b9 : 7; unsigned char _72lo : 3; unsigned char _72b3 : 2; char _73; unsigned short _74lo : 12; char _76[0x12]; Ps2GsReg _088; Ps2GsReg _090; char _098[0x18]; s64 _0B0; char _0B8[0x20]; char _D8; unsigned char _D9lo : 7; unsigned char _D9b7 : 1; char _DA[2]; char _DC; char _DD[0x83]; Ps2GsReg _160; Ps2GsReg _168; Ps2GsReg _170; Ps2GsReg _178; };
extern Ps2DrawMode* D_0047C420;
extern int D_003F94D8;
extern s64 D_0047C4E8;
extern int D_0047D5F0;
extern "C" s64 func_0024DD50(int size);
extern "C" int iReferSemaStatus(int sema, Ps2SemaParam* param);
extern "C" int iSignalSema(int sema);

extern "C" int func_002464F0(int i, s64 value);

struct Ps2Sched { s64 _00; char _08[0x18]; int _20; char _24[4]; int _28; char _2C[4]; int _30; char _34[0xC]; unsigned char _40b0 : 1; unsigned char _40b1 : 1; };
extern Ps2Sched* D_0047A5A4;
extern int D_0047D660;
extern Ps2VramBlock* D_0047D6B8;
extern int D_0047A9D0;
extern int D_0047C6C8;
extern "C" void func_00244ED0(int a);

extern int D_0047D890;
extern "C" void func_00260900();
extern "C" void func_00260840();

extern int D_0047D718;
extern int D_0047D720;
extern u64 D_0047D778;
extern int D_0047D8A0;
extern int D_0047DC10;
extern int D_0047DC18;
extern "C" void func_00260F10(int usec);
extern "C" int SignalSema(int sema);

extern "C" void func_0025BE10()
{
    Ps2SemaParam st;
    D_0047D5F0++;
    D_0047D590 = func_0024DD50(0x48);
    iReferSemaStatus(D_0047D550, &st);
    if (st.count != st.max_count) {
        iSignalSema(D_0047D550);
    }
}

extern "C" void func_0025BE80()
{
    Ps2Sched* s = D_0047A5A4;
    if (s->_20 != s->_30 || s->_40b1) {
        func_00244ED0(1);
    }
}

#ifdef NON_MATCHING
extern "C" void func_0025BED0(int v)
{
    int sh = D_0047A9D0 * 4;
    int bits;
    D_0047D600[D_0047A9D0] = v;
    D_0047C6C0 &= ~((s64)0xF << sh);
    D_003F94D8 |= 0x111;
    bits = ((v << 1) | ((D_004742F0[D_0047A9D0] >> 10) & 1)) & 0xF;
    D_0047C6C0 |= (s64)bits << sh;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025BED0);
#endif

extern "C" unsigned short func_0025BF60(unsigned short* p)
{
    return p[0x1F];
}

extern "C" Ps2VramBlock* func_0025BF70(void)
{
    Ps2VramBlock* t;
    if (!D_0047D6B8) {
        func_00258E80(10, &D_0047D6B8);
    }
    D_0047D660++;
    t = D_0047D6B8;
    D_0047D6B8 = t->_18;
    t->_state = 0;
    t->_08 = 0;
    t->_00 = 0;
    t->_flag = 0;
    t->_24 = 0;
    t->_next = 0;
    t->_2C = 0;
    t->_48 = 0;
    t->_count = 0;
    return t;
}

extern "C" void func_0025C020(Ps2VramBlock* t)
{
    D_0047D660--;
    t->_state = 0;
    t->_08 = 0;
    t->_00 = 0;
    t->_18 = D_0047D6B8;
    t->_1C = 0;
    D_0047D6B8 = t;
}

#ifdef NON_MATCHING
extern unsigned int D_0047D640;
extern Ps2VramBlock* D_0047D6C0;
extern Ps2VramBlock* D_0047D6C8;
extern int D_0047D668;
extern int D_003F8C80;
extern char D_0043B620[];
extern char D_0043B640[];
extern char D_0043B660[];
extern "C" int printf(const char* fmt, ...);
extern "C" void func_00243C10(int* out);
extern "C" int func_00246460(s64 value);
extern "C" int func_00246480(s64 value);
extern "C" void func_0025D510(unsigned char a, unsigned char b, int c);

extern "C" void func_0025C070()
{
    unsigned int i;
    Ps2VramBlock* t;
    D_0047D6B8 = NULL;
    D_0047D640 = 0x4000;
    i = 0;
    do {
        D_0047D6D0[i] = NULL;
        i++;
    } while (i < 17);
    D_0047D718 = 0;
    func_00258E80(10, &D_0047D6B8);
    t = func_0025BF70();
    D_0047D6C0 = t;
    t->_18 = NULL;
    D_0047D6C0->_1C = 0;
    func_00243C10(&t->_38);
    t->_40 = D_0047D640 - t->_38;
    D_0047D6C8 = D_0047D6C0;
    D_0047D668 = t->_38;
    if (D_003F8C80) {
        printf(D_0043B620, D_0047D668);
        func_00246400(func_00246480, D_0043B640);
        func_00246400(func_00246460, D_0043B660);
    }
    i = 0;
    do {
        D_0047D670[i] = 0;
        i++;
    } while (i < 16);
    func_0025D510(0, 0x80, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C070);
#endif

extern "C" void func_0025C1C0(Ps2VramBlock* t)
{
    if (t->_state == 4 && func_002464F0(1, t->_08)) {
        t->_state = 5;
    }
}

extern "C" void func_0025C230(Ps2VramBlock* block)
{
    if (block->_state == 2) {
        block->_state = 3;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C5C0);

extern "C" void func_0025CCB0(int v)
{
    int sh = D_0047A9D0 * 2;
    D_0047C6C8 &= ~(3 << sh);
    D_0047C6C8 |= (v & 3) << sh;
}

extern "C" void func_0025CD00(int mode)
{
    func_0025CCB0(mode);
    if (D_0047A9D0 == 0) {
        D_0047D670[D_0047A9D0] = mode;
        D_0047C420->_34b3 = mode;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x40;
    } else {
        D_0047D670[D_0047A9D0] = mode;
        D_0047C420->_3Cb3 = mode;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x80;
        if (D_0047A9D0 == 1) {
            func_002525C0();
        }
    }
    D_003F94D8 |= 0x11;
}

extern "C" void func_0025CE20(int mode, int flag)
{
    func_0025CCB0(mode);
    if (D_0047A9D0 == 0) {
        D_0047D670[D_0047A9D0] = mode;
        D_0047C420->_34b3 = mode;
        D_0047C420->_34b2 = flag;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x40;
    } else {
        D_0047D670[D_0047A9D0] = mode;
        D_0047C420->_3Cb3 = mode;
        D_0047C420->_3Cb2 = flag;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x80;
        if (D_0047A9D0 == 1) {
            func_002525C0();
        }
    }
    D_003F94D8 |= 0x11;
}

#ifdef NON_MATCHING
extern "C" void func_0025CFA0(int wms, int wmt, int minu, int maxu, int minv, int maxv, int flag)
{
    if (D_0047A9D0 == 0) {
        D_0047C420->_34b2 = flag;
        D_0047C420->_40.WMS = wms;
        D_0047C420->_40.WMT = wmt;
        D_0047C420->_40.MINU = minu;
        D_0047C420->_40.MAXU = maxu;
        D_0047C420->_40.MINV = minv;
        D_0047C420->_40.MAXV = maxv;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x140;
    } else {
        D_0047C420->_3Cb2 = flag;
        D_0047C420->_48.WMS = wms;
        D_0047C420->_48.WMT = wmt;
        D_0047C420->_48.MINU = minu;
        D_0047C420->_48.MAXU = maxu;
        D_0047C420->_48.MINV = minv;
        D_0047C420->_48.MAXV = maxv;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x280;
        if (D_0047A9D0 == 1) {
            func_002525C0();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025CFA0);
#endif

extern "C" void func_0025D250(int enable, int func)
{
    if (D_0047A9D0 == 0) {
        D_0047C420->_68b5 = enable;
        D_0047C420->_68b6 = func;
        if (D_0047C420->_68b6 == 1 || D_0047C420->_68b6 == 0) {
            D_0047C420->_68b2 = 0;
        }
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x2000;
    } else {
        D_0047C420->_70b5 = enable;
        D_0047C420->_70b6 = func;
        if (D_0047C420->_70b6 == 1 || D_0047C420->_70b6 == 0) {
            D_0047C420->_70b2 = 0;
        }
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x4000;
    }
}

extern "C" void func_0025D3E0(int enable, int method, int ref)
{
    if (D_0047A9D0 == 0) {
        D_0047C420->_68b0 = enable;
        D_0047C420->_6Ab3 = method;
        D_0047C420->_6Clo = ref;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x2000;
    } else {
        D_0047C420->_70b0 = enable;
        D_0047C420->_72b3 = method;
        D_0047C420->_74lo = ref;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x4000;
    }
}

extern "C" void func_0025D510(unsigned char a, unsigned char b, int c)
{
    D_0047C420->_D8 = a;
    D_0047C420->_DC = b;
    D_0047C420->_D9b7 = c;
    D_003F94D8 |= 0x40;
    D_0047C4E8 |= 0x8000000;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025D580);

/* Bit length minus one: the log2 of a power of two (the TEX0 TW/TH fields). */
static int func_0025DA50(int x)
{
    int n = 0;
    while ((x >>= 1) != 0) {
        n++;
    }
    return n;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025DA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025E280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025E640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025EA10);

#ifdef NON_MATCHING
extern int D_003F9880[];
extern s64 D_0047D738;
extern int D_003F9890[];

extern "C" void func_0025EDC0()
{
    int dual = (D_004742F0[D_0047A9D0] >> 23) & 1;
    if (D_0047A4B0 != -1) {
        D_0047C420->_160._w[0] = D_0047D728;
        D_0047C420->_170._w[0] = D_0047D730;
        D_0047C420->_0B0 = D_0047D738;
        D_0047C420->_088._h[0] = (0x800 - (D_0047A490 >> 1)) << 4;
        D_0047C420->_088._h[2] = (0x800 - (D_0047A492 >> 1)) << 4;
        if (dual) {
            Ps2DrawMode* c = D_0047C420;
            c->_168 = c->_160;
            c->_090 = c->_088;
            c->_178 = c->_170;
            func_0024D4D0(3, D_003F9890);
        }
        func_0024D4D0(4, D_003F9880);
        D_0047A4B0 = -1;
        D_0047A4B8 = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025EDC0);
#endif

extern "C" s64 func_0025EEE0(Ps2VramBlock* block)
{
    return block->_00;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025EEF0);

#ifdef NON_MATCHING
extern "C" Ps2VramBlock* func_0025F2C0(Ps2VramBlock* req, int* out, int strict, s64* outSize)
{
    Ps2VramBlock* end = NULL;
    Ps2VramBlock* b = D_0047D6C8;
    s64 size = 0;
    int pass;
    for (pass = 0; pass < 2; pass++) {
        for (; b != end; b = b->_18) {
            if (b->_48 == 0 && (b->_state == 5 || b->_state == 0 || (strict == 0 && b->_state == 4))) {
                int addr = b->_38;
                int top = addr + b->_40;
                int align = req->_44;
                Ps2VramBlock* n = b->_18;
                size = b->_08;
                addr = ~align & (addr + align);
                while (n != NULL && n->_48 == 0
                       && (n->_state == 5 || n->_state == 0 || (strict == 0 && n->_state == 4))
                       && top < addr + req->_40) {
                    if (size < n->_08) {
                        size = n->_08;
                    }
                    top += n->_40;
                    n = n->_18;
                }
                if (top >= addr + req->_40) {
                    *out = addr;
                    break;
                }
            }
        }
        if (*out != -1) {
            break;
        }
        b = D_0047D6C0;
        end = D_0047D6C8;
    }
    if (outSize != NULL) {
        *outSize = size;
    }
    return b;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F2C0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F460);

#ifdef NON_MATCHING
extern "C" int DIntr(void);
extern "C" int EIntr(void);
extern "C" void func_00245F70(int list, void (*fn)(Ps2VramBlock*), Ps2VramBlock* arg);

extern "C" void func_0025F640(Ps2VramBlock* block)
{
    Ps2VramBlock* p = block->_next;
    if (block->_48 == 0) {
        DIntr();
        block->_state = 4;
        block->_08 = D_0047A5A4->_00;
        func_00245F70(1, func_0025C1C0, block);
        if (block->_24 != NULL) {
            block->_24->_state = 4;
            block->_24->_08 = D_0047A5A4->_00;
            func_00245F70(1, func_0025C1C0, block->_24);
        }
        while (p != NULL) {
            if (p->_state != 1) {
                p->_state = 4;
                p->_08 = D_0047A5A4->_00;
                func_00245F70(1, func_0025C1C0, p);
            }
            p = p->_next;
        }
        EIntr();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F640);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F770);

extern int D_0047D6B0;
extern int D_003F9790[];
extern unsigned int D_003F9710[];
extern char D_0043B6C0[];
extern "C" int printf(const char* fmt, ...);

extern "C" Ps2VramBlock* func_0025FE20(int arg0, int w, int h, int z, int kind)
{
    Ps2VramBlock* t;
    int i;
    int j;

    t = func_0025BF70();
    if (!t) {
        D_0047D6B0++;
        return 0;
    }
    t->_34 = kind;
    t->_flag = 0;
    t->_38 = -1;
    t->_30 = arg0;
    t->_width = w;
    t->_3E = h;
    t->_psm = z;
    t->_18 = 0;
    t->_49 = (z == 1) ? 0x80 : 0;
    t->_tex0.TBW = (t->_width + 63) / 64;
    t->_tex0.PSM = D_003F9790[t->_psm];
    if (kind == 0) {
        t->_tex0.TW = func_0025DA50(t->_width);
        t->_tex0.TH = func_0025DA50(t->_3E);
        t->_state = 1;
    } else {
        i = 1;
        j = 1;
        while (i < w) {
            i <<= 1;
        }
        while (j < h) {
            j <<= 1;
        }
        t->_tex0.TW = func_0025DA50(i);
        t->_tex0.TH = func_0025DA50(j);
        t->_state = 3;
        t->_00 = 0;
    }
    if (kind == 0) {
        switch (z) {
        case 0:
        case 1:
        case 9:
        case 10:
        case 13:
        case 14:
            w = (w < 8) ? 8 : w;
            h = (h < 8) ? 8 : h;
            j = (h < 64) ? h : 64;
            j = (w < j) ? j : w;
            w = (w < 64) ? w : 64;
            i = w / 2;
            i = (h < i) ? i : h;
            break;
        case 2:
        case 3:
        case 11:
        case 12:
            w = (w < 16) ? 16 : w;
            h = (h < 8) ? 8 : h;
            i = w / 2;
            i = (i < 64) ? i : 64;
            i = (h < i) ? i : h;
            h = (h < 64) ? h : 64;
            h = (w < h) ? h : w;
            j = h;
            break;
        case 4:
            w = (w < 16) ? 16 : w;
            h = (h < 16) ? 16 : h;
            j = (h < 128) ? h : 128;
            j = (w < j) ? j : w;
            w = (w < 128) ? w : 128;
            i = w / 2;
            i = (h < i) ? i : h;
            break;
        case 5:
            w = (w < 32) ? 32 : w;
            h = (h < 16) ? 16 : h;
            i = (w < 128) ? w : 128;
            i = (h < i) ? i : h;
            h = (h < 128) ? h : 128;
            j = h / 2;
            j = (w < j) ? j : w;
            break;
        default:
            printf(D_0043B6C0, z);
            return (Ps2VramBlock*)-1;
        }
        t->_40 = (D_003F9710[z] * (j * i)) >> 9;
        t->_40 = (t->_40 == 0) ? 1 : t->_40;
        t->_44 = t->_40 - 1U;
        if (t->_44 >= 32 || arg0 == 0) {
            t->_44 = 31;
        }
    }
    return t;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260350);

extern "C" void func_00260390(Ps2VramBlock* block, Ps2VramBlock* clut)
{
    block->_24 = clut;
}

extern "C" void func_002603A0(Ps2VramBlock* block)
{
    if (block->_state != 1) {
        block->_state = 6;
    }
}

extern "C" void func_002603E0(Ps2VramBlock* block, int value)
{
    if (block->_state != 1) {
        block->_state = 6;
    }
    block->_30 = value;
}

extern "C" void func_00260420(int bit)
{
    if (bit > 0) {
        D_0047D718 |= 1 << bit;
    }
}

extern "C" void func_00260450(Ps2VramBlock* t)
{
    unsigned int mask;
    int i;
    if (t->_state == 4 || t->_state == 5 || t->_state == 1) {
        return;
    }
    if (t->_48 == 0) {
        return;
    }
    t->_48 = 0;
    func_0025F640(t);
    D_0047D718 &= ~1;
    mask = D_0047D718;
    i = 0;
    while (mask != 0) {
        mask >>= 1;
        i++;
        if (mask & 1) {
            if (D_0047D6D0[i] != NULL && (D_0047D6D0[i]->_state == 3 || D_0047D6D0[i]->_state == 2)) {
                func_0025F640(D_0047D6D0[i]);
            }
        }
    }
    D_0047D718 = 0;
}

extern "C" void func_00260580(int value)
{
    D_0047D720 = value;
}

#ifdef NON_MATCHING
struct Ps2Clock { s64 _00; s64 _08; };
extern Ps2Clock* D_0047A5A8;
extern int D_0047D648;
extern Ps2VramBlock* D_0047D6C0;
extern Ps2VramBlock* D_0047D6C8;
extern "C" int func_00246460(s64 value);
extern "C" void func_00245DA0(int a, int (*fn)(s64), s64 c);
extern "C" int DIntr(void);
extern "C" int EIntr(void);

extern "C" void func_00260590(Ps2VramBlock* t)
{
    Ps2VramBlock* b;
    Ps2VramBlock* n;
    Ps2VramBlock* p;
    D_0047D648++;
    t->_48 = 0;
    t->_24 = NULL;
    t->_next = NULL;
    b = t;
    p = D_0047D6D0[0];
    if (p == t) {
        while (p != NULL) {
            p = NULL;
        }
        D_0047D6D0[0] = p;
    }
    if (t->_30 == 0 && t->_34 == 0) {
        s64 when = t->_08;
        if (when == 0) {
            when = D_0047A5A4->_00;
        }
        func_00245DA0(2, func_00246460, when);
        if (D_0047A5A8->_08 < when) {
            D_0047A5A8->_08 = when;
        }
    }
    DIntr();
    t->_state = 0;
    EIntr();
    n = (Ps2VramBlock*)t->_1C;
    if (n != NULL && n->_state == 0) {
        n->_40 += t->_40;
        b = (Ps2VramBlock*)t->_1C;
        b->_18 = t->_18;
        if (t->_18 != NULL) {
            t->_18->_1C = (int)b;
        }
        if (D_0047D6C8 != NULL && D_0047D6C8 == t) {
            D_0047D6C8 = D_0047D6C8->_18;
        }
        func_0025C020(t);
    }
    n = b->_18;
    if (n != NULL && n->_state == 0) {
        n->_40 += b->_40;
        b->_18->_38 = b->_38;
        b->_18->_1C = b->_1C;
        if (b->_1C != 0) {
            ((Ps2VramBlock*)b->_1C)->_18 = b->_18;
        }
        if (b == D_0047D6C0) {
            D_0047D6C0 = b->_18;
        }
        if (D_0047D6C8 != NULL && D_0047D6C8 == b) {
            D_0047D6C8 = D_0047D6C8->_18;
        }
        func_0025C020(b);
        b = NULL;
    }
    if (b == t) {
        if (t->_38 >= 0) {
            t->_state = 0;
        } else {
            func_0025C020(t);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260590);
#endif

extern "C" void func_00260800()
{
    if (D_0047D890++ == 0) {
        func_00260900();
    }
}

extern "C" void func_00260840()
{
    DisableIntc(9);
    DisableIntc(10);
    RemoveIntcHandler(9, D_003F8D34);
    RemoveIntcHandler(10, D_003F8D38);
    while (D_0047D880 != NULL) {
        SignalSema(D_0047D880->_00);
        D_0047D880 = D_0047D880->_08;
    }
    DeleteSema(D_0047D888);
}

extern "C" void func_002608C0()
{
    if (--D_0047D890 == 0) {
        func_00260840();
    }
}

struct Ps2TMode {
    unsigned int CLKS : 2;
    unsigned int GATE : 1;
    unsigned int GATS : 1;
    unsigned int GATM : 2;
    unsigned int ZRET : 1;
    unsigned int CUE : 1;
    unsigned int CMPE : 1;
    unsigned int OVFE : 1;
    unsigned int EQUF : 1;
    unsigned int OVFF : 1;
    unsigned int p0 : 20;
};
struct Ps2TCount { unsigned int COUNT : 16; unsigned int p0 : 16; };

#ifdef NON_MATCHING
extern Ps2TMode D_0047D780;
extern Ps2Delta D_0047D790[];
extern int D_0047D87C;
extern const Ps2SemaParam D_003F98B0;
extern "C" int CreateSema(Ps2SemaParam* param);
extern "C" int AddIntcHandler(int cause, int (*handler)(int), int next);
extern "C" int EnableIntc(int cause);
extern "C" int func_00260B90(int cause);
extern "C" int func_00260C20(int cause);

extern "C" void func_00260900()
{
    int i;
    Ps2TCount comp;
    Ps2TCount count;
    Ps2SemaParam param = D_003F98B0;
    i = 0;
    do {
        D_0047D790[i]._08 = &D_0047D790[i + 1];
        i++;
    } while (i < 20);
    D_0047D87C = 0;
    D_003F8D34 = AddIntcHandler(9, func_00260C20, 0);
    D_0047D888 = CreateSema(&param);
    EnableIntc(9);
    D_003F8D38 = AddIntcHandler(10, func_00260B90, 0);
    EnableIntc(10);
    D_0047D780.CLKS = 1;
    D_0047D780.CMPE = 0;
    D_0047D780.GATE = 0;
    D_0047D780.OVFE = 1;
    D_0047D780.GATS = 0;
    D_0047D780.EQUF = 1;
    D_0047D780.GATM = 0;
    D_0047D780.OVFF = 1;
    D_0047D780.ZRET = 0;
    D_0047D780.CUE = 0;
    *(Ps2TMode*)0x10000810 = D_0047D780;
    comp.COUNT = 0;
    *(Ps2TCount*)0x10000820 = comp;
    count.COUNT = 0xFFFF;
    *(Ps2TCount*)0x10000800 = count;
    D_0047D780.CUE = 1;
    *(Ps2TMode*)0x10000810 = D_0047D780;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260900);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260C20);

extern "C" void func_00260E50(unsigned int* out)
{
    *out = *(volatile int*)0x10000800 | ((int)D_0047D778 << 16);
}

extern "C" void func_00260E70(long* out)
{
    *out = ((*(volatile unsigned int*)0x10000800 | (D_0047D778 << 16)) * 1000000000) / 9216000;
}

extern "C" void func_00260EF0(int msec)
{
    func_00260F10(msec * 1000);
}

extern const Ps2SemaParam D_003F98D0;
extern int D_0047D75C;
extern "C" int CreateSema(Ps2SemaParam* param);
extern "C" void func_002611A0(int sema, int usec);
extern "C" void func_00260F10(int usec)
{
    unsigned int end;
    unsigned int start;
    Ps2SemaParam param = D_003F98D0;
    int sema = CreateSema(&param);
    func_002611A0(sema, usec);
    func_00260E50(&start);
    WaitSema(sema);
    func_00260E50(&end);
    D_0047D75C += end - start;
    DeleteSema(sema);
}

#ifdef NON_MATCHING
extern "C" void func_00260FB0(Ps2Delta* n, int t)
{
    int sum = 0;
    Ps2Delta* prev = NULL;
    Ps2Delta* cur = D_0047D880;
    if (cur == NULL) {
        n->_04 = t;
        D_0047D880 = n;
        return;
    }
    for (; cur != NULL; cur = cur->_08) {
        int d = cur->_04;
        if (t < sum + d) {
            n->_08 = cur;
            if (prev == NULL) {
                n->_04 = t;
                D_0047D880->_04 -= n->_04;
                D_0047D880 = n;
            } else {
                prev->_08 = n;
                n->_04 = t - sum;
                n->_08->_04 -= n->_04;
            }
            break;
        }
        prev = cur;
        sum += d;
    }
    if (cur == NULL) {
        prev->_08 = n;
        n->_08 = NULL;
        n->_04 = t - sum;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260FB0);
#endif

#ifdef NON_MATCHING
extern Ps2TMode D_0047D770;
extern int D_0047D768;

extern "C" void func_00261070()
{
    Ps2TCount comp;
    Ps2TCount count;
    int t = D_0047D880->_04 * 0x240;
    D_0047D768 = t / 0xFFFF;
    comp.COUNT = t % 0xFFFF;
    *(volatile unsigned int*)0x10000020 = *(unsigned int*)&comp;
    count.COUNT = 0;
    *(volatile unsigned int*)0x10000000 = *(unsigned int*)&count;
    D_0047D770.CLKS = 2;
    D_0047D770.CMPE = 1;
    D_0047D770.ZRET = 1;
    D_0047D770.OVFE = 0;
    D_0047D770.EQUF = 1;
    D_0047D770.OVFF = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261070);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002611A0);

#ifdef NON_MATCHING
extern "C" int func_00261340(int a, int b)
{
    int i;
    int len = strlen(D_003F98F0);
    D_0047D8A0 = b;
    if (D_003FCB48) {
        D_0047D898 = len;
        for (i = 0; i < len; i++) {
            if (D_003F98F0[i] == ';') {
                D_003F98F0[i] = 0;
            }
        }
        D_003FCB48 = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261340);
#endif

extern "C" void func_002613D0()
{
    D_0047D8A0 = 0;
}

extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);

extern "C" int func_002613E0(const char* name)
{
    int pos = 0;
    int result = -1;
    do {
        if (strcmp(D_003F98F0 + pos, name) == 0) {
            pos += strlen(D_003F98F0 + pos) + 1;
            result = D_0047D8A0 + atoi(D_003F98F0 + pos);
            break;
        }
        pos += strlen(D_003F98F0 + pos) + 1;
        pos += strlen(D_003F98F0 + pos) + 1;
    } while (pos < D_0047D898);
    return result;
}

extern int D_0047D8C8;
extern short D_0047A498;
extern short D_0047A49A;
extern int D_0047A4B0;
extern float D_0047D8B0;
extern float D_0047D8B4;
extern float D_0047D8B8;
extern float D_0047D8BC;
extern float D_0047D8C0;
extern float D_0047D8C4;
extern "C" void func_00261710(int x, int y, int w, int h, float zmin, float zmax);

extern "C" void func_002614B0(int value)
{
    D_0047D8C8 = value;
    if (D_0047A49A == 0 && D_0047A498 > 0 && D_0047A4B0 == -1) {
        D_0047D8B4 *= 2.0f;
        D_0047D8BC *= 2.0f;
    }
    func_00261710((int)D_0047D8B0, (int)D_0047D8B4, (int)D_0047D8B8, (int)D_0047D8BC, D_0047D8C0, D_0047D8C4);
}

struct Ps2Half { unsigned int _0 : 16; unsigned int _2 : 16; };
struct Ps2Pk2C { int _00; int _04; int _08; int _0C; int _10; Ps2Half _14; float _18; float _1C; float _20; float _24; float _28; float _2C; };
extern int D_003FCB60;
extern int D_003FCB64;
extern int D_003FCB68;
extern int D_003FCB6C;
extern int D_003FCB70;
extern Ps2Half D_003FCB78;
extern short D_0047A49A;
extern short D_0047A49C;
extern short D_0047A49E;
extern int D_0047A4D0;
extern float D_0047D8D0;
extern float D_0047D8D4;
extern float D_0047D8D8;
extern float D_0047D8E0;
extern float D_0047D8E4;
extern float D_0047D8E8;
extern float D_0047D8F0;
extern float D_0047D8F4;
extern "C" void func_00244560();

extern "C" void func_00261580()
{
    Ps2Pk2C* p = (Ps2Pk2C*)D_0047A5A4->_30;
    D_003FCB78._0 = 0x2C;
    p->_00 = D_003FCB60;
    p->_04 = D_003FCB64;
    p->_08 = D_003FCB68;
    p->_0C = D_003FCB6C;
    p->_10 = D_003FCB70;
    p->_14 = D_003FCB78;
    p->_18 = D_0047D8D0;
    p->_1C = D_0047D8D4;
    p->_20 = D_0047D8D8;
    p->_24 = D_0047D8E0 + D_0047D8F0;
    if (D_0047A49A == 0 && D_0047A49C == 2) {
        p->_28 = D_0047D8F4 + (D_0047D8E4 + (D_0047A49E ? 0.5f : 0.0f));
    } else {
        p->_28 = D_0047D8E4 + D_0047D8F4;
    }
    p->_2C = D_0047D8E8;
    D_0047A5A4->_30 = (int)(p + 1);
    if (!((unsigned int)D_0047A5A4->_30 < (unsigned int)D_0047A5A4->_28)) {
        if (D_0047A4D0) {
            func_00244560();
        } else {
            func_00244ED0(1);
        }
    }
}

extern int D_0047D8F8;

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261710);

extern "C" int func_00261A40()
{
    return D_0047D8F8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261A50);

#ifdef NON_MATCHING
extern "C" void func_00261B10(int x)
{
    unsigned int end;
    unsigned int start;
    func_00260E50(&start);
    D_0047A550 = D_0047DC10;
    WaitSema(D_0047DC10);
    D_0047A550 = -1;
    func_00260E50(&end);
    D_0047DC18 = x;
    D_0047D764 += end - start;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261B10);
#endif

extern "C" void func_00261B90()
{
    D_0047DC18 = 0;
    SignalSema(D_0047DC10);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261BB0);
