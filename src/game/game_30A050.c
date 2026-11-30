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
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"
#include "game/clock.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A model key as msg_glyphs_clear copies it (the 2D layer is game/layer2d.h). */
typedef struct UnkLayerKey {
    /* 0x00 */ s32 value;
} UnkLayerKey;

/* The list of a glyph set's layer units (8 bytes, __ct__7IntListFv constructs it, __dt__7IntListFv
 * deletes it, intlist_append appends a unit index). */
typedef struct GlyphUnitNode {
    /* 0x00 */ s32 index;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ struct GlyphUnitNode *next;
} GlyphUnitNode;

typedef struct GlyphUnitList {
    /* 0x00 */ GlyphUnitNode *head;
    /* 0x04 */ char pad04[4];
} GlyphUnitList;

extern "C" {
/* Declared here, not in game/message.h: other units view these with narrower arguments. */
u8 battle_find_free_obj(void);
s32 script_resolve_ref(s32 arg);
void script_set_ref(s32 arg, u16 slot);
bool msg_group_load(MsgTable *table, s32 group, void *src, u32 size, MsgGroupInfo info);
u8 *msg_get(MsgTable *table, s32 group, s32 n, s32 *size);
/* The shared prototypes are in game/message.h; the callers view this one with a u16. */
void msg_buf_put_u16(MsgBuf *buf, s32 arg);
s32 layer2d_unit_create(Layer2D *layer, s32 index, s32 *key, u8 *data, u32 flags);
s32 layer2d_unit_free(Layer2D *layer, s32 index);

extern void *g_pool_set;

void *operator_new(u32 size);
void *func_0014F460(u32 size, s32 align);
void func_0014F780(void *p);
s32 file_load_start(void *arg0, s32 arg1, s32 arg2);
void *mem_alloc_zeroed(void *owner, s32 arg1, u32 size, s32 align);

s32 msg_glyphs_add_unit(GlyphSet *set, s32 key, Layer2DUnit *parent, ColorChannel *color);
void msg_glyph_place(Layer2DUnit *unit, GlyphSet *set, s32 x, s32 y, s32 arg4);

/* The pad state (g_pad): held buttons at 0x100, newly pressed ones at 0x102. */
typedef struct UnkPadView {
    /* 0x000 */ char pad000[0x100];
    /* 0x100 */ u16 held;
    /* 0x102 */ u16 pressed;
} UnkPadView;

extern UnkPadView *g_pad;
extern char g_pads[];

void pad_select(void *arg0, s32 arg1);
void snd_voice_cancel_queued(void);
s32 snd_voice_is_playing(void);
s32 snd_voice_stop(void);

int rand(void);
void srand(unsigned int seed);
void *__nw__FUi(u32 size);
void __dl__FPv(void *p);
GlyphUnitList *__ct__7IntListFv(GlyphUnitList *list);
IntList *__dt__7IntListFv(void *list, s32 flags);
s32 intlist_append(GlyphUnitList *list, s32 index);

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
 * The bodies of msg_buf_put_number, msg_buf_put_digits and func_0030AC60 (three repeats). */
static inline void UnkTextBuf_putNumber(MsgBuf *buf, s8 base, u64 value, u16 flags) {
    u8 digits[10] = {0};
    s32 n = 0;
    u8 width = flags;
    s32 i;

    if (value == 0) {
        digits[n++] = base;
    } else {
        while (value != 0) {
            s8 digit = value % 10;

            digits[n++] = base + digit;
            value /= 10;
        }
    }
    if (flags & 0x200) {
        s32 count = 0;

        for (n--; n >= 0; n--) {
            buf->data[buf->writePos++] = digits[n];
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

/* The same with the 16-bit code `mark` written after the first digit (msg_buf_put_number_marked,
 * msg_buf_put_digits_marked). */
static inline void UnkTextBuf_putMarkedNumber(MsgBuf *buf, s8 base, u64 value, u16 flags,
                                              u16 mark) {
    u8 digits[10] = {0};
    s32 n = 0;
    u8 width = flags;
    s32 i;

    if (value == 0) {
        digits[n++] = base;
    } else {
        while (value != 0) {
            s8 digit = value % 10;

            digits[n++] = base + digit;
            value /= 10;
        }
    }
    if (flags & 0x200) {
        s32 count = 0;

        buf->data[buf->writePos++] = digits[n - 1];
        count++;
        buf->data[buf->writePos++] = mark;
        buf->data[buf->writePos++] = mark >> 8;
        for (n -= 2; n >= 0; n--) {
            buf->data[buf->writePos++] = digits[n];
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
 * taken (a script opcode in game_2F8650 stores it in a variable through script_set_ref). */
#ifdef NON_MATCHING
u8 battle_find_free_obj(void) {
    BattleMgr *mgr = g_battle_mgr;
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
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", battle_find_free_obj);
#endif

/* Resolves an object-reference byte: below 0x30 it is the id itself, 0x30-0x3F give 0xFF, and
 * 0xF0-0xF7 return the id held in script variable 0-7. Anything else gives 0xFF. */
s32 script_resolve_ref(s32 arg) {
    s32 id = (u8)arg;

    if (id >= 0 && id < 0x30) {
        return arg;
    }
    if (id >= 0x30 && id < 0x40) {
        return 0xFF;
    }
    switch (id) {
    case 0xF0:
        return (u8)g_script_data.regs[0].w;
    case 0xF1:
        return (u8)g_script_data.regs[1].w;
    case 0xF2:
        return (u8)g_script_data.regs[2].w;
    case 0xF3:
        return (u8)g_script_data.regs[3].w;
    case 0xF4:
        return (u8)g_script_data.regs[4].w;
    case 0xF5:
        return (u8)g_script_data.regs[5].w;
    case 0xF6:
        return (u8)g_script_data.regs[6].w;
    case 0xF7:
        return (u8)g_script_data.regs[7].w;
    }
    return 0xFF;
}

/* Stores the object id `arg` (only 0x30-0x3F) in script variable `slot` (0xF0-0xF7). */
void script_set_ref(s32 arg, u16 slot) {
    s32 id = (u8)arg;

    if (id >= 0x30 && id < 0x40) {
        switch (slot) {
        case 0xF0:
            g_script_data.regs[0].w = id;
            break;
        case 0xF1:
            g_script_data.regs[1].w = id;
            break;
        case 0xF2:
            g_script_data.regs[2].w = id;
            break;
        case 0xF3:
            g_script_data.regs[3].w = id;
            break;
        case 0xF4:
            g_script_data.regs[4].w = id;
            break;
        case 0xF5:
            g_script_data.regs[5].w = id;
            break;
        case 0xF6:
            g_script_data.regs[6].w = id;
            break;
        case 0xF7:
            g_script_data.regs[7].w = id;
            break;
        }
    }
}

/* Constructs a byte stream (clears it) and returns it. */
MsgBuf *msg_buf_init(MsgBuf *buf) {
    msg_buf_clear(buf);
    return buf;
}

/* Deleting destructor of a byte stream: frees it when `flags` > 0. Returns it. */
MsgBuf *msg_buf_delete(MsgBuf *buf, s32 flags) {
    if (buf != NULL) {
        if ((s16)flags > 0) {
            func_0014F780(buf);
        }
    }
    return buf;
}

/* Zeroes a byte stream's data and its read and write positions. */
void msg_buf_clear(MsgBuf *buf) {
    memset(buf->data, 0, sizeof(buf->data));
    buf->readPos = 0;
    buf->writePos = 0;
}

/* Appends 16 bits, low byte first, at the write position. */
void msg_buf_put_u16(MsgBuf *buf, s32 arg) {
    u16 value = arg;

    buf->data[buf->writePos++] = value;
    buf->data[buf->writePos++] = value >> 8;
}

/* Appends the low 32 bits of `value`, low byte first. */
void msg_buf_put_u32(MsgBuf *buf, u64 value) {
    buf->data[buf->writePos++] = value;
    buf->data[buf->writePos++] = value >> 8;
    buf->data[buf->writePos++] = value >> 16;
    buf->data[buf->writePos++] = value >> 24;
}

/* Appends `value` in decimal through UnkTextBuf_putNumber: digit glyphs are `base` + digit, the
 * width and padding come from `flags`. */
#ifdef NON_MATCHING
void msg_buf_put_number(MsgBuf *buf, s8 base, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, base, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_buf_put_number);
#endif

/* Appends `value` in decimal with the 16-bit code `mark` after the first digit. */
#ifdef NON_MATCHING
void msg_buf_put_number_marked(MsgBuf *buf, s8 base, u64 value, u16 flags, u16 mark) {
    UnkTextBuf_putMarkedNumber(buf, base, value, flags, mark);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_buf_put_number_marked);
#endif

/* Appends `value` in decimal with digit bytes 1-10 (digit + 1, so no digit is a 0 byte). */
#ifdef NON_MATCHING
void msg_buf_put_digits(MsgBuf *buf, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, 1, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_buf_put_digits);
#endif

/* msg_buf_put_number_marked with digit bytes 1-10. */
#ifdef NON_MATCHING
void msg_buf_put_digits_marked(MsgBuf *buf, u64 value, u16 flags, u16 mark) {
    UnkTextBuf_putMarkedNumber(buf, 1, value, flags, mark);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_buf_put_digits_marked);
#endif

/* Appends `value` in decimal with digit glyphs from 0x3F (the meaning of that glyph range is not
 * known yet). */
#ifdef NON_MATCHING
void func_0030AC60(MsgBuf *buf, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, 0x3F, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", func_0030AC60);
#endif

/* (buf, value, flags, mark): appends `value` in decimal with the digit glyphs 0x80-0x89, or a row
 * of nines when it does not fit the field. The width is the low byte of `flags`; when `value` is
 * not inside -10^width to 10^width the field is all 0x89 (0x9B with flag 0x800), after a sign
 * glyph when flag 0x2000 is set (always the rise glyph 0x7F: the sign tested is that of the limit
 * 10^width, not of `value`). Otherwise the digits follow the rules of msg_buf_put_number
 * (0x200 left-aligns and pads with 0xF0 after them, else the field is padded before them with
 * 0x80 under 0x100 or 0xF0), with 0x7F, the glyph before a rise (script_op_cell_bonus_stat_diffs),
 * in front under 0x2000. When `mark` is not negative its byte follows every glyph (0xFF after the
 * sign glyph). The card and item list windows and script_op_points_panel call it with mark -1. */
#ifdef NON_MATCHING
void msg_buf_put_number_capped(MsgBuf *buf, s64 value, u16 flags, s32 mark) {
    u8 digits[10] = {0};
    s32 mode = flags;
    s32 n = 0;
    u8 width = flags;
    s32 limit = 1;
    s32 i;

    for (i = 0; i < width; i++) {
        limit *= 10;
    }
    if (value <= -limit || value >= limit) {
        /* The sign glyph is chosen by the sign of the limit, not of the value, so it is always
         * the rise glyph 0x7F. */
        if (mode & 0x2000) {
            if (limit < 0) {
                buf->data[buf->writePos++] = 0x9B;
                if (mark >= 0) {
                    buf->data[buf->writePos++] = 0xFF;
                }
            }
            if (limit > 0) {
                buf->data[buf->writePos++] = 0x7F;
                if (mark >= 0) {
                    buf->data[buf->writePos++] = 0xFF;
                }
            }
        }
        for (i = 0; i < width; i++) {
            if (flags & 0x800) {
                buf->data[buf->writePos++] = 0x9B;
                if (mark >= 0) {
                    buf->data[buf->writePos++] = 0xFF;
                }
            } else {
                buf->data[buf->writePos++] = 0x89;
                if (mark >= 0) {
                    buf->data[buf->writePos++] = mark;
                }
            }
        }
        return;
    }
    if (value == 0) {
        digits[n++] = 0x80;
    } else {
        while (value != 0) {
            s8 digit = (u64)value % 10;

            digits[n++] = 0x80 + digit;
            value = (u64)value / 10;
        }
    }
    if (mode & 0x200) {
        s32 count = 0;

        for (n--; n >= 0; n--) {
            buf->data[buf->writePos++] = digits[n];
            if (mark >= 0) {
                buf->data[buf->writePos++] = mark;
            }
            count++;
        }
        for (; count < width; count++) {
            buf->data[buf->writePos++] = 0xF0;
            if (mark >= 0) {
                buf->data[buf->writePos++] = mark;
            }
        }
        return;
    }
    if (mode & 0x2000) {
        digits[n++] = 0x7F;
    }
    if (mode & 0x100) {
        for (; n < width; n++) {
            digits[n] = 0x80;
        }
    } else {
        for (; n < width; n++) {
            digits[n] = 0xF0;
        }
    }
    for (i = width - 1; i >= 0; i--) {
        u8 glyph = digits[i];

        buf->data[buf->writePos++] = glyph;
        if (mark >= 0 && glyph != 0x7F) {
            buf->data[buf->writePos++] = mark;
        }
        if (mark >= 0 && glyph == 0x7F) {
            buf->data[buf->writePos++] = 0xFF;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_buf_put_number_capped);
#endif

/* Reads 16 bits, low byte first, at the read position and returns them. */
u16 msg_buf_get_u16(MsgBuf *buf) {
    u16 value = 0;
    u16 high;

    value += buf->data[buf->readPos++];
    high = buf->data[buf->readPos++] << 8;
    value += high;
    return value;
}

/* Appends the signed `value` to the MsgBuf with `flags`: the low 7 bits the digit count, 0x400
 * hexadecimal (else decimal through the powers of ten D_00441750; D_00441770 holds the powers of
 * 16), 0x4000 ASCII digits from '0' (else the font's digits from 0x96), 0x2000 a '+' or '-' before
 * the first digit. A value too large for the count shows as all '?' with 0x800, else all nines.
 * The alignment is flags & 0x300: 0 writes each leading zero as the code bytes 2, 0, 0x100 keeps
 * the zeros, 0x200 drops them (left-aligned). With 0x80 the end code 0x1F follows. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_buf_put_signed_number);

/* Compiles message bytes `src` (msg_line_compile) and appends the compiled line without its end
 * code. */
#ifdef NON_MATCHING
void msg_buf_put_text(MsgBuf *buf, u8 *src) {
    void *mem = operator_new(sizeof(MsgLine));
    MsgLine *line = (MsgLine *)mem;
    s32 n;

    if (mem != NULL) {
        line = msg_line_init((MsgLine *)mem);
    }
    n = msg_line_compile(line, src) - 1;
    if (n > 0) {
        memcpy(&buf->data[buf->writePos], &line->data[line->start], (u32)n);
        buf->writePos += n;
    }
    msg_line_delete(line, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_buf_put_text);
#endif

/* Compiles message `n` of message group `group` and appends it, end code included. */
#ifdef NON_MATCHING
void msg_buf_put_msg(MsgBuf *buf, s32 group, s32 n, s32 arg3) {
    void *mem = operator_new(sizeof(MsgLine));
    MsgLine *line = (MsgLine *)mem;
    s32 len;

    if (mem != NULL) {
        line = msg_line_init((MsgLine *)mem);
    }
    len = msg_line_compile(line, msg_get(g_battle_mgr->msgs, group, n, NULL));
    memcpy(&buf->data[buf->writePos], &line->data[line->start], len);
    buf->writePos += len;
    msg_line_delete(line, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_buf_put_msg);
#endif

/* Appends a position code: 0x11 and two 16-bit coordinates. */
void msg_buf_put_pos(MsgBuf *buf, s32 xArg, s32 yArg) {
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
void msg_buf_put_style(MsgBuf *buf, u16 style) {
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
void msg_buf_put_end(MsgBuf *buf) {
    buf->data[buf->writePos++] = 0x1F;
}

/* Steps the read position over one message (compiled to find its end) and returns where the
 * message starts. */
u8 *msg_buf_skip_msg(MsgBuf *buf) {
    u8 *src = &buf->data[buf->readPos];
    void *mem = operator_new(sizeof(MsgLine));
    MsgLine *line = (MsgLine *)mem;
    u8 *p;
    u8 *start;

    if (mem != NULL) {
        line = msg_line_init((MsgLine *)mem);
    }
    msg_line_compile(line, src);
    p = start = &line->data[line->start];
    while (*p != 0x1F) {
        p++;
    }
    buf->readPos += p - start + 1;
    msg_line_delete(line, 1);
    return src;
}

/* Constructs the message table: no groups, no windows, the 0x88800-byte font bitmap buffer. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_table_init);

/* Deleting destructor of the message table: frees every group, every window and the font buffer. */
MsgTable *msg_table_delete(MsgTable *table, s32 flags) {
    s32 i;

    if (table != NULL) {
        for (i = 0; i < 64; i++) {
            if (table->groups[i] != NULL) {
                Mem_free(table->groups[i]);
                table->groups[i] = NULL;
            }
        }
        for (i = 0; i < 64; i++) {
            msg_window_remove(table, i);
        }
        Mem_free(table->font);
        if ((s16)flags > 0) {
            func_0014F780(table);
        }
    }
    return table;
}

/* Replaces text window `index` of the table with a new one built by msg_window_init; returns it. */
MsgWindow *msg_window_create(MsgTable *table, s32 index, s32 width, s32 height) {
    void *mem;
    MsgWindow *win;

    if (table->windows[index] != NULL) {
        msg_window_delete(table->windows[index], 1);
        table->windows[index] = NULL;
    }
    mem = operator_new(sizeof(MsgWindow));
    win = (MsgWindow *)mem;
    if (mem != NULL) {
        win = msg_window_init((MsgWindow *)mem, width, height);
    }
    table->windows[index] = win;
    return table->windows[index];
}

/* Deletes text window `index` of the table, if any, and clears its slot. */
void msg_window_remove(MsgTable *table, s32 index) {
    if (table->windows[index] != NULL) {
        msg_window_delete(table->windows[index], 1);
    }
    table->windows[index] = NULL;
}

/* Copies message group `group` (`size` bytes from `src`) into pool memory, freeing the old one,
 * and keeps `info` with it. Returns whether the memory was got. */
bool msg_group_load(MsgTable *table, s32 group, void *src, u32 size, MsgGroupInfo info) {
    msg_group_free(table, group);
    table->groups[group] = (u8 *)mem_alloc_zeroed(g_pool_set, -2, size, 16);
    table->infos[group].value = info.value;
    memcpy(table->groups[group], src, size);
    return !(table->groups[group] == NULL);
}

/* Frees message group `group`, if loaded, and clears its slot. */
void msg_group_free(MsgTable *table, s32 group) {
    u8 **slot = &table->groups[group];

    if (*slot != NULL) {
        Mem_free(*slot);
        *slot = NULL;
    }
}

/* Returns message `n` of a group through the group's offset table (each offset counted from its
 * own entry; 32-bit in group 15, 16-bit in the others) and puts the distance to message `n + 1`
 * in `size`. It reads the battle manager's table, not `table`. */
u8 *msg_get(MsgTable *table, s32 group, s32 n, s32 *size) {
    u8 *data = g_battle_mgr->msgs->groups[(u8)group];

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
 * Which glyph codes each base entry covers is not worked out. Called by msg_text_height. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_table_scale_glyphs);

/* Runs msg_window_update (the per-frame window step) on every window of the table. */
void msg_windows_update(MsgTable *table) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (table->windows[i] != NULL) {
            msg_window_update(table->windows[i]);
        }
    }
}

/* Constructs a text window: the two lines, the byte stream and a glyph set built for its size. */
#ifdef NON_MATCHING
MsgWindow *msg_window_init(MsgWindow *win, s32 width, s32 height) {
    GlyphSet *glyphs;

    msg_line_init(&win->line);
    msg_line_init(&win->line2);
    msg_buf_init(&win->buf);
    memset(win, 0, sizeof(MsgWindow));
    win->x = 0;
    win->y = 0;
    win->scaleX = 0x100;
    win->scaleY = 0x100;
    win->glyphScale = 1.0f;
    win->width = width;
    win->height = height;
    win->speed = 1.0f;
    win->flags |= 2;
    glyphs = (GlyphSet *)operator_new(sizeof(GlyphSet));
    if (glyphs != NULL) {
        glyphs = msg_glyphs_init(glyphs, width, height);
    }
    win->glyphs = glyphs;
    return win;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_window_init);
#endif

/* Deleting destructor of a text window: deletes its glyph set, stream and lines, frees it when
 * `flags` > 0. Returns it. */
MsgWindow *msg_window_delete(MsgWindow *win, s32 flags) {
    if (win != NULL) {
        if (win->glyphs != NULL) {
            msg_glyphs_delete(win->glyphs, 1);
        }
        msg_buf_delete(&win->buf, -1);
        msg_line_delete(&win->line2, -1);
        msg_line_delete(&win->line, -1);
        if ((s16)flags > 0) {
            func_0014F780(win);
        }
    }
    return win;
}

/* Resets a text window: drawing position, the two lines and the glyphs. */
void msg_window_reset(MsgWindow *win) {
    win->textX = 0;
    win->textY = 0;
    win->glyphScale = 1.0f;
    win->lineScale = 1.0f;
    win->unk1A44 = 0;
    msg_line_clear(&win->line);
    msg_line_clear(&win->line2);
    msg_glyphs_clear(win->glyphs);
}

/* Shows `text` in a window: resets it and compiles the text into the first line (NULL keeps the
 * current one), lays it out into the second line (msg_line_layout, msg_window_draw_glyphs) and sets the
 * drawing start, centred vertically with window flag 8. */
#ifdef NON_MATCHING
void msg_window_set_text(MsgWindow *win, u8 *text) {
    MsgTable *msgs;
    s32 i;

    if (text != NULL) {
        win->textX = 0;
        win->textY = 0;
        win->glyphScale = 1.0f;
        win->lineScale = 1.0f;
        win->unk1A44 = 0;
        msg_line_clear(&win->line);
        msg_line_clear(&win->line2);
        msg_glyphs_clear(win->glyphs);
        msg_line_compile(&win->line, text);
    } else {
        msg_line_clear(&win->line2);
    }
    win->buf.savedPos = win->buf.readPos;
    msgs = g_battle_mgr->msgs;
    i = 0;
    while (msgs->windows[i] != win) {
        i++;
    }
    msg_line_layout(&win->line2, i, &win->line.data[win->line.start], NULL);
    win->buf.readPos = win->buf.savedPos;
    msg_window_draw_glyphs(win);
    win->lineScale = 1.0f;
    win->textX = win->x;
    win->textY = win->y;
    if (win->flags & 8) {
        win->textY = msg_window_center_y(win);
    }
    win->bit0 = 0;
    win->timer = 0.0f;
    win->b54_1 = 0;
    win->timerMax = 60.0f + (f32)(win->glyphs->used << 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_window_set_text);
#endif

/* Returns whether the byte at `p` is the end code 0x1F. */
s32 msg_is_end(u8 *p) {
    return *p == 0x1F;
}

/* Draws the laid-out line into the window's glyph set: one msg_glyphs_add_glyph call per glyph code, with
 * its width from the table's glyphSizes and the colour and style that codes 0x18 set. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_window_draw_glyphs);

/* The per-frame step of a text window (msg_windows_update runs it on every window); not worked out yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_window_update);

/* Returns whether the window's laid-out line is at a page end (0x1F) or line end (0x1E). */
s32 msg_window_at_line_end(MsgWindow *win) {
    s32 c = win->line2.data[win->line2.start];

    if (c == 0x1F || c == 0x1E) {
        return 1;
    }
    return 0;
}

/* Waits at the end of a page: returns 1 once the page is over and the player moves on (button
 * 0x800 held or 0x4000 pressed after a short time, or a skip option), resetting the window when
 * `reset`; otherwise advances the window's timer and returns 0. Handbook 3.17. */
s32 msg_window_wait_page(MsgWindow *win, s32 reset) {
    s32 i = 0;
    BattleMgr *mgr = g_battle_mgr;
    MsgTable *msgs = mgr->msgs;
    BattleObj *owner;

    while (msgs->windows[i] != win) {
        i++;
    }
    owner = (BattleObj *)mgr->objs[(u8)i];
    if ((win->flags & 0x400000) || win->line2.data[win->line2.start] == 0x1F) {
        pad_select(g_pads, 0x12);
        flag_clear(0x4B4);
        if ((win->flags & 0x400000) || g_script_options.skipText || g_script_options.unk1_4 ||
            ((g_pad->held & 0x800) && win->timer >= 30.0f) ||
            ((g_pad->pressed & 0x4000) && win->timer >= g_frame_time)) {
            win->bit0 = 0;
            if (reset) {
                win->textX = 0;
                win->textY = 0;
                win->glyphScale = 1.0f;
                win->lineScale = 1.0f;
                win->unk1A44 = 0;
                msg_line_clear(&win->line);
                msg_line_clear(&win->line2);
                msg_glyphs_clear(win->glyphs);
            }
            if (func_0030EB60(win) && func_0030EB80(win)) {
                win->bit7 = 0;
                owner->flags |= 4;
            }
            snd_voice_cancel_queued();
            if (snd_voice_is_playing()) {
                snd_voice_stop();
            }
            return 1;
        }
        if (win->timer < win->timerMax || win->timer < 30.0f) {
            win->timer += g_frame_time;
        }
        if (func_0030EB60(win) && !func_0030EB80(win)) {
            win->bit7 = 1;
            owner->flags |= 4;
        }
    }
    return 0;
}

/* Returns state bit 6 of the window (with bit 7, msg_window_wait_page marks the owner object). */
s32 func_0030EB60(MsgWindow *win) {
    return win->bit6 != 0;
}

/* Returns state bit 7 of the window. */
s32 func_0030EB80(MsgWindow *win) {
    return win->bit7 != 0;
}

/* Measures one line of text from `p` and returns its width; `end` gets the code that ended it.
 * Each glyph adds its width from the table's glyphSizes (two-byte codes below 0x10) times the
 * current glyph scale, which codes 0x1B and 0x1C change on the way as the drawing does; the
 * stream position, scale and mode bits are put back at the line's end code (0x1D-0x1F), but not
 * at the text's end (0). NonMatching: the game's label alignment nops and colouring; see
 * docs/hard-functions.md */
#ifdef NON_MATCHING
s32 msg_line_width(MsgWindow *win, u8 *p, u8 **end) {
    s32 width;
    u8 mode = win->mode;
    f32 scale = win->glyphScale;
    u32 raw;

    win->buf.savedPos = win->buf.readPos;
    width = 0;
    msg_table_scale_glyphs(g_battle_mgr->msgs, win);
    while (1) {
        s32 c = *p;

        if (c == 0) {
            if (end != NULL) {
                *end = p;
            }
            return width;
        }
        if (c < 0x10) {
            width += (s32)(g_battle_mgr->msgs->glyphSizes[(win->style & 1) != 0][c << 8 | p[1]][0] * win->glyphScale);
            p += 2;
            continue;
        }
        if (c < 0x20) {
            switch (c) {
            case 0x10:
                p += 3;
                break;
            case 0x11:
                p += 5;
                break;
            case 0x13:
                p += 3;
                break;
            case 0x14:
            case 0x17:
                p += 14;
                break;
            case 0x18:
                p += 4;
                break;
            case 0x1A:
                p++;
                win->buf.readPos++;
                break;
            case 0x1C:
                if (win->mode != 0) {
                    win->glyphScale = 1.0f;
                    win->mode = 0;
                } else {
                    msg_buf_get_u16(&win->buf);
                    raw = msg_buf_get_u16(&win->buf);
                    msg_buf_get_u16(&win->buf);
                    win->glyphScale = raw / 10.0f;
                }
                p++;
                break;
            case 0x1B:
                if (win->mode != 0) {
                    win->glyphScale = 1.0f;
                    win->mode = 0;
                } else {
                    msg_buf_get_u16(&win->buf);
                    msg_buf_get_u16(&win->buf);
                    msg_buf_get_u16(&win->buf);
                    msg_buf_get_u16(&win->buf);
                    raw = msg_buf_get_u16(&win->buf);
                    msg_buf_get_u16(&win->buf);
                    win->glyphScale = raw / 10.0f;
                    win->mode = 2;
                }
                p++;
                break;
            case 0x16:
                while ((p[1] << 8 | p[0]) == 0xFFFF) {
                    p++;
                }
                break;
            case 0x1D:
            case 0x1E:
            case 0x1F:
                if (end != NULL) {
                    *end = p;
                }
                win->buf.readPos = win->buf.savedPos;
                win->glyphScale = scale;
                win->mode = mode;
                return width;
            default:
                p++;
                break;
            }
        } else {
            width += (s32)(g_battle_mgr->msgs->glyphSizes[(win->style & 1) != 0][c][0] * win->glyphScale);
            p++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_line_width);
#endif

/* Returns the width of the widest line of a text, up to code 0, 0x1E or 0x1F. */
s32 msg_text_width(MsgWindow *win, u8 *p) {
    s32 max = 0;
    u8 *cur = p - 1;
    s32 width;

    do {
        width = msg_line_width(win, cur + 1, &cur);
        if (max < width) {
            max = width;
        }
    } while (*cur != 0 && *cur != 0x1E && *cur != 0x1F);
    return max;
}

/* Returns the height of a laid-out text: the line-break glyph's height (code 0x1D) times each line's
 * largest glyph scale, summed up to the end code; the window's stream position, scales and mode
 * are put back at the end. msg_window_center_y centres the text with it. */
#ifdef NON_MATCHING
s32 msg_text_height(MsgWindow *win, u8 *p) {
    s32 height;
    u8 mode = win->mode;
    f32 scale = win->glyphScale;
    f32 lineScale = win->lineScale;
    f32 size;
    s32 lineHeight;
    u32 raw;

    win->buf.savedPos = win->buf.readPos;
    height = 0;
    msg_table_scale_glyphs(g_battle_mgr->msgs, win);
    while (1) {
        s32 c = *p;

        if (c == 0) {
            return height;
        }
        if (c < 0x10) {
            p += 2;
            continue;
        }
        if (c >= 0x20) {
            p++;
            continue;
        }
        switch (c) {
        case 0x10:
            p += 3;
            break;
        case 0x13:
            p += 5;
            break;
        case 0x14:
        case 0x17:
            p += 14;
            break;
        case 0x18:
            p += 4;
            break;
        case 0x1A:
            p++;
            win->buf.readPos++;
            break;
        case 0x1C:
            if (win->mode != 0) {
                win->glyphScale = 1.0f;
                win->mode = 0;
            } else {
                msg_buf_get_u16(&win->buf);
                raw = msg_buf_get_u16(&win->buf);
                size = raw / 10.0f;
                msg_buf_get_u16(&win->buf);
                if (win->lineScale < size) {
                    win->lineScale = size;
                }
            }
            p++;
            break;
        case 0x1B:
            if (win->mode != 0) {
                win->glyphScale = 1.0f;
                win->mode = 0;
            } else {
                msg_buf_get_u16(&win->buf);
                msg_buf_get_u16(&win->buf);
                msg_buf_get_u16(&win->buf);
                msg_buf_get_u16(&win->buf);
                raw = msg_buf_get_u16(&win->buf);
                size = raw / 10.0f;
                msg_buf_get_u16(&win->buf);
                win->glyphScale = size;
                win->mode = 2;
                if (win->lineScale < size) {
                    win->lineScale = size;
                }
            }
            p++;
            break;
        case 0x16:
            while ((p[1] << 8 | p[0]) == 0xFFFF) {
                p++;
            }
            break;
        case 0x1D:
            p++;
            lineHeight = g_battle_mgr->msgs->glyphSizes[(win->style & 1) != 0][0x1D][1];
            size = win->lineScale - 1.0f;
            win->lineScale = 1.0f;
            height += (s32)(lineHeight + lineHeight * size);
            break;
        case 0x1E:
        case 0x1F:
            lineHeight = g_battle_mgr->msgs->glyphSizes[(win->style & 1) != 0][0x1D][1];
            size = win->lineScale - 1.0f;
            win->buf.readPos = win->buf.savedPos;
            win->glyphScale = scale;
            win->mode = mode;
            win->lineScale = lineScale;
            height += (s32)(lineHeight + lineHeight * size);
            return height;
        default:
            p++;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_text_height);
#endif

/* The length of a compiled line up to its end code, counting the end. The window's stream
 * position, scale and mode bits are saved first and put back at the end (nothing changes them
 * in between). Code 0x16, which compiled lines no longer hold, is not stepped over. */
#ifdef NON_MATCHING
s32 msg_line_length(MsgWindow *win, u8 *p) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_line_length);
#endif

/* Returns the x that centres the window's text: ((width - extent) >> 1 << 8) / scaleX. */
#ifdef NON_MATCHING
s32 msg_window_center_x(MsgWindow *win) {
    s32 x = win->width;

    x -= msg_line_width(win, &win->line2.data[win->line2.start], NULL);
    return ((x >> 1) << 8) / win->scaleX;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_window_center_x);
#endif

/* Returns the y that centres the window's text (the same on the height). */
#ifdef NON_MATCHING
s32 msg_window_center_y(MsgWindow *win) {
    s32 y = win->height;

    y -= msg_text_height(win, &win->line2.data[win->line2.start]);
    return ((y >> 1) << 8) / win->scaleY;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_window_center_y);
#endif

/* Resizes a window: a new glyph set twice as wide, then the text laid out again.
 * Stores the new width and height first. */
void msg_window_resize(MsgWindow *win, s32 width, s32 height) {
    void *mem;
    GlyphSet *glyphs;

    if (win->glyphs != NULL) {
        msg_glyphs_delete(win->glyphs, 1);
    }
    win->width = width;
    win->height = height;
    mem = operator_new(sizeof(GlyphSet));
    glyphs = (GlyphSet *)mem;
    if (mem != NULL) {
        glyphs = msg_glyphs_init((GlyphSet *)mem, width * 2, height);
    }
    win->glyphs = glyphs;
    msg_window_set_text(win, NULL);
}

/* Constructs a text line (cleared) and returns it. */
MsgLine *msg_line_init(MsgLine *line) {
    memset(line, 0, sizeof(line->data));
    line->end = 0;
    line->start = 0;
    return line;
}

/* Deleting destructor of a text line: frees it when `flags` > 0. Returns it. */
MsgLine *msg_line_delete(MsgLine *line, s32 flags) {
    if (line != NULL) {
        if ((s16)flags > 0) {
            func_0014F780(line);
        }
    }
    return line;
}

/* Clears a text line: data, start and end. */
void msg_line_clear(MsgLine *line) {
    memset(line, 0, sizeof(line->data));
    line->end = 0;
    line->start = 0;
}

/* Compiles message bytes `src` into `line` (control codes resolved, the 0x16 random choice made,
 * the 0x17 flag test taken) and returns the compiled length; -1 when `src` ends with 0. */
#ifdef NON_MATCHING
s32 msg_line_compile(MsgLine *line, u8 *src) {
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
                show = !flag_test(value & 0x7FFF);
            }
            hide = flag != 0;
            if (hide) {
                hide = flag_test(value & 0x7FFF) != 0;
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
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_line_compile);
#endif

/* Lays a compiled line out into the form a window shows (its second line), with longer codes;
 * `arg1` is the window's index in the message table. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_line_layout);

/* Constructs a glyph set for a width and height: a q_ image of 0x16C-byte glyph records in pool
 * memory. */
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_glyphs_init);

/* Deleting destructor of a glyph set. Returns it. */
GlyphSet *msg_glyphs_delete(GlyphSet *set, s32 flags) {
    if (set != NULL) {
        msg_glyphs_clear(set);
        if (set->list != NULL) {
            __dt__7IntListFv(set->list, 1);
            set->list = NULL;
        }
        if (set->unk04 != NULL) {
            __dt__7IntListFv(set->unk04, 1);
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
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_glyphs_add_glyph);

/* Makes a 2D-layer unit for glyph `key` under `parent` in the last free slot and adds its index
 * to the set's list. Returns the unit index. */
s32 msg_glyphs_add_unit(GlyphSet *set, s32 key, Layer2DUnit *parent, ColorChannel *color) {
    s32 index;
    s32 *k;

    k = (s32 *)__nw__FUi(4);
    if (k != NULL) {
        *k = key | 0xC0000;
    }
    index = layer2d_free_slot(g_layer2d);
    layer2d_unit_create(g_layer2d, index, k, set->image, 0x20000002);
    intlist_append(set->list, index);
    __dl__FPv(k);
    g_layer2d->units[index]->parent = parent;
    g_layer2d->units[index]->channels[0].parent = color;
    g_layer2d->units[index]->channels[1].parent = color;
    g_layer2d->units[index]->channels[2].parent = color;
    g_layer2d->units[index]->channels[3].parent = color;
    return index;
}

/* Clears the set's glyph records and frees its layer units. */
#ifdef NON_MATCHING
void msg_glyphs_clear(GlyphSet *set) {
    GlyphUnitNode *node;

    memset(set->image + set->headerSize, 0, set->count * 0x16C);
    set->unk14 = 0;
    set->used = 0;
    if (set->list != NULL) {
        GlyphUnitList *list;

        for (node = set->list->head; node != NULL; node = node->next) {
            Layer2D *layer = g_layer2d;
            Layer2DUnit *unit = layer->units[node->index];
            UnkLayerKey none;
            UnkLayerKey key;

            none.value = -1;
            key = none;
            layer->models[unit->model]->key = key.value;
            layer2d_unit_free(g_layer2d, node->index);
        }
        __dt__7IntListFv(set->list, 1);
        list = (GlyphUnitList *)operator_new(sizeof(GlyphUnitList));
        if (list != NULL) {
            list = __ct__7IntListFv(list);
        }
        set->list = list;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_glyphs_clear);
#endif

/* Shows or hides every layer unit of the set. */
void msg_glyphs_show(GlyphSet *set, u8 on) {
    GlyphUnitNode *node;

    if (set->list != NULL) {
        for (node = set->list->head; node != NULL; node = node->next) {
            layer2d_unit_show(g_layer2d->units[node->index], on);
        }
    }
}

#ifdef NON_MATCHING
extern "C" {
void xform_move_x_to(void *anim, s32 arg1, s32 arg2, f32 target);
void xform_move_y_to(void *anim, s32 arg1, s32 arg2, f32 target);
void anim_set_elapsed_at(void *anim, s32 arg1);
s32 rand_n(s32 range);
}
/* Sets the unit's glyph grid animation: x from x + 12 less a tenth of the set's width over
 * columns steps, y the same with rows; with arg4 set, steps anim_set_elapsed_at a random count. */
void msg_glyph_place(Layer2DUnit *unit, GlyphSet *set, s32 x, s32 y, s32 arg4) {
    u16 steps;
    f32 pos;

    steps = (f32)set->columns;
    pos = set->width / 10.0f;
    pos = x + 12 - pos;
    xform_move_x_to(unit, 0, 0, pos);
    pos += 2.0f * set->width / 10.0f;
    xform_move_x_to(unit, steps, 0x1005, pos);
    steps = (f32)set->rows;
    pos = set->height / 10.0f;
    pos = y + 13 - pos;
    xform_move_y_to(unit, 0, 0, pos);
    pos += 2.0f * set->height / 10.0f;
    xform_move_y_to(unit, steps, 0x1005, pos);
    if (arg4) {
        u16 count = rand_n(steps);
        s32 i;

        for (i = 0; i < count; i++) {
            anim_set_elapsed_at(unit, count);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_30A050", msg_glyph_place);
#endif

/* Places every glyph unit of the window's set at the unit's x - 12, y - 13 (msg_glyph_place). */
void msg_window_place_glyphs(MsgWindow *win) {
    GlyphSet *set = win->glyphs;
    GlyphUnitNode *node;

    for (node = set->list->head; node != NULL; node = node->next) {
        Layer2DUnit *unit = g_layer2d->units[node->index];

        msg_glyph_place(unit, set, (s32)unit->pos.x - 12, (s32)unit->pos.y - 13, 1);
    }
}
