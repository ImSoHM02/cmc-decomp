#include "common.h"
#include <string.h>

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkSlot4 {
    /* 0x00 */ s32 value;
} UnkSlot4;

/* An allocator called through its vtable (first virtual function at 0x08). */
class UnkAllocator {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void *alloc(u32 size, u16 align);
};

/* Four slots at 0x50 with a default at 0x40. */
typedef struct UnkSlotSet {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ void *fallback;
    /* 0x44 */ char pad44[0xC];
    /* 0x50 */ void *slots[4];
} UnkSlotSet;

typedef struct UnkAllocOwner {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ UnkAllocator *allocator;
} UnkAllocOwner;

/* 0x60-byte records of a model's table at 0x24. */
typedef struct UnkModelRecord {
    /* 0x00 */ char pad00[0x58];
    /* 0x58 */ u16 unk58;
    /* 0x5A */ char pad5A[2];
    /* 0x5C */ s32 index;
} UnkModelRecord;

typedef struct UnkModel {
    /* 0x00 */ char pad00[0x24];
    /* 0x24 */ UnkModelRecord *records;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ s32 values[1];
} UnkModel;

typedef struct UnkModelSet {
    /* 0x0000 */ char pad0000[0x1400];
    /* 0x1400 */ UnkModel *models[1];
} UnkModelSet;

typedef struct UnkTypeTable {
    /* 0x00 */ u8 *entries[1];
} UnkTypeTable;

typedef struct UnkUnit {
    /* 0x00 */ char pad00[0x34];
    /* 0x34 */ u8 *typeData;
    /* 0x38 */ char pad38[0x10];
    /* 0x48 */ u32 flags;
    /* 0x4C */ char pad4C[0x70];
    /* 0xBC */ u16 model;
    /* 0xBE */ u16 record;
    /* 0xC0 */ char padC0[2];
    /* 0xC2 */ u16 unkC2;
    /* 0xC4 */ char padC4[0x14];
    /* 0xD8 */ u8 type;
} UnkUnit;

extern "C" {

/* Bit masks 1 << n for n = 0..7. */
extern u8 D_00441978[8];
/* The game's flags, one bit each (0x9A bytes). */
extern u8 D_0048FDE4[];
extern void *D_00470A98;
extern UnkTypeTable *D_004FDFD0;
extern UnkModelSet *D_004FE0D0;

s32 func_00318730(void *arg0, u8 *found);
void *func_00318740(void *arg0, s32 *count);
void func_003187D0(u16 flag);
void func_00318810(u16 flag);
void func_00318850(u16 flag);
s32 func_00318890(u16 flag);
s32 func_00318DA0(u8 *bits, u16 bit);
UnkSlot4 *func_00319570(UnkSlot4 *slot);
void *func_00319600(UnkSlotSet *set, s32 index);
void *func_00319640(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align);
void func_003196A0(UnkSlotSet *set, s32 index);
s32 func_0031C470(UnkUnit *unit);
void func_0031CEE0(UnkUnit *unit, s32 value);
void func_0031D490(UnkUnit *unit, s32 on);
void func_0031D4C0(UnkUnit *unit, u8 type);

}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00317E20);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00317E90);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00317FB0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003182B0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318350);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318560);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003185C0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003186D0);

s32 func_00318730(void *arg0, u8 *found) {
    *found = 1;
    return 0;
}

void *func_00318740(void *arg0, s32 *count) {
    (*count)++;
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318760);

void func_003187D0(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] |= mask;
}

/* Misses: the game loads the mask with lb and inverts it with xori/andi (docs/hard-functions.md). */
#ifdef NON_MATCHING
void func_00318810(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] &= ~mask;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318810);
#endif

void func_00318850(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] ^= mask;
}

s32 func_00318890(u16 flag) {
    return (D_0048FDE4[flag >> 3] & D_00441978[flag & 7]) != 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003188D0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003189D0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318A60);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318C00);

s32 func_00318DA0(u8 *bits, u16 bit) {
    return (D_00441978[bit & 7] & bits[bit >> 3]) != 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318DD0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318E30);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319510);

UnkSlot4 *func_00319570(UnkSlot4 *slot) {
    slot->value = 0;
    return slot;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319580);

void *func_00319600(UnkSlotSet *set, s32 index) {
    if (index >= 0 && index < 4 && set->slots[index] != NULL) {
        return set->slots[index];
    }
    return set->fallback;
}

/* Misses on argument register copies (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Allocates `size` bytes through the owner's allocator and clears them. */
void *func_00319640(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align) {
    void *p = owner->allocator->alloc(size, align);

    memset(p, 0, size);
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319640);
#endif

void func_003196A0(UnkSlotSet *set, s32 index) {
    if (index >= 0 && set->slots[index] != NULL) {
        D_00470A98 = set->slots[index];
    } else {
        D_00470A98 = set->fallback;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003196E0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319760);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319910);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319980);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319A60);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319B00);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031A830);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B3A0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B470);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B560);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B730);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BCC0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BF50);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BFF0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C120);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C370);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C3F0);

s32 func_0031C470(UnkUnit *unit) {
    UnkModel *model = D_004FE0D0->models[unit->model];
    UnkModelRecord *record = &model->records[unit->record];

    return model->values[record->index];
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C4C0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C5A0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C6E0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C830);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C840);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C9C0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CBB0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CBC0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CD10);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CDB0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CE10);

/* Sets unkC2 to `value`, or to the record's default when `value` is negative. */
void func_0031CEE0(UnkUnit *unit, s32 value) {
    if (value < 0) {
        value = D_004FE0D0->models[unit->model]->records[unit->record].unk58;
    }
    unit->unkC2 = value;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CF30);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CFF0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D0B0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D190);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D1C0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D1F0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D2A0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D3A0);

void func_0031D490(UnkUnit *unit, s32 on) {
    if (on) {
        unit->flags |= 8;
    } else {
        unit->flags &= ~8;
    }
}

void func_0031D4C0(UnkUnit *unit, u8 type) {
    unit->flags &= ~0x70;
    unit->flags |= 0x20;
    unit->type = type;
    unit->typeData = D_004FDFD0->entries[type] + 0x40;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D510);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D580);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D610);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D6D0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D720);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D7E0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D990);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DAF0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DC70);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DD80);
