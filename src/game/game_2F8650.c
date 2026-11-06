#include "common.h"
#include "game/script.h"

/* Event-script opcode handlers for the battle screen's objects (docs/game-engine.md, "Event
 * scripts"). Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

typedef struct UnkVec4 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
} UnkVec4;

/* An object of the battle manager's table (view). */
typedef struct UnkBattleObj {
    /* 0x0000 */ f32 x;
    /* 0x0004 */ f32 y;
    /* 0x0008 */ char pad0008[0x2C];
    /* 0x0034 */ struct UnkBattleObj *base;
    /* 0x0038 */ s32 flags;
    /* 0x003C */ char pad003C[0x1374];
    /* 0x13B0 */ s8 kind;
    /* 0x13B1 */ char pad13B1[3];
    /* 0x13B4 */ char sub[4];
} UnkBattleObj;

/* A text panel of the manager's message table (view). */
typedef struct UnkBattlePanel {
    /* 0x0000 */ char pad0000[0x1A20];
    /* 0x1A20 */ s16 unk1A20;
    /* 0x1A22 */ s16 unk1A22;
    /* 0x1A24 */ char pad1A24[0xC];
    /* 0x1A30 */ u16 unk1A30;
    /* 0x1A32 */ u16 unk1A32;
} UnkBattlePanel;

/* The manager's message table at 0x3884 (view). */
typedef struct UnkBattleMsgs {
    /* 0x000 */ char pad000[0x200];
    /* 0x200 */ UnkBattlePanel *panels[1];
} UnkBattleMsgs;

/* An 8-byte entry of a side's record; its assignment is the out-of-line func_002F8DE0. */
struct UnkSideCell {
    /* 0x0 */ u8 a;
    /* 0x1 */ u8 b;
    /* 0x2 */ u16 c;
    /* 0x4 */ u16 d;
    /* 0x6 */ s16 e;

    UnkSideCell &operator=(const UnkSideCell &o);
};

typedef struct UnkBytes4 {
    u8 b[4];
} UnkBytes4;

typedef struct UnkBytes2 {
    u8 b[2];
} UnkBytes2;

/* A side's 0x78-byte record (view). */
struct UnkBattleSide {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u16 unk0E;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ UnkBytes4 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ UnkBytes2 unk22;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ UnkSideCell cells[8];
    /* 0x66 */ char pad66[2];
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s16 unk6C[5];
};

/* The 0x3A88-byte battle manager at D_004FDFD0 (view; game_341B00 has another). */
typedef struct UnkBattleMgr {
    /* 0x0000 */ UnkBattleObj *objs[84];
    /* 0x0150 */ UnkBattleSide *sides[3];
    /* 0x015C */ char pad015C[0x3728];
    /* 0x3884 */ void *unk3884;
} UnkBattleMgr;

/* A 10-byte card record of the game state (view). */
typedef struct UnkCardRecord {
    /* 0x0 */ u16 flags; /* bit 0: present */
    /* 0x2 */ char pad2[4];
    /* 0x6 */ u16 unk6_0 : 6;
    /* 0x6 */ u16 id : 9;
    /* 0x6 */ u16 unk6_15 : 1;
    /* 0x8 */ char pad8[2];
} UnkCardRecord;

/* The game state at D_0048FDE0 (view; game_317E20 reads its flag bits at 0x4). */
typedef struct UnkGameState {
    /* 0x000 */ char pad000[0x198];
    /* 0x198 */ UnkCardRecord cards[32];
} UnkGameState;

typedef struct UnkModel UnkModel;

/* The 2D layer's units and models at D_004FE0D0 (view; game_317E20 has the full one). */
typedef struct UnkModelSet {
    /* 0x0000 */ void *units[0x500];
    /* 0x1400 */ UnkModel *models[0x140];
} UnkModelSet;

extern "C" {

extern UnkBattleMgr *D_004FDFD0;
extern UnkGameState D_0048FDE0;
extern u16 D_0048FD90;
extern s32 D_0048FDB4;
extern u8 D_0048FF30;
extern u8 D_0049BB58;
extern u8 D_0049BB60;
extern u16 D_0049BB68;
extern UnkModelSet *D_004FE0D0;
s32 func_002F8650(void); s32 func_002F8760(void); s32 func_002F8870(void); s32 func_002F88F0(void);
s32 func_002F8950(void); s32 func_002F8A50(void); s32 func_002F8B20(void); s32 func_002F8B90(void);
s32 func_002F8C10(void); s32 func_002F8E10(void); s32 func_002F8F60(void); s32 func_002F9020(void);
s32 func_002F9210(void); s32 func_002F9360(void); s32 func_002F93C0(void); s32 func_002F9520(void);
s32 func_002F9530(void); s32 func_002F9540(void); s32 func_002F9550(void); s32 func_002F9560(void);
s32 func_002F9570(void); s32 func_002F9580(void); s32 func_002F9590(void); s32 func_002F95A0(void);
s32 func_002F95B0(void); s32 func_002F95C0(void); s32 func_002F95D0(void); s32 func_002F95E0(void);
s32 func_002F95F0(void); s32 func_002F9600(void); s32 func_002F9610(void); s32 func_002F9620(void);
s32 func_002F9630(void); s32 func_002F9640(void); s32 func_002F9650(void); s32 func_002F9660(void);
s32 func_002F9670(void); s32 func_002F9680(void); s32 func_002F9690(void); s32 func_002F96A0(void);
s32 func_002F96B0(void); s32 func_002F96C0(void); s32 func_002F96D0(void); s32 func_002F96E0(void);
s32 func_002F96F0(void); s32 func_002F9700(void); s32 func_002F9710(void); s32 func_002F97A0(void);
s32 func_002F97B0(void); s32 func_002F97C0(void); s32 func_002F97D0(void); s32 func_002F97E0(void);
s32 func_002F97F0(void); s32 func_002F9800(void); s32 func_002F9810(void); s32 func_002F9820(void);
s32 func_002F9830(void); s32 func_002F9840(void); s32 func_002F9850(void); s32 func_002F9860(void);
s32 func_002F9870(void); s32 func_002F9880(void); s32 func_002F9890(void);

void func_0014F610(void *p);
s32 func_002B17D0(s32 arg0, s32 arg1, s32 arg2);
void *func_002B1EA0(s32 handle);
s32 func_002B1F30(s32 handle);
s32 func_0031D7E0(UnkModelSet *set, s32 index, s32 *key, void *data, u32 flags);
s32 func_0031D990(UnkModelSet *set, s32 index);
void func_002B03F0(void *obj, UnkVec4 *pos, s32 arg2, s32 arg3);
UnkBattleObj *func_00305BF0(UnkBattleMgr *mgr, u8 side, u16 a, u16 b, u16 c);
void func_00305D00(UnkBattleMgr *mgr, u8 side);
s32 func_00305E40(UnkBattleMgr *mgr, UnkBattleObj *obj);
void func_003060A0(UnkBattleObj *obj, u8 a);
void func_003061A0(UnkBattleObj *obj, s16 x, s16 y, u16 c, s32 d);
void func_00306310(UnkBattleObj *obj, char *text, s32 len);
void func_003066B0(UnkBattleObj *obj);
void func_00309B60(UnkBattleObj *obj, u8 a);
void func_00309BE0(UnkBattleObj *obj, u16 a, s32 b, f32 x, f32 y);
void func_00309C40(UnkBattleObj *obj, s32 a, s8 b);
void func_00309C80(UnkBattleObj *obj, u8 a, u16 b, u16 c);
f32 func_00309D50(UnkBattleObj *obj);
f32 func_00309DE0(UnkBattleObj *obj);
f32 func_00309E70(UnkBattleObj *obj);
f32 func_00309F50(UnkBattleObj *obj);
s32 func_0030A050(void);
s32 func_0030A0A0(u8 ref);
void func_0030A170(s32 arg0, u8 arg1);
char *func_0030BEF0(void *table, s32 group, u16 n, s32 *len);
s32 func_0030EFB0(UnkBattlePanel *panel, UnkBattlePanel *arg1);
s32 func_0030F040(UnkBattlePanel *panel, UnkBattlePanel *arg1);
void func_0030F660(UnkBattlePanel *panel, s32 x, s32 y);
s32 func_0032E310(u8 arg0, s32 arg1);

}

s32 func_002F8650(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 a = (u16)((op[2] << 8) | op[1]);
    s32 b = (u16)((op[4] << 8) | op[3]);
    UnkBattleObj *obj;
    char *text;
    s32 len;

    obj = func_00305BF0(D_004FDFD0, func_0030A0A0(op[0]), a, b, (op[6] << 8) | op[5]);
    text = func_0030BEF0(D_004FDFD0->unk3884, 0xF, (op[6] << 8) | op[5], &len);
    if (obj != NULL) {
        func_00306310(obj, text, len);
        obj->flags |= 2;
    }
    D_0048FD9C += 7;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F8760(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 x = (s16)((op[2] << 8) | op[1]);
    s32 y = (s16)((op[4] << 8) | op[3]);
    u16 c = (op[6] << 8) | op[5];
    s32 d = (op[10] << 24) | (op[9] << 16) | (op[8] << 8) | op[7];
    UnkBattleObj *obj = D_004FDFD0->objs[(u8)func_0030A0A0(op[0])];

    if (obj != NULL) {
        func_003061A0(obj, x, y, c, d);
    }
    D_0048FD9C += 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8760);
#endif

s32 func_002F8870(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkBattleObj *obj = D_004FDFD0->objs[(u8)func_0030A0A0(op[0])];

    if (obj != NULL) {
        func_003060A0(obj, op[1]);
    }
    D_0048FD9C += 2;
    return 1;
}

s32 func_002F88F0(void) {
    func_00305D00(D_004FDFD0, func_0030A0A0(D_0048FD40[D_0048FD9C]));
    D_0048FD9C += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F8950(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    u8 id = func_0030A0A0(op[0]);
    s32 x = (op[2] << 8) | op[1];
    s32 y = (op[4] << 8) | op[3];

    func_00309BE0(D_004FDFD0->objs[id], (op[6] << 8) | op[5],
                  (op[10] << 24) | (op[9] << 16) | (op[8] << 8) | op[7], x / 256.0f, y / 256.0f);
    D_0048FD9C += 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8950);
#endif

#ifdef NON_MATCHING
s32 func_002F8A50(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    u8 a = (u64)op[1];
    s32 b = (u16)(op[2] | (op[3] << 8));
    s32 c = (u16)(op[4] | (op[5] << 8));
    UnkBattleObj *obj = D_004FDFD0->objs[(u8)func_0030A0A0(op[0])];

    if (obj != NULL) {
        func_00309C80(obj, a, b, c);
    }
    D_0048FD9C += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8A50);
#endif

s32 func_002F8B20(void) {
    UnkBattleObj *obj = D_004FDFD0->objs[(u8)func_0030A0A0(D_0048FD40[D_0048FD9C])];

    if (obj != NULL) {
        obj->flags |= 4;
    }
    D_0048FD9C += 1;
    return 1;
}

s32 func_002F8B90(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    u8 a = op[1];
    UnkBattleObj *obj = D_004FDFD0->objs[(u8)func_0030A0A0(op[0])];

    if (obj != NULL) {
        func_00309B60(obj, a);
    }
    /* The original advances the script pointer, not the offset (docs/game-engine.md, quirks). */
    D_0048FD40 += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Copies side op[0]'s record over side op[1]'s. */
s32 func_002F8C10(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkBattleSide *src = D_004FDFD0->sides[(u8)func_0030A0A0(op[0])];
    UnkBattleSide *dst = D_004FDFD0->sides[(u8)func_0030A0A0(op[1])];

    *dst = *src;
    D_0048FD9C += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8C10);
#endif

UnkSideCell &UnkSideCell::operator=(const UnkSideCell &o) {
    a = o.a;
    b = o.b;
    c = o.c;
    d = o.d;
    e = o.e;
    return *this;
}

#ifdef NON_MATCHING
/* Moves the objects first..last by (dx, dy) from their positions. */
s32 func_002F8E10(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 c = (u16)(op[6] | (op[7] << 8));
    u8 last = op[1];
    u8 i = op[0];
    s32 dx = (s16)(op[2] | (op[3] << 8));
    s32 dy = (s16)(op[4] | (op[5] << 8));
    s32 d = (u16)(op[8] | (op[9] << 8));

    for (; i <= last; i++) {
        UnkBattleObj *obj = D_004FDFD0->objs[i];

        if (obj != NULL) {
            func_003061A0(obj, dx + obj->x, dy + obj->y, c, d);
        }
    }
    D_0048FD9C += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8E10);
#endif

s32 func_002F8F60(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 a = (u16)(op[1] | (op[2] << 8)) << 16;
    s8 b = op[3];
    UnkBattleObj *obj = D_004FDFD0->objs[(u8)func_0030A0A0(op[0])];

    if (obj != NULL) {
        func_00309C40(obj, a, b);
        func_003066B0(obj);
    }
    D_0048FD9C += 4;
    return 1;
}

/* Places object op[0] at (x, y) relative to object op[1]: the low and high nibbles of op[2]
 * pick the anchor on each axis (1 and 2: two edges). */
s32 func_002F9020(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 ox = (s16)(op[3] | (op[4] << 8));
    s32 oy = (s16)(op[5] | (op[6] << 8));
    s32 ref = op[1];
    s32 ax = op[2] & 0xF;
    s32 ay = op[2] >> 4;
    f32 x = ox;
    f32 y = oy;
    UnkBattleObj *obj = D_004FDFD0->objs[(u8)func_0030A0A0(op[0])];
    UnkBattleObj *base = D_004FDFD0->objs[(u8)func_0030A0A0(ref)];
    UnkVec4 pos;

    if (obj != NULL && base != NULL && obj != base) {
        switch (ax) {
        case 1:
            x += func_00309D50(base) - base->x;
            break;
        case 2:
            x += func_00309E70(base) - base->x;
            break;
        }
        switch (ay) {
        case 1:
            y += func_00309DE0(base) - base->y;
            break;
        case 2:
            y += func_00309F50(base) - base->y;
            break;
        }
        obj->base = base;
        pos.x = x;
        pos.y = y;
        pos.z = 318.0f;
        pos.w = 1.0f;
        func_002B03F0(obj, &pos, 0, 0);
    } else if (obj != NULL) {
        obj->base = NULL;
    }
    D_0048FD9C += 7;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F9210(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 minX = (u16)(op[1] | (op[2] << 8));
    s32 minY = (u16)(op[3] | (op[4] << 8));
    UnkBattleObj *obj = D_004FDFD0->objs[(u8)func_0030A0A0(op[0])];

    if (obj != NULL) {
        UnkBattlePanel *panel = ((UnkBattleMsgs *)D_004FDFD0->unk3884)->panels[func_00305E40(D_004FDFD0, obj)];
        s32 x = func_0030EFB0(panel, panel);
        s32 y = func_0030F040(panel, panel);

        if (x < minX) {
            x = minX;
        }
        if (y < minY) {
            y = minY;
        }
        func_0030F660(panel, x + (panel->unk1A20 << 8) / panel->unk1A30,
                      y + (panel->unk1A22 << 8) / panel->unk1A32 + 1);
    }
    D_0048FD9C += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F9210);
#endif

s32 func_002F9360(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];

    func_0030A170(func_0030A050(), op[0]);
    D_0048FD9C += 1;
    return 1;
}

s32 func_002F93C0(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 kind;
    s32 x, y, c, d;
    UnkBattleObj *obj;
    UnkVec4 pos;

    obj = D_004FDFD0->objs[(u8)func_0030A0A0(op[0])];
    kind = func_0032E310(op[1], 0);
    x = (s16)((op[3] << 8) | op[2]);
    y = (s16)((op[5] << 8) | op[4]);
    c = (u16)((op[7] << 8) | op[6]);
    d = (op[11] << 24) | (op[10] << 16) | (op[9] << 8) | op[8];

    func_00309C40(obj, 0x10, 1);
    obj->kind = kind;
    pos.x = x;
    pos.y = y;
    pos.z = 318.0f;
    pos.w = 1.0f;
    func_002B03F0(&obj->sub, &pos, c, d);
    D_0048FD9C += 12;
    return 1;
}

s32 func_002F9520(void) {
    return 1;
}

s32 func_002F9530(void) {
    return 1;
}

s32 func_002F9540(void) {
    return 1;
}

s32 func_002F9550(void) {
    return 1;
}

s32 func_002F9560(void) {
    return 1;
}

s32 func_002F9570(void) {
    return 1;
}

s32 func_002F9580(void) {
    return 1;
}

s32 func_002F9590(void) {
    return 1;
}

s32 func_002F95A0(void) {
    return 1;
}

s32 func_002F95B0(void) {
    return 1;
}

s32 func_002F95C0(void) {
    return 1;
}

s32 func_002F95D0(void) {
    return 1;
}

s32 func_002F95E0(void) {
    return 1;
}

s32 func_002F95F0(void) {
    return 1;
}

s32 func_002F9600(void) {
    return 1;
}

s32 func_002F9610(void) {
    return 1;
}

s32 func_002F9620(void) {
    return 1;
}

s32 func_002F9630(void) {
    return 1;
}

s32 func_002F9640(void) {
    return 1;
}

s32 func_002F9650(void) {
    return 1;
}

s32 func_002F9660(void) {
    return 1;
}

s32 func_002F9670(void) {
    return 1;
}

s32 func_002F9680(void) {
    return 1;
}

s32 func_002F9690(void) {
    return 1;
}

s32 func_002F96A0(void) {
    return 1;
}

s32 func_002F96B0(void) {
    return 1;
}

s32 func_002F96C0(void) {
    return 1;
}

s32 func_002F96D0(void) {
    return 1;
}

s32 func_002F96E0(void) {
    return 1;
}

s32 func_002F96F0(void) {
    return 1;
}

s32 func_002F9700(void) {
    return 1;
}

/* Jumps by the signed 16-bit offset at op[1] if object op[0] exists. */
s32 func_002F9710(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];

    if (D_004FDFD0->objs[op[0]] != NULL) {
        D_0048FD9C += (s16)((op[2] << 8) | op[1]);
        D_0048FD9C += 1;
        return 1;
    }
    D_0048FD9C += 3;
    return 1;
}

s32 func_002F97A0(void) {
    return 1;
}

s32 func_002F97B0(void) {
    return 1;
}

s32 func_002F97C0(void) {
    return 1;
}

s32 func_002F97D0(void) {
    return 1;
}

s32 func_002F97E0(void) {
    return 1;
}

s32 func_002F97F0(void) {
    return 1;
}

s32 func_002F9800(void) {
    return 1;
}

s32 func_002F9810(void) {
    return 1;
}

s32 func_002F9820(void) {
    return 1;
}

s32 func_002F9830(void) {
    return 1;
}

s32 func_002F9840(void) {
    return 1;
}

s32 func_002F9850(void) {
    return 1;
}

s32 func_002F9860(void) {
    return 1;
}

s32 func_002F9870(void) {
    return 1;
}

s32 func_002F9880(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Multi-step opcode (step D_0048FD90): loads the models of 16 card records into the 2D layer's
 * slots 0x34-0x43, one per pass. Returns 0x80 while waiting, 0 to run the opcode again, 1 when
 * done. */
s32 func_002F9890(void) {
    s32 handle = D_0048FDB4;
    void *data;
    s32 key;
    s32 slot;

    switch (D_0048FD90) {
    case 0:
        D_0049BB58 = 0;
        if (D_0048FF30 == 0) {
            D_0049BB60 = 0;
        } else {
            D_0049BB60 = 16;
        }
        D_0048FD90++;
        break;
    case 1:
        D_0049BB68 = D_0048FDE0.cards[D_0049BB60].id;
        if (!(D_0048FDE0.cards[D_0049BB60].flags & 1)) {
            D_0048FD90 = 4;
            return 0;
        }
        slot = D_0049BB58 + 0x34;
        if (D_004FE0D0->units[slot] != NULL) {
            func_0031D990(D_004FE0D0, slot);
        }
        handle = func_002B17D0(0, 7, D_0049BB68);
        D_0048FDB4 = handle;
        D_0048FD90++;
    case 2:
        if (func_002B1F30(handle) == 0) {
            break;
        }
        D_0048FD90++;
    case 3:
        data = func_002B1EA0(handle);
        key = D_0049BB68 | 0x70000;
        func_0031D7E0(D_004FE0D0, D_0049BB58 + 0x34, &key, data, 3);
        if (data != NULL) {
            func_0014F610(data);
        }
        D_0048FD90++;
    case 4:
        D_0049BB58++;
        D_0049BB60++;
        if (D_0049BB58 < 16) {
            D_0048FD90 = 1;
            return 0;
        }
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F9890);
#endif
