#include "common.h"
#include "game/options.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"
#include "game/message.h"
#include "game/anim.h"
#include "game/fogset.h"

/* Event-script opcode handlers: lists on the battle manager's sides, the shop menus and the
 * script registers (docs/game-engine.md, "Event scripts"). Compiled as C++, so the
 * func_XXXXXXXX names are declared extern "C" below. */

/* A flag byte with a three-bit field (view of D_00505222). */
typedef struct UnkMenuFlags {
    u8 bit0 : 1;
    u8 count : 3;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} UnkMenuFlags;

/* Two records of 0x54 bytes (one object with the battle state; game_2E2C60's D_004906C0). */
typedef struct UnkScriptTimer {
    /* 0x00 */ s32 value;
    /* 0x04 */ UnkBits8 bits;
    /* 0x05 */ char pad05[0x4F];
} UnkScriptTimer;

/* A seven-bit chance and the outcome of its roll (D_005051D0, D_005051D1). */
typedef struct UnkChance {
    u8 percent : 7;
    u8 failed : 1;
} UnkChance;

/* The object func_003794E0-func_003794F0 animate: a colour and a position, copied to the node at
 * 0x04 once the state at 0x08 is ready. */
typedef struct UnkFadeNode {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ f32 r;
    /* 0x20 */ f32 g;
    /* 0x24 */ f32 b;
    /* 0x28 */ f32 a;

    void setPos(f32 nx, f32 ny) {
        x = nx;
        y = ny;
    }
    void setColor(f32 nr, f32 ng, f32 nb) {
        r = nr;
        g = ng;
        b = nb;
        a = 1.0f;
    }
} UnkFadeNode;

typedef struct UnkFadeState {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u8 ready;
} UnkFadeState;

typedef struct UnkFade {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ UnkFadeNode *node;
    /* 0x08 */ UnkFadeState *state;
    /* 0x0C */ f32 r;
    /* 0x10 */ f32 g;
    /* 0x14 */ f32 b;
    /* 0x18 */ f32 a;
    /* 0x1C */ f32 x;
    /* 0x20 */ f32 y;
    /* 0x24 */ s32 flags;
} UnkFade;

typedef struct UnkFadeColor {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} UnkFadeColor;

extern "C" {
s32 func_002B75F0(s32 range);
extern s32 D_00493378;
}

/* A random number below `range`. */
inline s32 randomBelow(s32 range) {
    return (func_002B75F0(range) + D_00493378) % range;
}

extern "C" {
extern UnkMenuFlags D_00505222;
extern UnkBits8 D_00505221;
extern u8 D_00505386;
extern char D_00505380[];
extern u8 D_005051C4;
extern UnkChance D_005051D0[2];
extern u8 D_004933B0[];
extern UnkActor D_004FEA30[];
extern u8 D_005051B0[];
extern u8 D_005051C0;
extern u8 D_005051C1;
extern u8 D_005051C2;
extern u8 D_005051C3;
extern u8 D_005051C5;
extern f32 D_005051C8;
extern u8 D_005051CE;
extern u8 D_005051CF;
extern s32 (*D_00417200[])(UnkTextBuf *, UnkTextBuf *, u8 *);
extern s32 (*jtbl_004171B0[])(void);
extern s32 (*jtbl_00417480[])(void);
extern s32 (*jtbl_004174A0[])(void);

void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void func_002B6360(void *value, void (*callback)(void *, UnkFade *), UnkFade *arg);
void func_002FF330(u16 sound, s32 arg1, s32 arg2, f32 arg3);
s32 func_00318890(u16 flag);
s32 func_003189D0(u16 first, u16 count);
void func_003187D0(u16 flag);
void func_00318810(u16 flag);
void func_00377E30(UnkActor *actor, s32 x, s32 z, s32 arg3, s32 arg4, f32 a, f32 b, f32 c, f32 d);
void func_00214250(void *object, s32 arg);
void func_00214590(void *object, s32 arg);
void func_0039FE10(void *self, u8 a, u8 b);
void func_003063C0(UnkBattleObj *obj, s32 arg);
void func_00306210(UnkBattleObj *obj);
void func_00306350(UnkBattleObj *obj);
void func_00354A60(UnkTextBuf *a, UnkTextBuf *b, s32 arg);
s32 func_0032F510(void *track);
void func_00161B00(igAttrList *list, igObject *item); /* adds item to the list */

void func_00378090(UnkActor *actor);
void func_00378140(u8 side, u8 count, u8 rows, u8 cols, s16 x, s16 y, u8 arg6, u8 arg7, u8 clear);
s32 func_00379760(void);
s32 func_0037A8F0(void);
s32 func_0037AD60(void);
s32 func_0037AF40(void);
s32 func_0037B090(void);
s32 func_0037D650(void);
s32 func_0037D7B0(void);
void *func_0014F420(u32 size);
void func_00378280(u8 side);
void func_003782D0(u8 side, s16 a, s16 b, const UnkBytes4 *arg3);
void func_00378300(u8 side, s32 i, s16 v);
void func_00378330(u8 side, s32 i);
void func_00379360(UnkFade *fade, const UnkFadeColor *color, s32 arg2, s32 arg3);
void func_00379400(UnkFade *fade, s32 arg1, s32 arg2, f32 x, f32 y);
void func_003794E0(void *value, UnkFade *fade);
void func_003794F0(UnkFade *fade);
s32 func_00379550(s32 *ref, s32 arg);
s32 func_00379590(s32 *ref);
s32 func_003795D0(void);
s32 func_00379600(void);
s32 func_00379610(void);
s32 func_003796B0(void);
s32 func_003796D0(void);
s32 func_00379990(void);
s32 func_00379A70(void);
s32 func_0037AC80(void);
s32 func_0037ACE0(void);
s32 func_0037AE80(void);
s32 func_0037AEF0(void);
s32 func_0037B050(void);
s32 func_0037B070(void);
s32 func_0037B1A0(void);
s32 func_0037B1D0(void);
s32 func_0037C950(void);
s32 func_0037C980(void);
s32 func_0037C9F0(void);
s32 func_0037CA60(void);
s32 func_0037CFF0(void);
s32 func_0037D060(void);
s32 func_0037D0C0(void);
s32 func_0037D5A0(void);
s32 func_0037D5E0(void);
s32 func_0037E3D0(void);
s32 func_0037E3F0(void);
}

#ifdef NON_MATCHING
void func_00378090(UnkActor *actor) {
    s32 x = actor->unk124;
    if (x >= 0) {
        s32 z = actor->unk128;
        if (z >= 0 && (actor->unk11C != x || actor->unk120 != z)) {
            if (func_0032F510(D_004869B0->entries[actor->entry]->track) != 0) {
                func_00377E30(actor, actor->unk124, actor->unk128, 3, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00378090);
#endif

void func_00378140(u8 side, u8 count, u8 rows, u8 cols, s16 x, s16 y, u8 arg6, u8 arg7, u8 clear) {
    UnkBattleObj *obj = D_004FDFD0->objs[side];
    UnkBattleSide *s = D_004FDFD0->sides[side];
    if (clear != 0) {
        memset(s, 0, 0x78);
    }
    s->unk24 = 0;
    s->unk02 = count;
    s->unk04 = rows;
    s->unk00 = count / rows;
    if (count % rows != 0) {
        s->unk00 += 1;
    }
    s->unk08 = arg6;
    s->unk09 = arg7;
    s->unk06 = cols;
    s->unk07 = rows / cols;
    obj->unk1465 = 1;
    obj->unk1466 = 1;
    obj->unk1464 = 1;
    if (rows % cols != 0) {
        s->unk07 += 1;
    }
    s->unk18 = x;
    s->unk1A = y;
}

void func_00378280(u8 side) {
    UnkBattleObj *obj = D_004FDFD0->objs[side];
    memset(D_004FDFD0->sides[side], 0, 0x78);
    obj->unk1464 = 0;
}

#ifdef NON_MATCHING
void func_003782D0(u8 side, s16 a, s16 b, const UnkBytes4 *arg3) {
    UnkBattleSide *s = D_004FDFD0->sides[side];
    s->unk14 = a;
    s->unk16 = b;
    memcpy(&s->unk1C, arg3, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_003782D0);
#endif

void func_00378300(u8 side, s32 i, s16 v) {
    D_004FDFD0->sides[side]->unk6C[i] = v;
}

void func_00378330(u8 side, s32 i) {
    u16 v = D_004FDFD0->sides[side]->unk6C[i];
    if (v != 0xFFFF) {
        func_002FF330(v, 0x40, 0, 120.0f);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00378390);

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00378830);

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00378C20);

UnkFogSet::UnkFogSet() {
    fog.instantiate(NULL);
    fog->_mode = IG_GFX_FOG_MODE_LINEAR;
    state.instantiate(NULL);
    set.instantiate(NULL);
    func_00161B00(set->_attributes, fog._ptr);
    func_00161B00(set->_attributes, state._ptr);
    state->setEnabled(false);
}

extern "C" {
void func_00161B00(igAttrList *list, igObject *item);
}

UnkFogSet::~UnkFogSet() {
    state->setEnabled(false);
    fog = NULL;
    state = NULL;
    set = NULL;
}

extern "C" {
void func_00379360(UnkFade *fade, const UnkFadeColor *color, s32 arg2, s32 arg3);
}

void func_00379360(UnkFade *fade, const UnkFadeColor *color, s32 arg2, s32 arg3) {
    UnkFadeColor c = *color;
    if (arg2 == 0) {
        fade->r = c.r;
        fade->g = c.g;
        fade->b = c.b;
        fade->a = c.a;
        fade->node->setColor(c.r, c.g, c.b);
    } else {
        func_002B61D0(&fade->r, &c, arg2, 10, arg3);
    }
}

void func_00379400(UnkFade *fade, s32 arg1, s32 arg2, f32 x, f32 y) {
    f32 *anim;
    if (arg1 == 0) {
        fade->x = x;
        fade->y = y;
        fade->node->setPos(x, y);
    } else {
        anim = 0;
        if (func_002B61D0(&fade->x, &x, arg1, 7, arg2) != 0) {
            anim = &fade->x;
        }
        if (func_002B61D0(&fade->y, &y, arg1, 7, arg2) != 0) {
            anim = &fade->y;
        }
        if (anim != 0) {
            func_002B6360(anim, func_003794E0, fade);
        }
    }
}

void func_003794E0(void *value, UnkFade *fade) {
    fade->flags |= 1;
}

void func_003794F0(UnkFade *fade) {
    if (fade->state->ready != 0) {
        fade->node->setPos(fade->x, fade->y);
        fade->node->setColor(fade->r, fade->g, fade->b);
        fade->flags &= ~1;
    }
}

s32 func_00379550(s32 *ref, s32 arg) {
    if (*ref != 0) {
        func_00214250((void *)*ref, arg);
        arg = *ref;
    }
    return arg;
}

s32 func_00379590(s32 *ref) {
    s32 v = 0;
    if (*ref != 0) {
        v = **(s32 **)(*(s32 *)(*ref + 0x1C) + 0x10);
        func_00214590((void *)*ref, v);
    }
    return v;
}

s32 func_003795D0(void) {
    return jtbl_004171B0[D_0048FD40.args[0]]();
}

s32 func_00379600(void) {
    return 0x81;
}

s32 func_00379610(void) {
    if (func_00318890(0x42D) != 0 || (func_003189D0(0x445, 2) & 0xFFFF) == 2) {
        D_0048FD40.pos += 2;
        return 0x81;
    } else {
        u8 *op = D_0048FD40.code + D_0048FD40.pos;
        func_0039FE10(D_00505380, op[0], op[1]);
        D_0048FD40.pos += 2;
        return 0x81;
    }
}

s32 func_003796B0(void) {
    return D_00505386 != 0 ? 0x80 : 0x81;
}

s32 func_003796D0(void) {
    switch (D_0048FD40.code[D_0048FD40.pos]) {
    case 0:
        D_00505222.bit0 = 0;
        break;
    case 1:
        D_00505221.bit3 = 0;
        break;
    }
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_00379760(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkBattleObj *obj = D_004FDFD0->objs[op[0]];
    UnkBattleSide *s = D_004FDFD0->sides[op[0]];
    s32 mode = op[1];
    if (mode == 0) {
        s->unk0A = D_004934C8.menu.index;
        s->unk02 = D_004934C8.menu.count;
        s->unk0E = D_004934C8.menu.unk04;
        if (s->unk0A < s->unk0E) {
            s->base = s->unk0A + ((s->unk02 + s->unk06 - 1) / s->unk06) * s->unk06 - s->unk0E;
        } else {
            s->base = s->unk0A - s->unk0E;
        }
    } else if (mode == 1) {
        D_004934C8.menu.index = s->unk0A;
        D_004934C8.menu.unk04 = s->unk0E;
    } else if (mode == 2) {
        s->unk0A = D_004934C8.menu.index;
        s->unk02 = D_004934C8.menu.count;
        if (D_004934C8.menu.index >= s->unk02) {
            D_004934C8.menu.index -= s->unk06;
        }
        s->unk0E = D_004934C8.menu.unk04;
        obj->unk1466 = 0;
        if (s->unk0A < s->unk0E) {
            s->base = s->unk0A + ((s->unk02 + s->unk06 - 1) / s->unk06) * s->unk06 - s->unk0E;
        } else {
            s->base = s->unk0A - s->unk0E;
        }
    } else if (mode == 3) {
        /* nothing here: the game keeps the compare with 3 and branches to the end */
    } else if (mode == 4) {
        D_004934C8.menu.values[2] = s->unk0A;
    } else if (mode == 5) {
        s->unk0A = D_004934C8.menu.values[2];
        s->base = D_004934C8.menu.values[2];
    } else if (mode == 6) {
        D_00503230.current = D_004933B0[D_004934C8.menu.index];
    } else if (mode == 7) {
        s16 top = s->unk0A;
        s16 first = s->unk0E;
        s->base = top - first;
    }
    D_0048FD40.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_00379990(void) {
    s32 op = D_0048FD40.code[D_0048FD40.pos];
    if (op == 0) {
        D_00505222.bit4 = 0;
    } else if (op == 1) {
        D_00505222.bit4 = 1;
    } else {
        D_00505222.bit4 = 0;
        D_00505222.count = 0;
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00379990);
#endif

s32 func_00379A70(void) {
    if (D_0048FD40.code[D_0048FD40.pos] == 0) {
        D_00505222.bit5 = 0;
    }
    D_0048FD40.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00379AD0);

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037A230);

#ifdef NON_MATCHING
s32 func_0037A8F0(void) {
    switch (D_0048FD40.code[D_0048FD40.pos]) {
    case 0:
        D_0048FDE0.players[0].bits1C.bit0 = 1;
        D_0048FDE0.players[0].bits1C.bit1 = 0;
        D_0048FDE0.players[0].unk18 = 0;
        break;
    default:
    case 1:
        D_0048FDE0.players[0].bits1C.bit0 = 0;
        D_0048FDE0.players[0].bits1C.bit1 = 0;
        D_0048FDE0.players[0].unk18 = 0;
        D_0048FDE0.players[1].bits1C.bit0 = 0;
        D_0048FDE0.players[1].bits1C.bit1 = 0;
        D_0048FDE0.players[1].unk18 = 0;
        break;
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037A8F0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037AA10);

s32 func_0037AC80(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    D_004934C8.menu.values[op[1]] = D_004FDFD0->sides[op[0]]->unk0A;
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_0037ACE0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkBattleSide *s = D_004FDFD0->sides[op[0]];
    s->unk0A = D_004934C8.menu.values[op[1]];
    s->base = D_004934C8.menu.values[op[1]];
    D_0048FD40.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_0037AD60(void) {
    u16 start = D_004934C8.menu.index;
    s32 i;
    for (i = 0; i < D_004934C8.menu.count; i++) {
        D_004934C8.menu.index = D_004934C8.menu.index % D_004934C8.menu.count;
        if (!(D_004FEA30[D_004933B0[D_004934C8.menu.index]].flags & 1)) {
            break;
        }
        D_004934C8.menu.index += 1;
    }
    if (i == D_004934C8.menu.count) {
        D_004934C8.menu.index = start;
    }
    if (D_004934C8.menu.count < 6) {
        D_004934C8.menu.unk04 = 0;
    } else {
        if (D_004934C8.menu.unk04 > D_004934C8.menu.index) {
            D_004934C8.menu.unk04 = D_004934C8.menu.index;
        }
        if (D_004934C8.menu.unk04 + 4 < D_004934C8.menu.index) {
            D_004934C8.menu.unk04 = D_004934C8.menu.index - 4;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037AD60);
#endif

s32 func_0037AE80(void) {
    D_00493370.unk2_0 = D_0048FD40.code[D_0048FD40.pos];
    func_003187D0(0x4B5);
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_0037AEF0(void) {
    u8 op = D_0048FD40.code[D_0048FD40.pos];
    D_0048FD40.pos += 1;
    D_00493370.unk2_5 = op;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037AEF0);
#endif

#ifdef NON_MATCHING
s32 func_0037AF40(void) {
    UnkSlotState *state = &D_004FE0E0.attackerState;
    if (state->damage * 100 >= D_004FE0E0.target->unk138 * 50 && state->unk15 == 0) {
        UnkActorInfo *info = D_004FE0E0.target->info;
        if (D_0048FDE0.vars.side != info->owner) {
            if (info->id == 0x115) {
                func_003187D0(0x4D0);
            } else {
                func_003187D0(0x4CF);
            }
        }
    }
    if (state->unk15 != 0) {
        UnkActorInfo *info = D_004FE0E0.target->info;
        if (D_0048FDE0.vars.side != info->owner) {
            if (info->id == 0x115) {
                func_003187D0(0x4CE);
            } else {
                func_003187D0(0x4CD);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037AF40);
#endif

s32 func_0037B050(void) {
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_0037B070(void) {
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_0037B090(void) {
    s32 i = D_0048FD40.args[1];
    UnkTextBuf *text = D_004FDFD0->texts[i];
    if (text != 0) {
        func_0030A2A0(text);
    } else {
        text = (UnkTextBuf *)func_0014F420(0x1210);
        if (text != 0) {
            text = func_0030A220(text);
        }
        D_004FDFD0->texts[i] = text;
    }
    text = D_004FDFD0->texts2[i];
    if (text != 0) {
        func_0030A2A0(text);
    } else {
        text = (UnkTextBuf *)func_0014F420(0x1210);
        if (text != 0) {
            text = func_0030A220(text);
        }
        D_004FDFD0->texts2[i] = text;
    }
    return D_00417200[D_0048FD40.args[0]](D_004FDFD0->texts[i], D_004FDFD0->texts2[i], D_0048FD40.code + D_0048FD40.pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037B090);
#endif

s32 func_0037B1A0(void) {
    return jtbl_00417480[D_0048FD40.args[0]]();
}

s32 func_0037B1D0(void) {
    s32 id;
    D_0048FD40.regs[7].w = D_0048FD40.code[D_0048FD40.pos];
    id = D_0048FD40.regs[7].w;
    D_004FDFD0->sides[0]->unk0A = id;
    D_004FDFD0->sides[0]->base = id;
    func_003063C0(D_004FDFD0->objs[0], 0x31F);
    func_00306210(D_004FDFD0->objs[0]);
    func_00354A60(D_004FDFD0->texts[0], D_004FDFD0->texts2[0], 0);
    func_00306350(D_004FDFD0->objs[0]);
    D_004FDFD0->objs[0]->flags |= 2;
    D_0048FD40.pos += 1;
    return 1;
}

extern "C" s32 D_00504110;
extern "C" s32 D_00504118;
extern "C" u16 D_00486652;
extern "C" void func_002A9A00(u8 arg0, u16 arg1);
extern "C" bool func_002A9B80(void);
extern "C" {
extern s32 D_00504120;
void func_00355E80(UnkTextBuf *a, UnkTextBuf *b, s32 arg);
void func_003563C0(UnkTextBuf *a, UnkTextBuf *b, s32 arg);
s32 func_0037B5F0(void);
}
extern "C" s32 func_0037B2B0(void);
/* Script opcode (steps in D_0048FD40.step): a three-way choice with a 900-frame timeout
 * (D_00504118; the choice D_00504110 starts at 3 when it runs out). Up (0x10) and down (0x40)
 * move it, 0x4000 confirms and stores it in option bits 1-2 of byte 1; then a jump through the
 * table of 16-bit offsets after the opcode, indexed by the choice. */
s32 func_0037B2B0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;

    switch (D_0048FD40.step) {
    case 0:
        D_0048FD40.step++;
        D_00504110 = 0;
        D_00504118 = 900;
        break;
    case 1:
        func_002B75F0(3);
        if (--D_00504118 == 0) {
            D_00504110 = 3;
            D_0048FD40.step++;
        } else if (D_00486652 & 8) {
            func_002FF330(1, 0x40, 0, 120.0f);
            D_0048FD40.step++;
        }
        break;
    case 2:
        D_0048FD40.pos += (s16)(op[D_00504110 * 2 + 1] << 8 | op[D_00504110 * 2]);
        D_0048FD40.pos += D_00504110 * 2;
        return 0x81;
    case 3:
        if (D_00486652 & 0x4000) {
            func_002FF330(1, 0x40, 0, 120.0f);
            func_002A9A00(0, 0x1E);
            if (D_00504110 > 3) {
                if (D_00504110 == 1) {
                    s32 none = 0;
                    D_00493370.unk1_1 = none;
                } else {
                    D_00493370.unk1_1 = 3;
                }
            } else {
                D_00493370.unk1_1 = D_00504110;
            }
            D_0048FD40.step++;
        } else {
            if (D_00486652 & 0x10) {
                func_002FF330(0, 0x40, 0, 120.0f);
                if (D_00504110 > 0) {
                    D_00504110--;
                } else {
                    D_00504110 = 1;
                }
            }
            if (D_00486652 & 0x40) {
                func_002FF330(0, 0x40, 0, 120.0f);
                if (D_00504110 <= 0) {
                    D_00504110++;
                } else {
                    D_00504110 = 0;
                }
            }
        }
        break;
    case 4:
        if (func_002A9B80()) {
            D_0048FD40.pos += (s16)(op[D_00504110 * 2 + 1] << 8 | op[D_00504110 * 2]);
            D_0048FD40.pos += D_00504110 * 2;
            return 0x81;
        }
        break;
    }
    return 0x80;
}

#ifdef NON_MATCHING
s32 func_0037B5F0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 index = D_004FDFD0->sides[0]->unk0A;
    s32 count = func_00318890(0x4DC) != 0 ? 6 : 5;

    switch (D_0048FD40.step) {
    case 0:
        D_004FDFD0->sides[0]->unk0A = D_0048FD40.regs[7].hu;
        D_0048FD40.step++;
        break;
    case 1:
        D_0048FD40.step++;
        D_00504120 = 900;
        break;
    case 2:
        func_002B75F0(3);
        if (--D_00504120 == 0) {
            D_004FDFD0->sides[0]->unk0A = 6;
            D_004FDFD0->sides[0]->base = 6;
            D_0048FD40.step++;
        } else if (D_00486652 & 0x4008) {
            D_004FDFD0->sides[0]->unk0A = index;
            D_004FDFD0->sides[0]->base = index;
            func_003063C0(D_004FDFD0->objs[0], 0x31F);
            func_00306210(D_004FDFD0->objs[0]);
            func_00354A60(D_004FDFD0->texts[0], D_004FDFD0->texts2[0], 0);
            func_00306350(D_004FDFD0->objs[0]);
            D_004FDFD0->objs[0]->flags |= 2;
            D_0048FD40.step++;
        } else if (D_00486652 & 0x10) {
            func_002FF330(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = count - 1;
            }
            D_004FDFD0->sides[0]->unk0A = index;
            D_004FDFD0->sides[0]->base = index;
            func_003063C0(D_004FDFD0->objs[0], 0x31E);
            func_00306210(D_004FDFD0->objs[0]);
            func_00355E80(D_004FDFD0->texts[0], D_004FDFD0->texts2[0], 0);
            func_00306350(D_004FDFD0->objs[0]);
            D_004FDFD0->objs[0]->flags |= 2;
            D_0048FD40.step = 10;
        } else if (D_00486652 & 0x41) {
            func_002FF330(0, 0x40, 0, 120.0f);
            if (index < count - 1) {
                index++;
            } else {
                index = 0;
            }
            D_004FDFD0->sides[0]->unk0A = index;
            D_004FDFD0->sides[0]->base = index;
            func_003063C0(D_004FDFD0->objs[0], 0x31F);
            func_00306210(D_004FDFD0->objs[0]);
            func_003563C0(D_004FDFD0->texts[0], D_004FDFD0->texts2[0], 0);
            func_00306350(D_004FDFD0->objs[0]);
            D_004FDFD0->objs[0]->flags |= 2;
            D_0048FD40.step = 10;
        }
        break;
    case 3:
        D_0048FD40.pos += (s16)(op[index * 2 + 1] << 8 | op[index * 2]);
        D_0048FD40.pos += index * 2;
        return 0x81;
    case 0x12:
        D_0048FD40.step = 1;
        break;
    default:
        D_0048FD40.step++;
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037B5F0);
#endif

extern "C" s32 func_0037B9E0(void);
#ifdef NON_MATCHING
/* Script opcode (steps in D_0048FD40.step): a five-way choice on the second side's cursor
 * (unk0A, mirrored in base). Right (0x10) and left (0x41) move it with wrap-around and a sound,
 * 0x2000 picks entry 5, 0x4008 confirms; then a jump through the table of 16-bit offsets after
 * the opcode, indexed by the cursor. */
s32 func_0037B9E0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 index = D_004FDFD0->sides[1]->unk0A;

    switch (D_0048FD40.step) {
    case 0:
        D_0048FD40.step++;
        break;
    case 1:
        D_0048FD40.step++;
        break;
    case 2:
        func_002B75F0(3);
        if (D_00486652 & 0x2000) {
            D_004FDFD0->sides[1]->unk0A = 5;
            D_004FDFD0->sides[1]->base = 5;
            D_0048FD40.step++;
        } else if (D_00486652 & 0x4008) {
            D_0048FD40.step++;
        } else if (D_00486652 & 0x10) {
            func_002FF330(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = 4;
            }
            D_004FDFD0->sides[1]->unk0A = index;
            D_004FDFD0->sides[1]->base = index;
            func_003063C0(D_004FDFD0->objs[1], 0x290);
            D_0048FD40.step = 1;
        } else if (D_00486652 & 0x41) {
            func_002FF330(0, 0x40, 0, 120.0f);
            if (index < 4) {
                index++;
            } else {
                index = 0;
            }
            D_004FDFD0->sides[1]->unk0A = index;
            D_004FDFD0->sides[1]->base = index;
            func_003063C0(D_004FDFD0->objs[1], 0x290);
            D_0048FD40.step = 1;
        }
        break;
    default:
    case 3:
        D_0048FD40.pos += (s16)(op[index * 2 + 1] << 8 | op[index * 2]);
        D_0048FD40.pos += index * 2;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037B9E0);
#endif

/* The pad state D_00486810 points to (view of game_2DF9B0's): pressed buttons at 0x102. */
typedef struct UnkPadView {
    /* 0x000 */ char pad000[0x102];
    /* 0x102 */ u16 pressed;
} UnkPadView;

extern "C" {
void func_002FE590(u32 command);
void func_00355D00(UnkTextBuf *a, UnkTextBuf *b, s32 arg);
s32 func_0037BC20(void);
}
extern "C" UnkPadView *D_00486810;
extern "C" u8 D_00486550;
extern "C" void func_002AB330(u8 *obj, u8 value);

#ifdef NON_MATCHING
s32 func_0037BC20(void) {
    s32 index = D_004FDFD0->side184->unk0A;

    switch (D_0048FD40.step) {
    case 0:
        D_0048FD40.step++;
        break;
    case 1:
        D_0048FD40.step++;
        break;
    case 2:
        func_002B75F0(3);
        func_002AB330(&D_00486550, 0x10);
        if (D_00486810->pressed & 0x2000) {
            D_0048FD40.step++;
        } else if (D_00486810->pressed & 0x40A0) {
            func_002FF330(1, 0x40, 0, 120.0f);
            switch (index) {
            case 0:
                D_00492640.bit0 = (D_00492640.bit0 + 1) & 1;
                func_002FE590((D_00492640.bit0 << 8) + 0x15000000);
                break;
            case 1:
                D_00492640.bit1 = (D_00492640.bit1 + 1) & 1;
                break;
            case 2:
                D_00492640.bit2 = (D_00492640.bit2 + 1) & 1;
                break;
            }
            func_00306210(D_004FDFD0->objs[13]);
            func_00355D00(D_004FDFD0->texts[13], D_004FDFD0->texts2[13], 0);
            func_00306350(D_004FDFD0->objs[13]);
            D_004FDFD0->objs[13]->flags |= 2;
            D_0048FD40.step = 1;
        } else if (D_00486810->pressed & 0x10) {
            func_002FF330(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = 2;
            }
            D_004FDFD0->side184->unk0A = index;
            D_004FDFD0->side184->base = index;
            func_00306210(D_004FDFD0->objs[13]);
            func_00355D00(D_004FDFD0->texts[13], D_004FDFD0->texts2[13], 0);
            func_00306350(D_004FDFD0->objs[13]);
            D_004FDFD0->objs[13]->flags |= 2;
            D_0048FD40.step = 1;
        } else if (D_00486810->pressed & 0x40) {
            func_002FF330(0, 0x40, 0, 120.0f);
            if (index < 2) {
                index++;
            } else {
                index = 0;
            }
            D_004FDFD0->side184->unk0A = index;
            D_004FDFD0->side184->base = index;
            func_00306210(D_004FDFD0->objs[13]);
            func_00355D00(D_004FDFD0->texts[13], D_004FDFD0->texts2[13], 0);
            func_00306350(D_004FDFD0->objs[13]);
            D_004FDFD0->objs[13]->flags |= 2;
            D_0048FD40.step = 1;
        }
        break;
    default:
    case 3:
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037BC20);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037BFB0);

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037C660);

s32 func_0037C950(void) {
    return jtbl_004174A0[D_0048FD40.args[0]]();
}

s32 func_0037C980(void) {
    UnkBattleSide *s = D_004FDFD0->sides[D_0048FD40.code[D_0048FD40.pos]];
    s->unk0A = D_0048FDE0.vars.stage;
    s->base = D_0048FDE0.vars.stage;
    s->unk02 = 5;
    s->unk04 = 5;
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_0037C9F0(void) {
    s8 page;
    D_0048FDE0.vars.stage = D_004FDFD0->sides[D_0048FD40.code[D_0048FD40.pos]]->unk0A;
    D_0048FD40.pos += 1;
    page = D_0048FDE0.vars.stage;
    D_0048FDE0.vars.unk149 = page * 5 - 5;
    return 1;
}

s32 func_0037CA60(void) {
    D_0048FDE0.vars.stage = D_0048FD40.code[D_0048FD40.pos];
    D_0048FD40.pos += 1;
    return 1;
}

/* The 0x118-byte camera entries of D_005033B0 seen from their time field at 0xA8. */
typedef struct UnkCamTime {
    /* 0x00 */ s64 time;
    /* 0x08 */ char pad08[0x110];
} UnkCamTime;

extern "C" UnkCamTime D_00503458[];
extern "C" u8 D_00504128;
extern "C" u8 D_00504130;
extern "C" s32 func_0037CAA0(void);
#ifdef NON_MATCHING
/* Script opcode: steps the operand side's cursor through six entries (0x40 back, 0x10 forward)
 * to the next one whose flag 0x35A + entry is set; a move keeps the old and new entry in
 * D_00504128/D_00504130, triples the camera time and takes jump 1 or 2 of the opcode's table;
 * 0x4000 and 0x2000 take jumps 0 and 1 without a move. */
s32 func_0037CAA0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkBattleSide *side = D_004FDFD0->sides[op[0]];
    u8 old = side->unk0A;
    u8 dir = 2;
    s64 *time;

    func_002AB330(&D_00486550, 0x12);
    if (D_00486810->pressed & 0x40) {
        side->unk0A += 5;
        side->unk0A %= 6;
        while (old != side->unk0A) {
            if (func_00318890(side->unk0A + 0x35A)) {
                break;
            }
            side->unk0A += 5;
            side->unk0A %= 6;
        }
        dir = 3;
        side->base = side->unk0A;
    }
    if (D_00486810->pressed & 0x10) {
        side->unk0A += 1;
        side->unk0A %= 6;
        while (old != side->unk0A) {
            if (func_00318890(side->unk0A + 0x35A)) {
                break;
            }
            side->unk0A += 1;
            side->unk0A %= 6;
        }
        dir = 2;
        side->base = side->unk0A;
    }
    if (side->unk0A != old) {
        D_00504128 = old;
        D_00504130 = side->unk0A;
        time = &D_00503458[D_004877F0->current].time;
        *time *= 3.0f;
        D_0048FD40.pos += dir * 2 + 1;
        D_0048FD40.pos += (s16)(op[dir * 2 + 2] << 8 | op[dir * 2 + 1]);
        return 1;
    }
    if (D_00486810->pressed & 0x4000) {
        D_0048FD40.pos += 1;
        D_0048FD40.pos += (s16)(op[2] << 8 | op[1]);
        return 1;
    }
    if (D_00486810->pressed & 0x2000) {
        D_0048FD40.pos += 3;
        D_0048FD40.pos += (s16)(op[4] << 8 | op[3]);
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037CAA0);
#endif

extern "C" s32 func_0037CDC0(void);
/* Script opcode: puts the operand side's cursor on the stage's entry (unk149) when its flag is
 * set (0x341 + entry, or 0x321 + entry and flag 0x500 while game flags 0x445.. are set), else on
 * the stage's first entry; cursor = entry % 5. */
s32 func_0037CDC0(void) {
    s32 flag;
    s32 i;
    s32 cur;
    UnkBattleSide *side = D_004FDFD0->sides[D_0048FD40.code[D_0048FD40.pos]];
    s8 page;

    i = 0;
    cur = D_0048FDE0.vars.unk149;
    flag = D_0048FDE0.vars.stage * 5 - 4;

    for (; i < 5; i++, flag++) {
        if ((func_003189D0(0x445, 2) & 0xFFFF) == 0) {
            if (func_00318890(flag + 0x340) != 0 && cur == flag - 1) {
                D_0048FDE0.vars.unk149 = flag - 1;
                side->unk0A = D_0048FDE0.vars.unk149 % 5;
                side->base = D_0048FDE0.vars.unk149 % 5;
                side->unk02 = 5;
                side->unk04 = 5;
                D_0048FD40.pos += 1;
                return 1;
            }
        } else {
            if (((u16)func_00318890(flag + 0x320) | (u16)func_00318890(0x500)) != 0 && cur == flag - 1) {
                D_0048FDE0.vars.unk149 = flag - 1;
                side->unk0A = D_0048FDE0.vars.unk149 % 5;
                side->base = D_0048FDE0.vars.unk149 % 5;
                side->unk02 = 5;
                side->unk04 = 5;
                D_0048FD40.pos += 1;
                return 1;
            }
        }
    }
    page = D_0048FDE0.vars.stage;
    D_0048FDE0.vars.unk149 = page * 5 - 5;
    side->unk0A = D_0048FDE0.vars.unk149 % 5;
    side->base = D_0048FDE0.vars.unk149 % 5;
    side->unk02 = 5;
    side->unk04 = 5;
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_0037CFF0(void) {
    u8 op = D_0048FD40.code[D_0048FD40.pos];
    s32 base = (s8)D_0048FDE0.vars.stage * 5;
    s8 row = D_004FDFD0->sides[op]->unk0A;
    D_0048FD40.pos += 1;
    D_0048FDE0.vars.unk149 = row + base - 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037CFF0);
#endif

s32 func_0037D060(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 i = D_0048FDE0.vars.unk149 * 2;
    D_0048FD40.pos += (op[i + 1] << 8) | op[i];
    D_0048FD40.pos += i;
    return 1;
}

s32 func_0037D0C0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    if ((func_003189D0(0x445, 2) & 0xFFFF) == 0 && func_00318890(D_0048FDE0.vars.unk149 + 0x321) != 0) {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        D_0048FD40.pos += 2;
        return 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037D170);

s32 func_0037D5A0(void) {
    D_0048FDE0.vars.unk149 = D_0048FD40.code[D_0048FD40.pos];
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_0037D5E0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 i = D_0048FDE0.vars.stage * 2;
    D_0048FD40.pos += i;
    op += i;
    D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037D5E0);
#endif

#ifdef NON_MATCHING
s32 func_0037D650(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    D_005051D0[0].percent = op[0];
    D_005051D0[1].percent = op[1];
    if (randomBelow(100) < D_005051D0[0].percent) {
        D_005051D0[0].failed = 0;
    } else {
        D_005051D0[0].failed = 1;
    }
    if (randomBelow(100) < D_005051D0[1].percent) {
        D_005051D0[1].failed = 0;
    } else {
        D_005051D0[1].failed = 1;
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037D650);
#endif

#ifdef NON_MATCHING
s32 func_0037D7B0(void) {
    s32 i;
    D_005051B0[0] = 0;
    D_005051B0[1] = 0;
    D_005051B0[2] = 1;
    D_005051B0[3] = 0;
    D_005051B0[4] = 2;
    D_005051B0[5] = 0;
    D_005051B0[6] = 3;
    D_005051B0[7] = 0;
    D_005051B0[8] = 4;
    D_005051B0[9] = 0;
    D_005051B0[10] = 5;
    D_005051B0[11] = 0;
    D_005051B0[12] = 6;
    D_005051B0[13] = 0;
    D_005051B0[14] = 7;
    D_005051B0[15] = 0;
    for (i = 0; i < 30; i++) {
        u8 *p = &D_005051B0[randomBelow(8) * 2];
        u8 v = *p;
        *p = D_005051B0[0];
        D_005051B0[0] = v;
    }
    D_005051C0 = 0;
    D_005051C1 = 7;
    D_005051C2 = 0;
    D_005051C3 = 0;
    D_005051C4 = 0;
    D_005051C5 = 5;
    D_005051C8 = 20.0f;
    D_005051CE = 0;
    D_005051CF = 0;
    D_0048FDE0.vars.bits18A.bit1 = 0;
    if (randomBelow(100) < 70) {
        func_003187D0(0x4AA);
    } else {
        func_00318810(0x4AA);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037D7B0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037D990);

s32 func_0037E3D0(void) {
    D_005051C4 += 1;
    return 1;
}

s32 func_0037E3F0(void) {
    D_005051C4 = D_0048FD40.code[D_0048FD40.pos];
    D_0048FD40.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037E430);

