#ifndef GAME_MESSAGE_H
#define GAME_MESSAGE_H

#include "common.h"

/* Messages, byte streams, text windows and glyph sets (docs/game-engine.md, "Messages and text
 * windows"). The functions are game_30A050's; their prototypes here use that unit's types. */

struct GlyphUnitList;

/* A compiled text line (0x404 bytes, msg_line_init constructs, msg_line_delete is the deleting
 * destructor): msg_line_compile compiles message bytes into data from `start`. */
typedef struct MsgLine {
    /* 0x000 */ u8 data[0x400];
    /* 0x400 */ u16 end;
    /* 0x402 */ u16 start;
} MsgLine;

/* A byte stream (0x1210 bytes, msg_buf_init constructs, msg_buf_delete is the deleting
 * destructor): read position at 0x00, write position at 0x04. The battle screens build their
 * command packets in them (game_341B00) and the script opcodes fill the battle manager's
 * text buffers with them (game_2F9AF0). */
typedef struct MsgBuf {
    /* 0x0000 */ s32 readPos;
    /* 0x0004 */ s32 writePos;
    /* 0x0008 */ s32 savedPos;
    /* 0x000C */ s32 unk0C;
    /* 0x0010 */ u8 data[0x1200];
} MsgBuf;

/* The glyph set of a text window (0x4C bytes, msg_glyphs_init constructs, msg_glyphs_delete is the
 * deleting destructor). */
typedef struct GlyphSet {
    /* 0x00 */ struct GlyphUnitList *list; /* the layer units showing the glyphs */
    /* 0x04 */ void *unk04;
    /* 0x08 */ u8 *image;
    /* 0x0C */ s32 headerSize;
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 used; /* glyph records filled (msg_glyphs_add_glyph); the page wait grows with it */
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ char pad28[0x18];
    /* 0x40 */ f32 width;  /* msg_glyph_place */
    /* 0x44 */ f32 height;
    /* 0x48 */ u16 columns;
    /* 0x4A */ u16 rows;
} GlyphSet;

/* A text window (0x1A64 bytes, msg_window_init constructs, msg_window_delete is the deleting
 * destructor). battle_mgr_get_panel returns the window of an object of the battle manager. */
typedef struct MsgWindow {
    /* 0x0000 */ MsgLine line;
    /* 0x0404 */ MsgLine line2;
    /* 0x0808 */ GlyphSet *glyphs;
    /* 0x080C */ MsgBuf buf;
    /* 0x1A1C */ u32 flags;
    /* 0x1A20 */ s16 x;
    /* 0x1A22 */ s16 y;
    /* 0x1A24 */ char pad1A24[4];
    /* 0x1A28 */ s16 textX; /* where the text starts: x, y at layout (msg_window_set_text), 0 at reset */
    /* 0x1A2A */ s16 textY; /* msg_window_center_y when flags & 8 (centred) */
    /* 0x1A2C */ s16 width;
    /* 0x1A2E */ s16 height;
    /* 0x1A30 */ u16 scaleX; /* 0x100 at creation */
    /* 0x1A32 */ u16 scaleY;
    /* 0x1A34 */ f32 lineScale;  /* the largest glyph scale on the line (codes 0x1B, 0x1C; msg_text_height) */
    /* 0x1A38 */ f32 glyphScale; /* scale of the next glyphs, code 0x1B sets it (value / 10) */
    /* 0x1A3C */ f32 timer; /* msg_window_wait_page advances it by the frame time */
    /* 0x1A40 */ f32 timerMax; /* msg_window_wait_page stops the timer at the larger of this and 30 */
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
    /* 0x1A51 */ u8 style;  /* code 0x18: bits 0-1; bit 0 picks the second size table (msg_window_draw_glyphs) */
    /* 0x1A52 */ u8 colour; /* code 0x18: bits 2-4; the glyphs' palette row (msg_glyphs_add_glyph) */
    /* 0x1A53 */ char pad1A53[1];
    /* 0x1A54 */ u8 b54_0 : 1;
    /* 0x1A54 */ u8 b54_1 : 1;
    /* 0x1A55 */ char pad1A55[0xF];
} MsgWindow;

/* A message group's entry, passed by value (the constructor msg_table_init runs an empty loop
 * over the 64 of them: an inline constructor that does nothing). The callers of msg_group_load
 * build it as flag << 24 | group << 16 | file number (game_2F9AF0, game_2E7D50). */
class MsgGroupInfo {
public:
    MsgGroupInfo() {}
    /* 0x00 */ s32 value;
};

/* The message table (0x430C bytes, msg_table_init constructs, msg_table_delete is the deleting
 * destructor) at 0x3884 of the battle manager: 64 message groups with their sizes and 64 text
 * windows. */
typedef struct MsgTable {
    /* 0x000 */ u8 *groups[64];
    /* 0x100 */ MsgGroupInfo infos[64];
    /* 0x200 */ MsgWindow *windows[64];
    /* 0x300 */ char pad300[8];
    /* 0x308 */ void *font; /* glyph bitmaps, 0x9C bytes a glyph at 2 bits a pixel (msg_glyphs_add_glyph) */
    /* 0x30C */ u8 glyphSizes[2][0x1000][2]; /* per glyph code: width (scaleX), then the height
                                             * (scaleY); msg_table_scale_glyphs fills them */
} MsgTable;

extern "C" {

/* Byte streams. */
MsgBuf *msg_buf_init(MsgBuf *buf);
MsgBuf *msg_buf_delete(MsgBuf *buf, s32 flags);
void msg_buf_clear(MsgBuf *buf);
/* msg_buf_put_u16 (puts 16 bits) is declared by each unit: the definition takes an s32, its
 * callers a u16. */
void msg_buf_put_u32(MsgBuf *buf, u64 value);
void msg_buf_put_number(MsgBuf *buf, s8 base, u64 value, u16 flags);
void msg_buf_put_number_marked(MsgBuf *buf, s8 base, u64 value, u16 flags, u16 mark);
void msg_buf_put_digits(MsgBuf *buf, u64 value, u16 flags);
void msg_buf_put_digits_marked(MsgBuf *buf, u64 value, u16 flags, u16 mark);
void msg_buf_put_number_capped(MsgBuf *buf, s64 value, u16 flags, s32 mark);
void func_0030AC60(MsgBuf *buf, u64 value, u16 flags);
u16 msg_buf_get_u16(MsgBuf *buf);
void msg_buf_put_text(MsgBuf *buf, u8 *src);
/* The callers pass a fourth argument (0) that the body does not read. */
void msg_buf_put_msg(MsgBuf *buf, s32 group, s32 n, s32 unused);
void msg_buf_put_pos(MsgBuf *buf, s32 xArg, s32 yArg);
void msg_buf_put_style(MsgBuf *buf, u16 style);
void msg_buf_put_end(MsgBuf *buf);
u8 *msg_buf_skip_msg(MsgBuf *buf);

/* The message table. msg_group_load (copies a group in) and msg_get (msg_get, message `n`
 * of a group) are declared by each unit: game_30A050 defines them with an MsgGroupInfo and an s32
 * `n`; game_2F9AF0 passes a 4-byte union and game_2F8650 and game_2F9AF0 a u16 `n` (a u16
 * definition is not byte-identical). So are battle_find_free_obj, script_resolve_ref and script_set_ref (game_2F8650 narrows to u8). */
MsgTable *msg_table_init(MsgTable *table);
MsgTable *msg_table_delete(MsgTable *table, s32 flags);
MsgWindow *msg_window_create(MsgTable *table, s32 index, s32 width, s32 height);
void msg_table_scale_glyphs(MsgTable *table, MsgWindow *win);
void msg_window_remove(MsgTable *table, s32 index);
void msg_group_free(MsgTable *table, s32 group);
void msg_windows_update(MsgTable *table);

/* Text windows. */
MsgWindow *msg_window_init(MsgWindow *win, s32 width, s32 height);
MsgWindow *msg_window_delete(MsgWindow *win, s32 flags);
void msg_window_reset(MsgWindow *win);
void msg_window_set_text(MsgWindow *win, u8 *text);
s32 msg_is_end(u8 *p);
void msg_window_draw_glyphs(MsgWindow *win);
void msg_window_update(MsgWindow *win);
s32 msg_window_at_line_end(MsgWindow *win);
s32 msg_window_wait_page(MsgWindow *win, s32 reset);
s32 func_0030EB60(MsgWindow *win);
s32 func_0030EB80(MsgWindow *win);
s32 msg_line_width(MsgWindow *win, u8 *p, u8 **end);
s32 msg_text_width(MsgWindow *win, u8 *p);
s32 msg_text_height(MsgWindow *win, u8 *p);
s32 msg_line_length(MsgWindow *win, u8 *p);
s32 msg_window_center_x(MsgWindow *win);
s32 msg_window_center_y(MsgWindow *win);
void msg_window_resize(MsgWindow *win, s32 width, s32 height);

/* Text lines. */
MsgLine *msg_line_init(MsgLine *line);
MsgLine *msg_line_delete(MsgLine *line, s32 flags);
void msg_line_clear(MsgLine *line);
s32 msg_line_compile(MsgLine *line, u8 *src);
void msg_line_layout(MsgLine *line, s32 index, u8 *p, MsgBuf *buf);

/* Glyph sets (the layer-unit ones are declared in game_30A050). */
GlyphSet *msg_glyphs_init(GlyphSet *set, s32 width, s32 height);
GlyphSet *msg_glyphs_delete(GlyphSet *set, s32 flags);
void msg_glyphs_clear(GlyphSet *set);
void msg_glyphs_show(GlyphSet *set, u8 on);
void msg_window_place_glyphs(MsgWindow *win);

void *operator_new(u32 size);
void packet_put_box(MsgBuf *pkt, s32 x, s32 y, s32 w, s32 h);
void msg_buf_put_signed_number(MsgBuf *buf, s32 tag, s32 value);

}

/* A new byte stream: `new MsgBuf` written out (shared by game_39B9F0 and
 * game_2E7D50). */
static inline MsgBuf *UnkTextBuf_create(void) {
    MsgBuf *buf = (MsgBuf *)operator_new(0x1210);

    if (buf != NULL) {
        buf = msg_buf_init(buf);
    }
    return buf;
}

#endif
