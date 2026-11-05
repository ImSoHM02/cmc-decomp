#include "common.h"
#include <string.h>
#include "game/anim.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* An animated node: flags at 0x14C, animated values from 0x154. */
typedef struct UnkNode {
    /* 0x000 */ char pad000[0x14C];
    /* 0x14C */ u32 flags;
    /* 0x150 */ char pad150[4];
    /* 0x154 */ f32 unk154;
    /* 0x158 */ f32 unk158;
    /* 0x15C */ char pad15C[4];
    /* 0x160 */ f32 unk160;
    /* 0x164 */ char pad164[0x24];
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ char pad190[0x140];
} UnkNode;

/* A node with more data after the 0x2D0-byte base. */
typedef struct UnkNodeEx {
    /* 0x000 */ UnkNode base;
    /* 0x2D0 */ char unk2D0[0x10];
} UnkNodeEx;

/* A reference-counted Alchemy object: the count is the low 23 bits of the word at 0x04. */
typedef struct UnkRefObject {
    /* 0x00 */ void *vtable;
    /* 0x04 */ s32 refCount;
} UnkRefObject;

/* Six slots of four bytes. */
typedef struct UnkSlots6 {
    s32 slots[6];
} UnkSlots6;

typedef struct UnkRecord {
    /* 0x00 */ s32 unk00[6];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 flag : 1;
} UnkRecord;

typedef struct UnkPair {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} UnkPair;

extern "C" {

extern UnkSlots6 *D_004877F0;

void *func_0014F420(u32 size);
void func_0015F5D0(UnkRefObject *object);
void func_002AFD20(UnkNode *node);
UnkNode *func_002B28F0(UnkNode *node);
void func_002B2A60(UnkNode *node, s32 flags);
void func_002B30C0(UnkNode *node, s32 index);
void func_002B3100(UnkNode *node, s32 value);
void func_002B4920(UnkNodeEx *node);
UnkNode *func_002B4AE0(UnkNode **slots, s32 index);
void func_002B6000(void *obj, void *arg1);
void func_002B7480(UnkRefObject *object);
void func_002B2C70(UnkNode *node, f32 value);
void func_002B2C90(UnkNode *node, f32 value);
void func_002B2D90(UnkNode *node, s32 arg1, s32 arg2, f32 target);
UnkRecord *func_002B4960(UnkRecord *record);
s32 func_002B4AB0(UnkSlots6 *slots, s32 index);
s32 func_002B4B50(UnkSlots6 *slots, s32 value);
void func_002B4C10(UnkNode *node, const void *target, s32 arg2, s32 arg3);
void func_002B4C20(UnkNode *node, s32 target, s32 arg2, s32 arg3);
void func_002B6340(UnkPair *pair, s32 a, s32 b);
s32 func_002B76A0(s32 n);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2C00);

void func_002B2C70(UnkNode *node, f32 value) {
    node->unk154 = value;
    node->flags |= 8;
}

void func_002B2C90(UnkNode *node, f32 value) {
    node->unk158 = value;
    node->flags |= 8;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2CB0);

void func_002B2D90(UnkNode *node, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&node->unk160, &target, arg1, 7, arg2);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2DC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2DF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2F40);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3000);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3030);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3060);

void func_002B30C0(UnkNode *node, s32 index) {
    func_002B3100(node, func_002B4AB0(D_004877F0, index));
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3100);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B31D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3540);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3650);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3760);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3840);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B38F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3AD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3B80);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3E70);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3F50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B41A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4710);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4890);

void func_002B4920(UnkNodeEx *node) {
    func_002B6000(node, node->unk2D0);
    node->base.flags &= ~0x102;
}

UnkRecord *func_002B4960(UnkRecord *record) {
    record->unk18 = 0xFFFF;
    record->unk00[0] = 0;
    record->unk00[1] = 0;
    record->unk00[2] = 0;
    record->unk00[3] = 0;
    record->unk00[4] = 0;
    record->unk00[5] = 0;
    record->flag = 0;
    return record;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B49A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4A40);

s32 func_002B4AB0(UnkSlots6 *slots, s32 index) {
    if (index < 6) {
        return slots->slots[index];
    }
    return 0;
}

/* Replaces the node in slot `index` with a new one (`delete slots[i]; slots[i] = new Node;`
 * written out with the calls the compiler makes) and returns it. */
UnkNode *func_002B4AE0(UnkNode **slots, s32 index) {
    UnkNode **slot = &slots[index];
    UnkNode *node;

    if (*slot != NULL) {
        func_002B2A60(*slot, 1);
    }
    node = (UnkNode *)func_0014F420(sizeof(UnkNode));
    if (node != NULL) {
        node = func_002B28F0(node);
    }
    *slot = node;
    func_002AFD20(*slot);
    return *slot;
}

/* Misses on the loop induction variable (docs/hard-functions.md). */
#ifdef NON_MATCHING
s32 func_002B4B50(UnkSlots6 *slots, s32 value) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (slots->slots[i] == value) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4B50);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4B90);

void func_002B4C10(UnkNode *node, const void *target, s32 arg2, s32 arg3) {
    func_002B61D0(&node->unk188, target, arg2, 2, arg3);
}

void func_002B4C20(UnkNode *node, s32 target, s32 arg2, s32 arg3) {
    func_002B61D0(&node->unk18C, &target, arg2, 5, arg3);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4C50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4CC0);

/* Matches, but its jump table is in the data the image keeps as assembly
 * (jtbl_00440CF0); it links from C once this unit's .rodata is split. */
#ifdef NON_MATCHING
/* Reads a value of type `type` into a 32-bit slot; types without a case are copied whole,
 * with their size from D_00440CD8. */
void func_002B4DA0(s32 *dst, void *src, s32 type) {
    switch (type) {
    case 0:
        *dst = *(s8 *)src;
        break;
    case 1:
        *dst = *(u8 *)src;
        break;
    case 3:
        *dst = *(s16 *)src;
        break;
    case 4:
        *dst = *(u16 *)src;
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
        *dst = *(s32 *)src;
        break;
    default:
        memcpy(dst, src, D_00440CD8[type]);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4DA0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4E30);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B52D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B5E80);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B5EE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B5F50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6000);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6100);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B61D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B62B0);

void func_002B6340(UnkPair *pair, s32 a, s32 b) {
    if (pair != NULL) {
        pair->unk1C = a;
        pair->unk20 = b;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6360);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B63C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6480);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6520);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6590);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6B30);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6C80);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B70F0);

/* Drops a reference to an Alchemy object. */
void func_002B7480(UnkRefObject *object) {
    object->refCount--;
    if ((object->refCount & 0x7FFFFF) == 0) {
        func_0015F5D0(object);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B74C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B7580);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B75F0);

/* Misses on the loop layout (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* The smallest power of two not below n. */
s32 func_002B76A0(s32 n) {
    s32 p = 1;

    while (p < n) {
        p <<= 1;
    }
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B76A0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B76D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B7700);
