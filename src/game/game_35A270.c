#include "common.h"

/* The last script command handlers of the table at D_00417200 (the run that ends here starts
 * at func_00343AF0; docs/units.md): two battle-screen text boxes and six that only return 1.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A command packet (game_341B00): bytes from 0x10, read at readPos and written at writePos. */
typedef struct UnkPacket {
    /* 0x00 */ s32 readPos;
    /* 0x04 */ s32 writePos;
    /* 0x08 */ char pad08[8];
    /* 0x10 */ u8 data[1];
} UnkPacket;

/* The battle manager at D_004FDFD0 (game_300F70): only the member this file reads. */
typedef struct UnkBattleMgr {
    /* 0x0000 */ char pad0000[0x3884];
    /* 0x3884 */ void *unk3884;
} UnkBattleMgr;

extern "C" {

extern u16 D_0048FDB4;
extern UnkBattleMgr *D_004FDFD0;

void *func_0014F420(u32 size);
void func_0030A2E0(UnkPacket *pkt, u16 value);
void func_0030B830(UnkPacket *pkt, s32 group, s32 n, s32 arg3);
char *func_0030BEF0(void *table, s32 group, s32 n, s32 arg3);
void *func_0030C410(void *font, s32 w, s32 h);
void func_0030C4F0(void *font, s32 flags);
s32 func_0030EBA0(void *font, const char *text, s32 arg2);
void func_00349E60(UnkPacket *pkt, s32 x, s32 y, s32 w, s32 h);

s32 func_0035A270(UnkPacket *pkt, UnkPacket *text);
s32 func_0035A3A0(UnkPacket *pkt, UnkPacket *text);
s32 func_0035A580(void);
s32 func_0035A590(void);
s32 func_0035A5A0(void);
s32 func_0035A5B0(void);
s32 func_0035A5C0(void);
s32 func_0035A5D0(void);
/* unit prototypes end */
}

/* Draws a box sized to message 0x400 of group 6 and centres the message in it. */
s32 func_0035A270(UnkPacket *pkt, UnkPacket *text) {
    void *mem = func_0014F420(0x1A64);
    void *font = mem;
    s32 width;
    s32 boxWidth;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x20);
    }
    width = (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 6, 0x400, 0), 0);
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
s32 func_0035A3A0(UnkPacket *pkt, UnkPacket *text) {
    void *mem = func_0014F420(0x1A64);
    void *font = mem;
    u16 id;
    u16 width1;
    u16 width2;
    s32 width;
    s32 box;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x20);
    }
    id = D_0048FDB4;
    width1 = func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 6, 0x402, 0), 0);
    width2 = func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 2, id, 0), 0);
    width2 = width2 + (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 6, 0x404, 0), 0);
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
