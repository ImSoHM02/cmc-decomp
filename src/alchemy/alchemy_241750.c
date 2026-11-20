/* The PS2 layer's display and packet core (handbook 2.10): the microcode block records, the
   vertex attribute formats, setDisplayMode and the display close, the frame buffer queries and
   write mask, the packet buffers and render-list chains, and the DMA channel records with their
   interrupt handlers and queued jobs. */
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
extern "C" void ig_ps2_packet_flush(int a);
extern "C" unsigned short* ig_ps2_dma_chain_next(unsigned short* p);

extern char D_0047A760[];
extern char D_0046EA90;
extern int D_0047A560;
extern "C" int ig_ps2_packet_predicates_pass(int ch);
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
extern "C" void ig_ps2_packet_add_predicate(int a, int (*fn)(s64), s64 c);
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
extern "C" void ig_ps2_render_list_free_chain(Ps2Node18* node);
extern "C" int p2PreviousFinishFuncDonePredicate(s64 value);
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

/* Gives microcode block `i` a heap copy of `name` (at 0x2C of its record). */
extern "C" void func_00241750(int i, const char* name)
{
    Ps2NameSlot* s = &D_0047444C[i];
    s->_00 = (char*)func_0018BD90(strlen(name) + 1, 4);
    if (s->_00) {
        strcpy(s->_00, name);
    }
}

/* Returns the name of microcode block `i`. */
extern "C" char* ig_ps2_microcode_get_name(int i)
{
    return D_0047444C[i]._00;
}

/* Sets microcode block `i`'s 64-bit attribute mask (word 0) and its words 0x24 and 0x28 (bit 0
   of 0x28 picks VU1 over VU0). */
extern "C" void func_002417E0(int i, s64 a, int b, int c)
{
    D_00474420[i]._00 = a;
    D_00474444[i]._00 = b;
    D_00474448[i]._00 = c;
}

/* Returns 1 when microcode block `i` is loaded in micro memory (bit 0 of word 0x0C). */
extern "C" int ig_ps2_microcode_is_loaded(int i)
{
    return D_0047442C[i]._00 & 1;
}

/* Returns the number of the microcode block called `name`, or -1. */
extern "C" int ig_ps2_microcode_find(const char* name)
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

/* Finds the microcode blocks whose attribute mask equals `id`: stores each block's number in
   `out` at the slot given by the top half of its word 0x28, and returns how many matched. */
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

/* Returns the first microcode block from `i` whose attribute mask has `count` of its low 32 bits
   set, or 0 when there is none. */
extern "C" int func_00241930(int count, int i)
{
    int found = 0;
    int last = D_0047A420;
    for (; i <= last; i++) {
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

/* Frees the names of all microcode blocks (display close). */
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

/* Sets the bit fields of vertex attribute format `i` (D_0047A430: a flag bit and two 15-bit
   counts), from which the packet writers take its element size and scale. */
extern "C" void func_00241A10(int i, int lo, int mant, int exp)
{
    Ps2Frac* e = &D_0047A430[i];
    e->lo = lo;
    e->exp = exp;
    e->mant = mant;
}

/* Stores in `out` the bits of the float 2^(23 - exp) for attribute format `i` (its fixed-point
   scale) and returns whether its flag bit or `mant` count is non-zero. */
extern "C" int func_00241A80(int i, int* out)
{
    Ps2Frac* e = &D_0047A430[i];
    int nz = e->lo + e->mant;
    *out = (0x96 - e->exp) << 23;
    return nz != 0;
}

/* Stores in `out` the integer scale of attribute format `i` (1 << (23 - exp), plus 1 << mant
   when the flag bit is set), or 0 for a format of size 0; 0x241C40 sends these five values. */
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

/* Returns the byte size of one element of attribute format `i`: the bit count / 8 times 3 for
   formats 0-1, 2 for format 2 and the count D_003F6CE0 for format 3, with defaults of 12, 8 and
   4 * count for an unset size. */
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

/* Sends the attribute scales to VU memory: a 0x30-byte packet with a VIF UNPACK (address 30,
   one qword) of the five scales from 0x241AD0, zeroing those whose attributes are off in
   D_0047A8C8. The draw-arrays entries call it when bit 27 of the state word is set. */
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
            ig_ps2_packet_flush(1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241C40);
#endif

/* Pushes a DMA call's return address `value` on the two-entry stack D_0047A450/D_0047A458, like
   the DMA controller's address stack. */
extern "C" void ig_ps2_dma_call_push(int value)
{
    D_0047A458 = D_0047A450;
    D_0047A450 = value;
}

/* Pops and returns the newest return address of that stack. */
extern "C" int ig_ps2_dma_call_pop()
{
    int old = D_0047A450;
    D_0047A450 = D_0047A458;
    D_0047A458 = 0;
    return old;
}

/* Returns the DMA tag that follows tag `p` in a source chain, by the tag's ID (cnt, next, ref,
   call, ret, end), or NULL at the end; call pushes its return address with 0x241E60 and ret pops
   it with 0x241E80. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", ig_ps2_dma_chain_next);

/* Returns the number of qwords in the DMA chain starting at `p` (each tag's QWC + 1), with the
   watchdog paused (D_003FCC40) meanwhile. Called by the packet flush 0x244ED0. */
extern "C" int ig_ps2_dma_chain_qword_count(unsigned short* p)
{
    int saved = D_003FCC40;
    int n = 0;
    D_003FCC40 = 1;
    while (p != NULL) {
        n += *p + 1;
        p = ig_ps2_dma_chain_next(p);
    }
    D_003FCC40 = saved;
    return n;
}

/* Empty: what 0x246910 calls when the GIF does not go idle in time. */
extern "C" void func_00241FD0()
{
}

/* Stores `on != 0` in D_0047A4C8 and D_0047A49A (the flag the viewport code tests: 0 with
   D_0047A498 > 0 draws fields at half height). */
extern "C" void func_00241FE0(int on)
{
    int value = on != 0;
    D_0047A4C8 = value;
    D_0047A49A = value;
}

/* p2SetDisplayFrameCount: sets the display frame count to 1 or 2 (D_003F8C90, copied to
   D_0047A49C); another value prints an error and keeps the old one. */
#ifdef NON_MATCHING
extern "C" void p2SetDisplayFrameCount(int mode)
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", p2SetDisplayFrameCount);
#endif

/* setDisplayMode (proposed name): opens the display for a mode (NTSC, VESA or HD), colour and
   depth bits and a microcode configuration (its strings also name "host:vu1.ini" and
   "host:sym.ini"), then resets the render states, registers, microcode table, list pools and DMA channels
   and starts the watchdog. igPsx2VisualContext's slot 0x78 calls it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00242060);

/* Sets up the display output for setDisplayMode: the CRTC and frame buffer registers for the
   chosen mode (it prints "Two read circuit enabled" when it turns both read circuits on). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00243060);

/* Sets the drawing offset (XYOFFSET_1 and XYOFFSET_2, copies 0x88 and 0x90) to `a`, `b` and
   sends both registers. */
extern "C" void func_00243B20(short a, short b)
{
    Ps2RegPair regs = D_003F8D00;
    D_0047C420->_88 = a;
    D_0047C420->_8C = b;
    D_0047C420->_90 = a;
    D_0047C420->_94 = b;
    func_0024D4D0(2, regs.reg);
}

/* Returns the screen size (the height doubled when drawing fields) and, when asked, the pixel
   formats of the frame buffer (FRAME's PSM) and of the depth buffer (ZBUF's PSM). */
extern "C" void func_00243B90(int* w, int* h, int* framePsm, int* depthPsm)
{
    *w = D_0047A490;
    *h = D_0047A492;
    if (D_0047A49A == 0 && D_0047A498 > 0) {
        *h *= 2;
    }
    if (framePsm) {
        *framePsm = D_0047C420->_163 & 0x3F;
    }
    if (depthPsm) {
        *depthPsm = D_0047C420->_173 & 0xF;
    }
}

/* Returns in `out` the end of the frame buffers in GS memory (D_0047A4AC), where the free GS
   memory blocks start. */
extern "C" void func_00243C10(int* out)
{
    *out = D_0047A4AC;
}

extern int D_003F94D8;
extern int D_0047A9D0;
extern s64 D_0047C4E8;
extern int D_0047C6F8;

/* Sets the frame buffer write mask (FBMSK, the high word of FRAME) so that only the channels
   whose argument is non-zero are written, with the mask bits that fit the frame's PSM.
   igPsx2VisualContext's slot 0x378 (four bools) calls it. */
extern "C" void func_00243C20(int r, int g, int b, int a)
{
    if (D_0047A9D0 == 0) {
        switch (D_0047C420->_163 & 0x3F) {
        case 0:
        case 1: {
            unsigned int bm;
            unsigned int rm;
            unsigned int gm;
            unsigned int am;

            gm = g ? 0 : 0xFF00;
            rm = r ? 0 : 0xFF;
            bm = b ? 0 : 0xFF0000;
            am = a ? 0 : 0xFF000000;
            D_0047C420->_164 = rm | gm | bm | am;
            break;
        }
        case 10:
        case 2: {
            unsigned int bm;
            unsigned int rm;
            unsigned int gm;
            unsigned int am;

            gm = g ? 0 : 0xF800;
            rm = r ? 0 : 0xF8;
            bm = b ? 0 : 0xF80000;
            am = a ? 0 : 0x80000000;
            D_0047C420->_164 = rm | gm | bm | am;
            break;
        }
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
        case 1: {
            unsigned int bm;
            unsigned int rm;
            unsigned int gm;
            unsigned int am;

            gm = g ? 0 : 0xFF00;
            rm = r ? 0 : 0xFF;
            bm = b ? 0 : 0xFF0000;
            am = a ? 0 : 0xFF000000;
            D_0047C420->_16C = rm | gm | bm | am;
            break;
        }
        case 2:
        case 10: {
            unsigned int bm;
            unsigned int rm;
            unsigned int gm;
            unsigned int am;

            gm = g ? 0 : 0xF800;
            rm = r ? 0 : 0x1F;
            bm = b ? 0 : 0xF80000;
            am = a ? 0 : 0x80000000;
            D_0047C420->_16C = rm | gm | bm | am;
            break;
        }
        }
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x200000000000LL;
    }
}


/* Stores `value` in D_003F8C88; only igPsx2VisualContext's slot 0x78 calls it. */
extern "C" void func_00243E70(int value)
{
    D_003F8C88 = value;
}

/* Closes the display ("Alchemy display closed"): empties the micro memory, frees the microcode
   names, disables the VIF1, VIF0 and GIF DMA channels and removes their handlers. Called by
   igPsx2VisualContext's slot 0x24. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", ig_ps2_display_close);

/* Returns a render-list node (0x38 bytes) to the free list D_0047A4D8. */
extern "C" void ig_ps2_render_list_node_free(Ps2Node18* node)
{
    node->_next = D_0047A4D8;
    node->_18 = 0;
    D_0047A4D8 = node;
}

/* Takes a render-list node from the free list D_0047A4D8 (refilled through 0x258E80, pool 13)
   and resets its fields. */
extern "C" Ps2Node18* ig_ps2_render_list_node_alloc()
{
    Ps2Node18* node;
    if (!D_0047A4D8) {
        ig_ps2_pool_grow(13, &D_0047A4D8);
    }
    node = D_0047A4D8;
    D_0047A4D8 = node->_next;
    node->_00 = 0;
    node->_18 = 0;
    node->_1Cb1 = 1;
    node->_1Cb2 = 0;
    return node;
}

/* Sets up the render-list node pool: empties D_0047A4D8 and fills it through 0x258E80 (pool 13).
   Called by setDisplayMode. */
extern "C" void func_002441B0()
{
    D_0047A4D8 = 0;
    ig_ps2_pool_grow(13, &D_0047A4D8);
}

/* Starts recording a render list: takes a node (0x244120), gives it a packet buffer from
   0x18BD90 and sets the recording flag D_0047A4D0, so full buffers chain on with 0x244560
   instead of being sent. Used by igPsx2VertexStream's slot 0x60. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002441D0);

union Ps2DmaTagHi { unsigned int _w; struct { unsigned int addr : 31; unsigned int spr : 1; } _b; };

/* Ends recording the render list 0x2441D0 started: closes the last buffer with the tag words at
   D_003F8D40, trims it (0x18BE10) and clears the recording state. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244350);

/* While a render list is recorded, chains on a new 0x8000-byte packet buffer: a new node after
   D_0047A538, new buffer limits, and a DMA tag at the old buffer's end that points at the new
   one. */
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
    D_0047A538 = ig_ps2_render_list_node_alloc();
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

/* Returns the short at 0x30 of a render-list node (`p` is the handle). */
extern "C" int func_00244690(short* p)
{
    return p[0x18];
}

/* Returns the short at 0x32 of a render-list node. */
extern "C" short func_002446A0(short* p)
{
    return p[0x19];
}

/* Draws a recorded render list (igPsx2VisualContext's slot 0x304): sets the render states it
   needs, patches its TEX0 values with 0x244BE0 and adds its counts to the layer's statistics
   counters. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002446B0);

struct Ps2Frame { char _00[0x30]; int _30; int _34; int _38; int _3C; char _40[0x180]; };
extern Ps2Frame D_0047A9E0[];
extern int D_003F8D90;
/* Patches a recorded render list for the current textures: every marked GS register write in
   the chain (marker D_003F8D90 and 0x1234, context number n < 16) gets context n's TEX0_2 (when
   the register is 7) or TEX0_1 value. Returns 1 when it patched any. */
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

/* Frees a render-list chain from `node` on: the later nodes first, then this node's buffer and
   the node itself. */
extern "C" void ig_ps2_render_list_free_chain(Ps2Node18* node)
{
    if (node->_next) {
        ig_ps2_render_list_free_chain(node->_next);
    }
    func_0018BDD0((void*)node->_0C, 9);
    ig_ps2_render_list_node_free(node);
}

/* Releases a render-list handle (the int igPsx2VertexStream keeps, alch165): passes word 0 to
   0x246550(1, ...) and frees the chain when bit 1 of byte 0x1C says it owns it. */
extern "C" void func_00244D00(int handle)
{
    Ps2Node18* node = (Ps2Node18*)handle;
    ig_ps2_packet_wait_sequence(1, node->_00);
    if (node->_1Cb1) {
        ig_ps2_render_list_free_chain(node);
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
/* Turns a saved render-list header into a one-node handle over `buffer` (same length, no next
   node, not owning the buffer) and returns it. */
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

/* Flushes packet buffer `n` (0 VIF0, 1 VIF1, 2 GIF): closes the packet, sizes the chain with
   0x241F60, queues or starts its DMA transfer and moves on to the next buffer of the ring; it
   also zeroes the watchdog's round count. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", ig_ps2_packet_flush);

/* Common end-of-transfer work of the DMA handlers for channel `ch`'s record `c`: finishes the
   packet that was sent, runs its queued jobs and starts the next one when it is ready. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002452B0);

extern "C" void func_002452B0(int ch, Ps2Chan* c);

/* DMA end handler for channel 0 (VIF0): clears its bit 0x20 in the pending masks the watchdog
   checks and runs 0x2452B0. */
extern "C" int ig_ps2_dma_vif0_handler(int ch)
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

/* DMA end handler for channel 1 (VIF1): clears bit 0x40 of the pending masks, adds the transfer
   time to its totals, runs 0x2452B0 and tries the next packet (0x2462E0). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", ig_ps2_dma_vif1_handler);

/* DMA end handler for channel 2 (GIF), the same with bit 0x80. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", ig_ps2_dma_gif_handler);

/* Gives packet record `c` an uncached, 128-byte aligned buffer of `size` qwords, sets its cursor
   and limits (end - `b`, start + `d`), clears its flags and writes an end tag at the start. */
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
extern "C" int ig_ps2_dma_vif1_handler(int ch);
extern "C" int ig_ps2_dma_gif_handler(int ch);
/* Sets up DMA channel `ch` (0 VIF0, 1 VIF1, 2 GIF): its ring of packet records (20 by default,
   from pool `ch`), its counters, and its end handler, then enables the channel. */
extern "C" void ig_ps2_dma_channel_init(int ch)
{
    if (D_003F8DF0[ch] == -1) {
        D_003F8DF0[ch] = 20;
    }
    D_0047A7C0[ch] = -1;
    D_0047A5A0[ch] = 0;
    D_0047A5D0[ch] = 0;
    ig_ps2_pool_grow(ch, &D_0047A5A0[ch]);
    D_0047A680[ch] = -1;
    D_0047A630[ch] = -1;
    D_0047A6E0[ch] = 0;
    D_0047A600[ch] = D_0047A5A0[ch];
    D_0047A760[ch] = 1;
    if (ch == 1) {
        D_0047A830[ch] = AddDmacHandler(ch, ig_ps2_dma_vif1_handler, 0);
    } else if (ch == 2) {
        D_0047A830[ch] = AddDmacHandler(ch, ig_ps2_dma_gif_handler, 0);
    } else if (ch == 0) {
        D_0047A830[ch] = AddDmacHandler(ch, ig_ps2_dma_vif0_handler, 0);
    }
    EnableDmac(ch);
}

/* Sets up the three DMA channels with 0x245A20 and the predicate and job pools (0x245D50,
   0x245F50). Called by setDisplayMode. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245BB0);

/* Fills the predicate pool D_0047A858 (pool 7) and, when D_003F8C80 is set, registers
   0x246380 as "p2PreviousFinishFuncDonePredicate" with 0x246400. */
extern "C" void func_00245D50()
{
    D_0047A858 = 0;
    ig_ps2_pool_grow(7, &D_0047A858);
    if (D_003F8C80) {
        ig_ps2_predicate_register(p2PreviousFinishFuncDonePredicate, D_0043B290);
    }
}

/* Adds predicate `fn` with argument `c` to the current packet record of channel `a`; the packet
   is only sent when all its predicates return non-zero (0x245ED0). Interrupts are held off
   around the pool pop when they are on. */
#ifdef NON_MATCHING
extern "C" void ig_ps2_packet_add_predicate(int a, int (*fn)(s64), s64 c)
{
    Ps2Chan* ch = D_0047A5A0[a];
    Ps2Item* it;
    unsigned int status;
    if (!D_0047A858) {
        ig_ps2_pool_grow(7, &D_0047A858);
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", ig_ps2_packet_add_predicate);
#endif

/* Returns all predicates of channel `i`'s next packet to the pool. */
extern "C" void func_00245E80(int i)
{
    Ps2Chan* c = D_0047A600[i];
    if (c->_10) {
        c->_14->_0C = D_0047A858;
        D_0047A858 = c->_10;
        c->_10 = 0;
    }
}

/* Returns 1 when every predicate of channel `ch`'s next packet returns non-zero (it stops at the
   first that fails), else 0. */
extern "C" int ig_ps2_packet_predicates_pass(int ch)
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

/* Fills the job pool D_0047A860 (pool 8). */
extern "C" void func_00245F50()
{
    D_0047A860 = 0;
    ig_ps2_pool_grow(8, &D_0047A860);
}

/* Queues job `fn(c)` on the current packet record of channel `a`, to run when that packet's
   transfer ends (GS memory uploads and read-backs use it). */
extern "C" void ig_ps2_packet_add_job(int a, int (*fn)(int), int c)
{
    Ps2Chan* ch = D_0047A5A0[a];
    Ps2Link* l;
    unsigned int status;
    if (!D_0047A860) {
        ig_ps2_pool_grow(8, &D_0047A860);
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

/* Returns all jobs of channel `ch`'s next packet to the job pool. */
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

/* Starts the DMA transfer of channel `ch`'s next packet. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00246090);

/* Starts channel `ch`'s next packet when the channel is free, the packet is ready, all its
   predicates pass and no read-back is running (D_0046EA90); counts VIF1 starts in D_0047A560. */
extern "C" void func_002462E0(int ch)
{
    Ps2Chan* c = D_0047A600[ch];
    if (D_0047A760[ch] && c->_40b0 && ig_ps2_packet_predicates_pass(ch) && !D_0046EA90) {
        func_00246090(ch);
        if (ch == 1) {
            D_0047A560++;
        }
    }
}

/* "p2PreviousFinishFuncDonePredicate": returns D_0047D508, ignoring its argument. */
extern "C" int p2PreviousFinishFuncDonePredicate(s64 value)
{
    return D_0047D508;
}

/* Returns the 64-bit word 0 of the current VIF1 packet record (the stamp of timed callbacks),
   first giving that packet the predicate 0x246380 once. */
#ifdef NON_MATCHING
extern "C" s64 func_00246390()
{
    Ps2Sched* s = D_0047A5A4;
    if (s->_40b1 != 1) {
        s->_40b1 = 1;
        ig_ps2_packet_add_predicate(1, p2PreviousFinishFuncDonePredicate, 0);
    }
    return s->_00;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00246390);
#endif
