/* Draw path of the PS2 layer (handbook 2.10): the packet sequence waits and named wait
   conditions, GS memory readback, the VIF packet writers for vertex data, the draw-arrays entries
   per primitive, the GS register senders and privileged register access, the GS interrupt
   handler, and the light slots and lighting data for the vertex microcode. */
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
extern "C" s64 p2readGSPrivRegister(int size);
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

/* Registers a named wait condition: stores `condition` and `name` in the first free one of the 10
   slots at D_0047A870 (a slot is free while its function is 0). The registered names are the
   functions' own names, such as "textureLoadedPredicate". */
extern "C" void ig_ps2_predicate_register(int (*condition)(s64), const char* name)
{
    int i = 0;
    while (i < 10 && D_0047A870[i]._00 != 0) {
        i++;
    }
    D_0047A870[i]._00 = condition;
    D_0047A870[i]._04 = name;
}

/* Wait condition registered as "textureDeferredPredicate": returns whether channel 1's finished
   packet sequence (D_0047A680[1]) has reached `value`. */
extern "C" int textureDeferredPredicate(s64 value)
{
    return D_0047A688 >= value;
}

/* Wait condition registered as "textureLoadedPredicate": returns whether channel 2's (GIF)
   finished packet sequence (D_0047A680[2]) has reached `value`. */
extern "C" int textureLoadedPredicate(s64 value)
{
    return D_0047A690 >= value;
}

/* Returns 1 when channel `i` has a current packet D_0047A600[i] that is neither its ring head
   D_0047A5A0[i] nor `p`, else 0. */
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

/* Returns whether channel `i`'s finished packet sequence D_0047A680[i] equals `value`. */
extern "C" int func_002464F0(int i, s64 value)
{
    return value == D_0047A680[i];
}

/* Wakes the thread that waits for a packet sequence in 0x246550: signals semaphore D_0047A6D0 from
   interrupt context. */
extern "C" void func_00246510()
{
    iSignalSema(D_0047A6D0);
}

/* Returns the sequence number of the current GIF packet (D_0047A5A4) and marks the packet (bit 2
   of its flags at 0x40) so the number is waited on. */
extern "C" s64 func_00246520()
{
    Ps2Sched* s = D_0047A5A4;
    s64 r = s->_00;
    s->_40b2 = 1;
    return r;
}

/* Waits until channel `ch` has finished packet sequence `seq` (D_0047A680[ch]): it records `seq`
   in D_0047A6E0[ch], sets bit 1 of D_0047EC40, flushes with 0x25BE80 and sleeps on semaphore
   D_0047A6D0 until the count is reached, adding the Timer 1 ticks spent waiting to D_0047D74C.
   igPsx2VertexArray1_1 calls it before it frees vertex data the GS may still read. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_packet_wait_sequence);

/* Returns whether channel `i`'s finished packet sequence D_0047A680[i] has reached `value`. */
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

/* Shuts down the three packet channels: for each it releases the pool (0x258D40), frees every
   packet's buffer and then the ring records (tag 0x13), and resets the channel's head, sequence
   counters, wait value and flags. */
extern "C" void ig_ps2_packet_channels_shutdown()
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_packet_channels_shutdown);
#endif

/* Hand-written busy wait: loops on `bc0f` until COP0 condition 0 (the DMA-end flag) is set, then
   returns without touching any register. */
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

/* Reads GS memory back to the EE for 0x258310 and 0x258890: with DMA disabled it waits for the GIF
   to go idle (with a timeout), turns the VIF1 FIFO round (VIF1_STAT FDR and the BUSDIR register
   0x44 through 0x24DE90), reads the data from the FIFO at 0x10005000 with a `sync` and 0x2468E0
   wait per transfer, then restores the direction and enables DMA again. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_gs_readback_fifo);

extern Ps2VifCode D_003F8F18;
extern Ps2GifTag D_003F8F20;
extern int D_0043B398;

static inline void put8(char** pp, char v)
{
    *(*pp)++ = v;
}

/* Writes `count` 3-byte elements from `data + first * 3` into the packet at `*pp`: a GIF tag
   (template D_003F8F20) whose qword count is filled in last, the VIF code from D_003F8F18 with the
   count and the address D_003F94FA | 0xC000, the bytes, zero padding to 4 bytes and filler words
   (D_0043B398) to 16. */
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

/* Same packet as 0x246C40 for 16-bit elements: templates D_003F8F30/D_003F8F40 and filler word
   D_0043B3A0. */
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

/* Same packet as 0x246C40 for 8-bit elements: templates D_003F8F50/D_003F8F60 and filler word
   D_0043B3A8. */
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

/* Sets the texture coordinate array of texture unit `unit` (D_0047A960[unit]) for the next draw. */
extern "C" void func_00246FF0(int unit, void* texCoords)
{
    D_0047A960[unit] = texCoords;
}

/* Sets the vertex arrays the next draw reads: positions, normals, colours and the texture
   coordinates of unit 0. */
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

/* Draws `count` vertices as points (primitive 0): sets the primitive and the no-colours flag
   (dirty bits), picks the writer from D_0047A8C8 bit 5 (0x24A060 after the attribute setup, else
   0x24A720 after a state flush), adds the count to the statistics and writes the vertices in
   chunks of D_003F9506. */
extern "C" void ig_ps2_draw_points(unsigned int count)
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

/* Draws `count` vertices as lines (primitive 1), as 0x247040 does, with an even chunk size so no
   line is split. */
extern "C" void ig_ps2_draw_lines(unsigned int count)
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

/* Draws a line strip (primitive 2), as 0x247040 does, with an even chunk size. */
extern "C" void ig_ps2_draw_line_strip(unsigned int count)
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

/* Draws `count` vertices as triangles (primitive 3), as 0x247040 does, with a chunk size that is a
   multiple of 3. */
extern "C" void ig_ps2_draw_triangles(unsigned int count)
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

/* Draws a triangle strip (primitive 4), as 0x247040 does. */
extern "C" void ig_ps2_draw_triangle_strip(unsigned int count)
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

/* Draws a triangle fan (primitive 5), as 0x247040 does. */
extern "C" void ig_ps2_draw_triangle_fan(unsigned int count)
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

/* Draws `count` strips whose vertex counts are in `lengths` (primitive 7), as 0x247040 does; a
   strip longer than the chunk size is split, and the packet buffer is flushed when it fills. */
extern "C" void ig_ps2_draw_strips(int count, int* lengths)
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_draw_strips);
#endif

/* Draws an indexed triangle strip (primitive 4): the prologue of 0x247040, then the 16-bit
   `indices` in chunks through the indexed writer 0x24C220. */
extern "C" void ig_ps2_draw_indexed_triangle_strip(unsigned int count, unsigned short* indices)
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

/* Draws indexed triangles (primitive 3) through 0x24C220, in chunks that are a multiple of 3. */
extern "C" void ig_ps2_draw_indexed_triangles(unsigned int count, unsigned short* indices)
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

/* Draws an indexed triangle fan (primitive 5) through 0x24C220. */
extern "C" void ig_ps2_draw_indexed_triangle_fan(unsigned int count, unsigned short* indices)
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

/* Draws `count` vertices as sprites (primitive 6), as 0x247040 does. */
#ifdef NON_MATCHING
extern "C" void ig_ps2_draw_sprites(unsigned int count)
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_draw_sprites);
#endif

/* Draws indexed sprites (primitive 6) through 0x24C220. */
#ifdef NON_MATCHING
extern "C" void ig_ps2_draw_indexed_sprites(unsigned int count, unsigned short* indices)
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_draw_indexed_sprites);
#endif

/* Chunk writer used after the attribute setup: the indexed writer 0x24C220 while a render list is
   recorded (D_0047A4D0 == 1), else 0x24A720, both without indices. */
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

/* Pads a packet cursor to 16 bytes with the filler word D_0043B3B0. */
#ifdef NON_MATCHING
extern "C" void ig_ps2_packet_pad16(int** cursor)
{
    while (((int)*cursor & 0xF) != 0) {
        *(*cursor)++ = D_0043B3B0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_packet_pad16);
#endif

extern int D_003F8FA0;
extern int D_003F8FA4;
extern int D_003F8FA8;
extern int D_003F8FAC;
extern "C" void ig_ps2_packet_pad16(int** cursor);

/* Writes a VIF UNPACK of `count` elements of `size` bytes from `data` (in order, or picked by
   `index`) to VU address `addr`: with `qword` a DMA cnt tag (D_003F8FA0) first and the packet
   padded to 16 bytes and sized at the end (the tag is dropped when it carries nothing). */
extern "C" void ig_ps2_vif_write_unpack(unsigned int count, short* index, char* data, int addr, char** cursor,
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
        ig_ps2_packet_pad16((int**)cursor);
        n = (*cursor - (char*)start) / 16;
        *(unsigned short*)start = n - 1;
        if (*(unsigned short*)start == 0) {
            *cursor -= 16;
        }
    }
}

/* Writes a float into the vertex packet only when it differs from the one written last (cached
   with 0x261EF0/0x261F00), from the value at D_003F8FB8. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A260);

/* Writes the UNPACK header of a vertex chunk from the template D_003F8FC0 (D_003F8FB0 updated),
   with the attribute scales from 0x241A80 and sizes from 0x241B60, and caches its flag with
   0x261F10. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A340);

/* Non-indexed vertex chunk writer: packs `count` vertices from `start` of the current arrays
   (positions, normals, colours, texture coordinates) into VIF UNPACKs (0x24A0E0,
   0x246C40/0x246DA0/0x246ED0) for the vertex microcode and starts it, flushing the packet buffer
   when it fills. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024A720);

/* Copies one word from `src` to `dst` and returns `dst`. */
extern "C" int* func_0024C1E0(int* dst, int* src)
{
    *dst = *src;
    return dst;
}

/* Copies four words (a quadword) from `src` to `dst` and returns `dst`. */
extern "C" int* func_0024C1F0(int* dst, int* src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    return dst;
}

/* Indexed vertex chunk writer: the twin of 0x24A720 for `count` vertices picked by the 16-bit
   `indices` (or in order when it is 0). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024C220);

/* Copies the layer's 64-bit statistics into `out` (vertex counters from D_0047A8F0, timer counts,
   the free GS memory in bytes from 0x243C10 and the per-frame counters) for igPsx2VisualContext's
   statistics slots 0x2A8, 0x2AC, 0x3FC and 0x400. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024CC30);

/* Writes a packet from the template at D_003F9060 with the value D_0047A9C0 into the GIF buffer
   for igPsx2VisualContext's colour setters (slots 0xF8 and 0xFC), flushing the buffer when it
   fills. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024CF30);

/* Empty function; setDisplayMode calls it. */
extern "C" void func_0024D010()
{
}

/* Stores the point sprite value D_0047A8C0 (igPsx2PointSpriteExt slot 0x78) and sets dirty bits
   0x11. */
extern "C" void func_0024D020(int value)
{
    D_0047A8C0 = value;
    D_003F94D8 |= 0x11;
}

/* Returns the point sprite value D_0047A8C0. */
extern "C" int func_0024D040()
{
    return D_0047A8C0;
}

/* Sends the point sprite size (template D_003F9080 with D_0047A9C8) to the vertex microcode;
   igPsx2PointSpriteExt::setSpriteSize calls it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D050);

/* Stores mode D_003F8E68 (igPsx2VisualContext slot 0x3B0) and sets dirty bits 0x19. */
extern "C" void func_0024D150(int mode)
{
    D_003F8E68 = mode;
    D_003F94D8 |= 0x19;
}

/* Selects draw context 0: index D_0047A9D0 = 0 and D_0047C420 at the first 0x1C0-byte context. */
extern "C" void func_0024D170()
{
    D_0047A9D0 = 0;
    D_0047C420 = D_0047A9E0;
}

/* Stores the draw context count in D_0047A9D0 and points D_0047C420 at the context `count - 1` (0
   for a count below 2). */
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

/* Prints the GS revision and id read from CSR (register 0x40). */
extern "C" void func_0024D1D0()
{
    s64 v = p2readGSPrivRegister(0x40);
    printf(D_0043B3C0, (int)((v >> 24) & 0xFF), (int)((v >> 16) & 0xFF));
}

/* Returns whether the 64-bit count D_0047C4D8 (raised by 0x24D240) has reached `value`. */
extern "C" int func_0024D220(s64 value)
{
    return D_0047C4D8 >= value;
}

/* Raises the count D_0047C4D8 to the 64-bit value at `p[1]` when that is larger. */
extern "C" void func_0024D240(s64* p)
{
    if (p[1] > D_0047C4D8) {
        D_0047C4D8 = p[1];
    }
}

/* GS interrupt handler, installed by 0x24E050: masks all GS interrupts (IMR), reads CSR and writes
   its SIGNAL, FINISH and VSINT bits back to clear them, and unless D_0047A4C0 is set runs the
   finish work 0x25BAB0, the vblank handler 0x25B670 (counted in D_0047C4D0) and the signal handler
   0x25BE10 (counted in D_0047C4C8), then unmasks IMR. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_gs_interrupt_handler);

/* Sends the single GS register numbered `value` through 0x24D4D0. */
extern "C" void func_0024D400(int value)
{
    func_0024D4D0(1, &value);
}

/* Toggles the flag D_0046E7B4, writes D_STAT and sends GS registers from the list at D_003F90B0
   with 0x24DB90. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D430);

/* Sends the `count` GS registers numbered in `regs` from the draw context's mirror: in context 0
   through the vertex microcode's channel in chunks of 16 (a DMA tag, the VIF codes at
   D_0047C540/D_0047C550 with the microcode address from D_0047C4E0, a GIF tag with NREG and A+D
   pairs), in other contexts with 0x24DB90. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D4D0);

/* Same packet as 0x24D4D0 for the registers marked in the 64-bit mask D_0047C4E8. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D6B0);

/* Sends the registers marked in D_0047C4E8 (0x24D6B0) when any are; called from the state flush
   0x2546F0. */
extern "C" void func_0024D8B0()
{
    if (D_0047C4E8 != 0) {
        func_0024D6B0();
    }
}

/* Writes the fixed two-register A+D packet (GS registers 0x62 and 0x61 from mirror slots 0x37 and
   0x36) when a packet buffer is flushed. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024D8E0);

/* Writes the 0x40-byte GIF packet built from the template D_003F9140 when a packet buffer is
   flushed (handbook 2.10). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024DA70);

#ifdef NON_MATCHING
struct Ps2GifTagR { u64 _0 : 60; u64 _nreg : 4; s64 _regs; };
extern Ps2GifTagR D_003F9190;
extern Ps2GifTag D_003F9180;
extern Ps2Sched* D_0047A5A8;
extern unsigned char D_0047C4F0[];
extern "C" void func_00244560();
extern "C" void ig_ps2_packet_flush(int a);

/* Sends `count` GS registers numbered in `regs` from the draw context's mirror through the GIF
   packet buffer, 16 per chunk: a DMA tag, a GIF tag with NREG n and A+D for each register, then
   value and address pairs; with `flush` it flushes a full buffer. */
extern "C" void ig_ps2_gs_send_registers(int count, int* regs, int flush)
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_gs_send_registers);
#endif

extern char D_0043B3E0[];

/* Reads GS privileged register `reg` (0x00-0x0E at 0x12000000 + reg * 0x10, 0x40.. CSR, IMR,
   SIGLBLID and so on at 0x12001000) as a 64-bit value; prints "p2readGSPrivRegister(%d)" and
   returns 0 for others. */
extern "C" s64 p2readGSPrivRegister(int reg)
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

/* Writes the layer's 64-bit mirror of GS privileged register `reg` to the register (the write twin
   of 0x24DD50). */
extern "C" void ig_ps2_gs_priv_write(int reg)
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

/* Reads GS register 0x48 when the debug flag D_003F8C80 is set. */
extern "C" void func_0024E020()
{
    if (D_003F8C80 != 0) {
        p2readGSPrivRegister(0x48);
    }
}

/* Installs the GS interrupt handler 0x24D270 (AddIntcHandler, EnableIntc), builds the VIF code
   quads at D_0047C540/D_0047C550 and prints the GS revision (0x24D1D0). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", ig_ps2_gs_interrupt_init);

/* Fills the byte table D_0047C4F0 with the GS register address for each mirror slot, the address
   half of the A+D pairs. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E190);

/* Returns the number of enabled lights, D_0047C590. */
extern "C" int func_0024E430()
{
    return D_0047C590;
}

/* Stores the lighting on/off value D_003F92E8, sets dirty bits 0x84 and counts the change in
   D_0047C5B0. */
extern "C" void func_0024E440(int on)
{
    D_003F92E8 = on;
    D_003F94D8 |= 0x84;
    D_0047C5B0++;
}

/* Resets lighting: clears the 8 light slots D_0047C5E0 and the slots D_0047C600, turns render
   state 12 off, marks the light setup for rebuild (D_003F92E0) and turns the second lighting mode
   off (0x24E660). */
extern "C" void ig_ps2_lights_reset(void)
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

/* Enables light `i`: marks its record in use (0x80) and counts it in D_0047C590, then marks the
   light setup for rebuild. */
extern "C" void ig_ps2_light_enable(int i)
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

/* Disables light `i`: clears its in-use flag and count, empties slot `i` and marks the light setup
   for rebuild. */
extern "C" void ig_ps2_light_disable(int i)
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

/* Turns the second lighting mode D_0046EA94 on and marks the light setup for rebuild. */
extern "C" void func_0024E610(void)
{
    if (D_0046EA94 != 1) {
        D_0046EA94 = 1;
        D_003F92E0 = 1;
        D_0047C5A0++;
        D_003F94D8 |= 0x97;
    }
}

/* Turns the second lighting mode D_0046EA94 off, clears its feature bits in D_0047CA58 and marks
   the light setup for rebuild. */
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

/* Puts `light` in light slot `index` (D_0047C5E0), rebuilding the setup when its changed flag (bit
   3 of 0x7C) was set. */
extern "C" void ig_ps2_light_set(int index, void* light)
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

/* Stores the four-float colour of igPsx2VisualContext's slot 0x1C0 (part of the lighting state)
   in D_0047C580 and sets dirty bit 4. */
extern "C" void func_0024E740(const igVec4f* color)
{
    memcpy(D_0047C580, color, 0x10);
    D_003F94D8 |= 4;
}

/* Puts `record` in slot `index` of D_0047C600, rebuilding the light setup when its changed flag
   (bit 1 of 0x44) was set. */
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

/* Lighting part of the state flush 0x2543B0: from the enabled lights, the second lighting mode and
   the state word it picks the lighting path and sets the feature bits in D_0047CA58 and the light
   counts at D_0047C630.. that 0x2509B0 reads. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_0024E7F0);

/* Lighting and matrix part of the state flush 0x2546F0 (6816 bytes, with double-precision
   arithmetic): writes the data for the vertex microcode into the packet buffer, using 0x250B40 and
   0x250E00. */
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

/* Returns the number of qwords the vertex microcode needs per vertex batch for the current
   lighting path: 0x4E for the attribute path or state bit 22, else from the light counts and modes
   at D_0047C630... */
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

/* Stores value D_0047C578 (igPsx2VisualContext slot 0x184), counts the change and marks the light
   setup for rebuild. */
extern "C" void func_00250B00(int value)
{
    D_0047C578 = value;
    D_0047C5B0++;
    D_003F92E0 = 1;
    D_003F94D8 |= 5;
}

/* Writes the packet from the template at D_003F9320 into the packet buffer, after 0x251050 and
   0x250E00; called from 0x24EF10 and 0x2515F0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00250B40);

/* Builds the table at D_0047C670 from the light slots D_0047C5E0 and D_0047C5C8; called from
   0x24EF10, 0x250B40 and 0x251050. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00250E00);

/* Fills the light data at D_0047C670 from the records D_0047C600 and D_0047C5E0 and the
   colour D_0047C580, inverting a matrix with 0x251BA0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_00251050);

/* Sends matrices for igPsx2VisualContext's matrix slots 0x31C-0x328 to the vertex microcode
   (template D_003F9380, four quadwords per matrix), updating D_0047C660 and calling 0x250B40. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_246400", func_002515F0);
