#include "common.h"
#include "game/script.h"

/* Battle-screen file: an int list (func_00341B00-func_00341D70), then the builders of the
 * command packets the battle screens send (func_00341DC0 on). A packet (UnkPacket) is a byte
 * stream with a read position at 0x00 and a write position at 0x04; func_0030A2E0 (a u16),
 * func_0030A320 (a number) and func_0030A800 (a value of n digits) append to it.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A node of the int list: the value, then the previous and next nodes. */
typedef struct UnkIntNode {
    /* 0x00 */ s32 value;
    /* 0x04 */ struct UnkIntNode *prev;
    /* 0x08 */ struct UnkIntNode *next;
} UnkIntNode;

/* The int list: the first node and the node count. */
typedef struct UnkIntList {
    /* 0x00 */ UnkIntNode *head;
    /* 0x04 */ s32 count;
} UnkIntList;

/* A command packet: bytes from 0x10, read at readPos and written at writePos. */
typedef struct UnkPacket {
    /* 0x00 */ s32 readPos;
    /* 0x04 */ s32 writePos;
    /* 0x08 */ char pad08[8];
    /* 0x10 */ u8 data[1];
} UnkPacket;

/* The battle manager at D_004FDFD0 (0x3A88 bytes, game_300F70): only the members this file
 * reads. */
typedef struct UnkBattleSide {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u16 base;
} UnkBattleSide;

typedef struct UnkBattleCursor {
    /* 0x00 */ char pad00[0xA];
    /* 0x0A */ union {
        u8 index;
        s8 sindex;
        u16 value;
    };
} UnkBattleCursor;

typedef struct UnkBattleMgr {
    /* 0x0000 */ s32 ids[84];
    /* 0x0150 */ UnkBattleSide *sides[3];
    /* 0x015C */ UnkBattleCursor *cursor;
    /* 0x0160 */ char pad0160[0xC];
    /* 0x016C */ UnkBattleCursor *cursor2;
    /* 0x0170 */ char pad0170[0x3714];
    /* 0x3884 */ void *unk3884;
} UnkBattleMgr;

/* What func_00305E80 returns for an id of the manager. */
typedef struct UnkBattleUnit {
    /* 0x0000 */ char pad0000[0x1A2C];
    /* 0x1A2C */ s16 unk1A2C;
    /* 0x1A2E */ s16 unk1A2E;
} UnkBattleUnit;

/* 0x50-byte records of D_00509930. */
typedef struct UnkSlot50 {
    /* 0x00 */ u8 state;
    /* 0x01 */ char pad01[6];
    /* 0x07 */ u8 unk07;
    /* 0x08 */ char pad08[0x30];
    /* 0x38 */ u8 unk38;
    /* 0x39 */ char pad39[0x17];
} UnkSlot50;

/* The card data a battle record points to (0x130). */
typedef struct UnkBattleInfo {
    /* 0x00 */ char pad00[2];
    /* 0x02 */ u16 id;
    /* 0x04 */ u8 owner;
    /* 0x05 */ u8 level;
    /* 0x06 */ char pad06[2];
    /* 0x08 */ u16 unk08;
} UnkBattleInfo;

/* 0x240-byte records of the table at D_004FEA30; D_004FE0E0 and D_004FE0E4 point to two of
 * them. */
typedef struct UnkRecord240 {
    /* 0x000 */ char pad000[0x130];
    /* 0x130 */ UnkBattleInfo *info;
    /* 0x134 */ char pad134[2];
    /* 0x136 */ u8 unk136;
    /* 0x137 */ char pad137;
    /* 0x138 */ u16 unk138;
    /* 0x13A */ char pad13A[0x106];
} UnkRecord240;

/* What func_0038C420 returns for a card number. */
typedef struct UnkCardData {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u8 unk06;
} UnkCardData;

/* The table at D_00509930: 0x50-byte slots from 0xA0. */
typedef struct UnkSlotTable {
    /* 0x00 */ char pad00[0xA0];
    /* 0xA0 */ UnkSlot50 slots[1];
} UnkSlotTable;

extern "C" {

extern const u8 D_0041BE60[][8];
extern const u8 D_004206D0[][8];
extern const u8 D_00424258[];
extern const u8 D_00424260[];
extern const u8 D_004242A0[];
extern const s8 D_00424270[];
extern u8 D_0048FF28;
extern u8 D_0048FF2E;
extern u8 D_0048FF2F;
extern u8 D_0048FF30;
extern char D_00490680[];
extern u8 D_004906B9;
extern char D_004906D4[];
extern u8 D_0049070D;
extern u8 D_004934D6;
/* Members of the 0x54-byte player records at D_004906A8, under the split's names. */
extern u16 D_004906AA[][0x2A];
extern u16 D_004906B4;
extern u8 D_004906B6;
extern u8 D_004906BC[][0x54];
extern UnkBattleMgr *D_004FDFD0;
extern UnkRecord240 *D_004FE0E0;
extern UnkRecord240 *D_004FE0E4;
extern u16 D_004FE920;
extern u16 D_004FE922;
extern UnkRecord240 D_004FEA30[];
extern u8 D_0050323B;
extern void *D_005033A0;
extern UnkSlotTable D_00509930;
extern s32 D_0050A250;
extern s32 D_0050A25C;

void *func_0014F420(u32 size);
void func_0014F780(void *p);
UnkBattleUnit *func_00305E80(UnkBattleMgr *mgr, s32 id);
void func_0030A2E0(UnkPacket *pkt, u16 value);
void func_0030A320(UnkPacket *pkt, s64 value);
void func_0030A800(UnkPacket *pkt, s32 value, s32 digits);
void func_0030B790(UnkPacket *pkt, const char *text);
char *func_0030BEF0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_00318890(u16 flag);
s32 func_003189D0(u16 start, u16 count);
void *func_0030C410(void *font, s32 arg1, s32 arg2);
void func_0030C4F0(void *font, s32 flags);
s32 func_0030EBA0(void *font, const char *text, s32 arg2);
void func_0030A380(UnkPacket *pkt, s32 arg1, s32 value, s32 digits);
void func_0030AC60(UnkPacket *pkt, s32 value, s32 digits);
s32 func_0032E310(s32 arg0, s32 arg1);
UnkCardData *func_0038C420(u8 card);
s32 func_0036A5B0(void *arg0, u16 arg1, u16 arg2);

UnkIntNode *func_00341B00(UnkIntNode *node, s32 flags);
void func_00341B60(UnkIntNode *node);
void func_00341C20(void *p);
UnkIntList *func_00341C30(UnkIntList *list);
UnkIntList *func_00341C40(UnkIntList *list, s32 flags);
void func_00341CB0(UnkIntList *list, s32 value);
s32 func_00341D70(UnkIntList *list, s32 index);
void func_00341DC0(UnkPacket *pkt, u8 *arg1);
void func_00341E40(UnkPacket *pkt);
void func_00341FF0(UnkPacket *pkt);
void func_00342700(UnkPacket *pkt);
void func_00342740(UnkPacket *pkt);
void func_00342760(UnkPacket *pkt);
void func_003427A0(UnkPacket *pkt);
void func_003427C0(UnkPacket *pkt);
void func_00342890(UnkPacket *pkt);
void func_00342960(UnkPacket *pkt);
void func_003429F0(UnkPacket *pkt);
void func_00342A90(UnkPacket *pkt);
void func_00342AD0(UnkPacket *pkt);
void func_00342BC0(UnkPacket *pkt);
void func_00342C10(UnkPacket *pkt);
s32 func_00343C40(UnkPacket *pkt);
s32 func_00343C70(UnkPacket *pkt);
s32 func_00343CE0(UnkPacket *pkt);
s32 func_00343D10(UnkPacket *pkt);
s32 func_00343DB0(UnkPacket *pkt);
s32 func_00343E00(UnkPacket *pkt);
s32 func_00343EC0(UnkPacket *pkt);
s32 func_003444D0(UnkPacket *pkt);
s32 func_003444F0(UnkPacket *pkt);
s32 func_00344510(UnkPacket *pkt);
s32 func_00344530(UnkPacket *pkt);
void func_00342C40(UnkPacket *pkt, u8 *side);
void func_00342ED0(UnkPacket *pkt, u8 *side);
void func_00343050(UnkPacket *pkt);
void func_003431A0(UnkPacket *pkt);
s32 func_00349090(UnkPacket *pkt);
void func_00347920(UnkPacket *pkt, s32 arg1, UnkRecord240 *rec);
s32 func_00349300(UnkPacket *pkt, s32 arg1);
s32 func_00349C20(UnkPacket *pkt, s32 arg1, u8 *ops);
s32 func_00343AF0(UnkPacket *pkt, UnkPacket *text);
s32 func_00343F60(UnkPacket *pkt, UnkPacket *text);
s32 func_00344110(UnkPacket *pkt);
s32 func_00344260(UnkPacket *pkt, UnkPacket *text);
s32 func_00345340(UnkPacket *pkt);
s32 func_00345390(UnkPacket *pkt);
void func_003453C0(UnkPacket *pkt, s32 arg1, u8 flags, s32 id);
void func_003455E0(UnkPacket *pkt, s32 arg1, u8 flags, s32 id, s32 pos);
void func_00349E60(UnkPacket *pkt, s32 x, s32 y, s32 w, s32 h);

}

/* The node's deleting destructor. */
#ifdef NON_MATCHING
UnkIntNode *func_00341B00(UnkIntNode *node, s32 flags) {
    if (node != NULL) {
        func_00341B60(node);
        node->value = 0;
        node->prev = 0;
        node->next = 0;
        if ((s16)flags > 0) {
            func_0014F780(node);
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00341B00);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00341B60);

/* The node's operator delete. */
void func_00341C20(void *p) {
    func_0014F780(p);
}

UnkIntList *func_00341C30(UnkIntList *list) {
    list->head = 0;
    list->count = 0;
    return list;
}

/* The list's deleting destructor. */
UnkIntList *func_00341C40(UnkIntList *list, s32 flags) {
    if (list != NULL) {
        if (list->head != NULL) {
            func_00341B00(list->head, 1);
            list->head = 0;
        }
        list->count = 0;
        if ((s16)flags > 0) {
            func_0014F780(list);
        }
    }
    return list;
}

/* Appends a node holding value. */
#ifdef NON_MATCHING
void func_00341CB0(UnkIntList *list, s32 value) {
    UnkIntNode *node = list->head;
    UnkIntNode *added;

    if (node != NULL) {
        while (node->next != NULL) {
            node = node->next;
        }
        added = (UnkIntNode *)func_0014F420(sizeof(UnkIntNode));
        if (added != NULL) {
            added->value = value;
            added->prev = 0;
            added->next = 0;
        }
        node->next = added;
        node->next->prev = node;
    } else {
        added = (UnkIntNode *)func_0014F420(sizeof(UnkIntNode));
        if (added != NULL) {
            added->value = value;
            added->prev = 0;
            added->next = 0;
        }
        list->head = added;
    }
    list->count++;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00341CB0);
#endif

/* The value of node index, or -1. */
#ifdef NON_MATCHING
s32 func_00341D70(UnkIntList *list, s32 index) {
    UnkIntNode *node = list->head;
    s32 i;

    for (i = 0; i < index; i++) {
        if (node == NULL) {
            return -1;
        }
        node = node->next;
    }
    if (node == NULL) {
        return -1;
    }
    return node->value;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00341D70);
#endif

void func_00341DC0(UnkPacket *pkt, u8 *arg1) {
    if (arg1[3] == 0) {
        func_0030B790(pkt, func_0030BEF0(D_004FDFD0->unk3884, 1, 1, 0));
    } else {
        func_0030B790(pkt, func_0030BEF0(D_004FDFD0->unk3884, 1, 2, 0));
    }
}

#ifdef NON_MATCHING
void func_00341E40(UnkPacket *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    s32 base;
    s32 i;

    s32 state;
    s32 value;

    func_00305E80(D_004FDFD0, D_004FDFD0->ids[side]);
    base = D_004FDFD0->sides[side]->base + D_0050A25C * 3;
    for (i = 0; i < 4; i++) {
        func_0030A320(pkt, base + 1 + i);
        state = D_00509930.slots[base + i].state;
        if (state == 0xFE || (state > 0 && state < 100)) {
            value = D_00509930.slots[base + i].unk07;
            if (value < 25) {
                pkt->data[pkt->writePos++] = value;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
            value = D_00509930.slots[base + i].unk38;
            if (value < 8) {
                pkt->data[pkt->writePos++] = value + 8;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
        } else {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0xF0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00341E40);
#endif

void func_00341FF0(UnkPacket *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    UnkBattleUnit *unit = func_00305E80(D_004FDFD0, D_004FDFD0->ids[side]);

    func_0030A2E0(pkt, (unit->unk1A2C << 8) / 32);
    func_0030A2E0(pkt, (unit->unk1A2E << 8) / 8);
}

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00342090);

void func_00342700(UnkPacket *pkt) {
    if (D_0048FF30 == 0) {
        func_0030A2E0(pkt, 0x40);
    } else {
        func_0030A2E0(pkt, 0x41);
    }
}

void func_00342740(UnkPacket *pkt) {
    func_0030A2E0(pkt, D_004FDFD0->cursor->index + 0x30);
}

void func_00342760(UnkPacket *pkt) {
    u8 index = D_004FDFD0->cursor->index;

    pkt->data[pkt->writePos++] = D_00424258[index];
    func_0030A2E0(pkt, index + 0x20);
}

void func_003427A0(UnkPacket *pkt) {
    func_0030A2E0(pkt, D_004FDFD0->cursor->index + 0x28);
}

#ifdef NON_MATCHING
void func_003427C0(UnkPacket *pkt) {
    UnkRecord240 *state = D_004FE0E4;

    if (state->info->owner != 0) {
        pkt->data[pkt->writePos++] = 0x24;
    } else {
        pkt->data[pkt->writePos++] = 0x22;
    }
    func_0030A2E0(pkt, state->info->unk08 * 0x1400 / state->unk138);
    func_0030A800(pkt, state->info->unk08, 4);
    func_0030A800(pkt, state->unk138, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_003427C0);
#endif

#ifdef NON_MATCHING
void func_00342890(UnkPacket *pkt) {
    UnkRecord240 *state = D_004FE0E0;

    if (state->info->owner != 0) {
        pkt->data[pkt->writePos++] = 0x24;
    } else {
        pkt->data[pkt->writePos++] = 0x22;
    }
    func_0030A2E0(pkt, state->info->unk08 * 0x1400 / state->unk138);
    func_0030A800(pkt, state->info->unk08, 4);
    func_0030A800(pkt, state->unk138, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00342890);
#endif

#ifdef NON_MATCHING
void func_00342960(UnkPacket *pkt) {
    s32 i;

    for (i = 0; i < 8; i++) {
        pkt->data[pkt->writePos++] = D_00424258[i];
        func_0030A800(pkt, D_004206D0[D_0048FF2E][i], 3);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00342960);
#endif

#ifdef NON_MATCHING
void func_003429F0(UnkPacket *pkt) {
    s32 i;

    for (i = 0; i < 8; i++) {
        pkt->data[pkt->writePos++] = D_00424258[i];
        func_0030A800(pkt, D_0041BE60[func_0036A5B0(D_005033A0, D_004FE920, D_004FE922)][i], 3);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_003429F0);
#endif

void func_00342A90(UnkPacket *pkt) {
    func_0030A320(pkt, D_004FE920);
    func_0030A320(pkt, D_004FE922);
}

void func_00342AD0(UnkPacket *pkt) {
    s32 player = D_0050323B == 0 ? 0 : 1;
    UnkRecord240 *rec;

    if (D_0050323B == 0) {
        rec = &D_004FEA30[func_0032E310(0, 0)];
    } else {
        rec = &D_004FEA30[func_0032E310(0x10, 0)];
    }
    pkt->data[pkt->writePos++] = D_00424258[rec->unk136];
    func_0030A800(pkt, D_004906BC[player][0], 3);
}

void func_00342BC0(UnkPacket *pkt) {
    func_0030A320(pkt, D_004906B6);
    func_0030A320(pkt, D_004906AA[0][0]);
    func_0030A320(pkt, D_004906B4);
}

void func_00342C10(UnkPacket *pkt) {
    func_0030A320(pkt, D_004906AA[D_0048FF30][0]);
}

#ifdef NON_MATCHING
void func_00342C40(UnkPacket *pkt, u8 *side) {
    UnkBattleSide *s = D_004FDFD0->sides[*side];
    u8 a[6] = {2, 3, 4, 5, 6, 14};
    u8 b[6] = {9, 10, 11, 12, 13, 15};
    u8 c[6] = {16, 18, 20, 22, 24, 26};
    u8 d[6] = {17, 19, 21, 23, 25, 27};
    s32 i;
    u8 prev;
    u8 next;

    if (s != NULL) {
        i = s->base;
        if (i == 0) {
            pkt->data[pkt->writePos++] = c[5];
            pkt->data[pkt->writePos++] = d[5];
            pkt->data[pkt->writePos++] = a[0];
            pkt->data[pkt->writePos++] = b[0];
            pkt->data[pkt->writePos++] = c[1];
            pkt->data[pkt->writePos++] = d[1];
        } else {
            prev = (i + 5) % 6;
            next = (i + 1) % 6;
            pkt->data[pkt->writePos++] = c[prev];
            pkt->data[pkt->writePos++] = d[prev];
            pkt->data[pkt->writePos++] = a[i];
            pkt->data[pkt->writePos++] = b[i];
            pkt->data[pkt->writePos++] = c[next];
            pkt->data[pkt->writePos++] = d[next];
        }
    } else {
        pkt->data[pkt->writePos++] = c[5];
        pkt->data[pkt->writePos++] = d[5];
        pkt->data[pkt->writePos++] = a[0];
        pkt->data[pkt->writePos++] = b[0];
        pkt->data[pkt->writePos++] = c[1];
        pkt->data[pkt->writePos++] = d[1];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00342C40);
#endif

#ifdef NON_MATCHING
void func_00342ED0(UnkPacket *pkt, u8 *side) {
    UnkBattleSide *s = D_004FDFD0->sides[*side];
    s32 i;

    if (s != NULL) {
        for (i = 0; i < 5; i++) {
            pkt->data[pkt->writePos++] = i + 2;
            if (i == s->base) {
                pkt->data[pkt->writePos++] = i + 9;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            pkt->data[pkt->writePos++] = i + 2;
            pkt->data[pkt->writePos++] = 0xF0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00342ED0);
#endif

void func_00343050(UnkPacket *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    UnkBattleUnit *unit = func_00305E80(D_004FDFD0, D_004FDFD0->ids[side]);

    if ((u16)func_003189D0(0x445, 2) == 3) {
        func_0030A2E0(pkt, 0xF24);
    } else {
        func_0030A2E0(pkt, 0xF22);
    }
    func_0030A2E0(pkt, ((unit->unk1A2C + 0x10) << 8) / 32);
    func_0030A2E0(pkt, ((unit->unk1A2E + 0x10) << 8) / 8);
    func_0030A2E0(pkt, ((unit->unk1A2C + 0x10) << 8) / 32);
    func_0030A2E0(pkt, unit->unk1A2E - 2);
    func_0030A2E0(pkt, ((unit->unk1A2C + 0x10) << 8) / 32);
}

void func_003431A0(UnkPacket *pkt) {
    u8 side = pkt->data[pkt->readPos++];

    func_00305E80(D_004FDFD0, D_004FDFD0->ids[side]);
    if ((u16)func_003189D0(0x445, 2) == 3) {
        func_0030A2E0(pkt, 0xF9E);
    } else {
        func_0030A2E0(pkt, 0xF9D);
    }
    if (func_00318890(0x490)) {
        if ((u16)func_003189D0(0x445, 2) == 3) {
            func_0030A2E0(pkt, 0x234);
            func_0030A2E0(pkt, 0x232);
            func_0030A2E0(pkt, 0x18);
        } else if ((u16)func_003189D0(0x445, 2) == 2) {
            func_0030A2E0(pkt, 0x233);
            func_0030A2E0(pkt, 0x232);
            func_0030A2E0(pkt, 0x18);
        } else {
            func_0030A2E0(pkt, 0x232);
            func_0030A2E0(pkt, 0x233);
            func_0030A2E0(pkt, 0xFFD0);
        }
    } else if ((u16)func_003189D0(0x445, 2) == 3) {
        func_0030A2E0(pkt, 0x234);
        func_0030A2E0(pkt, 0x200);
        func_0030A2E0(pkt, 0x18);
    } else if ((u16)func_003189D0(0x445, 2) == 2) {
        func_0030A2E0(pkt, 0x233);
        func_0030A2E0(pkt, 0x200);
        func_0030A2E0(pkt, 0x18);
    } else {
        func_0030A2E0(pkt, 0x200);
        func_0030A2E0(pkt, 0x233);
        func_0030A2E0(pkt, 0xFFD0);
    }
    if (D_0050A250 == 0) {
        func_0030A2E0(pkt, 0x201);
        func_0030A2E0(pkt, 0x18);
    } else if (D_0050A250 == 1) {
        func_0030A2E0(pkt, 0x202);
        func_0030A2E0(pkt, 0x18);
    } else {
        func_0030A2E0(pkt, 0x201);
        func_0030A2E0(pkt, 0xFFE8);
    }
    func_0030A2E0(pkt, D_0050A25C + 0x220);
    func_0030A2E0(pkt, 0x228);
    if (D_0050A25C == 0) {
        func_0030A2E0(pkt, 0xFFBC);
        func_0030A2E0(pkt, 0x44);
    } else if (D_0050A25C == 8) {
        func_0030A2E0(pkt, 0x44);
        func_0030A2E0(pkt, 0xFFBC);
    } else {
        func_0030A2E0(pkt, 0x44);
        func_0030A2E0(pkt, 0x44);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00343490);

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00343610);

#ifdef NON_MATCHING
s32 func_00343AF0(UnkPacket *pkt, UnkPacket *text) {
    void *mem = func_0014F420(0x1A64);
    void *font = mem;
    s32 len;
    u16 width;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x28);
    }
    if (D_0048FF30 == 0) {
        len = (u16)func_0030EBA0(font, D_00490680, 0);
        width = len < 0x74 ? 0x10 : (u16)(len - 0x64);
        func_0030A2E0(pkt, width * 16);
        func_0030A2E0(pkt, width + 0xA0);
        func_0030A2E0(pkt, width * 8 + 0x500);
        func_0030A2E0(pkt, 0x3F);
        func_0030B790(text, D_00490680);
        text->data[text->writePos++] = 0x1F;
    } else {
        func_0030A2E0(pkt, 0x100);
        func_0030A2E0(pkt, 0xB0);
        func_0030A2E0(pkt, 0x580);
        func_0030A2E0(pkt, 0x41);
    }
    func_0030C4F0(font, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00343AF0);
#endif

s32 func_00343C40(UnkPacket *pkt) {
    s32 index = D_004FDFD0->cursor->sindex;

    pkt->data[pkt->writePos++] = index + 8;
    return 1;
}

s32 func_00343C70(UnkPacket *pkt) {
    u8 index = D_004FDFD0->cursor->index;

    pkt->data[pkt->writePos++] = D_00424258[index];
    s32 offset = D_00424270[index];
    pkt->data[pkt->writePos++] = offset + 0x10;
    return 1;
}

s32 func_00343CE0(UnkPacket *pkt) {
    pkt->data[pkt->writePos++] = D_004FDFD0->cursor->index;
    return 1;
}

s32 func_00343D10(UnkPacket *pkt) {
    u8 index = D_004FDFD0->cursor2->index;

    if (index == 0) {
        pkt->data[pkt->writePos++] = 2;
    } else if (index == 5) {
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = 10;
        pkt->data[pkt->writePos++] = index + 11;
    }
    return 1;
}

s32 func_00343DB0(UnkPacket *pkt) {
    s32 value = D_004FDFD0->cursor2->value;

    pkt->data[pkt->writePos++] = value + D_0048FF28 * 5 - 5;
    return 1;
}

s32 func_00343E00(UnkPacket *pkt) {
    u16 value = D_004FDFD0->cursor2->value;

    if (func_00318890(value + D_0048FF28 * 5 + 0x31C) && (u16)func_003189D0(0x445, 2) == 0) {
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    pkt->data[pkt->writePos++] = value + 0x1E;
    return 1;
}

s32 func_00343EC0(UnkPacket *pkt) {
    if ((u16)func_003189D0(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = 5;
        pkt->data[pkt->writePos++] = 5;
    } else {
        pkt->data[pkt->writePos++] = 0x14;
        pkt->data[pkt->writePos++] = 0x14;
    }
    return 1;
}

s32 func_00343F60(UnkPacket *pkt, UnkPacket *text) {
    void *mem = func_0014F420(0x1A64);
    void *font = mem;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x28);
    }
    pkt->data[pkt->writePos++] = D_00424258[D_004906B9];
    pkt->data[pkt->writePos++] = D_00424260[D_004906B9];
    if ((u16)func_003189D0(0x445, 2) == 2) {
        func_0030A2E0(pkt, 0x98 - (u16)func_0030EBA0(font, D_00490680, 0) / 2);
        func_0030A2E0(pkt, 0x3F);
        func_0030B790(text, D_00490680);
        text->data[text->writePos++] = 0x1F;
    } else {
        func_0030A2E0(pkt, 0x98 - (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 1, 1, 0), 0) / 2);
        func_0030A2E0(pkt, 1);
    }
    func_0030C4F0(font, 1);
    return 1;
}

#ifdef NON_MATCHING
s32 func_00344110(UnkPacket *pkt) {
    s32 index = D_004FDFD0->cursor2->value % 5;
    s32 flag = index + D_0048FF28 * 5 - 5;

    if ((u16)func_003189D0(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = 5;
        pkt->data[pkt->writePos++] = 5;
    } else {
        if (func_00318890(flag + 0x321) && (u16)func_003189D0(0x445, 2) == 0) {
            pkt->data[pkt->writePos++] = 1;
        } else {
            pkt->data[pkt->writePos++] = 0;
        }
        pkt->data[pkt->writePos++] = index + 0x15;
        pkt->data[pkt->writePos++] = index + 0x15;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00344110);
#endif

#ifdef NON_MATCHING
s32 func_00344260(UnkPacket *pkt, UnkPacket *text) {
    UnkBattleCursor *cursor = D_004FDFD0->cursor2;
    void *mem = func_0014F420(0x1A64);
    void *font = mem;
    u8 card;
    UnkCardData *data;
    s32 width;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x28);
    }
    card = D_004242A0[(u8)(cursor->value % 5 + (D_0048FF28 * 5 - 5))];
    if ((u16)func_003189D0(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = D_00424258[D_0049070D];
        pkt->data[pkt->writePos++] = D_00424260[D_0049070D];
        func_0030A2E0(pkt, 0x98 - (u16)func_0030EBA0(font, D_004906D4, 0) / 2);
        func_0030A2E0(pkt, 0x3F);
        func_0030B790(text, D_004906D4);
        text->data[text->writePos++] = 0x1F;
    } else {
        data = func_0038C420(card);
        width = (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 1, card, 0), 0);
        pkt->data[pkt->writePos++] = D_00424258[data->unk06 & 0xF];
        pkt->data[pkt->writePos++] = D_00424260[data->unk06 & 0xF];
        func_0030A2E0(pkt, 0x98 - width / 2);
        func_0030A2E0(pkt, card);
    }
    func_0030C4F0(font, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00344260);
#endif

s32 func_003444D0(UnkPacket *pkt) {
    func_0030A2E0(pkt, 0x30);
    return 1;
}

s32 func_003444F0(UnkPacket *pkt) {
    func_0030A2E0(pkt, 0x13C);
    return 1;
}

s32 func_00344510(UnkPacket *pkt) {
    func_0030A2E0(pkt, 0x34);
    return 1;
}

s32 func_00344530(UnkPacket *pkt) {
    s32 n = D_004934D6;

    if (n < 6) {
        func_0030A2E0(pkt, n * 56 + 0x5C);
    } else {
        func_0030A2E0(pkt, 400);
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00344590);

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00344CB0);

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00345060);

s32 func_00345340(UnkPacket *pkt) {
    func_0030A380(pkt, 0x70, D_004906AA[D_0048FF30][0], 3);
    return 1;
}

s32 func_00345390(UnkPacket *pkt) {
    func_0030AC60(pkt, D_0048FF2F, 2);
    return 1;
}

/* Three marks from flags (bits 1/0, 3/2 or id 0x115, 5/4): 0x30 with 0x201, 0x39 with
 * 0x202, else 0x5C with 0xFFF0. */
void func_003453C0(UnkPacket *pkt, s32 arg1, u8 flags, s32 id) {
    if (flags & 2) {
        pkt->data[pkt->writePos++] = 0x30;
        func_0030A2E0(pkt, 0x201);
    } else if (flags & 1) {
        pkt->data[pkt->writePos++] = 0x39;
        func_0030A2E0(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        func_0030A2E0(pkt, 0xFFF0);
    }
    if ((u16)id == 0x115) {
        pkt->data[pkt->writePos++] = 0x5C;
        func_0030A2E0(pkt, 0xFFF0);
    } else if (flags & 8) {
        pkt->data[pkt->writePos++] = 0x30;
        func_0030A2E0(pkt, 0x201);
    } else if (flags & 4) {
        pkt->data[pkt->writePos++] = 0x39;
        func_0030A2E0(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        func_0030A2E0(pkt, 0xFFF0);
    }
    if (flags & 0x20) {
        pkt->data[pkt->writePos++] = 0x30;
        func_0030A2E0(pkt, 0x201);
    } else if (flags & 0x10) {
        pkt->data[pkt->writePos++] = 0x39;
        func_0030A2E0(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        func_0030A2E0(pkt, 0xFFF0);
    }
}

/* func_003453C0 with a position before the first mark. */
void func_003455E0(UnkPacket *pkt, s32 arg1, u8 flags, s32 id, s32 pos) {
    if (flags & 2) {
        pkt->data[pkt->writePos++] = 0x30;
        func_0030A2E0(pkt, pos);
        func_0030A2E0(pkt, 0x201);
    } else if (flags & 1) {
        pkt->data[pkt->writePos++] = 0x39;
        func_0030A2E0(pkt, pos);
        func_0030A2E0(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        func_0030A2E0(pkt, pos);
        func_0030A2E0(pkt, 0xFFF0);
    }
    if ((u16)id == 0x115) {
        pkt->data[pkt->writePos++] = 0x5C;
        func_0030A2E0(pkt, 0xFFF0);
    } else if (flags & 8) {
        pkt->data[pkt->writePos++] = 0x30;
        func_0030A2E0(pkt, 0x201);
    } else if (flags & 4) {
        pkt->data[pkt->writePos++] = 0x39;
        func_0030A2E0(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        func_0030A2E0(pkt, 0xFFF0);
    }
    if (flags & 0x20) {
        pkt->data[pkt->writePos++] = 0x30;
        func_0030A2E0(pkt, 0x201);
    } else if (flags & 0x10) {
        pkt->data[pkt->writePos++] = 0x39;
        func_0030A2E0(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        func_0030A2E0(pkt, 0xFFF0);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00345820);

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_003471F0);

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00347920);

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00347F70);

/* A box around text 2 of the message table, centred on the 640-pixel screen. */
#ifdef NON_MATCHING
s32 func_00349090(UnkPacket *pkt) {
    void *mem = func_0014F420(0x1A64);
    void *font = mem;
    s32 width;
    s32 x;
    s32 n;
    s32 middle;
    s32 right;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x100, 0x20);
    }
    width = (func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 2, 0, 0), 0) + 7) / 8 * 8;
    x = 0x140 - (width + 0x20) / 2;
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, 0);
    func_0030A2E0(pkt, x + 0x10);
    func_0030A2E0(pkt, 0);
    n = width / 8;
    middle = n << 8;
    func_0030A2E0(pkt, middle);
    right = x + 0x10 + width;
    func_0030A2E0(pkt, right);
    func_0030A2E0(pkt, 0);
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, 0x10);
    func_0030A2E0(pkt, 0x400);
    func_0030A2E0(pkt, right);
    func_0030A2E0(pkt, 0x10);
    func_0030A2E0(pkt, 0x400);
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, 0x30);
    func_0030A2E0(pkt, x + 0x10);
    func_0030A2E0(pkt, 0x30);
    func_0030A2E0(pkt, middle);
    func_0030A2E0(pkt, right);
    func_0030A2E0(pkt, 0x30);
    func_0030A2E0(pkt, x + 8);
    func_0030A2E0(pkt, 8);
    func_0030A2E0(pkt, (n + 2) << 8);
    func_0030A2E0(pkt, 0x600);
    func_0030A2E0(pkt, x + 0x10);
    func_0030A2E0(pkt, 8);
    pkt->data[pkt->writePos++] = 2;
    func_0030A2E0(pkt, 0);
    func_0030C4F0(font, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349090);
#endif

/* Card 0x115's name has one message per side and rank (level below 3, 6, 8 or above). */
#ifdef NON_MATCHING
s32 func_00349300(UnkPacket *pkt, s32 arg1) {
    UnkRecord240 *rec = &D_004FEA30[func_0032E310(0xFE, 0)];
    UnkBattleInfo *info = rec->info;
    u16 text = info->id;
    void *mem;
    void *font;
    s32 level;
    u8 rank;
    s32 width;

    if (info->id == 0x115) {
        level = info->level;
        if (level < 3) {
            rank = 0;
        } else if (level < 6) {
            rank = 1;
        } else if (level < 8) {
            rank = 2;
        } else {
            rank = 3;
        }
        text = rank + (rec->unk136 * 4 + 0x136);
    }
    mem = func_0014F420(0x1A64);
    font = mem;
    if (mem != NULL) {
        font = func_0030C410(mem, 0x100, 0x20);
    }
    pkt->data[pkt->writePos++] = 0;
    width = func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 2, text, 0), 0);
    if (text == 0x1E || text == 0x21) {
        func_0030A2E0(pkt, (width << 8) / 8);
    } else {
        func_0030A2E0(pkt, ((width + 8) << 8) / 8);
    }
    func_0030A2E0(pkt, (width << 8) / 8);
    func_0030A2E0(pkt, width + 8);
    func_0030A2E0(pkt, width);
    func_00347920(pkt, arg1, rec);
    func_0030C4F0(font, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349300);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349500);

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349960);

/* Script opcode: a box of the operands' size (rounded up to 8) centred on the screen. */
#ifdef NON_MATCHING
s32 func_00349C20(UnkPacket *pkt, s32 arg1, u8 *ops) {
    u8 kind = ops[0];
    u16 text = ops[2] << 8 | ops[1];
    s32 width = ((ops[4] << 8 | ops[3]) + 7) / 8 * 8;
    s32 height = ((ops[6] << 8 | ops[5]) + 7) / 8 * 8;
    s32 x = 0x140 - width / 2;
    u16 dx = ops[8] << 8 | ops[7];
    s32 y = (u16)(ops[10] << 8 | ops[9]);
    s32 columns;

    if (ops[11] == 0) {
        pkt->data[pkt->writePos++] = 0x9D;
    } else {
        pkt->data[pkt->writePos++] = 0x9E;
    }
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, 0);
    columns = width / 8 << 8;
    func_0030A2E0(pkt, columns);
    func_0030A2E0(pkt, height / 8 << 8);
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, 0);
    func_0030A2E0(pkt, columns);
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, height - 8);
    func_0030A2E0(pkt, columns);
    func_0030A2E0(pkt, x + dx);
    func_0030A2E0(pkt, y);
    pkt->data[pkt->writePos++] = kind;
    func_0030A2E0(pkt, text);
    D_0048FD9C += 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349C20);
#endif

/* A 16-pixel-cornered box at (x, y), w by h: its corners, edges and middle. */
#ifdef NON_MATCHING
void func_00349E60(UnkPacket *pkt, s32 x, s32 y, s32 w, s32 h) {
    s32 right;
    s32 width;
    s32 height;
    s32 bottom;

    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, y);
    func_0030A2E0(pkt, x + 0x10);
    func_0030A2E0(pkt, y);
    width = (w - 0x20) / 8 << 8;
    func_0030A2E0(pkt, width);
    right = x + w - 0x10;
    func_0030A2E0(pkt, right);
    func_0030A2E0(pkt, y);
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, y + 0x10);
    height = (h - 0x20) / 8 << 8;
    func_0030A2E0(pkt, height);
    func_0030A2E0(pkt, right);
    func_0030A2E0(pkt, y + 0x10);
    func_0030A2E0(pkt, height);
    func_0030A2E0(pkt, x);
    bottom = y + h - 0x10;
    func_0030A2E0(pkt, bottom);
    func_0030A2E0(pkt, x + 0x10);
    func_0030A2E0(pkt, bottom);
    func_0030A2E0(pkt, width);
    func_0030A2E0(pkt, right);
    func_0030A2E0(pkt, bottom);
    func_0030A2E0(pkt, x + 8);
    func_0030A2E0(pkt, y + 8);
    func_0030A2E0(pkt, (w - 0x10) / 8 << 8);
    func_0030A2E0(pkt, (h - 0x10) / 8 << 8);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349E60);
#endif
