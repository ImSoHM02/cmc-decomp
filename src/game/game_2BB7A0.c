#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/layer2d.h"
#include "game/keymgr.h"

/* Event-script opcode handlers for the sound objects of D_00503A40, the board's view mode and the
 * camera (docs/game-engine.md, "Event scripts"). Compiled as C++, so the func_XXXXXXXX names are
 * declared extern "C" below. */

/* A byte of option bits (D_00493371): bits 4 and 5 make text windows skip their wait. */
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

typedef struct UnkBankView {
    /* 0x0 */ void **items;
} UnkBankView;

/* A sound id with its group and kind bytes, passed by value (func_002BCF00). */
typedef union UnkPlayKey {
    /* 0x0 */ s32 all;
    /* 0x0 */ u16 id;
} UnkPlayKey;

/* The script registers D_0048FDB4-D_0048FDD0 (game_2B7750's). */
typedef union UnkScriptReg {
    s32 w;
    s16 h;
    u16 hu;
    u8 b;
} UnkScriptReg;

/* A 64-bit time in rows of 0x118 bytes: one row per camera node (func_002BE5A0). */
typedef struct UnkClock {
    /* 0x000 */ s64 value;
    /* 0x008 */ char pad008[0x110];
} UnkClock;

/* The board D_005033A0 (view; game_35A5E0 has the full one). */
typedef struct UnkBoardView {
    /* 0x000 */ u32 flags;
    /* 0x004 */ u8 *sizes[8]; /* width and height first */
    /* 0x024 */ s32 size;
    /* 0x028 */ char pad28[0x1D];
    /* 0x045 */ u8 unk45;
    /* 0x046 */ u8 unk46;
} UnkBoardView;

extern "C" {

extern s32 (*jtbl_004152E0[])(void);
extern s32 (*jtbl_004152F0[])(void);
extern s32 (*jtbl_00415300[])(void);

extern UnkScriptReg D_0048FDB4;
extern u8 D_0048FF2F;
extern UnkOptionBits D_00493371;
extern f32 D_004FE940;
extern f32 D_004FE944;
extern f32 D_004FE948;
extern UnkClock D_00503440[];
extern UnkClock D_00503450[];
extern UnkBankView *D_005032D0;
extern UnkBoardView *D_005033A0;

void func_001DD3F0(UnkLayerVec4 *out, UnkLayerVec4 *in, igMatrix44f *m);
void func_002AFF50(UnkKeyItem *item, UnkLayerVec4 *scale, s32 time, s32 mode);
void func_002B03F0(UnkKeyItem *item, UnkLayerVec4 *pos, s32 time, s32 mode);
void func_002B04E0(void *anim, s32 arg1, s32 arg2, f32 target);
void func_002B0540(void *anim, s32 arg1, s32 arg2, f32 target);
void func_002B0870(UnkKeyItem *item, UnkLayerVec4 *angles, s32 time, s32 mode);
void func_002B2810(UnkCamNode *cam, UnkLayerVec4 *pos, s32 time, s32 mode);
void func_002B2850(UnkCamNode *cam, UnkLayerVec4 *pos, s32 time, s32 mode);
void func_002B2860(UnkCamNode *cam, f32 value, s32 time, s32 mode);
igMatrix44f *func_002B3060(UnkCamNode *cam);
void func_002B3100(UnkPose *saved, UnkCamNode *cam);
void func_002B4B90(UnkCamSlots *slots, s32 index);
s32 func_0032E310(u8 code, s32 start);
s32 func_0036CED0(void);
s32 func_002DE5B0(s32 arg0, s32 arg1);
s32 func_0031EAF0(UnkLayer2D *set, s32 key);
s32 func_00340270(UnkBankView *bank, s32 key);
void func_00373860(UnkKeyItem *item, s32 on);
void func_00373890(UnkKeyItem *item, u8 value);
void func_003738B0(UnkKeyItem *item, u8 value);
void func_00373B40(UnkKeyItem *item, s32 value, s8 arg);
void func_00375A80(UnkKeyItem *item, s32 arg);
s32 func_00377660(UnkKeyMgr *mgr);
s32 func_00377690(UnkKeyMgr *mgr);
void func_003768F0(UnkKeyItem *item, s32 flag);
void func_002C1730(u8 arg);
void func_0036CD80(s8 arg);
void func_0036D760(u8 arg0, s16 arg1, u8 arg2);
void func_0036D8E0(u8 arg);
void func_0036DCC0(u8 mode, s32 arg);
s32 func_002BB7A0(void); s32 func_002BB860(void); s32 func_002BB8F0(void); s32 func_002BB970(void);
s32 func_002BB980(void); s32 func_002BB990(void); s32 func_002BB9A0(void); s32 func_002BBA20(void);
s32 func_002BBB10(void); s32 func_002BBC40(void); s32 func_002BBD10(void); s32 func_002BBDF0(void);
s32 func_002BBE50(void); s32 func_002BBEB0(void); s32 func_002BC100(void); s32 func_002BC200(void);
s32 func_002BC250(void); s32 func_002BC270(void); s32 func_002BC8F0(void); s32 func_002BC9A0(void);
s32 func_002BCAA0(void); s32 func_002BCB30(void); s32 func_002BCB40(void); s32 func_002BCBB0(void);
s32 func_002BCD30(void); s32 func_002BCEA0(void); s32 func_002BCED0(void); s32 func_002BCF00(void);
s32 func_002BD020(void); s32 func_002BD030(void); s32 func_002BD040(void); s32 func_002BD0B0(void);
s32 func_002BD240(void); s32 func_002BD3B0(void); s32 func_002BD3E0(void); s32 func_002BD450(void);
s32 func_002BD980(void); s32 func_002BDCB0(void); s32 func_002BE190(void); s32 func_002BE1C0(void);
s32 func_002BE1D0(void); s32 func_002BE1E0(void); s32 func_002BE1F0(void); s32 func_002BE200(void);
s32 func_002BE230(void); s32 func_002BE2D0(void); s32 func_002BE2F0(void); s32 func_002BE500(void);
s32 func_002BE520(void); s32 func_002BE5A0(void); s32 func_002BE740(void); s32 func_002BEB70(void);
s32 func_002BEBD0(void); s32 func_002BF4F0(void); s32 func_002BF530(void); s32 func_002BF580(void);
s32 func_002BF6F0(void); s32 func_002BF730(void); s32 func_002BF750(void); s32 func_002BF760(void);
s32 func_002BF900(void); s32 func_002BF990(void); s32 func_002BFA00(void); s32 func_002BFA10(void);

}

#ifdef NON_MATCHING
s32 func_002BB7A0(void) {
    u8 index = D_0048FD40.code[D_0048FD40.pos];
    if (D_00493371.bit5) {
        D_0048FD40.pos += 1;
        return 1;
    }
    if (D_00503A40->items[index] != NULL ? true : false) {
        func_003768F0(D_00503A40->items[index], 0x8000);
        func_00373860(D_00503A40->items[index], 1);
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BB7A0);
#endif

#ifdef NON_MATCHING
s32 func_002BB860(void) {
    u8 index = D_0048FD40.code[D_0048FD40.pos];
    UnkKeyItem *item = D_00503A40->items[index];
    if (D_00503A40->items[index] != NULL ? true : false) {
        if ((item->flags & 1) && item->unkF4) {
            return 0x80;
        }
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BB860);
#endif

#ifdef NON_MATCHING
s32 func_002BB8F0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 on = op[1] != 0 ? 1 : 0;
    UnkKeyItem *item = D_00503A40->items[op[0]];
    if (item != NULL ? true : false) {
        func_00373860(item, on);
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BB8F0);
#endif

s32 func_002BB970(void) {
    return 1;
}

s32 func_002BB980(void) {
    return 1;
}

s32 func_002BB990(void) {
    return 1;
}

s32 func_002BB9A0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_00373B40(D_00503A40->items[op[0]], (u16)(op[1] | (op[2] << 8)) << 16, (s8)op[3]);
    D_0048FD40.pos += 4;
    return 1;
}

s32 func_002BBA20(void) {
    UnkLayerVec4 pos;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    f32 x = (s16)(op[1] | (op[2] << 8));
    f32 y = (s16)(op[3] | (op[4] << 8));
    s32 time = (u16)(op[5] | (op[6] << 8));
    s32 mode = (u16)(op[7] | (op[8] << 8));
    UnkKeyItem *item = D_00503A40->items[op[0]];
    if (item != NULL ? true : false) {
        pos.x = x;
        pos.y = y;
        pos.z = 318.0f;
        pos.w = 1.0f;
        func_002B03F0(item, &pos, time, mode);
    }
    D_0048FD40.pos += 9;
    return 1;
}

s32 func_002BBB10(void) {
    UnkLayerVec4 scale;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    f32 base = (u32)(u16)(op[1] | (op[2] << 8));
    f32 x = (s16)(op[3] | (op[4] << 8)) / base;
    f32 y = (s16)(op[5] | (op[6] << 8)) / base;
    s32 time = (u16)(op[7] | (op[8] << 8));
    s32 mode = (u16)(op[9] | (op[10] << 8));
    UnkKeyItem *item = D_00503A40->items[op[0]];
    scale.x = x;
    scale.y = y;
    scale.z = 1.0f;
    scale.w = 1.0f;
    func_002AFF50(item, &scale, time, mode);
    D_0048FD40.pos += 11;
    return 1;
}

s32 func_002BBC40(void) {
    UnkLayerVec4 angles;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    f32 z = (s16)(u16)(op[1] | (op[2] << 8)) / 1000.0f;
    s32 time = (u16)(op[3] | (op[4] << 8));
    s32 mode = (u16)(op[5] | (op[6] << 8));
    UnkKeyItem *item = D_00503A40->items[op[0]];
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = z;
    angles.w = 1.0f;
    func_002B0870(item, &angles, time, mode);
    D_0048FD40.pos += 7;
    return 1;
}

s32 func_002BBD10(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    f32 b = (s16)(u16)(op[3] | (op[4] << 8));
    UnkKeyItem *item = D_00503A40->items[op[0]];
    func_002B04E0(item->anim60, 0, 0, -(f32)(s16)(u16)(op[1] | (op[2] << 8)));
    func_002B0540(item->anim60, 0, 0, -b);
    D_0048FD40.pos += 5;
    return 1;
}

s32 func_002BBDF0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_003738B0(D_00503A40->items[op[0]], op[1]);
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_002BBE50(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_00373890(D_00503A40->items[op[0]], op[1]);
    D_0048FD40.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002BBEB0(void) {
    UnkLayerVec4 v;
    UnkLayerVec4 pos;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)];
    s32 time = (u16)(op[6] | (op[7] << 8));
    s32 ox = op[2] | (op[3] << 8);
    s32 value = op[8] | (op[9] << 8) | (op[10] << 16) | (op[11] << 24);
    s16 oy = (s16)(op[4] | (op[5] << 8));
    v.x = actor->cur.pos.x;
    v.y = actor->cur.pos.y;
    v.z = actor->cur.pos.z;
    v.w = actor->cur.pos.w;
    func_001DD3F0(&v, &v, (igMatrix44f *)D_004877F8->pad108);
    func_001DD3F0(&v, &v, func_002B3060(D_004877F8));
    v.x = (s16)ox + (640.0f * (1.0f + (1.2f * v.x) / v.z)) / 2.0f;
    v.y = oy + (448.0f * (1.0f + (1.1f * v.y) / v.z)) / 2.0f;
    pos.x = (s32)v.x;
    pos.y = (s32)v.y;
    pos.z = 318.0f;
    pos.w = 1.0f;
    func_002B03F0(D_00503A40->items[op[0]], &pos, time, value);
    D_0048FD40.pos += 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BBEB0);
#endif

s32 func_002BC100(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 index = op[0];
    s32 value = (u16)(op[2] | (op[3] << 8));
    switch (op[1]) {
    case 0:
        D_00503A40->items[index]->link = D_004FE0D0->units[value];
        break;
    case 1:
        D_00503A40->items[index]->link = D_005032D0->items[value];
        break;
    case 2:
        D_00503A40->items[index]->link = D_00503A40->items[value];
        break;
    }
    D_0048FD40.pos += 4;
    return 1;
}

s32 func_002BC200(void) {
    D_00503A40->items[D_0048FD40.code[D_0048FD40.pos]]->link = NULL;
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002BC250(void) {
    D_0048FD40.pos += 4;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BC270);

#ifdef NON_MATCHING
s32 func_002BC8F0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    f32 rate = (u32)(u16)(op[1] | (op[2] << 8));
    f32 value = 100.0f / rate;
    UnkKeyItem *item = D_00503A40->items[op[0]];
    if (item != NULL ? true : false) {
        item->unkA0 = value;
    }
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BC8F0);
#endif

#ifdef NON_MATCHING
s32 func_002BC9A0(void) {
    UnkRGBA color;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkKeyItem *item = D_00503A40->items[op[0]];
    color.r = (u32)(op[1] * 0xCD) / 255;
    color.g = (u32)(op[2] * 0xCD) / 255;
    color.b = (u32)(op[3] * 0xCD) / 255;
    color.a = op[4];
    func_0031F700((UnkChannel *)item->channelA4, &color, (u16)(op[5] | (op[6] << 8)), (u16)(op[7] | (op[8] << 8)));
    D_0048FD40.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BC9A0);
#endif

s32 func_002BCAA0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 index = op[0];
    s32 on = op[1] != 0 ? 1 : 0;
    D_00503A40->items[index]->flags |= 0x1000;
    if (on) {
        func_00375A80(D_00503A40->items[index], on);
    }
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_002BCB30(void) {
    return 1;
}

s32 func_002BCB40(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    D_00503A40->data[op[0]] = op[1] | (op[2] << 8) | (op[3] << 16) | (op[4] << 24);
    D_0048FD40.pos += 5;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002BCBB0(void) {
    s32 hit = 0;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u32 value = op[2] | (op[3] << 8) | (op[4] << 16) | (op[5] << 24);
    u32 cur = D_00503A40->data[op[0]];
    switch (op[1]) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    case 0x30:
        if (cur & value) {
            hit = 1;
        }
        break;
    case 0x31:
        if (cur ^ value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return func_002DE5B0(0, 8);
    }
    D_0048FD40.pos += 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BCBB0);
#endif

#ifdef NON_MATCHING
s32 func_002BCD30(void) {
    s32 hit = 0;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u32 value = op[2] | (op[3] << 8) | (op[4] << 16) | (op[5] << 24);
    u32 cur = D_00503A40->data[op[0]];
    switch (op[1]) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    case 0x30:
        if (cur & value) {
            hit = 1;
        }
        break;
    case 0x31:
        if (cur ^ value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return 0x80;
    }
    D_0048FD40.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BCD30);
#endif

s32 func_002BCEA0(void) {
    return func_00377660(D_00503A40) != 0 ? 1 : 0x80;
}

s32 func_002BCED0(void) {
    return func_00377690(D_00503A40) != 0 ? 1 : 0x80;
}

#ifdef NON_MATCHING
s32 func_002BCF00(void) {
    s32 result;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkKeyItem *item = D_00503A40->items[op[0]];
    s32 group = op[2];
    s32 id = (u16)(op[3] | (op[4] << 8));
    s32 kind = op[5];
    UnkKeySound *sound = &item->sounds[op[1]];
    if (sound->handle.index == 0xFFFF) {
        switch (sound->kind) {
        case 0: {
            UnkPlayKey key;
            key.all = (kind << 24) | (group << 16) | id;
            result = func_0031EAF0(D_004FE0D0, key.all);
            break;
        }
        case 1: {
            UnkPlayKey key;
            key.all = (kind << 24) | (group << 16) | id;
            result = func_00340270(D_005032D0, key.all);
            break;
        }
        default:
            result = -1;
            break;
        }
        if (result >= 0) {
            sound->handle.index = result;
            sound->flags |= 2;
        }
    }
    D_0048FD40.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BCF00);
#endif

s32 func_002BD020(void) {
    return 1;
}

s32 func_002BD030(void) {
    return 1;
}

s32 func_002BD040(void) {
    if (D_00503A40->items[D_0048FD40.code[D_0048FD40.pos]] != NULL ? true : false) {
        return func_002DE5B0(0, 3);
    }
    return func_002DE5B0(1, 3);
}

s32 func_002BD0B0(void) {
    s32 hit = 0;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    f32 value = (u32)(u16)(op[2] | (op[3] << 8));
    f32 cur = D_00503A40->items[op[0]]->volume;
    switch (op[1]) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return func_002DE5B0(0, 6);
    }
    D_0048FD40.pos += 6;
    return 1;
}

s32 func_002BD240(void) {
    s32 hit = 0;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    f32 value = (u32)(u16)(op[2] | (op[3] << 8));
    f32 cur = D_00503A40->items[op[0]]->volume;
    switch (op[1]) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return 0x80;
    }
    D_0048FD40.pos += 4;
    return 1;
}

s32 func_002BD3B0(void) {
    return jtbl_004152E0[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
s32 func_002BD3E0(void) {
    UnkUnit *unit = D_004FE0D0->units[(u16)(D_0048FD40.code[2] + 0x20)];
    if (unit != NULL ? true : false) {
        unit->record = D_0048FF2F - 1;
        unit->dirty |= 3;
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BD3E0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BD450);

INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BD980);

INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BDCB0);

s32 func_002BE190(void) {
    return jtbl_004152F0[D_0048FD40.args[0]]();
}

s32 func_002BE1C0(void) {
    return 1;
}

s32 func_002BE1D0(void) {
    return 1;
}

s32 func_002BE1E0(void) {
    return 1;
}

s32 func_002BE1F0(void) {
    return 1;
}

s32 func_002BE200(void) {
    return jtbl_00415300[D_0048FD40.args[0]]();
}

s32 func_002BE230(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 mode = op[0];
    s32 on = op[1];
    s32 arg = 0;
    switch (mode) {
    case 6:
        D_0048FD40.pos += 1;
        arg = (u8)on;
        break;
    }
    if (on) {
        if (D_005033A0 != NULL) {
            D_005033A0->unk45 = mode;
        }
    }
    func_0036DCC0(mode, arg);
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_002BE2D0(void) {
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002BE2F0(void) {
    UnkLayerVec4 angles;
    UnkLayerVec4 angles2;
    UnkLayerVec4 pos;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 time = (op[1] << 8) | op[0];
    D_004877F8->unk2C0.value = 0.0f;
    func_0036DCC0(11, 0);
    D_005033A0->unk45 = 11;
    pos.x = D_004FE940;
    pos.y = D_004FE944;
    pos.z = D_004FE948;
    if (!(D_005033A0->flags & 1)) {
        pos.y = 0.0f;
    }
    func_002B2810(D_004877F8, &pos, time, 4);
    if (D_005033A0->unk46 == 11) {
        angles.x = 0.698131561f;
        angles.y = -2.35619402f;
        angles.z = 0.0f;
        angles.w = 1.0f;
        func_002B0870((UnkKeyItem *)D_004877F8, &angles, time, 4);
        func_002B2860(D_004877F8, 90.0f, time / 10, 4);
        func_0036DCC0(11, 0);
        D_005033A0->unk45 = 11;
    } else {
        angles2.x = 0.872664452f;
        angles2.y = -2.35619402f;
        angles2.z = 0.0f;
        angles2.w = 1.0f;
        func_002B0870((UnkKeyItem *)D_004877F8, &angles2, time, 4);
        func_002B2860(D_004877F8, 150.0f, time / 10, 4);
        func_0036DCC0(12, 0);
        D_005033A0->unk45 = 12;
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BE2F0);
#endif

s32 func_002BE500(void) {
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002BE520(void) {
    if ((s32)D_0048FD40.step <= 0) {
        D_0048FDB4.w = D_004877F0->current;
        D_0048FD40.step += 1;
    } else {
        func_002B4B90(D_004877F0, D_0048FDB4.w);
    }
    if (func_0036CED0() != 0) {
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BE520);
#endif

#ifdef NON_MATCHING
s32 func_002BE5A0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    f32 limit = (u32)(u16)(op[0] | (op[1] << 8));
    f32 a;
    s32 result;
    u16 cur;
    if ((s32)D_0048FD40.step <= 0) {
        D_0048FDB4.w = D_004877F0->current;
        D_0048FD40.step += 1;
    } else {
        func_002B4B90(D_004877F0, D_0048FDB4.w);
    }
    cur = D_004877F0->current;
    a = (f32)(D_00503450[cur].value * 3 / 12500) / 4000.0f;
    result = 0x80;
    if (a - (f32)(D_00503440[cur].value * 3 / 12500) / 4000.0f <= limit) {
        result = 1;
        D_0048FD40.pos += 2;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BE5A0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BE740);

s32 func_002BEB70(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_002C1730(op[1]);
    func_0036D8E0(op[0]);
    D_0048FD40.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BEBD0);

s32 func_002BF4F0(void) {
    if (D_005033A0 != NULL) {
        func_0036DCC0(D_005033A0->unk45, 0);
    }
    return 1;
}

s32 func_002BF530(void) {
    func_0036CD80((s8)D_0048FD40.code[D_0048FD40.pos]);
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002BF580(void) {
    UnkLayerVec4 pos;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 time = (u16)((op[7] << 8) | op[6]);
    s32 mode = (u16)((op[9] << 8) | op[8]);
    s32 half = (D_005033A0->sizes[D_005033A0->size][0] * 10) / 2;
    pos.x = (s16)((op[1] << 8) | (op[0] + half));
    pos.y = (s16)((op[3] << 8) | op[2]);
    half = (D_005033A0->sizes[D_005033A0->size][1] * 10) / 2;
    pos.z = (s16)((op[4] + half) | (op[5] << 8));
    func_002B2810(D_004877F8, &pos, time, mode);
    D_0048FD40.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BF580);
#endif

s32 func_002BF6F0(void) {
    if (D_0048FD40.code[D_0048FD40.pos] != 0) {
        D_0048FD40.pos += 8;
    } else {
        D_0048FD40.pos += 1;
    }
    return 1;
}

s32 func_002BF730(void) {
    D_0048FD40.step += 1;
    return 1;
}

s32 func_002BF750(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002BF760(void) {
    UnkLayerVec4 pos;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 time = (u16)(op[1] | (op[2] << 8));
    s32 mode = (u16)(op[3] | (op[4] << 8));
    func_002C1730(op[0]);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = pos.x;
    pos.w = 1.0f;
    if (D_004877F8->unk2C0.indices[0] != 0xFF) {
        UnkStageEntry *entry = D_004869B0->entries[D_004877F8->unk2C0.indices[0]];
        pos.x = entry->pose.t.pos.x;
        pos.y = entry->pose.t.pos.y;
        pos.z = entry->pose.t.pos.z;
        pos.w = entry->pose.t.pos.w;
        if (D_004877F8->unk2C0.indices[1] != 0xFF) {
            f32 x;
            f32 y;
            f32 z;
            f32 w;
            entry = D_004869B0->entries[D_004877F8->unk2C0.indices[1]];
            x = entry->pose.t.pos.x;
            y = entry->pose.t.pos.y;
            z = entry->pose.t.pos.z;
            w = entry->pose.t.pos.w;
            pos.x += x;
            pos.y += y;
            pos.z += z;
            pos.w += w;
            pos.x *= 0.5f;
            pos.y *= 0.5f;
            pos.z *= 0.5f;
            pos.w *= 0.5f;
        }
    }
    func_002B2850(D_004877F8, &pos, time, mode);
    D_0048FD40.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", func_002BF760);
#endif

s32 func_002BF900(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    if (*op & 0x80) {
        D_005033A0->unk45 = 10;
    } else {
        D_005033A0->unk45 = 9;
    }
    func_0036DCC0(D_005033A0->unk45, *op & 0x7F);
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002BF990(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_0036D760(op[0], (s16)((op[2] << 8) | op[1]), op[3]);
    D_0048FD40.pos += 4;
    return 1;
}

s32 func_002BFA00(void) {
    return 1;
}

s32 func_002BFA10(void) {
    s32 bits = D_0048FD40.code[D_0048FD40.pos];
    if (bits == 0xFF) {
        func_002B3100(&D_004877F8->saved, D_004877F8);
    } else {
        if (bits & 1) {
            UnkCamNode *cam = D_004877F8;
            cam->saved.t.rot.x = cam->pose.t.rot.x;
            cam->saved.t.rot.y = cam->pose.t.rot.y;
            cam->saved.t.rot.z = cam->pose.t.rot.z;
            cam->saved.t.rot.w = cam->pose.t.rot.w;
        }
        if (bits & 2) {
            UnkCamNode *cam = D_004877F8;
            cam->savedPos.x = cam->pos.x;
            cam->savedPos.y = cam->pos.y;
            cam->savedPos.z = cam->pos.z;
            cam->savedUnk80 = cam->unk80;
        }
        if (bits & 4) {
            D_004877F8->savedUnk84 = D_004877F8->unk84;
        }
    }
    D_0048FD40.pos += 1;
    return 1;
}
