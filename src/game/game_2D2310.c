#include "common.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"
#include "game/board.h"
#include "game/options.h"
#include "game/worldpos.h"

/* Event-script opcode handlers (docs/game-engine.md, "Event scripts"): actors, turn order and the
 * script's result registers D_0048FDB4.. Compiled as C++, so the func_XXXXXXXX names are declared
 * extern "C" below. */

/* Six angles in degrees (D_004158A0) and two random-pick modes (D_004157A8): copied whole to the stack. */
typedef struct UnkAngles {
    f32 v[6];
} UnkAngles;
typedef struct UnkPair {
    u32 v[2];
} UnkPair;

/* A board cell's coordinates (func_00377AD0). */
typedef struct UnkShort3 {
    u16 x;
    u16 z;
    u16 y;
} UnkShort3;

/* A position with no w (func_002D9970 is its constructor). */
typedef struct UnkVec3f {
    f32 x;
    f32 y;
    f32 z;
} UnkVec3f;

extern "C" {
/* The dispatchers' handler tables. */
extern s32 (*jtbl_00415750[])(void);
extern s32 (*jtbl_004157B0[])(void);

extern u16 D_004FE966;
extern f32 D_0049339C;

/* The script's result registers. */
extern u8 D_004933B0[];

s32 func_0032E310(s32 code, s32 start);
f32 func_0032B480(UnkActor *actor, s32 index);
s32 func_0032B1C0(UnkActor *actor, u8 kind, u8 index, s8 arg3);
s32 func_0032B350(UnkActor *actor, u8 kind, u8 index);
void func_0032D660(u8 slot, s32 on);
s32 func_0033A760(UnkStageEntry *entry);
void func_003187D0(u16 flag);
void func_00364420(u8 slot);
void func_0014F780(void *p);
void __dt__10UnkIntListFv(void *list, s32 flags);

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

extern UnkAngles D_004158A0;
extern u8 D_005098F1;
extern u8 D_005098F2;
s32 func_0032D6E0(void);
s32 func_0032D6F0(u8 slot, f32 range);
s32 func_002C2630(UnkBoardView *board, UnkWorldPos pos);
s32 func_002DE550(s32 n);
extern u16 D_00486652;
extern u16 D_004FE920;
extern u16 D_004FE922;
void func_0032D640(u8 cell, f32 *pos, f32 angle);
s32 func_003270B0(void);
UnkCamNode *func_002B4AB0(UnkCamSlots *slots, s32 index);
void *__ct__10UnkIntListFv(void *list);
void func_0038DF20(UnkActor *actor, u8 arg1, s32 arg2);
void func_0038FC80(UnkActor *actor, s32 arg1, u8 x, u8 z, s32 arg4);
void func_003D7090(u16 count);
void func_003D70F0(u8 slot, u16 a, u16 b, u8 c);
void func_003D71A0(s32 a, s32 b, s32 c);
void func_003D7310(u8 *list);
void func_003D73D0(void);
extern u8 *D_00493678;
extern s32 D_00493680;
extern s32 D_00493688;
extern igVec4f D_004937D0[2];
extern igVec4f D_00493800[2];
extern UnkVec3f D_00493830[2];
extern s8 D_004937F0;
extern s8 D_00493820;
extern s8 D_00493848;
void func_00377AD0(UnkShort3 *out, void *pos);
s32 func_002B17D0(s32 a, s32 b, s32 c);
s32 func_002B1F30(s32 handle);
u8 *func_002B1EA0(s32 index);
void func_0014F610(void *p);
s32 func_002AD3D0(UnkStage *stage, s32 slot, s32 owner, u32 flags, void *data, s32 size);
void __construct_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void func_002AFF50(void *pose, void *scale, s32 time, s32 mode);
extern UnkPair D_004157A8;
extern u8 D_00486550;
extern u8 D_004866A8;
u8 *func_0032A880(UnkActor *actor, s32 kind);
s32 func_00318890(u16 flag);
s32 func_003189D0(u16 start, u16 count);
s32 func_0032E090(s32 owner, s32 start);
s32 func_0032B590(UnkActor *actor);
s32 func_0032B5F0(UnkActor *actor);
s32 func_002DE7A0(u8 slot, s32 size);
void *memset(void *dst, s32 value, u32 size);
void qsort(void *base, u32 count, u32 size, u32 compare);
s32 func_002AC000(UnkStage *stage, s32 id, s32 start);
u32 func_002AC6D0(UnkStage *stage, s32 owner);
s32 func_002B75F0(s32 range);
void func_00338610(UnkStageEntry *entry, s32 arg1, s32 arg2);
void func_00338EA0(UnkStageEntry *entry, s32 on);
void func_0033BB80(UnkStageEntry *entry);
void func_002B03F0(void *a, void *b, s32 c, s32 d);
igVec4f *func_002B0730(void *pose);
void func_002B0870(void *pose, f32 *angles, s32 time, s32 mode);
void func_002AA7D0(void *obj, u8 a, s64 time, u8 b);
s32 func_003937C0(UnkActor *actor, s32 id);
s32 func_00393950(UnkActor *actor, u16 id);
void func_0036C770(s32 a, s32 b, s32 c, s32 d);
void func_0036CD80(s32 a);
void func_0036DCC0(s32 a, s32 b);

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
void *__ct__12UnkActorBaseFv(u8 *object);
void *__ct__11UnkWorldPosFv(void *object);
void *__ct__10UnkFloat12Fv(void *object);
u8 *__ct__12UnkPlacementFv(u8 *object);
s32 func_002D83F0(void);
s32 func_002D9120(void);
void *func_002D9970(void *object);

s32 func_002D24B0(void); s32 func_002D2630(void); s32 func_002D2730(void);
s32 func_002D2D90(void); s32 func_002D2FA0(void); s32 func_002D4190(void);
s32 func_002D42D0(void); s32 func_002D4510(void); s32 func_002D4890(void); s32 func_002D4DB0(void);
s32 func_002D5080(void); s32 func_002D5220(u8 *a, u8 *b); s32 func_002D5520(void);
s32 func_002D5B20(void); s32 func_002D5CA0(void); s32 func_002D5F60(void); s32 func_002D62F0(void);
s32 func_002D64C0(void); s32 func_002D6680(void); s32 func_002D6A60(void); s32 func_002D7320(void);
s32 func_002D7870(void); s32 func_002D7990(void); s32 func_002D7D00(void); s32 func_002D8430(void);
s32 func_002D8660(void); s32 func_002D89C0(void); s32 func_002D8DA0(void);
s32 func_002D9240(void); s32 func_002D9580(void); s32 func_002D9640(void);

}

#ifdef NON_MATCHING
s32 func_002D2310(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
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
    D_0048FD40.pos += 14;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2310);
#endif

s32 func_002D2490(void) {
    D_0048FD40.pos += 1;
    return 1;
}

/* Turns actor op[0] to the angle op[1..2] / 1000; with op[3..4] zero the angle is relative to
 * its stage entry's rotation and wrapped into [-pi, pi]. */
#ifdef NON_MATCHING
s32 func_002D24B0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 absolute = (u16)(op[4] << 8 | op[3]);
    s32 index = func_0032E310(op[0], 0);
    UnkActor *actor = &D_004FEA30[index];
    UnkStageEntry *entry = D_004869B0->entries[actor->entry];
    f32 angle = (s16)(op[2] << 8 | op[1]) / 1000.0f;

    if (absolute == 0) {
        angle += entry->pose.t.rot.y;
        while (angle < -3.141592f) {
            angle += 6.283184f;
        }
        while (angle > 3.141592f) {
            angle -= 6.283184f;
        }
    }
    func_0032D640(index, &actor->cur.pos.x, angle);
    D_0048FD40.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D24B0);
#endif

s32 func_002D2620(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002D2630(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkActor *actor = &D_004FEA30[func_0032E310(op[0], 0)];

    switch (op[1]) {
    case 0:
        break;
    case 1:
        break;
    case 2: {
        f32 angle = func_0032B480(actor, op[2]);

        while (angle < 0.0f) {
            angle += 6.283184f;
        }
        D_004935B0[8] = (s32)(1000.0f * angle);
    } break;
    }
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2630);
#endif

#ifdef NON_MATCHING
s32 func_002D2730(void) {
    u8 *op = D_0048FD40.code;
    u8 flags = op[3];
    u8 kind = op[4];
    s32 id = (u16)((op[6] << 8) | op[5]);
    u8 base = op[2];

    if (kind == 0xFF && (u16)id == 0xFFFF) {
        kind = D_0048FD40.regs[0].w;
        id = (u16)D_0048FD40.regs[1].w;
        flags = D_0048FD40.regs[2].w;
    }
    switch (D_0048FD40.step) {
    case 0:
        D_0048FD40.regs[7].w = func_002B17D0(0, kind, id);
        D_0048FD40.step++;
    case 1:
        if (func_002B1F30(D_0048FD40.regs[7].w) == 0) {
            break;
        }
        D_00493680 = 0;
        D_00493678 = func_002B1EA0(D_0048FD40.regs[7].w);
        D_0048FD40.step++;
    case 2: {
        u8 *entry = D_00493678 + D_00493680 * 4;
        u8 *start = entry + (entry[0] | (entry[1] << 8) | (entry[2] << 16) | (entry[3] << 24));
        s32 next = entry[4] | (entry[5] << 8) | (entry[6] << 16) | (entry[7] << 24);
        u8 *end = entry + next + 4;

        if (next == 0) {
            if (D_00493678 != NULL) {
                func_0014F610(D_00493678);
            }
            D_0048FD40.pos += 5;
            return 0x81;
        }
        if (start == end) {
            D_0048FD40.step++;
        } else {
            D_00493688 = func_002AD3D0(D_004869B0, -1, ((u16)id | ((D_00493680 << 24) | (kind << 16))) & 0x7FFFFFFF, 0x20000000, start, end - start);
            D_0048FD40.step++;
        }
    } break;
    case 3:
        if (func_003362F0(D_004869B0->entries[D_00493688]) != 0) {
            func_0032D420(base + D_00493680, D_00493688, flags);
            func_00339460(D_004869B0->entries[D_00493688], 6);
            func_00339460(D_004869B0->entries[D_00493688], -1);
            func_00377E30(&D_004FEA30[base + D_00493680], 0, 0, 0, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            D_0048FD40.step = 2;
            D_00493680++;
        }
        break;
    default:
        return 0x80;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2730);
#endif

s32 func_002D2A80(void) {
    return jtbl_00415750[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
s32 func_002D2AB0(void) {
    switch (D_0048FD40.step) {
    case 0: {
        UnkActor *actor = &D_004FEA30[D_00503230.current];

        if (actor->info->fields11b.kind == 3) {
            func_003187D0(0x493);
            return 1;
        }
        func_00364420(D_00503230.current);
        D_005033A0->unkF4 = 0.0f;
        D_0048FD40.step++;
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
    switch (D_0048FD40.step) {
    case 0: {
        UnkActor *actor = &D_004FEA30[D_00503230.current];

        if (actor->info->fields11b.kind == 3) {
            return 1;
        }
        D_005033A0->unkF4 -= 32.0f * D_0049339C;
        if (D_005033A0->unkF4 <= 0.0f) {
            D_005033A0->unkF4 = 0.0f;
            D_0048FD40.step++;
        }
        D_0048FD40.step++;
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

#ifdef NON_MATCHING
s32 func_002D2D90(void) {
    u8 first = D_0048FD40.code[D_0048FD40.pos] != 0 ? 0 : 1;
    UnkActor *actor;

    if (first) {
        UnkBoardCell *cell = &D_005033A0->cells[D_004FE920 + D_004FE922 * D_005033A0->sizes[D_005033A0->size]->w];

        if ((cell->flags & 1) && !(cell->unk0E & 1)) {
            D_0048FD40.pos += 3;
            return 1;
        }
        actor = &D_004FEA30[D_00503230.current];
        if (actor->info->fields11b.kind == 3 && D_004FE920 == (s32)(actor->cur.pos.x / 10.0f) && D_004FE922 == (s32)(actor->cur.pos.z / 10.0f)) {
            D_0048FD40.pos += 3;
            return 1;
        }
    } else {
        actor = &D_004FEA30[D_00503230.current];
        if (D_005098F1 != (u16)(actor->cur.pos.x / 10.0f) || D_005098F2 != (u16)(actor->cur.pos.z / 10.0f)) {
            D_0048FD40.pos += 3;
            return 1;
        }
    }
    return func_002DE5B0(0, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2D90);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D2FA0);

#ifdef NON_MATCHING
s32 func_002D4190(void) {
    s32 angle;
    UnkActor *actor = &D_004FEA30[D_00503230.current];
    f32 pos[3];

    if (D_00486652 & 0x820) {
        angle = -90;
    } else if (D_00486652 & 0x480) {
        angle = 90;
    } else {
        return 0x81;
    }
    angle += (s32)(180.0f * func_002B0730(actor)->y / 3.141592f);
    angle += angle < 0 ? -45 : 45;
    pos[0] = actor->cur.pos.x;
    pos[1] = actor->cur.pos.y;
    pos[2] = actor->cur.pos.z;
    func_0032D640(D_00503230.current, pos, 3.141592f * (angle - angle % 90) / 180.0f);
    func_003270B0();
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D4190);
#endif

#ifdef NON_MATCHING
s32 func_002D42D0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 code = op[0];
    u8 which = op[1];
    s32 i;

    if (code == 0xFF) {
        i = 0;
    } else {
        i = func_0032E310(code, 0);
    }
    while (i >= 0) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            UnkTransform *src = NULL;
            UnkTransform *dst = NULL;

            switch (which & 0xF0) {
            case 0x00:
                src = &actor->cur;
                break;
            case 0x10:
                src = &actor->prev;
                break;
            case 0x20:
                src = &actor->saved;
                break;
            }
            switch (which & 0xF) {
            case 0:
                dst = &actor->cur;
                func_002B03F0(actor, actor, 0, 0);
                break;
            case 1:
                dst = &actor->prev;
                break;
            case 2:
                dst = &actor->saved;
                break;
            }
            if (src != NULL && dst != NULL) {
                dst->pos.x = src->pos.x;
                dst->pos.y = src->pos.y;
                dst->pos.z = src->pos.z;
                dst->pos.w = src->pos.w;
                dst->rot.x = src->rot.x;
                dst->rot.y = src->rot.y;
                dst->rot.z = src->rot.z;
                dst->rot.w = src->rot.w;
                dst->scale.x = src->scale.x;
                dst->scale.y = src->scale.y;
                dst->scale.z = src->scale.z;
                dst->scale.w = src->scale.w;
                dst->flags = src->flags;
            }
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = func_0032E090(code - 0x40, i);
        } else {
            break;
        }
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D42D0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D4510);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D4890);

s32 func_002D4C80(void) {
    UnkActor *actor = &D_004FEA30[D_00503230.current];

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

#ifdef NON_MATCHING
s32 func_002D4DB0(void) {
    UnkActor *actor = &D_004FEA30[D_004FE966];

    if (D_0048FD40.step == 0) {
        s32 result = func_0032D6E0();

        if (result > 0) {
            D_0048FD40.step = 13;
        } else if (D_00486652 & 0x4000) {
            UnkBoardView *board = D_005033A0;
            UnkWorldPos pos;

            pos.x = actor->cur.pos.x;
            pos.y = actor->cur.pos.y;
            pos.z = actor->cur.pos.z;
            pos.w = actor->cur.pos.w;
            if (!(board->cells[func_002C2630(board, pos)].unk0E & 1)) {
                D_0048FD40.step = 10;
                {
                    u16 from = actor->saved.pos.x / 10.0f;

                    if (from == (u16)(actor->cur.pos.x / 10.0f)) {
                        from = actor->saved.pos.z / 10.0f;
                        if (from == (u16)(actor->cur.pos.z / 10.0f)) {
                            D_0048FD40.step = 11;
                        }
                    }
                }
                actor->unk1F8 = 0;
            }
        } else if (D_00486652 & 0x2000) {
            s32 idle = actor->unk11C.x == 0;

            if (idle) {
                idle = actor->unk11C.z == 0;
            }
            if (idle) {
                func_00377E30(actor, 0, 0, 0xF, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            }
            D_0048FD40.step = 11;
        } else if (D_00486652 & 0x300) {
            D_0048FD40.step = 12;
        } else if (result < 0) {
            func_0032D6F0(D_004FE966, 1.0f);
        }
    }
    switch (D_0048FD40.step) {
    case 10:
        if (func_0032D6F0(D_004FE966, 1.0f) != 0) {
            return 0x80;
        }
    case 11:
    case 12:
    case 13:
        return func_002DE550(D_0048FD40.step - 10);
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D4DB0);
#endif

#ifdef NON_MATCHING
s32 func_002D5080(void) {
    UnkPair modes;
    u8 *op;
    s32 i;
    u8 kinds;
    u8 mode;
    u8 *list;

    modes = D_004157A8;
    op = D_0048FD40.code + D_0048FD40.pos;
    kinds = op[0];
    mode = op[1];
    list = (u8 *)func_002DE7A0(0, 0x20);

    memset(list, 0xFF, 0x20);
    for (i = 0; i < 32; i++) {
        UnkActor *actor;

        actor = &D_004FEA30[i];

        if (actor->flags & 1) {
            if ((kinds & 1) && func_0032B590(actor) != 0) {
                continue;
            }
            if ((kinds & 2) && func_0032B5F0(actor) == 0) {
                continue;
            }
            list[i] = i;
        }
    }
    qsort(list, 0x20, 1, modes.v[mode]);
    D_004935B0[1] = 0;
    func_002DE720(1);
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5080);
#endif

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

#ifdef NON_MATCHING
s32 func_002D5220(u8 *a, u8 *b) {
    UnkCamNode *cam = func_002B4AB0(D_004877F0, D_004877F0->current);
    f32 camX = cam->pos.x;
    f32 camZ = cam->pos.z;
    s32 slotA = *a;
    s32 slotB = *b;
    UnkActor *pa;
    UnkActor *pb;
    f32 da;
    f32 db;

    if (slotA == 0xFF && slotB == 0xFF) {
        return 0;
    }
    if (slotA != 0xFF && slotB == 0xFF) {
        return -1;
    }
    if (slotA == 0xFF && slotB != 0xFF) {
        return 1;
    }
    pa = &D_004FEA30[slotA];
    pb = &D_004FEA30[slotB];
    da = (pa->cur.pos.x - camX) * (pa->cur.pos.x - camX) + (pa->cur.pos.z - camZ) * (pa->cur.pos.z - camZ);
    db = (pb->cur.pos.x - camX) * (pb->cur.pos.x - camX) + (pb->cur.pos.z - camZ) * (pb->cur.pos.z - camZ);
    if (da == db) {
        return 0;
    }
    if (da < db) {
        return -1;
    }
    return da > db ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5220);
#endif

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
        D_00503230.selected = value;
        *pos += 1;
        func_002DE720(1);
    }
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_002D5400(void) {
    func_002DE720(-1);
    func_002DE600(3);
    return 1;
}

s32 func_002D5430(void) {
    D_00503230.selected = func_0032E310(D_0048FD40.code[D_0048FD40.pos], 0);
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002D5490(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 code = op[0];
    s32 on = op[1] != 0 ? 1 : 0;
    s32 slot;

    if (on) {
        slot = func_0032E310(code, D_00503230.selected + 1);
    } else {
        slot = func_0032E310(code, 0);
    }
    D_00503230.selected = slot;
    if (slot >= 0) {
        return func_002DE5B0(0, 4);
    }
    return func_002DE5B0(1, 4);
}

#ifdef NON_MATCHING
s32 func_002D5520(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;

    switch (op[0]) {
    case 0:
        D_0048FD40.pos += 1;
        D_004934D0.index = 0;
        break;
    case 1:
        if ((s32)D_004934D0.index < D_004934D0.count) {
            D_00503230.selected = D_004933B0[D_004934D0.index];
            D_0048FD40.pos += 3;
        } else {
            D_0048FD40.pos = (s16)((op[2] << 8) | op[1]);
            D_0048FD40.pos += 3;
        }
        D_004934D0.index++;
        break;
    case 2: {
        UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)];
        s32 i;

        for (i = 0; i < D_004934D0.count; i++) {
            s32 best = 10000;
            s32 found = -1;
            s32 j;

            for (j = i; j < D_004934D0.count; j++) {
                UnkActor *other = &D_004FEA30[D_004933B0[j]];

                if (actor != other) {
                    UnkShort3 a;
                    UnkShort3 b;
                    UnkShort3 c;
                    UnkShort3 d;
                    s32 dx;
                    s32 dz;
                    s32 dist;

                    func_00377AD0(&a, actor);
                    func_00377AD0(&b, other);
                    dx = a.x - b.x;
                    func_00377AD0(&c, actor);
                    func_00377AD0(&d, other);
                    dz = c.z - d.z;
                    if (dx < 0) {
                        dx = -dx;
                    }
                    if (dz < 0) {
                        dz = -dz;
                    }
                    dist = dx + dz;
                    if (dist < best) {
                        best = dist;
                        found = j;
                    }
                }
            }
            if (found >= 0) {
                u8 swap = D_004933B0[i];

                D_004933B0[i] = D_004933B0[found];
                D_004933B0[found] = swap;
            }
        }
        D_0048FD40.pos += 2;
    } break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5520);
#endif

s32 func_002D57C0(void) {
    return jtbl_004157B0[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
s32 func_002D57F0(void) {
    u8 *op;
    s32 clip;
    s32 slot;
    s32 level;
    s32 param;
    s32 owner;
    UnkActor *src;
    UnkStageEntry *entry;
    s32 id;
    s32 unit;

    op = D_0048FD40.code;
    clip = D_0048FD40.regs[0].w;
    slot = op[2];
    level = op[3];
    param = D_0048FD40.regs[1].w;
    owner = (u8)func_0032E310(op[5], 0);
    src = &D_004FEA30[owner];
    entry = D_004869B0->entries[src->entry];
    id = func_0033A760(entry) & 0xFFFF;
    unit = func_0033A760(entry);

    switch (D_0048FD40.step) {
    case 0:
        clip = func_002ACDF0(D_004869B0, -1, unit, -2, 0, 0, 0);
        D_0048FD40.step++;
        break;
    case 1:
        if (func_003362F0(D_004869B0->entries[clip]) != 0) {
            UnkActor *dst;
            s32 made;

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
            dst->unk124.x = 0;
            dst->unk124.z = 0;
            D_0048FDE0.cards[(u8)made].unk8 = id;
            func_0038D180(dst, made, 1);
            dst->unk1C4 = src->unk1C4;
            UnkActor_copyPose(dst, src);
            dst->info->fields11b.kind = D_004FEA30[(u8)owner].info->fields11b.kind;
            D_0048FD40.pos += 4;
            return 1;
        }
        break;
    }
    D_0048FD40.regs[0].w = clip;
    D_0048FD40.regs[1].w = param;
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D57F0);
#endif

#ifdef NON_MATCHING
s32 func_002D5B20(void) {
    s32 i;

    if (D_0048FD40.code[D_0048FD40.pos] != 0) {
        i = 0;
    } else {
        i = D_00503230.selected + 1;
    }
    for (; i < 32; i++) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && (actor->flags & 2)) {
            if (func_00318890(0x49A) != 0) {
                if (i == D_00503230.current) {
                    continue;
                }
            } else if (func_00318890(0x481) != 0) {
                if (func_00318890(0x4A3) != 0) {
                    if (actor == D_004FE0E0.attacker || actor == D_004FE0E0.target) {
                        continue;
                    }
                } else if (actor == D_004FE0E0.attacker) {
                    continue;
                }
            } else if (actor == D_004FE0E0.attacker || actor == D_004FE0E0.target) {
                continue;
            }
            D_00503230.selected = i;
            D_0048FD40.pos += 3;
            return 1;
        }
    }
    return func_002DE5B0(0, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5B20);
#endif

#ifdef NON_MATCHING
s32 func_002D5CA0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s8 on = op[4];
    u8 kind = op[1];
    u8 index = op[2];
    u8 target = op[3];
    UnkClip *clip = NULL;

    if (on != 0) {
        UnkActor *actor = &D_004FEA30[(u8)func_0032E310(op[0], 0)];

        if (kind & 0x80) {
            clip = (UnkClip *)actor->unk108[kind & 0x7F];
        } else {
            u8 *list = func_0032A880(actor, kind);
            s32 entryIndex;

            if (kind == 0) {
                entryIndex = list[0];
            } else {
                entryIndex = list[index];
            }
            if ((u8)entryIndex != 0xFF) {
                UnkStageEntry *entry = D_004869B0->entries[(u8)entryIndex];

                if (on < 0) {
                    UnkStageEntry *next = entry->next;
                    s32 count = 0;
                    s32 pick;

                    while (next != NULL) {
                        next = next->next;
                        count++;
                    }
                    pick = func_002B75F0(count + 1);
                    while (entry != NULL && pick-- != 0) {
                        entry = entry->next;
                    }
                    if (pick > 0) {
                        entry = NULL;
                    }
                }
                index = 0;
                clip = &D_004869B0->clips[entry->clip];
            }
        }
        if (clip != NULL) {
            func_0036C770(target, func_002AC6D0(D_004869B0, clip->owner), index, 1);
        }
    } else {
        func_0036CD80(target);
        func_0036DCC0(0, 0);
    }
    D_0048FD40.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D5CA0);
#endif

s32 func_002D5E90(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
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
    D_0048FD40.pos += 5;
    return 1;
}

s32 func_002D5F60(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 code = op[0];
    u8 kind = op[1];
    u8 index = op[2];
    u8 value = op[3];
    u8 on = op[4] != 0 ? 1 : 0;

    if (on) {
        switch (D_0048FD40.step) {
        case 0: {
            s32 entryIndex = func_0032A880(&D_004FEA30[(u8)func_0032E310(code, 0)], kind)[index];

            if (entryIndex != 0xFF) {
                if (func_00318890(0x4AC) == 0) {
                    entryIndex = func_002ACDF0(D_004869B0, -1, func_0033A760(D_004869B0->entries[entryIndex]), -2, 0, 0, 0x20000000);
                } else {
                    func_00338610(D_004869B0->entries[entryIndex], 0x01000000, 1);
                }
            }
            if (entryIndex == 0xFF) {
                D_0048FD40.pos += 5;
                return 1;
            }
            D_0048FD40.regs[7].w = entryIndex;
            D_0048FD40.step++;
        }
        case 1: {
            UnkStageEntry *entry = D_004869B0->entries[D_0048FD40.regs[7].w];

            if (func_003362F0(entry) != 0) {
                entry->id = value;
                func_0033BB80(entry);
                D_0048FD40.pos += 5;
                return 1;
            }
        } break;
        }
        return 0x80;
    } else {
        s32 slot = func_002AC000(D_004869B0, value, 0);

        if (slot >= 0) {
            D_004869B0->entries[slot]->id = 0xFFFF;
        }
        D_0048FD40.pos += 5;
        return 1;
    }
}

s32 func_002D6190(void) {
    func_0032E310(D_0048FD40.code[D_0048FD40.pos], 0);
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_002D61E0(void) {
    D_0048FD40.pos += 6;
    return 1;
}

s32 func_002D6200(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)];
    UnkStageEntry *entry = D_004869B0->entries[actor->entry];

    D_0048FD40.regs[0].w = op[0];
    if (op[0] == 10) {
        D_0048FD40.regs[1].w = func_0033A760(entry) & 0xFF;
    } else {
        D_0048FD40.regs[1].w = func_0033A760(entry) & 0xFFFF;
    }
    D_0048FD40.regs[2].w = actor->info->owner;
    D_0048FD40.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002D62F0(void) {
    UnkAngles angles;
    u8 *op;
    UnkActor *actor;
    f32 rot[4];
    igVec4f *pos;

    angles = D_004158A0;
    op = D_0048FD40.code + D_0048FD40.pos;
    actor = &D_004FEA30[func_0032E310(*op, 0)];
    pos = func_002B0730(actor);
    rot[0] = pos->x;
    rot[1] = pos->y;
    rot[2] = 3.141592f * angles.v[D_0048FD40.step] / 180.0f;
    rot[3] = 1.0f;
    func_002B0870(actor, rot, 0, 0);
    if (D_0048FD40.step == 0 && D_00492640.bit2) {
        if ((u16)func_003189D0(0x445, 2) == 2) {
            if (actor->info->owner == 0) {
                func_002AA7D0(&D_00486550, 0, 0x0EE6B280, 0xFF);
            } else {
                func_002AA7D0(&D_004866A8, 0, 0x0EE6B280, 0xFF);
            }
        } else {
            func_002AA7D0(&D_00486550, 0, 0x0EE6B280, 0xFF);
        }
    }
    if (D_0048FD40.step == 5) {
        D_0048FD40.pos++;
        return 1;
    }
    D_0048FD40.step++;
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D62F0);
#endif

#ifdef NON_MATCHING
s32 func_002D64C0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u32 code = op[1];
    s32 i;

    if (code == 0xFF) {
        i = 0;
    } else {
        i = func_0032E310(code, 0);
    }
    while (i >= 0) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            if (op[0] != 0) {
                if ((actor->flags & 1) && actor->unk204 >= 0) {
                    UnkStageEntry *entry;

                    actor->flags |= 0x400;
                    entry = D_004869B0->entries[actor->unk204];
                    func_00338EA0(entry, 1);
                    func_002B03F0(entry, actor, 0, 0);
                }
            } else if (actor->flags & 1) {
                actor->flags &= ~0x400;
                if (actor->unk204 >= 0) {
                    func_00338EA0(D_004869B0->entries[actor->unk204], 0);
                }
            }
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = func_0032E090(code - 0x40, i);
        } else {
            break;
        }
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D64C0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D6680);

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D6A60);

#ifdef NON_MATCHING
s32 func_002D7320(void) {
    u8 buffer[0x268];
    UnkActor *actor = (UnkActor *)buffer;
    u8 *op;
    u8 i;

    __ct__12UnkActorBaseFv(buffer);
    __ct__10UnkIntListFv(&actor->list);
    actor->info = (UnkActorInfo *)(buffer + 0x240);
    op = D_0048FD40.code + D_0048FD40.pos;
    if (*op < 0x80) {
        u8 count = 0;
        u8 end = 16;

        i = 0;
        if (D_0048FDE0.vars.side == 1) {
            i = 16;
            end = 32;
        }
        for (; i < end; i++) {
            if (D_0048FDE0.cards[i].flags & 1) {
                D_004933B0[count] = i;
                count++;
            }
        }
        if (*op == 0) {
            D_004934D0.index = 0;
            D_004934D0.unk04 = 0;
        } else if (D_004934D0.index >= count) {
            D_004934D0.index = count - 1;
            if (D_004934D0.unk04 + 4 > D_004934D0.index) {
                if (D_004934D0.index >= 5) {
                    D_004934D0.unk04 = D_004934D0.index - 4;
                } else {
                    D_004934D0.unk04 = 0;
                }
            }
        }
        D_004934D0.count = count;
    }
    func_003D7090(D_004934D0.count);
    for (i = 1; i < D_004934D0.count; i++) {
        u8 slot = D_004933B0[i];

        actor->info->level = D_0048FDE0.cards[slot].level;
        actor->info->owner = D_0048FDE0.vars.side;
        actor->info->bits10.bit3 = 0;
        func_0038D180(actor, D_0048FDE0.cards[slot].id, 0);
        func_0038DF20(actor, D_0048FDE0.vars.unk14E, 0);
        func_0038FC80(actor, 0, D_004FE920, D_004FE922, 0);
        switch (D_004934ED.value) {
        case 0:
            func_003D70F0(slot, actor->unk158, actor->info->id, actor->info->level);
            break;
        case 1:
            func_003D70F0(slot, actor->info->level, actor->unk158, actor->info->id);
            break;
        case 2:
            func_003D70F0(slot, actor->unk136, actor->unk158, actor->info->id);
            break;
        case 3:
            func_003D70F0(slot, actor->unk13E, actor->unk158, actor->info->id);
            break;
        default:
            func_003D70F0(slot, actor->unk140, actor->unk158, actor->info->id);
            break;
        }
    }
    switch (D_004934ED.value) {
    case 0:
        func_003D71A0(0, 0, 1);
        break;
    case 1:
        func_003D71A0(1, 0, 0);
        break;
    case 2:
        func_003D71A0(0, 0, 0);
        break;
    case 3:
        func_003D71A0(1, 0, 0);
        break;
    case 4:
    default:
        func_003D71A0(1, 0, 0);
        break;
    }
    func_003D7310(D_004933B0 + 1);
    func_003D73D0();
    D_0048FD40.pos += 1;
    __dt__10UnkIntListFv(&actor->list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D7320);
#endif

void *func_002D7760(void *object, s32 flags) {
    if (object != NULL) {
        __dt__10UnkIntListFv((u8 *)object + 0x210, -1);
        if ((s16)flags > 0) {
            func_0014F780(object);
        }
    }
    return object;
}

void *__ct__12UnkActorBaseFv(u8 *object) {
    __ct__12UnkPlacementFv(object);
    __ct__10UnkFloat12Fv(object + 0x80);
    __ct__10UnkFloat12Fv(object + 0xB4);
    __ct__11UnkWorldPosFv(object + 0xE8);
    __ct__11UnkWorldPosFv(object + 0xF8);
    func_001D9A20((igMatrix44f *)(object + 0x178));
    *(s32 *)(object + 0x1C0) = -1;
    *(s32 *)(object + 0x1B8) = 0;
    return object;
}

void *__ct__11UnkWorldPosFv(void *object) {
    return object;
}

void *__ct__10UnkFloat12Fv(void *object) {
    return object;
}

u8 *__ct__12UnkPlacementFv(u8 *object) {
    func_001D9A20((igMatrix44f *)(object + 0x34));
    return object;
}

#ifdef NON_MATCHING
s32 func_002D7870(void) {
    UnkActor *actor;
    s32 slot = D_004933B0[D_004934D0.index];
    u8 owner;

    actor = &D_004FEA30[slot];
    owner = slot / 16;
    D_0048FD40.regs[0].w = 1;
    if (slot == 0 || slot == 16) {
        actor->info->owner = owner;
        func_0038D180(actor, 0x115, 1);
        D_0048FD40.regs[1].w = func_003937C0(actor, 0x115);
    } else {
        func_0038D180(actor, D_0048FDE0.cards[(u8)slot].id, 1);
        D_0048FD40.regs[1].w = func_00393950(actor, actor->info->id);
    }
    D_00503230.current = slot;
    D_0048FD40.regs[3].w = (u8)slot;
    D_0048FD40.regs[2].w = D_0048FDE0.vars.side;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D7870);
#endif

extern "C" {
extern UnkActorInfo *D_00503120;
typedef struct UnkCardForm2D2 {
    /* 0x0 */ u16 : 4;
    /* 0x0 */ u16 kind : 8;
    /* 0x0 */ u16 : 4;
    /* 0x2 */ char pad2[0xC];
} UnkCardForm2D2;
extern UnkCardForm2D2 D_0041AB90[];
}
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D7990);

#ifdef NON_MATCHING
s32 func_002D7D00(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 index = (u8)func_0032E310(op[1], 0);
    UnkActor *actor = &D_004FEA30[index];

    if (op[0] == 0) {
        if (index == 0 || index == 0x10) {
            D_0048FDE0.cards[(u8)index].unk6_5 = 0;
            D_0048FDE0.cards[(u8)index].flag4 = 0;
            actor->info->level = D_0048FDE0.cards[(u8)index].level;
            actor->info->exp = D_0048FDE0.cards[(u8)index].exp;
            actor->info->bits10.bit4 = 0;
            actor->info->bits10.bit3 = 0;
            actor->info->fields11b.kind = 0;
        } else {
            D_0048FDE0.cards[index].unk6_5 = 1;
            D_0048FDE0.cards[index].flag4 = 0;
            actor->info->level = D_0048FDE0.cards[index].level;
            actor->info->exp = D_0048FDE0.cards[index].exp;
            actor->info->bits10.bit4 = 0;
            actor->info->bits10.bit3 = 1;
            actor->info->fields11b.kind = 0;
        }
        func_0038D180(actor, D_0048FDE0.cards[(u8)index].id, 1);
    } else if (op[0] == 1) {
        UnkBattleCard *card = &D_0048FDE0.cards[index];

        card->unk6_5 = 0;
        card->flag4 = 0;
        actor->info->level = card->level;
        actor->info->exp = D_0048FDE0.cards[index].exp;
        actor->info->bits10.bit4 = 0;
        actor->fields155.mode = 3;
        actor->info->bits10.bit3 = 0;
        actor->info->fields11b.kind = D_00503120->fields11b.kind;
        func_0038D180(actor, card->id, 3);
    } else if (op[0] == 2) {
        UnkBattleCard *card = &D_0048FDE0.cards[index];
        s8 count = actor->info->unk15;
        u16 id;

        card->unk6_5 = 1;
        card->flag4 = 0;
        actor->info->bits10.bit4 = 0;
        actor->info->level = card->level;
        actor->info->exp = D_0048FDE0.cards[index].exp;
        actor->info->bits10.bit3 = 1;
        func_0038D180(actor, card->id, 1);
        id = actor->info->id;
        if (id == 0x115) {
            u8 level = actor->info->level;
            u8 step;

            if (level < 3) {
                step = 0;
            } else if (level < 6) {
                step = 1;
            } else if (level < 8) {
                step = 2;
            } else {
                step = 3;
            }
            id = step + actor->unk136 * 4 + 0x136;
        }
        if (D_0041AB90[id].kind == 1) {
            card->unk6_5 = 0;
            card->flag4 = 0;
            actor->info->bits10.bit4 = 0;
            actor->fields155.mode = 3;
            actor->info->bits10.bit3 = 0;
            func_0038D180(actor, card->id, 3);
        }
        count = count - 1;
        if (count < 0) {
            count = 0;
        }
        actor->info->unk15 = count;
        actor->info->fields11b.kind = D_00503120->fields11b.kind;
    } else if (op[0] == 3) {
        UnkBattleCard *card = &D_0048FDE0.cards[index];
        s8 count = actor->info->unk15;

        card->unk6_5 = 1;
        card->flag4 = 0;
        actor->info->bits10.bit4 = 0;
        actor->info->level = card->level;
        actor->info->exp = D_0048FDE0.cards[index].exp;
        actor->info->bits10.bit3 = 1;
        func_0038D180(actor, card->id, 1);
        actor->info->bits10.bit3 = 1;
        actor->info->unk15 = count;
        actor->info->fields11b.kind = D_00503120->fields11b.kind;
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D7D00);
#endif

s32 func_002D83F0(void) {
    func_0032D660(D_004933B0[D_004934D0.index], 1);
    return 1;
}

#ifdef NON_MATCHING
s32 func_002D8430(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 count = 0;
    u8 i = 0;
    u8 end = 16;

    if (D_0048FDE0.vars.side == 1) {
        i = 16;
        end = 32;
    }
    for (; i < end; i++) {
        if (D_0048FDE0.cards[i].flags & 1) {
            if (!(D_004FEA30[i].flags & 1)) {
                count++;
            }
        }
    }
    if (count == 0) {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
    } else {
        D_0048FD40.pos += 2;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D8430);
#endif

s32 func_002D8550(void) {
    s32 slot = (u8)func_0032E310(D_0048FD40.code[D_0048FD40.pos], 0);
    UnkActor *actor = &D_004FEA30[slot];

    D_0048FD40.regs[0].w = 1;
    D_0048FD40.regs[1].w = D_0048FDE0.cards[slot].id;
    actor->info->fields11.state = 0;
    if (slot >= 0x10) {
        D_0048FD40.regs[1].w += 0x200;
    }
    D_0048FD40.regs[2].w = actor->info->owner;
    D_0048FD40.regs[2].w |= 0x80;
    D_0048FD40.regs[3].w = slot;
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002D8660(void) {
    u8 buffer[0x268];
    UnkActor *actor = (UnkActor *)buffer;
    s32 i;

    __ct__12UnkActorBaseFv(buffer);
    __ct__10UnkIntListFv(&actor->list);
    actor->info = (UnkActorInfo *)(buffer + 0x240);
    if (D_0048FD40.code[D_0048FD40.pos] < 0x80) {
        s32 count = 0;

        for (i = 0; i < 50; i++) {
            if (D_0048FDE0.items[i].present) {
                D_004933B0[count] = i;
                count++;
            }
        }
        D_004934D0.index = 0;
        D_004934D0.unk04 = 0;
        D_004934D0.count = count;
    }
    func_003D7090(D_004934D0.count);
    for (i = 0; i < D_004934D0.count; i++) {
        u8 slot = D_004933B0[i];

        actor->info->level = D_0048FDE0.items[slot].level;
        actor->info->owner = D_0048FDE0.vars.side;
        actor->info->bits10.bit3 = 0;
        func_0038D180(actor, D_0048FDE0.items[slot].id, 0);
        func_0038DF20(actor, D_0048FDE0.vars.unk14E, 0);
        switch (D_004934ED.value) {
        case 0:
            func_003D70F0(slot, actor->unk158, actor->info->id, actor->info->level);
            break;
        case 1:
            func_003D70F0(slot, actor->info->level, actor->unk158, actor->info->id);
            break;
        case 2:
            func_003D70F0(slot, actor->unk136, actor->unk158, actor->info->id);
            break;
        case 3:
            func_003D70F0(slot, actor->unk138, actor->unk158, actor->info->id);
            break;
        default:
            func_003D70F0(slot, actor->unk140, actor->unk158, actor->info->id);
            break;
        }
    }
    switch (D_004934ED.value) {
    case 0:
        func_003D71A0(0, 0, 1);
        break;
    case 1:
        func_003D71A0(1, 0, 0);
        break;
    case 2:
        func_003D71A0(0, 0, 0);
        break;
    case 3:
        func_003D71A0(1, 0, 0);
        break;
    case 4:
    default:
        func_003D71A0(1, 0, 0);
        break;
    }
    func_003D7310(D_004933B0);
    func_003D73D0();
    D_0048FD40.pos += 1;
    __dt__10UnkIntListFv(&actor->list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D8660);
#endif

extern "C" s32 func_00393A40(u8 side);
#ifdef NON_MATCHING
/* The stack actor with its list and its own card data behind it (as func_00386D40's). */
typedef struct UnkTempActor {
    /* 0x000 */ char pad000[0x130];
    /* 0x130 */ UnkActorInfo *info;
    /* 0x134 */ char pad134[0xDC];
    /* 0x210 */ u8 list[0x30];
    /* 0x240 */ UnkActorInfo infoData;
} UnkTempActor;
s32 func_002D89C0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 side = D_0048FDE0.vars.side;
    UnkTempActor temp;
    void *list;
    UnkActor *actor;
    UnkBattleItem *item;
    s32 count;
    s32 total;
    s32 i;

    __ct__12UnkActorBaseFv((u8 *)&temp);
    list = temp.list;
    __ct__10UnkIntListFv(list);
    temp.info = &temp.infoData;
    item = &D_0048FDE0.items[D_004933B0[D_004934D0.index]];
    actor = (UnkActor *)&temp;
    if (item->flag1) {
        item->flag1 = 0;
        D_0048FD40.pos += 10;
        __dt__10UnkIntListFv(list, -1);
        return 1;
    }
    if (func_00318890(0x476) == 0) {
        D_0048FD40.pos += (s16)((op[9] << 8) | op[8]);
        D_0048FD40.pos += 8;
        __dt__10UnkIntListFv(list, -1);
        return 1;
    }
    count = 0;
    total = func_00393A40(side);
    actor->info->level = item->level;
    actor->info->owner = side;
    func_0038D180(actor, item->id, 1);
    total += actor->unk158;
    for (i = 0; i < 50; i++) {
        if (D_0048FDE0.items[i].present && D_0048FDE0.items[i].flag1) {
            count++;
        }
    }
    if (count < D_0048FDE0.players[side].unk0E) {
        if (D_0048FDE0.players[side].unk0C < total) {
            D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
            __dt__10UnkIntListFv(list, -1);
        } else if (item->unk0_14) {
            D_0048FD40.pos += (s16)((op[7] << 8) | op[6]);
            D_0048FD40.pos += 6;
            __dt__10UnkIntListFv(list, -1);
        } else {
            item->flag1 = 1;
            if (count + 1 == D_0048FDE0.players[side].unk0E) {
                D_0048FD40.pos += (s16)((op[5] << 8) | op[4]);
                D_0048FD40.pos += 4;
                __dt__10UnkIntListFv(list, -1);
            } else {
                D_0048FD40.pos += 10;
                __dt__10UnkIntListFv(list, -1);
            }
        }
    } else {
        D_0048FD40.pos += (s16)((op[3] << 8) | op[2]);
        D_0048FD40.pos += 2;
        __dt__10UnkIntListFv(list, -1);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D89C0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D8DA0);

s32 func_002D9120(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 value;

    if (op[0] == 0) {
        value = (u8)D_004934ED.value;
        if (value < 4) {
            D_004934ED.value = value + 1;
        } else {
            D_004934ED.value = 0;
        }
    } else if (op[0] == 1) {
        value = (u8)D_004934ED.value;
        if (value > 0) {
            D_004934ED.value = value - 1;
        } else {
            D_004934ED.value = 4;
        }
    } else {
        D_004934ED.value = 0;
    }
    D_0048FD40.pos += 1;
    return 1;
}

/* A 0x1C-byte card record of D_00417800 (view): 0x00 nonzero for a real card, 0x02's low five
 * bits its kind. */
typedef struct UnkCardRec2D9 {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 kind;
    /* 0x03 */ char pad03[0x19];
} UnkCardRec2D9;

extern "C" {
extern UnkCardRec2D9 D_00417800[];
extern u16 D_004937C0;
extern s32 D_004937C8;
s32 func_002AD190(UnkStage *stage, s32 slot, s32 owner, u32 flags);
s32 func_002AE5A0(UnkPose *pose, UnkStageEntry *src);
void func_003396E0(UnkStageEntry *entry);
void __dt__10UnkIntNodeFv(void *node, s32 flags);
s32 func_00341CB0(void *list, s32 value);
}

/* Script opcode: puts the card's model (clip 0x160-0x166 by the card's kind, +0x200 for side
 * 1) on the stage, chains it after the actor's entry and makes it follow, then sets the
 * actor's id list to the two entries. */
s32 func_002D9240(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkActor *actor = &D_004FEA30[func_0032E310(op[0], 0)];
    UnkCardRec2D9 *rec = &D_00417800[D_0048FDE0.cards[func_0032E310(op[0], 0)].id];
    UnkStageEntry *leader;
    UnkStageEntry *entry;

    if (rec->unk00 == 0) {
        D_0048FD40.pos++;
        return 1;
    }
    switch (D_0048FD40.step) {
    case 0:
        switch (rec->kind & 0x1F) {
        case 0:
        case 1:
        case 4:
            D_004937C0 = 0x163;
            break;
        case 2:
            D_004937C0 = 0x164;
            break;
        case 3:
            D_004937C0 = 0x165;
            break;
        case 5:
        case 6:
        case 9:
            D_004937C0 = 0x160;
            break;
        case 7:
            D_004937C0 = 0x161;
            break;
        case 8:
            D_004937C0 = 0x162;
            break;
        case 10:
        case 11:
        case 12:
        default:
            D_004937C0 = 0x166;
            break;
        }
        if (actor->info->owner == 1) {
            D_004937C0 += 0x200;
        }
        D_004937C8 = func_002AD190(D_004869B0, -1, (D_004937C0 | 0x10000) & 0x7FFFFFFF, 0);
        D_0048FD40.step++;
    case 1:
        if (func_003362F0(D_004869B0->entries[D_004937C8]) != 0) {
            leader = D_004869B0->entryAt(actor->entry);
            entry = D_004869B0->entryAt(D_004937C8);
            if (leader->next != NULL) {
                leader->next->prev = entry;
                entry->next = leader->next;
            }
            entry->prev = leader;
            leader->next = entry;
            func_003396E0(D_004869B0->entries[D_004937C8]);
            entry = D_004869B0->entries[D_004937C8];
            entry->follow = func_002AE5A0;
            entry->leader = leader;
            entry->pose.t.flags |= 3;
            __dt__10UnkIntNodeFv(actor->list.head, 1);
            actor->list.head = NULL;
            actor->list.count = 0;
            func_00341CB0(&actor->list, func_0033A760(leader));
            func_00341CB0(&actor->list, func_0033A760(D_004869B0->entries[D_004937C8]));
            D_0048FD40.pos++;
            return 1;
        }
        break;
    }
    return 0x80;
}

#ifdef NON_MATCHING
s32 func_002D9580(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 50; i++) {
        if (D_0048FDE0.items[i].present && D_0048FDE0.items[i].flag1) {
            count++;
        }
    }
    if (count > 0) {
        D_0048FD40.pos += 2;
    } else {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D9580);
#endif

#ifdef NON_MATCHING
s32 func_002D9640(void) {
    f32 rot[4];
    f32 rot2[4];

    if (D_004937F0 == 0) {
        __construct_array(D_004937D0, (void *)__ct__11UnkWorldPosFv, NULL, 0x10, 2);
        D_004937F0 = 1;
    }
    if (D_00493820 == 0) {
        __construct_array(D_00493800, (void *)__ct__11UnkWorldPosFv, NULL, 0x10, 2);
        D_00493820 = 1;
    }
    if (D_00493848 == 0) {
        __construct_array(D_00493830, (void *)func_002D9970, NULL, 0xC, 2);
        D_00493848 = 1;
    }
    if (D_0048FD40.code[D_0048FD40.pos] != 0) {
        func_002B03F0(D_004FE0E0.attacker, &D_004937D0[0], 0, 0);
        rot[0] = D_00493830[0].x;
        rot[1] = D_00493830[0].y;
        rot[2] = D_00493830[0].z;
        rot[3] = 1.0f;
        func_002B0870(D_004FE0E0.attacker, rot, 0, 0);
        func_002AFF50(D_004FE0E0.attacker, &D_00493800[0], 0, 0);
        func_002B03F0(D_004FE0E0.target, &D_004937D0[1], 0, 0);
        rot2[0] = D_00493830[1].x;
        rot2[1] = D_00493830[1].y;
        rot2[2] = D_00493830[1].z;
        rot2[3] = 1.0f;
        func_002B0870(D_004FE0E0.target, rot2, 0, 0);
        func_002AFF50(D_004FE0E0.target, &D_00493800[1], 0, 0);
    } else {
        igVec4f *v;

        D_004937D0[0].x = D_004FE0E0.attacker->cur.pos.x;
        D_004937D0[0].y = D_004FE0E0.attacker->cur.pos.y;
        D_004937D0[0].z = D_004FE0E0.attacker->cur.pos.z;
        D_004937D0[0].w = D_004FE0E0.attacker->cur.pos.w;
        v = func_002B0730(D_004FE0E0.attacker);
        D_00493830[0].x = v->x;
        D_00493830[0].y = v->y;
        D_00493830[0].z = v->z;
        D_00493800[0].x = D_004FE0E0.attacker->cur.scale.x;
        D_00493800[0].y = D_004FE0E0.attacker->cur.scale.y;
        D_00493800[0].z = D_004FE0E0.attacker->cur.scale.z;
        D_00493800[0].w = D_004FE0E0.attacker->cur.scale.w;
        D_004937D0[1].x = D_004FE0E0.target->cur.pos.x;
        D_004937D0[1].y = D_004FE0E0.target->cur.pos.y;
        D_004937D0[1].z = D_004FE0E0.target->cur.pos.z;
        D_004937D0[1].w = D_004FE0E0.target->cur.pos.w;
        v = func_002B0730(D_004FE0E0.target);
        D_00493830[1].x = v->x;
        D_00493830[1].y = v->y;
        D_00493830[1].z = v->z;
        D_00493800[1].x = D_004FE0E0.target->cur.scale.x;
        D_00493800[1].y = D_004FE0E0.target->cur.scale.y;
        D_00493800[1].z = D_004FE0E0.target->cur.scale.z;
        D_00493800[1].w = D_004FE0E0.target->cur.scale.w;
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", func_002D9640);
#endif

void *func_002D9970(void *object) {
    return object;
}

