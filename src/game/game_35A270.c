#include "common.h"
#include "game/script.h"
#include "game/battle.h"

/* The last script command handlers of the table at D_00417200 (the run that ends here starts
 * at func_00343AF0; docs/units.md): two battle-screen text boxes and six that only return 1.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {
/* Message functions declared per unit (game/message.h says why); the definitions take s32. */
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, s32 n, s32 *size);
/* View: game_309F50 defines it with an s32 value (protos1 ruling). */
void func_0030A2E0(UnkTextBuf *buf, u16 value);


void *func_0014F420(u32 size);
void func_00349E60(UnkTextBuf *pkt, s32 x, s32 y, s32 w, s32 h);

s32 func_0035A270(UnkTextBuf *pkt, UnkTextBuf *text);
s32 func_0035A3A0(UnkTextBuf *pkt, UnkTextBuf *text);
s32 func_0035A580(void);
s32 func_0035A590(void);
s32 func_0035A5A0(void);
s32 func_0035A5B0(void);
s32 func_0035A5C0(void);
s32 func_0035A5D0(void);
/* unit prototypes end */
}

/* Draws a box sized to message 0x400 of group 6 and centres the message in it. */
s32 func_0035A270(UnkTextBuf *pkt, UnkTextBuf *text) {
    UnkTextWindow *mem = (UnkTextWindow *)func_0014F420(0x1A64);
    UnkTextWindow *font = mem;
    s32 width;
    s32 boxWidth;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x20);
    }
    width = (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->msgs, 6, 0x400, 0), 0);
    boxWidth = (width + 0x47) / 8 * 8;
    func_00349E60(pkt, 0x140 - boxWidth / 2, 0, boxWidth, 0x30);
    func_0030A2E0(pkt, 0x140 - width / 2);
    func_0030A2E0(pkt, 0);
    func_0030B830(text, 6, 0x400, 0);
    func_0030C4F0(font, 1);
    return 1;
}

/* Two lines: message 0x402 of group 6, then message D_0048FDB4 of group 2 followed by
 * message 0x404 of group 6; the box takes the wider line. */
#ifdef NON_MATCHING
s32 func_0035A3A0(UnkTextBuf *pkt, UnkTextBuf *text) {
    UnkTextWindow *mem = (UnkTextWindow *)func_0014F420(0x1A64);
    UnkTextWindow *font = mem;
    s32 id;
    u16 width1;
    u16 width2;
    u16 width;
    s32 box;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x20);
    }
    id = D_0048FD40.regs[0].hu;
    width1 = func_0030EBA0(font, func_0030BEF0(D_004FDFD0->msgs, 6, 0x402, 0), 0);
    width2 = func_0030EBA0(font, func_0030BEF0(D_004FDFD0->msgs, 2, id, 0), 0);
    width2 = width2 + (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->msgs, 6, 0x404, 0), 0);
    width = width2 < width1 ? width1 : width2;
    box = (width + 0x47) / 8 * 8;
    func_00349E60(pkt, 0x140 - box / 2, 0, box, 0x50);
    func_0030A2E0(pkt, 0x140 - width1 / 2);
    func_0030B830(text, 2, id, 0);
    func_0030A2E0(pkt, 0x140 - width2 / 2);
    func_0030C4F0(font, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035A3A0);
#endif

s32 func_0035A580(void) {
    return 1;
}

s32 func_0035A590(void) {
    return 1;
}

s32 func_0035A5A0(void) {
    return 1;
}

s32 func_0035A5B0(void) {
    return 1;
}

s32 func_0035A5C0(void) {
    return 1;
}

s32 func_0035A5D0(void) {
    return 1;
}
