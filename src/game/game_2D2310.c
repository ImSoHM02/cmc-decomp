#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"
#include "game/board.h"

/* Event-script opcode handlers (docs/game-engine.md, "Event scripts"): actors, turn order and the
 * script's result registers D_0048FDB4.. Compiled as C++, so the func_XXXXXXXX names are declared
 * extern "C" below. */

/* A flag byte with a four-bit field (D_004934ED). */
typedef struct UnkBoardMode {
    u8 bit0 : 1;
    u8 value : 4;
} UnkBoardMode;

extern "C" {
/* The dispatchers' handler tables. */
extern s32 (*jtbl_00415750[])(void);
extern s32 (*jtbl_004157B0[])(void);

extern u8 D_0050323B;
extern u8 D_0050323D;
extern u16 D_004FE966;
extern f32 D_0049339C;

/* The script's result registers. */
extern s32 D_0048FDB4;
extern s32 D_0048FDB8;
extern s32 D_0048FDBC;
extern s32 D_0048FDC0;
extern u16 D_004934D2;
extern u8 D_004933B0[];
extern UnkBoardMode D_004934ED;

s32 func_0032E310(s32 code, s32 start);
f32 func_0032B480(UnkActor *actor, s32 index);
s32 func_0032B1C0(UnkActor *actor, u8 kind, u8 index, s8 arg3);
s32 func_0032B350(UnkActor *actor, u8 kind, u8 index);
void func_0032D660(u8 slot, s32 on);
s32 func_0033A760(UnkStageEntry *entry);
s32 func_002DE5B0(s32 arg0, s32 arg1);
void func_002DE600(u8 arg0);
void func_002DE720(s32 step);
void func_003187D0(u16 flag);
void func_00364420(u8 slot);
void func_0014F780(void *p);
void func_00341C40(void *list, s32 flags);

void func_002AFEB0(UnkActor *actor, igMatrix44f *m);
void func_001DD370(igVec4f *dst, igVec4f *src, igMatrix44f *m);
void func_002B0600(UnkActor *actor, igVec4f *pos, u16 time, s32 mode);
void func_0035E500(UnkBoardView *board, s32 arg1, s32 arg2);
void func_00321EC0(void *scene, s32 kind, igObject *object);
void func_00321EE0(void *scene, s32 kind, igObject *object);
s32 func_002ACDF0(UnkStage *stage, s32 slot, s32 owner, s32 arg3, s32 arg4, s32 arg5, u32 flags);
s32 func_0032E030(s32 start);
u32 func_003362F0(UnkStageEntry *entry);
u8 func_0032D420(u8 slot, s32 entryIndex, s32 flags);
void func_00339460(UnkStageEntry *entry, s32 anim);
void func_00377E30(UnkActor *actor, s32 x, s32 z, s32 arg3, s32 arg4, f32 a, f32 b, f32 c, f32 d);
void func_0038D180(UnkActor *actor, s32 arg1, s32 arg2);
extern void *D_00486518;

s32 func_002D2490(void);
s32 func_002D2310(void);
s32 func_002D2BB0(void);
s32 func_002D57F0(void);
s32 func_002D8550(void);
s32 func_002D2620(void);
s32 func_002D2A80(void);
s32 func_002D2AB0(void);
s32 func_002D4C80(void);
s32 func_002D4CC0(void);
s32 func_002D4CD0(void);
s32 func_002D4CE0(void);
s32 func_002D4CF0(void);
s32 func_002D4D00(void);
s32 func_002D4D10(void);
s32 func_002D51F0(u8 *a, u8 *b);
s32 func_002D5360(void);
s32 func_002D5400(void);
s32 func_002D5430(void);
s32 func_002D5490(void);
s32 func_002D57C0(void);
s32 func_002D5E90(void);
s32 func_002D6190(void);
s32 func_002D61E0(void);
s32 func_002D6200(void);
void *func_002D7760(void *object, s32 flags);
void *func_002D77C0(u8 *object);
void *func_002D7820(void *object);
void *func_002D7830(void *object);
u8 *func_002D7840(u8 *object);
s32 func_002D83F0(void);
s32 func_002D9120(void);
void *func_002D9970(void *object);

s32 func_002D24B0(void); s32 func_002D2630(void); s32 func_002D2730(void);
s32 func_002D2D90(void); s32 func_002D2FA0(void); s32 func_002D4190(void);
s32 func_002D42D0(void); s32 func_002D4510(void); s32 func_002D4890(void); s32 func_002D4DB0(void);
s32 func_002D5080(void); s32 func_002D5220(void); s32 func_002D5520(void);
s32 func_002D5B20(void); s32 func_002D5CA0(void); s32 func_002D5F60(void); s32 func_002D62F0(void);
s32 func_002D64C0(void); s32 func_002D6680(void); s32 func_002D6A60(void); s32 func_002D7320(void);
s32 func_002D7870(void); s32 func_002D7990(void); s32 func_002D7D00(void); s32 func_002D8430(void);
s32 func_002D8660(void); s32 func_002D89C0(void); s32 func_002D8DA0(void);
s32 func_002D9240(void); s32 func_002D9580(void); s32 func_002D9640(void);

}

#ifdef NON_MATCHING
s32 func_002D2310(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 code = op[1];
    igMatrix44f m;
    u16 time = (op[9] << 8) | op[8];
    s32 flags = op[10] | (op[11] << 8) | (op[12] << 16) | (op[13] << 24);
    UnkActor *actor = &D_004FEA30[(u8)func_0032E310(code, 0)];
    igVec4f pos;

    pos.x = (s16)((op[3] << 8) | op[2]);
    pos.y = (s16)((op[5] << 8) | op[4]);
    pos.z = (s16)((op[7] << 8) | op[6]);
    pos.w = 1.0f;
    func_002AFEB0(actor, &m);
    func_001DD370(&pos, &pos, &m);
    func_002B0600(actor, &pos, time, flags);
    D_0048FD9C += 14;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2310);
#endif

s32 func_002D2490(void) {
    D_0048FD9C += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D24B0);

s32 func_002D2620(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2630);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2730);

s32 func_002D2A80(void) {
    return jtbl_00415750[D_0048FDA1]();
}

#ifdef NON_MATCHING
s32 func_002D2AB0(void) {
    switch (D_0048FD90) {
    case 0: {
        UnkActor *actor = &D_004FEA30[D_0050323B];

        if (actor->info->fields11b.kind == 3) {
            func_003187D0(0x493);
            return 1;
        }
        func_00364420(D_0050323B);
        D_005033A0->unkF4 = 0.0f;
        D_0048FD90++;
        break;
    }
    case 1:
        D_005033A0->unkF4 += 32.0f * D_0049339C;
        if (!(D_005033A0->unkF4 < 255.0f)) {
            D_005033A0->unkF4 = 255.0f;
            return 1;
        }
        break;
    default:
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2AB0);
#endif

#ifdef NON_MATCHING
s32 func_002D2BB0(void) {
    switch (D_0048FD90) {
    case 0: {
        UnkActor *actor = &D_004FEA30[D_0050323B];

        if (actor->info->fields11b.kind == 3) {
            return 1;
        }
        D_005033A0->unkF4 -= 32.0f * D_0049339C;
        if (D_005033A0->unkF4 <= 0.0f) {
            D_005033A0->unkF4 = 0.0f;
            D_0048FD90++;
        }
        D_0048FD90++;
        break;
    }
    case 1: {
        UnkBoardView *board;

        if (D_005033A0->refC0 != NULL) {
            func_00321EE0(D_00486518, 9, D_005033A0->refC0);
            board = D_005033A0;
            board->refC0 = NULL;
        }
        if (D_005033A0->refB8 != NULL) {
            func_00321EE0(D_00486518, 9, D_005033A0->refB8);
            board = D_005033A0;
            board->refB8 = NULL;
        }
        func_0035E500(D_005033A0, 12, 0);
        return 1;
    }
    default:
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2BB0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2D90);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2FA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D4190);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D42D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D4510);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D4890);

s32 func_002D4C80(void) {
    UnkActor *actor = &D_004FEA30[D_0050323B];

    actor->flags |= 0x1000;
    return 0x81;
}

s32 func_002D4CC0(void) {
    return 0x81;
}

s32 func_002D4CD0(void) {
    return 0x81;
}

s32 func_002D4CE0(void) {
    return 0x81;
}

s32 func_002D4CF0(void) {
    return 0x81;
}

s32 func_002D4D00(void) {
    return 0x81;
}

s32 func_002D4D10(void) {
    UnkActor *actor = &D_004FEA30[D_004FE966];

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
    actor->unk1F8 = 0;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D4DB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5080);

#ifdef NON_MATCHING
s32 func_002D51F0(u8 *a, u8 *b) {
    s32 x = *a;
    s32 y = *b;

    if (x == y) {
        return 0;
    }
    return x < y ? -1 : y < x;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D51F0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5220);

s32 func_002D5360(void) {
    func_002DE720(-1);
    {
        s32 *regs = D_004935B0;
        u8 *data = (u8 *)regs[0];
        s32 *pos = &regs[1];
        u32 index = *pos;
        u8 value;

        if (index >= 0x20 || (value = data[index]) == 0xFF) {
            func_002DE720(1);
            return func_002DE5B0(0, 2);
        }
        D_0050323D = value;
        *pos += 1;
        func_002DE720(1);
    }
    D_0048FD9C += 2;
    return 1;
}

s32 func_002D5400(void) {
    func_002DE720(-1);
    func_002DE600(3);
    return 1;
}

s32 func_002D5430(void) {
    D_0050323D = func_0032E310(D_0048FD40[D_0048FD9C], 0);
    D_0048FD9C += 1;
    return 1;
}

s32 func_002D5490(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 code = op[0];
    s32 on = op[1] != 0 ? 1 : 0;
    s32 slot;

    if (on) {
        slot = func_0032E310(code, D_0050323D + 1);
    } else {
        slot = func_0032E310(code, 0);
    }
    D_0050323D = slot;
    if (slot >= 0) {
        return func_002DE5B0(0, 4);
    }
    return func_002DE5B0(1, 4);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5520);

s32 func_002D57C0(void) {
    return jtbl_004157B0[D_0048FDA1]();
}

#ifdef NON_MATCHING
s32 func_002D57F0(void) {
    u8 *op = D_0048FD40;
    s32 clip = D_0048FDB4;
    s32 slot = op[2];
    s32 level = op[3];
    s32 param = D_0048FDB8;
    s32 owner = (u8)func_0032E310(op[5], 0);
    UnkActor *src = &D_004FEA30[owner];
    UnkStageEntry *entry = D_004869B0->entries[src->entry];
    s32 id = func_0033A760(entry) & 0xFFFF;
    s32 unit = func_0033A760(entry);

    switch (D_0048FD90) {
    case 0:
        clip = func_002ACDF0(D_004869B0, -1, unit, -2, 0, 0, 0);
        D_0048FD90++;
        break;
    case 1:
        if (func_003362F0(D_004869B0->entries[clip]) != 0) {
            s32 made;
            UnkActor *dst;

            if ((u8)slot == 0xFF) {
                slot = (u8)func_0032E030(0);
            }
            made = (u8)func_0032D420(slot, clip, src->info->owner);
            dst = &D_004FEA30[made];
            dst->owner = (u8)level;
            dst->unk1FA = (u8)owner;
            func_00339460(D_004869B0->entries[clip], 6);
            func_00339460(D_004869B0->entries[clip], -1);
            func_00377E30(dst, 0, 0, 0, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            dst->unk124 = 0;
            dst->unk128 = 0;
            D_0048FDE0.cards[(u8)made].unk8 = id;
            func_0038D180(dst, made, 1);
            dst->unk1C4 = src->unk1C4;
            UnkActor_copyPose(dst, src);
            dst->info->fields11b.kind = D_004FEA30[(u8)owner].info->fields11b.kind;
            D_0048FD9C += 4;
            return 1;
        }
        break;
    }
    D_0048FDB4 = clip;
    D_0048FDB8 = param;
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D57F0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5B20);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5CA0);

s32 func_002D5E90(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 code = op[0];
    s32 kind = op[1];
    s32 index = op[2];
    s8 arg = op[3];
    s32 on = op[4] != 0 ? 1 : 0;
    UnkActor *actor = &D_004FEA30[(u8)func_0032E310(code, 0)];

    if ((u8)on) {
        func_0032B1C0(actor, kind, index, arg);
    } else {
        func_0032B350(actor, kind, index);
    }
    D_0048FD9C += 5;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5F60);

s32 func_002D6190(void) {
    func_0032E310(D_0048FD40[D_0048FD9C], 0);
    D_0048FD9C += 2;
    return 1;
}

s32 func_002D61E0(void) {
    D_0048FD9C += 6;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002D6200(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)];
    UnkStageEntry *entry = D_004869B0->entries[actor->entry];

    D_0048FDB4 = op[0];
    if (op[0] == 10) {
        D_0048FDB8 = func_0033A760(entry) & 0xFF;
    } else {
        D_0048FDB8 = func_0033A760(entry) & 0xFFFF;
    }
    D_0048FDBC = actor->info->owner;
    D_0048FD9C += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D6200);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D62F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D64C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D6680);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D6A60);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D7320);

void *func_002D7760(void *object, s32 flags) {
    if (object != NULL) {
        func_00341C40((u8 *)object + 0x210, -1);
        if ((s16)flags > 0) {
            func_0014F780(object);
        }
    }
    return object;
}

void *func_002D77C0(u8 *object) {
    func_002D7840(object);
    func_002D7830(object + 0x80);
    func_002D7830(object + 0xB4);
    func_002D7820(object + 0xE8);
    func_002D7820(object + 0xF8);
    func_001D9A20((igMatrix44f *)(object + 0x178));
    *(s32 *)(object + 0x1C0) = -1;
    *(s32 *)(object + 0x1B8) = 0;
    return object;
}

void *func_002D7820(void *object) {
    return object;
}

void *func_002D7830(void *object) {
    return object;
}

u8 *func_002D7840(u8 *object) {
    func_001D9A20((igMatrix44f *)(object + 0x34));
    return object;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D7870);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D7990);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D7D00);

s32 func_002D83F0(void) {
    func_0032D660(D_004933B0[D_004934D2], 1);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D8430);

#ifdef NON_MATCHING
s32 func_002D8550(void) {
    s32 slot = (u8)func_0032E310(D_0048FD40[D_0048FD9C], 0);
    UnkActor *actor = &D_004FEA30[slot];

    D_0048FDB4 = 1;
    D_0048FDB8 = D_0048FDE0.cards[slot].id;
    actor->info->fields11.state = 0;
    if (slot >= 0x10) {
        D_0048FDB8 += 0x200;
    }
    D_0048FDBC = actor->info->owner;
    D_0048FDBC |= 0x80;
    D_0048FDC0 = slot;
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D8550);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D8660);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D89C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D8DA0);

#ifdef NON_MATCHING
s32 func_002D9120(void) {
    u8 op = D_0048FD40[D_0048FD9C];

    if (op == 0) {
        if (D_004934ED.value >= 4) {
            D_004934ED.value = 0;
        } else {
            D_004934ED.value++;
        }
    } else if (op == 1) {
        if (D_004934ED.value == 0) {
            D_004934ED.value = 4;
        } else {
            D_004934ED.value--;
        }
    } else {
        D_004934ED.value = 0;
    }
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D9120);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D9240);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D9580);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D9640);

void *func_002D9970(void *object) {
    return object;
}

