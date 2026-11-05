#include "common.h"
#include "alchemy/igObject.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkVec4 {
    f32 v[4];
} UnkVec4;

typedef struct UnkMatrix44 {
    f32 m[4][4];
} UnkMatrix44;

typedef struct UnkStageRecord {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ char pad08[0x50];
} UnkStageRecord;

typedef struct UnkStageEntry {
    /* 0x000 */ char pad00[0xF8];
    /* 0x0F8 */ u16 record;
    /* 0x0FA */ char padFA[0x32];
    /* 0x12C */ s32 slot;
    /* 0x130 */ char pad130[0x58];
    /* 0x188 */ char unk188[1];
} UnkStageEntry;

/* An actor's position, rotation and scale with a flag word: the current copy at 0x00 and the
 * previous frame's at 0x80 (func_0032E440). */
typedef struct UnkTransform {
    /* 0x00 */ f32 v[12];
    /* 0x30 */ u32 flags;
} UnkTransform;

/* A 16-byte cell of the board grid at D_005033A0->cells. */
typedef struct UnkCell {
    /* 0x00 */ char pad00[2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad04[0xA];
    /* 0x0E */ u8 bit0E_0 : 2;
    /* 0x0E */ u8 kind : 2;
    /* 0x0F */ char pad0F;
} UnkCell;

typedef struct UnkSize {
    u8 w;
    u8 h;
} UnkSize;

/* The board at D_005033A0: grid sizes at 0x04 (current at 0x24), cells at 0x30. */
typedef struct UnkBoard {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ UnkSize *sizes[8];
    /* 0x24 */ s32 size;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ UnkCell *cells;
    /* 0x34 */ char pad34[0x98];
    /* 0xCC */ char unkCC[4];
    /* 0xD0 */ s32 unkD0;
} UnkBoard;

typedef struct UnkStage {
    /* 0x0000 */ UnkStageRecord records[320];
    /* 0x6E00 */ UnkStageEntry *entries[256];
} UnkStage;

/* The record an actor points to at 0x130. */
typedef struct UnkSlotInfo {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ u8 side;
    /* 0x05 */ char pad05[3];
    /* 0x08 */ u16 unk08;
    /* 0x0A */ char pad0A[6];
    /* 0x10 */ u8 bit10_0 : 1;
    /* 0x10 */ u8 bit10_1 : 1;
    /* 0x10 */ u8 bit10_2 : 1;
    /* 0x10 */ u8 bit10_3 : 1;
    /* 0x10 */ u8 bit10_4 : 1;
    /* 0x10 */ u8 bit10_5 : 1;
    /* 0x10 */ u8 bit10_6 : 1;
    /* 0x10 */ u8 bit10_7 : 1;
    /* 0x11 */ u8 bit11_0 : 1;
    /* 0x11 */ u8 bit11_1 : 1;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ char pad14[0x14];
} UnkSlotInfo;

/* The 0x28-byte records an actor's info points to, from 0x3A0 in D_0048FDE0. */
typedef struct UnkSlotInfoTable {
    /* 0x000 */ char pad000[0x3A0];
    /* 0x3A0 */ UnkSlotInfo infos[32];
} UnkSlotInfoTable;

/* The object most of this file works on: one of the 32 0x240-byte actors at D_004FEA30, with
 * eight effect slots. */
typedef struct UnkSlotActor {
    /* 0x000 */ UnkTransform cur;
    /* 0x034 */ UnkMatrix44 matrix;
    /* 0x074 */ u16 entry;
    /* 0x076 */ u16 owner;
    /* 0x078 */ u32 flags;
    /* 0x07C */ char pad07C[4];
    /* 0x080 */ UnkTransform prev;
    /* 0x0B4 */ char pad0B4[0x54];
    /* 0x108 */ void *unk108[4];
    /* 0x118 */ s32 unk118;
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ s32 unk120;
    /* 0x124 */ s32 unk124;
    /* 0x128 */ s32 unk128;
    /* 0x12C */ u8 index;
    /* 0x12D */ char pad12D[3];
    /* 0x130 */ UnkSlotInfo *info;
    /* 0x134 */ char pad134[3];
    /* 0x137 */ u8 unk137;
    /* 0x138 */ u16 unk138;
    /* 0x13A */ char pad13A[0x3E];
    /* 0x178 */ char unk178[0x40];
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ char pad1C4[4];
    /* 0x1C8 */ s32 unk1C8;
    /* 0x1CC */ char pad1CC[8];
    /* 0x1D4 */ u8 ids0[1];
    /* 0x1D5 */ u8 ids1[8];
    /* 0x1DD */ u8 ids2[8];
    /* 0x1E5 */ u8 ids3[8];
    /* 0x1ED */ u8 ids4[8];
    /* 0x1F5 */ char pad1F5[5];
    /* 0x1FA */ u16 unk1FA;
    /* 0x1FC */ s16 baseY;
    /* 0x1FE */ char pad1FE[2];
    /* 0x200 */ f32 unk200;
    /* 0x204 */ s32 unk204;
    /* 0x208 */ char pad208[8];
    /* 0x210 */ void *unk210;
    /* 0x214 */ s32 unk214;
    /* 0x218 */ igObject *effects[8];
    /* 0x238 */ u8 effectIds[8];
    /* 0x240 */
} UnkSlotActor;

/* A state block updated from an actor's record (func_0032BFF0, func_0032C2A0). */
typedef struct UnkSlotState {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ char pad02[4];
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ char pad0C[2];
    /* 0x0E */ u16 unk0E;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ u8 bit14_0 : 1;
    /* 0x14 */ u8 bit14_1 : 1;
    /* 0x14 */ u8 bit14_2 : 1;
    /* 0x14 */ u8 bit14_3 : 1;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 bit16_0 : 1;
} UnkSlotState;

typedef struct UnkSlots6 UnkSlots6;

/* D_005097C0: a byte per actor at 0x10E, the lowest wins (func_0032E100 code 0xDF). */
typedef struct UnkRanks {
    /* 0x000 */ char pad000[0x10E];
    /* 0x10E */ u8 ranks[16];
} UnkRanks;

/* A node of the six slots at D_004877F0 (func_002B4AB0). */
typedef struct UnkNode {
    /* 0x00 */ char pad00[0xC8];
    /* 0xC8 */ UnkMatrix44 matrix;
} UnkNode;

extern "C" {

extern UnkStage *D_004869B0;
extern UnkSlots6 *D_004877F0;
extern UnkVec4 D_004372F8;
extern f32 D_00437420;
extern f32 D_00437424;
extern f32 D_00437428;
extern f32 D_0043742C;
extern UnkSlotActor *D_004FE0E0;
extern UnkSlotActor *D_004FE0E4;
extern UnkSlotActor *D_004FE0E8;
extern UnkSlotActor *D_004FE0EC;
extern UnkSlotActor D_004FEA30[32];
extern s16 D_00503240[];
extern UnkBoard *D_005033A0;
extern UnkSlotInfoTable D_0048FDE0;
extern u32 D_00493378;
extern u32 D_0049337C;
extern f32 D_0049339C;
extern s32 D_00493880;
extern u16 D_004FE966;
extern u8 D_00503238;
extern u8 D_00503239;
extern u8 D_0050323B;
extern u8 D_0050323D;
extern u8 D_005050B8[];
extern UnkSlotActor D_004FEC70[];
extern UnkRanks D_005097C0;

void func_001D9A20(UnkMatrix44 *m);
void func_001DA430(UnkMatrix44 *m, UnkVec4 *axis, f32 angle);
void func_001DD370(UnkVec4 *dst, UnkVec4 *src, UnkMatrix44 *m);
UnkVec4 *func_002B0730(UnkSlotActor *actor);
UnkMatrix44 *func_002B3060(UnkNode *node);
UnkNode *func_002B4AB0(UnkSlots6 *slots, s32 index);
UnkVec4 func_00312240(UnkVec4 *v);
igRef<igObject> func_0033ADA0(UnkStageEntry *entry, s32 arg1, s32 arg2, u8 id);
void func_0033AEB0(UnkStageEntry *entry, igObject *effect);
s32 func_00318890(u16 flag);
u16 func_003189D0(u16 flag, s32 arg1);
void func_00339E10(UnkStageEntry *entry, u8 *color, s32 arg2, s32 arg3);
void func_003916E0(UnkSlotActor *actor, s32 arg1);
int rand(void);
void *memset(void *dst, int c, u32 n);
float sinf(float x);
void func_00100200(void *array, void *dtor, u32 size, u32 count);
void func_001004F0(void *p);
void func_001999F0(void *p);
void func_002D7760(void);
s32 func_0032A6F0(UnkSlotActor *actor);
s32 func_00377B20(UnkSlotActor *actor);
void func_00338EA0(UnkStageEntry *entry, u8 on);
void func_002AFF50(UnkSlotActor *actor, f32 *color, s32 arg2, s32 arg3);
s32 func_00341D70(void *list, s32 arg1);
s32 func_0033A760(UnkStageEntry *entry);
s32 func_002ACDF0(UnkStage *stage, s32 arg1, s32 record, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_002AE340(UnkStage *stage, u16 entry);
void func_00377DB0(UnkSlotActor *actor, s32 index);
void func_002ADCC0(UnkStage *stage, s32 id);
void func_00341B00(void *object, s32 arg1);
void func_00341C30(void *ref);
void func_00378090(UnkSlotActor *actor);
void func_003777F0(UnkSlotActor *actor);
void func_00396B30(void);
s32 func_002B13B0(UnkSlotActor *actor);
s32 func_002B5EE0(u32 start, u32 end);
void func_003CB120(void);
s32 func_002DF2F0(s32 arg0, s32 arg1);

s32 func_0032B1C0(UnkSlotActor *actor, s32 kind, s32 index, s32 arg3);
s32 func_0032B350(UnkSlotActor *actor, s32 kind, s32 index);
f32 func_0032B480(UnkSlotActor *actor, s32 index);
s32 func_0032B590(UnkSlotActor *actor);
s32 func_0032B5F0(UnkSlotActor *actor);
void func_0032B620(UnkSlotActor *actor, UnkVec4 *pos, s32 arg2, s32 arg3, s32 arg4, s16 x, s16 z);
void func_0032BFF0(UnkSlotState *state, UnkSlotActor *actor);
void func_0032C250(UnkSlotActor *actor, UnkVec4 *pos, s32 arg2, s32 arg3, s32 arg4);
void func_0032C290(UnkSlotState *state, UnkSlotActor *actor, UnkSlotActor *other);
void func_0032C2A0(UnkSlotState *state, UnkSlotActor *actor, UnkSlotActor *other);
s32 func_0032C5C0(void);
void func_0032C5D0(void);
void func_0032C6C0(s32 arg0);
s32 func_0032D150(UnkSlotActor *actor, s32 arg1);
void func_0032D1A0(void);
void func_0032D2F0(UnkSlotActor *actor);
u8 func_0032D420(u8 slot, s32 entryIndex, s8 flags);
void func_0032D640(u8 slot);
void func_0032D660(u8 slot, s32 on);
s32 func_0032D6E0(void);
s32 func_0032D6F0(u8 slot, f32 range);
void func_002B03F0(UnkSlotActor *actor, UnkVec4 *target, s32 arg2, s32 arg3);
f32 func_0032DAA0(u8 slot);
void func_0032DBD0(void);
s32 func_0032DE10(void);
s32 func_0032DE20(void);
void func_0032DE30(u8 slot);
void func_0032DFD0(void);
void func_0032DFF0(void);
void func_0032E000(s32 slot, s32 from, s32 to);
s32 func_0032E030(s32 start);
s32 func_0032E090(s32 owner, s32 start);
s32 func_0032E100(s32 code);
s32 func_0032E310(s32 code, s32 start);
bool func_0032E3D0(UnkSlotActor *actor);
s32 func_0032E430(void);
void func_0032E440(void);
UnkSlotActor *func_0032E550(UnkSlotActor *array, s32 flags);
UnkSlotActor *func_0032E5B0(UnkSlotActor *actor);
UnkSlotActor *func_0032E600(UnkSlotActor *actor);

}

/* The id table of one kind (0-4); the kinds hold 1, 8, 8, 8 and 8 ids. */
static inline u8 *UnkSlotActor_ids(UnkSlotActor *actor, s32 kind) {
    switch (kind) {
    case 0:
        return actor->ids0;
    case 1:
        return actor->ids1;
    case 2:
        return actor->ids2;
    case 3:
        return actor->ids3;
    case 4:
        return actor->ids4;
    }
    return NULL;
}

#ifdef NON_MATCHING
s32 func_0032B1C0(UnkSlotActor *actor, s32 kind, s32 index, s32 arg3) {
    u8 id = UnkSlotActor_ids(actor, kind)[index];
    s32 i;
    UnkStageEntry *entry;

    if (id == 0xFF) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (actor->effects[i] == NULL) {
            break;
        }
    }
    if (i >= 8) {
        return -1;
    }
    entry = D_004869B0->entries[id];
    actor->effectIds[i] = id;
    actor->effects[i] = func_0033ADA0(D_004869B0->entries[actor->entry], arg3,
                                      D_004869B0->records[entry->record].unk04, id)._ptr;
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032B1C0);
#endif

#ifdef NON_MATCHING
s32 func_0032B350(UnkSlotActor *actor, s32 kind, s32 index) {
    u8 id = UnkSlotActor_ids(actor, kind)[index];
    s32 i;

    if (id == 0xFF) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (actor->effects[i] != NULL && actor->effectIds[i] == id) {
            break;
        }
    }
    if (i >= 8) {
        return -1;
    }
    func_0033AEB0(D_004869B0->entries[actor->entry], actor->effects[i]);
    actor->effects[i] = NULL;
    actor->effectIds[i] = 0xFF;
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032B350);
#endif

f32 func_0032B480(UnkSlotActor *actor, s32 index) {
    UnkVec4 result;
    UnkVec4 v;
    UnkVec4 pos;
    UnkMatrix44 rot;
    UnkNode *node;

    pos.v[0] = D_00437420;
    pos.v[1] = D_00437424;
    pos.v[2] = D_00437428;
    pos.v[3] = D_0043742C;
    func_001D9A20(&rot);
    node = func_002B4AB0(D_004877F0, index);
    func_001DA430(&rot, &D_004372F8, func_002B0730(actor)->v[1]);
    func_001DD370(&pos, &pos, &rot);
    func_001DD370(&pos, &pos, &node->matrix);
    func_001DD370(&pos, &pos, func_002B3060(node));
    v.v[0] = pos.v[0];
    v.v[1] = pos.v[2];
    v.v[2] = pos.v[1];
    v.v[3] = 0;
    result = func_00312240(&v);
    return result.v[1];
}

s32 func_0032B590(UnkSlotActor *actor) {
    if (!(actor->flags & 1)) {
        return 0;
    }
    if (D_004FE0E0 == actor || D_004FE0E4 == actor || D_004FE0E8 == actor || D_004FE0EC == actor) {
        return 1;
    }
    return 0;
}

s32 func_0032B5F0(UnkSlotActor *actor) {
    if ((actor->flags & 1) == 0) {
        return 0;
    }
    return (actor->flags & 2) != 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032B620);

#ifdef NON_MATCHING
void func_0032BFF0(UnkSlotState *state, UnkSlotActor *actor) {
    state->unk00 = actor->info->unk08;
    state->unk06 = state->unk08;
    switch (func_003189D0(0x429, 2)) {
    case 1:
        if (actor->info->side == 1) {
            state->bit14_0 = 1;
        }
        break;
    case 2:
        if (actor->info->side == 1) {
            state->bit14_0 = 0;
        }
        break;
    }
    switch (func_003189D0(0x427, 2)) {
    case 1:
        if (actor->info->side == 0) {
            state->bit14_0 = 1;
        }
        break;
    case 2:
        if (actor->info->side == 0) {
            state->bit14_0 = 0;
        }
        break;
    }
    if (state->bit14_0 == 1) {
        if (actor->info->bit10_6 == 0 && state->unk06 < 10) {
            state->unk06 = 10;
        }
        if (actor->info->unk08 - state->unk06 > 0) {
            state->unk15 = 0;
        } else {
            if ((state->unk06 - actor->info->unk08) * 100 >= actor->unk138 * 30) {
                state->bit16_0 = 1;
            }
            state->unk06 = actor->info->unk08;
            state->unk15 = 1;
        }
    } else {
        state->unk06 = 0;
        state->unk15 = 0;
    }
    if (state->unk15) {
        state->unk0A = 0;
        state->bit14_3 = 0;
    }
    if (actor->info->bit10_6 > 0) {
        state->unk06 = 0;
        state->unk0A = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032BFF0);
#endif

#ifdef NON_MATCHING
void func_0032C250(UnkSlotActor *actor, UnkVec4 *pos, s32 arg2, s32 arg3, s32 arg4) {
    func_0032B620(actor, pos, arg2, arg3, arg4, pos->v[0] / 10.0f, pos->v[2] / 10.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032C250);
#endif

void func_0032C290(UnkSlotState *state, UnkSlotActor *actor, UnkSlotActor *other) {
    func_0032C2A0(state, actor, other);
}

#ifdef NON_MATCHING
void func_0032C2A0(UnkSlotState *state, UnkSlotActor *actor, UnkSlotActor *other) {
    state->unk0E = 100;
    if (rand() % 100 < state->unk10) {
        state->bit14_1 = 1;
    } else {
        state->bit14_1 = 0;
    }
    if (actor->info->side == 0) {
        if (func_00318890(0x414)) {
            state->unk08 = 0;
        }
        if (func_00318890(0x415)) {
            state->unk08 *= 2;
        }
        if (func_00318890(0x416)) {
            state->unk08 *= 4;
        }
        if (func_00318890(0x417)) {
            state->unk08 *= 16;
        }
        if (func_00318890(0x413)) {
            state->unk08 = other->info->unk08 - 1;
        }
    }
    if (actor->info->side == 1) {
        if (func_00318890(0x418)) {
            state->unk08 = 0;
        }
        if (func_00318890(0x419)) {
            state->unk08 *= 2;
        }
        if (func_00318890(0x41A)) {
            state->unk08 *= 4;
        }
        if (func_00318890(0x41B)) {
            state->unk08 *= 16;
        }
        if (func_00318890(0x41C)) {
            state->unk08 = other->info->unk08 - 1;
        }
    }
    if (rand() % 100 < state->unk0E) {
        state->bit14_0 = 1;
        D_00503240[actor->info->side] += 100 - state->unk0E;
        if (D_00503240[actor->info->side] >= 150) {
            D_00503240[actor->info->side] -= 100;
            state->bit14_0 = 0;
        }
    } else {
        state->bit14_0 = 0;
        D_00503240[actor->info->side] -= state->unk0E;
        if (D_00503240[actor->info->side] <= -150) {
            D_00503240[actor->info->side] += 100;
            state->bit14_0 = 1;
        }
    }
    func_0032BFF0(state, other);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032C2A0);
#endif

s32 func_0032C5C0(void) {
    return 0;
}

#ifdef NON_MATCHING
void func_0032C5D0(void) {
    u8 color[4];
    UnkSlotActor *actor = D_004FEA30;
    u8 i;

    color[0] = 0xFF;
    color[1] = 0xFF;
    color[2] = 0xFF;
    color[3] = 0x80;
    for (i = 0; i < 32; i++) {
        if (actor->info->bit11_0 && (actor->flags & 1)) {
            func_00339E10(D_004869B0->entries[actor->entry], color, 0, 0);
        }
        func_003916E0(actor, 0);
        actor->info->bit11_1 = 0;
        actor++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032C5D0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032C6C0);

#ifdef NON_MATCHING
s32 func_0032D150(UnkSlotActor *actor, s32 arg1) {
    s32 cell;

    func_0032C6C0(arg1);
    cell = func_00377B20(actor);
    return D_005033A0->cells[cell].kind;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032D150);
#endif

#ifdef NON_MATCHING
void func_0032D1A0(void) {
    s32 i;
    s32 j;
    UnkSlotActor *actor;

    /* The 32 actors and the 0x18 bytes after them (D_00503238-D_00503247, one block in the
     * original). */
    memset(D_004FEA30, 0, 0x4818);
    for (i = 0; i < 32; i++) {
        actor = &D_004FEA30[i];
        actor->entry = 0xFFFF;
        actor->flags = 0;
        actor->ids0[0] = 0xFF;
        actor->index = i;
        actor->unk108[0] = NULL;
        actor->unk108[1] = NULL;
        actor->unk108[2] = NULL;
        actor->unk108[3] = NULL;
        actor->unk118 = 0;
        for (j = 0; j < 8; j++) {
            actor->ids1[j] = 0xFF;
            actor->ids2[j] = 0xFF;
            actor->ids3[j] = 0xFF;
            actor->ids4[j] = 0xFF;
            actor->effects[j] = NULL;
            actor->effectIds[j] = 0xFF;
        }
        func_0032D2F0(actor);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032D1A0);
#endif

#ifdef NON_MATCHING
void func_0032D2F0(UnkSlotActor *actor) {
    s32 index = actor - D_004FEA30;
    s32 j;

    memset(actor, 0, sizeof(UnkSlotActor));
    actor->entry = 0xFFFF;
    actor->ids0[0] = 0xFF;
    for (j = 0; j < 8; j++) {
        actor->ids1[j] = 0xFF;
        actor->ids2[j] = 0xFF;
        actor->ids3[j] = 0xFF;
        actor->ids4[j] = 0xFF;
    }
    actor->unk1FA = 0xFFFF;
    actor->info = &D_0048FDE0.infos[index];
    memset(actor->info, 0, sizeof(UnkSlotInfo));
    actor->info->unk00 = 0xFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032D2F0);
#endif

#ifdef NON_MATCHING
u8 func_0032D420(u8 slot, s32 entryIndex, s8 flags) {
    UnkSlotActor *actor;
    UnkStageEntry *entry = D_004869B0->entries[entryIndex];
    u8 keep = flags & 0x80;

    actor = NULL;
    s32 i;
    f32 color[4];

    if (slot == 0xFF) {
        for (i = 0; i < 32; i++) {
            if (!(D_004FEA30[i].flags & 1)) {
                slot = i;
                actor = &D_004FEA30[i];
                break;
            }
        }
    } else {
        actor = &D_004FEA30[slot];
    }
    if (!keep) {
        func_0032D2F0(actor);
    }
    entry->slot = slot;
    actor->entry = entryIndex;
    actor->flags = 1;
    actor->unk1C8 = 0;
    actor->info->side = flags & 0x7F;
    actor->unk137 = 3;
    actor->info->unk12 = 100;
    actor->unk108[0] = &D_004869B0->records[entry->record];
    actor->unk11C = 0;
    actor->unk120 = 0;
    actor->unk124 = -1;
    actor->unk128 = -1;
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    func_002AFF50(actor, color, 0, 0);
    actor->ids0[0] = 0xFF;
    actor->unk1FA = 0xFFFF;
    actor->unk204 = -1;
    if (D_005033A0->unkD0 > 0) {
        actor->unk204 = func_002ACDF0(
            D_004869B0, -1,
            func_0033A760(D_004869B0->entries[func_00341D70(D_005033A0->unkCC, 0)]), -2, 0, 0, 0);
        actor->unk1BC = actor->unk204;
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032D420);
#endif

void func_0032D640(u8 slot) {
    func_0032A6F0(&D_004FEA30[slot]);
}

void func_0032D660(u8 slot, s32 on) {
    UnkSlotActor *actor = &D_004FEA30[slot];

    if (actor->flags & 1) {
        if (on) {
            actor->flags |= 2;
        } else {
            actor->flags &= ~2;
        }
        func_00338EA0(D_004869B0->entries[actor->entry], on);
    }
}

s32 func_0032D6E0(void) {
    return -1;
}

/* Steps the actor towards a neighbouring free board cell when its own cell is taken: the
 * left, right, back and front cells (10 units away) are tried in turn, the last one that
 * qualifies wins; returns whether the remaining distance is within `range`. */
#ifdef NON_MATCHING
s32 func_0032D6F0(u8 slot, f32 range) {
    UnkSlotActor *actor = &D_004FEA30[slot];
    s32 cell = func_00377B20(actor);
    UnkVec4 pos;
    UnkVec4 target;
    UnkBoard *board;
    UnkSize *size;
    f32 dist;
    f32 x;
    f32 z;

    if (cell < 0) {
        return -1;
    }
    pos.v[0] = actor->cur.v[0];
    pos.v[1] = actor->cur.v[1];
    pos.v[2] = actor->cur.v[2];
    pos.v[3] = actor->cur.v[3];
    target.v[0] = pos.v[0];
    target.v[1] = pos.v[1];
    target.v[2] = pos.v[2];
    target.v[3] = pos.v[3];
    board = D_005033A0;
    dist = (pos.v[0] - actor->cur.v[0]) * (pos.v[0] - actor->cur.v[0]) +
           (pos.v[1] - actor->cur.v[1]) * (pos.v[1] - actor->cur.v[1]) +
           (pos.v[2] - actor->cur.v[2]) * (pos.v[2] - actor->cur.v[2]);
    if (!(board->cells[cell].flags & 1)) {
        dist = 2.56e10f;
        if (cell > 0 && (board->cells[cell - 1].flags & 1)) {
            x = pos.v[0] - 10.0f;
            if ((x - actor->cur.v[0]) * (x - actor->cur.v[0]) +
                    (pos.v[1] - actor->cur.v[1]) * (pos.v[1] - actor->cur.v[1]) +
                    (pos.v[2] - actor->cur.v[2]) * (pos.v[2] - actor->cur.v[2]) <
                2.56e10f) {
                target.v[0] = x;
                target.v[1] = pos.v[1];
                target.v[2] = pos.v[2];
                target.v[3] = pos.v[3];
            }
        }
        size = board->sizes[board->size];
        if (cell < size->w * size->h - 1 && (board->cells[cell + 1].flags & 1)) {
            x = pos.v[0] + 10.0f;
            if ((x - actor->cur.v[0]) * (x - actor->cur.v[0]) +
                    (pos.v[1] - actor->cur.v[1]) * (pos.v[1] - actor->cur.v[1]) +
                    (pos.v[2] - actor->cur.v[2]) * (pos.v[2] - actor->cur.v[2]) <
                2.56e10f) {
                target.v[0] = x;
                target.v[1] = pos.v[1];
                target.v[2] = pos.v[2];
                target.v[3] = pos.v[3];
            }
        }
        size = board->sizes[board->size];
        if (cell >= size->w && (board->cells[cell - size->w].flags & 1)) {
            z = pos.v[2] - 10.0f;
            if ((pos.v[0] - actor->cur.v[0]) * (pos.v[0] - actor->cur.v[0]) +
                    (pos.v[1] - actor->cur.v[1]) * (pos.v[1] - actor->cur.v[1]) +
                    (z - actor->cur.v[2]) * (z - actor->cur.v[2]) <
                2.56e10f) {
                target.v[0] = pos.v[0];
                target.v[1] = pos.v[1];
                target.v[2] = z;
                target.v[3] = pos.v[3];
            }
        }
        size = board->sizes[board->size];
        if (cell / size->w < size->h - 1 && (board->cells[cell + size->w].flags & 1)) {
            z = pos.v[2] + 10.0f;
            if ((pos.v[0] - actor->cur.v[0]) * (pos.v[0] - actor->cur.v[0]) +
                    (pos.v[1] - actor->cur.v[1]) * (pos.v[1] - actor->cur.v[1]) +
                    (z - actor->cur.v[2]) * (z - actor->cur.v[2]) <
                2.56e10f) {
                target.v[0] = pos.v[0];
                target.v[1] = pos.v[1];
                target.v[2] = z;
                target.v[3] = pos.v[3];
            }
        }
    }
    func_002B03F0(actor, &target, 0, 0);
    return dist < range * range;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032D6F0);
#endif

f32 func_0032DAA0(u8 slot) {
    f32 angle = func_002B0730(&D_004FEA30[slot])->v[1];

    if (angle >= -0.785398f && angle <= 0.785398f) {
        return 0.0f;
    }
    if (angle > 0.785398f && angle < 2.356194f) {
        return 1.570796f;
    }
    if (angle < -0.785398f && angle > -2.356194f) {
        return -1.570796f;
    }
    return 3.141592f;
}

#ifdef NON_MATCHING
void func_0032DBD0(void) {
    UnkSlotActor *actor = D_004FEA30;
    s32 i;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 0x800) {
            if (actor->unk200 < 20.0f) {
                actor->unk200 += D_0049339C;
            } else {
                actor->flags &= ~0x800;
                actor->flags |= 0x1000;
            }
        }
        if (actor->flags & 0x1000) {
            if (func_00318890(0x43F)) {
                actor->cur.v[1] =
                    (actor->baseY + 0.2f * sinf(3.141592f * D_00493378 / 20.0f)) - 0.1;
            } else {
                actor->cur.v[1] =
                    (actor->baseY + 0.2f * sinf(3.141592f * D_0049337C / 20.0f)) - 0.1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032DBD0);
#endif

s32 func_0032DE10(void) {
    return 1;
}

s32 func_0032DE20(void) {
    return 1;
}

#ifdef NON_MATCHING
void func_0032DE30(u8 slot) {
    UnkSlotActor *actor = &D_004FEA30[slot];
    s32 i;

    if (actor->flags & 1) {
        actor->flags = 0;
        if (actor->entry != 0xFFFF) {
            func_002AE340(D_004869B0, actor->entry);
            for (i = 0; i < 4; i++) {
                if (actor->unk108[i] != NULL) {
                    func_00377DB0(actor, i);
                }
            }
            for (i = 0; i < 8; i++) {
                if (actor->ids1[i] != 0xFF) {
                    func_002ADCC0(D_004869B0, actor->ids1[i]);
                    actor->ids1[i] = 0xFF;
                }
                if (actor->ids2[i] != 0xFF) {
                    func_002ADCC0(D_004869B0, actor->ids2[i]);
                    actor->ids2[i] = 0xFF;
                }
                if (actor->ids3[i] != 0xFF) {
                    func_002ADCC0(D_004869B0, actor->ids3[i]);
                    actor->ids3[i] = 0xFF;
                }
                if (actor->ids4[i] != 0xFF) {
                    func_002ADCC0(D_004869B0, actor->ids4[i]);
                    actor->ids4[i] = 0xFF;
                }
            }
        }
        if (actor->unk204 >= 0) {
            func_002ADCC0(D_004869B0, actor->unk204);
        }
        func_00341B00(actor->unk210, 1);
        actor->unk210 = NULL;
        actor->unk214 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032DE30);
#endif

void func_0032DFD0(void) {
    D_0050323B = D_004FE966;
}

void func_0032DFF0(void) {
}

#ifdef NON_MATCHING
void func_0032E000(s32 slot, s32 from, s32 to) {
    UnkSlotActor *actor = &D_004FEA30[slot];

    if (actor->owner == from) {
        actor->owner = to;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032E000);
#endif

#ifdef NON_MATCHING
s32 func_0032E030(s32 start) {
    s32 i;

    for (i = start; i < 32; i++) {
        if (!(D_004FEA30[i].flags & 1)) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032E030);
#endif

#ifdef NON_MATCHING
s32 func_0032E090(s32 owner, s32 start) {
    s32 i;

    for (i = start; i < 32; i++) {
        if ((D_004FEA30[i].flags & 1) && D_004FEA30[i].owner == owner) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032E090);
#endif

#ifdef NON_MATCHING
s32 func_0032E100(s32 code) {
    switch (code) {
    case 0xFB:
        if (D_004FE0E4 != NULL) {
            return D_004FE0E4 - D_004FEA30;
        }
        break;
    case 0xFC:
        if (D_004FE0E0 != NULL) {
            return D_004FE0E0 - D_004FEA30;
        }
        break;
    case 0xFD:
        return D_0050323D;
    case 0xFE:
        return D_0050323B;
    case 0xF9:
        return D_00503238;
    case 0xFA:
        return D_00503239;
    case 0xF8:
        return D_004FE966;
    case 0xF6:
        return func_002DF2F0(D_00493880, 0xFF);
    case 0xEB:
    case 0xEC:
    case 0xED:
    case 0xEE:
    case 0xEF:
        return D_005050B8[code];
    case 0xDF: {
        u16 best;
        u16 found;
        s32 i;
        UnkSlotActor *actor;

        func_003CB120();
        best = 0xFFFF;
        found = best;
        actor = D_004FEC70;
        for (i = 1; i < 16; i++, actor++) {
            if ((actor->flags & 1) && !actor->info->bit10_4 && D_005097C0.ranks[i] < best) {
                best = D_005097C0.ranks[i];
                found = i;
            }
        }
        return found;
    }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032E100);
#endif

#ifdef NON_MATCHING
s32 func_0032E310(s32 code, s32 start) {
    if (code < 0x40) {
        return code;
    }
    if (code < 0x80) {
        return func_0032E090(code - 0x40, start);
    }
    if (code < 0xC0) {
        return -1;
    }
    return func_0032E100(code);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032E310);
#endif

bool func_0032E3D0(UnkSlotActor *actor) {
    s32 busy;
    UnkStageEntry *entry = D_004869B0->entries[actor->entry];

    busy = 0;
    busy |= func_002B13B0(actor);
    busy |= func_002B5EE0((u32)entry, (u32)entry->unk188);
    return !busy;
}

s32 func_0032E430(void) {
    return 1;
}

#ifdef NON_MATCHING
void func_0032E440(void) {
    s32 i;
    UnkSlotActor *actor;

    func_0032DBD0();
    for (i = 0; i < 32; i++) {
        actor = &D_004FEA30[i];
        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            func_00378090(actor);
            actor->prev = actor->cur;
            actor->prev.flags |= 3;
            func_003777F0(actor);
        }
    }
    if (D_005033A0 != NULL) {
        func_00396B30();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032E440);
#endif

UnkSlotActor *func_0032E550(UnkSlotActor *array, s32 flags) {
    if (array != NULL) {
        func_00100200(array, func_002D7760, sizeof(UnkSlotActor), 32);
        if ((s16)flags > 0) {
            func_001004F0(array);
        }
    }
    return array;
}

UnkSlotActor *func_0032E5B0(UnkSlotActor *actor) {
    func_0032E600(actor);
    func_001999F0(actor->unk178);
    actor->unk1C0 = -1;
    actor->unk1B8 = 0;
    func_00341C30(&actor->unk210);
    return actor;
}

UnkSlotActor *func_0032E600(UnkSlotActor *actor) {
    func_001D9A20(&actor->matrix);
    return actor;
}
