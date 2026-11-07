#include "common.h"
#include "game/script.h"
#include "game/actor.h"

/* Event-script opcode handlers for the battle actors (docs/game-engine.md, "Event scripts").
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The object at D_00486550 (view; game_2A7270's UnkFlagsObj). */
typedef struct UnkFlagsObj UnkFlagsObj;

/* The pad state D_00486810 points to (view): buttons held at 0x100, pressed at 0x102. */
typedef struct UnkPadState {
    /* 0x000 */ char pad000[0x100];
    /* 0x100 */ u16 held;
    /* 0x102 */ u16 pressed;
} UnkPadState;

/* Option bits at D_00493370 (view). */
typedef struct UnkOptions {
    /* 0x0 */ u8 unk0_0 : 2;
    /* 0x0 */ u8 skipWait : 1;
    /* 0x0 */ u8 unk0_3 : 5;
} UnkOptions;

/* A player record of the battle state (0x54 bytes from 0x8C8; view). */
typedef struct UnkPlayer {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ char pad04[0x14];
    /* 0x18 */ u32 unk18;
    /* 0x1C */ UnkBits8 bits1C;
    /* 0x1D */ char pad1D[0x37];
} UnkPlayer;

/* The battle state at D_0048FDE0 (view). */
typedef struct UnkBattleState {
    /* 0x0000 */ char pad0000[0x8C8];
    /* 0x08C8 */ UnkPlayer players[2];
    /* 0x0970 */ char pad0970[0x1088];
    /* 0x19F8 */ u8 records[0x190][8];
} UnkBattleState;

/* The attack state flags at D_004FE148 (docs/game-engine.md, "Event scripts"). */
typedef struct UnkAttackFlags {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 side : 2;
    u8 mode : 2;
    u8 bit7 : 1;
} UnkAttackFlags;

typedef struct UnkSlotState UnkSlotState;

extern "C" {

extern s32 (*jtbl_00415DF0[])(void);
extern s32 (*jtbl_00415E00[])(void);
extern s32 (*jtbl_004410D0[])(void);

extern UnkFlagsObj D_00486550;
extern UnkPadState *D_00486810;
extern UnkOptions D_00493370;
extern f32 D_0049339C;
extern UnkBattleState D_0048FDE0;
extern u16 D_0048FF2C;
extern u8 D_0048FF2F;
extern u8 D_0048FF30;
extern u16 D_004906A8;
extern u32 D_004906C0[][0x15];
extern u16 D_004906FC;
extern u8 D_00492458;
extern u8 D_00492459;
extern u8 D_0049245A;
extern u8 D_0049245B;
extern u8 D_0049245C;
extern u8 D_0049245D;
extern u8 D_0049245E;
extern u8 D_0049245F;
extern s32 D_004FE900;
extern UnkActor *D_004FE0E0;
extern UnkActor *D_004FE0E4;
extern UnkSlotState D_004FE10C;
extern s16 D_004FE112;
extern UnkBits8 D_004FE120;
extern UnkBits8 D_004FE13C;
extern UnkAttackFlags D_004FE148;
extern u16 D_004FE966;
extern u32 D_004FEAA8[][0x90];
extern u8 D_0050323B;
extern u8 D_0050323D;

u16 func_002AB2D0(UnkFlagsObj *obj, u16 value);
s32 func_002AB2E0(UnkFlagsObj *obj, u8 a, u8 b);
u32 func_002AB2F0(UnkFlagsObj *obj, u32 mask, s32 mode);
void func_002AB330(UnkFlagsObj *obj, u8 value);
void func_002AA7D0(UnkFlagsObj *obj, u8 a, s64 time, u8 b);
void func_002A8E30(void);
void func_002A9A00(u8 arg0, u16 arg1);
s32 func_002A9B80(void);
s32 func_002DE550(s32 arg0);
s32 func_002DE5B0(s32 arg0, s32 arg1);
void func_00318810(u16 flag);
s32 func_00318890(u16 flag);
void func_003916E0(UnkActor *actor, s32 arg1);
void func_00396850(UnkActor *actor, s32 arg1);
void func_0032A620(UnkActor *actor);
void func_0032C250(UnkSlotState *state, UnkActor *actor, UnkActor *target, s32 arg3, s32 arg4);
/* game_32B1C0 defines it with three parameters; the callers here pass five. */
void func_0032C290(UnkSlotState *state, UnkActor *actor, UnkActor *other, s32 arg3, s32 arg4);
void func_0032C5D0(void);
void func_0032DE30(u8 slot);
s32 func_0032E310(s32 code, s32 start);
bool func_0032E3D0(UnkActor *actor);
void func_00377C20(UnkActor *actor, s32 a, s32 b, s32 c, s32 d);
s32 func_002DF9B0(void); s32 func_002DF9E0(void); s32 func_002DFA20(void); s32 func_002DFAB0(void);
s32 func_002DFB10(void); s32 func_002DFB40(void); s32 func_002DFBE0(void); s32 func_002DFD00(void);
s32 func_002DFD70(void); s32 func_002DFDE0(void); s32 func_002DFED0(void); s32 func_002DFF50(void);
s32 func_002E00C0(void); s32 func_002E00E0(void); s32 func_002E0110(void); s32 func_002E0230(void);
s32 func_002E02F0(void); s32 func_002E0310(void); s32 func_002E0390(void); s32 func_002E0470(void);
s32 func_002E0540(void); s32 func_002E0630(void); s32 func_002E06D0(void); s32 func_002E0930(void);
s32 func_002E09D0(void); s32 func_002E0A20(void); s32 func_002E0A70(void); s32 func_002E0A80(void);
s32 func_002E0B70(void); s32 func_002E0C10(void); s32 func_002E0C50(void); s32 func_002E0C60(void);
s32 func_002E0C70(void); s32 func_002E0C80(void); s32 func_002E0CD0(void); s32 func_002E0DA0(void);
s32 func_002E0EF0(void); s32 func_002E0F10(void); s32 func_002E0FE0(void); s32 func_002E1050(void);
s32 func_002E1080(void); s32 func_002E1280(void); s32 func_002E1300(void); s32 func_002E1310(void);
s32 func_002E1320(void); s32 func_002E1330(void); s32 func_002E1370(void); s32 func_002E1420(void);
s32 func_002E1480(void); s32 func_002E14F0(void); s32 func_002E1560(void); s32 func_002E1570(void);
s32 func_002E1580(void); s32 func_002E1590(void); s32 func_002E1660(void); s32 func_002E1670(void);
s32 func_002E1680(void); s32 func_002E17D0(void); s32 func_002E17E0(void); s32 func_002E17F0(void);
s32 func_002E1800(void); s32 func_002E1810(void); s32 func_002E1820(void); s32 func_002E1830(void);

}

s32 func_002DF9B0(void) {
    return jtbl_00415DF0[D_0048FDA1]();
}

s32 func_002DF9E0(void) {
    func_002AB2D0(&D_00486550, D_0048FDA2);
    D_0048FD9C -= 5;
    return 1;
}

s32 func_002DFA20(void) {
    if (func_002AB2E0(&D_00486550, D_0048FDA2, D_0048FDA3) != 1) {
        D_0048FD9C = (s16)((D_0048FDA5 << 8) | D_0048FDA4);
        D_0048FD9C += 4;
    } else {
        D_0048FD9C -= 2;
    }
    return 1;
}

s32 func_002DFAB0(void) {
    func_002AB2F0(&D_00486550, (u16)((D_0048FDA3 << 8) | D_0048FDA2), D_0048FDA4);
    D_0048FD9C -= 3;
    return 1;
}

s32 func_002DFB10(void) {
    return jtbl_00415E00[D_0048FDA1]();
}

/* A count of frames (60 a second) in nanoseconds. */
inline s64 Script_frameTime(u8 frames) {
    return (s64)frames * 1000000000 / 60;
}

s32 func_002DFB40(void) {
    u8 a = D_0048FDA3;
    UnkFlagsObj *obj = &D_00486550;

    func_002AA7D0(obj, a, Script_frameTime(D_0048FDA2), D_0048FDA4);
    return 1;
}

#ifdef NON_MATCHING
s32 func_002DFBE0(void) {
    if (D_0048FD94 == 0.0f) {
        D_0048FD94 = Script_frameTime(D_0048FDA2);
        func_002AA7D0(&D_00486550, D_0048FDA3, (s32)D_0048FD94, D_0048FDA4);
        if (D_0048FD94 == 0.0f) {
            return 0x80;
        }
    }
    D_0048FD94 -= D_0049339C;
    if (D_0048FD94 > 0.0f) {
        D_0048FD94 = 0.0f;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002DFBE0);
#endif

s32 func_002DFD00(void) {
    func_002AB330(&D_00486550, D_0048FDA5);
    if (D_00486810->held & (u16)((D_0048FDA2 << 8) | D_0048FDA1)) {
        return func_002DE5B0(0, 3);
    }
    return 1;
}

s32 func_002DFD70(void) {
    func_002AB330(&D_00486550, D_0048FDA5);
    if (D_00486810->pressed & (u16)((D_0048FDA2 << 8) | D_0048FDA1)) {
        return func_002DE5B0(0, 3);
    }
    return 1;
}

s32 func_002DFDE0(void) {
    if (D_0048FD94 == 0.0f) {
        D_0048FD94 = (u16)((D_0048FDA2 << 8) | D_0048FDA1);
        if (!(D_0048FD94 <= 0.0f)) {
            return 0x80;
        }
    }
    if (D_0048FD94 < D_0049339C) {
        D_0048FD94 = 0.0f;
    } else {
        D_0048FD94 -= D_0049339C;
    }
    if (D_0048FD94 == 0.0f) {
        return 0x81;
    }
    return 0x80;
}

s32 func_002DFED0(void) {
    func_002AB330(&D_00486550, D_0048FDA3);
    if (D_00493370.skipWait) {
        return 1;
    }
    return (D_00486810->pressed & (u16)((D_0048FDA2 << 8) | D_0048FDA1)) ? 0x81 : 0x80;
}

#ifdef NON_MATCHING
s32 func_002DFF50(void) {
    func_002AB330(&D_00486550, D_0048FDA5);
    if (D_00493370.skipWait) {
        return 1;
    }
    if (D_0048FD94 == 0.0f) {
        D_0048FD94 = (u16)((D_0048FDA4 << 8) | D_0048FDA3);
        if (!(D_0048FD94 <= 0.0f)) {
            return 0x80;
        }
    }
    if (D_00486810->pressed & (u16)((D_0048FDA2 << 8) | D_0048FDA1)) {
        D_0048FD94 = 0.0f;
        return 0x81;
    }
    D_0048FD94 -= D_0049339C;
    if (D_0048FD94 < 0.0f) {
        D_0048FD94 = 0.0f;
    }
    if (D_0048FD94 == 0.0f) {
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002DFF50);
#endif

s32 func_002E00C0(void) {
    func_002A8E30();
    return 0x81;
}

s32 func_002E00E0(void) {
    return jtbl_004410D0[D_0048FDA1]();
}

#ifdef NON_MATCHING
s32 func_002E0110(void) {
    u16 i;

    D_0048FF2F = 0;
    D_0048FF30 = 0;
    func_00318810(0x452);
    for (i = 0x180; i < 0x200; i++) {
        func_00318810(i);
    }
    func_00318810(0x43E);
    D_004FE900 = 0;
    D_004906A8 = 0;
    D_004906FC = 0;
    for (i = 0; i < 0x190; i++) {
        D_0048FDE0.records[i][0] = 0;
        D_0048FDE0.records[i][1] = 0;
        D_0048FDE0.records[i][2] = 0;
        D_0048FDE0.records[i][3] = 0;
        D_0048FDE0.records[i][4] = 0;
        D_0048FDE0.records[i][5] = 0;
        D_0048FDE0.records[i][6] = 0;
        D_0048FDE0.records[i][7] = 0;
    }
    D_00492458 = 0;
    D_00492459 = 0;
    D_0049245A = 0;
    D_0049245B = 0;
    D_0049245C = 0;
    D_0049245D = 0;
    D_0049245E = 0;
    D_0049245F = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0110);
#endif

#ifdef NON_MATCHING
s32 func_002E0230(void) {
    UnkActor *actor = D_004FEA30;
    u8 i;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->unk1F5 > 0) {
            actor->unk1F5--;
        }
    }
    func_0032C5D0();
    if (D_0048FF2F < 99) {
        if (D_0048FF2F != 0 && D_0048FF2C < 9999) {
            D_0048FF2C++;
        }
        D_0048FF2F++;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0230);
#endif

s32 func_002E02F0(void) {
    D_0048FF30++;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E0310(void) {
    u8 turn = D_0048FF2F;

    for (;;) {
        u8 *op = D_0048FD40 + D_0048FD9C;

        if (turn == op[2] || op[2] == 0xFF) {
            D_0048FD9C = (s16)(D_0048FD9C + ((D_0048FD40[D_0048FD9C + 1] << 8) | D_0048FD40[D_0048FD9C]));
            break;
        }
        D_0048FD9C += 3;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0310);
#endif

#ifdef NON_MATCHING
s32 func_002E0390(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u32 index;

    if (op[2] & 0x80) {
        index = ((u32)D_004FE0E4 - (u32)D_004FEA30) / sizeof(UnkActor);
    } else {
        index = ((u32)D_004FE0E0 - (u32)D_004FEA30) / sizeof(UnkActor);
    }
    if (index == (op[2] & 0x7F)) {
        D_0048FD9C = (s16)(D_0048FD9C + ((D_0048FD40[D_0048FD9C + 1] << 8) | D_0048FD40[D_0048FD9C]));
        return 1;
    }
    D_0048FD9C += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0390);
#endif

#ifdef NON_MATCHING
s32 func_002E0470(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    if (op[2] == (u8)(((u32)D_004FE0E0 - (u32)D_004FEA30) / sizeof(UnkActor)) &&
        op[3] == (u8)(((u32)D_004FE0E4 - (u32)D_004FEA30) / sizeof(UnkActor))) {
        D_0048FD9C = (s16)(D_0048FD9C + ((op[1] << 8) | op[0]));
        return 1;
    }
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0470);
#endif

#ifdef NON_MATCHING
s32 func_002E0540(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 ok = 0;

    switch (op[2]) {
    case 0:
        if (D_0048FF2F == op[3]) {
            ok = 1;
        }
        break;
    case 1:
        if (op[3] >= D_0048FF2F) {
            ok = 1;
        }
        break;
    case 2:
        if (D_0048FF2F >= op[3]) {
            ok = 1;
        }
        break;
    }
    if (ok) {
        D_0048FD9C += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0540);
#endif

s32 func_002E0630(void) {
    u16 i = D_004FE966;
    UnkActor *actor;

    D_0050323B = i;
    actor = &D_004FEA30[i];
    if (actor->info->bits11.bit0) {
        D_0048FD9C = (s16)(D_0048FD9C + ((D_0048FD40[D_0048FD9C + 1] << 8) | D_0048FD40[D_0048FD9C]));
        return 1;
    }
    D_0048FD9C += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E06D0(void) {
    UnkActor *actor;

    if (D_0048FD40[D_0048FD9C] == 0xFE) {
        actor = &D_004FEA30[D_0050323D];
    } else {
        actor = &D_004FEA30[D_0050323B];
    }
    if (func_00318890(0x404)) {
        func_003916E0(actor, 0);
        actor->info->bits11.bit1 = 0;
        D_0048FD9C += 1;
        return 1;
    }
    if (func_00318890(0x84)) {
        func_00318810(0x84);
        func_003916E0(actor, 0);
        actor->info->bits11.bit1 = 0;
        D_0048FD9C += 1;
        return 1;
    }
    D_004906C0[D_0048FF30][0] = 0;
    D_0048FDE0.players[D_0048FF30].bits1C.bit1 = 0;
    func_003916E0(actor, 1);
    if (actor->info->bits11.bit0) {
        s32 i = 0;
        s32 end = 16;
        UnkActor *other;

        if (D_0048FF30 != 0) {
            i += 16;
            end += 16;
        }
        for (other = &D_004FEA30[i]; i < end; i++, other++) {
            if (other->flags & 1) {
                func_00396850(other, 30);
            }
        }
    }
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E06D0);
#endif

s32 func_002E0930(void) {
    UnkActor *actor = &D_004FEA30[D_0050323B];

    if (actor->info->bits11.bit1) {
        D_0048FD9C = (s16)(D_0048FD9C + ((D_0048FD40[D_0048FD9C + 1] << 8) | D_0048FD40[D_0048FD9C]));
        return 1;
    }
    D_0048FD9C += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E09D0(void) {
    UnkActor *actor = &D_004FEA30[D_0050323B];

    actor->info->bits11.bit1 = 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E09D0);
#endif

s32 func_002E0A20(void) {
    UnkActor *actor;

    D_004FE966 = D_0050323B;
    actor = &D_004FEA30[D_0050323B];
    actor->info->bits11.bit1 = 0;
    return 1;
}

s32 func_002E0A70(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E0A80(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    if (!(D_004FE0E4->info->unk08 * 100 > op[1] * D_004FE0E4->unk138)) {
        if (op[0] == 0) {
            D_0048FD9C += (s16)((op[3] << 8) | op[2]) + 2;
            return 1;
        }
    } else if (op[0] != 0) {
        D_0048FD9C += (s16)((op[3] << 8) | op[2]) + 2;
        return 1;
    }
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0A80);
#endif

s32 func_002E0B70(void) {
    UnkActor *actor = &D_004FEA30[D_0050323B];

    actor->saved.pos.x = actor->cur.pos.x;
    actor->saved.pos.y = actor->cur.pos.y;
    actor->saved.pos.z = actor->cur.pos.z;
    actor->saved.pos.w = actor->cur.pos.w;
    actor->saved.rot.x = actor->cur.rot.x;
    actor->saved.rot.y = actor->cur.rot.y;
    actor->saved.rot.z = actor->cur.rot.z;
    actor->saved.rot.w = actor->cur.rot.w;
    actor->saved.scale.x = actor->cur.scale.x;
    actor->saved.scale.y = actor->cur.scale.y;
    actor->saved.scale.z = actor->cur.scale.z;
    actor->saved.scale.w = actor->cur.scale.w;
    actor->saved.flags = actor->cur.flags;
    actor->saved.flags |= 3;
    return 1;
}

s32 func_002E0C10(void) {
    func_0032A620(&D_004FEA30[D_0050323B]);
    return 1;
}

s32 func_002E0C50(void) {
    return 1;
}

s32 func_002E0C60(void) {
    return 1;
}

s32 func_002E0C70(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E0C80(void) {
    u8 i;

    for (i = 0; i < 32; i++) {
        func_0032DE30(i);
    }
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0C80);
#endif

s32 func_002E0CD0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C++;
    s32 code = *op;

    if (code & 0x80) {
        if (D_004FEAA8[code & 0x7F][0] & 1) {
            return func_002DE550(0);
        }
    } else {
        if (!(D_004FEAA8[code & 0x7F][0] & 1)) {
            return func_002DE550(0);
        }
    }
    D_0048FD9C += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E0DA0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)];
    u8 ok = 0;

    if (actor->flags & 1) {
        switch (op[0]) {
        case 0:
            if (!(actor->info->unk08 * 100 > op[2] * actor->unk138)) {
                ok = 1;
            }
            break;
        case 1:
        default:
            if (actor->info->unk08 * 100 >= op[2] * actor->unk138) {
                ok = 1;
            }
            break;
        }
    }
    if (ok) {
        D_0048FD9C += (s16)((op[4] << 8) | op[3]) + 3;
        return 1;
    }
    D_0048FD9C += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0DA0);
#endif

s32 func_002E0EF0(void) {
    D_004FE966 = D_0050323B;
    return 1;
}

s32 func_002E0F10(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkActor *actor = &D_004FEA30[op[0]];

    switch (D_0048FD90) {
    case 0:
        func_00377C20(actor, 100, 0, 30, 0);
        D_0048FD90++;
        break;
    case 1:
        if (func_0032E3D0(actor)) {
            func_0032DE30(op[0]);
            D_0048FD9C += 1;
            return 0x81;
        }
        break;
    }
    return 0x80;
}

s32 func_002E0FE0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 mode = D_004FE148.mode;

    if (mode > 0) {
        D_0048FD9C += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_0048FD9C += 2;
    return 1;
}

s32 func_002E1050(void) {
    D_004FE148.bit2 = 0;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1080(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u16 id = (op[4] << 8) | op[3];
    u8 a = func_0032E310(op[1], 0);
    u8 b = func_0032E310(op[2], 0);
    u8 i;

    D_004FE0E0 = &D_004FEA30[a];
    D_004FE0E4 = &D_004FEA30[b];
    D_004FE0E0->unk1C4 = 0;
    for (i = 0; i < 1; i++) {
        if (D_004FE0E0->skills[i].bits.bit0 && D_004FE0E0->skills[i].id == id) {
            D_004FE0E0->unk1C4 = i;
            break;
        }
    }
    D_004FE148.bit1 = 0;
    D_004FE148.mode = 3;
    D_004FE148.bit2 = 1;
    func_0032C250(&D_004FE10C, D_004FE0E0, D_004FE0E4, id, 0);
    func_0032C290(&D_004FE10C, D_004FE0E0, D_004FE0E4, id, 0);
    D_004FE120.bit0 = 1;
    D_0048FD9C += 5;
    D_004FE112 = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E1080);
#endif

s32 func_002E1280(void) {
    if (D_0048FD40[D_0048FD9C] != 0) {
        D_004FE148.bit1 = 1;
    } else {
        D_004FE148.bit1 = 0;
    }
    D_0048FD9C += 1;
    return 1;
}

s32 func_002E1300(void) {
    return 1;
}

s32 func_002E1310(void) {
    return 1;
}

s32 func_002E1320(void) {
    return 0x80;
}

s32 func_002E1330(void) {
    if (func_002A9B80()) {
        func_002A9A00(1, 0);
        return 0x81;
    }
    return 0x80;
}

s32 func_002E1370(void) {
    if (D_004FE148.bit1) {
        if (D_004FE13C.bit0) {
            return func_002DE550(0);
        }
        return func_002DE550(2);
    }
    if (D_004FE120.bit0) {
        if (D_004FE148.mode == 2) {
            return func_002DE550(1);
        }
        return func_002DE550(0);
    }
    return func_002DE550(2);
}

s32 func_002E1420(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 skip = D_004FE148.mode * 2;

    D_0048FD9C = skip + (((s16)op[skip + 1] << 8) | op[skip]) + 2;
    return 1;
}

s32 func_002E1480(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    if (D_004FE148.bit2) {
        D_0048FD9C += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    D_0048FD9C += 2;
    return 1;
}

s32 func_002E14F0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    if (D_004FE148.bit1) {
        D_0048FD9C += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    D_0048FD9C += 2;
    return 1;
}

s32 func_002E1560(void) {
    return 1;
}

s32 func_002E1570(void) {
    return 1;
}

s32 func_002E1580(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1590(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 slot = (u8)(op[3] == 0xFF ? D_0050323B : op[3]);

    if (op[2] == 0 && (u8)slot != D_0050323B) {
        D_0048FD9C += 4;
        return 1;
    }
    if ((u8)slot == D_0050323B) {
        D_0048FD9C += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E1590);
#endif

s32 func_002E1660(void) {
    return 1;
}

s32 func_002E1670(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1680(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 code = func_0032E310(op[3], 0);
    u8 target = ((u32)D_004FE0E4 - (u32)D_004FEA30) / sizeof(UnkActor);
    u8 attacker = ((u32)D_004FE0E0 - (u32)D_004FEA30) / sizeof(UnkActor);

    if (attacker == code && D_004FE13C.bit0) {
        D_0048FD9C += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    if (target == code && D_004FE120.bit0) {
        D_0048FD9C += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E1680);
#endif

s32 func_002E17D0(void) {
    return 1;
}

s32 func_002E17E0(void) {
    return 1;
}

s32 func_002E17F0(void) {
    return 1;
}

s32 func_002E1800(void) {
    return 1;
}

s32 func_002E1810(void) {
    return 1;
}

s32 func_002E1820(void) {
    return 1;
}

s32 func_002E1830(void) {
    D_0048FD9C += 6;
    return 1;
}
