/* Messages and text windows (docs/game-engine.md 3.17): the byte streams
 * that messages and command packets are written into, the message compiler and its control
 * codes, the battle manager's message table (64 message groups, 64 text windows), the windows'
 * layout and page waits, and the glyph sets that show the text as 2D-layer units. The object
 * slot helpers at the start resolve the script's object references. */
#include "common.h"
#include "game/options.h"
#include <string.h>
#include "game/layer2d.h"
#include "game/message.h"
#include "game/battle.h"
#include "game/script.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A model key as func_00311D40 copies it (the 2D layer is game/layer2d.h). */
typedef struct UnkLayerKey {
    /* 0x00 */ s32 value;
} UnkLayerKey;

/* The list of a glyph set's layer units (8 bytes, __ct__10UnkIntListFv constructs it, __dt__10UnkIntListFv
 * deletes it, func_00341CB0 appends a unit index). */
typedef struct UnkGlyphNode {
    /* 0x00 */ s32 index;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ struct UnkGlyphNode *next;
} UnkGlyphNode;

typedef struct UnkGlyphList {
    /* 0x00 */ UnkGlyphNode *head;
    /* 0x04 */ char pad04[4];
} UnkGlyphList;

extern "C" {
/* Declared here, not in game/message.h: other units view these with narrower arguments. */
u8 func_0030A050(void);
s32 func_0030A0A0(s32 arg);
void func_0030A170(s32 arg, u16 slot);
bool func_0030BE00(UnkMsgTable *table, s32 group, void *src, u32 size, UnkMsgInfo info);
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, s32 n, s32 *size);
/* The shared prototypes are in game/message.h; the callers view this one with a u16. */
void func_0030A2E0(UnkTextBuf *buf, s32 arg);
s32 func_0031D7E0(UnkLayer2D *layer, s32 index, s32 *key, u8 *data, u32 flags);
s32 func_0031D990(UnkLayer2D *layer, s32 index);

extern void *D_004FE0B8;

void *func_0014F420(u32 size);
void *func_0014F460(u32 size, s32 align);
void func_0014F610(void *p);
void func_0014F780(void *p);
s32 func_002B17D0(void *arg0, s32 arg1, s32 arg2);
s32 func_00318890(u16 flag);
void *func_00319640(void *owner, s32 arg1, u32 size, s32 align);

s32 func_00311C20(UnkGlyphSet *set, s32 key, UnkUnit *parent, UnkChannel *color);
void func_00311EB0(UnkUnit *unit, UnkGlyphSet *set, s32 x, s32 y, s32 arg4);

/* The pad state (D_00486810): held buttons at 0x100, newly pressed ones at 0x102. */
typedef struct UnkPadView {
    /* 0x000 */ char pad000[0x100];
    /* 0x100 */ u16 held;
    /* 0x102 */ u16 pressed;
} UnkPadView;

extern UnkPadView *D_00486810;
extern f32 D_0049339C;
extern char D_00486550[];

void func_002AB330(void *arg0, s32 arg1);
void func_002FFA10(void);
s32 func_002FF960(void);
void func_002FFAC0(void);
void func_00318810(u16 flag);

int rand(void);
void srand(unsigned int seed);
void *__nw__FUi(u32 size);
void __dl__FPv(void *p);
UnkGlyphList *__ct__10UnkIntListFv(UnkGlyphList *list);
void __dt__10UnkIntListFv(void *list, s32 flags);
void func_00341CB0(UnkGlyphList *list, s32 index);

}

/* Frees a block of func_0014F610's heap (four uses). */
static inline void Mem_free(void *p) {
    if (p != NULL) {
        func_0014F610(p);
    }
}

/* Writes `value` in decimal: digit glyphs are `base` + the digit (the font's 0 glyph), `flags`
 * holds the field width in its low byte; 0x200 writes the digits first and pads with 0xF0 after
 * them, otherwise the field is padded before the digits (0x100 pads with `base`, the 0 glyph).
 * The bodies of func_0030A380, func_0030A800 and func_0030AC60 (three repeats). */
static inline void UnkTextBuf_putNumber(UnkTextBuf *buf, s8 base, u64 value, u16 flags) {
    u8 digits[10] = {0};
    s32 n = 0;
    u8 width = flags;
    s32 i;

    if (value == 0) {
        digits[n++] = base;
    }
    while (value != 0) {
        digits[n++] = base + (s8)(value % 10);
        value /= 10;
    }
    if (flags & 0x200) {
        s32 count = 0;

        for (i = n - 1; i >= 0; i--) {
            buf->data[buf->writePos++] = digits[i];
            count++;
        }
        for (; count < width; count++) {
            buf->data[buf->writePos++] = 0xF0;
        }
    } else {
        if (flags & 0x100) {
            for (; n < width; n++) {
                digits[n] = base;
            }
        } else {
            for (; n < width; n++) {
                digits[n] = 0xF0;
            }
        }
        for (i = width - 1; i >= 0; i--) {
            buf->data[buf->writePos++] = digits[i];
        }
    }
}

/* The same with the 16-bit code `mark` written after the first digit (func_0030A570,
 * func_0030A9E0). */
static inline void UnkTextBuf_putMarkedNumber(UnkTextBuf *buf, s8 base, u64 value, u16 flags,
                                              u16 mark) {
    u8 digits[10] = {0};
    s32 n = 0;
    u8 width = flags;
    s32 i;

    if (value == 0) {
        digits[n++] = base;
    }
    while (value != 0) {
        digits[n++] = base + (s8)(value % 10);
        value /= 10;
    }
    if (flags & 0x200) {
        s32 count = 0;

        buf->data[buf->writePos++] = digits[n - 1];
        count++;
        buf->data[buf->writePos++] = mark;
        buf->data[buf->writePos++] = mark >> 8;
        for (i = n - 2; i >= 0; i--) {
            buf->data[buf->writePos++] = digits[i];
            count++;
        }
        for (; count < width; count++) {
            buf->data[buf->writePos++] = 0xF0;
        }
    } else {
        if (flags & 0x100) {
            for (; n < width; n++) {
                digits[n] = base;
            }
        } else {
            for (; n < width; n++) {
                digits[n] = 0xF0;
            }
        }
        i = width - 1;
        buf->data[buf->writePos++] = digits[i];
        buf->data[buf->writePos++] = mark;
        buf->data[buf->writePos++] = mark >> 8;
        for (i--; i >= 0; i--) {
            buf->data[buf->writePos++] = digits[i];
        }
    }
}

/* Returns the first empty object slot 0x30-0x3E of the battle manager, or 0xFF when all are
 * taken (a script opcode in game_2F8650 stores it in a variable through func_0030A170). */
#ifdef NON_MATCHING
u8 func_0030A050(void) {
    UnkBattleMgr *mgr = D_004FDFD0;
    s32 slot = -1;
    s32 i;

    for (i = 0x30; i < 0x3F; i++) {
        if (mgr->objs[i] == NULL) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return 0xFF;
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030A050);
#endif

/* Resolves an object-reference byte: below 0x30 it is the id itself, 0x30-0x3F give 0xFF, and
 * 0xF0-0xF7 return the id held in script variable 0-7. Anything else gives 0xFF. */
s32 func_0030A0A0(s32 arg) {
    s32 id = (u8)arg;

    if (id >= 0 && id < 0x30) {
        return arg;
    }
    if (id >= 0x30 && id < 0x40) {
        return 0xFF;
    }
    switch (id) {
    case 0xF0:
        return (u8)D_0048FD40.regs[0].w;
    case 0xF1:
        return (u8)D_0048FD40.regs[1].w;
    case 0xF2:
        return (u8)D_0048FD40.regs[2].w;
    case 0xF3:
        return (u8)D_0048FD40.regs[3].w;
    case 0xF4:
        return (u8)D_0048FD40.regs[4].w;
    case 0xF5:
        return (u8)D_0048FD40.regs[5].w;
    case 0xF6:
        return (u8)D_0048FD40.regs[6].w;
    case 0xF7:
        return (u8)D_0048FD40.regs[7].w;
    }
    return 0xFF;
}

/* Stores the object id `arg` (only 0x30-0x3F) in script variable `slot` (0xF0-0xF7). */
void func_0030A170(s32 arg, u16 slot) {
    s32 id = (u8)arg;

    if (id >= 0x30 && id < 0x40) {
        switch (slot) {
        case 0xF0:
            D_0048FD40.regs[0].w = id;
            break;
        case 0xF1:
            D_0048FD40.regs[1].w = id;
            break;
        case 0xF2:
            D_0048FD40.regs[2].w = id;
            break;
        case 0xF3:
            D_0048FD40.regs[3].w = id;
            break;
        case 0xF4:
            D_0048FD40.regs[4].w = id;
            break;
        case 0xF5:
            D_0048FD40.regs[5].w = id;
            break;
        case 0xF6:
            D_0048FD40.regs[6].w = id;
            break;
        case 0xF7:
            D_0048FD40.regs[7].w = id;
            break;
        }
    }
}

/* Constructs a byte stream (clears it) and returns it. */
UnkTextBuf *func_0030A220(UnkTextBuf *buf) {
    func_0030A2A0(buf);
    return buf;
}

/* Deleting destructor of a byte stream: frees it when `flags` > 0. Returns it. */
UnkTextBuf *func_0030A250(UnkTextBuf *buf, s32 flags) {
    if (buf != NULL) {
        if ((s16)flags > 0) {
            func_0014F780(buf);
        }
    }
    return buf;
}

/* Zeroes a byte stream's data and its read and write positions. */
void func_0030A2A0(UnkTextBuf *buf) {
    memset(buf->data, 0, sizeof(buf->data));
    buf->readPos = 0;
    buf->writePos = 0;
}

/* Appends 16 bits, low byte first, at the write position. */
void func_0030A2E0(UnkTextBuf *buf, s32 arg) {
    u16 value = arg;

    buf->data[buf->writePos++] = value;
    buf->data[buf->writePos++] = value >> 8;
}

/* Appends the low 32 bits of `value`, low byte first. */
void func_0030A320(UnkTextBuf *buf, u64 value) {
    buf->data[buf->writePos++] = value;
    buf->data[buf->writePos++] = value >> 8;
    buf->data[buf->writePos++] = value >> 16;
    buf->data[buf->writePos++] = value >> 24;
}

/* Appends `value` in decimal through UnkTextBuf_putNumber: digit glyphs are `base` + digit, the
 * width and padding come from `flags`. */
#ifdef NON_MATCHING
void func_0030A380(UnkTextBuf *buf, s8 base, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, base, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030A380);
#endif

/* Appends `value` in decimal with the 16-bit code `mark` after the first digit. */
#ifdef NON_MATCHING
void func_0030A570(UnkTextBuf *buf, s8 base, u64 value, u16 flags, u16 mark) {
    UnkTextBuf_putMarkedNumber(buf, base, value, flags, mark);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030A570);
#endif

/* Appends `value` in decimal with digit bytes 1-10 (digit + 1, so no digit is a 0 byte). */
#ifdef NON_MATCHING
void func_0030A800(UnkTextBuf *buf, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, 1, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030A800);
#endif

/* func_0030A570 with digit bytes 1-10. */
#ifdef NON_MATCHING
void func_0030A9E0(UnkTextBuf *buf, u64 value, u16 flags, u16 mark) {
    UnkTextBuf_putMarkedNumber(buf, 1, value, flags, mark);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030A9E0);
#endif

/* Appends `value` in decimal with digit glyphs from 0x3F (the meaning of that glyph range is not
 * known yet). */
#ifdef NON_MATCHING
void func_0030AC60(UnkTextBuf *buf, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, 0x3F, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030AC60);
#endif

/* A signed number variant of func_0030A380 (handbook 3.17); not worked out in detail. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030AE40);

/* Reads 16 bits, low byte first, at the read position and returns them. */
u16 func_0030B240(UnkTextBuf *buf) {
    u16 value = 0;
    u16 high;

    value += buf->data[buf->readPos++];
    high = buf->data[buf->readPos++] << 8;
    value += high;
    return value;
}

/* Appends a number with colour codes, hexadecimal digits through the tables D_00441750 and
 * D_00441770 (handbook 3.17); not worked out in detail. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030B290);

/* Compiles message bytes `src` (func_0030F7B0) and appends the compiled line without its end
 * code. */
#ifdef NON_MATCHING
void func_0030B790(UnkTextBuf *buf, u8 *src) {
    void *mem = func_0014F420(sizeof(UnkTextLine));
    UnkTextLine *line = (UnkTextLine *)mem;
    s32 n;

    if (mem != NULL) {
        line = func_0030F6E0((UnkTextLine *)mem);
    }
    n = func_0030F7B0(line, src) - 1;
    if (n > 0) {
        memcpy(&buf->data[buf->writePos], &line->data[line->start], (u32)n);
        buf->writePos += n;
    }
    func_0030F720(line, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030B790);
#endif

/* Compiles message `n` of message group `group` and appends it, end code included. */
#ifdef NON_MATCHING
void func_0030B830(UnkTextBuf *buf, s32 group, s32 n, s32 arg3) {
    void *mem = func_0014F420(sizeof(UnkTextLine));
    UnkTextLine *line = (UnkTextLine *)mem;
    s32 len;

    if (mem != NULL) {
        line = func_0030F6E0((UnkTextLine *)mem);
    }
    len = func_0030F7B0(line, func_0030BEF0(D_004FDFD0->msgs, group, n, NULL));
    memcpy(&buf->data[buf->writePos], &line->data[line->start], len);
    buf->writePos += len;
    func_0030F720(line, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030B830);
#endif

/* Appends a position code: 0x11 and two 16-bit coordinates. */
void func_0030B8F0(UnkTextBuf *buf, s32 xArg, s32 yArg) {
    s16 x = xArg;
    s16 y = yArg;

    buf->data[buf->writePos++] = 0x11;
    buf->data[buf->writePos++] = x;
    buf->data[buf->writePos++] = x >> 8;
    buf->data[buf->writePos++] = y;
    buf->data[buf->writePos++] = y >> 8;
}

/* Puts a style code (0x18, a mask of the fields set, their values). The 0x200 test is made
 * twice, so the value bit 0x80 is never set (the original probably meant 0x400 there). */
void func_0030B980(UnkTextBuf *buf, u16 style) {
    u8 mask = 0xFF;
    u8 bits = 0;

    buf->data[buf->writePos++] = 0x18;
    switch (style & 7) {
    case 1:
        mask ^= 3;
        break;
    case 2:
        mask ^= 3;
        bits |= 1;
        break;
    case 4:
        mask ^= 3;
        bits |= 2;
        break;
    }
    switch ((style >> 3) & 0xF) {
    case 1:
        mask ^= 0x1C;
        break;
    case 2:
        mask ^= 0x1C;
        bits |= 4;
        break;
    case 4:
        mask ^= 0x1C;
        bits |= 8;
        break;
    case 8:
        mask ^= 0x1C;
        bits |= 0xC;
        break;
    }
    if (style & 0x80) {
        mask ^= 0x40;
    } else if (style & 0x100) {
        mask ^= 0x40;
        bits |= 0x40;
    }
    if (style & 0x200) {
        mask ^= 0x80;
    } else if (style & 0x200) {
        mask ^= 0x80;
        bits |= 0x80;
    }
    buf->data[buf->writePos++] = mask;
    buf->data[buf->writePos++] = bits;
}

/* Appends the end code 0x1F. */
void func_0030BB00(UnkTextBuf *buf) {
    buf->data[buf->writePos++] = 0x1F;
}

/* Steps the read position over one message (compiled to find its end) and returns where the
 * message starts. */
u8 *func_0030BB20(UnkTextBuf *buf) {
    u8 *src = &buf->data[buf->readPos];
    void *mem = func_0014F420(sizeof(UnkTextLine));
    UnkTextLine *line = (UnkTextLine *)mem;
    u8 *p;
    u8 *start;

    if (mem != NULL) {
        line = func_0030F6E0((UnkTextLine *)mem);
    }
    func_0030F7B0(line, src);
    p = start = &line->data[line->start];
    while (*p != 0x1F) {
        p++;
    }
    buf->readPos += p - start + 1;
    func_0030F720(line, 1);
    return src;
}

/* Constructs the message table: no groups, no windows, the 0x88800-byte font bitmap buffer. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030BBE0);

/* Deleting destructor of the message table: frees every group, every window and the font buffer. */
UnkMsgTable *func_0030BC60(UnkMsgTable *table, s32 flags) {
    s32 i;

    if (table != NULL) {
        for (i = 0; i < 64; i++) {
            if (table->groups[i] != NULL) {
                Mem_free(table->groups[i]);
                table->groups[i] = NULL;
            }
        }
        for (i = 0; i < 64; i++) {
            func_0030BDC0(table, i);
        }
        Mem_free(table->font);
        if ((s16)flags > 0) {
            func_0014F780(table);
        }
    }
    return table;
}

/* Replaces text window `index` of the table with a new one built by func_0030C410; returns it. */
UnkTextWindow *func_0030BD40(UnkMsgTable *table, s32 index, s32 width, s32 height) {
    void *mem;
    UnkTextWindow *win;

    if (table->windows[index] != NULL) {
        func_0030C4F0(table->windows[index], 1);
        table->windows[index] = NULL;
    }
    mem = func_0014F420(sizeof(UnkTextWindow));
    win = (UnkTextWindow *)mem;
    if (mem != NULL) {
        win = func_0030C410((UnkTextWindow *)mem, width, height);
    }
    table->windows[index] = win;
    return table->windows[index];
}

/* Deletes text window `index` of the table, if any, and clears its slot. */
void func_0030BDC0(UnkMsgTable *table, s32 index) {
    if (table->windows[index] != NULL) {
        func_0030C4F0(table->windows[index], 1);
    }
    table->windows[index] = NULL;
}

/* Copies message group `group` (`size` bytes from `src`) into pool memory, freeing the old one,
 * and keeps `info` with it. Returns whether the memory was got. */
bool func_0030BE00(UnkMsgTable *table, s32 group, void *src, u32 size, UnkMsgInfo info) {
    func_0030BEA0(table, group);
    table->groups[group] = (u8 *)func_00319640(D_004FE0B8, -2, size, 16);
    table->infos[group].value = info.value;
    memcpy(table->groups[group], src, size);
    return !(table->groups[group] == NULL);
}

/* Frees message group `group`, if loaded, and clears its slot. */
void func_0030BEA0(UnkMsgTable *table, s32 group) {
    u8 **slot = &table->groups[group];

    if (*slot != NULL) {
        Mem_free(*slot);
        *slot = NULL;
    }
}

/* Returns message `n` of a group through the group's offset table (each offset counted from its
 * own entry; 32-bit in group 15, 16-bit in the others) and puts the distance to message `n + 1`
 * in `size`. It reads the battle manager's table, not `table`. */
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, s32 n, s32 *size) {
    u8 *data = D_004FDFD0->msgs->groups[(u8)group];

    if ((u8)group == 15) {
        u32 *offsets = (u32 *)data;

        if (size != NULL) {
            *size = (s32)((u8 *)&offsets[(u16)(n + 1)] + offsets[(u16)(n + 1)]);
            *size -= (s32)((u8 *)&offsets[(u16)n] + offsets[(u16)n]);
        }
        return (u8 *)&offsets[(u16)n] + offsets[(u16)n];
    } else {
        u16 *offsets = (u16 *)data;

        if (size != NULL) {
            *size = (s32)((u8 *)&offsets[(u16)(n + 1)] + offsets[(u16)(n + 1)]);
            *size -= (s32)((u8 *)&offsets[(u16)n] + offsets[(u16)n]);
        }
        return (u8 *)&offsets[(u16)n] + offsets[(u16)n];
    }
}

/* Fills the message table's two glyph size tables for a window: widths from D_00416420 (first
 * table) or D_00416540 (second) times scaleX >> 8, second bytes from D_00416660 times scaleY >> 8.
 * Which glyph codes each base entry covers is not worked out. Called by func_0030F040. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030BFD0);

/* Runs func_0030CC60 (the per-frame window step) on every window of the table. */
void func_0030C3B0(UnkMsgTable *table) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (table->windows[i] != NULL) {
            func_0030CC60(table->windows[i]);
        }
    }
}

/* Constructs a text window: the two lines, the byte stream and a glyph set built for its size. */
#ifdef NON_MATCHING
UnkTextWindow *func_0030C410(UnkTextWindow *win, s32 width, s32 height) {
    UnkGlyphSet *glyphs;

    func_0030F6E0(&win->line);
    func_0030F6E0(&win->line2);
    func_0030A220(&win->buf);
    memset(win, 0, sizeof(UnkTextWindow));
    win->x = 0;
    win->y = 0;
    win->scaleX = 0x100;
    win->scaleY = 0x100;
    win->glyphScale = 1.0f;
    win->width = width;
    win->height = height;
    win->speed = 1.0f;
    win->flags |= 2;
    glyphs = (UnkGlyphSet *)func_0014F420(sizeof(UnkGlyphSet));
    if (glyphs != NULL) {
        glyphs = func_00310DB0(glyphs, width, height);
    }
    win->glyphs = glyphs;
    return win;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030C410);
#endif

/* Deleting destructor of a text window: deletes its glyph set, stream and lines, frees it when
 * `flags` > 0. Returns it. */
UnkTextWindow *func_0030C4F0(UnkTextWindow *win, s32 flags) {
    if (win != NULL) {
        if (win->glyphs != NULL) {
            func_00311340(win->glyphs, 1);
        }
        func_0030A250(&win->buf, -1);
        func_0030F720(&win->line2, -1);
        func_0030F720(&win->line, -1);
        if ((s16)flags > 0) {
            func_0014F780(win);
        }
    }
    return win;
}

/* Resets a text window: drawing position, the two lines and the glyphs. */
void func_0030C580(UnkTextWindow *win) {
    win->textX = 0;
    win->textY = 0;
    win->glyphScale = 1.0f;
    win->lineScale = 1.0f;
    win->unk1A44 = 0;
    func_0030F770(&win->line);
    func_0030F770(&win->line2);
    func_00311D40(win->glyphs);
}

/* Shows `text` in a window: resets it and compiles the text into the first line (NULL keeps the
 * current one), lays it out into the second line (func_0030FB00, func_0030C750) and sets the
 * drawing start, centred vertically with window flag 8. */
#ifdef NON_MATCHING
void func_0030C5D0(UnkTextWindow *win, u8 *text) {
    UnkMsgTable *msgs;
    s32 i;

    if (text != NULL) {
        win->textX = 0;
        win->textY = 0;
        win->glyphScale = 1.0f;
        win->lineScale = 1.0f;
        win->unk1A44 = 0;
        func_0030F770(&win->line);
        func_0030F770(&win->line2);
        func_00311D40(win->glyphs);
        func_0030F7B0(&win->line, text);
    } else {
        func_0030F770(&win->line2);
    }
    win->buf.savedPos = win->buf.readPos;
    msgs = D_004FDFD0->msgs;
    i = 0;
    while (msgs->windows[i] != win) {
        i++;
    }
    func_0030FB00(&win->line2, i, &win->line.data[win->line.start], NULL);
    win->buf.readPos = win->buf.savedPos;
    func_0030C750(win);
    win->lineScale = 1.0f;
    win->textX = win->x;
    win->textY = win->y;
    if (win->flags & 8) {
        win->textY = func_0030F600(win);
    }
    win->bit0 = 0;
    win->timer = 0.0f;
    win->b54_1 = 0;
    win->timerMax = 60.0f + (f32)(win->glyphs->used << 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030C5D0);
#endif

/* Returns whether the byte at `p` is the end code 0x1F. */
s32 func_0030C740(u8 *p) {
    return *p == 0x1F;
}

/* Draws the laid-out line into the window's glyph set: one func_003113E0 call per glyph code, with
 * its width from the table's glyphSizes and the colour and style that codes 0x18 set. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030C750);

/* The per-frame step of a text window (func_0030C3B0 runs it on every window); not worked out yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030CC60);

/* Returns whether the window's laid-out line is at a page end (0x1F) or line end (0x1E). */
s32 func_0030E880(UnkTextWindow *win) {
    s32 c = win->line2.data[win->line2.start];

    if (c == 0x1F || c == 0x1E) {
        return 1;
    }
    return 0;
}

/* Waits at the end of a page: returns 1 once the page is over and the player moves on (button
 * 0x800 held or 0x4000 pressed after a short time, or a skip option), resetting the window when
 * `reset`; otherwise advances the window's timer and returns 0. Handbook 3.17. */
s32 func_0030E8B0(UnkTextWindow *win, s32 reset) {
    s32 i = 0;
    UnkBattleMgr *mgr = D_004FDFD0;
    UnkMsgTable *msgs = mgr->msgs;
    UnkBattleObj *owner;

    while (msgs->windows[i] != win) {
        i++;
    }
    owner = (UnkBattleObj *)mgr->objs[(u8)i];
    if ((win->flags & 0x400000) || win->line2.data[win->line2.start] == 0x1F) {
        func_002AB330(D_00486550, 0x12);
        func_00318810(0x4B4);
        if ((win->flags & 0x400000) || D_00493370.skipText || D_00493370.unk1_4 ||
            ((D_00486810->held & 0x800) && win->timer >= 30.0f) ||
            ((D_00486810->pressed & 0x4000) && win->timer >= D_0049339C)) {
            win->bit0 = 0;
            if (reset) {
                win->textX = 0;
                win->textY = 0;
                win->glyphScale = 1.0f;
                win->lineScale = 1.0f;
                win->unk1A44 = 0;
                func_0030F770(&win->line);
                func_0030F770(&win->line2);
                func_00311D40(win->glyphs);
            }
            if (func_0030EB60(win) && func_0030EB80(win)) {
                win->bit7 = 0;
                owner->flags |= 4;
            }
            func_002FFA10();
            if (func_002FF960()) {
                func_002FFAC0();
            }
            return 1;
        }
        if (win->timer < win->timerMax || win->timer < 30.0f) {
            win->timer += D_0049339C;
        }
        if (func_0030EB60(win) && !func_0030EB80(win)) {
            win->bit7 = 1;
            owner->flags |= 4;
        }
    }
    return 0;
}

/* Returns state bit 6 of the window (with bit 7, func_0030E8B0 marks the owner object). */
s32 func_0030EB60(UnkTextWindow *win) {
    return win->bit6 != 0;
}

/* Returns state bit 7 of the window. */
s32 func_0030EB80(UnkTextWindow *win) {
    return win->bit7 != 0;
}

/* Measures one line of text from `p` and returns its width; `end` gets the code that ended it. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030EBA0);

/* Returns the width of the widest line of a text, up to code 0, 0x1E or 0x1F. */
s32 func_0030EFB0(UnkTextWindow *win, u8 *p) {
    s32 max = 0;
    u8 *cur = p - 1;
    s32 width;

    do {
        width = func_0030EBA0(win, cur + 1, &cur);
        if (max < width) {
            max = width;
        }
    } while (*cur != 0 && *cur != 0x1E && *cur != 0x1F);
    return max;
}

/* Returns the height of a laid-out text: the line-break glyph's height (code 0x1D) times each line's
 * largest glyph scale, summed up to the end code; the window's stream position, scales and mode
 * are put back at the end. func_0030F600 centres the text with it. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030F040);

/* The length of a compiled line up to its end code, counting the end. The window's stream
 * position, scale and mode bits are saved first and put back at the end (nothing changes them
 * in between). Code 0x16, which compiled lines no longer hold, is not stepped over. */
#ifdef NON_MATCHING
s32 func_0030F440(UnkTextWindow *win, u8 *p) {
    f32 scale = win->glyphScale;
    s32 len = 0;
    u8 mode;

    win->buf.savedPos = win->buf.readPos;
    mode = win->mode;
    while (1) {
        u8 c = *p;

        if (c == 0) {
            return 0;
        }
        if (c < 0x10) {
            p += 2;
            len += 2;
            continue;
        }
        if (c >= 0x20) {
            p++;
            len++;
            continue;
        }
        switch (c) {
        case 0x10:
            p += 3;
            len += 3;
            break;
        case 0x13:
            p += 5;
            len += 5;
            break;
        case 0x14:
        case 0x17:
            p += 14;
            len += 14;
            break;
        case 0x18:
            p += 4;
            len += 4;
            break;
        case 0x1A:
            p++;
            len++;
            break;
        case 0x1C:
            p++;
            len++;
            break;
        case 0x1B:
            p++;
            len++;
            break;
        case 0x16:
            while ((p[0] | (p[1] << 8)) == 0xFFFF) {
                p++;
                len++;
            }
            break;
        case 0x1D:
        case 0x1E:
        case 0x1F:
            win->buf.readPos = win->buf.savedPos;
            win->glyphScale = scale;
            win->mode = mode;
            return len + 1;
        default:
            p++;
            len++;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030F440);
#endif

/* Returns the x that centres the window's text: ((width - extent) >> 1 << 8) / scaleX. */
#ifdef NON_MATCHING
s32 func_0030F5A0(UnkTextWindow *win) {
    s32 x = win->width;

    x -= func_0030EBA0(win, &win->line2.data[win->line2.start], NULL);
    return ((x >> 1) << 8) / win->scaleX;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030F5A0);
#endif

/* Returns the y that centres the window's text (the same on the height). */
#ifdef NON_MATCHING
s32 func_0030F600(UnkTextWindow *win) {
    s32 y = win->height;

    y -= func_0030F040(win, &win->line2.data[win->line2.start]);
    return ((y >> 1) << 8) / win->scaleY;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030F600);
#endif

/* Resizes a window: a new glyph set twice as wide, then the text laid out again.
 * Stores the new width and height first. */
void func_0030F660(UnkTextWindow *win, s32 width, s32 height) {
    void *mem;
    UnkGlyphSet *glyphs;

    if (win->glyphs != NULL) {
        func_00311340(win->glyphs, 1);
    }
    win->width = width;
    win->height = height;
    mem = func_0014F420(sizeof(UnkGlyphSet));
    glyphs = (UnkGlyphSet *)mem;
    if (mem != NULL) {
        glyphs = func_00310DB0((UnkGlyphSet *)mem, width * 2, height);
    }
    win->glyphs = glyphs;
    func_0030C5D0(win, NULL);
}

/* Constructs a text line (cleared) and returns it. */
UnkTextLine *func_0030F6E0(UnkTextLine *line) {
    memset(line, 0, sizeof(line->data));
    line->end = 0;
    line->start = 0;
    return line;
}

/* Deleting destructor of a text line: frees it when `flags` > 0. Returns it. */
UnkTextLine *func_0030F720(UnkTextLine *line, s32 flags) {
    if (line != NULL) {
        if ((s16)flags > 0) {
            func_0014F780(line);
        }
    }
    return line;
}

/* Clears a text line: data, start and end. */
void func_0030F770(UnkTextLine *line) {
    memset(line, 0, sizeof(line->data));
    line->end = 0;
    line->start = 0;
}

/* Compiles message bytes `src` into `line` (control codes resolved, the 0x16 random choice made,
 * the 0x17 flag test taken) and returns the compiled length; -1 when `src` ends with 0. */
#ifdef NON_MATCHING
s32 func_0030F7B0(UnkTextLine *line, u8 *src) {
    u8 *dst = &line->data[line->end];
    s32 len = 0;
    s32 count;
    s32 skip;
    u16 value;
    u16 flag;
    u8 show;
    u8 hide;
    u8 c;

    while (1) {
        c = *src++;
        if (c == 0) {
            *dst = 0x1F;
            return -1;
        }
        if (c < 0xC) {
            dst[0] = c;
            dst[1] = *src++;
            len += 2;
            dst += 2;
            continue;
        }
        if (c >= 0x20) {
            *dst++ = c;
            len++;
            continue;
        }
        switch (c) {
        case 0x1F:
            *dst = c;
            return len + 1;
        case 0x10:
        case 0x18:
            dst[0] = c;
            dst[1] = src[0];
            dst[2] = src[1];
            len += 2;
            src += 2;
            dst += 3;
            break;
        case 0x17:
            value = src[0] | (src[1] << 8);
            flag = value & 0x8000;
            show = !flag;
            if (show) {
                show = !func_00318890(value & 0x7FFF);
            }
            hide = flag != 0;
            if (hide) {
                hide = func_00318890(value & 0x7FFF) != 0;
            }
            if (hide | show) {
                src += (u16)(src[2] | (src[3] << 8)) + 2;
            } else {
                src += (u16)(src[4] | (src[5] << 8)) + 4;
            }
            break;
        case 0x16:
            srand((u32)src);
            count = 0;
            while ((src[count * 2] | (src[count * 2 + 1] << 8)) != 0xFFFF) {
                count++;
            }
            src += (rand() % count) * 2;
            src += src[0] | (src[1] << 8);
            break;
        case 0x15:
            skip = *src++;
            switch (skip & 0xF) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
            default:
                src += skip >> 4;
                break;
            }
            break;
        case 0x14:
            dst[0] = c;
            dst[1] = *src++;
            len += 2;
            dst += 2;
            break;
        case 0x13:
            *dst++ = c;
            len++;
            break;
        case 0x11:
            dst[0] = c;
            dst[1] = src[0];
            dst[2] = src[1];
            dst[3] = src[2];
            dst[4] = src[3];
            len += 5;
            src += 4;
            dst += 5;
            break;
        default:
            *dst++ = c;
            len++;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030F7B0);
#endif

/* Lays a compiled line out into the form a window shows (its second line), with longer codes;
 * `arg1` is the window's index in the message table. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030FB00);

/* Constructs a glyph set for a width and height: a q_ image of 0x16C-byte glyph records in pool
 * memory. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_00310DB0);

/* Deleting destructor of a glyph set. Returns it. */
UnkGlyphSet *func_00311340(UnkGlyphSet *set, s32 flags) {
    if (set != NULL) {
        func_00311D40(set);
        if (set->list != NULL) {
            __dt__10UnkIntListFv(set->list, 1);
            set->list = NULL;
        }
        if (set->unk04 != NULL) {
            __dt__10UnkIntListFv(set->unk04, 1);
            set->unk04 = NULL;
        }
        Mem_free(set->image);
        if ((s16)flags > 0) {
            func_0014F780(set);
        }
    }
    return set;
}

/* Adds a glyph to the set while it has room (used below count): unpacks glyph (page << 8 | code)
 * of the font buffer, 24 x 26 pixels at 2 bits each, with colour row `arg3`, centred for its width. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_003113E0);

/* Makes a 2D-layer unit for glyph `key` under `parent` in the last free slot and adds its index
 * to the set's list. Returns the unit index. */
s32 func_00311C20(UnkGlyphSet *set, s32 key, UnkUnit *parent, UnkChannel *color) {
    s32 index;
    s32 *k;

    k = (s32 *)__nw__FUi(4);
    if (k != NULL) {
        *k = key | 0xC0000;
    }
    index = func_0031EAB0(D_004FE0D0);
    func_0031D7E0(D_004FE0D0, index, k, set->image, 0x20000002);
    func_00341CB0(set->list, index);
    __dl__FPv(k);
    D_004FE0D0->units[index]->parent = parent;
    D_004FE0D0->units[index]->channels[0].parent = color;
    D_004FE0D0->units[index]->channels[1].parent = color;
    D_004FE0D0->units[index]->channels[2].parent = color;
    D_004FE0D0->units[index]->channels[3].parent = color;
    return index;
}

/* Clears the set's glyph records and frees its layer units. */
#ifdef NON_MATCHING
void func_00311D40(UnkGlyphSet *set) {
    UnkGlyphNode *node;

    memset(set->image + set->headerSize, 0, set->count * 0x16C);
    set->unk14 = 0;
    set->used = 0;
    if (set->list != NULL) {
        UnkGlyphList *list;

        for (node = set->list->head; node != NULL; node = node->next) {
            UnkLayer2D *layer = D_004FE0D0;
            UnkUnit *unit = layer->units[node->index];
            UnkLayerKey none;
            UnkLayerKey key;

            none.value = -1;
            key = none;
            layer->models[unit->model]->key = key.value;
            func_0031D990(D_004FE0D0, node->index);
        }
        __dt__10UnkIntListFv(set->list, 1);
        list = (UnkGlyphList *)func_0014F420(sizeof(UnkGlyphList));
        if (list != NULL) {
            list = __ct__10UnkIntListFv(list);
        }
        set->list = list;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_00311D40);
#endif

/* Shows or hides every layer unit of the set. */
void func_00311E40(UnkGlyphSet *set, u8 on) {
    UnkGlyphNode *node;

    if (set->list != NULL) {
        for (node = set->list->head; node != NULL; node = node->next) {
            func_0031D490(D_004FE0D0->units[node->index], on);
        }
    }
}

#ifdef NON_MATCHING
extern "C" {
void func_002B04E0(void *anim, s32 arg1, s32 arg2, f32 target);
void func_002B0540(void *anim, s32 arg1, s32 arg2, f32 target);
void func_002B13A0(void *anim, s32 arg1);
s32 func_002B75F0(s32 range);
}
/* Sets the unit's glyph grid animation: x from x + 12 less a tenth of the set's width over
 * columns steps, y the same with rows; with arg4 set, steps func_002B13A0 a random count. */
void func_00311EB0(UnkUnit *unit, UnkGlyphSet *set, s32 x, s32 y, s32 arg4) {
    u16 steps;
    f32 pos;

    steps = (f32)set->columns;
    pos = set->width / 10.0f;
    pos = x + 12 - pos;
    func_002B04E0(unit, 0, 0, pos);
    pos += 2.0f * set->width / 10.0f;
    func_002B04E0(unit, steps, 0x1005, pos);
    steps = (f32)set->rows;
    pos = set->height / 10.0f;
    pos = y + 13 - pos;
    func_002B0540(unit, 0, 0, pos);
    pos += 2.0f * set->height / 10.0f;
    func_002B0540(unit, steps, 0x1005, pos);
    if (arg4) {
        u16 count = func_002B75F0(steps);
        s32 i;

        for (i = 0; i < count; i++) {
            func_002B13A0(unit, count);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_00311EB0);
#endif

/* Places every glyph unit of the window's set at the unit's x - 12, y - 13 (func_00311EB0). */
void func_003120B0(UnkTextWindow *win) {
    UnkGlyphSet *set = win->glyphs;
    UnkGlyphNode *node;

    for (node = set->list->head; node != NULL; node = node->next) {
        UnkUnit *unit = D_004FE0D0->units[node->index];

        func_00311EB0(unit, set, (s32)unit->pos.x - 12, (s32)unit->pos.y - 13, 1);
    }
}
