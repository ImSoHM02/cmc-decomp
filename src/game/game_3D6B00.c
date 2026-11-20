/* The movie player's sound and file streams and the GS transfer packet builders. Before them
 * come actor masks by board area or side and a three-key sort; the full list is in the comment
 * after the includes. */
#include "common.h"
typedef struct UnkVec3f3D7 {
    f32 x, y, z;
} UnkVec3f3D7;

#include "game/actor.h"
#include <math.h>
#include "alchemy/igMemoryPool.h"

extern "C" {
void actor_mask_sides(u64 *mask, u8 sides, s32 set);
}

extern "C" {
void sort_run(s32 desc0, s32 desc1, s32 desc2);
}
/* The particle module file's tail (from 0x3D6B00): actor bit masks by board area or side, a
 * small three-key sort used by the AI and board code, the movie player's sound stream (an IOP
 * buffer fed over SIF DMA and played by an SPU2 block transfer), the file stream the movie
 * opcode reads, and GS transfer packet builders. Compiled as C++; the functions keep their
 * func_XXXXXXXX names, declared extern "C".
 *
 * Its last function, gfx_dma_start_gif, ends at 0x3D8748, where the VU1 microcode follows
 * unaligned; tools/cc.py pads a unit's last function no further than the unit's end. */

/* An entry of the table at g_sort_table (sort_add adds one). */
typedef struct SortEntry {
    /* 0x00 */ s32 key0;
    /* 0x04 */ s32 key1;
    /* 0x08 */ s32 key2;
    /* 0x0C */ u16 id;
} SortEntry;

/* A sound stream: a small header buffer, then a ring buffer in EE memory (0x30..0x40) copied
 * through SIF DMA to a ring buffer in IOP memory (0x44..0x54), which the SPU2 block transfer
 * plays in a loop. zeroBuf is an IOP buffer of zeros, copied to SPU2 memory 0x4000 on stop. */
typedef struct SoundStream {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 header[0x28];
    /* 0x2C */ u32 headerFill;
    /* 0x30 */ u8 *ring;
    /* 0x34 */ s32 writePos;
    /* 0x38 */ s32 filled;
    /* 0x3C */ s32 ringSize;
    /* 0x40 */ s32 total;
    /* 0x44 */ s32 iopBuf;
    /* 0x48 */ s32 iopSize;
    /* 0x4C */ s32 iopPos;
    /* 0x50 */ s32 playPos;
    /* 0x54 */ s32 iopSent;
    /* 0x58 */ s32 zeroBuf;
    /* 0x5C */ s32 zeroSize;
} SoundStream;

/* One GS register write in a packet (data and register number, as four words). */
typedef struct GsRegWrite {
    /* 0x00 */ u32 dataLo;
    /* 0x04 */ s32 dataHi;
    /* 0x08 */ s32 reg;
    /* 0x0C */ s32 pad;
} GsRegWrite;

/* A GIF tag, as four words. */
typedef struct GifTag {
    /* 0x00 */ u32 lo0;
    /* 0x04 */ u32 lo1;
    /* 0x08 */ u32 regsLo;
    /* 0x0C */ s32 regsHi;
} GifTag;

/* A quadword of a DMA packet. */
typedef union Qword {
    u64 dmaTag;
    GifTag gifTag;
    GsRegWrite reg;
} Qword;

/* The disc file record sceCdSearchFile fills (sceCdlFILE). */
typedef struct CdFile {
    /* 0x00 */ u32 lsn;
    /* 0x04 */ u32 size;
    /* 0x08 */ char name[16];
    /* 0x18 */ u8 date[8];
} CdFile;

/* The disc read mode (sceCdRMode). */
typedef struct CdReadMode {
    /* 0x00 */ u8 trycount;
    /* 0x01 */ u8 spindlctrl;
    /* 0x02 */ u8 datapattern;
    /* 0x03 */ u8 pad;
} CdReadMode;

/* The SIF DMA transfer descriptor (sceSifDmaData). */
typedef struct SifDmaData {
    /* 0x00 */ u32 data;
    /* 0x04 */ u32 addr;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 mode;
} SifDmaData;

extern "C" {

/* The sort table (sort_alloc stores its count after its capacity, in statement order). */
typedef struct SortTable {
    /* 0x0 */ SortEntry *entries;
    /* 0x4 */ u16 *order;
    /* 0x8 */ u16 count;
    /* 0xA */ u16 capacity;
} SortTable;

extern SortTable g_sort_table;

/* The stream source: the disc stream or a file. */
typedef struct StreamFile {
    /* 0x00 */ s32 cdReady;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ s32 reading;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ s32 isCd;
    /* 0x14 */ s32 size;
    /* 0x18 */ CdFile file;
    /* 0x38 */ char pad38[4];
    /* 0x3C */ void *iopBuffer;
    /* 0x40 */ s32 fd;
} StreamFile;

#include "game/board.h"
extern "C" {
extern void *g_pool_set;
void *mem_alloc_zeroed(void *owner, s32 arg1, u32 size, s32 align);
void actor_mask_cells(s64 *mask, u8 *cells, s32 on);
}
extern StreamFile g_stream_file;

void *operator_new(u32 size);
void func_00289DA8(void *p);
s32 sceSdRemote(s32 arg, s32 command, ...);
s32 sceSifSetDma(SifDmaData *data, s32 count);
s32 sceSifDmaStat(s32 id);
void FlushCache(s32 mode);
s32 sceCdStRead(u32 sectors, void *buffer, u32 mode, u32 *error);
s32 sceCdStStop(void);
s32 fioRead(s32 fd, void *buffer, s32 size);
s32 fioIoctl(s32 fd, s32 request, void *arg);
s32 fioClose(s32 fd);
s32 fioOpen(const char *name, s32 mode);
s32 fioLseek(s32 fd, s32 offset, s32 whence);
char *index(const char *s, int c);
char *strncpy(char *dst, const char *src, unsigned int n);
int strcmp(const char *a, const char *b);
unsigned int strlen(const char *s);
int toupper(int c);
int sprintf(char *buffer, const char *format, ...);
s32 sceCdInit(s32 mode);
s32 sceCdMmode(s32 media);
s32 sceCdDiskReady(s32 mode);
void *SifAllocIopHeap(s32 size);
s32 sceCdStInit(u32 bufmax, u32 bankmax, u32 buffer);
s32 sceCdSearchFile(CdFile *file, const char *name);
s32 sceCdStStart(u32 lsn, CdReadMode *mode);
void *memset(void *dst, int value, unsigned int size);

void sort_alloc(u16 count);
void sort_add(u16 id, s32 key0, s32 key1, s32 key2);
void sort_read_u8(u8 *out);
void sort_read_u16(u16 *out);
void sort_free(void);
s32 snd_stream_init(SoundStream *stream, u8 *ring, s32 ringSize, s32 iopBuf, s32 iopSize,
                  void *startData, s32 startAddr, s32 startSize);
void snd_stream_play(SoundStream *stream);
void snd_stream_stop(SoundStream *stream);
void snd_stream_get_space(SoundStream *stream, u8 **p1, s32 *n1, u8 **p2, s32 *n2);
void snd_stream_commit(SoundStream *stream, s32 n);
s32 snd_stream_is_primed(SoundStream *stream);
s32 snd_stream_update(SoundStream *stream);
void snd_stream_free_blocks(u32 *p1, s32 *n1, u32 *p2, s32 *n2, SoundStream *stream, s32 pos);
s32 snd_stream_copy(u32 dst1, s32 n1, u32 dst2, s32 n2, u8 *src1, s32 m1, u8 *src2, s32 m2);
s32 mem_copy_to_iop(u32 dst, void *src, s32 size);
void snd_set_master_volume(s32 volume);
void snd_set_input_volume(s32 volume);
s32 stream_file_open(const char *path);
s32 stream_file_close(void);
s32 stream_file_read(void *buffer, s32 size);
s32 gfx_build_macroblock_upload(void *buffer, u32 src, s32 x, s32 y, s32 width, s32 height);
s32 gfx_build_block_upload(void *buffer, u32 src, s32 stride, s32 x, s32 y, s32 width, s32 height);
void gfx_write_dma_tag(Qword *q, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc);
void gfx_write_gif_tag(Qword *q, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop,
                   u32 nloop);
void gfx_write_bitbltbuf(Qword *q, u32 dbp, u32 dbw, u32 dpsm);
void gfx_write_trxpos(Qword *q, u32 dir, u32 dsax, u32 dsay);
void gfx_write_trxreg(Qword *q, u32 rrw, u32 rrh);
void gfx_write_trxdir(Qword *q, u32 xdir);
void gfx_dma_start_gif(u32 addr);

}


/* Sets (`on`) or clears in `*mask` the bit of each actor standing on one of the cells listed in
 * `cells` (x, y byte pairs ended by 0xFF 0xFF), using a scratch grid of the board's size;
 * setting takes only the actors with flag bit 0. */
#ifdef NON_MATCHING
void actor_mask_cells(s64 *mask, u8 *cells, s32 on) {
    s32 i = 0;
    BoardGrid *size = g_board->grids[g_board->gridIndex];
    u8 *grid = (u8 *)mem_alloc_zeroed(g_pool_set, -2, size->w * size->h, 0x10);
    u8 x = cells[i];
    u8 y = cells[i + 1];
    UnkActor *actor;

    i += 2;
    while (x != 0xFF || y != 0xFF) {
        grid[x + y * g_board->grids[g_board->gridIndex]->w] = 1;
        x = cells[i];
        y = cells[i + 1];
        i += 2;
    }
    actor = g_board_actors;
    if (on) {
        for (i = 0; i < 0x20; i++, actor++) {
            if (actor->flags & 1) {
                u8 ax = actor->cur.pos.x / 10.0f;
                size = g_board->grids[g_board->gridIndex];
                u8 az = actor->cur.pos.z / 10.0f;
                if (grid[ax + az * size->w]) {
                    *mask |= 1 << i;
                }
            }
        }
    } else {
        for (i = 0; i < 0x20; i++, actor++) {
            s32 bit = 1 << i;
            if (*mask & bit) {
                u8 ax = actor->cur.pos.x / 10.0f;
                size = g_board->grids[g_board->gridIndex];
                u8 az = actor->cur.pos.z / 10.0f;
                if (grid[ax + az * size->w]) {
                    *mask &= ~bit;
                }
            }
        }
    }
    if (grid != NULL) {
        func_0014F610(grid);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", actor_mask_cells);
#endif

/* Sets (`on`) or clears in `*mask` the bit of each of the 32 actors whose cell (pos.x / 10,
 * pos.z / 10, through func_002A64E8) lies in the w x h rectangle at (x, y); setting takes only
 * the actors with flag bit 0. Read from the m2c draft. */
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", actor_mask_rect);

/* Sets (`set`) or clears in `*mask` the bit of each of the 32 actors whose side bit is in
 * `sides`; setting takes only the actors with flag bit 0. */
void actor_mask_sides(u64 *mask, u8 sides, s32 set) {
    UnkActor *actor = g_board_actors;
    s32 i;

    if (set) {
        for (i = 0; i < 32; i++, actor++) {
            if ((actor->flags & 1) && (sides & (1 << actor->element))) {
                *mask |= 1 << i;
            }
        }
    } else {
        for (i = 0; i < 32; i++, actor++) {
            s32 bit = 1 << i;

            if ((*mask & bit) && (sides & (1 << actor->element))) {
                *mask &= ~bit;
            }
        }
    }
}

/* Allocates the entry table and its order table for `count` entries. */
#ifdef NON_MATCHING
void sort_alloc(u16 count) {
    g_sort_table.entries = (SortEntry *)operator_new(count * sizeof(SortEntry));
    g_sort_table.order = (u16 *)operator_new(count * sizeof(u16));
    g_sort_table.capacity = count;
    g_sort_table.count = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", sort_alloc);
#endif

/* Appends an entry (id and three keys) to the sort table and to the end of its order. */
void sort_add(u16 id, s32 key0, s32 key1, s32 key2) {
    g_sort_table.entries[g_sort_table.count].id = id;
    g_sort_table.entries[g_sort_table.count].key0 = key0;
    g_sort_table.entries[g_sort_table.count].key1 = key1;
    g_sort_table.entries[g_sort_table.count].key2 = key2;
    g_sort_table.order[g_sort_table.count] = g_sort_table.count;
    g_sort_table.count++;
}

#ifdef NON_MATCHING
/* Sorts the order table by the entries' three keys, each descending when its flag is set
 * (an exchange sort: every later slot is compared with slot i and swapped into it). */
void sort_run(s32 desc0, s32 desc1, s32 desc2) {
    u16 *order = g_sort_table.order;
    s32 i;
    s32 j;

    for (i = 0; i < g_sort_table.count - 1; i++) {
        for (j = i + 1; j < g_sort_table.count; j++) {
            SortEntry *a = &g_sort_table.entries[order[i]];
            SortEntry *b = &g_sort_table.entries[order[j]];
            u16 tmp;

            if (a->key0 < b->key0) {
                if (desc0) {
                    tmp = order[i];
                    order[i] = order[j];
                    order[j] = tmp;
                }
            } else if (a->key0 == b->key0) {
                if (a->key1 < b->key1) {
                    if (desc1) {
                        tmp = order[i];
                        order[i] = order[j];
                        order[j] = tmp;
                    }
                } else if (a->key1 == b->key1) {
                    if (a->key2 < b->key2) {
                        if (desc2) {
                            tmp = order[i];
                            order[i] = order[j];
                            order[j] = tmp;
                        }
                    } else if (a->key2 != b->key2) {
                        if (!desc2) {
                            tmp = order[i];
                            order[i] = order[j];
                            order[j] = tmp;
                        }
                    }
                } else if (!desc1) {
                    tmp = order[i];
                    order[i] = order[j];
                    order[j] = tmp;
                }
            } else if (!desc0) {
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", sort_run);
#endif

/* Writes the entries' ids in sorted order to `out` as bytes. */
void sort_read_u8(u8 *out) {
    s32 i;
    for (i = 0; i < g_sort_table.count; i++) {
        out[i] = g_sort_table.entries[g_sort_table.order[i]].id;
    }
}

/* Writes the entries' ids in sorted order to `out` as halfwords. */
void sort_read_u16(u16 *out) {
    s32 i;
    for (i = 0; i < g_sort_table.count; i++) {
        out[i] = g_sort_table.entries[g_sort_table.order[i]].id;
    }
}

/* Frees the sort table's entry and order tables. */
void sort_free(void) {
    if (g_sort_table.entries != NULL) {
        func_0014F610(g_sort_table.entries);
    }
    if (g_sort_table.order != NULL) {
        func_0014F610(g_sort_table.order);
    }
}

/* dot(c, a - b): the signed distance of point a from the plane through b with unit normal c. */
extern "C" f32 vec3_plane_distance(UnkVec3f3D7 *a, UnkVec3f3D7 *b, UnkVec3f3D7 *c) {
    return c->x * (a->x - b->x) + c->y * (a->y - b->y) + c->z * (a->z - b->z);
}

/* Misses: float scheduling and colouring (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* A three-component dot product taking both vectors by value (the game copies them to the
 * stack: `*dir` twice, `*pos` once). */
static inline f32 vec_dot3(igVec4f a, igVec4f b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* Solves the quadratic a^2 t^2 + 2 a c t + c^2 - radius^2 = 0, i.e. (a t + c)^2 = radius^2,
 * with a = dir . (from - to) and c = dir . to - pos . dir (xyz only), and returns the root of
 * smaller magnitude, or 1e8 when a is 0. Its caller is geom_tri_push_sphere, which passes a triangle
 * corner (pos), the triangle's unit normal (dir), the sphere's new and old centres (from, to)
 * and its radius: t is where the move from `to` toward `from` comes within `radius` of the
 * plane. */
extern "C" f32 geom_sphere_plane_time(igVec4f *pos, igVec4f *dir, igVec4f *from, igVec4f *to, f32 radius) {
    igVec4f e(from->x - to->x, from->y - to->y, from->z - to->z, 0.0f);
    f32 a = vec_dot3(*dir, e);
    f32 aa;
    f32 b;
    f32 c;
    f32 root;
    f32 inv;
    f32 t0;
    f32 t1;

    if (a == 0.0f) {
        return 1e8f;
    }
    aa = a * a;
    c = vec_dot3(*dir, *to) - vec_dot3(*pos, *dir);
    b = 2.0f * a * c;
    root = sqrtf(b * b - 4.0f * aa * (c * c - radius * radius));
    inv = 1.0f / (2.0f * aa);
    t0 = inv * (-b - root);
    t1 = inv * (-b + root);
    if ((t0 < 0.0f ? -t0 : t0) < (t1 < 0.0f ? -t1 : t1)) {
        return t0;
    }
    return t1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", geom_sphere_plane_time);
#endif

/* Sets up a sound stream on an EE ring and an IOP ring, clears the IOP zero buffer and sets the
 * master volume to 0x3FFF; returns 1. */
s32 snd_stream_init(SoundStream *stream, u8 *ring, s32 ringSize, s32 iopBuf, s32 iopSize,
                  void *startData, s32 startAddr, s32 startSize) {
    stream->state = 0;
    stream->headerFill = 0;
    stream->ring = ring;
    stream->writePos = 0;
    stream->filled = 0;
    stream->ringSize = ringSize;
    stream->total = 0;
    stream->iopSent = 0;
    stream->iopSize = iopSize;
    stream->iopPos = 0;
    stream->playPos = 0;
    stream->iopBuf = iopBuf;
    stream->zeroBuf = startAddr;
    stream->zeroSize = startSize;
    memset(startData, 0, startSize);
    mem_copy_to_iop(stream->zeroBuf, startData, startSize);
    snd_set_master_volume(0x3FFF);
    return 1;
}

/* Starts playback: input volume 0x7FFF, then the looped SPU2 block transfer of the IOP ring
 * from the saved play position (state 2). */
void snd_stream_play(SoundStream *stream) {
    snd_set_input_volume(0x7FFF);
    sceSdRemote(1, 0x80E0, 0, 0x13, stream->iopBuf, stream->iopSize / 1024 * 1024,
                stream->iopBuf + stream->playPos);
    stream->state = 2;
}

/* Stops playback: input volume 0, keeps the play position, clears SPU2 memory from 0x4000 with
 * the zero buffer and resets the stream. */
void snd_stream_stop(SoundStream *stream) {
    stream->state = 3;
    snd_set_input_volume(0);
    stream->playPos = (sceSdRemote(1, 0x80E0, 0, 2, 0, 0) & 0xFFFFFF) - stream->iopBuf;
    sceSdRemote(1, 0x80D0, 0, 0, stream->zeroBuf, 0x4000, stream->zeroSize);
    stream->state = 0;
    stream->headerFill = 0;
    stream->writePos = 0;
    stream->filled = 0;
    stream->total = 0;
    stream->iopSent = 0;
    stream->iopPos = 0;
    stream->playPos = 0;
}

/* The free space to write next: up to two pieces (the ring wraps). */
#ifdef NON_MATCHING
void snd_stream_get_space(SoundStream *stream, u8 **p1, s32 *n1, u8 **p2, s32 *n2) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", snd_stream_get_space);
#endif

/* Accounts for `n` bytes written: the header first, then the ring. */
void snd_stream_commit(SoundStream *stream, s32 n) {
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

/* 1 once the whole IOP ring has been sent, so playback can start. */
s32 snd_stream_is_primed(SoundStream *stream) {
    return stream->iopSent >= stream->iopSize;
}

#ifdef NON_MATCHING
/* Sends what the ring holds to the IOP ring buffer, in 1 KB blocks: from the start while
 * filling it (state 1), behind the play position while playing (state 2). Returns the bytes
 * sent. */
s32 snd_stream_update(SoundStream *stream) {
    u32 p1;
    u32 p2;
    s32 n1;
    s32 n2;
    s32 sent = 0;

    switch (stream->state) {
    case 0:
        return 0;
    case 1:
        p1 = stream->iopBuf + stream->iopSent % stream->iopSize;
        n1 = stream->iopSize - stream->iopSent;
        p2 = 0;
        n2 = 0;
        break;
    case 2:
        snd_stream_free_blocks(&p1, &n1, &p2, &n2, stream,
                      (sceSdRemote(1, 0x8100, 0) & 0xFFFFFF) - stream->iopBuf);
        break;
    case 3:
        return 0;
    }
    {
        u8 *src = stream->ring +
                  (stream->ringSize + (stream->writePos - stream->filled)) % stream->ringSize;
        s32 size = stream->filled / 1024 * 1024;
        s32 m1 = stream->ring + stream->ringSize - src;
        s32 m2;

        m1 = m1 < size ? m1 : size;
        m2 = size - m1;
        if (n1 + n2 >= 0x400 && m1 + m2 >= 0x400) {
            sent = snd_stream_copy(p1, n1, p2, n2, src, m1, stream->ring, m2);
        }
    }
    stream->filled -= sent;
    stream->iopSent += sent;
    stream->iopPos = (stream->iopPos + sent) % stream->iopSize;
    return sent;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", snd_stream_update);
#endif

/* The free space in the IOP ring buffer behind the play position `pos`, in whole 1 KB
 * blocks and up to two pieces; none while the play position is less than 1 KB ahead. */
#ifdef NON_MATCHING
void snd_stream_free_blocks(u32 *p1, s32 *n1, u32 *p2, s32 *n2, SoundStream *stream, s32 pos) {
    s32 space = (pos + stream->iopSize - stream->iopPos - 0x400) % stream->iopSize;
    s32 ahead = pos - stream->iopPos;

    if (ahead >= 0 && ahead < 0x400) {
        *p1 = stream->iopBuf;
        *n1 = 0;
        *p2 = stream->iopBuf;
        *n2 = 0;
        return;
    }
    space = space / 1024 * 1024;
    if (stream->iopSize - stream->iopPos >= space) {
        *p1 = stream->iopBuf + stream->iopPos;
        *n1 = space;
        *p2 = 0;
        *n2 = 0;
    } else {
        *p1 = stream->iopBuf + stream->iopPos;
        *n1 = stream->iopSize - stream->iopPos;
        *p2 = stream->iopBuf;
        *n2 = space - (stream->iopSize - stream->iopPos);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", snd_stream_free_blocks);
#endif

/* Copies the EE ring's two pieces (src1, m1 and src2, m2) into the IOP ring's two pieces
 * (dst1, n1 and dst2, n2), clipped to the room there; returns the bytes sent. */
s32 snd_stream_copy(u32 dst1, s32 n1, u32 dst2, s32 n2, u8 *src1, s32 m1, u8 *src2, s32 m2) {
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
        mem_copy_to_iop(dst1, src1, n1);
        mem_copy_to_iop(dst2, src1 + n1, m1 - n1);
        mem_copy_to_iop(dst2 + m1 - n1, src2, m2);
    } else if (m2 >= rest) {
        mem_copy_to_iop(dst1, src1, m1);
        mem_copy_to_iop(dst1 + m1, src2, rest);
        mem_copy_to_iop(dst2, src2 + n1 - m1, m2 - rest);
    } else {
        mem_copy_to_iop(dst1, src1, m1);
        mem_copy_to_iop(dst1 + m1, src2, m2);
    }
    return m1 + m2;
}

/* Copies `size` bytes to IOP memory at `dst` over SIF DMA and waits for it. */
s32 mem_copy_to_iop(u32 dst, void *src, s32 size) {
    SifDmaData dma;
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

#ifdef NON_MATCHING
void snd_set_master_volume(s32 volume) {
    s32 core;

    for (core = 0; core < 2; core++) {
        sceSdRemote(1, 0x8010, core | 0x980, volume);
        sceSdRemote(1, 0x8010, core | 0xA80, volume);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", snd_set_master_volume);
#endif

#ifdef NON_MATCHING
void snd_set_input_volume(s32 volume) {
    sceSdRemote(1, 0x8010, 0xF80, volume);
    sceSdRemote(1, 0x8010, 0x1080, volume);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", snd_set_input_volume);
#endif

/* Opens a sound stream: "cdrom0:" paths go through the disc stream (upper case, '\\'
 * separators, ";1" added when missing), others through a file opened without waiting
 * ("host0:" when the path names no device). Returns 1 when open. */
#ifdef NON_MATCHING
s32 stream_file_open(const char *path) {
    char name[0x100];
    char device[0x48];
    CdReadMode mode;
    s32 status;
    char *colon = index(path, ':');

    if (colon != NULL) {
        s32 length = colon - path;

        strncpy(device, path, length);
        device[length] = '\0';
        if (strcmp(device, "cdrom0") == 0) {
            s32 i;
            s32 count = strlen(colon + 1);

            g_stream_file.isCd = 1;
            for (i = 0; i < count; i++) {
                char *c = colon + i + 1;

                if (*c == '/') {
                    *c = '\\';
                }
                *c = toupper(*c);
            }
            sprintf(name, "%s%s", colon + 1, index(path, ';') ? "" : ";1");
        } else {
            g_stream_file.isCd = 0;
            sprintf(name, "%s:%s", device, colon + 1);
        }
    } else {
        char host[] = "host0";

        g_stream_file.isCd = 0;
        sprintf(name, "%s:%s", host, path);
    }
    if (g_stream_file.isCd != 0) {
        if (g_stream_file.cdReady == 0) {
            sceCdInit(0);
            sceCdMmode(2);
            sceCdDiskReady(0);
            g_stream_file.cdReady = 1;
        }
        g_stream_file.iopBuffer = SifAllocIopHeap(0x28010);
        sceCdStInit(0x50, 5, ((u32)g_stream_file.iopBuffer + 0xF) & ~0xF);
        if (!sceCdSearchFile(&g_stream_file.file, name)) {
            return 0;
        }
        g_stream_file.size = g_stream_file.file.size;
        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = 0;
        sceCdStStart(g_stream_file.file.lsn, &mode);
        return 1;
    }
    g_stream_file.fd = fioOpen(name, 0x8001);
    do {
        fioIoctl(g_stream_file.fd, 1, &status);
    } while (status == 1);
    if (g_stream_file.fd < 0) {
        return 0;
    }
    g_stream_file.size = fioLseek(g_stream_file.fd, 0, 2);
    if (g_stream_file.size < 0) {
        fioClose(g_stream_file.fd);
        return 0;
    }
    if (fioLseek(g_stream_file.fd, 0, 0) < 0) {
        fioClose(g_stream_file.fd);
        return 0;
    }
    g_stream_file.reading = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", stream_file_open);
#endif

/* Closes the stream source: the disc stream (and its IOP buffer) or the file. */
s32 stream_file_close(void) {
    if (g_stream_file.isCd != 0) {
        sceCdStStop();
        func_00289DA8(g_stream_file.iopBuffer);
    } else {
        fioClose(g_stream_file.fd);
    }
    return 1;
}

/* Reads `size` bytes from the stream source; a file read completes asynchronously and
 * returns 0 until it is done. */
#ifdef NON_MATCHING
s32 stream_file_read(void *buffer, s32 size) {
    u32 error;
    s32 status;

    if (g_stream_file.isCd != 0) {
        return sceCdStRead(size >> 11, buffer, 0, &error) << 11;
    }
    if (g_stream_file.reading == 0) {
        fioRead(g_stream_file.fd, buffer, size);
        g_stream_file.reading = 1;
    }
    fioIoctl(g_stream_file.fd, 1, &status);
    if (status == 0) {
        g_stream_file.reading = 0;
        return size;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", stream_file_read);
#endif

/* gfx_build_block_upload with 0x400-byte blocks (16 x 16 32-bit pixels packed one after another,
 * probably the IPU's decoded macroblocks: the movie player movie_play calls it). */
s32 gfx_build_macroblock_upload(void *buffer, u32 src, s32 x, s32 y, s32 width, s32 height) {
    return gfx_build_block_upload(buffer, src, 0x400, x, y, width, height);
}

/* Builds the DMA chain that uploads a width x height image to the GS at x, y (32-bit pixels,
 * buffer width 640) in 16 x 16 blocks, column by column, each block `stride` bytes after the
 * previous one in `src`; returns its size in bytes. */
#ifdef NON_MATCHING
s32 gfx_build_block_upload(void *buffer, u32 src, s32 stride, s32 x, s32 y, s32 width, s32 height) {
    u32 base = ((u32)buffer & 0x0FFFFFFF) | 0x20000000;
    Qword *p = (Qword *)base;
    s32 cols = width >> 4;
    s32 rows = height >> 4;
    s32 i;
    s32 j;

    gfx_write_dma_tag(p, 0, 0, 0, 1, 0, 3);
    gfx_write_gif_tag(p + 1, 0xE, 1, 0, 0, 0, 0, 2);
    gfx_write_bitbltbuf(p + 2, 0, 10, 0);
    gfx_write_trxreg(p + 3, 16, 16);
    p += 4;
    for (i = 0; i < cols; i++) {
        for (j = 0; j < rows; j++) {
            s32 last;

            if (j == rows - 1 && i == cols - 1) {
                last = 1;
            } else {
                last = 0;
            }

            gfx_write_dma_tag(p, 0, 0, 0, 1, 0, 4);
            gfx_write_gif_tag(p + 1, 0xE, 1, 0, 0, 0, 0, 2);
            gfx_write_trxpos(p + 2, 0, x + i * 16, y + j * 16);
            gfx_write_trxdir(p + 3, 0);
            gfx_write_gif_tag(p + 4, 0, 0, 2, 0, 0, last, 0x40);
            gfx_write_dma_tag(p + 5, 0, src & 0x0FFFFFFF, 0, 3, 0, 0x40);
            p += 6;
            src += stride;
        }
    }
    gfx_write_dma_tag(p, 0, 0, 0, 7, 0, 0);
    return (u32)(p + 1) - base;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D6B00", gfx_build_block_upload);
#endif

/* Packs a DMA chain tag into q: qwc in bits 0-15, pce at 26, id at 28, irq at 31, the
 * 16-byte-aligned address at 32 and spr at 63. */
void gfx_write_dma_tag(Qword *q, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc) {
    q->dmaTag = ((u64)spr << 63) | ((u64)(addr & ~0xF) << 32) | ((u64)irq << 31) | ((u64)id << 28) |
                ((u64)pce << 26) | (u64)qwc;
}

/* Packs a GIF tag into q: nloop and eop (bit 15) in the first word, pre (bit 46), prim (47),
 * flg (58) and nreg (60) in the second, and the register list in the upper 64 bits. */
void gfx_write_gif_tag(Qword *q, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop,
                   u32 nloop) {
    q->gifTag.lo0 = (eop << 15) | nloop;
    q->gifTag.lo1 = (pre << 14) | (prim << 15) | (flg << 26) | (nreg << 28);
    q->gifTag.regsLo = regs & 0xFFFFFFFF;
    q->gifTag.regsHi = regs >> 32;
}

/* BITBLTBUF (0x50) with the destination fields. */
void gfx_write_bitbltbuf(Qword *q, u32 dbp, u32 dbw, u32 dpsm) {
    u64 data = ((u64)dpsm << 56) | ((u64)dbw << 48) | ((u64)dbp << 32);

    q->reg.dataLo = data & 0xFFFFFFFF;
    q->reg.dataHi = data >> 32;
    q->reg.reg = 0x50;
    q->reg.pad = 0;
}

/* TRXPOS (0x51) with the destination fields. */
void gfx_write_trxpos(Qword *q, u32 dir, u32 dsax, u32 dsay) {
    u64 data = ((u64)dir << 59) | ((u64)dsay << 48) | ((u64)dsax << 32);

    q->reg.dataLo = data & 0xFFFFFFFF;
    q->reg.dataHi = data >> 32;
    q->reg.reg = 0x51;
    q->reg.pad = 0;
}

/* TRXREG (0x52). */
void gfx_write_trxreg(Qword *q, u32 rrw, u32 rrh) {
    u64 data = ((u64)rrh << 32) | (u64)rrw;

    q->reg.dataLo = data & 0xFFFFFFFF;
    q->reg.dataHi = data >> 32;
    q->reg.reg = 0x52;
    q->reg.pad = 0;
}

/* TRXDIR (0x53). */
void gfx_write_trxdir(Qword *q, u32 xdir) {
    q->reg.dataLo = (u64)xdir & 0xFFFFFFFF;
    q->reg.dataHi = (u64)xdir >> 32;
    q->reg.reg = 0x53;
    q->reg.pad = 0;
}

/* Starts DMA channel 2 (GIF) in chain mode on the tag list at `addr`. */
void gfx_dma_start_gif(u32 addr) {
    *(volatile u32 *)0x1000A030 = addr & 0x0FFFFFFF;
    *(volatile u32 *)0x1000A020 = 0;
    *(volatile u32 *)0x1000A000 = 0x105;
}
