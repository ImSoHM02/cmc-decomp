#ifndef GAME_MESSAGE_H
#define GAME_MESSAGE_H

#include "common.h"

/* Messages, byte streams, text windows and glyph sets (docs/game-engine.md, "Messages and text
 * windows"). The functions are game_30A050's; their prototypes here use that unit's types. */

struct UnkBattleObj;
struct UnkGlyphList;

/* A compiled text line (0x404 bytes, func_0030F6E0 constructs, func_0030F720 is the deleting
 * destructor): func_0030F7B0 compiles message bytes into data from `start`. */
typedef struct UnkTextLine {
    /* 0x000 */ u8 data[0x400];
    /* 0x400 */ u16 end;
    /* 0x402 */ u16 start;
} UnkTextLine;

/* A byte stream (0x1210 bytes, func_0030A220 constructs, func_0030A250 is the deleting
 * destructor): read position at 0x00, write position at 0x04. The battle screens build their
 * command packets in them (game_341B00) and the script opcodes fill the battle manager's
 * text buffers with them (game_2F9AF0). */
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
    /* 0x18 */ s32 used; /* glyph records filled (func_003113E0); the page wait grows with it */
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ char pad28[0x18];
    /* 0x40 */ f32 width;  /* func_00311EB0 */
    /* 0x44 */ f32 height;
    /* 0x48 */ u16 columns;
    /* 0x4A */ u16 rows;
} UnkGlyphSet;

/* A text window (0x1A64 bytes, func_0030C410 constructs, func_0030C4F0 is the deleting
 * destructor). battle_mgr_get_panel returns the window of an object of the battle manager. */
typedef struct UnkTextWindow {
    /* 0x0000 */ UnkTextLine line;
    /* 0x0404 */ UnkTextLine line2;
    /* 0x0808 */ UnkGlyphSet *glyphs;
    /* 0x080C */ UnkTextBuf buf;
    /* 0x1A1C */ u32 flags;
    /* 0x1A20 */ s16 x;
    /* 0x1A22 */ s16 y;
    /* 0x1A24 */ char pad1A24[4];
    /* 0x1A28 */ s16 textX; /* where the text starts: x, y at layout (func_0030C5D0), 0 at reset */
    /* 0x1A2A */ s16 textY; /* func_0030F600 when flags & 8 (centred) */
    /* 0x1A2C */ s16 width;
    /* 0x1A2E */ s16 height;
    /* 0x1A30 */ u16 scaleX; /* 0x100 at creation */
    /* 0x1A32 */ u16 scaleY;
    /* 0x1A34 */ f32 lineScale;  /* the largest glyph scale on the line (codes 0x1B, 0x1C; func_0030F040) */
    /* 0x1A38 */ f32 glyphScale; /* scale of the next glyphs, code 0x1B sets it (value / 10) */
    /* 0x1A3C */ f32 timer; /* func_0030E8B0 advances it by the frame time */
    /* 0x1A40 */ f32 timerMax; /* func_0030E8B0 stops the timer at the larger of this and 30 */
    /* 0x1A44 */ s16 unk1A44;
    /* 0x1A46 */ char pad1A46[6];
    /* 0x1A4C */ f32 speed;
    /* 0x1A50 */ u8 bit0 : 1;
    /* 0x1A50 */ u8 bit1 : 1;
    /* 0x1A50 */ u8 mode : 2; /* bits 2-3 */
    /* 0x1A50 */ u8 bit4 : 1;
    /* 0x1A50 */ u8 bit5 : 1;
    /* 0x1A50 */ u8 bit6 : 1;
    /* 0x1A50 */ u8 bit7 : 1; /* marks the owner when the page ends */
    /* 0x1A51 */ u8 style;  /* code 0x18: bits 0-1; bit 0 picks the second size table (func_0030C750) */
    /* 0x1A52 */ u8 colour; /* code 0x18: bits 2-4; the glyphs' palette row (func_003113E0) */
    /* 0x1A53 */ char pad1A53[1];
    /* 0x1A54 */ u8 b54_0 : 1;
    /* 0x1A54 */ u8 b54_1 : 1;
    /* 0x1A55 */ char pad1A55[0xF];
} UnkTextWindow;

/* A message group's entry, passed by value (the constructor func_0030BBE0 runs an empty loop
 * over the 64 of them: an inline constructor that does nothing). */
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
    /* 0x308 */ void *font; /* glyph bitmaps, 0x9C bytes a glyph at 2 bits a pixel (func_003113E0) */
    /* 0x30C */ u8 glyphSizes[2][0x1000][2]; /* per glyph code: width (scaleX), then the height
                                             * (scaleY); func_0030BFD0 fills them */
} UnkMsgTable;

extern "C" {

/* Objects of the battle manager on their windows. */
f32 func_00309F50(struct UnkBattleObj *obj);
void func_0030A030(void *arg0, struct UnkBattleObj *obj);

/* Byte streams. */
UnkTextBuf *func_0030A220(UnkTextBuf *buf);
UnkTextBuf *func_0030A250(UnkTextBuf *buf, s32 flags);
void func_0030A2A0(UnkTextBuf *buf);
/* func_0030A2E0 (puts 16 bits) is declared by each unit: the definition takes an s32, its
 * callers a u16 (protos1 ruling). */
void func_0030A320(UnkTextBuf *buf, u64 value);
void func_0030A380(UnkTextBuf *buf, s8 base, u64 value, u16 flags);
void func_0030A570(UnkTextBuf *buf, s8 base, u64 value, u16 flags, u16 mark);
void func_0030A800(UnkTextBuf *buf, u64 value, u16 flags);
void func_0030A9E0(UnkTextBuf *buf, u64 value, u16 flags, u16 mark);
void func_0030AC60(UnkTextBuf *buf, u64 value, u16 flags);
u16 func_0030B240(UnkTextBuf *buf);
void func_0030B790(UnkTextBuf *buf, u8 *src);
/* The callers pass a fourth argument (0) that the body does not read. */
void func_0030B830(UnkTextBuf *buf, s32 group, s32 n, s32 arg3);
void func_0030B8F0(UnkTextBuf *buf, s32 xArg, s32 yArg);
void func_0030B980(UnkTextBuf *buf, u16 style);
void func_0030BB00(UnkTextBuf *buf);
u8 *func_0030BB20(UnkTextBuf *buf);

/* The message table. func_0030BE00 (copies a group in) and func_0030BEF0 (msg_get, message `n`
 * of a group) are declared by each unit: game_30A050 defines them with an UnkMsgInfo and an s32
 * `n`; game_2F9AF0 passes a 4-byte union and game_2F8650 and game_2F9AF0 a u16 `n` (protos1
 * ruling). So are func_0030A050, func_0030A0A0 and func_0030A170 (game_2F8650 narrows to u8). */
UnkMsgTable *func_0030BBE0(UnkMsgTable *table);
UnkMsgTable *func_0030BC60(UnkMsgTable *table, s32 flags);
UnkTextWindow *func_0030BD40(UnkMsgTable *table, s32 index, s32 width, s32 height);
void func_0030BDC0(UnkMsgTable *table, s32 index);
void func_0030BEA0(UnkMsgTable *table, s32 group);
void func_0030C3B0(UnkMsgTable *table);

/* Text windows. */
UnkTextWindow *func_0030C410(UnkTextWindow *win, s32 width, s32 height);
UnkTextWindow *func_0030C4F0(UnkTextWindow *win, s32 flags);
void func_0030C580(UnkTextWindow *win);
void func_0030C5D0(UnkTextWindow *win, u8 *text);
s32 func_0030C740(u8 *p);
void func_0030C750(UnkTextWindow *win);
void func_0030CC60(UnkTextWindow *win);
s32 func_0030E880(UnkTextWindow *win);
s32 func_0030E8B0(UnkTextWindow *win, s32 reset);
s32 func_0030EB60(UnkTextWindow *win);
s32 func_0030EB80(UnkTextWindow *win);
s32 func_0030EBA0(UnkTextWindow *win, u8 *p, u8 **end);
s32 func_0030EFB0(UnkTextWindow *win, u8 *p);
s32 func_0030F040(UnkTextWindow *win, u8 *p);
s32 func_0030F440(UnkTextWindow *win, u8 *p);
s32 func_0030F5A0(UnkTextWindow *win);
s32 func_0030F600(UnkTextWindow *win);
void func_0030F660(UnkTextWindow *win, s32 width, s32 height);

/* Text lines. */
UnkTextLine *func_0030F6E0(UnkTextLine *line);
UnkTextLine *func_0030F720(UnkTextLine *line, s32 flags);
void func_0030F770(UnkTextLine *line);
s32 func_0030F7B0(UnkTextLine *line, u8 *src);
void func_0030FB00(UnkTextLine *line, s32 arg1, u8 *p, UnkTextBuf *buf);

/* Glyph sets (the layer-unit ones are declared in game_30A050). */
UnkGlyphSet *func_00310DB0(UnkGlyphSet *set, s32 width, s32 height);
UnkGlyphSet *func_00311340(UnkGlyphSet *set, s32 flags);
void func_00311D40(UnkGlyphSet *set);
void func_00311E40(UnkGlyphSet *set, u8 on);
void func_003120B0(UnkTextWindow *win);

void *func_0014F420(u32 size);

}

/* A new byte stream: `new UnkTextBuf` written out (game1 ruling; shared by game_39B9F0 and
 * game_2E7D50, ruling gamefresh11). */
static inline UnkTextBuf *UnkTextBuf_create(void) {
    UnkTextBuf *buf = (UnkTextBuf *)func_0014F420(0x1210);

    if (buf != NULL) {
        buf = func_0030A220(buf);
    }
    return buf;
}

#endif
