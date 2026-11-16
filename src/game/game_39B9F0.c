#include "common.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/board.h"
#include "game/script.h"
#include "game/stage.h"
extern "C" {
s32 func_0036BE80(void *self, s32 id);
}

/* Script opcodes on the battle's cards and actors (docs/game-engine.md, "Event scripts"): the
 * step tables jtbl_00424320 and jtbl_004243C0 and their steps. Compiled as C++, so the
 * func_XXXXXXXX names are declared extern "C" below. */

/* The word at 0x6 of a card record of the battle state (UnkBattleCard), with its low bits split. */
typedef struct UnkCardWord {
    u16 level : 4;
    u16 bit4 : 1;
    u16 bit5 : 1;
    u16 id : 9;
    u16 unk15 : 1;
} UnkCardWord;

/* UnkBattleCard with that word (func_0039B9F0). */
typedef struct UnkBattleCardBits {
    /* 0x0 */ u16 flags;
    /* 0x2 */ char pad2[4];
    /* 0x6 */ UnkCardWord word;
    /* 0x8 */ u16 unk8;
} UnkBattleCardBits;

/* The object func_003A4FC0 builds: a rectangle, two more halfwords and a list (func_003A5060 tests
 * a point against it). */
typedef struct UnkHitArea {
    /* 0x00 */ s16 left;
    /* 0x02 */ s16 right;
    /* 0x04 */ s16 top;
    /* 0x06 */ s16 bottom;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ u8 list[0x24];
    /* 0x30 */ u8 unk30;
} UnkHitArea;

/* A rectangle of four bytes at 0x10 (func_003A4A20 tests a point against it). */
typedef struct UnkByteRect {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ u8 left;
    /* 0x11 */ u8 top;
    /* 0x12 */ u8 right;
    /* 0x13 */ u8 bottom;
} UnkByteRect;

/* Halfwords a saved actor keeps (func_003A4A80, func_003A4AE0). */
typedef struct UnkActorSave {
    /* 0x0 */ char pad0[4];
    /* 0x4 */ u16 hp;
    /* 0x6 */ u16 unk6;
} UnkActorSave;

typedef struct UnkBits05221 {
    u8 low : 3;
    u8 bit3 : 1;
    u8 bits : 4;
} UnkBits05221;

/* A flag byte with a three-bit step (view of D_00505222, as game_378090's). */
typedef struct UnkMenuFlags {
    u8 bit0 : 1;
    u8 count : 3;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} UnkMenuFlags;

/* A byte whose top three bits pick a sound (D_00493372). */
typedef struct UnkBits5Top {
    u8 low : 5;
    u8 top : 3;
} UnkBits5Top;

extern "C" {
extern UnkBits8 D_00492640;
extern UnkBits5Top D_00493372;
void func_00318810(u16 flag);
void func_002FF330(u32 sound, u8 a, u8 b, f32 volume);
void func_003061A0(UnkBattleObj *obj, s32 x, s32 y, s32 w, s32 h);
}

/* An item of the panel list D_005055B8 (view; game_3AC190 has more). */
typedef struct UnkPanelItem39 {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ char pad03;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ char pad08[4];
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u8 left; /* the cell rectangle, inclusive */
    /* 0x11 */ u8 top;
    /* 0x12 */ u8 right;
    /* 0x13 */ u8 bottom;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ char pad17;
} UnkPanelItem39;

/* The panel list D_005055B8 (view). */
typedef struct UnkPanelList39 {
    /* 0x000 */ UnkPanelItem39 *items[64];
    /* 0x100 */ s32 count;
    /* 0x104 */ s32 current;
} UnkPanelList39;

/* A sub-script slot: func_0039FE10 starts one (func_0039DE40 finds the script). */
typedef struct UnkSubScript {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u8 active;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u8 unk0E;
    /* 0x0F */ u8 unk0F;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ char pad12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ UnkBits8 bits14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s32 unk18;
} UnkSubScript;

extern "C" {
extern s32 (*jtbl_00424320[])(void);
extern s32 (*jtbl_004243C0[])(void);
extern UnkBattleCardBits D_0048FF78[];
extern u8 D_0048FF7B[][10];
extern s32 D_00504054;
extern UnkCardWord D_0048FFEC;
extern UnkCardWord D_0048FFF6;
extern u8 D_0048FFE9;
extern u8 D_0048FFF3;
extern u16 D_0050409A;
extern u16 D_0050409E;
extern UnkActor D_005002F0;
extern UnkActor D_00500530;
extern f32 D_004FE944;
extern u16 D_004FE922;

extern UnkActorInfo *D_00502EE0;
extern UnkActor D_00502DB0;
/* D_00505221 and D_00505222 are one object (a load after a store into it is repeated: func_0039FAE0);
 * D_00505220 before them may belong to it too. */
typedef struct UnkFlags21 {
    UnkBits05221 b21;
    UnkMenuFlags b22;
} UnkFlags21;
extern UnkFlags21 D_00505221;
extern void *D_004FE910;
extern void *D_004FE914;

s32 func_002B16C0(u16 table, u16 index);
void func_002B03F0(void *a, void *b, s32 c, s32 d);
void func_002DDF90(s32 arg);
void func_003187D0(u16 flag);
s32 func_00318890(u16 flag);
void __dl__FPv(void *p);
void func_0032D2F0(UnkActor *actor);
s32 func_0032E310(u8 code, s32 arg1);
void func_0038D180(UnkActor *actor, u16 id, s32 mode);
s32 func_00393950(UnkActor *actor, u16 id);
s32 func_0039D8E0(void);
s32 func_0039D9F0(void);
s32 func_0039DE40(u8 arg0, void *a1, u8 *a2, u16 *a3, u16 *a4);
void func_00305D00(UnkBattleMgr *mgr, u8 side);
void *memset(void *p, s32 value, u32 size);

s32 func_0039B9F0(s32 index, s32 arg1, s32 level, u8 arg3);
s32 func_0039BA60(s32 index);
s32 func_0039BAB0(void);
s32 func_0039BAE0(void);
s32 func_0039BF50(void);
s32 func_0039BF60(void);
s32 func_0039BF70(void);
s32 func_0039C160(void);
s32 func_0039C5D0(void);
s32 func_0039C5E0(void);
s32 func_0039C5F0(void);
s32 func_0039C600(void);
s32 func_0039C900(void);
s32 func_0039D3B0(void);
s32 func_0039D8A0(void);
s32 func_0039DAD0(void);
s32 func_0039DAE0(void);
void func_0039FDD0(void);
s32 func_003A4A20(UnkByteRect *rect, s32 x, s32 y);
void func_003A4A80(UnkActorSave *save);
void func_003A4AE0(UnkActorSave *save);
UnkHitArea *func_003A4B00(UnkHitArea *area);
UnkHitArea *func_003A4FC0(UnkHitArea *area, s16 left, s16 top, s16 right, s16 bottom, u16 count);
void func_003A50D0(UnkHitArea *area, s32 x, s32 y, s32 arg3, UnkBoardCell *cells);
void func_003A5060(UnkHitArea *area, s32 x, s32 y);
s32 func_003A55B0(void);
s32 func_003A6010(void);
s32 func_003A60C0(void);
s32 func_0039BAF0(void); s32 func_0039BBB0(void); s32 func_0039BF80(void); s32 func_0039C170(void);
s32 func_0039C280(void); s32 func_0039C610(void); s32 func_0039C6A0(void); s32 func_0039C910(void);
s32 func_0039D3D0(void); s32 func_0039D580(void);  
s32 func_0039DB60(void); void func_0039F910(void); void func_0039FAE0(void);
s32 func_0039FE10(UnkSubScript *sub, s32 side, u8 arg2); s32 func_0039FF70(void); s32 func_003A2460(void); s32 func_003A3430(void);
s32 func_003A3680(void); s32 func_003A3C30(void); s32 func_003A4260(void);
UnkPanelItem39 *func_003A4640(UnkPanelItem39 *item, u8 arg1, u8 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6,
                              u8 arg7, u16 arg8, u8 arg9);
void *__nw__FUi(u32 size);
void func_003A4780(UnkPanelItem39 *item, s32 flags); UnkPanelList39 *func_003A4B30(UnkPanelList39 *list, s16 flags);
void func_003A4CC0(UnkPanelList39 *list, s32 id, u8 arg2, s32 arg3); s32 func_002B75F0(s32 range); extern u8 D_00493378;
s32 func_003A4E30(UnkPanelList39 *list, s32 id, s32 *out); s32 func_003A4EA0(UnkPanelList39 *list, u8 id, s32 *out); s32 func_003A4EF0(UnkPanelList39 *list); void *func_003A5010(void *obj, s32 flags);
s32 func_003A55E0(void); s32 func_003A5B00(void); s32 func_003A6150(void);

}

s32 func_0039B9F0(s32 index, s32 arg1, s32 level, u8 arg3) {
    if (D_0048FF78[(u8)index].flags & 1) {
        ((UnkBattleCardBits *)&D_0048FDE0.cards[(u8)index])->word.level = level;
        D_0048FF7B[(u8)index][0] = arg3;
    }
    return index;
}

s32 func_0039BA60(s32 index) {
    s32 result;
    if (func_002B16C0(0x16, index) < 0x2801) {
        result = 1;
        func_003187D0(0x478);
    } else {
        result = index;
    }
    return result;
}

s32 func_0039BAB0(void) {
    return jtbl_00424320[D_0048FD40.args[0]]();
}

s32 func_0039BAE0(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: sets every cell's byte 0x04 to 3 where func_0036BE80 finds its id, else 0. */
extern "C" s32 func_0039BAF0(void) {
    s32 i = 0;
    UnkBoardCell *cell = D_005033A0->cells;

    if (0 < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h) {
        do {
            if (func_0036BE80(D_005033A0, cell->id) > 0) {
                cell->unk04 = 3;
            } else {
                cell->unk04 = 0;
            }
            i++;
            cell++;
        } while (i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039BAF0);
#endif

extern "C" {
extern u16 D_00486650;
extern u16 D_00486652;
extern u8 D_00505200;
void func_00306350(UnkBattleObj *obj);
}

s32 func_0039BBB0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 side = op[2];
    u8 changed = 0;

    if (op[3] != 0) {
        D_0048FD40.pos += 4;
        D_00505200 = D_0048FDE0.vars.side;
        return 1;
    }
    D_0048FDE0.vars.side = side;
    if (D_00486652 & 0x6000) {
        D_0048FDE0.vars.side = D_00505200;
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
        return 0x81;
    }
    if (D_00486652 & 0x10) {
        if (D_00486650 & 0x800) {
            D_0048FDE0.players[side].unk02++;
        } else {
            D_0048FDE0.players[side].unk00++;
        }
        changed = 1;
    }
    if (D_00486652 & 0x20) {
        if (D_00486650 & 0x800) {
            D_0048FDE0.players[side].unk02 += 10;
        } else {
            D_0048FDE0.players[side].unk00 += 10;
        }
        changed = 1;
    }
    if (D_00486652 & 0x40) {
        if (D_00486650 & 0x800) {
            if (D_0048FDE0.players[side].unk02 > 0) {
                D_0048FDE0.players[side].unk02--;
            }
        } else {
            if (D_0048FDE0.players[side].unk00 > 0) {
                D_0048FDE0.players[side].unk00--;
            }
        }
        changed = 1;
    }
    if (D_00486652 & 0x80) {
        if (D_00486650 & 0x800) {
            if (D_0048FDE0.players[side].unk02 > 10) {
                D_0048FDE0.players[side].unk02 -= 10;
            } else {
                D_0048FDE0.players[side].unk02 = 0;
            }
        } else {
            if (D_0048FDE0.players[side].unk00 > 10) {
                D_0048FDE0.players[side].unk00 -= 10;
            } else {
                D_0048FDE0.players[side].unk00 = 0;
            }
        }
        changed = 1;
    }
    if (D_0048FDE0.players[side].unk00 > D_0048FDE0.players[side].unk02) {
        D_0048FDE0.players[side].unk00 = D_0048FDE0.players[side].unk02;
    }
    if (D_0048FDE0.players[side].unk02 < D_0048FDE0.players[side].unk00) {
        D_0048FDE0.players[side].unk02 = D_0048FDE0.players[side].unk00;
    }
    if (changed) {
        UnkBattleObj *obj = D_004FDFD0->objs[15];
        func_00306350(obj);
        obj->flags |= 2;
        D_0048FD40.pos += 4;
        return 0x81;
    }
    return 0x80;
}

s32 func_0039BF50(void) {
    return 1;
}

s32 func_0039BF60(void) {
    return 1;
}

s32 func_0039BF70(void) {
    D_00504054 = 0;
    return 0x81;
}

#ifdef NON_MATCHING
/* Script opcode (debug item picker): with the 0x4000 button, puts the picked item id D_00504054 in
 * the first free item record and jumps by the signed halfword op[0..1]; with 0x2000 just jumps;
 * otherwise the pad steps the id through 0..0x114 (wrapping) and waits. */
s32 func_0039BF80(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 id = D_00504054;
    s32 i;

    if (D_00486652 & 0x4000) {
        for (i = 0; i < 50; i++) {
            if (!D_0048FDE0.items[i].present) {
                D_0048FDE0.items[i].present = 1;
                D_0048FDE0.items[i].id = id;
                D_0048FDE0.items[i].flag1 = 0;
                break;
            }
        }
        D_0048FD40.pos += (s16)(op[1] << 8 | op[0]);
        return 0x81;
    }
    if (D_00486652 & 0x2000) {
        D_0048FD40.pos += (s16)(op[1] << 8 | op[0]);
        return 0x81;
    }
    if (D_00486652 & 0x40) {
        id++;
        if (id >= 0x115) {
            id = 0;
        }
    }
    if (D_00486652 & 0x20) {
        id++;
        if (id >= 0x115) {
            id = 0;
        }
    }
    if (D_00486652 & 0x10) {
        id--;
        if (id < 0) {
            id = 0x114;
        }
    }
    if (D_00486652 & 0x80) {
        id--;
        if (id < 0) {
            id = 0x114;
        }
    }
    if (id != D_00504054) {
        D_00504054 = id;
        D_0048FD40.pos += 2;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039BF80);
#endif

s32 func_0039C160(void) {
    return 0x81;
}

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039C170);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039C280);

s32 func_0039C5D0(void) {
    return 1;
}

s32 func_0039C5E0(void) {
    return 1;
}

s32 func_0039C5F0(void) {
    return 1;
}

s32 func_0039C600(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Sets every board cell's byte 4 to 3 and its flag bit 0. */
s32 func_0039C610(void) {
    UnkBoardCell *cell = D_005033A0->cells;
    s32 i;

    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h; i++) {
        cell->unk04 = 3;
        cell->flags |= 1;
        cell++;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039C610);
#endif

extern "C" {
void func_0030A2E0(UnkTextBuf *buf, u16 value);
u16 func_003189D0(u16 first, u16 count);
}

s32 func_0039C6A0(void) {
    UnkTextBuf *text;

    if (D_004FDFD0->texts[0] != NULL) {
        func_0030A250(D_004FDFD0->texts[0], 1);
        text = UnkTextBuf_create();
        D_004FDFD0->texts[0] = text;
    } else {
        text = UnkTextBuf_create();
        D_004FDFD0->texts[0] = text;
    }
    if (func_00318890(0x404) != 0) {
        func_0030A2E0(text, 0x40);
        func_0030A2E0(text, 8);
    } else {
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 0x40);
    }
    if (func_00318890(0x402) != 0) {
        func_0030A2E0(text, 0x40);
        func_0030A2E0(text, 8);
    } else {
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 0x40);
    }
    switch (func_003189D0(0x427, 2)) {
    case 1:
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 0x40);
        func_0030A2E0(text, 8);
        break;
    case 2:
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 0x40);
        break;
    default:
        func_0030A2E0(text, 0x40);
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 8);
        break;
    }
    switch (func_003189D0(0x429, 2)) {
    case 1:
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 0x40);
        func_0030A2E0(text, 8);
        break;
    case 2:
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 0x40);
        break;
    default:
        func_0030A2E0(text, 0x40);
        func_0030A2E0(text, 8);
        func_0030A2E0(text, 8);
        break;
    }
    return 1;
}

s32 func_0039C900(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039C910);

s32 func_0039D3B0(void) {
    D_0048FD40.pos++;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039D3D0);

s32 func_0039D580(void) {
    s32 step = 1;
    UnkBattleObj *obj = D_004FDFD0->objs[0];
    UnkBattleSide *side = D_004FDFD0->sides[0];

    if (D_00486650 & 0x800) {
        step = 10;
    } else if (D_00486650 & 0x400) {
        step = 100;
    }
    if (D_00486652 & 0x4000) {
        return 1;
    }
    if (D_00486652 & 0x40) {
        if (side->unk0A < 2) {
            side->unk0A = side->unk0A + 1;
        } else {
            side->unk0A = 0;
        }
        side->base = side->unk0A;
        obj->flags |= 4;
    } else if (D_00486652 & 0x10) {
        if (side->unk0A > 0) {
            side->unk0A = side->unk0A - 1;
        } else {
            side->unk0A = 2;
        }
        side->base = side->unk0A;
        obj->flags |= 4;
    } else if (D_00486652 & 0x20) {
        switch (side->unk0A) {
        case 0:
            D_0048FDE0.players[0].unk0E += (step & 0xFF);
            if (D_0048FDE0.players[0].unk0E > 15) {
                D_0048FDE0.players[0].unk0E = 15;
            }
            D_0048FDE0.players[1].unk0E = D_0048FDE0.players[0].unk0E;
            break;
        case 1:
            D_0048FDE0.players[0].unk02 += (step & 0xFFFF);
            if (D_0048FDE0.players[0].unk02 > 999) {
                D_0048FDE0.players[0].unk02 = 999;
            }
            D_0048FDE0.players[1].unk02 = D_0048FDE0.players[0].unk02;
            break;
        case 2:
            D_0048FDE0.players[0].unk0C += (step & 0xFFFF);
            if (D_0048FDE0.players[0].unk0C > 999) {
                D_0048FDE0.players[0].unk0C = 15;
            }
            D_0048FDE0.players[1].unk0C = D_0048FDE0.players[0].unk0C;
            break;
        }
        func_00306350(obj);
        obj->flags |= 2;
    } else if (D_00486652 & 0x80) {
        switch (side->unk0A) {
        case 0:
            if (D_0048FDE0.players[0].unk0E >= step) {
                D_0048FDE0.players[0].unk0E -= (step & 0xFF);
            } else {
                D_0048FDE0.players[0].unk0E = 0;
            }
            D_0048FDE0.players[1].unk0E = D_0048FDE0.players[0].unk0E;
            break;
        case 1:
            if (D_0048FDE0.players[0].unk02 >= step) {
                D_0048FDE0.players[0].unk02 -= (step & 0xFFFF);
            } else {
                D_0048FDE0.players[0].unk02 = 0;
            }
            D_0048FDE0.players[1].unk02 = D_0048FDE0.players[0].unk02;
            break;
        case 2:
            if (D_0048FDE0.players[0].unk0C >= step) {
                D_0048FDE0.players[0].unk0C -= (step & 0xFFFF);
            } else {
                D_0048FDE0.players[0].unk0C = 0;
            }
            D_0048FDE0.players[1].unk0C = D_0048FDE0.players[0].unk0C;
            break;
        }
        func_00306350(obj);
        obj->flags |= 2;
    }
    return 0x80;
}

s32 func_0039D8A0(void) {
    D_0048FDE0.vars.unk146 = D_0048FD40.code[D_0048FD40.pos];
    D_0048FD40.pos++;
    return 1;
}

#ifdef NON_MATCHING
s32 func_0039D8E0(void) {
    UnkActor *actor = &D_005002F0;
    UnkCardWord *word = &D_0048FFEC;

    D_0048FD40.regs[0].w = 1;
    word->level = 1;
    D_0048FFE9 = 0;
    word->id = D_0050409A;
    actor->info->level = 1;
    actor->info->exp = 0;
    actor->info->owner = 0;
    func_0038D180(actor, D_0050409A, 1);
    D_0048FD40.regs[1].w = func_00393950(actor, actor->info->id);
    D_004FE0E0.attacker = actor;
    D_0048FD40.regs[2].w = 0;
    D_00503230.current = 0xB;
    D_004FE944 += 10.0f;
    D_004FE922++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039D8E0);
#endif

#ifdef NON_MATCHING
s32 func_0039D9F0(void) {
    UnkActor *actor = &D_00500530;
    UnkCardWord *word = &D_0048FFF6;

    D_0048FD40.regs[0].w = 1;
    word->level = 1;
    D_0048FFF3 = 0;
    word->id = D_0050409E;
    actor->info->level = 1;
    actor->info->exp = 0;
    actor->info->owner = 0;
    func_0038D180(actor, D_0050409E, 1);
    D_0048FD40.regs[1].w = func_00393950(actor, actor->info->id);
    D_004FE0E0.target = actor;
    D_0048FD40.regs[2].w = 0;
    D_00503230.current = 0xC;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039D9F0);
#endif

s32 func_0039DAD0(void) {
    return 1;
}

s32 func_0039DAE0(void) {
    if (func_00318890(0x4DD)) {
        if (D_0048FD40.depth == 0) {
            func_002DDF90(2);
        } else {
            D_0048FD40.pos = 0;
            D_0048FD40.code = D_0048FD40.stack[--D_0048FD40.depth];
        }
        return 1;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039DB60);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039DE40);

/* The player record's byte at 0x1C as func_0039F910 reads it: two flags and a 6-bit level. */
typedef struct UnkPlayerLevel {
    u8 on : 1;
    u8 full : 1;
    u8 level : 6;
} UnkPlayerLevel;

/* A 14-byte record of D_00417640 (game_38C400's UnkCardRec31): a time at 0x9 and three
 * limits from 0xA. */
typedef struct UnkLevelRec {
    /* 0x0 */ char pad0[9];
    /* 0x9 */ u8 time;
    /* 0xA */ u8 limits[3];
    /* 0xD */ char padD;
} UnkLevelRec;

extern "C" {
u16 func_003189D0(u16 first, u16 count);
extern f32 D_0049339C;
extern UnkLevelRec D_00417640[];
}
#ifdef NON_MATCHING
void func_0039F910(void) {
    u8 side = D_0048FDE0.vars.side;
    s32 i;
    UnkPlayerLevel *bits;
    UnkLevelRec *rec;

    if (func_00318890(0x42D) == 0) {
        if (func_003189D0(0x445, 2) == 2) {
            return;
        }
        i = side;
        if (i < 2) {
            bits = (UnkPlayerLevel *)&D_0048FDE0.players[i].bits1C;
            if (bits->on) {
                rec = &D_00417640[D_0048FDE0.players[1 - i].unk10];
                D_0048FDE0.players[i].unk18 += D_0049339C;
                if (D_0048FDE0.players[i].unk18 > (f32)(rec->time * 60)) {
                    D_0048FDE0.players[i].unk18 = 0.0f;
                    if (D_0048FDE0.players[i].unk15 < 0xFF) {
                        if ((u8)bits->level < 3) {
                            if (D_0048FDE0.players[i].unk15 < rec->limits[(u8)bits->level]) {
                                D_0048FDE0.players[i].unk15++;
                            }
                            if (D_0048FDE0.players[i].unk15 >= rec->limits[bits->level]) {
                                bits->full = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039F910);
#endif

void func_0039FAE0(void) {
    UnkBattleObj *obj = D_004FDFD0->objs[1];

    if (D_00492640.bit1 == 0 && func_00318890(0x4B4) != 0) {
        if (func_00318890(0x4B6) != 0) {
            func_00318810(0x4B6);
        } else {
            func_003187D0(0x4B6);
            switch (D_00493372.top) {
            case 1:
                func_002FF330(0x27, 0x40, 0, 120.0f);
                break;
            case 2:
                func_002FF330(0x28, 0x40, 0, 120.0f);
                break;
            case 3:
                func_002FF330(0x29, 0x40, 0, 120.0f);
                break;
            case 0:
            default:
                func_002FF330(0x26, 0x40, 0, 120.0f);
                break;
            }
        }
    }
    if (D_005033A0->unk45 == 13) {
        D_00505221.b22.bit4 = 0;
        D_00505221.b21.bit3 = 0;
        func_003187D0(0x483);
    }
    switch (D_00505221.b22.count) {
    case 0:
        if (D_00505221.b22.bit4) {
            if (obj != NULL) {
                if (D_0048FDE0.vars.side != 0) {
                    func_003061A0(obj, 0x100, 0x10, 0x10, 0);
                } else {
                    func_003061A0(obj, 0, 0x10, 0x10, 0);
                }
            }
            D_00505221.b22.count = D_00505221.b22.count + 1;
        }
        break;
    case 1:
        if (!D_00505221.b22.bit4) {
            if (obj != NULL) {
                if (D_0048FDE0.vars.side != 0) {
                    func_003061A0(obj, 0x100, -0x80, 0x10, 0);
                } else {
                    func_003061A0(obj, 0, -0x80, 0x10, 0);
                }
            }
            D_00505221.b22.count = 0;
        }
        break;
    default:
        D_00505221.b22.count = 0;
        break;
    }
    func_0039FDD0();
    func_0039F910();
}

void func_0039FDD0(void) {
    func_00318890(0x457);
    D_00505221.b21.low = 0;
}

s32 func_0039FE10(UnkSubScript *sub, s32 side, u8 arg2) {
    if (sub->active != 0) {
        return 0;
    }
    sub->unk00 = -1;
    sub->unk07 = arg2;
    sub->unk15 = 0;
    sub->unk13 = 0;
    sub->bits14.bit7 = 0;
    sub->unk09 = 0xFF;
    sub->unk11 = 0xFF;
    sub->unk0C = 0xFFFF;
    if (func_0039DE40(sub->unk07, sub, &sub->unk08, &sub->unk0A, &sub->unk0C)) {
        if (func_00318890(0x474)) {
            D_00505221.b21.bit3 = 0;
            D_00505221.b22.bit4 = 0;
            func_00305D00(D_004FDFD0, side);
            sub->active = 0;
            return 0;
        }
        sub->active = 1;
        sub->unk04 = 0;
        sub->unk18 = 0;
        sub->unk0E = side;
        sub->unk07 = arg2;
        sub->unk0F = 0;
        sub->unk10 = 0xFF;
        sub->unk11 = 0xFF;
        sub->unk13 = 0xFF;
    } else {
        func_00305D00(D_004FDFD0, side);
        sub->active = 0;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_0039FF70);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A2460);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A3430);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A3680);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A3C30);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A4260);

#ifdef NON_MATCHING
/* Builds a panel item: clears it, stores the arguments and sets flag 0x100 on every board cell
 * of its rectangle. */
UnkPanelItem39 *func_003A4640(UnkPanelItem39 *item, u8 arg1, u8 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6,
                              u8 arg7, u16 arg8, u8 arg9) {
    s32 x;
    s32 y;

    memset(item, 0, 0x18);
    item->unk00 = arg1;
    item->unk01 = arg2;
    item->unk04 = arg3;
    item->unk06 = arg3;
    item->left = arg4;
    item->top = arg5;
    item->right = arg6;
    item->bottom = arg7;
    item->unk02 = 0xFF;
    item->unk14 = arg8;
    item->unk16 = arg9;
    for (y = item->top; y <= item->bottom; y++) {
        for (x = item->left; x <= item->right; x++) {
            D_005033A0->cells[x + y * D_005033A0->sizes[D_005033A0->size]->w].flags |= 0x100;
        }
    }
    return item;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A4640);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A4780);

#ifdef NON_MATCHING
s32 func_003A4A20(UnkByteRect *rect, s32 x, s32 y) {
    if (x < rect->left) {
        return 0;
    }
    if (rect->right < x || y < rect->top || rect->bottom < y) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A4A20);
#endif

#ifdef NON_MATCHING
void func_003A4A80(UnkActorSave *save) {
    UnkActor *actor = &D_00502DB0;
    s32 value;

    func_0032D2F0(actor);
    actor->info->unk08 = save->hp;
    value = save->unk6;
    if (value > 0) {
        actor->unk13E = value;
    } else {
        actor->unk13E = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A4A80);
#endif

void func_003A4AE0(UnkActorSave *save) {
    save->hp = D_00502EE0->unk08;
}

UnkHitArea *func_003A4B00(UnkHitArea *area) {
    memset(area, 0, 0x108);
    return area;
}

/* The panel list's deleting destructor written out: deletes the 64 items (func_003A4780), then
 * the list when flags > 0. */
UnkPanelList39 *func_003A4B30(UnkPanelList39 *list, s16 flags) {
    s32 i;

    if (list != NULL) {
        for (i = 0; i < 64; i++) {
            if (list->items[i] != NULL) {
                func_003A4780(list->items[i], 1);
            }
        }
        if (flags > 0) {
            operator delete(list);
        }
    }
    return list;
}

extern "C" void func_003A4BC0(UnkPanelList39 *list, u8 arg1, u8 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6,
                              u8 arg7, u16 arg8, u8 arg9) {
    UnkPanelItem39 *item;
    s32 i;

    item = (UnkPanelItem39 *)__nw__FUi(0x18);
    if (item != NULL) {
        item = func_003A4640(item, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    for (i = 0; i < 64; i++) {
        if (list->items[i] == NULL) {
            list->items[i] = item;
            list->count++;
            break;
        }
    }
}

/* Gives a free panel item with byte 0 == id (unk0C 0) the values arg2 and arg3: the only one,
 * or a random one when there are several (the generator first stepped D_00493378 times). */
void func_003A4CC0(UnkPanelList39 *list, s32 id, u8 arg2, s32 arg3) {
    UnkPanelItem39 *item;
    UnkPanelItem39 *p;
    s32 sel;
    s32 count;
    s32 i;
    s32 n;

    sel = 0;
    count = 0;
    for (i = 0; i < 64; i++) {
        p = list->items[i];
        if (p != NULL && (u8)id == p->unk00 && p->unk0C == 0) {
            item = p;
            count++;
        }
    }
    if (count == 1) {
        item->unk02 = arg2;
        item->unk0C = arg3;
    } else if (count > 1) {
        n = D_00493378;
        while (n-- != 0) {
            func_002B75F0(100);
        }
        count = func_002B75F0(count);
        for (i = 0; i < count; i++) {
            func_003A4E30(list, id, &sel);
            if (list->items[sel]->unk0C != 0) {
                i--;
            }
        }
        item = list->items[sel];
        item->unk02 = arg2;
        item->unk0C = arg3;
    }
}

#ifdef NON_MATCHING
/* Finds the next panel item after *out whose byte 0 is id: stores its index in *out and
 * returns 1, else 0. */
s32 func_003A4E30(UnkPanelList39 *list, s32 id, s32 *out) {
    s32 i;

    for (i = *out + 1; i < 64; i++) {
        if (list->items[i] != NULL && list->items[i]->unk00 == (u8)id) {
            *out = i;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A4E30);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A4EA0);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A4EF0);

UnkHitArea *func_003A4FC0(UnkHitArea *area, s16 left, s16 top, s16 right, s16 bottom, u16 count) {
    area->left = left;
    area->top = top;
    area->right = right;
    area->bottom = bottom;
    area->unk08 = count;
    area->unk0A = count;
    memset(area->list, 0, 0x24);
    area->unk30 = 0;
    return area;
}

extern "C" void *func_003A5010(void *obj, s32 flags) {
    if (obj) {
        if ((s16)flags > 0) {
            __dl__FPv(obj);
        }
    }
    return obj;
}

void func_003A5060(UnkHitArea *area, s32 x, s32 y) {
    area->unk30 = 0;
    if (area->left < x && x < area->right && area->top < y && y < area->bottom) {
        func_003A50D0(area, x, y, 1, D_005033A0->cells);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A50D0);

/* The track at a stage entry's 0xCC (the part game_2C3500 declares, up to the call used here). */
class UnkEntryTrack {
public:
    /* 0x00 */ char pad00[0xA4];
    /* 0xA4 vtable */
    virtual void reset();
    virtual f32 getTime();
    virtual void setFrame(f32 frame);
    virtual s32 setMode(u32 mode);
    virtual f32 setSpeed(f32 speed);
    virtual void unk1C();
    virtual void unk20(s32 arg, f32 a, f32 b);
    virtual void unk24(s32 arg1, s32 arg2, f32 r, f32 g, f32 b, f32 a);
};

#ifdef NON_MATCHING
/* The six-by-six grid cell ids of the hit area's list (func_003A5350 copies it to the stack). */
typedef struct UnkHitCellIds {
    u8 ids[0x24];
} UnkHitCellIds;
extern "C" {
extern const UnkHitCellIds D_00424390;
s32 func_002C4400(void *link);
UnkStageEntry *func_002C4410(void *link);
void func_002C4210(UnkStageEntry *entry, s32 arg1, s32 arg2, f32 r, f32 g, f32 b, f32 a);
void func_002C53C0(UnkStageEntry *entry, f32 speed);
}
/* Tints a stage entry's link (when it has the 2 flag) and its track. */
static inline void func_003A5350_tint(UnkStageEntry *entry, f32 r, f32 g) {
    if (func_002C4410(entry->unk120) != NULL && (func_002C4400(func_002C4410(entry->unk120)->unk120) & 2)) {
        func_002C4210(func_002C4410(entry->unk120), 0, 1, r, g, g, 0.0f);
    }
    if (entry->track != NULL) {
        entry->track->unk24(0, 1, r, g, g, 0.0f);
    }
}
/* Toggles the hit area's cell at column x, row y (from 3, six to a row, from 2): the stage entry
 * of the cell's id is highlighted (on) or dimmed (off), with its link and track, and both
 * play at speed 1. */
extern "C" void func_003A5350(UnkHitArea *area, s32 x, s32 y) {
    s32 i = x + (y - 3) * 6 - 2;
    UnkHitCellIds cells = D_00424390;


    UnkStageEntry *entry = D_005033A0->ids[cells.ids[i]] < 0 ? NULL : D_004869B0->entries[D_005033A0->ids[cells.ids[i]]];

    if (area->list[i]) {
        func_003A5350_tint(entry, 42.0f, 80.0f);
    } else {
        func_003A5350_tint(entry, 0.0f, 40.0f);
    }
    if (func_002C4410(entry->unk120) != NULL && (func_002C4400(func_002C4410(entry->unk120)->unk120) & 2)) {
        func_002C53C0(func_002C4410(entry->unk120), 1.0f);
    }
    entry->track->setSpeed(1.0f);
    area->list[i] ^= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A5350);
#endif

s32 func_003A55B0(void) {
    return jtbl_004243C0[D_0048FD40.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A55E0);

INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A5B00);

s32 func_003A6010(void) {
    s32 index = func_0032E310(D_0048FD40.code[D_0048FD40.pos], 0);
    UnkActor *actor = &D_004FEA30[index];

    if (D_004FE910 != NULL) {
        func_002B03F0(D_004FE910, actor, 0, 0);
    }
    if (D_004FE914 != NULL) {
        func_002B03F0(D_004FE914, actor, 0, 0);
    }
    D_0048FD40.pos++;
    return 1;
}

s32 func_003A60C0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 index = func_0032E310(op[1], 0);
    func_002B03F0(D_004869B0->entries[D_005033A0->unkC8], &D_004FEA30[index], 0, 0);
    D_0048FD40.pos += 2;
    return 1;
}

extern "C" {
extern s32 D_004FE970[];
s32 func_002ACDF0(UnkStage *stage, s32 slot, s32 owner, s32 arg3, s32 arg4, s32 arg5, u32 flags);
u32 func_003362F0(UnkStageEntry *entry);
void func_00339460(UnkStageEntry *entry, s32 arg1);
void func_00338EA0(UnkStageEntry *entry, s32 arg1);
s32 func_002C4400(void *link);
UnkStageEntry *func_002C4410(void *link);
void func_002C4210(UnkStageEntry *entry, s32 arg1, s32 arg2, f32 r, f32 g, f32 b, f32 a);
s32 func_002AE8B0(UnkStageEntry *entry, s32 arg1);
s32 func_002ADCC0(UnkStage *stage, s32 slot);
}
#ifdef NON_MATCHING
/* Script opcode: with op[0] set, creates a stage entry for the clip of the entry D_004FE910 into
 * slot D_004FE970[op[1]] (step 0) and once it is ready (step 1) shows it with its link and track
 * reset; with op[0] clear, hides and frees that entry and clears the slot. */
s32 func_003A6150(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkClip *clip = &D_004869B0->clips[((UnkStageEntry *)D_004FE910)->clip];
    UnkStageEntry *entry;

    if (op[0]) {
        switch (D_0048FD40.step) {
        case 0:
            D_004FE970[op[1]] = func_002ACDF0(D_004869B0, -1, clip->owner, -2, 0, 0, 0);
            D_0048FD40.step++;
        case 1:
            entry = D_004869B0->entries[D_004FE970[op[1]]];
            if (func_003362F0(entry)) {
                func_00339460(entry, 2);
                func_00338EA0(entry, 1);
                if (func_002C4410(entry->unk120) != NULL && (func_002C4400(func_002C4410(entry->unk120)->unk120) & 2)) {
                    func_002C4210(func_002C4410(entry->unk120), 0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
                }
                if (entry->track != NULL) {
                    entry->track->unk24(0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
                }
                func_002AE8B0(entry, 1);
                D_0048FD40.pos += 2;
                return 1;
            }
        }
        return 0x80;
    }
    func_002AE8B0(D_004869B0->entries[D_004FE970[op[1]]], 0);
    func_002ADCC0(D_004869B0, D_004FE970[op[1]]);
    D_004FE970[op[1]] = -1;
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", func_003A6150);
#endif

