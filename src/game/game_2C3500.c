#include "common.h"
#include <string.h>
#include "game/script.h"
#include "game/stage.h"
#include "game/actor.h"
#include <math.h>
extern "C" u16 D_00486652;
extern "C" s32 func_002AC000(UnkStage *stage, s32 id, s32 start);
extern "C" void func_00338EA0(UnkStageEntry *entry, s32 arg1);
extern "C" u16 func_002AF9B0(u16 id);
extern "C" {
s32 func_002AE340(UnkStage *stage, s32 slot);
s32 func_002C7A50(void);
void func_00339030(UnkStageEntry *entry, u8 part);
void func_003391A0(UnkStageEntry *entry, u8 part);
s32 func_0032F510(UnkEntryTrack *track);
}

/* The member at 0x120 of a stage entry (game_35A5E0): flags and a linked object. */
typedef struct UnkLink2C {
    /* 0x0 */ s32 flags;
    /* 0x4 */ char pad4[4];
    /* 0x8 */ UnkStageEntry *target; /* the next entry (the member at 0x128) */
} UnkLink2C;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Handlers of func_002C7CA0, one per state. */
extern s32 (*jtbl_00415500[])(void);

extern u16 D_004FE966;

void func_002AC200(void *obj, const char *name);
void func_0032A620(UnkActor *actor);
s32 func_002C7AA0(void);
s32 func_002C7AF0(void);
s32 func_002C7C50(void);
s32 func_002C7CA0(void);

}

extern "C" s32 func_002C3500(void) {
    return 1;
}

extern "C" s32 func_002C3510(void) {
    D_0048FD40.pos += 0x13;
    return 1;
}

/* The board (D_005033A0) as this opcode sees it; game_35A5E0 has the full object. */
/* A board cell (UnkBoardCell in game/board.h); flags at 0x02. */
typedef struct UnkCell2C {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad04[0xC];
} UnkCell2C;

typedef struct UnkBoard2C {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ u8 *sizes[8]; /* width and height first */
    /* 0x24 */ s32 size;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ UnkCell2C *cells; /* sizes[size][0] wide */
    /* 0x34 */ char pad34[0xC];
    /* 0x40 */ s32 unk40;
} UnkBoard2C;

extern "C" {
extern UnkBoard2C *D_005033A0;
/* The board cell the script works on (x, y). */
extern u16 D_004FE920;
extern u16 D_004FE922;
/* The object func_002AB7A0 creates (0x218 bytes, __ct__11UnkLightSetFv): starts with a light per
 * value of the board's unk40. */
extern void **D_004869B8;
void func_003257C0(void *light, f32 x, f32 y, f32 z);
}

/* Script opcode: points the board's light along the operand's three s16 (x, y, z), normalised. */
extern "C" s32 func_002C3530(void) {
    void *light = D_004869B8[D_005033A0->unk40];
    u8 *p = D_0048FD40.code + D_0048FD40.pos;
    f32 x = (s16)(p[1] << 8 | p[0]);
    f32 y = (s16)(p[3] << 8 | p[2]);
    f32 z = (s16)(p[5] << 8 | p[4]);
    f32 inv = 1.0 / sqrt(x * x + y * y + z * z);
    f32 nz = z * inv;
    f32 ny = y * inv;
    f32 nx = x * inv;
    if (light) {
        func_003257C0(light, nx, ny, nz);
    }
    D_0048FD40.pos += 6;
    return 1;
}

extern "C" s32 func_002C3660(void) {
    D_0048FD40.pos += 0x17;
    return 1;
}

extern "C" s32 func_002C3680(void) {
    return 1;
}

extern "C" s32 func_002C3690(void) {
    return 1;
}

extern "C" s32 func_002C36A0(void) {
    return 1;
}

extern "C" s32 func_002C36B0(void) {
    return 1;
}

extern "C" s32 func_002C36C0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C36D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3740);

/* difference 19: the game keeps the branch-likely slot's original and a nop before the join */
#ifdef NON_MATCHING
/* Script opcode: for every stage entry with the id func_002AF9B0(op[0..1]), func_00338EA0(entry,
 * 0) when flag 0x1000000 is set, otherwise func_002AE340 on its slot. */
extern "C" s32 func_002C3C80(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 id = func_002AF9B0(op[0] | (op[1] << 8));
    s32 slot = func_002AC000(D_004869B0, id, 0);

    while (slot >= 0) {
        UnkStageEntry *entry = D_004869B0->entries[slot];
        if (entry->flags & 0x1000000) {
            func_00338EA0(entry, 0);
        } else {
            func_002AE340(D_004869B0, slot);
        }
        slot = func_002AC000(D_004869B0, id, slot + 1);
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3C80);
#endif

/* Script opcode: func_00338EA0(entry, the signed third operand) on every stage entry with the
 * id func_002AF9B0 maps the first (16-bit) operand to. */
extern "C" s32 func_002C3D80(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 raw = op[0] | op[1] << 8;
    s32 arg = (s8)op[2];
    u16 id = func_002AF9B0(raw);
    s32 i;

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        func_00338EA0(D_004869B0->entries[i], arg);
    }
    D_0048FD40.pos += 3;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3E60);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4210);

extern "C" s32 func_002C4400(UnkLink2C *link) {
    return link->flags;
}

extern "C" UnkStageEntry *func_002C4410(UnkLink2C *link) {
    return link->target;
}

/* only a second nop before the inner loop's head is left (row in docs/hard-functions.md) */
/* Script opcode: waits (0x80) while any stage entry with the id func_002AF9B0(op[0..1]), or any
 * entry chained after one, has a track still running (func_0032F510 0). */
extern "C" s32 func_002C4420(void) {
    s32 slot;
    UnkStageEntry *entry;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 id = func_002AF9B0(op[0] | (op[1] << 8));

    for (slot = func_002AC000(D_004869B0, id, 0); slot >= 0; slot = func_002AC000(D_004869B0, id, slot + 1)) {
        entry = D_004869B0->entries[slot];
        do {
            if (!func_0032F510(entry->track)) {
                return 0x80;
            }
            entry = entry->next;
        } while (entry != NULL);
    }
    D_0048FD40.pos += 2;
    return 1;
}

/* the loop is solved (entryAt); left: the lone nop before the increment (difference 33/4) */
/* Script opcode: renames stage entries: with op[0] > 0 an entry with id op[3..4] gets the id
 * func_002AF9B0(op[1..2]); any other entry with that id gets op[3..4]. */
extern "C" s32 func_002C4510(void) {
    s32 i;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 mode = op[0];
    u16 to = op[3] | (op[4] << 8);
    u16 from = func_002AF9B0(op[1] | (op[2] << 8));

    for (i = 0; i < 0x100; i++) {
        UnkStageEntry *entry = D_004869B0->entryAt(i);
        if (entry != NULL) {
            if (mode > 0 && to == entry->id) {
                entry->id = from;
            } else if (from == entry->id) {
                entry->id = to;
            }
        }
    }
    D_0048FD40.pos += 5;
    return 1;
}

extern "C" void func_00339460(UnkStageEntry *entry, s32 arg1);

/* Script opcode: func_00339460(entry, the third operand) on every stage entry with the id
 * func_002AF9B0 maps the first (16-bit) operand to, when the third operand is below 11. */
extern "C" s32 func_002C4600(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 raw = op[0] | op[1] << 8;
    u8 arg = op[2];
    u16 id = func_002AF9B0(raw);
    s32 i;

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        if (arg < 11) {
            func_00339460(D_004869B0->entries[i], arg);
        }
    }
    D_0048FD40.pos += 3;
    return 1;
}

#ifdef NON_MATCHING
/* difference 19: the game keeps a nop in the if's branch slot and one before the join */
/* Script opcode: shows (op[3] != 0) or hides part op[2] of every stage entry with the id
 * func_002AF9B0(op[0..1]). */
extern "C" s32 func_002C46E0(void) {
    s32 slot;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 raw = op[0] | op[1] << 8;
    u8 part = op[2];
    u8 show = op[3] ? 1 : 0;
    u16 id = func_002AF9B0(raw);

    for (slot = func_002AC000(D_004869B0, id, 0); slot >= 0; slot = func_002AC000(D_004869B0, id, slot + 1)) {
        if (show) {
            func_00339030(D_004869B0->entries[slot], part);
        } else {
            func_003391A0(D_004869B0->entries[slot], part);
        }
    }
    D_0048FD40.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C46E0);
#endif

extern "C" void func_002B03F0(UnkPose *pose, UnkActorVec4 *target, s32 time, s32 flags);
/* Script opcode: func_002B03F0 (a move of the pose) towards (op[2..3], op[4..5], op[6..7], 1) over
 * op[8..9] with op[10..11], on every stage entry with the id func_002AF9B0(op[0..1]). */
extern "C" s32 func_002C4800(void) {
    s32 i;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 raw = op[0] | op[1] << 8;
    f32 x = (s16)(u16)(op[2] | (op[3] << 8));
    f32 y = (s16)(u16)(op[4] | (op[5] << 8));
    f32 z = (s16)(u16)(op[6] | (op[7] << 8));
    s32 time = (u16)(op[8] | op[9] << 8);
    s32 flags = (u16)(op[10] | op[11] << 8);
    u16 id = func_002AF9B0(raw);

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[i];
        UnkActorVec4 target;
        target.x = x;
        target.y = y;
        target.z = z;
        target.w = 1.0f;
        func_002B03F0(&entry->pose, &target, time, flags);
    }
    D_0048FD40.pos += 12;
    return 1;
}

extern "C" void func_002AFF50(UnkPose *pose, UnkActorVec4 *target, s32 time, s32 flags);
/* Script opcode: func_002AFF50 on the pose towards (op[2..3], op[4..5], op[6..7]) / 256 (w 1) over
 * op[8..9] with op[10..11], on every stage entry with the id func_002AF9B0(op[0..1]). */
extern "C" s32 func_002C49A0(void) {
    s32 i;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 raw = op[0] | op[1] << 8;
    f32 x = (s16)(u16)(op[2] | (op[3] << 8)) / 256.0f;
    f32 y = (s16)(u16)(op[4] | (op[5] << 8)) / 256.0f;
    f32 z = (s16)(u16)(op[6] | (op[7] << 8)) / 256.0f;
    s32 time = (u16)(op[8] | op[9] << 8);
    s32 flags = (u16)(op[10] | op[11] << 8);
    u16 id = func_002AF9B0(raw);

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[i];
        UnkActorVec4 target;
        target.x = x;
        target.y = y;
        target.z = z;
        target.w = 1.0f;
        func_002AFF50(&entry->pose, &target, time, flags);
    }
    D_0048FD40.pos += 12;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4B70);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4FC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C50E0);

/* The track at a stage entry's 0xCC as these opcodes see it (UnkTrack in game/track.h:
 * vtable at 0xA4, setSpeed in slot 0x18, pause 0x28, resume 0x2C). */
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
    virtual void pause();
    virtual void resume();
};
extern "C" void func_002C53C0(UnkStageEntry *entry, f32 speed);
/* Script opcode: sets the speed (op[2..3] / 256) of every stage entry with the id
 * func_002AF9B0(op[0..1]), and of the entry linked after one when its link flags have bit 1. */
extern "C" s32 func_002C5230(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 raw = op[0] | op[1] << 8;
    f32 speed = (u16)(op[2] | op[3] << 8) / 256.0f;
    u16 id = func_002AF9B0(raw);
    s32 i;

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[i];
        if (func_002C4410((UnkLink2C *)entry->unk120) != NULL &&
            (func_002C4400((UnkLink2C *)func_002C4410((UnkLink2C *)entry->unk120)->unk120) & 2)) {
            func_002C53C0(func_002C4410((UnkLink2C *)entry->unk120), speed);
        }
        entry->track->setSpeed(speed);
    }
    D_0048FD40.pos += 4;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C53C0);

extern "C" {
void func_00338610(UnkStageEntry *entry, u32 mask, s32 arg2);
void func_002C5730(UnkStageEntry *entry, u32 mode);
void func_002C58A0(UnkStageEntry *entry);
}
#ifdef NON_MATCHING
/* Script opcode: on every stage entry with the id func_002AF9B0(op[0..1]): resumes its track
 * and the linked entries' (func_002C58A0), sets the track mode op[2] & 0xF (func_002C5730 on the
 * linked ones), then func_00338610 with the flags op[2] >> 4 picks (0: 0x60000 off, 1: 0x20000,
 * 2: 0x40000). */
extern "C" s32 func_002C5530(void) {
    s32 i;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 raw = op[0] | op[1] << 8;
    u8 kind = (op[2] & 0xF0) >> 4;
    u8 mode = op[2] & 0xF;
    u16 id = func_002AF9B0(raw);

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[i];
        if (func_002C4410((UnkLink2C *)entry->unk120) != NULL &&
            (func_002C4400((UnkLink2C *)func_002C4410((UnkLink2C *)entry->unk120)->unk120) & 2)) {
            func_002C58A0(func_002C4410((UnkLink2C *)entry->unk120));
        }
        entry->track->resume();
        if (func_002C4410((UnkLink2C *)entry->unk120) != NULL &&
            (func_002C4400((UnkLink2C *)func_002C4410((UnkLink2C *)entry->unk120)->unk120) & 2)) {
            func_002C5730(func_002C4410((UnkLink2C *)entry->unk120), mode);
        }
        entry->track->setMode(mode);
        switch (kind) {
        case 0:
            func_00338610(entry, 0x60000, 0);
            break;
        case 1:
            func_00338610(entry, 0x20000, 1);
            break;
        case 2:
            func_00338610(entry, 0x40000, 1);
            break;
        }
    }
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5530);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5730);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C58A0);

extern "C" void func_002C58A0(UnkStageEntry *entry);
extern "C" void func_002C5BD0(UnkStageEntry *entry);
/* Script opcode: resumes (op[2] != 0) or pauses the track of every stage entry with the id
 * func_002AF9B0(op[0..1]), and the entries linked after it (func_002C58A0, func_002C5BD0). */
extern "C" s32 func_002C5A30(void) {
    s32 i;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 raw = op[0] | op[1] << 8;
    u8 on = op[2] ? 1 : 0;
    u16 id = func_002AF9B0(raw);

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[i];
        if (on) {
            if (func_002C4410((UnkLink2C *)entry->unk120) != NULL &&
                (func_002C4400((UnkLink2C *)func_002C4410((UnkLink2C *)entry->unk120)->unk120) & 2)) {
                func_002C58A0(func_002C4410((UnkLink2C *)entry->unk120));
            }
            entry->track->resume();
        } else {
            if (func_002C4410((UnkLink2C *)entry->unk120) != NULL &&
                (func_002C4400((UnkLink2C *)func_002C4410((UnkLink2C *)entry->unk120)->unk120) & 2)) {
                func_002C5BD0(func_002C4410((UnkLink2C *)entry->unk120));
            }
            entry->track->pause();
        }
    }
    D_0048FD40.pos += 3;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5BD0);

extern "C" s32 func_002C5D60(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5D70);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6120);

extern "C" s32 func_002AEBA0(UnkStageEntry *entry, s32 packed);

/* Four signed bytes packed low byte first, as func_002AEBA0 reads them. */
static inline s32 func_002C6460_pack(s8 x, s8 y, s8 z, s8 w) {
    return (u8)x | (u8)y << 8 | (u8)z << 16 | (u8)w << 24;
}

/* Script opcode: every stage entry with the id func_002AF9B0(op[0..1]) follows the camera
 * (func_002AEBA0) at the four signed bytes op[2..5]. */
extern "C" s32 func_002C6460(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 raw = op[0] | op[1] << 8;
    s32 x = (s8)op[2];
    s32 y = (s8)op[3];
    s32 z = (s8)op[4];
    s32 w = (s8)op[5];
    u16 id = func_002AF9B0(raw);
    s32 i;

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[i];
        entry->follow = (s32 (*)(UnkPose *, UnkStageEntry *))func_002AEBA0;
        entry->actor = func_002C6460_pack(x, y, z, w);
        entry->pose.t.flags |= 3;
    }
    D_0048FD40.pos += 6;
    return 1;
}

extern "C" s32 func_002AEF30(UnkStageEntry *entry);
extern "C" s32 func_002AEFE0(UnkStageEntry *entry);

/* Script opcode: every stage entry with the id func_002AF9B0(op[0..1]) gets the follow routine
 * op[2] picks (0: func_002AEF30, 1: func_002AEFE0) and no leader. */
extern "C" s32 func_002C65B0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 mode = op[2];
    s32 raw = op[0] | op[1] << 8;
    s32 id = func_002AF9B0(raw);
    s32 i;

    switch (mode) {
    case 0:
        for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
            UnkStageEntry *entry = D_004869B0->entries[i];
            entry->follow = (s32 (*)(UnkPose *, UnkStageEntry *))func_002AEF30;
            entry->actor = 0;
            entry->pose.t.flags |= 3;
        }
        break;
    case 1:
        for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
            UnkStageEntry *entry = D_004869B0->entries[i];
            entry->follow = (s32 (*)(UnkPose *, UnkStageEntry *))func_002AEFE0;
            entry->actor = 0;
            entry->pose.t.flags |= 3;
        }
        break;
    }
    D_0048FD40.pos += 3;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6720);

extern "C" {
extern void *D_00486520;
void func_00324890(void *a, s32 slot);
void func_00324DA0(void *a, s32 slot, s32 c);
void func_00324E50(void *a, s32 slot, s32 c);
void func_00324F70(void *a, s32 slot, f32 c);
}
#ifdef NON_MATCHING
/* Script opcode: on every stage entry slot with the id func_002AF9B0(op[1]), the D_00486520 call
 * op[0] picks (func_002DC920's set, by stage slot): 1 and 2 with op[2], 3 with op[2] as a float. */
extern "C" s32 func_002C6A70(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 id = func_002AF9B0(op[1]);
    s32 i;

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        switch (op[0]) {
        case 1:
            func_00324DA0(D_00486520, i, op[2]);
            break;
        case 0:
            func_00324890(D_00486520, i);
            break;
        case 2:
            func_00324E50(D_00486520, i, op[2]);
            break;
        case 3:
            func_00324F70(D_00486520, i, (u32)op[2]);
            break;
        }
    }
    switch (op[0]) {
    case 0:
        D_0048FD40.pos += 2;
        break;
    case 1:
    case 2:
    case 3:
        D_0048FD40.pos += 3;
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6A70);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6C30);

/* Script opcode: func_002C4420's wait, skipped when the second operand's bits are set in
 * D_00486652; the operands are 4 bytes. */
extern "C" s32 func_002C70E0(void) {
    s32 slot;
    UnkStageEntry *entry;
    s32 id;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 mask = op[2] | (op[3] << 8);

    id = func_002AF9B0(op[0] | (op[1] << 8));
    if (!(mask & D_00486652)) {
        for (slot = func_002AC000(D_004869B0, id, 0); slot >= 0; slot = func_002AC000(D_004869B0, id, slot + 1)) {
            entry = D_004869B0->entries[slot];
            do {
                if (!func_0032F510(entry->track)) {
                    return 0x80;
                }
                entry = entry->next;
            } while (entry != NULL);
        }
    }
    D_0048FD40.pos += 4;
    return 1;
}

extern "C" {
u32 func_003362F0(UnkStageEntry *entry);
s32 func_002ACDF0(UnkStage *stage, s32 slot, s32 owner, s32 arg3, s32 arg4, s32 arg5, u32 flags);
}
/* Script opcode: creates a stage entry for the owner (op[5] << 24 | op[2] << 16 | op[3..4]) in a
 * free slot (step 0, kept in regs[7]), then once it is ready gives it the id func_002AF9B0(op[0..1])
 * (step 1). Returns 0x80 while waiting. */
extern "C" s32 func_002C7200(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 id = op[1] << 8 | op[0];
    u8 kind;
    u16 lo = op[4] << 8 | op[3];
    kind = op[2];
    u8 hi = op[5];
    UnkStageEntry *entry;

    switch (D_0048FD40.step) {
    case 0:
        id = func_002AF9B0(id);
        D_0048FD40.regs[7].w = func_002ACDF0(D_004869B0, -1, (hi << 24 | kind << 16 | lo) & 0x7FFFFFFF, -2, 0, 0, 0);
        D_0048FD40.step++;
    case 1:
        entry = D_004869B0->entries[D_0048FD40.regs[7].w];
        if (func_003362F0(entry)) {
            entry->id = id;
            D_0048FD40.pos += 6;
            return 1;
        }
        break;
    }
    return 0x80;
}

/* Script opcode: func_002AFAA0(func_002AF930(), u16 operand). */
extern "C" u16 func_002AF930(void);
extern "C" void func_002AFAA0(u16 id, u16 slot);

extern "C" s32 func_002C7360(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_002AFAA0(func_002AF930(), (op[1] << 8) | op[0]);
    D_0048FD40.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
extern "C" s32 func_0032E310(s32 code, s32 start);
extern "C" s32 func_003170D0(void *list, void *meta, void *callback, s32 arg);
extern "C" s32 func_003186D0(void);
extern "C" s32 func_002AF070(UnkStageEntry *entry, s32 pair);
extern "C" s32 func_002AF0F0(UnkStageEntry *entry, s32 pair);
extern "C" s32 func_002AF190(UnkStageEntry *entry, s32 pair);

/* Script opcode: every stage entry with the id func_002AF9B0(op[0]) follows the actor
 * op[1] (its entry number, op[2] in the high half) with the follower op[3] picks, then
 * func_003170D0 runs func_003186D0 over its list (0xB4, else 0xC0). */
extern "C" s32 func_002C73D0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 slot;
    u8 code = op[0];
    UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)];
    s32 pair = op[2] << 16 | actor->entry;
    u8 id = func_002AF9B0(code);

    for (slot = func_002AC000(D_004869B0, id, 0); slot >= 0; slot = func_002AC000(D_004869B0, id, slot + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[slot];
        switch (op[3]) {
        case 0:
            entry->follow = (s32 (*)(UnkPose *, UnkStageEntry *))func_002AF0F0;
            entry->actor = pair;
            entry->pose.t.flags |= 3;
            break;
        case 1:
            entry->follow = (s32 (*)(UnkPose *, UnkStageEntry *))func_002AF070;
            entry->actor = pair;
            entry->pose.t.flags |= 3;
            break;
        case 2:
            entry->follow = (s32 (*)(UnkPose *, UnkStageEntry *))func_002AF190;
            entry->actor = pair;
            entry->pose.t.flags |= 3;
            break;
        }
        void *list;
        if (entry->unkB4 != NULL) {
            list = entry->unkB4;
        } else {
            list = entry->unkC0;
        }
        func_003170D0(list, NULL, (void *)func_003186D0, 0);
    }
    D_0048FD40.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C73D0);
#endif

#ifdef NON_MATCHING
extern "C" s32 func_0032E310(s32 code, s32 start);
extern "C" void func_0033A910(UnkStageEntry *entry, igMatrix44f *out, s32 node);

/* Script opcode: every stage entry with the id func_002AF9B0(op[0]) moves (func_002B03F0, at
 * once) to node op[2] of actor op[1]'s entry, offset by the 16-bit op[3..4], op[5..6],
 * op[7..8] over 10. */
extern "C" s32 func_002C7590(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 code = op[0];
    UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)];
    igMatrix44f matrix;
    s32 x = (s16)(op[4] << 8 | op[3]) / 10;
    s32 y = (s16)(op[6] << 8 | op[5]) / 10;
    s32 z = (s16)(op[8] << 8 | op[7]) / 10;
    u8 id;
    s32 slot;

    func_0033A910(D_004869B0->entries[actor->entry], &matrix, op[2]);
    UnkActorVec4 target(*(UnkActorVec4 *)matrix.m[3]);
    target.x += x;
    target.y += y;
    target.z += z;
    id = func_002AF9B0(code);
    for (slot = func_002AC000(D_004869B0, id, 0); slot >= 0; slot = func_002AC000(D_004869B0, id, slot + 1)) {
        func_002B03F0(&D_004869B0->entries[slot]->pose, &target, 0, 0);
    }
    D_0048FD40.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7590);
#endif

extern "C" {
void func_0014F610(void *p);
u32 func_003362F0(UnkStageEntry *entry);
s32 func_002AE6C0(UnkStage *stage);
s32 func_002B17D0(s32 arg0, u16 arg1, u16 arg2);
void *func_002B1EA0(s32 handle);
s32 func_002B1EF0(s32 handle);
s32 func_002B1F30(s32 handle);
s32 func_002AE180(UnkStage *stage, s32 slot, s32 id, u32 flags, u8 *data, s32 arg5, s32 *index);
void func_0033B840(UnkStageEntry *entry);
}
#ifdef NON_MATCHING
/* NonMatching (docs/hard-functions.md): step 2's argument scheduling. Script opcode: loads a
 * stage entry from the archive (kind op[2] & 0x7F, id op[3..4] & 0x7FFF)
 * over several frames (step 0-3), then gives it the id func_002AF9B0(op[0..1]). Returns 0x80
 * while waiting, 1 when the entry could not be added. */
extern "C" s32 func_002C77C0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 newId;
    s32 kind = op[2] & 0x7F;
    s32 id = (u16)(op[3] | (op[4] << 8)) & 0x7FFF;
    s32 handle = D_0048FD40.regs[7].w;

    newId = func_002AF9B0(op[0] | op[1] << 8);

    switch (D_0048FD40.step) {
    case 0:
        handle = func_002B17D0(0, kind, id);
        D_0048FD40.regs[7].w = handle;
        D_0048FD40.step++;
    case 1:
        if (func_002B1F30(handle) == 0) {
            break;
        }
        if (func_002AE6C0(D_004869B0)) {
            return 0x80;
        }
        D_0048FD40.regs[5].w = 0;
        D_0048FD40.regs[6].w = (s32)func_002B1EA0(handle);
        D_0048FD40.step++;
    case 2: {
        s32 size = func_002B1EF0(handle);

        D_0048FD40.regs[7].w = func_002AE180(D_004869B0, -1, ((u8)kind << 16 | id) & 0x7FFFFFFF, 0x20000000,
                                             (u8 *)D_0048FD40.regs[6].w, size, &D_0048FD40.regs[5].w);
        if (D_0048FD40.regs[7].w == -1) {
            if ((void *)D_0048FD40.regs[6].w != NULL) {
                func_0014F610((void *)D_0048FD40.regs[6].w);
            }
            D_0048FD40.pos += 5;
            return 1;
        }
        D_0048FD40.step++;
    } break;
    case 3:
        if (func_003362F0(D_004869B0->entries[D_0048FD40.regs[7].w])) {
            D_004869B0->entries[D_0048FD40.regs[7].w]->id = newId;
            func_00339460(D_004869B0->entries[D_0048FD40.regs[7].w], 9);
            func_0033B840(D_004869B0->entries[D_0048FD40.regs[7].w]);
            D_0048FD40.step = 2;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C77C0);
#endif

s32 func_002C7A50(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        func_002AE340(D_004869B0, i);
    }
    return 0x81;
}

/* Matches, but its handler table template (D_004154F0) is in the data the image keeps as
 * assembly; it links from C once this unit's .rodata is split. */
/* Calls the handler for the current state (D_0048FDA1). */
s32 func_002C7AA0(void) {
    s32 (*handlers[2])(void) = { func_002C7AF0, func_002C7C50 };

    return handlers[D_0048FD40.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7AF0);

/* Script opcode: its operand is a string at offset 2 of the script. */
s32 func_002C7C50(void) {
    char *name = (char *)D_0048FD40.code + 2;

    func_002AC200(D_004869B0, name);
    D_0048FD40.pos = strlen(name) + 3;
    return 1;
}

s32 func_002C7CA0(void) {
    return jtbl_00415500[D_0048FD40.args[0]]();
}

extern "C" {
extern UnkStageEntry *D_004FE910[4];
extern u8 D_004FE96A;
extern u8 *D_004935F8;
s32 func_002AD3D0(UnkStage *stage, s32 slot, s32 owner, u32 flags, void *data, s32 size);
void func_0033A190(UnkStageEntry *entry, s32 alpha, s32 arg2, s32 arg3);
void func_002C4210(UnkStageEntry *entry, s32 arg1, s32 arg2, f32 r, f32 g, f32 b, f32 a);
}
#ifdef NON_MATCHING
/* NonMatching (docs/hard-functions.md): a paddub scheduled before two mov.s (6 words); with
 * func_002C77C0 as asm the full build also puts the first func_002C4210 call's 0.0f in f13. Script opcode: loads the four parts of archive group 0xB, file op[0] into D_004FE910 over
 * several frames (step 0-4), each part's data a sub-file of the loaded table. Returns 0x80 while
 * waiting, 1 when done. */
extern "C" s32 func_002C7CD0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;

    switch (D_0048FD40.step) {
    case 0:
        D_004FE910[0] = NULL;
        D_004FE910[1] = NULL;
        D_004FE910[2] = NULL;
        D_004FE910[3] = NULL;
        D_0048FD40.regs[0].w = func_002B17D0(0, 0xB, op[0]);
        D_0048FD40.regs[1].w = 0;
        D_0048FD40.step++;
        break;
    case 1:
        if (func_002B1F30(D_0048FD40.regs[0].w) == 0) {
            break;
        }
        D_004935F8 = (u8 *)func_002B1EA0(D_0048FD40.regs[0].w);
        D_0048FD40.step++;
    case 2: {
        u8 *entry = D_004935F8 + D_0048FD40.regs[1].w * 4;
        u8 *start = entry + (entry[0] | (entry[1] << 8) | (entry[2] << 16) | (entry[3] << 24));
        s32 next = entry[4] | (entry[5] << 8) | (entry[6] << 16) | (entry[7] << 24);
        u8 *end = entry + next + 4;

        if (next == 0) {
            D_0048FD40.step = 4;
        } else if (start == end) {
            D_0048FD40.regs[1].w++;
        } else {
            D_0048FD40.regs[2].w = func_002AD3D0(D_004869B0, -1, ((D_0048FD40.regs[1].w << 24) | (0xB << 16) | op[0]) & 0x7FFFFFFF,
                                                 0, start, end - start);
            D_004FE910[D_0048FD40.regs[1].w] = D_004869B0->entries[D_0048FD40.regs[2].w];
            D_0048FD40.step++;
        }
    } break;
    case 3:
        if (func_003362F0(D_004FE910[D_0048FD40.regs[1].w])) {
            UnkStageEntry *entry;

            if (D_0048FD40.regs[1].w == 1) {
                func_00338EA0(D_004FE910[D_0048FD40.regs[1].w], 1);
                func_0033A190(D_004FE910[D_0048FD40.regs[1].w], 1, 0, 0);
            } else {
                func_00339460(D_004FE910[D_0048FD40.regs[1].w], 9);
            }
            entry = D_004FE910[D_0048FD40.regs[1].w];
            if (func_002C4410((UnkLink2C *)entry->unk120) != NULL &&
                (func_002C4400((UnkLink2C *)func_002C4410((UnkLink2C *)entry->unk120)->unk120) & 2)) {
                func_002C4210(func_002C4410((UnkLink2C *)entry->unk120), 0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
            }
            if (entry->track != NULL) {
                entry->track->unk24(0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
            }
            D_0048FD40.regs[1].w++;
            if ((u32)D_0048FD40.regs[1].w >= 4) {
                D_0048FD40.step++;
            } else {
                D_0048FD40.step = 2;
            }
        }
        break;
    case 4:
        D_004FE96A |= 0x20;
        if (D_004935F8 != NULL) {
            func_0014F610(D_004935F8);
        }
        D_0048FD40.pos += 1;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7CD0);
#endif

extern "C" void func_00328FD0(s32 a, s32 b);
extern "C" s32 func_003270B0(void);
extern "C" u8 D_004FE96B;

/* Script opcode: func_00328FD0 with the script's signed bytes 2 and 3; refreshes with
 * func_003270B0 unless they are 2 and 0. */
extern "C" s32 func_002C80D0(void) {
    s32 a = (s8)D_0048FD40.code[2];
    s32 b = (s8)D_0048FD40.code[3];
    func_00328FD0(a, b);
    D_004FE96B = 0;
    if (a != 2 || b != 0) {
        func_003270B0();
    }
    D_0048FD40.pos += 2;
    return 1;
}

extern "C" void func_00326D20(void *marker, u8 x, u8 z);
extern "C" void func_00328EF0(s32 index, void *pos, s32 arg2, s32 arg3);
extern "C" UnkStageEntry *D_004FE910[4];
extern "C" f32 D_004FE940;

/* Script opcode: moves the marker D_004FE910 to the middle of the board. */
extern "C" s32 func_002C8150(void) {
    u8 *dims = D_005033A0->sizes[D_005033A0->size];
    func_00326D20(D_004FE910, dims[0] / 2, dims[1] / 2);
    func_00328EF0(-1, &D_004FE940, 0, 0);
    func_003270B0();
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C81E0);

extern "C" s32 func_00328830(void);

/* Script opcode: a seven-way jump. The operand after the opcode holds one 16-bit offset per
 * value of func_00328830; pos takes the chosen one plus 2 * (value + 1). */
extern "C" s32 func_002CAE90(void) {
    u8 *op = D_0048FD40.code + 2;
    switch (func_00328830()) {
    case 0:
        D_0048FD40.pos = (s16)((op[1] << 8) | op[0]);
        D_0048FD40.pos += 2;
        break;
    case 1:
        D_0048FD40.pos = (s16)((op[3] << 8) | op[2]);
        D_0048FD40.pos += 4;
        break;
    case 2:
        D_0048FD40.pos = (s16)((op[5] << 8) | op[4]);
        D_0048FD40.pos += 6;
        break;
    case 3:
        D_0048FD40.pos = (s16)((op[7] << 8) | op[6]);
        D_0048FD40.pos += 8;
        break;
    case 4:
        D_0048FD40.pos = (s16)((op[9] << 8) | op[8]);
        D_0048FD40.pos += 10;
        break;
    case 5:
        D_0048FD40.pos = (s16)((op[11] << 8) | op[10]);
        D_0048FD40.pos += 12;
        break;
    case 6:
        D_0048FD40.pos = (s16)((op[13] << 8) | op[12]);
        D_0048FD40.pos += 14;
        break;
    }
    return 1;
}

extern "C" s32 func_002CB070(void) {
    return 1;
}

extern "C" s32 func_0032E310(s32 code, s32 start);
extern "C" void func_00328AE0(s32 index);

/* Script opcode: makes the actor of a one-byte code (0xFF: the current D_004FE966) the
 * selected one. */
extern "C" s32 func_002CB080(void) {
    s32 code = D_0048FD40.code[D_0048FD40.pos];
    if (code != 0xFF) {
        D_004FE966 = func_0032E310(code, 0);
    }
    func_00328AE0(D_004FE966);
    func_003270B0();
    D_0048FD40.pos++;
    return 1;
}

/* Script opcode: branches (func_002DE5B0, operand size 4) on whether the cell at
 * (D_004FE920, D_004FE922) has any of the operand's u16 flag bits. */
extern "C" s32 func_002CB100(void) {
    u8 *p = D_0048FD40.code + D_0048FD40.pos;
    u16 mask = p[0] | (p[1] << 8);
    UnkCell2C *cell = &D_005033A0->cells[D_004FE920 + D_004FE922 * D_005033A0->sizes[D_005033A0->size][0]];

    if (mask & cell->flags) {
        return func_002DE5B0(0, 4);
    }
    return func_002DE5B0(1, 4);
}

/* Script opcode: moves the marker D_004FE910 to the two operand bytes. */
extern "C" s32 func_002CB1B0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_00326D20(D_004FE910, op[0], op[1]);
    func_00328EF0(-1, &D_004FE940, 0, 0);
    func_003270B0();
    D_0048FD40.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* The battle's attacker and target (game_2BFB00's D_004FE0E0), under the split's names. */
extern "C" {
extern UnkActor *D_004FE0E0;
extern UnkActor *D_004FE0E4;
}

/* Script opcode: selects the attacker (operand nonzero) or the target. */
extern "C" s32 func_002CB230(void) {
    u32 attacker = ((u8 *)D_004FE0E0 - (u8 *)D_004FEA30) / sizeof(UnkActor);
    u32 target = ((u8 *)D_004FE0E4 - (u8 *)D_004FEA30) / sizeof(UnkActor);

    D_004FE966 = 0xFFFF;
    if (D_0048FD40.code[D_0048FD40.pos] != 0) {
        func_00328AE0(attacker);
    } else {
        func_00328AE0(target);
    }
    func_003270B0();
    D_0048FD40.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB230);
#endif

extern "C" s32 func_002CB2F0(void) {
    D_0048FD40.pos += 1;
    return 1;
}

extern "C" s32 func_002CB310(void) {
    func_0032A620(&D_004FEA30[D_004FE966]);
    return 1;
}
