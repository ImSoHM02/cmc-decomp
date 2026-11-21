/* State setup and frame timing of the PS2 layer (handbook 2.10): 4x4 matrix inversion, the
   render pass tests, igPsx2ParticleArray's particle buffer, the two-part dirty-state flush that
   works out the vertex microcode's features, layout and render lists (with a cache of built
   setups), GS memory readback and image upload, the record pools, and the frame start and end,
   vblank and finish handlers, timed callbacks and GS signal waits. */
#include "common.h"
#include "alchemy/ps2layer.h"
#include "math.h"
#include "alchemy/igMemoryPool.h"
extern int D_0047A550;
extern unsigned int D_0047D754;
extern volatile int D_0047EC40;
extern volatile int D_0047EC48;
extern "C" int WaitSema(int sema);
extern int D_0047D600[];

extern unsigned int D_004742F0[];
extern int D_0047A9D0;
extern int D_0047C6F8;
extern int D_0047D670[];
struct Ps2Alarm;
extern int D_0047D0B0[];
extern int D_0047D4B0;
extern int D_0047D4F8;
extern int D_0047D4B8;
extern volatile s64 D_0047D578;
extern volatile int D_0047D580;
extern int D_0047D538;
extern s64 D_0047D5D8;
extern short D_0047A49E;
extern "C" void ig_ps2_timed_callback_add(void (*fn)(Ps2Alarm*, int), int arg);
extern "C" void func_0025BE80();

struct Ps2Alarm { int _00; Ps2Alarm* _04; s64 _08; void (*_10)(Ps2Alarm*, int); int _14; };
extern Ps2Alarm* D_0047D510;
extern Ps2Alarm* D_0047D518;
extern Ps2Alarm* D_0047D520;
extern int D_0047D570;
extern "C" int DIntr(void);
extern "C" int EIntr(void);
extern "C" s64 func_00246390();

extern unsigned int D_004742F0[];
extern unsigned int D_0047CD38;
extern unsigned int D_0047CD48;

extern volatile int D_0047D530;
extern unsigned int D_0047D5B0;
extern s64 D_0047D5C0;
extern s64 D_0047D5C8;
extern s64 D_0047D5D0;
extern s64 D_003F96E0;

struct Ps2Obj18 { char _00[0x14]; Ps2Obj18* _14; };
extern Ps2Obj18* D_0047CA40[];

struct Ps2Attr { int _00; unsigned int _04; unsigned char _08; unsigned char _09; unsigned char _0A; unsigned char _0B; unsigned char _0C; char _0D[3]; char* _10; int _14; unsigned char _18; unsigned char _19; unsigned char _1A; unsigned char _1B; unsigned char _1C; char _1D[3]; short _20; short _22; short _24; short _26; short _28; short _2A; short _2C; short _2E; short _30; short _32; short _34; short _36; int _38; };

struct Ps2RegPair { int _00; int _04; };
struct Ps2RegShort4 { short _00; short _02; short _04; short _06; };
struct Ps2Fbp { unsigned short fbp : 9; };
struct Ps2DrawFrame {
    char _000[0x30];
    Ps2RegPair _030;
    Ps2RegPair _038;
    char _040[0x68 - 0x40];
    Ps2RegPair _068;
    Ps2RegPair _070;
    char _078[0x88 - 0x78];
    Ps2RegShort4 _088;
    Ps2RegShort4 _090;
    char _098[0xA0 - 0x98];
    unsigned int _0A0;
    char _0A4[0xB0 - 0xA4];
    unsigned char _0B0lo : 2;
    char _0B1[0x100 - 0xB1];
    Ps2RegPair _100;
    Ps2RegPair _108;
    Ps2RegPair _110;
    Ps2RegPair _118;
    char _120[0x138 - 0x120];
    Ps2RegPair _138;
    Ps2RegPair _140;
    char _148[0x150 - 0x148];
    Ps2RegPair _150;
    Ps2RegPair _158;
    union {
        Ps2RegPair _160;
        Ps2Fbp _160f;
    };
    Ps2RegPair _168;
    Ps2RegPair _170;
    Ps2RegPair _178;
    char _180[0x1A8 - 0x180];
    int _1A8;
    int _1AC;
    char _1B0[0x1C0 - 0x1B0];
};
extern Ps2DrawFrame* D_0047C420;
extern int D_0047D588;
extern int D_0047D5A8;
extern "C" void func_0024D400(int value);

extern int D_0047D060[];
extern int D_0047D064;
extern int D_0047D068;

struct Ps2Slot64q { s64 _00; int _08[8]; int _28; int _2C[5]; };
struct Ps2Buffer { int _00[3]; int _0C; int _10; Ps2Buffer* _next; };
extern Ps2Slot64q D_00474420[];
extern int D_003F94D8;
extern int D_0047C6F8;
extern int D_0047D088;
extern int D_0047D090;

extern s64 D_0047D4C0;
extern s64 D_0047D4C8;
extern s64 D_0047D4D0;
extern s64 D_0047D4D8;
extern volatile s64 D_0047D540;
extern short D_0047A4A0;
extern int D_0047D598;
extern int D_0047D5A0;
extern int D_0047D5E0;
extern int D_0047D5E8;

/* Writes the adjugate (transposed cofactor matrix) of the 4x4 float matrix `m` to `adj`, for the
   inverse in 0x251BA0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", ig_ps2_matrix_adjugate);

extern "C" void ig_ps2_matrix_adjugate(float* m, float* adj);
extern "C" float ig_ps2_det3(float a, float b, float c, float d, float e, float f, float g, float h, float i);
/* Inverts the 4x4 float matrix `m` into `out`: the adjugate from 0x251940 divided by the
   determinant, expanded by cofactors along row 0 with 0x251D90. */
extern "C" void ig_ps2_matrix_invert(float* m, float* out)
{
    float adj[16];
    float m33, m23, m13, m03;
    float m32, m22, m12, m02;
    float m31, m21, m11, m01;
    float m30, m20, m10, m00;
    float inv;
    int i;
    ig_ps2_matrix_adjugate(m, adj);
    m00 = m[0];
    m01 = m[1];
    m02 = m[2];
    m03 = m[3];
    m11 = m[5];
    m12 = m[6];
    m13 = m[7];
    m21 = m[9];
    m22 = m[10];
    m23 = m[11];
    m31 = m[13];
    m32 = m[14];
    m10 = m[4];
    m20 = m[8];
    m30 = m[12];
    m33 = m[15];
/* Returns the determinant of the 3x3 matrix given as nine floats, column by column. */
    inv = 1.0f / (m00 * ig_ps2_det3(m11, m21, m31, m12, m22, m32, m13, m23, m33)
                - m01 * ig_ps2_det3(m10, m20, m30, m12, m22, m32, m13, m23, m33)
                + m02 * ig_ps2_det3(m10, m20, m30, m11, m21, m31, m13, m23, m33)
                - m03 * ig_ps2_det3(m10, m20, m30, m11, m21, m31, m12, m22, m32));
    i = 0;
    do {
        out[i] = inv * adj[i];
        i++;
    } while (i < 16);
}

extern "C" float ig_ps2_det3(float a, float b, float c, float d, float e, float f, float g, float h, float i)
{
    return a * (e * i - f * h) - d * (b * i - c * h) + g * (b * f - c * e);
}

/* Stores the number of render passes less one (at least 0) in D_0047C6F8 and sets dirty bits
   0x191; igVisualContext's multi-pass count calls it. */
extern "C" void func_00251DD0(int count)
{
    D_0047C6F8 = count - 1 > 0 ? count - 1 : 0;
    D_003F94D8 |= 0x191;
}

extern s64 D_0047C4E8;
extern "C" {
/* Copies the second copy of six register pairs of the current draw context over the first (0x160
   to 0x168, 0x170 to 0x178, 0x138 to 0x140, 0x88 to 0x90, 0x100 to 0x108, 0x150 to 0x158), sets
   dirty bit 0x40 and marks the matching registers in the send mask D_0047C4E8. */
void func_00251E10(void)
{
    D_0047C420->_168 = D_0047C420->_160;
    D_0047C420->_178 = D_0047C420->_170;
    D_0047C420->_140 = D_0047C420->_138;
    D_0047C420->_090 = D_0047C420->_088;
    D_0047C420->_108 = D_0047C420->_100;
    D_0047C420->_158 = D_0047C420->_150;
    D_003F94D8 |= 0x40;
    D_0047C4E8 |= 0xA90200040000LL;
}
}

/* Pass test over the render passes (all of them when bit 23 of the current context word is set,
   else pass 0): returns 0 at the first pass whose bit 1 differs from `on` (or that has bit 10 set
   when `test`) while `r` is set, 1 at the first matching pass while `r` is clear, else `r`. */
extern "C" int func_00251EF0(int r, int on, int test)
{
    int b;
    unsigned int f;
    int n;
    int i;
    if ((D_004742F0[D_0047A9D0] >> 23) & 1) n = D_0047C6F8; else n = 0;
    for (i = 0; i <= n; i++) {
        f = D_004742F0[i];
        b = (f >> 1) & 1;
        if ((on != b || (test ? (f >> 10) & 1 : 0)) && r) {
            r = 0;
            break;
        }
        if (on == b && (test ? !((f >> 10) & 1) : 1) && !r) {
            r = 1;
            break;
        }
    }
    return r;
}

/* Same pass test as 0x251EF0 on bit 1 of each pass word together with the pass's mode in
   D_0047D670 being other than 1. */
#ifdef NON_MATCHING
extern "C" int func_00251FD0(int r)
{
    int b;
    int n = ((D_004742F0[D_0047A9D0] >> 23) & 1) ? D_0047C6F8 : 0;
    int i;
    for (i = 0; i <= n; i++) {
        b = (D_004742F0[i] >> 1) & 1;
        if ((!b || D_0047D670[i] != 1) && r) {
            r = 0;
            break;
        }
        if (b && D_0047D670[i] != 1 && !r) {
            r = 1;
            break;
        }
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00251FD0);
#endif

/* Returns 1 when a pass from `start` on has bits 1 and 10 set and its mode in D_0047D600 is 1 or
   3, else 0. */
#ifdef NON_MATCHING
extern "C" int func_00252090(int start)
{
    unsigned int f;
    int on;
    int test;
    int r = 0;
    int i;
    int n;
    if ((D_004742F0[D_0047A9D0] >> 23) & 1)
        n = D_0047C6F8;
    else
        n = 0;
    for (i = start; i <= n; i++) {
        f = D_004742F0[i];
        on = (f >> 1) & 1;
        test = (f >> 10) & 1;
        if (on && test && (D_0047D600[i] == 1 || D_0047D600[i] == 3)) {
            r = 1;
            break;
        }
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252090);
#endif

/* Returns the mode D_0047D600 of the passes that have bits 1 and 10 set (4 wins over the others),
   or -1 when there is none. */
#ifdef NON_MATCHING
extern "C" int func_00252140(void)
{
    unsigned int f;
    int on;
    int test;
    int r = -1;
    int i;
    int n;
    if ((D_004742F0[D_0047A9D0] >> 23) & 1)
        n = D_0047C6F8;
    else
        n = 0;
    for (i = 0; i <= n; i++) {
        f = D_004742F0[i];
        on = (f >> 1) & 1;
        test = (f >> 10) & 1;
        if (on && test) {
            switch (D_0047D600[i]) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (r == 4)
                    break;
                r = D_0047D600[i];
                break;
            case 4:
                r = 4;
                break;
            }
        }
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252140);
#endif

extern int D_003F93A0;
extern int D_003F93A4;
extern int D_003F93A8;
extern int D_003F93AC;
extern int D_003F93B0;
extern int D_003F93B4;
extern int D_003F93B8;
extern int D_003F93C0;
extern int D_003F93C8;
extern Ps2DrawFrame D_0047A9E0[];

/* Writes a GIF packet that sets ALPHA, TEX0 and TEX1 of GS context 1 (`n` 0) or 2 (`n` above 0)
   from draw context `n - 1`'s register copies, then TEXFLUSH; with `head` a 16-byte tag from
   D_003F93A0 goes first. */
extern "C" void func_00252230(int** pp, int n, int head)
{
    Ps2DrawFrame* f;
    int* q;
    if (head) {
        q = *pp;
        *pp = q + 4;
        q[0] = D_003F93A0;
        q[1] = D_003F93A4;
        q[2] = D_003F93A8;
        q[3] = D_003F93AC;
    }
    q = *pp;
    *pp = q + 1;
    *q = D_003F93C0;
    *(*pp)++ = n;
    if (n > 0) {
        *(*pp)++ = n;
    } else {
        *(*pp)++ = 0x1234;
    }
    *(*pp)++ = n;
    f = &D_0047A9E0[n > 1 ? n - 1 : 0];
    *(*pp)++ = D_003F93B0;
    *(*pp)++ = D_003F93B4;
    *(*pp)++ = D_003F93B8;
    if (n > 0) {
        *(*pp)++ = f->_118._00;
        *(*pp)++ = f->_118._04;
        *(*pp)++ = 0x43;
        *(*pp)++ = f->_038._00;
        *(*pp)++ = f->_038._04;
        *(*pp)++ = 7;
        *(*pp)++ = f->_070._00;
        *(*pp)++ = f->_070._04;
        *(*pp)++ = 0x15;
    } else {
        *(*pp)++ = f->_110._00;
        *(*pp)++ = f->_110._04;
        *(*pp)++ = 0x42;
        *(*pp)++ = f->_030._00;
        *(*pp)++ = f->_030._04;
        *(*pp)++ = 6;
        *(*pp)++ = f->_068._00;
        *(*pp)++ = f->_068._04;
        *(*pp)++ = 0x14;
    }
    *(*pp)++ = 0;
    *(*pp)++ = 0;
    *(*pp)++ = 0x3F;
    q = *pp;
    *pp = q + 1;
    *q = D_003F93C8;
}

/* Returns in `a` and `b` the two words at D_0047CD38/D_0047CD48 for pass `i`: unchanged for pass
   0, else with bit 24 set and bit 19 set or cleared by the pass's bit 1. */
#ifdef NON_MATCHING
extern "C" void func_00252510(int i, unsigned int* a, unsigned int* b)
{
    if (i > 0) {
        if ((D_004742F0[i] >> 1) & 1) {
            *a = D_0047CD38 | 0x1080000;
            *b = D_0047CD48 | 0x1080000;
        } else {
            *a = (D_0047CD38 | 0x1000000) & ~0x80000;
            *b = (D_0047CD48 | 0x1000000) & ~0x80000;
        }
    } else {
        *a = D_0047CD38;
        *b = D_0047CD48;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252510);
#endif

/* Writes a packet from the template at D_003F93D0 with the words D_0047AA18/D_0047AA1C of the
   second draw context into the GIF buffer; the texture setters call it when they change context 2. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002525C0);

/* Returns the size of an igPsx2ParticleArray particle buffer for its description: it sets the
   primitive and attribute bits for the particle format and works out the vertex layout with
   0x256930. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002526D0);

/* Sets up a new igPsx2ParticleArray particle buffer: fills the packet templates at D_003F93F8..
   with the vertex microcode address and the buffer's layout. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252B70);

/* Stores the position vectors (one to three, by the description's position kind) of particle `i`
   in the particle buffer described by `a`. */
extern "C" void ig_ps2_particle_set_positions(Ps2Attr* a, int i, float* v0, float* v1, float* v2)
{
    char* p = a->_10 + 12;
    int row = i / a->_24;
    int col = i % a->_24;
    p += row * a->_20;
    p += a->_26;
    p += col * a->_08 * 12;
    switch (a->_08) {
    case 3:
        ((float*)p)[6] = v2[0];
        ((float*)p)[7] = v2[1];
        ((float*)p)[8] = v2[2];
    case 2:
        ((float*)p)[3] = v1[0];
        ((float*)p)[4] = v1[1];
        ((float*)p)[5] = v1[2];
    case 1:
        ((float*)p)[0] = v0[0];
        ((float*)p)[1] = v0[1];
        ((float*)p)[2] = v0[2];
        break;
    }
}

/* Stores the colours of particle `i` in the particle buffer, scaled to the GS range (RGB times
   255, alpha times 128). */
extern "C" void ig_ps2_particle_set_colors(Ps2Attr* a, int i, float* v0, float* v1, float* v2)
{
    char* p = a->_10 + 12;
    int row = i / a->_24;
    int col = i % a->_24;
    p += row * a->_20;
    p += a->_28;
    p += col * a->_09 * 16;
    switch (a->_09) {
    case 3:
        ((float*)p)[8] = v2[0] * 255.0f;
        ((float*)p)[9] = v2[1] * 255.0f;
        ((float*)p)[10] = v2[2] * 255.0f;
        ((float*)p)[11] = v2[3] * 128.0f;
    case 2:
        ((float*)p)[4] = v1[0] * 255.0f;
        ((float*)p)[5] = v1[1] * 255.0f;
        ((float*)p)[6] = v1[2] * 255.0f;
        ((float*)p)[7] = v1[3] * 128.0f;
    case 1:
        ((float*)p)[0] = v0[0] * 255.0f;
        ((float*)p)[1] = v0[1] * 255.0f;
        ((float*)p)[2] = v0[2] * 255.0f;
        ((float*)p)[3] = v0[3] * 128.0f;
        break;
    }
}

/* Stores the size of particle `i` (width, or width and height by the description's kind), halved,
   in the particle buffer. */
extern "C" void ig_ps2_particle_set_size(Ps2Attr* a, int i, float* v0, float* v1, float* v2)
{
    char* p = a->_10 + 12;
    int col = i % a->_24;
    int row = i / a->_24;
    p += row * a->_20;
    p += a->_2A;
    if (a->_18 == 1) {
        p += col * a->_0A * 4;
        switch (a->_0A) {
        case 3:
            ((float*)p)[2] = v2[0] * 0.5f;
        case 2:
            ((float*)p)[1] = v1[0] * 0.5f;
        case 1:
            ((float*)p)[0] = v0[0] * 0.5f;
            break;
        }
    } else {
        p += col * a->_0B * 8;
        switch (a->_0B) {
        case 3:
            ((float*)p)[4] = v2[0] * 0.5f;
            ((float*)p)[5] = v2[1] * 0.5f;
        case 2:
            ((float*)p)[2] = v1[0] * 0.5f;
            ((float*)p)[3] = v1[1] * 0.5f;
        case 1:
            ((float*)p)[0] = v0[0] * 0.5f;
            ((float*)p)[1] = v0[1] * 0.5f;
            break;
        }
    }
}

/* Stores the texture coordinates of particle `i` in the particle buffer. */
extern "C" void ig_ps2_particle_set_texcoords(Ps2Attr* a, int i, float* v)
{
    char* p = a->_10 + 12;
    int row = i / a->_24;
    int col = i % a->_24;
    p += row * a->_20;
    p += a->_2C;
    p += col * a->_0C * 8;
    switch (a->_0C) {
    case 1:
        ((float*)p)[0] = v[0];
        ((float*)p)[1] = v[1];
        break;
    }
}

/* Reads the position vectors of particle `i` back from the particle buffer (the reverse of
   0x252F40). */
extern "C" void ig_ps2_particle_get_positions(Ps2Attr* a, int i, float* v0, float* v1, float* v2)
{
    char* p = a->_10 + 12;
    int row = i / a->_24;
    int col = i % a->_24;
    p += row * a->_20;
    p += a->_26;
    p += col * a->_08 * 12;
    switch (a->_08) {
    case 3:
        v2[0] = ((float*)p)[6];
        v2[1] = ((float*)p)[7];
        v2[2] = ((float*)p)[8];
    case 2:
        v1[0] = ((float*)p)[3];
        v1[1] = ((float*)p)[4];
        v1[2] = ((float*)p)[5];
    case 1:
        v0[0] = ((float*)p)[0];
        v0[1] = ((float*)p)[1];
        v0[2] = ((float*)p)[2];
        break;
    }
}

/* Reads the colours of particle `i` back from the particle buffer, scaled back to 0..1 (the
   reverse of 0x253000). */
extern "C" void ig_ps2_particle_get_colors(Ps2Attr* a, int i, float* v0, float* v1, float* v2)
{
    char* p = a->_10 + 12;
    int row = i / a->_24;
    int col = i % a->_24;
    p += row * a->_20;
    p += a->_28;
    p += col * a->_09 * 16;
    switch (a->_09) {
    case 3:
        v2[0] = ((float*)p)[8] * (1.0f / 255.0f);
        v2[1] = ((float*)p)[9] * (1.0f / 255.0f);
        v2[2] = ((float*)p)[10] * (1.0f / 255.0f);
        v2[3] = ((float*)p)[11] * (1.0f / 128.0f);
    case 2:
        v1[0] = ((float*)p)[4] * (1.0f / 255.0f);
        v1[1] = ((float*)p)[5] * (1.0f / 255.0f);
        v1[2] = ((float*)p)[6] * (1.0f / 255.0f);
        v1[3] = ((float*)p)[7] * (1.0f / 128.0f);
    case 1:
        v0[0] = ((float*)p)[0] * (1.0f / 255.0f);
        v0[1] = ((float*)p)[1] * (1.0f / 255.0f);
        v0[2] = ((float*)p)[2] * (1.0f / 255.0f);
        v0[3] = ((float*)p)[3] * (1.0f / 128.0f);
        break;
    }
}

/* Reads the size of particle `i` back from the particle buffer (the reverse of 0x253140). */
extern "C" void ig_ps2_particle_get_size(Ps2Attr* a, int i, float* v0, float* v1, float* v2)
{
    char* p = a->_10 + 12;
    int col = i % a->_24;
    int row = i / a->_24;
    p += row * a->_20;
    p += a->_2A;
    if (a->_18 == 1) {
        p += col * a->_0A * 4;
        switch (a->_0A) {
        case 3:
            v2[0] = ((float*)p)[2] * 2.0f;
        case 2:
            v1[0] = ((float*)p)[1] * 2.0f;
        case 1:
            v0[0] = ((float*)p)[0] * 2.0f;
            break;
        }
    } else {
        p += col * a->_0B * 8;
        switch (a->_0B) {
        case 3:
            v2[0] = ((float*)p)[4] * 2.0f;
            v2[1] = ((float*)p)[5] * 2.0f;
        case 2:
            v1[0] = ((float*)p)[2] * 2.0f;
            v1[1] = ((float*)p)[3] * 2.0f;
        case 1:
            v0[0] = ((float*)p)[0] * 2.0f;
            v0[1] = ((float*)p)[1] * 2.0f;
            break;
        }
    }
}

/* Reads the texture coordinates of particle `i` back from the particle buffer (the reverse of
   0x2532B0). */
extern "C" void ig_ps2_particle_get_texcoords(Ps2Attr* a, int i, float* v)
{
    char* p = a->_10 + 12;
    int row = i / a->_24;
    int col = i % a->_24;
    p += row * a->_20;
    p += a->_2C;
    p += col * a->_0C * 8;
    switch (a->_0C) {
    case 1:
        v[0] = ((float*)p)[0];
        v[1] = ((float*)p)[1];
        break;
    }
}

/* Draws an igPsx2ParticleArray (its slot 0x6C): sets the primitive and attribute state for the
   particle buffer, flushes the dirty state (0x2543B0, 0x2546F0) and writes the particles into the
   packet buffer. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", ig_ps2_particle_draw);

#ifdef NON_MATCHING
extern s64 D_0047CB78;
extern s64 D_0047CB80;
extern s64 D_0047CB88;
extern s64 D_0047CB90;
extern s64 D_0047CB98;
extern s64 D_0047CBA0;
extern s64 D_0047CBA8;
extern s64 D_0047CBB0;
extern s64 D_0047CBB8;
extern s64 D_0047CBC0;
extern int D_0047CBC8;
extern int D_0047CBD8;
extern int D_0047A4D0;
extern unsigned int D_0047CA60;
extern int D_0047C9A0;
extern int D_0047C9A4;
extern int D_0047C9A8;
extern int D_0047C9B0;
extern int D_0047CA28;
extern int D_0047CFD0[];
extern int D_0047CFF0;
extern "C" void func_0024E7F0();
extern "C" int func_00259AE0();
extern "C" void func_00254F60();
extern "C" void func_002558F0();
extern "C" void func_00256930();

/* First half of the dirty-state flush for the bits of `mask` in D_003F94D8: rebuilds the lighting
   (0x24E7F0), looks up the vertex setup (0x259AE0) and, when it must be rebuilt, the attribute
   path (0x254F60), the feature mask (0x2558F0), the list of render lists D_0047CFD0 and the vertex
   layout (0x256930); counts each dirty group in the statistics. Nothing happens while a render
   list is recorded. */
extern "C" void func_002543B0(int mask)
{
    int flags = D_003F94D8 & mask;
    if (flags) {
        D_0047CB78++;
    }
    if (D_0047A4D0 == 0) {
        if (flags & 4) {
            D_0047CB90++;
            func_0024E7F0();
            flags = D_003F94D8 & mask;
        }
        if (flags & 0x193) {
            D_0047CBD8 = func_00259AE0();
            flags = D_003F94D8 & mask;
            if (D_0047CBD8 == 0 || (D_0047CBD8 == 1 && (flags & 0x100))) {
                if (flags & 0x10) {
                    func_00254F60();
                    flags |= 0x80;
                    D_003F94D8 |= 0x80;
                }
                if (flags & 1) {
                    func_002558F0();
                    flags = D_003F94D8 & mask;
                }
                if (flags & 2) {
                    if (D_0047A4D0 == 0) {
                        unsigned int f = D_0047CA60;
                        unsigned int has10 = f & 0x10;
                        int n = 0;
                        if (has10 && (f & 0x20)) {
                            D_0047CFD0[n++] = D_0047C9A8;
                        } else if (f & 0x20) {
                            D_0047CFD0[n++] = D_0047C9A4;
                        } else if (has10) {
                            D_0047CFD0[n++] = D_0047C9A0;
                        }
                        if (f & 0x40) {
                            D_0047CFD0[n++] = D_0047C9B0;
                        }
                        D_0047CFD0[n] = D_0047CA28;
                        D_0047CFF0 = n + 1;
                        if (D_0047CFF0 > 1) {
                            D_0047CBC8 = 1;
                        } else {
                            D_0047CBC8 = 0;
                        }
                    }
                }
                if (flags & 0x80) {
                    func_00256930();
                }
            }
        }
        if (flags & 1) {
            D_0047CB80++;
        }
        if (flags & 2) {
            D_0047CB88++;
        }
        if (flags & 0x10) {
            D_0047CBA0++;
        }
        if (flags & 0x80) {
            D_0047CBB8++;
        }
        if (flags & 8) {
            D_0047CB98++;
        }
        if (flags & 0x100) {
            D_0047CBC0++;
        }
        if (flags & 0x40) {
            D_0047CBB0++;
        }
        if (flags & 0x20) {
            D_0047CBA8++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002543B0);
#endif

/* Second half of the dirty-state flush: uploads the microcode blocks the setup needs, sends the
   vertex layout, render lists and register changes for the vertex microcode into the packet buffer
   and stores the setup in the cache (0x25A430). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002546F0);

#ifdef NON_MATCHING
struct Ps2Sched { s64 _00; char _08[0x18]; int _20; char _24[4]; unsigned int _28; char _2C[4]; int _30; int _34; int _38; int _3C; unsigned char _40lo : 4; unsigned char _40first : 1; unsigned char _40async : 1; };
extern Ps2Sched* D_0047A5A4;
struct Ps2Bits47 { u64 _lo : 47; u64 _f : 11; u64 _hi : 6; };
union Ps2RegQ { Ps2Bits47 b; int w[4]; };
union Ps2RegH { int _w; unsigned short _imm; };
extern int D_003F94E0;
extern int D_003F8E68;
extern int D_003F9550;
extern int D_003F9554;
extern int D_003F9558;
extern int D_003F955C;
extern Ps2RegH D_003F9560;
extern Ps2RegQ D_003F9570;
extern Ps2RegQ D_003F9580;
extern Ps2RegQ D_003F9590;
extern unsigned int D_0047CA68;
extern __int128 D_0047CD30;
extern __int128 D_0047CD40;
extern "C" void func_00244560();
extern "C" void ig_ps2_packet_flush(int a);

/* Writes the 0x30-byte packet that sets the primitive for the vertex microcode: picks the GS
   primitive and a shading selector from the layer primitive D_003F94E0 and the mode D_003F8E68,
   fills the two register quads (kept in D_0047CD30/D_0047CD40) and flushes a full buffer. */
extern "C" void func_00254CC0()
{
    Ps2RegQ* r;
    int* p = (int*)D_0047A5A4->_30;
    int mode = D_003F94E0;
    int sel;
    int ext;
    if (mode == 0) {
        sel = 0;
        mode = 0;
    } else if (mode == 1 || mode == 2) {
        sel = 1;
    } else if (mode == 6) {
        sel = 6;
    } else if (D_003F8E68 == 0) {
        sel = 0;
        mode = 0;
    } else if (D_003F8E68 == 1) {
        sel = 2;
        mode = 2;
    } else {
        if (mode == 9) {
            mode = 3;
        } else if (mode == 8) {
            mode = 4;
        } else if (mode == 7) {
            mode = 4;
        }
        sel = 5;
    }
    ext = (D_004742F0[D_0047A9D0] >> 23) & 1;
    D_003F9560._imm = 0x18;
    if (D_0047CA68 & 0x100) {
        r = &D_003F9580;
    } else {
        r = &D_003F9590;
    }
    if (ext) {
        int k = D_0047C420->_0A0 & 0x7F8;
        sel |= k;
        mode |= k;
    }
    D_003F9570.b._f = sel;
    r->b._f = mode;
    p[0] = D_003F9550;
    p[1] = D_003F9554;
    p[2] = D_003F9558;
    p[3] = D_003F955C;
    p[4] = D_003F9560._w;
    p[5] = r->w[0];
    p[6] = r->w[1];
    p[7] = r->w[2];
    D_003F9560._imm++;
    p[8] = D_003F9560._w;
    p[9] = D_003F9570.w[0];
    p[10] = D_003F9570.w[1];
    p[11] = D_003F9570.w[2];
    D_0047CD30 = *(__int128*)(p + 4);
    D_0047CD40 = *(__int128*)(p + 8);
    D_0047A5A4->_30 = (int)p + 0x30;
    if (!((unsigned int)D_0047A5A4->_30 < D_0047A5A4->_28)) {
        if (D_0047A4D0) {
            func_00244560();
        } else {
            ig_ps2_packet_flush(1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00254CC0);
#endif

/* Works out the attribute path: sets the attribute bits of D_0047A8C8 and the feature bits of
   D_0047CA58 from the primitive, the arrays set for the draw, the light setup and the passes
   (0x251EF0..0x252140). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00254F60);

/* Derives the second and third feature words D_0047CA60/D_0047CA68 from the feature mask
   D_0047CA58. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002557A0);

/* Works out the feature mask for the current state (fog, lighting, texture passes and more in
   D_0047CA58..D_0047CA68 and the per-feature words from D_0047CA70) for the vertex microcode. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002558F0);

/* Writes the per-pass packet (template D_003F95A0) with each pass's render list address (0x257BB0)
   and its words from 0x252510 into the packet buffer. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002566B0);

/* Works out the vertex batch layout for the vertex microcode: the qword count per vertex
   (0x2509B0) and the VU memory offsets of the attributes at D_003F94F0..D_003F9504, the VIF
   address D_003F94FA and the most vertices per chunk D_003F9506. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00256930);

/* Sends the vertex batch layout (D_003F94F0..) to the vertex microcode in a packet from the
   template at D_003F95D0 and keeps copies in D_0047CD00..D_0047CD20. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00256EB0);

/* Builds the layer's render list tables when the layer is reset (0x240D00): for each microcode
   feature combination it finds or makes a lookup table (0x257CF0, 0x257D90) and stores the render
   list addresses. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002570B0);

extern s64 D_0047CA58;
extern int D_0047C780[];
extern int D_0047C878[];
extern int D_0047C8C0[];
extern int D_0047C920[];
extern int D_0047CAC8;
extern int D_0047CB00;
extern int D_0047CB20;
extern int D_0047CB38;
extern "C" int ig_ps2_microcode_get_address(int i);

/* Returns the microcode address of the render list for pass `i` (0 when `i` is past the last
   pass), chosen from the feature mask D_0047CA58 and bits 6 and 15-16 of the first pass word. */
extern "C" int func_00257BB0(int i)
{
    int result = 0;
    if (i > D_0047C6F8) {
        return 0;
    }
    unsigned int flags = D_004742F0[0];
    int a = (flags >> 6) & 1;
    int b = (flags >> 15) & 3;
    if (i == 1 && (D_0047CA58 & 0x400)) {
        result = ig_ps2_microcode_get_address(D_0047C780[D_0047CAC8]);
    } else if (i == 1 && (D_0047CA58 & 0x10000)) {
        result = ig_ps2_microcode_get_address(D_0047C878[D_0047CB00]);
    } else if (a || b) {
        result = ig_ps2_microcode_get_address(D_0047C8C0[D_0047CB20]);
    } else if (D_0047CA58 & 0x210400) {
        result = ig_ps2_microcode_get_address(D_0047C920[D_0047CB38]);
    }
    return result;
}

/* Returns the first node of the list from `node` whose record (D_00474420[node->_10]) has the
   64-bit mask `key`, or 0. */
extern "C" Ps2Buffer* func_00257CF0(Ps2Buffer* node, s64 key)
{
    while (node != 0) {
        if (key == D_00474420[node->_10]._00) {
            break;
        }
        node = node->_next;
    }
    return node;
}

/* Returns the bits that are clear in `x` between its lowest and its highest set bit. */
extern "C" s64 func_00257D30(unsigned int x)
{
    unsigned int bit;
    unsigned int i;
    unsigned int r = x;
    for (i = 0; i < 32; i++) {
        bit = 1 << i;
        if (x & bit) {
            break;
        }
        r |= bit;
    }
    for (i = 31;; i--) {
        bit = 1 << i;
        if (x & bit) {
            break;
        }
        r |= bit;
    }
    return (int)~r;
}

struct Ps2Table { s64 _00; s64 _08; int _10; int _14; int _18; int _1C; int _20[1]; };
extern "C" void* func_0018BD90(int size, int tag);

/* Builds the lookup table for record `index` of D_00474420: one dimension per set bit of the
   record's 64-bit mask, `product` words set to -1 after a 0x20-byte header (handbook 2.10). */
extern "C" Ps2Table* func_00257D90(int index)
{
    int dims[32];
    Ps2Slot64q* slot;
    s64 f;
    int n;
    int prev;
    int size;
    int i;
    Ps2Table* t;
    n = 0;
    slot = &D_00474420[index];
    f = slot->_00;
    if (f & 1) {
        dims[n++] = 1;
    }
    if (f & 2) {
        dims[n++] = 1;
    }
    if (f & 4) {
        dims[n++] = 8;
    }
    if (f & 8) {
        dims[n++] = 1;
    }
    if (f & 0x40) {
        dims[n++] = 1;
    }
    if (f & 0x20) {
        dims[n++] = 16;
    }
    if (f & 0x80) {
        dims[n++] = 11;
    }
    if (f & 0x200) {
        dims[n++] = 1;
    }
    if (f & 0x800) {
        dims[n++] = 2;
    }
    if (f & 0x1000) {
        dims[n++] = 4;
    }
    if (f & 0x2000) {
        dims[n++] = 2;
    }
    if (f & 0x100) {
        dims[n++] = 6;
    }
    if (f & 0x4000) {
        dims[n++] = 8;
    }
    if (f & 0x8000) {
        dims[n++] = 13;
    }
    if (f & 0x40000) {
        dims[n++] = 1;
    }
    if (f & 0x20000) {
        dims[n++] = 2;
    }
    if (f & 0x100000) {
        dims[n++] = 1;
    }
    if (f & 0x1000000) {
        dims[n++] = 3;
    }
    if (f & 0x80000) {
        dims[n++] = 6;
    }
    if (f & 0x800000) {
        dims[n++] = 8;
    }
    if (f & 0x2000000) {
        dims[n++] = 16;
    }
    if (f & 0x4000000) {
        dims[n++] = 2;
    }
    if (f & 0x10000000) {
        dims[n++] = 2;
    }
    if (f & 0x8000000) {
        dims[n++] = 8;
    }
    if (f & 0x20000000) {
        dims[n++] = 5;
    }
    if (f & 0x40000000) {
        dims[n++] = 8;
    }
    if (f & 0x400) {
        dims[n++] = 8;
    }
    if (f & 0x10000) {
        dims[n++] = 8;
    }
    if (f & 0x200000) {
        dims[n++] = 4;
    }
    if (f & 0x80000000u) {
        dims[n++] = 3;
    }
    size = 1;
    prev = 0;
    for (i = 0; i < n; i++) {
        prev = size;
        size *= dims[i];
    }
    t = (Ps2Table*)func_0018BD90(size * 4 + 0x28, 0x11);
    if (t) {
        t->_14 = 0;
        t->_00 = slot->_00;
        t->_08 = 0;
        t->_10 = index;
        t->_18 = (int)sqrt((double)prev);
        t->_1C = size;
        for (i = 0; i < size; i++) {
            t->_20[i] = -1;
        }
    }
    return t;
}

/* Frees the six object lists at D_0047CA40 (tag 0x11). */
extern "C" void func_00258290(void)
{
    Ps2Obj18** slot;
    Ps2Obj18* next;
    Ps2Obj18* o;
    int i;
    i = 0;
    do {
        slot = &D_0047CA40[i];
        o = *slot;
        while (o) {
            next = o->_14;
            func_0018BDD0(o, 0x11);
            o = next;
        }
        *slot = 0;
        i++;
    } while (i < 6);
}

/* Reads a rectangle of GS memory back to `addr` (handbook 2.10): waits for the GS, then a
   BITBLTBUF/TRXPOS/TRXREG/TRXDIR packet and the transfer through 0x246910. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", ig_ps2_gs_read_rect);

/* Uploads an image to GS memory (handbook 2.10): checks the buffer's alignment, works out the
   quadword count from the format, writes the GIF tag and the transfer registers and the image
   data, and with `out` stores a signal id from 0x25BC90 there. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", ig_ps2_gs_upload_image);

/* Clears the pool word of packet channel `which` (D_0047D060[which]). */
extern "C" void func_00258D40(int which)
{
    switch (which) {
    case 0:
        D_0047D060[0] = 0;
        break;
    case 1:
        D_0047D064 = 0;
        break;
    case 2:
        D_0047D068 = 0;
        break;
    }
}

/* Sets the size of internal buffer `id` (0..13): the record count by which a pool grows
   (D_003F9688..) or, for the packet channels, their slot counts D_003F8DF0 and D_0047D060.
   igPsx2VisualContext's open (slot 0x78) passes each positive IG_GFX_INTERNAL_STRUCT_*_PSX2
   registry size. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", ig_ps2_internal_buffer_set_size);

struct Ps2PoolLink { void* _00; Ps2PoolLink* _04; };
struct Ps2PoolObj { void* _00; Ps2PoolObj* _04; signed char _08; char _09[0x277]; void* _280; char _284[0xC]; };
struct Ps2PoolC { int _00; int _04; void* _08; int _0C; int _10; Ps2PoolC* _14; char _18[0x20]; };
struct Ps2PoolD { int _00; int _04; void* _08; Ps2PoolD* _0C; char _10[8]; };
struct Ps2ChanCfg { int _00; int _04; };

#ifdef NON_MATCHING
struct Ps2Pool14 { void* _00; Ps2Pool14* _04; char _08[0xC]; };
struct Ps2Pool10 { void* _00; Ps2Pool10* _04; char _08[8]; };
struct Ps2Pool18 { void* _00; Ps2Pool18* _04; char _08[0x10]; };
struct Ps2Pool50 { s64 _00; s64 _08; char _10[8]; Ps2Pool50* _18; int _1C; char _20[8]; void* _28; char _2C[0x1A]; signed char _46 : 7; char _47[9]; };
extern int D_003F9688;
extern int D_003F9690;
extern int D_003F9698;
extern int D_003F96A0;
extern int D_003F96A8;
extern int D_003F96B0;
extern int D_003F96B8;
extern int D_003F96C0;
extern int D_0047D018;
extern int D_0047D020;
extern int D_0047D028;
extern int D_0047D030;
extern int D_0047D038;
extern int D_0047D040;
extern int D_0047D048;
extern int D_0047D050;
extern int D_0047D098;
extern int D_0047D0A0;
extern int D_003F8DF0[];
extern int D_0047A7C0[];
extern Ps2ChanCfg D_003F8DA0[];
extern "C" void func_00245890(Ps2Sched* c, int a, int b, int d);

/* Grows pool `id` by the record count in its word at D_003F9688.., chaining the new records onto
   the free list at `head` (handbook 2.10). */
extern "C" void ig_ps2_pool_grow(int id, void* arg)
{
    switch (id) {
    case 12:
        *(void**)arg = func_0018BD90(D_003F96B8 * 16, 0x16);
        D_0047D048 += D_003F96B8;
        break;
    case 13: {
        Ps2PoolC* buf = (Ps2PoolC*)func_0018BD90(D_003F96C0 * 0x38, 0x16);
        Ps2PoolC* head = *(Ps2PoolC**)arg;
        Ps2PoolC* p = buf;
        int i;
        for (i = 0; i < D_003F96C0; i++) {
            p->_08 = 0;
            p->_14 = head;
            head = p;
            p++;
        }
        buf->_08 = buf;
        *(Ps2PoolC**)arg = head;
        D_0047D050 += D_003F96C0;
        break;
    }
    case 11: {
        int i;
        Ps2PoolObj* buf = (Ps2PoolObj*)func_0018BD90(D_003F96B0 * 0x290, 0x16);
        Ps2PoolObj* head = *(Ps2PoolObj**)arg;
        Ps2PoolObj* p = buf;
        for (i = 0; i < D_003F96B0; i++) {
            p->_00 = 0;
            p->_280 = 0;
            p->_04 = head;
            head = p;
            p++;
        }
        buf->_00 = buf;
        *(Ps2PoolObj**)arg = head;
        D_0047D040 += D_003F96B0;
        break;
    }
    case 3: {
        int i;
        Ps2Pool14* buf = (Ps2Pool14*)func_0018BD90(D_003F9688 * 0x14, 0x16);
        Ps2Pool14* head = *(Ps2Pool14**)arg;
        Ps2Pool14* p = buf;
        for (i = 0; i < D_003F9688; i++) {
            p->_00 = 0;
            p->_04 = head;
            head = p;
            p++;
        }
        buf->_00 = buf;
        *(Ps2Pool14**)arg = head;
        D_0047D018 += D_003F9688;
        break;
    }
    case 10: {
        int i;
        Ps2Pool50* buf = (Ps2Pool50*)func_0018BD90(D_003F9690 * 0x50, 0x16);
        Ps2Pool50* head = *(Ps2Pool50**)arg;
        Ps2Pool50* p = buf;
        for (i = 0; i < D_003F9690; i++) {
            p->_28 = 0;
            p->_46 = 0;
            p->_08 = 0;
            p->_00 = 0;
            p->_18 = head;
            p->_1C = 0;
            head = p;
            p++;
        }
        buf->_28 = buf;
        *(Ps2Pool50**)arg = head;
        D_0047D020 += D_003F9690;
        break;
    }
    case 7: {
        Ps2PoolD* buf = (Ps2PoolD*)func_0018BD90(D_003F96A0 * 0x18, 0x16);
        Ps2PoolD* p = buf;
        Ps2PoolD* head = 0;
        int i;
        for (i = 0; i < D_003F96A0; i++) {
            p->_08 = 0;
            p->_0C = head;
            head = p;
            p++;
        }
        buf->_08 = buf;
        DIntr();
        buf->_0C = *(Ps2PoolD**)arg;
        *(Ps2PoolD**)arg = head;
        EIntr();
        D_0047D030 += D_003F96A0;
        break;
    }
    case 8: {
        Ps2Pool10* buf = (Ps2Pool10*)func_0018BD90(D_003F96A8 * 16, 0x16);
        Ps2Pool10* p = buf;
        Ps2Pool10* head = 0;
        int i;
        for (i = 0; i < D_003F96A8; i++) {
            p->_00 = 0;
            p->_04 = head;
            head = p;
            p++;
        }
        buf->_00 = buf;
        DIntr();
        buf->_04 = *(Ps2Pool10**)arg;
        *(Ps2Pool10**)arg = head;
        EIntr();
        D_0047D038 += D_003F96A8;
        break;
    }
    case 9: {
        Ps2Pool18* buf = (Ps2Pool18*)func_0018BD90(D_003F9698 * 0x18, 0x16);
        Ps2Pool18* p = buf;
        Ps2Pool18* head = 0;
        int i;
        for (i = 0; i < D_003F9698; i++) {
            p->_00 = 0;
            p->_04 = head;
            head = p;
            p++;
        }
        buf->_00 = buf;
        DIntr();
        buf->_04 = *(Ps2Pool18**)arg;
        *(Ps2Pool18**)arg = head;
        EIntr();
        D_0047D028 += D_003F9698;
        break;
    }
    case 0:
    case 1:
    case 2: {
        int i;
        Ps2Sched* buf;
        Ps2ChanCfg* cfg;
        Ps2Sched* c;
        Ps2Sched* last;
        if (id == 1) {
            if (D_0047D098 && D_0047D088) {
                break;
            }
            D_0047D098 = 1;
        }
        if (id == 2) {
            if (D_0047D0A0 && D_0047D090) {
                break;
            }
            D_0047D0A0 = 1;
        }
        buf = (Ps2Sched*)func_0018BD90(D_003F8DF0[id] * 0x48, 0x13);
        if (buf == 0) {
            break;
        }
        c = buf;
        cfg = &D_003F8DA0[id];
        for (i = 0; i < D_003F8DF0[id]; i++) {
            func_00245890(c, cfg->_00, cfg->_04, 0x600);
            if (i == 0) {
                c->_40first = 1;
            }
            c->_34 = (int)(c + 1);
            c++;
        }
        DIntr();
        last = *(Ps2Sched**)arg;
        if (last == 0) {
            c[-1]._34 = (int)buf;
            *(Ps2Sched**)arg = buf;
        } else {
            c[-1]._34 = last->_34;
            last->_34 = (int)buf;
        }
        D_0047A7C0[id] += D_003F8DF0[id];
        EIntr();
        D_0047D060[id] += D_003F8DF0[id];
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", ig_ps2_pool_grow);
#endif

/* Returns a pool statistic (the counts at D_0047D018..D_0047D050 and D_003F8DA0..) for
   igPsx2VisualContext's statistics slot 0x400. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00259480);

/* Sets the pool flag of packet channel `which` (D_0047D088 for 1, D_0047D090 for 2). */
#ifdef NON_MATCHING
extern "C" void func_00259550(int which)
{
    switch (which) {
    case 2:
        D_0047D090 = 1;
        break;
    case 1:
        D_0047D088 = 1;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00259550);
#endif

extern int D_0047D018;
extern int D_0047D020;
extern int D_0047D028;
extern int D_0047D030;
extern int D_0047D038;
extern int D_0047D040;
extern int D_0047D050;
extern Ps2PoolLink* D_00474408;
extern Ps2PoolC* D_0047A4D8;
extern Ps2PoolD* D_0047A858;
extern Ps2PoolLink* D_0047A860;
extern Ps2VramBlock* D_0047D6B8;
extern int D_003F8DF0[];
extern Ps2ChanCfg D_003F8DA0[];

/* Releases the chunks of pool kind `kind` (handbook 2.10). */
extern "C" void ig_ps2_pool_release(unsigned int kind)
{
    switch (kind) {
    case 11: {
        int i;
        int n;
        void** buf;
        Ps2PoolObj* p;
        Ps2PoolLink* l;
        buf = (void**)func_0018BD90(D_0047D040 * 4, 7);
        n = 0;
        if (buf != NULL) {
            i = 0;
            do {
                p = (Ps2PoolObj*)D_0047D0B0[i];
                while (p != NULL) {
                    if (p->_00 != NULL) {
                        buf[n++] = p->_00;
                    }
                    if (p->_280 != NULL && p->_08 != 0) {
                        func_0018BDD0(p->_280, 0x16);
                        p->_280 = NULL;
                    }
                    p = p->_04;
                }
                i++;
            } while (i < 0x100);
            l = (Ps2PoolLink*)D_0047D4B8;
            while (l != NULL) {
                if (l->_00 != NULL) {
                    buf[n++] = l->_00;
                }
                l = l->_04;
            }
        }
        for (i = 0; i < n; i++) {
            func_0018BDD0(buf[i], 0x16);
        }
        func_0018BDD0(buf, 7);
        break;
    }
    case 13: {
        int n;
        void** buf;
        Ps2PoolC* p = D_0047A4D8;
        int i;
        buf = (void**)func_0018BD90(D_0047D050 * 4, 7);
        n = 0;
        if (buf != NULL) {
            while (p != NULL) {
                if (p->_08 != NULL) {
                    buf[n++] = p->_08;
                }
                p = p->_14;
            }
        }
        for (i = 0; i < n; i++) {
            func_0018BDD0(buf[i], 0x16);
        }
        func_0018BDD0(buf, 7);
        break;
    }
    case 3: {
        int n;
        void** buf;
        Ps2PoolLink* p = D_00474408;
        int i;
        buf = (void**)func_0018BD90(D_0047D018 * 4, 7);
        n = 0;
        if (buf != NULL) {
            while (p != NULL) {
                if (p->_00 != NULL) {
                    buf[n++] = p->_00;
                }
                p = p->_04;
            }
        }
        for (i = 0; i < n; i++) {
            func_0018BDD0(buf[i], 0x16);
        }
        func_0018BDD0(buf, 7);
        break;
    }
    case 10: {
        int n;
        void** buf;
        Ps2VramBlock* p = D_0047D6B8;
        int i;
        buf = (void**)func_0018BD90(D_0047D020 * 4, 7);
        n = 0;
        if (buf != NULL) {
            while (p != NULL) {
                if (p->_28 != 0) {
                    buf[n++] = (void*)p->_28;
                }
                p = p->_18;
            }
        }
        for (i = 0; i < n; i++) {
            func_0018BDD0(buf[i], 0x16);
        }
        func_0018BDD0(buf, 7);
        break;
    }
    case 9: {
        int n;
        void** buf;
        Ps2Alarm* p = D_0047D520;
        int i;
        buf = (void**)func_0018BD90(D_0047D028 * 4, 7);
        n = 0;
        if (buf != NULL) {
            while (p != NULL) {
                if (p->_00 != 0) {
                    buf[n++] = (void*)p->_00;
                }
                p = p->_04;
            }
        }
        for (i = 0; i < n; i++) {
            func_0018BDD0(buf[i], 0x16);
        }
        func_0018BDD0(buf, 7);
        break;
    }
    case 7: {
        int n;
        void** buf;
        Ps2PoolD* p = D_0047A858;
        int i;
        buf = (void**)func_0018BD90(D_0047D030 * 4, 7);
        n = 0;
        if (buf != NULL) {
            while (p != NULL) {
                if (p->_08 != NULL) {
                    buf[n++] = p->_08;
                }
                p = p->_0C;
            }
        }
        for (i = 0; i < n; i++) {
            func_0018BDD0(buf[i], 0x16);
        }
        func_0018BDD0(buf, 7);
        break;
    }
    case 8: {
        int n;
        void** buf;
        Ps2PoolLink* p = D_0047A860;
        int i;
        buf = (void**)func_0018BD90(D_0047D038 * 4, 7);
        n = 0;
        if (buf != NULL) {
            while (p != NULL) {
                if (p->_00 != NULL) {
                    buf[n++] = p->_00;
                }
                p = p->_04;
            }
        }
        for (i = 0; i < n; i++) {
            func_0018BDD0(buf[i], 0x16);
        }
        func_0018BDD0(buf, 7);
        break;
    }
    case 0:
    case 1:
    case 2:
        D_003F8DF0[kind] = -1;
        break;
    case 4:
    case 5:
    case 6:
        D_003F8DA0[0]._00 = -1;
        break;
    }
}

/* Clears the 256 hash lists of cached vertex setups at D_0047D0B0 and the setup key and counters
   at D_0047D4B0..D_0047D4F8. */
extern "C" void func_00259A70()
{
    int i;
    i = 0;
    do {
        D_0047D0B0[i] = 0;
        i++;
    } while (i < 0x100);
    D_0047D4B0 = 0;
    D_0047D4F8 = 0;
    D_0047D4B8 = 0;
    D_0047D4C0 = 0;
    D_0047D4C8 = 0;
    D_0047D4D0 = 0;
    D_0047D4D8 = 0;
}

/* Computes the 64-bit key of the current vertex setup (D_0047D4B0) and looks it up in the cached
   setups; its result, kept in D_0047CBD8, tells 0x2543B0 whether to rebuild the setup. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00259AE0);

/* Stores the vertex setup just built under its key in the cached setups (records from pool 11,
   0x258E80). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025A430);

/* Forgets the four cached setup selections D_0047D4C0..D_0047D4D8 (sets them to -1) after a
   microcode upload or when the display closes. */
extern "C" void func_0025AF30()
{
    D_0047D4C0 = -1;
    D_0047D4C8 = -1;
    D_0047D4D0 = -1;
    D_0047D4D8 = -1;
}

/* Timed callback queued by 0x25B1F0, run when the GS finishes: requests a flip (D_0047D530) and
   adds the frame time since D_0047D5B0 to the total, count, minimum and maximum frame times. */
extern "C" void func_0025AF60(Ps2Alarm* alarm, int arg)
{
    unsigned int now;
    s64 d;
    D_0047D530 = 1;
    ig_ps2_timer_get_ticks(&now);
    d = (unsigned int)(now - D_0047D5B0);
    D_0047D5C8 += d;
    D_0047D5C0++;
    if (d < D_003F96E0) {
        D_003F96E0 = d;
    }
    if (d > D_0047D5D0) {
        D_0047D5D0 = d;
    }
}

struct Ps2SemaParam { int count; int max_count; int init_count; int wait_threads; unsigned int attr; unsigned int option; };
extern s64 D_0047D5B8;
extern volatile int D_0047D528;
extern Ps2SemaParam D_003F96F0;
extern int D_003F8C80;
extern int D_0047D558;
extern volatile int D_0047D560;
extern short D_0047A4A2;
extern int D_0047D508;
extern s64 D_0047D548;
extern int D_0047D568;
extern char D_0043B5E0[];
extern char D_0043B600[];
extern "C" int CreateSema(Ps2SemaParam* param);
extern "C" int swapbuffersPredicate(s64 value);
extern "C" int swapbuffersDrawPredicate(int value);
extern "C" int ig_ps2_gs_signal_issue(int flag);

/* Initialises the layer's timing (handbook 2.10): three semaphores, the two swap-buffer wait
   conditions and the frame time counters. */
extern "C" void ig_ps2_timing_init()
{
    Ps2SemaParam param = D_003F96F0;
    if (D_003F8C80 != 0) {
        int* init;
        int* max = &param.max_count;
        *max = 5;
        init = &param.init_count;
        *init = 0;
        D_0047D550 = CreateSema(&param);
        *max = 5;
        *init = 1;
        D_0047D560 = CreateSema(&param);
        *max = 1;
        *init = 1;
        D_0047D558 = CreateSema(&param);
        ig_ps2_predicate_register(swapbuffersPredicate, D_0043B5E0);
        ig_ps2_predicate_register((int (*)(s64))swapbuffersDrawPredicate, D_0043B600);
    }
    if (D_0047A4A2 != 0) {
        D_0047A4A0 = 0;
        D_0047A49E = 0;
    } else {
        D_0047A49E = 0;
        D_0047A4A0 = 1;
    }
    D_0047D510 = 0;
    D_0047D518 = 0;
    D_0047D520 = 0;
    ig_ps2_pool_grow(9, &D_0047D520);
    D_0047D5A8 = 0;
    D_0047D598 = 2;
    D_0047D5A0 = 1;
    D_0047D5B8 = 0;
    D_0047D5C0 = 0;
    D_003F96E0 = 0xFFFFFFFF;
    D_0047D5C8 = 0;
    D_0047D5D0 = 0;
    D_0047D508 = 1;
    D_0047D528 = 1;
    D_0047D530 = 0;
    D_0047D538 = 0;
    D_0047D540 = 0;
    D_0047D548 = 1;
    D_0047D568 = 0;
    D_0047D570 = 0;
    D_0047D578 = 0;
    D_0047D580 = -1;
    D_0047D588 = 1;
    D_0047D590 = 0;
    ig_ps2_gs_signal_issue(1);
}

/* Asks for a flip once the GS has drawn the frame (igPsx2VisualContext's slot 0x2AC, just before
   0x25B2E0): copies the vblank count D_0047D578 to D_0047D580, notes the draw buffer, queues
   0x25AF60 as a timed callback and flushes with 0x25BE80. */
extern "C" void ig_ps2_flip_request()
{
    D_0047D580 = D_0047D578;
    D_0047D538 = D_0047A49E;
    D_0047D5D8 = D_0047D580 + 1;
    ig_ps2_timed_callback_add(func_0025AF60, 0);
    func_0025BE80();
}

/* Wait condition registered as "swapbuffersPredicate": returns whether the displayed frame count
   D_0047D540 plus one has reached `value`. */
extern "C" int swapbuffersPredicate(s64 value)
{
    return D_0047D540 + 1 >= value;
}

/* Wait condition registered as "swapbuffersDrawPredicate": returns whether `value` differs from
   the buffer D_0047A4A0. */
extern "C" int swapbuffersDrawPredicate(int value)
{
    return value != D_0047A4A0;
}

/* Limits the frames drawn ahead of the display (D_0047D598) to one; the next frame end sets it
   back to 2. */
extern "C" void func_0025B2A0()
{
    D_0047D598 = 1;
}

/* Stores the flag D_0047D5A0 that turns on the frame throttle in 0x25B2E0 and the flip handling in
   the vblank handler 0x25B670. */
extern "C" void func_0025B2B0(int value)
{
    D_0047D5A0 = value;
}

/* Sets the half-rate flag D_0047D5E0 (flip only every second vblank when set) and restarts the
   vblank count D_0047D5E8. */
extern "C" void func_0025B2C0(int value)
{
    D_0047D5E0 = value;
    D_0047D5E8 = 0;
}

extern s64 D_0047D548;
extern volatile int D_0047D560;
extern short D_0047A498;
extern short D_0047A49A;
extern short D_0047A49C;
extern short D_0047A4A2;
extern short D_0047A4A8;
extern Ps2Fbp D_0047C448;
extern Ps2Fbp D_0047C450;
extern int D_0047D750;
extern "C" void ig_ps2_packet_add_predicate(int a, int (*fn)(s64), s64 c);
extern "C" void ig_ps2_timer_get_ticks(unsigned int* out);
extern "C" void ig_ps2_gs_priv_write(int reg);
extern "C" void func_00261580();

/* Ends a frame for igPsx2VisualContext's slot 0x2AC: counts it in D_0047D548, waits on semaphore
   D_0047D560 while the game is too many frames ahead of the display (handbook 2.10), then queues
   the flip: the swap-buffer wait conditions on channel 1, the display buffer registers and the
   frame registers of the new draw buffer. */
extern "C" void ig_ps2_frame_end()
{
    unsigned int end;
    unsigned int start;
    D_0047D548++;
    if (D_0047D5A0) {
        DIntr();
        D_0047EC40 |= 4;
        EIntr();
        while (D_0047D548 > D_0047D540 + D_0047D598) {
            ig_ps2_timer_get_ticks(&start);
            D_0047A550 = D_0047D560;
            WaitSema(D_0047D560);
            D_0047A550 = -1;
            ig_ps2_timer_get_ticks(&end);
            D_0047D750 += end - start;
        }
        D_0047D598 = 2;
        DIntr();
        D_0047EC40 &= ~4;
        D_0047EC48 &= ~4;
        EIntr();
        ig_ps2_packet_add_predicate(1, swapbuffersPredicate, D_0047D548);
    } else {
        D_0047D530 = 0;
        D_0047A4A0 ^= 1;
        D_0047C450.fbp = D_0047A4A0 ? D_0047A4A8 : 0;
        D_0047C448.fbp = D_0047A4A0 ? D_0047A4A8 : 0;
        ig_ps2_gs_priv_write(9);
        ig_ps2_gs_priv_write(7);
    }
    if (D_0047A4A2 == 0) {
        D_0047A49E = !D_0047A49E;
        if (D_0047A498 && (D_0047A49C == 1 || D_0047A49A == 0)) {
            ig_ps2_packet_add_predicate(1, (int (*)(s64))swapbuffersDrawPredicate, D_0047A49E);
        }
        if (D_0047A49A && D_0047A49C == 1) {
            if (D_0047A49E == 0) {
                D_0047C420->_0B0lo = 3;
            } else {
                D_0047C420->_0B0lo = 2;
            }
            func_0024D400(0x16);
        }
        if (D_0047A49A && D_0047A49C == 1) {
            D_0047C420->_160f.fbp = 0;
        } else {
            D_0047C420->_160f.fbp = D_0047A49E ? D_0047A4A8 : 0;
        }
        D_0047C420->_168 = D_0047C420->_160;
        func_0024D400(0x2C);
        func_0024D400(0x2D);
        if (D_0047A49A == 0 && D_0047A49C == 2) {
            func_00261580();
        }
    }
}

extern "C" s64 p2readGSPrivRegister(int reg);
extern "C" void func_002462E0(int ch);
extern "C" int iReferSemaStatus(int sema, Ps2SemaParam* info);
extern "C" int iSignalSema(int sema);

static inline void Ps2FlipDone()
{
    if (D_0047D530 && (D_0047D5E8 >= 2 || D_0047D5E0 == 0)) {
        D_0047D5E8 = 0;
        D_0047D540++;
        D_0047D528 = 1;
        D_0047D530 = 0;
        ig_ps2_timer_get_ticks(&D_0047D5B0);
    }
}

/* GS vblank handler (from 0x24D270): counts the vblank; when a flip is pending and due (every
   vblank, or every second one while D_0047D5E0 is set) it counts the shown frame in D_0047D540,
   sets the done flag, notes the time in D_0047D5B0, signals semaphore D_0047D560 and writes the
   display buffer registers DISPFB1/DISPFB2; then it tries to start channel 1's next packet. */
extern "C" void ig_ps2_gs_vblank_handler()
{
    Ps2SemaParam info;
    s64 v;
    D_0047D578++;
    D_0047D5E8++;
    D_0047D5B8++;
    if (D_0047D5A0) {
        v = p2readGSPrivRegister(0x40);
        if (D_0047A4A2) {
            Ps2FlipDone();
        } else if (D_0047A49C == 1) {
            if (D_0047A49A) {
                D_0047A4A0 = v & 0x2000;
                D_0047C450.fbp = 0;
                D_0047C448.fbp = 0;
                Ps2FlipDone();
            }
        } else if (D_0047A49A || D_0047A498 == 0) {
            if (D_0047D530 && (D_0047D5E8 >= 2 || D_0047D5E0 == 0)) {
                D_0047D5E8 = 0;
                D_0047D540++;
                D_0047A4A0 ^= 1;
                D_0047C450.fbp = D_0047A4A0 ? D_0047A4A8 : 0;
                D_0047C448.fbp = D_0047A4A0 ? D_0047A4A8 : 0;
                D_0047D528 = 1;
                D_0047D530 = 0;
                ig_ps2_timer_get_ticks(&D_0047D5B0);
            }
        } else if ((D_0047A4A0 == 1 && (v & 0x2000)) || (D_0047A4A0 == 0 && !(v & 0x2000))) {
            D_0047A4A0 ^= 1;
            D_0047C450.fbp = D_0047A4A0 ? D_0047A4A8 : 0;
            D_0047C448.fbp = D_0047A4A0 ? D_0047A4A8 : 0;
            Ps2FlipDone();
        }
        iReferSemaStatus(D_0047D560, &info);
        if (info.count != info.max_count) {
            iSignalSema(D_0047D560);
        }
        ig_ps2_gs_priv_write(9);
        ig_ps2_gs_priv_write(7);
        func_002462E0(1);
    }
}

/* GS finish handler (from 0x24D270): counts the event in D_0047D568, runs the timed callbacks at
   the head of the queue that share the first one's time stamp and returns their records to the
   free list D_0047D520, signals semaphore D_0047D558 and tries to start the next packets of
   channels 1 and 2 (0x2462E0). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", ig_ps2_gs_finish_handler);

/* Queues `fn(record, arg)` as a timed callback: takes a 0x18-byte record from the free list
   D_0047D520 (refilled by 0x258E80), stamps it with the clock 0x246390 and appends it to the queue
   D_0047D518/D_0047D510 with interrupts off. */
extern "C" void ig_ps2_timed_callback_add(void (*fn)(Ps2Alarm*, int), int arg)
{
    Ps2Alarm* a;
    D_0047D570++;
    if (D_0047D520 == NULL) {
        ig_ps2_pool_grow(9, &D_0047D520);
    }
    DIntr();
    a = D_0047D520;
    D_0047D520 = a->_04;
    EIntr();
    a->_08 = func_00246390();
    a->_10 = fn;
    a->_14 = arg;
    a->_04 = NULL;
    DIntr();
    if (D_0047D510) {
        D_0047D510->_04 = a;
    } else {
        D_0047D518 = a;
    }
    D_0047D510 = a;
    EIntr();
}

/* Issues a new GS signal id (D_0047D588) into the current draw context's SIGNAL copy, counts it in
   D_0047D5A8, sends the register (mirror slot 0x35) when `flag` is set and returns the id. */
extern "C" int ig_ps2_gs_signal_issue(int flag)
{
    D_0047C420->_1A8 = ++D_0047D588;
    D_0047C420->_1AC = -1;
    D_0047D5A8++;
    if (flag) {
        func_0024D400(0x35);
    }
    return D_0047D588;
}

/* Waits until the GS has signalled `target` ids (D_0047D590): flushes with 0x25BE80, then sleeps
   on semaphore D_0047D550, adding the time spent to D_0047D754. */
extern "C" void ig_ps2_gs_signal_wait(unsigned int target)
{
    unsigned int end;
    unsigned int start;
    func_0025BE80();
    DIntr();
    D_0047EC40 |= 8;
    EIntr();
    while (D_0047D590 < target) {
        ig_ps2_timer_get_ticks(&start);
        D_0047A550 = D_0047D550;
        WaitSema(D_0047D550);
        D_0047A550 = -1;
        ig_ps2_timer_get_ticks(&end);
        D_0047D754 += end - start;
    }
    DIntr();
    D_0047EC40 &= ~8;
    D_0047EC48 &= ~8;
    EIntr();
    D_0047D5A8--;
}
