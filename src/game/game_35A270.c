#include "common.h"
#include "game/script.h"
#include "game/battle.h"

/* The last script command handlers of the table at g_battle_screen_ops (the run that ends here starts
 * at script_op_player0_name_box; docs/units.md): two battle-screen text boxes and six that only return 1.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {
/* Message functions declared per unit (game/message.h says why); the definitions take s32. */
u8 *msg_get(MsgTable *table, s32 group, s32 n, s32 *size);
/* View: game_30A050 defines it with an s32 value (protos1 ruling). */
void msg_buf_put_u16(MsgBuf *buf, u16 value);


void *operator_new(u32 size);
void packet_put_box(MsgBuf *pkt, s32 x, s32 y, s32 w, s32 h);

s32 func_0035A270(MsgBuf *pkt, MsgBuf *text);
s32 func_0035A3A0(MsgBuf *pkt, MsgBuf *text);
s32 script_op_nop_417200_154(void);
s32 script_op_nop_417200_155(void);
s32 script_op_nop_417200_156(void);
s32 script_op_nop_417200_157(void);
s32 script_op_nop_417200_158(void);
s32 script_op_nop_417200_159(void);
/* unit prototypes end */
}

/* Draws a box sized to message 0x400 of group 6 and centres the message in it. */
s32 func_0035A270(MsgBuf *pkt, MsgBuf *text) {
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    s32 width;
    s32 boxWidth;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x20);
    }
    width = (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 6, 0x400, 0), 0);
    boxWidth = (width + 0x47) / 8 * 8;
    packet_put_box(pkt, 0x140 - boxWidth / 2, 0, boxWidth, 0x30);
    msg_buf_put_u16(pkt, 0x140 - width / 2);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_msg(text, 6, 0x400, 0);
    msg_window_delete(font, 1);
    return 1;
}

/* Two lines: message 0x402 of group 6, then message D_0048FDB4 of group 2 followed by
 * message 0x404 of group 6; the box takes the wider line. */
s32 func_0035A3A0(MsgBuf *pkt, MsgBuf *text) {
    s32 id;
    u16 width1;
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    u16 width2;
    u16 width;
    s32 box;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x20);
    }
    id = g_script_data.regs[0].hu;
    width1 = (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 6, 0x402, 0), 0);
    width2 = (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 2, id, 0), 0);
    width2 += (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 6, 0x404, 0), 0);
    width = width2 < width1 ? width1 : width2;
    box = (width + 0x47) / 8 * 8;
    packet_put_box(pkt, 0x140 - box / 2, 0, box, 0x50);
    msg_buf_put_u16(pkt, 0x140 - width1 / 2);
    msg_buf_put_msg(text, 2, id, 0);
    msg_buf_put_u16(pkt, 0x140 - width2 / 2);
    msg_window_delete(font, 1);
    return 1;
}

s32 script_op_nop_417200_154(void) {
    return 1;
}

s32 script_op_nop_417200_155(void) {
    return 1;
}

s32 script_op_nop_417200_156(void) {
    return 1;
}

s32 script_op_nop_417200_157(void) {
    return 1;
}

s32 script_op_nop_417200_158(void) {
    return 1;
}

s32 script_op_nop_417200_159(void) {
    return 1;
}
