#include "common.h"
#include <string.h>

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A compiled text line (0x404 bytes, func_0030F6E0 constructs, func_0030F720 is the deleting
 * destructor): func_0030F7B0 compiles message bytes into data from `start`. */
typedef struct UnkTextLine {
    /* 0x000 */ u8 data[0x400];
    /* 0x400 */ u16 end;
    /* 0x402 */ u16 start;
} UnkTextLine;

/* A byte stream (0x1210 bytes, func_0030A220 constructs, func_0030A250 is the deleting
 * destructor): read position at 0x00, write position at 0x04. */
typedef struct UnkTextBuf {
    /* 0x0000 */ s32 readPos;
    /* 0x0004 */ s32 writePos;
    /* 0x0008 */ s32 savedPos;
    /* 0x000C */ s32 unk0C;
    /* 0x0010 */ u8 data[0x1200];
} UnkTextBuf;

/* The glyph set of a text window (0x4C bytes, func_00310DB0 constructs, func_00311340 is the
 * deleting destructor). */
typedef struct UnkGlyphSet {
    /* 0x00 */ struct UnkGlyphList *list; /* the layer units showing the glyphs */
    /* 0x04 */ void *unk04;
    /* 0x08 */ u8 *image;
    /* 0x0C */ s32 headerSize;
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ char pad28[0x24];
} UnkGlyphSet;

/* A text window (0x1A64 bytes, func_0030C410 constructs, func_0030C4F0 is the deleting
 * destructor). */
typedef struct UnkTextWindow {
    /* 0x0000 */ UnkTextLine line;
    /* 0x0404 */ UnkTextLine line2;
    /* 0x0808 */ UnkGlyphSet *glyphs;
    /* 0x080C */ UnkTextBuf buf;
    /* 0x1A1C */ u32 flags;
    /* 0x1A20 */ s16 unk1A20;
    /* 0x1A22 */ s16 unk1A22;
    /* 0x1A24 */ char pad1A24[4];
    /* 0x1A28 */ s16 unk1A28;
    /* 0x1A2A */ s16 unk1A2A;
    /* 0x1A2C */ s16 x;
    /* 0x1A2E */ s16 y;
    /* 0x1A30 */ u16 unk1A30;
    /* 0x1A32 */ u16 unk1A32;
    /* 0x1A34 */ f32 unk1A34;
    /* 0x1A38 */ f32 unk1A38;
    /* 0x1A3C */ f32 timer; /* func_0030E8B0 advances it by the frame time */
    /* 0x1A40 */ f32 unk1A40;
    /* 0x1A44 */ s16 unk1A44;
    /* 0x1A46 */ char pad1A46[6];
    /* 0x1A4C */ f32 unk1A4C;
    /* 0x1A50 */ u8 bit0 : 1;
    /* 0x1A50 */ u8 bit1 : 1;
    /* 0x1A50 */ u8 mode : 2; /* bits 2-3 */
    /* 0x1A50 */ u8 bit4 : 1;
    /* 0x1A50 */ u8 bit5 : 1;
    /* 0x1A50 */ u8 bit6 : 1;
    /* 0x1A50 */ u8 bit7 : 1;
    /* 0x1A51 */ char pad1A51[3];
    /* 0x1A54 */ u8 b54_0 : 1;
    /* 0x1A54 */ u8 b54_1 : 1;
    /* 0x1A55 */ char pad1A55[0xF];
} UnkTextWindow;

/* A message group's entry (the constructor func_0030BBE0 runs an empty loop over the 64 of
 * them: an inline constructor that does nothing). */
class UnkMsgInfo {
public:
    UnkMsgInfo() {}
    /* 0x00 */ s32 value;
};

/* The message table (0x430C bytes, func_0030BBE0 constructs, func_0030BC60 is the deleting
 * destructor) at 0x3884 of the battle manager: 64 message groups with their sizes and 64 text
 * windows. */
typedef struct UnkMsgTable {
    /* 0x000 */ u8 *groups[64];
    /* 0x100 */ UnkMsgInfo infos[64];
    /* 0x200 */ UnkTextWindow *windows[64];
    /* 0x300 */ char pad300[8];
    /* 0x308 */ void *work;
    /* 0x30C */ char pad30C[0x4000];
} UnkMsgTable;

/* A view of the battle manager D_004FDFD0 (0x3A88 bytes): the objects that own the text
 * windows at 0x000, in the windows' order. */
typedef struct UnkBattleMgr {
    /* 0x0000 */ void *owners[84];
    /* 0x0150 */ char pad0150[0x3734];
    /* 0x3884 */ UnkMsgTable *msgs;
} UnkBattleMgr;

/* A view of the 2D layer D_004FE0D0 (game_317E20's UnkModelSet, game_31DE60's UnkUnitMgr). */
typedef struct UnkLayerKey {
    /* 0x00 */ s32 value;
} UnkLayerKey;

typedef struct UnkLayerModel {
    /* 0x00 */ u32 flags;
    /* 0x04 */ UnkLayerKey key;
} UnkLayerModel;

typedef struct UnkLayerVec2 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} UnkLayerVec2;

typedef struct UnkLayerUnit {
    /* 0x00 */ UnkLayerVec2 pos;
    /* 0x08 */ char pad08[0x2C];
    /* 0x34 */ struct UnkLayerUnit *parent;
    /* 0x38 */ char pad38[0x5C];
    /* 0x94 */ s32 unk94;
    /* 0x98 */ char pad98[8];
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ char padA4[8];
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ char padB0[8];
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ u16 model;
} UnkLayerUnit;

typedef struct UnkLayer {
    /* 0x0000 */ UnkLayerUnit *units[0x500];
    /* 0x1400 */ UnkLayerModel *models[0x140];
    /* 0x1900 */ u16 count;
    /* 0x1902 */ u16 unk1902;
} UnkLayer;

/* The list of a glyph set's layer units (8 bytes, func_00341C30 constructs it, func_00341C40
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

/* An object placed on a text window. */
typedef struct UnkTextObj {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ char pad08[0x28];
    /* 0x30 */ u32 changed;
    /* 0x34 */ char pad34[4];
    /* 0x38 */ u32 flags;
} UnkTextObj;

extern "C" {

extern UnkBattleMgr *D_004FDFD0;
extern s32 D_0048FDB4;
extern s32 D_0048FDB8;
extern s32 D_0048FDBC;
extern s32 D_0048FDC0;
extern s32 D_0048FDC4;
extern s32 D_0048FDC8;
extern s32 D_0048FDCC;
extern s32 D_0048FDD0;
extern void *D_004FE0B8;

void *func_0014F420(u32 size);
void *func_0014F460(u32 size, s32 align);
void func_0014F610(void *p);
void func_0014F780(void *p);
s32 func_002B17D0(void *arg0, s32 arg1, s32 arg2);
s32 func_00318890(u16 flag);
void *func_00319640(void *owner, s32 arg1, u32 size, s32 align);

f32 func_00309F50(UnkTextObj *obj);
void func_0030A030(void *arg0, UnkTextObj *obj);
u8 func_0030A050(void);
s32 func_0030A0A0(s32 arg);
void func_0030A170(s32 arg, u16 slot);
UnkTextBuf *func_0030A220(UnkTextBuf *buf);
UnkTextBuf *func_0030A250(UnkTextBuf *buf, s32 flags);
void func_0030A2A0(UnkTextBuf *buf);
void func_0030A2E0(UnkTextBuf *buf, s32 arg);
void func_0030A320(UnkTextBuf *buf, u64 value);
void func_0030A380(UnkTextBuf *buf, s8 base, u64 value, u16 flags);
void func_0030A570(UnkTextBuf *buf, s8 base, u64 value, u16 flags, u16 mark);
void func_0030A800(UnkTextBuf *buf, u64 value, u16 flags);
void func_0030A9E0(UnkTextBuf *buf, u64 value, u16 flags, u16 mark);
void func_0030AC60(UnkTextBuf *buf, u64 value, u16 flags);
u16 func_0030B240(UnkTextBuf *buf);
void func_0030B790(UnkTextBuf *buf, u8 *src);
void func_0030B830(UnkTextBuf *buf, s32 group, s32 n);
void func_0030B8F0(UnkTextBuf *buf, s32 xArg, s32 yArg);
void func_0030B980(UnkTextBuf *buf, u16 style);
void func_0030BB00(UnkTextBuf *buf);
u8 *func_0030BB20(UnkTextBuf *buf);
UnkMsgTable *func_0030BBE0(UnkMsgTable *table);
UnkMsgTable *func_0030BC60(UnkMsgTable *table, s32 flags);
UnkTextWindow *func_0030BD40(UnkMsgTable *table, s32 index, s32 x, s32 y);
void func_0030BDC0(UnkMsgTable *table, s32 index);
bool func_0030BE00(UnkMsgTable *table, s32 group, void *src, u32 size, UnkMsgInfo info);
void func_0030BEA0(UnkMsgTable *table, s32 group);
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, s32 n, s32 *size);
void func_0030C3B0(UnkMsgTable *table);
UnkTextWindow *func_0030C410(UnkTextWindow *win, s32 x, s32 y);
UnkTextWindow *func_0030C4F0(UnkTextWindow *win, s32 flags);
void func_0030C580(UnkTextWindow *win);
void func_0030C5D0(UnkTextWindow *win, u8 *text);
s32 func_0030C740(u8 *p);
void func_0030C750(UnkTextWindow *win);
void func_0030CC60(UnkTextWindow *win);
s32 func_0030E880(UnkTextWindow *win);
s32 func_0030EB60(UnkTextWindow *win);
s32 func_0030EB80(UnkTextWindow *win);
s32 func_0030EBA0(UnkTextWindow *win, u8 *p, u8 **end);
s32 func_0030EFB0(UnkTextWindow *win, u8 *p);
s32 func_0030F040(UnkTextWindow *win, u8 *p);
s32 func_0030F440(UnkTextWindow *win, u8 *p);
s32 func_0030F5A0(UnkTextWindow *win);
s32 func_0030F600(UnkTextWindow *win);
void func_0030F660(UnkTextWindow *win, s32 x, s32 y);
UnkTextLine *func_0030F6E0(UnkTextLine *line);
UnkTextLine *func_0030F720(UnkTextLine *line, s32 flags);
void func_0030F770(UnkTextLine *line);
s32 func_0030F7B0(UnkTextLine *line, u8 *src);
void func_0030FB00(UnkTextLine *line, s32 arg1, u8 *p, UnkTextBuf *buf);
UnkGlyphSet *func_00310DB0(UnkGlyphSet *set, s32 width, s32 height);
UnkGlyphSet *func_00311340(UnkGlyphSet *set, s32 flags);
s32 func_00311C20(UnkGlyphSet *set, s32 key, UnkLayerUnit *parent, s32 value);
void func_00311D40(UnkGlyphSet *set);
void func_00311E40(UnkGlyphSet *set, u8 on);
void func_00311EB0(UnkLayerUnit *unit, UnkGlyphSet *set, s32 x, s32 y, s32 arg4);
void func_003120B0(UnkTextWindow *win);

extern UnkLayer *D_004FE0D0;

/* The pad state (D_00486810): held buttons at 0x100, newly pressed ones at 0x102. */
typedef struct UnkPadView {
    /* 0x000 */ char pad000[0x100];
    /* 0x100 */ u16 held;
    /* 0x102 */ u16 pressed;
} UnkPadView;

/* A byte of option bits (D_00493371); bits 4 and 5 make text windows skip their wait. */
typedef struct UnkOptionBits {
    /* 0x0 */ u8 bit0 : 1;
    /* 0x0 */ u8 bit1 : 1;
    /* 0x0 */ u8 bit2 : 1;
    /* 0x0 */ u8 bit3 : 1;
    /* 0x0 */ u8 bit4 : 1;
    /* 0x0 */ u8 bit5 : 1;
    /* 0x0 */ u8 bit6 : 1;
    /* 0x0 */ u8 bit7 : 1;
} UnkOptionBits;

extern UnkPadView *D_00486810;
extern UnkOptionBits D_00493371;
extern f32 D_0049339C;
extern char D_00486550[];

void func_002AB330(void *arg0, s32 arg1);
void func_002FFA10(void);
s32 func_002FF960(void);
void func_002FFAC0(void);
void func_00318810(u16 flag);
s32 func_0030E8B0(UnkTextWindow *win, s32 reset);

int rand(void);
void srand(unsigned int seed);
void *func_00100660(u32 size);
void func_001004F0(void *p);
void func_0031D490(UnkLayerUnit *unit, s32 on);
s32 func_0031D7E0(UnkLayer *layer, s32 index, s32 *key, u8 *data, u32 flags);
s32 func_0031D990(UnkLayer *layer, s32 index);
s32 func_0031EAB0(UnkLayer *layer);
UnkGlyphList *func_00341C30(UnkGlyphList *list);
void func_00341C40(void *list, s32 flags);
void func_00341CB0(UnkGlyphList *list, s32 index);

}

/* Frees a block of func_0014F610's heap (four uses). */
static inline void Mem_free(void *p) {
    if (p != NULL) {
        func_0014F610(p);
    }
}

/* The text window of the object `owner` (two repeats in func_00309F50). */
static inline UnkTextWindow *UnkBattleMgr_window(UnkBattleMgr *mgr, void *owner) {
    s32 i;

    i = 0;
    while (mgr->owners[i] != owner) {
        i++;
    }
    return mgr->msgs->windows[i];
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

#ifdef NON_MATCHING
f32 func_00309F50(UnkTextObj *obj) {
    f32 y = UnkBattleMgr_window(D_004FDFD0, obj)->y;
    f32 h = UnkBattleMgr_window(D_004FDFD0, obj)->y;

    if (obj->flags & 0x20000) {
        return y + (obj->y - h / 2.0f);
    }
    return y + obj->y;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_00309F50);
#endif

void func_0030A030(void *arg0, UnkTextObj *obj) {
    obj->flags |= 4;
    obj->changed |= 3;
}

#ifdef NON_MATCHING
u8 func_0030A050(void) {
    UnkBattleMgr *mgr = D_004FDFD0;
    s32 slot = -1;
    s32 i;

    for (i = 0x30; i < 0x3F; i++) {
        if (mgr->owners[i] == NULL) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030A050);
#endif

#ifdef NON_MATCHING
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
        return (u8)D_0048FDB4;
    case 0xF1:
        return (u8)D_0048FDB8;
    case 0xF2:
        return (u8)D_0048FDBC;
    case 0xF3:
        return (u8)D_0048FDC0;
    case 0xF4:
        return (u8)D_0048FDC4;
    case 0xF5:
        return (u8)D_0048FDC8;
    case 0xF6:
        return (u8)D_0048FDCC;
    case 0xF7:
        return (u8)D_0048FDD0;
    }
    return 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030A0A0);
#endif

#ifdef NON_MATCHING
void func_0030A170(s32 arg, u16 slot) {
    s32 id = (u8)arg;

    if (id >= 0x30 && id < 0x40) {
        switch (slot) {
        case 0xF0:
            D_0048FDB4 = id;
            break;
        case 0xF1:
            D_0048FDB8 = id;
            break;
        case 0xF2:
            D_0048FDBC = id;
            break;
        case 0xF3:
            D_0048FDC0 = id;
            break;
        case 0xF4:
            D_0048FDC4 = id;
            break;
        case 0xF5:
            D_0048FDC8 = id;
            break;
        case 0xF6:
            D_0048FDCC = id;
            break;
        case 0xF7:
            D_0048FDD0 = id;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030A170);
#endif

UnkTextBuf *func_0030A220(UnkTextBuf *buf) {
    func_0030A2A0(buf);
    return buf;
}

UnkTextBuf *func_0030A250(UnkTextBuf *buf, s32 flags) {
    if (buf != NULL) {
        if ((s16)flags > 0) {
            func_0014F780(buf);
        }
    }
    return buf;
}

void func_0030A2A0(UnkTextBuf *buf) {
    memset(buf->data, 0, sizeof(buf->data));
    buf->readPos = 0;
    buf->writePos = 0;
}

void func_0030A2E0(UnkTextBuf *buf, s32 arg) {
    u16 value = arg;

    buf->data[buf->writePos++] = value;
    buf->data[buf->writePos++] = value >> 8;
}

void func_0030A320(UnkTextBuf *buf, u64 value) {
    buf->data[buf->writePos++] = value;
    buf->data[buf->writePos++] = value >> 8;
    buf->data[buf->writePos++] = value >> 16;
    buf->data[buf->writePos++] = value >> 24;
}

#ifdef NON_MATCHING
void func_0030A380(UnkTextBuf *buf, s8 base, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, base, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030A380);
#endif

#ifdef NON_MATCHING
void func_0030A570(UnkTextBuf *buf, s8 base, u64 value, u16 flags, u16 mark) {
    UnkTextBuf_putMarkedNumber(buf, base, value, flags, mark);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030A570);
#endif

#ifdef NON_MATCHING
void func_0030A800(UnkTextBuf *buf, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, 1, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030A800);
#endif

#ifdef NON_MATCHING
void func_0030A9E0(UnkTextBuf *buf, u64 value, u16 flags, u16 mark) {
    UnkTextBuf_putMarkedNumber(buf, 1, value, flags, mark);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030A9E0);
#endif

#ifdef NON_MATCHING
void func_0030AC60(UnkTextBuf *buf, u64 value, u16 flags) {
    UnkTextBuf_putNumber(buf, 0x3F, value, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030AC60);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030AE40);

u16 func_0030B240(UnkTextBuf *buf) {
    u16 value = 0;
    u16 high;

    value += buf->data[buf->readPos++];
    high = buf->data[buf->readPos++] << 8;
    value += high;
    return value;
}

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030B290);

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
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030B790);
#endif

#ifdef NON_MATCHING
void func_0030B830(UnkTextBuf *buf, s32 group, s32 n) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030B830);
#endif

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

void func_0030BB00(UnkTextBuf *buf) {
    buf->data[buf->writePos++] = 0x1F;
}

#ifdef NON_MATCHING
u8 *func_0030BB20(UnkTextBuf *buf) {
    u8 *src = &buf->data[buf->readPos];
    void *mem = func_0014F420(sizeof(UnkTextLine));
    UnkTextLine *line = (UnkTextLine *)mem;
    u8 *start;
    u8 *p;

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
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030BB20);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030BBE0);

#ifdef NON_MATCHING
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
        Mem_free(table->work);
        if ((s16)flags > 0) {
            func_0014F780(table);
        }
    }
    return table;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030BC60);
#endif

UnkTextWindow *func_0030BD40(UnkMsgTable *table, s32 index, s32 x, s32 y) {
    void *mem;
    UnkTextWindow *win;

    if (table->windows[index] != NULL) {
        func_0030C4F0(table->windows[index], 1);
        table->windows[index] = NULL;
    }
    mem = func_0014F420(sizeof(UnkTextWindow));
    win = (UnkTextWindow *)mem;
    if (mem != NULL) {
        win = func_0030C410((UnkTextWindow *)mem, x, y);
    }
    table->windows[index] = win;
    return table->windows[index];
}

void func_0030BDC0(UnkMsgTable *table, s32 index) {
    if (table->windows[index] != NULL) {
        func_0030C4F0(table->windows[index], 1);
    }
    table->windows[index] = NULL;
}

bool func_0030BE00(UnkMsgTable *table, s32 group, void *src, u32 size, UnkMsgInfo info) {
    func_0030BEA0(table, group);
    table->groups[group] = (u8 *)func_00319640(D_004FE0B8, -2, size, 16);
    table->infos[group].value = info.value;
    memcpy(table->groups[group], src, size);
    return !(table->groups[group] == NULL);
}

void func_0030BEA0(UnkMsgTable *table, s32 group) {
    u8 **slot = &table->groups[group];

    if (*slot != NULL) {
        Mem_free(*slot);
        *slot = NULL;
    }
}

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

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030BFD0);

#ifdef NON_MATCHING
void func_0030C3B0(UnkMsgTable *table) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (table->windows[i] != NULL) {
            func_0030CC60(table->windows[i]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030C3B0);
#endif

#ifdef NON_MATCHING
UnkTextWindow *func_0030C410(UnkTextWindow *win, s32 x, s32 y) {
    UnkGlyphSet *glyphs;

    func_0030F6E0(&win->line);
    func_0030F6E0(&win->line2);
    func_0030A220(&win->buf);
    memset(win, 0, sizeof(UnkTextWindow));
    win->unk1A20 = 0;
    win->unk1A22 = 0;
    win->unk1A30 = 0x100;
    win->unk1A32 = 0x100;
    win->unk1A38 = 1.0f;
    win->x = x;
    win->y = y;
    win->unk1A4C = 1.0f;
    win->flags |= 2;
    glyphs = (UnkGlyphSet *)func_0014F420(sizeof(UnkGlyphSet));
    if (glyphs != NULL) {
        glyphs = func_00310DB0(glyphs, x, y);
    }
    win->glyphs = glyphs;
    return win;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030C410);
#endif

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

void func_0030C580(UnkTextWindow *win) {
    win->unk1A28 = 0;
    win->unk1A2A = 0;
    win->unk1A38 = 1.0f;
    win->unk1A34 = 1.0f;
    win->unk1A44 = 0;
    func_0030F770(&win->line);
    func_0030F770(&win->line2);
    func_00311D40(win->glyphs);
}

#ifdef NON_MATCHING
void func_0030C5D0(UnkTextWindow *win, u8 *text) {
    UnkMsgTable *msgs;
    s32 i;

    if (text != NULL) {
        win->unk1A28 = 0;
        win->unk1A2A = 0;
        win->unk1A38 = 1.0f;
        win->unk1A34 = 1.0f;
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
    win->unk1A34 = 1.0f;
    win->unk1A28 = win->unk1A20;
    win->unk1A2A = win->unk1A22;
    if (win->flags & 8) {
        win->unk1A2A = func_0030F600(win);
    }
    win->bit0 = 0;
    win->timer = 0.0f;
    win->b54_1 = 0;
    win->unk1A40 = 60.0f + (f32)(win->glyphs->unk18 << 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030C5D0);
#endif

s32 func_0030C740(u8 *p) {
    return *p == 0x1F;
}

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030C750);

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030CC60);

s32 func_0030E880(UnkTextWindow *win) {
    u8 c = win->line2.data[win->line2.start];

    if (c == 0x1F || c == 0x1E) {
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
s32 func_0030E8B0(UnkTextWindow *win, s32 reset) {
    UnkBattleMgr *mgr = D_004FDFD0;
    UnkMsgTable *msgs = mgr->msgs;
    UnkTextObj *owner;
    s32 i = 0;

    while (msgs->windows[i] != win) {
        i++;
    }
    owner = (UnkTextObj *)mgr->owners[(u8)i];
    if (!(win->flags & 0x400000) && win->line2.data[win->line2.start] != 0x1F) {
        return 0;
    }
    func_002AB330(D_00486550, 0x12);
    func_00318810(0x4B4);
    if ((win->flags & 0x400000) || D_00493371.bit5 || D_00493371.bit4 ||
        ((D_00486810->held & 0x800) && win->timer >= 30.0f) ||
        ((D_00486810->pressed & 0x4000) && win->timer >= D_0049339C)) {
        win->bit0 = 0;
        if (reset) {
            win->unk1A28 = 0;
            win->unk1A2A = 0;
            win->unk1A38 = 1.0f;
            win->unk1A34 = 1.0f;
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
    if (win->timer < win->unk1A40 || win->timer < 30.0f) {
        win->timer += D_0049339C;
    }
    if (func_0030EB60(win) && !func_0030EB80(win)) {
        win->bit7 = 1;
        owner->flags |= 4;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030E8B0);
#endif

s32 func_0030EB60(UnkTextWindow *win) {
    return win->bit6 != 0;
}

s32 func_0030EB80(UnkTextWindow *win) {
    return win->bit7 != 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030EBA0);

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030EFB0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030F040);

/* The length of a compiled line up to its end code, counting the end. The window's stream
 * position, scale and mode bits are saved first and put back at the end (nothing changes them
 * in between). Code 0x16, which compiled lines no longer hold, is not stepped over. */
#ifdef NON_MATCHING
s32 func_0030F440(UnkTextWindow *win, u8 *p) {
    f32 scale = win->unk1A38;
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
            win->unk1A38 = scale;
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
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030F440);
#endif

#ifdef NON_MATCHING
s32 func_0030F5A0(UnkTextWindow *win) {
    s32 x = win->x;

    x -= func_0030EBA0(win, &win->line2.data[win->line2.start], NULL);
    return ((x >> 1) << 8) / win->unk1A30;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030F5A0);
#endif

#ifdef NON_MATCHING
s32 func_0030F600(UnkTextWindow *win) {
    s32 y = win->y;

    y -= func_0030F040(win, &win->line2.data[win->line2.start]);
    return ((y >> 1) << 8) / win->unk1A32;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030F600);
#endif

void func_0030F660(UnkTextWindow *win, s32 x, s32 y) {
    void *mem;
    UnkGlyphSet *glyphs;

    if (win->glyphs != NULL) {
        func_00311340(win->glyphs, 1);
    }
    win->x = x;
    win->y = y;
    mem = func_0014F420(sizeof(UnkGlyphSet));
    glyphs = (UnkGlyphSet *)mem;
    if (mem != NULL) {
        glyphs = func_00310DB0((UnkGlyphSet *)mem, x * 2, y);
    }
    win->glyphs = glyphs;
    func_0030C5D0(win, NULL);
}

UnkTextLine *func_0030F6E0(UnkTextLine *line) {
    memset(line, 0, sizeof(line->data));
    line->end = 0;
    line->start = 0;
    return line;
}

UnkTextLine *func_0030F720(UnkTextLine *line, s32 flags) {
    if (line != NULL) {
        if ((s16)flags > 0) {
            func_0014F780(line);
        }
    }
    return line;
}

void func_0030F770(UnkTextLine *line) {
    memset(line, 0, sizeof(line->data));
    line->end = 0;
    line->start = 0;
}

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
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030F7B0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_0030FB00);

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_00310DB0);

UnkGlyphSet *func_00311340(UnkGlyphSet *set, s32 flags) {
    if (set != NULL) {
        func_00311D40(set);
        if (set->list != NULL) {
            func_00341C40(set->list, 1);
            set->list = NULL;
        }
        if (set->unk04 != NULL) {
            func_00341C40(set->unk04, 1);
            set->unk04 = NULL;
        }
        Mem_free(set->image);
        if ((s16)flags > 0) {
            func_0014F780(set);
        }
    }
    return set;
}

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_003113E0);

#ifdef NON_MATCHING
s32 func_00311C20(UnkGlyphSet *set, s32 key, UnkLayerUnit *parent, s32 value) {
    s32 index;
    s32 *k;

    k = (s32 *)func_00100660(4);
    if (k != NULL) {
        *k = key | 0xC0000;
    }
    index = func_0031EAB0(D_004FE0D0);
    func_0031D7E0(D_004FE0D0, index, k, set->image, 0x20000002);
    func_00341CB0(set->list, index);
    func_001004F0(k);
    D_004FE0D0->units[index]->parent = parent;
    D_004FE0D0->units[index]->unk94 = value;
    D_004FE0D0->units[index]->unkA0 = value;
    D_004FE0D0->units[index]->unkAC = value;
    D_004FE0D0->units[index]->unkB8 = value;
    return index;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_00311C20);
#endif

#ifdef NON_MATCHING
void func_00311D40(UnkGlyphSet *set) {
    UnkGlyphNode *node;

    memset(set->image + set->headerSize, 0, set->count * 0x16C);
    set->unk14 = 0;
    set->unk18 = 0;
    if (set->list != NULL) {
        UnkGlyphList *list;

        for (node = set->list->head; node != NULL; node = node->next) {
            UnkLayer *layer = D_004FE0D0;
            UnkLayerUnit *unit = layer->units[node->index];
            UnkLayerKey none;
            UnkLayerKey key;

            none.value = -1;
            key = none;
            layer->models[unit->model]->key.value = key.value;
            func_0031D990(D_004FE0D0, node->index);
        }
        func_00341C40(set->list, 1);
        list = (UnkGlyphList *)func_0014F420(sizeof(UnkGlyphList));
        if (list != NULL) {
            list = func_00341C30(list);
        }
        set->list = list;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_00311D40);
#endif

#ifdef NON_MATCHING
void func_00311E40(UnkGlyphSet *set, u8 on) {
    UnkGlyphNode *node;

    if (set->list != NULL) {
        for (node = set->list->head; node != NULL; node = node->next) {
            func_0031D490(D_004FE0D0->units[node->index], on);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_00311E40);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_00311EB0);

#ifdef NON_MATCHING
void func_003120B0(UnkTextWindow *win) {
    UnkGlyphSet *set = win->glyphs;
    UnkGlyphNode *node;

    for (node = set->list->head; node != NULL; node = node->next) {
        UnkLayerUnit *unit = D_004FE0D0->units[node->index];

        func_00311EB0(unit, set, (s32)unit->pos.x - 12, (s32)unit->pos.y - 13, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_309F50", func_003120B0);
#endif
