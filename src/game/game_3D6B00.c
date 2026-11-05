#include "common.h"

/* The particle module file's tail (from 0x3D6B00): stage-area bit tests, a sorted entry
 * table, the sound stream (an SPU2 ring buffer fed over SIF DMA from the disc stream or a
 * file) and GS transfer packet builders. Compiled as C++; the functions keep their
 * func_XXXXXXXX names, declared extern "C".
 *
 * Not built yet: the unit stays `asm` in config/main.yaml. Its last function, func_003D8720,
 * ends at 0x3D8748, where the VU1 microcode follows unaligned, and tools/cc.py pads every
 * function section of a C object to 16 bytes (16 bytes too many here). Lane game3 checked
 * every function below with that padding skipped for this one section: the build stayed
 * byte-identical and the equivalence gates passed. */

/* An entry of the table at D_0050AAD0 (func_003D70F0 adds one). */
typedef struct UnkSortEntry {
    /* 0x00 */ s32 key0;
    /* 0x04 */ s32 key1;
    /* 0x08 */ s32 key2;
    /* 0x0C */ u16 id;
} UnkSortEntry;

/* A sound stream: a small header buffer, then a ring buffer in EE memory (0x30..0x40) copied
 * to an SPU2 ring buffer (0x44..0x54) through SIF DMA. */
typedef struct UnkSoundStream {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 header[0x28];
    /* 0x2C */ u32 headerFill;
    /* 0x30 */ u8 *ring;
    /* 0x34 */ s32 writePos;
    /* 0x38 */ s32 filled;
    /* 0x3C */ s32 ringSize;
    /* 0x40 */ s32 total;
    /* 0x44 */ s32 spuAddr;
    /* 0x48 */ s32 spuSize;
    /* 0x4C */ s32 spuPos;
    /* 0x50 */ s32 spuPlayPos;
    /* 0x54 */ s32 spuSent;
    /* 0x58 */ s32 spuStartAddr;
    /* 0x5C */ s32 spuStartSize;
} UnkSoundStream;

/* One GS register write in a packet (data and register number, as four words). */
typedef struct UnkGsRegWrite {
    /* 0x00 */ u32 dataLo;
    /* 0x04 */ s32 dataHi;
    /* 0x08 */ s32 reg;
    /* 0x0C */ s32 pad;
} UnkGsRegWrite;

/* A GIF tag, as four words. */
typedef struct UnkGifTag {
    /* 0x00 */ u32 lo0;
    /* 0x04 */ u32 lo1;
    /* 0x08 */ u32 regsLo;
    /* 0x0C */ s32 regsHi;
} UnkGifTag;

/* The SIF DMA transfer descriptor (sceSifDmaData). */
typedef struct UnkSifDmaData {
    /* 0x00 */ u32 data;
    /* 0x04 */ u32 addr;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 mode;
} UnkSifDmaData;

extern "C" {

extern UnkSortEntry *D_0050AAD0;
extern u16 *D_0050AAD4;
extern u16 D_0050AAD8;
extern u16 D_0050AADA;
extern s32 D_0050AAE8;
extern s32 D_0050AAF0;
extern s32 D_0050AB1C;
extern s32 D_0050AB20;

void *func_0014F420(u32 size);
void func_0014F610(void *p);
void func_00289DA8(s32 id);
s32 sceSdRemote(s32 arg, s32 command, ...);
s32 sceSifSetDma(UnkSifDmaData *data, s32 count);
s32 sceSifDmaStat(s32 id);
void FlushCache(s32 mode);
s32 sceCdStRead(u32 sectors, void *buffer, u32 mode, u32 *error);
s32 sceCdStStop(void);
s32 fioRead(s32 fd, void *buffer, s32 size);
s32 fioIoctl(s32 fd, s32 request, void *arg);
s32 fioClose(s32 fd);
void *memset(void *dst, int value, unsigned int size);

void func_003D7090(u16 count);
void func_003D70F0(u16 id, s32 key0, s32 key1, s32 key2);
void func_003D73D0(void);
s32 func_003D7660(UnkSoundStream *stream, u8 *ring, s32 ringSize, s32 spuAddr, s32 spuSize,
                  void *startData, s32 startAddr, s32 startSize);
void func_003D7700(UnkSoundStream *stream);
void func_003D7770(UnkSoundStream *stream);
void func_003D7810(UnkSoundStream *stream, u8 **p1, s32 *n1, u8 **p2, s32 *n2);
void func_003D78D0(UnkSoundStream *stream, s32 n);
s32 func_003D7960(UnkSoundStream *stream);
void func_003D7B40(u32 *p1, s32 *n1, u32 *p2, s32 *n2, UnkSoundStream *stream, s32 pos);
s32 func_003D7C20(u32 dst1, s32 n1, u32 dst2, s32 n2, u8 *src1, s32 m1, u8 *src2, s32 m2);
s32 func_003D7D70(u32 dst, void *src, s32 size);
void func_003D7DF0(s32 volume);
void func_003D7E60(s32 volume);
s32 func_003D81B0(void);
s32 func_003D8200(void *buffer, s32 size);
s32 func_003D82B0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
s32 func_003D82D0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
void func_003D8530(u64 *tag, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc);
void func_003D85A0(UnkGifTag *tag, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop,
                   u32 nloop);
void func_003D85F0(UnkGsRegWrite *w, u32 dbp, u32 dbw, u32 dpsm);
void func_003D8650(UnkGsRegWrite *w, u32 dir, u32 dsax, u32 dsay);
void func_003D86B0(UnkGsRegWrite *w, u32 rrw, u32 rrh);
void func_003D8700(UnkGsRegWrite *w, u32 xdir);
void func_003D8720(u32 addr);

}


INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D6B00);

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D6D90);

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D6FC0);

/* Allocates the entry table and its order table for `count` entries. */
#ifdef NON_MATCHING
void func_003D7090(u16 count) {
    D_0050AAD0 = (UnkSortEntry *)func_0014F420(count * sizeof(UnkSortEntry));
    D_0050AAD4 = (u16 *)func_0014F420(count * sizeof(u16));
    D_0050AADA = count;
    D_0050AAD8 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7090);
#endif

void func_003D70F0(u16 id, s32 key0, s32 key1, s32 key2) {
    D_0050AAD0[D_0050AAD8].id = id;
    D_0050AAD0[D_0050AAD8].key0 = key0;
    D_0050AAD0[D_0050AAD8].key1 = key1;
    D_0050AAD0[D_0050AAD8].key2 = key2;
    D_0050AAD4[D_0050AAD8] = D_0050AAD8;
    D_0050AAD8++;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D71A0);

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7310);

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7370);

void func_003D73D0(void) {
    if (D_0050AAD0 != NULL) {
        func_0014F610(D_0050AAD0);
    }
    if (D_0050AAD4 != NULL) {
        func_0014F610(D_0050AAD4);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7420);

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7470);

s32 func_003D7660(UnkSoundStream *stream, u8 *ring, s32 ringSize, s32 spuAddr, s32 spuSize,
                  void *startData, s32 startAddr, s32 startSize) {
    stream->state = 0;
    stream->headerFill = 0;
    stream->ring = ring;
    stream->writePos = 0;
    stream->filled = 0;
    stream->ringSize = ringSize;
    stream->total = 0;
    stream->spuSent = 0;
    stream->spuSize = spuSize;
    stream->spuPos = 0;
    stream->spuPlayPos = 0;
    stream->spuAddr = spuAddr;
    stream->spuStartAddr = startAddr;
    stream->spuStartSize = startSize;
    memset(startData, 0, startSize);
    func_003D7D70(stream->spuStartAddr, startData, startSize);
    func_003D7DF0(0x3FFF);
    return 1;
}

void func_003D7700(UnkSoundStream *stream) {
    func_003D7E60(0x7FFF);
    sceSdRemote(1, 0x80E0, 0, 0x13, stream->spuAddr, stream->spuSize / 1024 * 1024,
                stream->spuAddr + stream->spuPlayPos);
    stream->state = 2;
}

void func_003D7770(UnkSoundStream *stream) {
    stream->state = 3;
    func_003D7E60(0);
    stream->spuPlayPos = (sceSdRemote(1, 0x80E0, 0, 2, 0, 0) & 0xFFFFFF) - stream->spuAddr;
    sceSdRemote(1, 0x80D0, 0, 0, stream->spuStartAddr, 0x4000, stream->spuStartSize);
    stream->state = 0;
    stream->headerFill = 0;
    stream->writePos = 0;
    stream->filled = 0;
    stream->total = 0;
    stream->spuSent = 0;
    stream->spuPos = 0;
    stream->spuPlayPos = 0;
}

/* The free space to write next: up to two pieces (the ring wraps). */
#ifdef NON_MATCHING
void func_003D7810(UnkSoundStream *stream, u8 **p1, s32 *n1, u8 **p2, s32 *n2) {
    if (stream->state == 0) {
        *p1 = stream->header + stream->headerFill;
        *n1 = sizeof(stream->header) - stream->headerFill;
        *p2 = stream->ring;
        *n2 = stream->ringSize;
    } else {
        s32 space = stream->ringSize - stream->filled;

        if (stream->ringSize - stream->writePos >= space) {
            *p1 = stream->ring + stream->writePos;
            *n1 = space;
            *p2 = NULL;
            *n2 = 0;
        } else {
            *p1 = stream->ring + stream->writePos;
            *n1 = stream->ringSize - stream->writePos;
            *p2 = stream->ring;
            *n2 = space - (stream->ringSize - stream->writePos);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7810);
#endif

/* Accounts for `n` bytes written: the header first, then the ring. */
#ifdef NON_MATCHING
void func_003D78D0(UnkSoundStream *stream, s32 n) {
    if (stream->state == 0) {
        u32 count = sizeof(stream->header) - stream->headerFill;

        if (n < count) {
            count = n;
        }
        stream->headerFill += count;
        if (stream->headerFill >= sizeof(stream->header)) {
            stream->state = 1;
        }
        n -= count;
    }
    stream->writePos = (stream->writePos + n) % stream->ringSize;
    stream->filled += n;
    stream->total += n;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D78D0);
#endif

s32 func_003D7960(UnkSoundStream *stream) {
    return stream->spuSent >= stream->spuSize;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7980);

/* The free space in the SPU ring buffer behind the play position `pos`, in whole 1 KB
 * blocks and up to two pieces; none while the play position is less than 1 KB ahead. */
#ifdef NON_MATCHING
void func_003D7B40(u32 *p1, s32 *n1, u32 *p2, s32 *n2, UnkSoundStream *stream, s32 pos) {
    s32 space = (pos + stream->spuSize - stream->spuPos - 0x400) % stream->spuSize;
    s32 ahead = pos - stream->spuPos;

    if (ahead >= 0 && ahead < 0x400) {
        *p1 = stream->spuAddr;
        *n1 = 0;
        *p2 = stream->spuAddr;
        *n2 = 0;
        return;
    }
    space = space / 1024 * 1024;
    if (stream->spuSize - stream->spuPos >= space) {
        *p1 = stream->spuAddr + stream->spuPos;
        *n1 = space;
        *p2 = 0;
        *n2 = 0;
    } else {
        *p1 = stream->spuAddr + stream->spuPos;
        *n1 = stream->spuSize - stream->spuPos;
        *p2 = stream->spuAddr;
        *n2 = space - (stream->spuSize - stream->spuPos);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7B40);
#endif

/* Copies the EE ring's two pieces (src1, m1 and src2, m2) into the SPU ring's two pieces
 * (dst1, n1 and dst2, n2), clipped to the room there; returns the bytes sent. */
#ifdef NON_MATCHING
s32 func_003D7C20(u32 dst1, s32 n1, u32 dst2, s32 n2, u8 *src1, s32 m1, u8 *src2, s32 m2) {
    s32 rest;

    if (n1 + n2 < m1 + m2) {
        s32 excess = (m1 + m2) - (n1 + n2);

        if (excess >= m2) {
            m1 -= excess - m2;
            m2 = 0;
        } else {
            m2 -= excess;
        }
    }
    rest = n1 - m1;
    if (m1 >= n1) {
        func_003D7D70(dst1, src1, n1);
        func_003D7D70(dst2, src1 + n1, m1 - n1);
        func_003D7D70(dst2 + m1 - n1, src2, m2);
    } else if (m2 >= rest) {
        func_003D7D70(dst1, src1, m1);
        func_003D7D70(dst1 + m1, src2, rest);
        func_003D7D70(dst2, src2 + n1 - m1, m2 - rest);
    } else {
        func_003D7D70(dst1, src1, m1);
        func_003D7D70(dst1 + m1, src2, m2);
    }
    return m1 + m2;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7C20);
#endif

/* Copies `size` bytes to IOP memory at `dst` over SIF DMA and waits for it. */
#ifdef NON_MATCHING
s32 func_003D7D70(u32 dst, void *src, s32 size) {
    UnkSifDmaData dma;
    s32 id;

    if (size <= 0) {
        return 0;
    }
    dma.data = (u32)src;
    dma.addr = dst;
    dma.size = size;
    dma.mode = 0;
    FlushCache(0);
    id = sceSifSetDma(&dma, 1);
    while (sceSifDmaStat(id) >= 0) {
    }
    return size;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7D70);
#endif

#ifdef NON_MATCHING
void func_003D7DF0(s32 volume) {
    s32 core;

    for (core = 0; core < 2; core++) {
        sceSdRemote(1, 0x8010, core | 0x980, volume);
        sceSdRemote(1, 0x8010, core | 0xA80, volume);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7DF0);
#endif

#ifdef NON_MATCHING
void func_003D7E60(s32 volume) {
    sceSdRemote(1, 0x8010, 0xF80, volume);
    sceSdRemote(1, 0x8010, 0x1080, volume);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7E60);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D7EB0);

/* Closes the stream source: the disc stream (and its IOP buffer) or the file. */
s32 func_003D81B0(void) {
    if (D_0050AAF0 != 0) {
        sceCdStStop();
        func_00289DA8(D_0050AB1C);
    } else {
        fioClose(D_0050AB20);
    }
    return 1;
}

/* Reads `size` bytes from the stream source; a file read completes asynchronously and
 * returns 0 until it is done. */
#ifdef NON_MATCHING
s32 func_003D8200(void *buffer, s32 size) {
    u32 error;
    s32 status;

    if (D_0050AAF0 != 0) {
        return sceCdStRead(size >> 11, buffer, 0, &error) << 11;
    }
    if (D_0050AAE8 == 0) {
        fioRead(D_0050AB20, buffer, size);
        D_0050AAE8 = 1;
    }
    fioIoctl(D_0050AB20, 1, &status);
    if (status == 0) {
        D_0050AAE8 = 0;
        return size;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D8200);
#endif

s32 func_003D82B0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    return func_003D82D0(a0, a1, 0x400, a2, a3, a4, a5);
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D82D0);

/* Writes a DMA tag. */
void func_003D8530(u64 *tag, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc) {
    *tag = ((u64)spr << 63) | ((u64)(addr & ~0xF) << 32) | ((u64)irq << 31) | ((u64)id << 28) |
           ((u64)pce << 26) | (u64)qwc;
}

/* Writes a GIF tag. */
void func_003D85A0(UnkGifTag *tag, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop,
                   u32 nloop) {
    tag->lo0 = (eop << 15) | nloop;
    tag->lo1 = (pre << 14) | (prim << 15) | (flg << 26) | (nreg << 28);
    tag->regsLo = regs & 0xFFFFFFFF;
    tag->regsHi = regs >> 32;
}

/* BITBLTBUF (0x50) with the destination fields. */
void func_003D85F0(UnkGsRegWrite *w, u32 dbp, u32 dbw, u32 dpsm) {
    u64 data = ((u64)dpsm << 56) | ((u64)dbw << 48) | ((u64)dbp << 32);

    w->dataLo = data & 0xFFFFFFFF;
    w->dataHi = data >> 32;
    w->reg = 0x50;
    w->pad = 0;
}

/* TRXPOS (0x51) with the destination fields. */
void func_003D8650(UnkGsRegWrite *w, u32 dir, u32 dsax, u32 dsay) {
    u64 data = ((u64)dir << 59) | ((u64)dsay << 48) | ((u64)dsax << 32);

    w->dataLo = data & 0xFFFFFFFF;
    w->dataHi = data >> 32;
    w->reg = 0x51;
    w->pad = 0;
}

/* TRXREG (0x52). */
void func_003D86B0(UnkGsRegWrite *w, u32 rrw, u32 rrh) {
    u64 data = ((u64)rrh << 32) | (u64)rrw;

    w->dataLo = data & 0xFFFFFFFF;
    w->dataHi = data >> 32;
    w->reg = 0x52;
    w->pad = 0;
}

/* TRXDIR (0x53). */
void func_003D8700(UnkGsRegWrite *w, u32 xdir) {
    w->dataLo = (u64)xdir & 0xFFFFFFFF;
    w->dataHi = (u64)xdir >> 32;
    w->reg = 0x53;
    w->pad = 0;
}

/* Starts DMA channel 2 (GIF) in chain mode on the tag list at `addr`. */
#ifdef NON_MATCHING
void func_003D8720(u32 addr) {
    *(volatile u32 *)0x1000A030 = addr & 0x0FFFFFFF;
    *(volatile u32 *)0x1000A020 = 0;
    *(volatile u32 *)0x1000A000 = 0x105;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", func_003D8720);
#endif
