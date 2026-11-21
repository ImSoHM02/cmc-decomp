/* GS memory blocks and timers of the PS2 layer (handbook 2.10): the block records (textures,
   CLUTs, render targets) with their placement in GS memory, upload and binding, the texture
   register setters (TEX0 function, CLAMP, TEXA), the EE timer alarms and sleeps, the microcode
   symbol table, the viewport transform and the semaphores the draw thread waits on. */
#include "common.h"
#include "alchemy/ps2layer.h"
#include <stdio.h>
extern int D_004743F0;
extern short D_0047A4A4;
extern float D_003FCB50;
extern float D_0047D8D0;
extern float D_0047D8D4;
extern float D_0047D8D8;
extern int D_0047D8DC;
extern float D_0047D8E0;
extern float D_0047D8E4;
extern float D_0047D8E8;
extern int D_0047D8EC;
extern "C" void func_00261580();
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
struct Ps2DrawMode { char _00[0x30]; Ps2Tex0 _30; Ps2Tex0 _38; Ps2Clamp _40; Ps2Clamp _48; char _50[0x18]; unsigned short _68b0 : 1; unsigned short _68b1 : 1; unsigned short _68b2 : 3; unsigned short _68b5 : 1; unsigned short _68b6 : 3; unsigned short _68b9 : 7; unsigned char _6Alo : 3; unsigned char _6Ab3 : 2; char _6B; unsigned short _6Clo : 12; char _6E[2]; unsigned short _70b0 : 1; unsigned short _70b1 : 1; unsigned short _70b2 : 3; unsigned short _70b5 : 1; unsigned short _70b6 : 3; unsigned short _70b9 : 7; unsigned char _72lo : 3; unsigned char _72b3 : 2; char _73; unsigned short _74lo : 12; char _76[0x12]; Ps2GsReg _088; Ps2GsReg _090; char _098[0x18]; s64 _0B0; char _0B8[0x20]; char _D8; unsigned char _D9lo : 7; unsigned char _D9b7 : 1; char _DA[2]; char _DC; char _DD[0x83]; Ps2GsReg _160; Ps2GsReg _168; Ps2GsReg _170; Ps2GsReg _178; };
extern Ps2DrawMode* D_0047C420;
extern int D_003F94D8;
extern s64 D_0047C4E8;
extern int D_0047D5F0;
extern "C" s64 p2readGSPrivRegister(int size);
extern "C" int iReferSemaStatus(int sema, Ps2SemaParam* param);
extern "C" int iSignalSema(int sema);

extern "C" int func_002464F0(int i, s64 value);

struct Ps2Sched { s64 _00; char _08[0x18]; int _20; char _24[4]; int _28; char _2C[4]; int _30; char _34[0xC]; unsigned char _40b0 : 1; unsigned char _40b1 : 1; };
extern Ps2Sched* D_0047A5A4;
extern int D_0047D660;
extern Ps2VramBlock* D_0047D6B8;
extern int D_0047A9D0;
extern int D_0047C6C8;
extern "C" void ig_ps2_packet_flush(int a);

extern int D_0047D890;
extern "C" void ig_ps2_timer_init();
extern "C" void ig_ps2_timer_shutdown();

extern int D_0047D718;
extern int D_0047D720;
extern u64 D_0047D778;
extern int D_0047D8A0;
extern int D_0047DC10;
extern int D_0047DC18;
extern "C" void ig_ps2_sleep_usec(int usec);
extern "C" int SignalSema(int sema);

/* Interrupt-time work for the GS interrupt handler 0x24D270: counts the interrupt in D_0047D5F0,
   keeps SIGLBLID (0x24DD50(0x48)) in D_0047D590 and signals semaphore D_0047D550 unless it is
   already at its maximum. */
extern "C" void func_0025BE10()
{
    Ps2SemaParam st;
    D_0047D5F0++;
    D_0047D590 = p2readGSPrivRegister(0x48);
    iReferSemaStatus(D_0047D550, &st);
    if (st.count != st.max_count) {
        iSignalSema(D_0047D550);
    }
}

/* Flushes the VIF1 packet buffer (0x244ED0(1)) when it holds data or has a predicate queued. */
extern "C" void func_0025BE80()
{
    Ps2Sched* s = D_0047A5A4;
    if (s->_20 != s->_30 || s->_40b1) {
        ig_ps2_packet_flush(1);
    }
}

/* Stores mode `v` for the current context in D_0047D600 and packs it, with state bit 10, into
   the context's nibble of D_0047C6C0 (dirty 0x111). igPsx2VisualContext's slot 0x24C calls it. */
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

/* Returns the height (0x3E) of a GS memory block; the viewport uses it for a render target. */
extern "C" int func_0025BF60(unsigned short* p)
{
    return p[0x1F];
}

/* Takes a GS memory block record from the free list D_0047D6B8 (pool 10), counts it in
   D_0047D660 and clears its state, links and flags. */
extern "C" Ps2VramBlock* ig_ps2_vram_block_alloc(void)
{
    Ps2VramBlock* t;
    if (!D_0047D6B8) {
        ig_ps2_pool_grow(10, &D_0047D6B8);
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

/* Returns a GS memory block record to the free list. */
extern "C" void ig_ps2_vram_block_release(Ps2VramBlock* t)
{
    D_0047D660--;
    t->_state = 0;
    t->_08 = 0;
    t->_00 = 0;
    t->_18 = D_0047D6B8;
    t->_1C = 0;
    D_0047D6B8 = t;
}

/* Sets up GS memory management for setDisplayMode: one free block from the end of the frame
   buffers to 0x4000 (4 MB in 256-byte units), the 17 slots and the update mask cleared, the
   "textureLoadedPredicate"/"textureDeferredPredicate" names registered when D_003F8C80 is set, and
   TEXA reset (0x25D510(0, 0x80, 0)). */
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
extern "C" int textureDeferredPredicate(s64 value);
extern "C" int textureLoadedPredicate(s64 value);
extern "C" void ig_ps2_gs_set_texa(unsigned char a, unsigned char b, int c);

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
    ig_ps2_pool_grow(10, &D_0047D6B8);
    t = ig_ps2_vram_block_alloc();
    D_0047D6C0 = t;
    t->_18 = NULL;
    D_0047D6C0->_1C = 0;
    func_00243C10(&t->_38);
    t->_40 = D_0047D640 - t->_38;
    D_0047D6C8 = D_0047D6C0;
    D_0047D668 = t->_38;
    if (D_003F8C80) {
        printf(D_0043B620, D_0047D668);
        ig_ps2_predicate_register(textureLoadedPredicate, D_0043B640);
        ig_ps2_predicate_register(textureDeferredPredicate, D_0043B660);
    }
    i = 0;
    do {
        D_0047D670[i] = 0;
        i++;
    } while (i < 16);
    ig_ps2_gs_set_texa(0, 0x80, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C070);
#endif

/* Job queued by 0x25F640: moves a block from state 4 to 5 when 0x2464F0(1, word 0x08)
   returns non-zero. */
extern "C" void func_0025C1C0(Ps2VramBlock* t)
{
    if (t->_state == 4 && func_002464F0(1, t->_08)) {
        t->_state = 5;
    }
}

/* Job queued by 0x25D580: moves a block from state 2 to 3. */
extern "C" void func_0025C230(Ps2VramBlock* block)
{
    if (block->_state == 2) {
        block->_state = 3;
    }
}

/* Binds a GS memory block as the current texture: sets TEX0_1 or TEX0_2 from the block (base
   from a frame buffer for kinds 1-3); a block with a CLUT list node goes to 0x240A10 instead
   (handbook ps2l11). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_vram_block_bind);

/* Called by 0x25F770 after binding a block; it makes no calls (register setup for the bound
   texture, not read yet). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C5C0);

/* Keeps texture function `v` (2 bits) for the current context in D_0047C6C8. */
extern "C" void func_0025CCB0(int v)
{
    int sh = D_0047A9D0 * 2;
    D_0047C6C8 &= ~(3 << sh);
    D_0047C6C8 |= (v & 3) << sh;
}

/* Sets the texture function TFX of TEX0 (modulate, decal, highlight, highlight2) for the current
   context. igPsx2VisualContext's slot 0x244 calls it. */
extern "C" void ig_ps2_gs_set_tfx(int mode)
{
    func_0025CCB0(mode);
    if (D_0047A9D0 == 0) {
        D_0047D670[D_0047A9D0] = mode;
        D_0047C420->_30.TFX = mode;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x40;
    } else {
        D_0047D670[D_0047A9D0] = mode;
        D_0047C420->_38.TFX = mode;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x80;
        if (D_0047A9D0 == 1) {
            func_002525C0();
        }
    }
    D_003F94D8 |= 0x11;
}

/* Sets TFX and TCC (use the texture's alpha) of TEX0 for the current context. */
extern "C" void ig_ps2_gs_set_tfx_tcc(int mode, int flag)
{
    func_0025CCB0(mode);
    if (D_0047A9D0 == 0) {
        D_0047D670[D_0047A9D0] = mode;
        D_0047C420->_30.TFX = mode;
        D_0047C420->_30.TCC = flag;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x40;
    } else {
        D_0047D670[D_0047A9D0] = mode;
        D_0047C420->_38.TFX = mode;
        D_0047C420->_38.TCC = flag;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x80;
        if (D_0047A9D0 == 1) {
            func_002525C0();
        }
    }
    D_003F94D8 |= 0x11;
}

/* Sets the texture wrap modes and clamp region in CLAMP_1/CLAMP_2 (WMS, WMT, MINU, MAXU, MINV,
   MAXV). */
#ifdef NON_MATCHING
extern "C" void ig_ps2_gs_set_clamp(int wms, int wmt, int minu, int maxu, int minv, int maxv, int flag)
{
    if (D_0047A9D0 == 0) {
        D_0047C420->_30.TCC = flag;
        D_0047C420->_40.WMS = wms;
        D_0047C420->_40.WMT = wmt;
        D_0047C420->_40.MINU = minu;
        D_0047C420->_40.MAXU = maxu;
        D_0047C420->_40.MINV = minv;
        D_0047C420->_40.MAXV = maxv;
        D_003F94D8 |= 0x40;
        D_0047C4E8 |= 0x140;
    } else {
        D_0047C420->_38.TCC = flag;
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_gs_set_clamp);
#endif

/* Sets an enable bit and a function field in the context's register copy at 0x68 (0x70 for
   context 1). igPsx2VisualContext's slot 0x2A0 calls it. */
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

/* Sets an enable bit, a 3-bit method and a reference value in the register copy at 0x68 (0x70
   for context 1). Called by setDisplayMode. */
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

/* Sets TEXA (copy 0xD8): TA0 = `a`, TA1 = `b` (the alpha given to 16-bit texels) and AEM = `c`. */
extern "C" void ig_ps2_gs_set_texa(unsigned char a, unsigned char b, int c)
{
    D_0047C420->_D8 = a;
    D_0047C420->_DC = b;
    D_0047C420->_D9b7 = c;
    D_003F94D8 |= 0x40;
    D_0047C4E8 |= 0x8000000;
}

/* Uploads a GS memory block's image: sends the transfer registers with 0x24DB90, flushes, and
   queues 0x25C230 (state 2 to 3) to run when the transfer ends. Called by 0x25F770. */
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

/* One of the three paths of igPsx2VisualContext's slot 0x2A0 (eight int arguments): places the
   blocks it uses with 0x25F460 and draws with the registers it sends through 0x24D4D0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025DA80);

/* The second path of igPsx2VisualContext's slot 0x2A0, built like 0x25DA80. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025E280);

/* The third path of igPsx2VisualContext's slot 0x2A0, built like 0x25DA80. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025E640);

/* Part of igPsx2VisualContext's slots 0xB8 and 0xBC: places a block with 0x25F460 and sends
   registers through 0x24D4D0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025EA10);

/* Writes register copies for the current render target D_0047A4B0 (or the display buffers when
   it is -1) for igPsx2VisualContext's slot 0xB8. */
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

/* Returns the draw sequence that last used the block (word 0), which igPsx2VisualContext waits
   for before freeing it. */
extern "C" s64 func_0025EEE0(Ps2VramBlock* block)
{
    return block->_00;
}

/* Gives a block the area of a free run found by 0x25F2C0, taking a record for the rest
   (0x25BF70) or returning one (0x25C020). Called by 0x25F460. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025EEF0);

/* Searches the block list for a free run of GS memory big enough for `req`; returns where it
   starts and the size in the out arguments (strict asks for an exact fit). */
#ifdef NON_MATCHING
extern "C" Ps2VramBlock* ig_ps2_vram_find_free_run(Ps2VramBlock* req, int* out, int strict, s64* outSize)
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_vram_find_free_run);
#endif

/* Places a block in GS memory: finds a free run with 0x25F2C0 and takes it with 0x25EEF0 (it
   also calls 0x244ED0, 0x245DA0 and 0x25BBC0, so it can flush and wait for blocks in use). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_vram_block_place);

extern "C" int DIntr(void);
extern "C" int EIntr(void);
extern "C" void ig_ps2_packet_add_job(int list, void (*fn)(Ps2VramBlock*), Ps2VramBlock* arg);

/* Queues a block's upload: with interrupts off it sets state 4, stamps it with the current VIF1
   packet (word 0x08) and queues 0x25C1C0 on that packet. */
extern "C" void func_0025F640(Ps2VramBlock* block)
{
    Ps2VramBlock* p = block->_next;
    if (block->_48 == 0) {
        DIntr();
        block->_state = 4;
        block->_08 = D_0047A5A4->_00;
        ig_ps2_packet_add_job(1, func_0025C1C0, block);
        if (block->_24 != NULL) {
            block->_24->_state = 4;
            block->_24->_08 = D_0047A5A4->_00;
            ig_ps2_packet_add_job(1, func_0025C1C0, block->_24);
        }
        while (p != NULL) {
            if (p->_state != 1) {
                p->_state = 4;
                p->_08 = D_0047A5A4->_00;
                ig_ps2_packet_add_job(1, func_0025C1C0, p);
            }
            p = p->_next;
        }
        EIntr();
    }
}

/* Makes a block ready for drawing and binds it: places it (0x25F460), uploads it when needed
   (0x25D580, 0x25F640) and binds it with 0x25C270 and 0x25C5C0 (0x240A10 for a CLUT node).
   Called by igPsx2VisualContext's slot 0x1F0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F770);

extern int D_0047D6B0;
extern int D_003F9790[];
extern unsigned int D_003F9710[];
extern char D_0043B6C0[];
extern "C" int printf(const char* fmt, ...);

/* p2LoadTexture (its own error string): makes a GS memory block record for a w x h image of
   format `z`, with its TEX0 fields and page count (handbook alch268); -1 for an unknown format. */
extern "C" Ps2VramBlock* p2LoadTexture(int arg0, int w, int h, int z, int kind)
{
    Ps2VramBlock* t;
    int i;
    int j;

    t = ig_ps2_vram_block_alloc();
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

/* Called by igPsx2TexEntry's GS upload 0x1C3E40; it walks a list (see its hard-functions row). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260350);

/* Gives a block its CLUT block (0x24). */
extern "C" void func_00260390(Ps2VramBlock* block, Ps2VramBlock* clut)
{
    block->_24 = clut;
}

/* Marks a block's image changed (state 6) unless it is in state 1. */
extern "C" void func_002603A0(Ps2VramBlock* block)
{
    if (block->_state != 1) {
        block->_state = 6;
    }
}

/* Marks a block changed like 0x2603A0 and stores `value` at 0x30. */
extern "C" void func_002603E0(Ps2VramBlock* block, int value)
{
    if (block->_state != 1) {
        block->_state = 6;
    }
    block->_30 = value;
}

/* Marks slot `bit` (1-16) for the next update pass 0x260450 (mask D_0047D718). */
extern "C" void func_00260420(int bit)
{
    if (bit > 0) {
        D_0047D718 |= 1 << bit;
    }
}

/* Update pass: when block `t` is pending (byte 0x48) and not busy, queues its upload and those of
   the marked slots in state 2 or 3, then clears the mask (handbook alch92). */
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

/* Stores `value` in D_0047D720; only igPsx2VisualContext's slot 0x78 calls it. */
extern "C" void func_00260580(int value)
{
    D_0047D720 = value;
}

/* Frees a block: unlinks it, merges its area with free neighbours and returns the record; it
   also schedules 0x246460 at the block's release time (handbook ps2l6, sig28). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_vram_block_free);

/* Starts the layer's timers on the first of nested calls (count D_0047D890): 0x260900. */
extern "C" void ig_ps2_timer_start()
{
    if (D_0047D890++ == 0) {
        ig_ps2_timer_init();
    }
}

/* Timer shutdown: disables and removes the Timer 0 and Timer 1 interrupt handlers (INTC 9 and
   10), wakes every pending alarm by signalling its semaphore, and deletes semaphore D_0047D888. */
extern "C" void ig_ps2_timer_shutdown()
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

/* Stops the timers (0x260840) when the last nested user leaves. Called by the display close. */
extern "C" void ig_ps2_timer_stop()
{
    if (--D_0047D890 == 0) {
        ig_ps2_timer_shutdown();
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

/* Sets up the EE timers: Timer 0 for the alarms (INTC 9, handler 0x260C20; T0_MODE shadow
   D_0047D780, bus clock / 16), Timer 1 as a free-running clock (INTC 10, handler 0x260B90), the
   pool of 20 alarm nodes at D_0047D790 and the semaphore D_0047D888. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_timer_init);

/* Timer 1 overflow interrupt handler: counts overflows into D_0047D778, the high part of the
   layer's clock. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_timer1_overflow_handler);

/* Timer 0 interrupt handler: takes the due alarms off the delta list D_0047D880, signals their
   semaphores and re-arms the timer for the next one (0x261070). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_timer0_alarm_handler);

/* Returns in `out` the 32-bit clock: Timer 1's count in the low half and its overflow count in
   the high half (bus clock / 16 ticks). */
extern "C" void ig_ps2_timer_get_ticks(unsigned int* out)
{
    *out = *(volatile int*)0x10000800 | ((int)D_0047D778 << 16);
}

/* Returns in `out` the same clock in nanoseconds (ticks * 10^9 / 9216000). igPsx2LongTimer's
   slot 0x8C reads it. */
extern "C" void ig_ps2_timer_get_nanoseconds(long* out)
{
    *out = ((*(volatile unsigned int*)0x10000800 | (D_0047D778 << 16)) * 1000000000) / 9216000;
}

/* Sleeps `msec` milliseconds (0x260F10). */
extern "C" void ig_ps2_sleep_msec(int msec)
{
    ig_ps2_sleep_usec(msec * 1000);
}

extern const Ps2SemaParam D_003F98D0;
extern int D_0047D75C;
extern "C" int CreateSema(Ps2SemaParam* param);
extern "C" void ig_ps2_alarm_set(int sema, int usec);
/* Sleeps `usec` microseconds: arms an alarm (0x2611A0) on a new semaphore and waits on it,
   adding the clock ticks slept to D_0047D75C. igPsx2Thread's sleep slots call it. */
extern "C" void ig_ps2_sleep_usec(int usec)
{
    unsigned int end;
    unsigned int start;
    Ps2SemaParam param = D_003F98D0;
    int sema = CreateSema(&param);
    ig_ps2_alarm_set(sema, usec);
    ig_ps2_timer_get_ticks(&start);
    WaitSema(sema);
    ig_ps2_timer_get_ticks(&end);
    D_0047D75C += end - start;
    DeleteSema(sema);
}

/* Inserts alarm node `n` due in `t` ticks into the delta list D_0047D880, where each node's
   word 4 holds its delay after the node before it. */
#ifdef NON_MATCHING
extern "C" void ig_ps2_alarm_insert(Ps2Delta* n, int t)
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_alarm_insert);
#endif

/* Arms Timer 0 for the first alarm of the delta list: its delay times 576 is split into full
   0xFFFF rounds (D_0047D768) and a remainder written to T0_COMP, T0_COUNT is zeroed and the mode
   shadow D_0047D770 set to bus clock / 256 with compare interrupts. */
#ifdef NON_MATCHING
extern Ps2TMode D_0047D770;
extern int D_0047D768;

extern "C" void ig_ps2_alarm_arm_timer()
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_alarm_arm_timer);
#endif

/* Arms an alarm that signals semaphore `sema` after `usec` microseconds: takes an alarm node
   (printing "TimerCallback resource exhausted." when none is left), inserts it with 0x260FB0
   and re-arms Timer 0 with 0x261070. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_alarm_set);

/* Opens the symbol table string D_003F98F0 ("name;value;..." pairs) with base address `b`: the
   first call splits it at the semicolons and keeps its length. Returns 1. */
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

/* Clears the symbol table's base address. */
extern "C" void func_002613D0()
{
    D_0047D8A0 = 0;
}

extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);

/* Looks up symbol `name` in the table: returns the base plus the value after it (atoi), or -1.
   The microcode table reader uses it for the "vu1_entry_" names. */
extern "C" int ig_ps2_symbol_find(const char* name)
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
extern "C" void ig_ps2_viewport_set(int x, int y, int w, int h, float zmin, float zmax);

/* Sets the depth offset D_0047D8C8 (added twice to the viewport's depth centre) and rebuilds the
   viewport from its stored values. igPsx2DecalExt's slot 0x70 calls it. */
extern "C" void func_002614B0(int value)
{
    D_0047D8C8 = value;
    if (D_0047A49A == 0 && D_0047A498 > 0 && D_0047A4B0 == -1) {
        D_0047D8B4 *= 2.0f;
        D_0047D8BC *= 2.0f;
    }
    ig_ps2_viewport_set((int)D_0047D8B0, (int)D_0047D8B4, (int)D_0047D8B8, (int)D_0047D8BC, D_0047D8C0, D_0047D8C4);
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

/* Sends the viewport transform to VU memory: a 0x30-byte packet with the scale vector
   (D_0047D8D0-D8) and the offset vector (D_0047D8E0-E8 plus D_0047D8F0/F4, and half a pixel on
   the odd field in field mode). */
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
            ig_ps2_packet_flush(1);
        }
    }
}

extern int D_0047D8F8;

/* Sets the viewport: stores the rectangle and depth range, computes the scale and offset vectors
   from the screen origin, the depth buffer's range and the depth offset, and sends them with
   0x261580 (handbook 2.10, ps2l16). */
#ifdef NON_MATCHING
extern "C" void ig_ps2_viewport_set(int x, int y, int w, int h, float zmin, float zmax)
{
    int bits;
    float scale;
    float half;
    int n;
    int top;
    if (D_004743F0 != 0) {
        x = 0x11E;
        y = 0xC6;
        w = 0x35;
        h = 0x25;
    }
    if (D_0047A49A == 0 && D_0047A498 > 0 && D_0047A4B0 == -1) {
        y = y / 2;
        h = h / 2;
    }
    n = D_0047A4A4;
    bits = (int)((1LL << (n == 0x20 ? 0x18 : n)) - 1);
    bits &= ~0xF;
    scale = (float)bits;
    if (D_0047A4B0 < 0) {
        top = D_0047A492;
    } else {
        if (D_0047A4B8 > -1) {
            switch (((unsigned short*)D_0047A4B8)[0x21]) {
            case 11:
            case 12:
                scale = 0xFFFF;
                break;
            case 9:
            case 10:
            default:
                scale = 0xFFFFFF;
                break;
            }
        }
        top = func_0025BF60((unsigned short*)D_0047A4B0);
    }
    D_0047D8C0 = zmin;
    D_0047D8C4 = zmax;
    D_0047D8DC = 0;
    D_0047D8B8 = (float)w;
    D_0047D8B0 = (float)x;
    half = (float)w / 2.0f;
    D_0047D8D4 = (float)-h / 2.0f * D_003FCB50;
    bits += D_0047D8C8 * 2;
    D_0047D8D0 = half * D_003FCB50;
    D_0047D8B4 = (float)y;
    D_0047D8BC = (float)h;
    D_0047D8D8 = scale * ((zmax - zmin) / 2.0f);
    D_0047D8E0 = (float)(D_0047C420->_088._h[0] / 16) + ((float)x + half);
    D_0047D8E4 = (float)(D_0047C420->_088._h[2] / 16) + ((float)top - ((float)y + (float)h / 2.0f));
    D_0047D8EC = 0;
    D_0047D8E8 = (float)bits * ((zmax + zmin) / 2.0f);
    func_00261580();
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", ig_ps2_viewport_set);
#endif

/* Returns D_0047D8F8. */
extern "C" int func_00261A40()
{
    return D_0047D8F8;
}

/* Creates the two semaphores D_0047DC08/D_0047DC10 from the parameter blocks at D_003FCB80 and
   D_003FCBA0, and links the 64 12-byte nodes at D_0047D900 into the free list D_0047DC00.
   Called by setDisplayMode. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261A50);

/* Waits on semaphore D_0047DC10 (kept in D_0047A550 while waiting), adds the time waited to
   D_0047D764 and stores `x` in D_0047DC18. */
#ifdef NON_MATCHING
extern "C" void func_00261B10(int x)
{
    unsigned int end;
    unsigned int start;
    ig_ps2_timer_get_ticks(&start);
    D_0047A550 = D_0047DC10;
    WaitSema(D_0047DC10);
    D_0047A550 = -1;
    ig_ps2_timer_get_ticks(&end);
    D_0047DC18 = x;
    D_0047D764 += end - start;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261B10);
#endif

/* Clears D_0047DC18 and signals semaphore D_0047DC10, releasing a 0x261B10 waiter. */
extern "C" void func_00261B90()
{
    D_0047DC18 = 0;
    SignalSema(D_0047DC10);
}

/* Builds the layer's fixed packet templates (16-byte DMA tags from D_003FCBC0 with an end tag),
   resets the vertex writers' cached values (0x261EF0, 0x261F10), writes 2 to 0x10003C20 and
   flushes. Called by setDisplayMode. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261BB0);
