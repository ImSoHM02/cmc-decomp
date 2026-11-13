#include "common.h"
#include "game/script.h"
#include "game/battle.h"
#include "string.h"
#include "game/options.h"
#include "alchemy/igVisualContext.h"

/* Event-script opcode handlers for the battle screen's message panels and sounds
 * (docs/game-engine.md, "Event scripts"). Compiled as C++, so the func_XXXXXXXX names are
 * declared extern "C" below. */

typedef struct UnkColor {
    u8 r, g, b, a;
} UnkColor;


/* The game's main object at D_00486518 (view). */
typedef struct UnkGame {
    /* 0x00000 */ char pad00000[0x94];
    /* 0x00094 */ igVisualContext *unk94;
    /* 0x00098 */ char pad00098[0x183DC];
    /* 0x18474 */ s32 unk18474;
} UnkGame;

/* A message file's key, passed by value: group and flag bits over the file number (game_309F50
 * takes it as its UnkMsgInfo). */
typedef union UnkMsgKey {
    u32 value;
} UnkMsgKey;

extern "C" {
/* Views of game/message.h functions (protos1 ruling): game_309F50 defines func_0030BE00 with
 * (UnkMsgTable *, s32, void *, u32, UnkMsgInfo) and func_0030BEF0 with an s32 `n`. */
void func_0030BE00(UnkMsgTable *msgs, u8 page, void *data, s32 size, UnkMsgKey key);
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, u16 n, s32 *size);
/* View: game_309F50 defines it with an s32 value (protos1 ruling). */
void func_0030A2E0(UnkTextBuf *buf, u16 value);

/* Handlers of the multi-step opcodes, one per step (D_0048FDA1). */
extern s32 (*jtbl_00416200[])(void);
extern s32 (*jtbl_00416280[])(void);
extern s32 (*jtbl_004162C0[])(void);
extern s32 (*jtbl_004162D0[])(void);

extern UnkGame *D_00486518;
extern u16 D_0048FF2E[];
extern s32 D_0049BB70;
/* A ring of 64 queued commands (D_0049BD90 to D_0049BE90): count and read pointer. */
extern u8 D_0049BD87;
extern u32 *D_0049BD8C;
extern u32 D_0049BD90[];
extern u32 D_0049BE90[];
/* The script's variables. */
extern s32 *D_004935B0;
extern f32 D_0049BB78;
extern f32 D_0049339C;
extern u16 D_00486672;
extern u16 D_00486676;
extern u16 D_00486678;
extern u16 D_004867CA;
extern u16 D_004867CE;
extern u16 D_004867D0;
s32 func_002F9AF0(void); s32 func_002F9B00(void); s32 func_002F9B30(void); s32 func_002F9D20(void);
s32 func_002F9E70(void); s32 func_002F9EE0(void); s32 func_002FA000(void); s32 func_002FA2B0(void);
s32 func_002FA350(void); s32 func_002FA3D0(void); s32 func_002FA430(void); s32 func_002FA490(void);
s32 func_002FA4A0(void); s32 func_002FA4B0(void); s32 func_002FA4C0(void); s32 func_002FA4D0(void);
s32 func_002FA4E0(void); s32 func_002FA6B0(void); s32 func_002FA6D0(void); s32 func_002FA720(void);
s32 func_002FA870(void); s32 func_002FA910(void); s32 func_002FACC0(void); s32 func_002FAD40(void);
s32 func_002FAD90(void); s32 func_002FAE70(void); s32 func_002FB000(void); s32 func_002FB070(void);
s32 func_002FB0C0(void); s32 func_002FB390(void); s32 func_002FB3E0(void); s32 func_002FB440(void);
s32 func_002FB4A0(void); s32 func_002FB520(void); s32 func_002FB5F0(void); s32 func_002FB620(void);
s32 func_002FB710(void); s32 func_002FB770(void); s32 func_002FB7D0(void); s32 func_002FB830(void);
s32 func_002FB840(void); s32 func_002FB850(void); s32 func_002FB860(void); s32 func_002FB870(void);
s32 func_002FB930(void); s32 func_002FB9F0(void); s32 func_002FBAD0(void); s32 func_002FBAE0(void);
s32 func_002FBAF0(void); s32 func_002FBB00(void); s32 func_002FBB10(void); s32 func_002FBB20(void);
s32 func_002FBB50(void); s32 func_002FBC00(void); s32 func_002FBC70(void); s32 func_002FBD00(void);
s32 func_002FBD30(void); s32 func_002FBD90(void); s32 func_002FBDC0(void); s32 func_002FBEE0(void);
s32 func_002FBEF0(void); s32 func_002FBF10(void); s32 func_002FBF30(void); s32 func_002FBFB0(void);

void func_0014F610(void *p);
s32 func_002B16C0(s32 group, s32 file);
s32 func_002B17D0(s32 arg0, s32 arg1, s32 arg2);
void *func_002B1EA0(s32 handle);
s32 func_002B1F30(s32 handle);
s32 func_002FF960(void);
void func_002FFAC0(void);
s32 func_00318890(u16 flag);
void func_00318810(u16 flag);
void func_00378140(u8 side, u8 a, u8 b, u8 c, u16 d, u16 e, u16 f, u16 g, s32 h);
void func_003782D0(u8 side, u16 x, u16 y, UnkColor *color);
void func_00378300(u8 side, s32 channel, u16 value);
void func_00378280(u8 side);
s32 func_002B75F0(s32 range);
s32 func_002DE5B0(s32 arg0, s32 arg1);
void *func_0014F420(u32 size);
void func_00306350(UnkBattleObj *obj);
void func_002A9A00(u8 arg0, u16 arg1);
s32 func_002A9B80(void);
s32 func_002A97E0(void);
void func_002A9900(void);
void func_002F1610(void);
void func_003200A0(s32 arg0, UnkColor *color, s32 time, s32 arg3);
void func_0033C380(void);
void func_0033C3D0(void);
void func_0036EB00(void);
void func_0036EB50(void);

}

/* Side i's text buffer, created on first use (`new` written out, game1 ruling). */
inline UnkTextBuf *UnkBattleMgr_text(s32 i) {
    UnkTextBuf *text = D_004FDFD0->texts[i];

    if (text != NULL) {
        return text;
    }
    text = (UnkTextBuf *)func_0014F420(0x1210);
    if (text != NULL) {
        text = func_0030A220(text);
    }
    D_004FDFD0->texts[i] = text;
    return text;
}

s32 func_002F9AF0(void) {
    return 1;
}

s32 func_002F9B00(void) {
    return jtbl_00416200[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
/* Two-step opcode (step D_0048FD90): loads message file op[3..2] of group op[1] and gives it to
 * the message table as page op[0] & 0x7F. A file number with bit 15 set is relative to
 * D_0048FF24. Skipped when bit 5 of D_00493371 is set. */
s32 func_002F9B30(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 page = op[0] & 0x7F;
    u8 flag = op[0] & 0x80;
    u8 group = op[1];
    u16 file = (op[3] << 8) | op[2];
    void *data;
    s32 size;
    UnkMsgKey key;

    if (file & 0x8000) {
        file = (file & 0x7FFF) + D_0048FDE0.vars.unk144;
    }
    switch (D_0048FD40.step) {
    case 0:
        if (D_00493370.skipText) {
            D_0048FD40.pos += 4;
            return 1;
        }
        D_0049BB70 = func_002B17D0(0, group, file);
        if ((u8)page >= 0x10 && (u8)page < 0x1A) {
            D_0048FF2E[(u8)page] = file;
        }
        D_0048FD40.step++;
        break;
    case 1:
        if (func_002B1F30(D_0049BB70) == 0) {
            break;
        }
        size = func_002B16C0(group, file);
        data = func_002B1EA0(D_0049BB70);
        key.value = (flag << 24) | (group << 16) | file;
        func_0030BE00(D_004FDFD0->msgs, page, data, size, key);
        if (data != NULL) {
            func_0014F610(data);
        }
        D_0048FD40.pos += 4;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002F9B30);
#endif

#ifdef NON_MATCHING
/* Shows message op[2..1] >> 6 of group op[1] & 0x3F in panel op[0] at (x, y). */
s32 func_002F9D20(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 x = (s16)(op[3] | (op[4] << 8));
    s32 y = (s16)(op[5] | (op[6] << 8));
    s32 group = op[1] & 0x3F;
    u16 n = (u16)((op[2] << 8) | op[1]) >> 6;
    s32 speed = op[7];
    s32 flags = (u16)(op[8] | (op[9] << 8));
    s32 idx = op[0];
    UnkTextWindow *panel;

    if (D_00493370.skipText) {
        D_0048FD40.pos += 10;
        return 1;
    }
    panel = D_004FDFD0->msgs->windows[idx];
    panel->x = x;
    panel->y = y;
    if (!(panel->flags & 0x800000)) {
        panel->speed = speed;
    }
    panel->flags |= flags;
    func_0030C5D0(panel, func_0030BEF0(D_004FDFD0->msgs, group, n, NULL));
    D_0048FD40.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002F9D20);
#endif

s32 func_002F9E70(void) {
    func_0030A2A0(&D_004FDFD0->msgs->windows[D_0048FD40.code[D_0048FD40.pos]]->buf);
    D_0048FD40.pos += 1;
    return 1;
}

/* Adds to panel op[0]'s text: a byte (op[1] 0), a 16-bit value (1) or a 32-bit value (2). */
s32 func_002F9EE0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkTextWindow *panel = D_004FDFD0->msgs->windows[op[0]];

    switch (op[1]) {
    case 0:
        panel->buf.data[panel->buf.writePos++] = op[2];
        D_0048FD40.pos += 3;
        break;
    case 1:
        func_0030A2E0(&panel->buf, (op[3] << 8) | op[2]);
        D_0048FD40.pos += 4;
        break;
    case 2:
        func_0030A320(&panel->buf, (u32)((op[5] << 24) | (op[4] << 16) | (op[3] << 8) | op[2]));
        D_0048FD40.pos += 6;
        break;
    }
    return 1;
}

#ifdef NON_MATCHING
/* Two-step opcode (step D_0048FD90): waits for panel op[0] to finish its text. Step 0 also
 * turns the queued 0x0C commands after the first into 0x0F ones once the panel's text is out,
 * and sets bit 0 of the panel's byte 0x1A54 when flag 0x48C is set, func_002FF960 returns 0 and
 * the panel's 0x1A3C is above 190. Step 1 waits until no 0x0C command is queued. Returns 0x81
 * when done. */
s32 func_002FA000(void) {
    UnkTextWindow *panel = D_004FDFD0->msgs->windows[D_0048FD40.code[D_0048FD40.pos]];
    u32 *p;
    s32 i;
    u8 n;

    switch (D_0048FD40.step) {
    case 0:
        if (D_00493370.skipText) {
            D_0048FD40.pos++;
            return 1;
        }
        if (func_0030C740(panel->line.data)) {
            D_0048FD40.pos++;
            return 0x81;
        }
        if (func_0030E8B0(panel, 0)) {
            D_0049D6A8.unk00 = 0;
            D_0049D6A8.unk04 = 1;
            if (D_0049BD87 != 0) {
                p = D_0049BD8C + 1;
                if (p == D_0049BE90) {
                    p = D_0049BD90;
                }
                for (i = 0; i < D_0049BD87 - 1; i++) {
                    if ((*p & 0xFF000000) == 0x0C000000) {
                        *p = 0x0F000000;
                    }
                    p++;
                    if (p == D_0049BE90) {
                        p = D_0049BD90;
                    }
                }
            }
            func_002FFAC0();
            D_0048FD40.step++;
        }
        if (func_00318890(0x48C) && !func_002FF960() && !(panel->timer <= 190.0f)) {
            panel->b54_0 = 1;
        }
        break;
    case 1:
        if (D_0049BD87 == 0) {
            D_0048FD40.pos++;
            return 0x81;
        }
        p = D_0049BD8C;
        n = D_0049BD87;
        for (i = 0; i < n; i++) {
            if ((*p & 0xFF000000) == 0x0C000000) {
                break;
            }
            p++;
            if (p == D_0049BE90) {
                p = D_0049BD90;
            }
        }
        if (i == n) {
            D_0048FD40.pos++;
            return 0x81;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FA000);
#endif

/* Sets (op[1] != 0) or masks (op[1] == 0) panel op[0]'s flags with the 32-bit op[2..5]. */
s32 func_002FA2B0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkTextWindow *panel = D_004FDFD0->msgs->windows[op[0]];
    u32 mask = op[2] | ((op[3] << 8) | ((op[5] << 24) | (op[4] << 16)));

    if (op[1] != 0) {
        mask |= panel->flags;
    } else {
        mask &= panel->flags;
    }
    panel->flags = mask;
    D_0048FD40.pos += 6;
    return 1;
}

/* Moves panel op[0] to (op[2..1], op[4..3]). */
s32 func_002FA350(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkTextWindow *panel = D_004FDFD0->msgs->windows[op[0]];
    s16 x = (op[2] << 8) | op[1];
    s16 y = (op[4] << 8) | op[3];

    panel->x = x;
    panel->y = y;
    D_0048FD40.pos += 5;
    return 1;
}

s32 func_002FA3D0(void) {
    func_0030C580(D_004FDFD0->msgs->windows[D_0048FD40.code[D_0048FD40.pos]]);
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002FA430(void) {
    func_0030BEA0(D_004FDFD0->msgs, D_0048FD40.code[D_0048FD40.pos]);
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002FA490(void) {
    return 1;
}

s32 func_002FA4A0(void) {
    return 1;
}

s32 func_002FA4B0(void) {
    return 1;
}

s32 func_002FA4C0(void) {
    return 1;
}

s32 func_002FA4D0(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Multi-step opcode (step D_0048FD90): waits until panel op[0]'s current character is 0x1E or
 * 0x1F, then counts down op[2..1] (D_0049BB78, by D_0049339C per frame), then hides the panel's
 * cursor and sets bit 2 of object op[0]'s flags. Skipped when bit 2 of D_00493370 is set. */
s32 func_002FA4E0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkTextWindow *panel = D_004FDFD0->msgs->windows[op[0]];
    UnkBattleObj *obj = D_004FDFD0->objs[op[0]];
    s32 c;

    switch (D_0048FD40.step) {
    case 0:
        if (D_00493370.skipWait) {
            D_0048FD40.pos += 3;
            return 1;
        }
        c = panel->line2.data[panel->line2.start];
        if (c == 0x1F || c == 0x1E) {
            D_0049BB78 = (s16)((op[2] << 8) | op[1]);
            func_00318810(0x4B4);
            D_0048FD40.step++;
        }
        break;
    case 1:
        if (D_00493370.skipWait) {
            D_0048FD40.pos += 3;
            return 1;
        }
        if (D_0049BB78 < 0.0f) {
            panel->bit7 = 0;
            obj->flags |= 4;
            D_0048FD40.step++;
        }
        D_0049BB78 -= D_0049339C;
        break;
    case 2:
        D_0048FD40.step++;
        break;
    case 3:
        D_0048FD40.pos += 3;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FA4E0);
#endif

s32 func_002FA6B0(void) {
    D_0048FD40.pos += 1;
    return 1;
}

/* Calls the handler for the current sub-opcode (D_0048FDA1); the table is a local copy of
 * D_00416240, which is in the data the image keeps as assembly. */
s32 func_002FA6D0(void) {
    s32 (*handlers[8])(void) = {
        func_002FA720, func_002FA870, func_002FA910, func_002FACC0,
        func_002FAD40, func_002FAD90, func_002FAE70, func_002FB000,
    };

    return handlers[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
/* Sets up side op[0]'s display from op[1..11] and resets its five channels. */
s32 func_002FA720(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 side = op[0];

    func_00378140(side, op[1], op[2], op[3], (op[5] << 8) | op[4], (op[7] << 8) | op[6],
                  (op[9] << 8) | op[8], (op[11] << 8) | op[10], 1);
    D_00486672 = 0xF0;
    D_00486676 = 0x1E;
    D_00486678 = 4;
    D_004867CA = 0xF0;
    D_004867CE = 0x1E;
    D_004867D0 = 4;
    func_00378300(side, 0, 0xFFFF);
    func_00378300(side, 1, 0xFFFF);
    func_00378300(side, 2, 0);
    func_00378300(side, 3, 0xFFFF);
    func_00378300(side, 4, 0xFFFF);
    D_0048FD40.pos += 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FA720);
#endif

#ifdef NON_MATCHING
s32 func_002FA870(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkColor color;

    color.r = op[5];
    color.g = op[6];
    color.b = op[7];
    color.a = op[8];
    func_003782D0(op[0], (op[2] << 8) | op[1], (op[4] << 8) | op[3], &color);
    D_0048FD40.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FA870);
#endif

#ifdef NON_MATCHING
typedef struct UnkPadState {
    /* 0x000 */ char pad000[0x100];
    /* 0x100 */ u16 held;
    /* 0x102 */ u16 pressed;
} UnkPadState;
typedef struct UnkFlagsObj UnkFlagsObj;
extern "C" UnkFlagsObj D_00486550;
extern "C" UnkPadState *D_00486810;
extern "C" void func_002AB330(UnkFlagsObj *obj, s32 value);
extern "C" void func_00378330(s32 side, s32 i);
extern "C" void func_00378390(u8 side);
extern "C" void func_00378830(u8 side);
extern "C" void func_00378C20(u8 side);
/* Multi-step opcode: marks object op[0] (bit 2 of its flags) on the first step, then follows
 * the pad: op[2..1] says which buttons count. Returns 1 past the operands when the side's
 * value changed or a counted button is held, 0x81 after a jump by op[4..3] or op[6..5]. */
s32 func_002FA910(void) {
    UnkBattleSide *rec;
    u8 *code;
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 side = op[0];
    UnkBattleObj *obj;
    u16 value;
    u16 mask;
    s32 pressed;

    obj = D_004FDFD0->objs[side];
    rec = D_004FDFD0->sides[side];
    value = rec->unk0A;
    code = D_0048FD40.code;
    mask = op[2] << 8 | op[1];

    if (D_0048FD40.step == 0) {
        obj->flags |= 4;
        D_0048FD40.step++;
    }
    func_002AB330(&D_00486550, mask & 0x1F);
    if (D_00493370.skipWait) {
        D_0048FD40.pos = (s16)(op[6] << 8 | op[5]);
        D_0048FD40.pos += 5;
        return 1;
    }
    pressed = D_00486810->pressed;
    if (pressed & 0xF0) {
        if (mask & 0x20) {
            func_00378830(side);
            if (value != rec->unk0A) {
                D_0048FD40.pos += 7;
                return 1;
            }
        } else {
            if (mask & 0x800) {
                func_00378C20(side);
            } else {
                func_00378390(side);
            }
            if ((mask & 0x8000) && value != rec->unk0A) {
                D_0048FD40.pos += 7;
                return 1;
            }
        }
    } else if (pressed & 0x4000) {
        D_0048FD40.pos += (s16)(op[4] << 8 | op[3]);
        D_0048FD40.pos += 3;
        func_00378330(side, 0);
        return 0x81;
    } else if (pressed & 0x2000) {
        D_0048FD40.pos += (s16)(op[6] << 8 | op[5]);
        D_0048FD40.pos += 5;
        if (code != &D_0048FD40.code[D_0048FD40.pos]) {
            func_00378330(side, 1);
        }
        return 0x81;
    } else if ((mask & 0x40) && (pressed & 8)) {
        D_0048FD40.pos += 7;
        return 1;
    } else if ((mask & 0x80) && (pressed & 1)) {
        D_0048FD40.pos += 7;
        return 1;
    }
    if ((mask & 0x100) && (D_00486810->held & 0xC00)) {
        D_0048FD40.pos += 7;
        return 1;
    }
    if ((mask & 0x200) && (D_00486810->held & 0x300)) {
        D_0048FD40.pos += 7;
        return 1;
    }
    if ((mask & 0x400) && (D_00486810->held & 0x9000)) {
        D_0048FD40.pos += 7;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FA910);
#endif

/* Moves the script pointer (not the offset) to the entry of a table of 16-bit offsets picked by
 * the low byte of side op[0]'s u16 at 0x0C (the game loads it with lbu; game_341B00 reads the
 * whole halfword), then jumps to that offset. */
s32 func_002FACC0(void) {
    D_0048FD40.code += (u8)D_004FDFD0->sides[D_0048FD40.code[D_0048FD40.pos]]->base * 2 + 3;
    D_0048FD40.pos = (s16)((D_0048FD40.code[1] << 8) | D_0048FD40.code[0]);
    return 1;
}

s32 func_002FAD40(void) {
    func_00378280(D_0048FD40.code[D_0048FD40.pos]);
    D_0048FD40.pos += 1;
    return 1;
}

/* Sets side op[0]'s channels whose bit is set in op[1], each from the next three bytes. */
s32 func_002FAD90(void) {
    s32 i = 0;
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 side = op[0];
    s32 mask = op[1];

    D_0048FD40.pos += 2;
    do {
        if (mask & (1 << i)) {
            op = &D_0048FD40.code[D_0048FD40.pos];
            func_00378300(side, i, op[0] | (op[1] << 8) | (op[2] << 16));
            D_0048FD40.pos += 3;
        }
        i++;
    } while (i < 5);
    return 1;
}

#ifdef NON_MATCHING
/* Copies a 16-bit field of side op[1] & 0x7F (picked by op[2]) to the script variable op[0],
 * or back to the side when bit 7 of op[1] is set (then redraws the side for fields 2 and 3). */
s32 func_002FAE70(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 *var = &D_004935B0[op[0]];
    s32 store = (op[1] & 0x80) ? 1 : 0;
    s32 side = op[1] & 0x7F;
    u8 which = op[2];
    UnkBattleSide *rec = D_004FDFD0->sides[side];
    s32 size = 0;
    void *field = NULL;

    switch (which) {
    case 0:
        size = 2;
        field = &rec->unk0A;
        break;
    case 1:
        size = 2;
        field = &rec->base;
        break;
    case 2:
        size = 2;
        field = &rec->unk02;
        break;
    case 3:
        field = &rec->unk04;
        size = 2;
        break;
    }
    if (size != 0) {
        if (store) {
            if (field != NULL) {
                memcpy(field, var, size);
            }
        } else {
            *var = 0;
            if (field != NULL) {
                memcpy(var, field, size);
            }
        }
    } else {
        *var = 0;
    }
    if (store && (which == 3 || which == 2)) {
        func_00378140(side, rec->unk02, rec->unk00, rec->unk06, rec->unk18, rec->unk1A, rec->unk08,
                      rec->unk09, 0);
    }
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FAE70);
#endif

s32 func_002FB000(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u16 a = (op[5] << 8) | op[4];
    u16 b = (op[1] << 8) | op[0];
    u16 c = (op[3] << 8) | op[2];

    D_00486672 = a;
    D_00486676 = b;
    D_00486678 = c;
    D_0048FD40.pos += 6;
    return 1;
}

/* Calls the handler for the current sub-opcode (D_0048FDA1); the table is a local copy of
 * D_00416260, which is in the data the image keeps as assembly. */
s32 func_002FB070(void) {
    s32 (*handlers[6])(void) = {
        func_002FB0C0, func_002FB390, func_002FB3E0, func_002FB440, func_002FB4A0, func_002FB520,
    };

    return handlers[D_0048FD40.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FB0C0);

/* Starts the script's timer D_0048FD98 at the signed 16-bit operand. */
s32 func_002FB390(void) {
    D_0048FD40.timer = (s16)((D_0048FD40.code[3] << 8) | D_0048FD40.code[2]);
    D_0048FD40.pos = 4;
    return 1;
}

/* Waits while the timer is below the operand. */
s32 func_002FB3E0(void) {
    if (D_0048FD40.timer < (s16)((D_0048FD40.code[3] << 8) | D_0048FD40.code[2])) {
        return 0x80;
    }
    D_0048FD40.pos = 4;
    return 1;
}

s32 func_002FB440(void) {
    if (!(D_0048FD40.timer < 0.0f)) {
        return func_002DE5B0(0, 2);
    }
    D_0048FD40.pos = 4;
    return 1;
}

s32 func_002FB4A0(void) {
    if (D_0048FD40.timer < (s16)((D_0048FD40.code[3] << 8) | D_0048FD40.code[2])) {
        return func_002DE5B0(0, 4);
    }
    D_0048FD40.pos += 4;
    return 1;
}

#ifdef NON_MATCHING
/* Sets the timer to a random value between the two signed 16-bit operands. */
s32 func_002FB520(void) {
    s16 lo = (D_0048FD40.code[3] << 8) | D_0048FD40.code[2];
    s16 hi = D_0048FD40.code[4] | (D_0048FD40.code[5] << 8);

    if (hi < lo) {
        lo ^= hi;
        hi ^= lo;
        lo ^= hi;
    }
    D_0048FD40.timer = lo + func_002B75F0(hi - lo + 1);
    D_0048FD40.pos = 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FB520);
#endif

s32 func_002FB5F0(void) {
    return jtbl_00416280[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
/* Clears side op[0]'s two text buffers, creating them when missing. */
s32 func_002FB620(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 i = op[0];
    UnkTextBuf *text;

    if (D_004FDFD0->texts[i] == NULL) {
        text = (UnkTextBuf *)func_0014F420(0x1210);
        if (text != NULL) {
            text = func_0030A220(text);
        }
        D_004FDFD0->texts[i] = text;
    } else {
        func_0030A2A0(D_004FDFD0->texts[i]);
    }
    if (D_004FDFD0->texts2[i] == NULL) {
        text = (UnkTextBuf *)func_0014F420(0x1210);
        if (text != NULL) {
            text = func_0030A220(text);
        }
        D_004FDFD0->texts2[i] = text;
    } else {
        func_0030A2A0(D_004FDFD0->texts2[i]);
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FB620);
#endif

s32 func_002FB710(void) {
    func_00306350(D_004FDFD0->objs[D_0048FD40.code[D_0048FD40.pos]]);
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002FB770(void) {
    func_00306350(D_004FDFD0->objs[D_0048FD40.code[D_0048FD40.pos]]);
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002FB7D0(void) {
    D_004FDFD0->objs[D_0048FD40.code[D_0048FD40.pos]]->flags |= 2;
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002FB830(void) {
    return 1;
}

s32 func_002FB840(void) {
    return 1;
}

s32 func_002FB850(void) {
    return 1;
}

s32 func_002FB860(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Adds the byte op[1] to side op[0]'s text. */
s32 func_002FB870(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkTextBuf *text = UnkBattleMgr_text(op[0]);

    text->data[text->writePos++] = op[1];
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FB870);
#endif

#ifdef NON_MATCHING
s32 func_002FB930(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkTextBuf *text = UnkBattleMgr_text(op[0]);

    func_0030A2E0(text, (op[2] << 8) | op[1]);
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FB930);
#endif

#ifdef NON_MATCHING
s32 func_002FB9F0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkTextBuf *text = UnkBattleMgr_text(op[0]);

    func_0030A320(text, (op[4] << 24) | (op[3] << 16) | (op[2] << 8) | op[1]);
    D_0048FD40.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FB9F0);
#endif

s32 func_002FBAD0(void) {
    return 1;
}

s32 func_002FBAE0(void) {
    return 1;
}

s32 func_002FBAF0(void) {
    return 1;
}

s32 func_002FBB00(void) {
    return 1;
}

s32 func_002FBB10(void) {
    return 1;
}

s32 func_002FBB20(void) {
    return jtbl_004162C0[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
s32 func_002FBB50(void) {
    D_00493370.unk1_3 = 1;
    D_00493370.unk1_4 = 0;
    D_00493370.skipText = 0;
    D_00493370.unk1_6 = 0;
    D_00493370.unk1_7 = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FBB50);
#endif

s32 func_002FBC00(void) {
    D_00493370.unk1_3 = 0;
    D_00493370.unk1_4 = 0;
    D_00493370.skipText = 0;
    return 1;
}

s32 func_002FBC70(void) {
    if (!D_00493370.unk1_6) {
        return 1;
    }
    switch (D_0048FD40.step) {
    case 0:
        func_002A9A00(1, 0x3C);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_002A9B80()) {
            return 1;
        }
        break;
    }
    return 0x80;
}

s32 func_002FBD00(void) {
    return jtbl_004162D0[D_0048FD40.args[0]]();
}

s32 func_002FBD30(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    func_002A9A00(op[0], (op[2] << 8) | op[1]);
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_002FBD90(void) {
    return func_002A9B80() != 0 ? 1 : 0x80;
}

#ifdef NON_MATCHING
s32 func_002FBDC0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 time = (u16)((op[6] << 8) | op[5]);
    UnkColor color;

    if (op[0] != 0) {
        D_00486518->unk18474 = 0x80;
        if (time != 0) {
            color.r = op[1];
            color.g = op[2];
            color.b = op[3];
            color.a = 0x80;
            func_003200A0(7, &color, 0, 0);
        }
    } else {
        D_00486518->unk18474 = 0x40;
    }
    color.r = op[1];
    color.g = op[2];
    color.b = op[3];
    color.a = op[4];
    func_003200A0(7, &color, time, 1);
    D_0048FD40.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", func_002FBDC0);
#endif

s32 func_002FBEE0(void) {
    return 1;
}

s32 func_002FBEF0(void) {
    D_0048FD40.pos += 9;
    return 1;
}

s32 func_002FBF10(void) {
    D_0048FD40.pos += 7;
    return 1;
}

s32 func_002FBF30(void) {
    if (D_0048FD40.code[D_0048FD40.pos] == 0) {
        func_0036EB50();
        func_0033C3D0();
    } else {
        func_0033C380();
        func_0036EB00();
    }
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002FBFB0(void) {
    u16 step = D_0048FD40.step;
    s32 i;

    switch (step) {
    case 0:
        if (func_002A97E0() == 0) {
            D_0048FD40.step++;
        }
        break;
    case 5:
        D_0048FD40.step = 5;
        func_002F1610();
        D_0048FD40.step = step;
        func_002A9900();
        for (i = 0; i < 16; i++) {
            D_00486518->unk94->vfunc2A8();
            D_00486518->unk94->vfunc2B0();
            D_00486518->unk94->vfunc2AC();
        }
        return 0x81;
    default:
        D_0048FD40.step = step + 1;
        break;
    }
    return 0x80;
}
