#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "string.h"

/* Event-script opcode handlers for the battle actors' models: placement, motion, animation and
 * the stage entries they are drawn with (docs/game-engine.md, "Event scripts"). Compiled as
 * C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* A stage entry (view; docs/game-engine.md 3.12). */
typedef struct UnkStageEntry {
    /* 0x000 */ char pad000[0xB4];
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ char pad0B8[8];
    /* 0x0C0 */ s32 unkC0;
    /* 0x0C4 */ char pad0C4[8];
    /* 0x0CC */ s32 unkCC;
    /* 0x0D0 */ char pad0D0[0x28];
    /* 0x0F8 */ u16 clip;
} UnkStageEntry;

/* The stage D_004869B0 (view, as game_32B1C0's): 320 clips of 0x58 bytes, then the entries. */
typedef struct UnkStage {
    /* 0x0000 */ s32 clips[320][0x16];
    /* 0x6E00 */ UnkStageEntry *entries[256];
} UnkStage;

/* Four bytes a motion opcode passes by address (func_00377CB0, func_00339770). */
typedef struct UnkMotionArgs {
    /* 0x0 */ u8 a;
    /* 0x1 */ u8 b;
    /* 0x2 */ u8 c;
    /* 0x3 */ s8 d;
} UnkMotionArgs;

/* Copies an actor's transform and matrix to another actor (as game_2E1850's). */
inline void UnkActor_copyPose(UnkActor *dst, UnkActor *src) {
    dst->cur.pos.x = src->cur.pos.x;
    dst->cur.pos.y = src->cur.pos.y;
    dst->cur.pos.z = src->cur.pos.z;
    dst->cur.pos.w = src->cur.pos.w;
    dst->cur.rot.x = src->cur.rot.x;
    dst->cur.rot.y = src->cur.rot.y;
    dst->cur.rot.z = src->cur.rot.z;
    dst->cur.rot.w = src->cur.rot.w;
    dst->cur.scale.x = src->cur.scale.x;
    dst->cur.scale.y = src->cur.scale.y;
    dst->cur.scale.z = src->cur.scale.z;
    dst->cur.scale.w = src->cur.scale.w;
    dst->cur.flags = src->cur.flags;
    dst->matrix = src->matrix;
}

extern "C" {

extern UnkStage *D_004869B0;
extern u8 D_00493670;
extern u8 D_0050323B;

s32 func_002DE5B0(s32 arg0, s32 arg1);
void func_00377CB0(UnkActor *actor, UnkMotionArgs *args, u16 time, u16 mode);
void func_00339770(UnkStageEntry *entry, UnkMotionArgs *args);
void func_002B03F0(UnkActor *actor, f32 *pos, u16 time, u32 mode);
void func_002B0600(UnkActor *actor, f32 *pos, u16 time, u32 mode);
void func_002B0870(void *pose, f32 *rot, u16 time, u32 mode);
s32 func_00377CD0(UnkActor *actor, u8 index);
void func_00377C00(UnkActor *actor, s32 alpha, s32 b, s32 c);
f32 *func_00377B90(UnkActor *actor);
f32 *func_002B0730(void *pose);

s32 func_0032E090(s32 owner, s32 start);
s32 func_0032E310(s32 code, s32 start);
bool func_0032E3D0(UnkActor *actor);
void func_00339460(UnkStageEntry *entry, s32 anim);
void func_0032B020(UnkActor *actor, u8 arg1);
void func_0032DFD0(void);
void func_0032E6B0(u8 code);
void func_0032E6C0(u8 code);
void func_002C53C0(s32 handle, u8 arg1, f32 value);
s32 func_002CF4B0(UnkActor *actor);
void func_0032E430(UnkActor *actor);
s32 func_0032F4B0(s32 anim, u8 arg1, f32 frame);
void func_0032DE10(UnkActor *actor, s32 a, s32 b, s32 c);
void func_00339030(UnkStageEntry *entry, u8 part);
void func_003391A0(UnkStageEntry *entry, u8 part);
s32 func_0032E000(s32 index, u8 from, u8 to);
f32 func_0032DAA0(u8 slot);
void func_0032DFF0(u8 cell, f32 *pos);
void func_0032D640(u8 cell, f32 *pos, f32 angle);
s32 func_002CF6A0(void); s32 func_002CF810(void); s32 func_002CF820(void); s32 func_002CF970(void);
s32 func_002CFAC0(void); s32 func_002CFB30(void); s32 func_002CFC40(void); s32 func_002CFC50(void);
s32 func_002CFE70(void); s32 func_002CFFE0(void); s32 func_002D0250(void); s32 func_002D02D0(void);
s32 func_002D02F0(void); s32 func_002D03D0(void); s32 func_002D03E0(void); s32 func_002D0520(void);
s32 func_002D0710(void); s32 func_002D0720(void); s32 func_002D09A0(void); s32 func_002D0A70(void);
s32 func_002D0BE0(void); s32 func_002D0BF0(void); s32 func_002D0D00(void); s32 func_002D0DA0(void);
s32 func_002D0DC0(void); s32 func_002D0DD0(void); s32 func_002D0F70(void); s32 func_002D0F90(void);
s32 func_002D1110(void); s32 func_002D1130(void); s32 func_002D1200(void); s32 func_002D12F0(void);
s32 func_002D1300(void); s32 func_002D1430(void); s32 func_002D14A0(void); s32 func_002D14C0(void);
s32 func_002D14E0(void); s32 func_002D14F0(void); s32 func_002D1510(void); s32 func_002D1530(void);
s32 func_002D1600(void); s32 func_002D1620(void); s32 func_002D1710(void); s32 func_002D1760(void);
s32 func_002D1770(void); s32 func_002D17F0(void); s32 func_002D1800(void); s32 func_002D18D0(void);
s32 func_002D18E0(void); s32 func_002D18F0(void); s32 func_002D1960(void); s32 func_002D1A50(void);
s32 func_002D1A60(void); s32 func_002D1B50(void); s32 func_002D1C00(void); s32 func_002D1C10(void);
s32 func_002D1C20(void); s32 func_002D1C30(void); s32 func_002D1C40(void); s32 func_002D1C60(void);
s32 func_002D1CF0(void); s32 func_002D1E80(void); s32 func_002D1E90(void); s32 func_002D2170(void);

}

#ifdef NON_MATCHING
/* Starts a motion (op[1..4]: four bytes passed by address, op[5..6] the time, op[7..8] a mode)
 * on each actor op[0] names. */
s32 func_002CF6A0(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 code = op[0];
    UnkMotionArgs args;
    s32 time;
    u16 mode;
    s32 i;

    time = op[5] | (op[6] << 8);
    args.a = op[1];
    args.b = op[2];
    args.c = op[3];
    args.d = op[4];
    mode = op[7] | (op[8] << 8);
    for (i = code == 0xFF ? 0 : func_0032E310(code, 0); i >= 0;) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            func_00377CB0(actor, &args, time, mode);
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
    D_0048FD9C += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002CF6A0);
#endif

s32 func_002CF810(void) {
    return 0x80;
}

#ifdef NON_MATCHING
/* Passes four bytes (op[1..4]) to the stage entry of each actor op[0] names. */
s32 func_002CF820(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 code = op[0];
    UnkMotionArgs args;
    s32 i;

    args.a = op[1];
    args.b = op[2];
    args.c = op[3];
    args.d = op[4];
    for (i = code == 0xFF ? 0 : func_0032E310(code, 0); i >= 0;) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            func_00339770(D_004869B0->entries[actor->entry], &args);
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
    D_0048FD9C += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002CF820);
#endif

#ifdef NON_MATCHING
/* Moves actor op[1] to the position op[2..7] (signed; tenths when op[0] is set) over the time
 * op[8..9] with the mode op[10..13]. */
s32 func_002CF970(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)];
    f32 pos[4];
    f32 x = (s16)((op[3] << 8) | op[2]);
    f32 y = (s16)((op[5] << 8) | op[4]);
    f32 z = (s16)((op[7] << 8) | op[6]);

    if (op[0] != 0) {
        z *= 0.1f;
        x *= 0.1f;
        y *= 0.1f;
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
    func_002B03F0(actor, pos, (u16)((op[9] << 8) | op[8]),
                  op[10] | (op[11] << 8) | (op[12] << 16) | (op[13] << 24));
    D_0048FD9C += 14;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002CF970);
#endif

/* Waits until actor op[0]'s motion is done. */
s32 func_002CFAC0(void) {
    if (func_0032E3D0(&D_004FEA30[func_0032E310(D_0048FD40[D_0048FD9C], 0)])) {
        D_0048FD9C += 1;
        return 1;
    }
    return 0x80;
}

/* Copies actor op[1]'s transform and matrix to actor op[0]. */
s32 func_002CFB30(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 first = op[0];
    s32 code = op[1];
    s32 a = func_0032E310(first, 0);
    s32 b = func_0032E310(code, 0);
    UnkActor *dst = &D_004FEA30[a];
    UnkActor *src = &D_004FEA30[b];

    UnkActor_copyPose(dst, src);
    D_0048FD9C += 2;
    return 1;
}

s32 func_002CFC40(void) {
    return 1;
}

#ifdef NON_MATCHING
/* As func_002CF970 through func_002B0600 on each actor op[1] names. */
s32 func_002CFC50(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 code = op[1];
    u32 mode = op[10] | (op[11] << 8) | (op[12] << 16) | (op[13] << 24);
    u16 time = (op[9] << 8) | op[8];
    f32 pos[4];
    s32 i;

    pos[0] = (s16)((op[3] << 8) | op[2]);
    pos[1] = (s16)((op[5] << 8) | op[4]);
    pos[2] = (s16)((op[7] << 8) | op[6]);
    if (op[0] != 0) {
        pos[0] *= 0.1f;
        pos[1] *= 0.1f;
        pos[2] *= 0.1f;
        pos[3] *= 0.1f;
    }
    pos[3] = 1.0f;
    for (i = code == 0xFF ? 0 : func_0032E310(code, 0); i >= 0;) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            func_002B0600(actor, pos, time, mode);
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
    D_0048FD9C += 14;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002CFC50);
#endif

#ifdef NON_MATCHING
/* Counts the live actors of owners 0, 1 and 2 and jumps (absolute offset op[2..3], plus 4)
 * when owner op[0] has at most op[1]. */
s32 func_002CFE70(void) {
    UnkActor *actor = D_004FEA30;
    s32 n0 = 0;
    s32 n1 = 0;
    s32 n2 = 0;
    s32 jump = 0;
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 i;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            switch (actor->info->owner) {
            case 0:
                n0++;
                break;
            case 1:
                n1++;
                break;
            case 2:
                n2++;
                break;
            }
        }
    }
    switch (op[0]) {
    case 0:
        if (op[1] >= n0) {
            jump = 1;
        }
        break;
    case 1:
        if (op[1] >= n1) {
            jump = 1;
        }
        break;
    case 2:
        if (op[1] >= n2) {
            jump = 1;
        }
        break;
    }
    if (jump) {
        D_0048FD9C = (s16)((op[3] << 8) | op[2]);
        D_0048FD9C += 4;
        return 1;
    }
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002CFE70);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002CFFE0);

s32 func_002D0250(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];

    func_0032B020(&D_004FEA30[func_0032E310(op[0], 0)], op[1]);
    D_0048FD9C += 2;
    return 1;
}

s32 func_002D02D0(void) {
    func_0032DFD0();
    return 1;
}

#ifdef NON_MATCHING
/* A table of 3-byte entries (an actor index, a 16-bit offset) ended by 0xFF 0xFF: jumps to the
 * entry of the current actor D_0050323B. */
s32 func_002D02F0(void) {
    s32 n = 0;
    s32 off = 0;
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 i;

    while (op[off] != 0xFF || op[off + 1] != 0xFF) {
        off += 3;
        n++;
    }
    for (i = 0; i < n; i++, op += 3) {
        if (D_0050323B == *op) {
            return func_002DE5B0(0, (s16)(i * 3 + 3));
        }
    }
    D_0048FD9C += n * 3 + 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D02F0);
#endif

s32 func_002D03D0(void) {
    return 0x80;
}

#ifdef NON_MATCHING
/* Sets the animation op[1] (below 11) on the model of each actor op[0] names. */
s32 func_002D03E0(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 code = op[0];
    u8 anim = op[1];
    s32 i;

    for (i = code == 0xFF ? 0 : func_0032E310(code, 0); i >= 0;) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000) && anim < 11) {
            func_00339460(D_004869B0->entries[actor->entry], anim);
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
    D_0048FD9C += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D03E0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D0520);

s32 func_002D0710(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D0720);

#ifdef NON_MATCHING
/* Copies actor op[1]'s state (0x134-0x16F) and card data (0x24 bytes) to actor op[0]. */
s32 func_002D09A0(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *dst = &D_004FEA30[(u8)func_0032E310(op[0], 0)];
    UnkActor *src = &D_004FEA30[(u8)func_0032E310(op[1], 0)];

    memcpy(&dst->pad134, &src->pad134, 0x3C);
    memcpy(dst->info, src->info, 0x24);
    D_0048FD9C += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D09A0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D0A70);

s32 func_002D0BE0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D0BF0);

#ifdef NON_MATCHING
/* Three 2-byte jump offsets after the actor byte op[0]: takes the one actor op[0]'s 0x1F6
 * picks (0-2; the first when op[0] is 0). */
s32 func_002D0D00(void) {
    s32 n = 0;
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[op[0]];

    if (op[0] != 0) {
        u8 pick = actor->unk1F6;

        if (pick != 0) {
            if (pick == 1) {
                n = 1;
            } else if (pick == 2) {
                n = 2;
            }
        }
    }
    n *= 2;
    D_0048FD9C = n + (s16)((op[n + 2] << 8) | op[n + 1]) + 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D0D00);
#endif

s32 func_002D0DA0(void) {
    D_0048FD9C += 4;
    return 1;
}

s32 func_002D0DC0(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Moves actor op[2]'s stage entry to the position op[2..7] (op[1] set) or to the origin. */
s32 func_002D0DD0(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[func_0032E310(op[2], 0)];
    f32 pos[4];

    if (op[1] != 0) {
        if (actor->flags & 1) {
            pos[0] = (s16)((op[3] << 8) | op[2]);
            pos[1] = (s16)((op[5] << 8) | op[4]);
            pos[2] = (s16)((op[7] << 8) | op[6]);
            pos[3] = 1.0f;
            func_002B0870(D_004869B0->entries[actor->entry], pos, 0, 0);
        }
        D_0048FD9C += 8;
    } else {
        if (actor->flags & 1) {
            pos[0] = 0.0f;
            pos[1] = 0.0f;
            pos[2] = 0.0f;
            pos[3] = 1.0f;
            func_002B0870(D_004869B0->entries[actor->entry], pos, 0, 0);
        }
        D_0048FD9C += 2;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D0DD0);
#endif

s32 func_002D0F70(void) {
    D_0048FD9C += 9;
    return 1;
}

#ifdef NON_MATCHING
/* Scales actor op[0]'s func_00377B90 vector by op[1..2] and moves it there over the time
 * op[3..4] with the mode op[5..8]; the offset advances by 4 only (the opcode reads 9 bytes). */
s32 func_002D0F90(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[func_0032E310(op[0], 0)];
    f32 scale = (u16)((op[2] << 8) | op[1]);
    u16 time = (op[4] << 8) | op[3];
    u32 mode = op[5] | (op[6] << 8) | (op[7] << 16) | (op[8] << 24);
    f32 v[4];
    f32 *src = func_00377B90(actor);

    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = src[3];
    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
    v[3] *= scale;
    func_002B0600(actor, v, time, mode);
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D0F90);
#endif

s32 func_002D1110(void) {
    D_0048FD9C += 3;
    return 1;
}

#ifdef NON_MATCHING
/* Turns actor D_0048FD40[4] (op[1] of the operands at offset 2) towards its cell's facing:
 * both branches of op[0] do the same. */
s32 func_002D1130(void) {
    UnkActor *actor = &D_004FEA30[D_0048FD40[4]];
    f32 pos[3];
    u8 *op;
    f32 angle;

    pos[0] = actor->cur.pos.x;
    pos[1] = actor->cur.pos.y;
    pos[2] = actor->cur.pos.z;
    op = D_0048FD40 + 2;
    angle = func_0032DAA0(D_0048FD40[4]);
    if (op[0] == 0) {
        func_0032DFF0(op[1], pos);
        func_0032D640(op[1], pos, angle);
    } else {
        func_0032DFF0(op[1], pos);
        func_0032D640(op[1], pos, angle);
    }
    D_0048FD9C += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D1130);
#endif

/* Saves func_00377CD0 of actor op[0] (op[1] set), or jumps by comparing it with the saved one
 * (op[2..3] if different, op[4..5] if the same; absolute offsets plus 4 or 6). */
s32 func_002D1200(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    u8 index = op[0];
    UnkActor *actor = &D_004FEA30[index];

    if (op[1] != 0) {
        D_00493670 = func_00377CD0(actor, index);
        D_0048FD9C += 2;
        return 1;
    }
    u8 now = func_00377CD0(actor, index);

    if (D_00493670 != now) {
        D_0048FD9C = (s16)((op[3] << 8) | op[2]) + 4;
    } else {
        D_0048FD9C = (s16)((op[5] << 8) | op[4]) + 6;
    }
    return 1;
}

s32 func_002D12F0(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Turns actor op[0] to the heading op[1..2] (degrees) over the time op[3..4] with the mode
 * op[5..8], keeping the other two angles of func_002B0730. */
s32 func_002D1300(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[op[0]];
    u16 time = (op[4] << 8) | op[3];
    u32 mode = op[5] | (op[6] << 8) | (op[7] << 16) | (op[8] << 24);
    f32 *rot = func_002B0730(actor);
    f32 v[4];

    v[0] = rot[0];
    v[1] = 3.141592f * (s16)((op[2] << 8) | op[1]) / 180.0f;
    v[2] = rot[2];
    v[3] = 1.0f;
    func_002B0870(actor, v, time, mode);
    D_0048FD9C += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D1300);
#endif

s32 func_002D1430(void) {
    u8 code = D_0048FD40[D_0048FD9C];

    if (code == 0xFF) {
        func_0032E6C0(code);
    } else {
        func_0032E6B0(code);
    }
    D_0048FD9C += 1;
    return 1;
}

s32 func_002D14A0(void) {
    D_0048FD9C += 3;
    return 1;
}

s32 func_002D14C0(void) {
    D_0048FD9C += 2;
    return 1;
}

s32 func_002D14E0(void) {
    return 0x80;
}

s32 func_002D14F0(void) {
    D_0048FD9C += 2;
    return 1;
}

s32 func_002D1510(void) {
    D_0048FD9C += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Jumps (absolute offset op[3..4], plus 3) when the owner of actor op[1] is op[2] (op[0] != 0)
 * or is not (op[0] == 0). */
s32 func_002D1530(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[(u8)func_0032E310(op[1], 0)];
    s32 owner = actor->info->owner;
    u8 jump = 0;

    if (op[2] == owner) {
        if (op[0] != 0) {
            jump = 1;
        }
    } else if (op[0] == 0) {
        jump = 1;
    }
    if (jump) {
        D_0048FD9C = (s16)((op[4] << 8) | op[3]);
    }
    D_0048FD9C += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D1530);
#endif

s32 func_002D1600(void) {
    D_0048FD9C += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Fades actor op[0] (0xFF: the current one, D_0050323B) to op[1..2] percent. */
s32 func_002D1620(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor;

    if (op[0] != 0xFF) {
        actor = &D_004FEA30[op[0]];
    } else {
        actor = &D_004FEA30[D_0050323B];
    }
    if (actor->flags & 1) {
        func_00377C00(actor, (s16)((op[2] << 8) | op[1]) * 255 / 100, 0, 0);
    }
    D_0048FD9C += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D1620);
#endif

s32 func_002D1710(void) {
    func_0032E310(D_0048FD40[D_0048FD9C], 0);
    D_0048FD9C += 1;
    return 1;
}

s32 func_002D1760(void) {
    return 1;
}

/* Sets or clears flag 0x200 of actor op[1]. */
s32 func_002D1770(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[op[1]];

    if (op[0] != 0) {
        actor->flags |= 0x200;
    } else {
        actor->flags &= ~0x200;
    }
    D_0048FD9C += 2;
    return 1;
}

s32 func_002D17F0(void) {
    return 0x80;
}

#ifdef NON_MATCHING
s32 func_002D1800(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[func_0032E310(op[0], 0)];

    if (actor->entry != 0xFFFF) {
        func_002C53C0(func_002CF4B0(actor), op[2], (s16)((op[2] << 8) | op[1]) / 100.0f);
    }
    D_0048FD9C += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D1800);
#endif

s32 func_002D18D0(void) {
    return 1;
}

s32 func_002D18E0(void) {
    return 1;
}

s32 func_002D18F0(void) {
    func_0032E430(&D_004FEA30[func_0032E310(D_0048FD40[D_0048FD9C], 0)]);
    D_0048FD9C += 1;
    return 1;
}

/* Jumps (absolute offset op[2..3], plus 4) when actor op[0]'s motion is done (op[0] != 0) or
 * still running (op[0] == 0). */
s32 func_002D1960(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];

    if (func_0032E3D0(&D_004FEA30[func_0032E310(op[0], 0)])) {
        if (op[0] != 0) {
            D_0048FD9C = (s16)((op[3] << 8) | op[2]) + 4;
        } else {
            D_0048FD9C += 4;
        }
    } else if (op[0] != 0) {
        D_0048FD9C += 4;
    } else {
        D_0048FD9C = (s16)((op[3] << 8) | op[2]) + 4;
    }
    return 1;
}

s32 func_002D1A50(void) {
    return 1;
}

/* Jumps (absolute offset op[3..4], plus 5) when the animation of actor op[0]'s model has
 * passed frame op[1..2]. */
s32 func_002D1A60(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    f32 frame = (u16)((op[2] << 8) | op[1]);
    u8 index = op[0];
    UnkActor *actor = &D_004FEA30[index];

    if (func_0032F4B0(D_004869B0->entries[actor->entry]->unkCC, index, frame)) {
        D_0048FD9C = (s16)((op[4] << 8) | op[3]) + 5;
    } else {
        D_0048FD9C += 5;
    }
    return 1;
}

#ifdef NON_MATCHING
/* Jumps (absolute offset op[2..3], plus 4) when actor op[0]'s card id is op[1]. */
s32 func_002D1B50(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    UnkActor *actor = &D_004FEA30[(u8)func_0032E310(op[0], 0)];

    if (op[1] == actor->info->id) {
        D_0048FD9C = (s16)((op[3] << 8) | op[2]);
    }
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D1B50);
#endif

s32 func_002D1C00(void) {
    return 1;
}

s32 func_002D1C10(void) {
    return 1;
}

s32 func_002D1C20(void) {
    return 1;
}

s32 func_002D1C30(void) {
    return 1;
}

s32 func_002D1C40(void) {
    D_0048FD9C += 0x15;
    return 1;
}

s32 func_002D1C60(void) {
    UnkActor *actor = &D_004FEA30[D_0048FD40[D_0048FD9C]];

    if (!(actor->flags & 1)) {
        D_0048FD9C += 1;
        return 1;
    }
    func_0032DE10(actor, 0, 0, 1);
    D_0048FD9C += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Shows (op[2] != 0) or hides part op[1] of the models of the actors op[0] names. */
s32 func_002D1CF0(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    s32 code = op[0];
    u8 part = op[1];
    u8 show = op[2] ? 1 : 0;
    s32 i;

    for (i = code == 0xFF ? 0 : func_0032E310(code, 0); i >= 0;) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000) && actor != NULL && (actor->flags & 1)) {
            if (show) {
                func_00339030(D_004869B0->entries[actor->entry], part);
            } else {
                func_003391A0(D_004869B0->entries[actor->entry], part);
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
    D_0048FD9C += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D1CF0);
#endif

s32 func_002D1E80(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D1E90);

#ifdef NON_MATCHING
/* Sets the owner of the actors op[1] names: 0 none, 1 op[2]; 2 and up reassign owner op[1] to
 * op[2] through func_0032E000 on every actor (3 and up: where func_0032E000(i, op[2], op[1])
 * does not give op[2]). */
s32 func_002D2170(void) {
    u8 *op = &D_0048FD40[D_0048FD9C];
    u8 mode = op[0];
    u8 owner = op[2];
    s32 code = op[1];
    s32 i;

    if (mode < 2) {
        for (i = code == 0xFF ? 0 : func_0032E310(code, 0); i >= 0;) {
            UnkActor *actor = &D_004FEA30[i];

            if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
                switch (mode) {
                case 0:
                    actor->owner = 0xFFFF;
                    break;
                case 1:
                    actor->owner = owner;
                    break;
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
    } else {
        for (i = 0; i < 32; i++) {
            if (mode < 3 || owner != func_0032E000(i, owner, code)) {
                func_0032E000(i, code, owner);
            }
        }
    }
    D_0048FD9C += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", func_002D2170);
#endif
