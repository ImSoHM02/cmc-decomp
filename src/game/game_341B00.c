#include "common.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/cardman.h"
#include "game/layer2d.h"

/* Battle-screen file: an int list (func_00341B00-func_00341D70), then the builders of the
 * command packets the battle screens send (func_00341DC0 on). A packet is a text buffer
 * (UnkTextBuf, game/message.h): a byte stream with a read position at 0x00 and a write
 * position at 0x04; func_0030A2E0 (a u16),
 * func_0030A320 (a number) and func_0030A800 (a value of n digits) append to it.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {
/* The battle menu's entries (bits) and their count, the selected actor and the side to play,
 * under the split's names. */
extern u16 D_00503378;
extern u8 D_00503370;
extern u8 D_0050323B;
extern u8 D_0050323C;
extern u8 D_0048FF30;
extern UnkPlayer D_004906A8[];

UnkUnit *func_0031C120(UnkUnit *unit, UnkUnit *other);
UnkUnit *func_0031C370(UnkUnit *unit, s32 flags);
s32 func_003270B0(void);
void func_00393C50(void);
s32 func_003919D0(UnkActor *actor);
s32 func_00393540(UnkActor *actor);
}
/* A node of the int list: the value, then the previous and next nodes. */
typedef struct UnkIntNode {
    /* 0x00 */ s32 value;
    /* 0x04 */ struct UnkIntNode *prev;
    /* 0x08 */ struct UnkIntNode *next;
} UnkIntNode;

/* The int list (UnkIntList) is in game/actor.h. */

/* What func_0038C420 returns for a card number. */
typedef struct UnkCardData {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u8 unk06;
} UnkCardData;

extern "C" {
/* Message functions declared per unit (game/message.h says why); the definitions take s32. */
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, u16 n, s32 *size);
/* View: game_309F50 defines it with an s32 value (protos1 ruling). */
void func_0030A2E0(UnkTextBuf *buf, u16 value);

/* The text window of an object of the manager. */
UnkTextWindow *func_00305E80(UnkBattleMgr *mgr, UnkBattleObj *obj);

extern const u8 D_0041BE60[][8];
extern const u8 D_004206D0[][8];
extern const u8 D_00424258[];
extern const u8 D_00424260[];
extern const u8 D_004242A0[];
extern const s8 D_00424270[];
extern u8 D_00490680[];
/* Members of the 0x54-byte player records at D_004906A8, under the split's names. */
extern u16 D_004FE920;
extern u16 D_004FE922;
extern void *D_005033A0;

void *func_0014F420(u32 size);
void func_0014F780(void *p);
s32 func_00318890(u16 flag);
s32 func_003189D0(u16 start, u16 count);
s32 func_0032E310(s32 arg0, s32 arg1);
UnkCardData *func_0038C420(u8 card);
s32 func_0036A5B0(void *arg0, u16 arg1, u16 arg2);

UnkIntNode *func_00341B00(UnkIntNode *node, s32 flags);
void func_00341B60(UnkIntNode *node);
void func_00341C20(void *p);
UnkIntList *__ct__10UnkIntListFv(UnkIntList *list);
UnkIntList *__dt__10UnkIntListFv(UnkIntList *list, s32 flags);
void func_00341CB0(UnkIntList *list, s32 value);
s32 func_00341D70(UnkIntList *list, s32 index);
void func_00341DC0(UnkTextBuf *pkt, u8 *arg1);
void func_00341E40(UnkTextBuf *pkt);
void func_00341FF0(UnkTextBuf *pkt);
void func_00342700(UnkTextBuf *pkt);
void func_00342740(UnkTextBuf *pkt);
void func_00342760(UnkTextBuf *pkt);
void func_003427A0(UnkTextBuf *pkt);
void func_003427C0(UnkTextBuf *pkt);
void func_00342890(UnkTextBuf *pkt);
void func_00342960(UnkTextBuf *pkt);
void func_003429F0(UnkTextBuf *pkt);
void func_00342A90(UnkTextBuf *pkt);
void func_00342AD0(UnkTextBuf *pkt);
void func_00342BC0(UnkTextBuf *pkt);
void func_00342C10(UnkTextBuf *pkt);
s32 func_00343C40(UnkTextBuf *pkt);
s32 func_00343C70(UnkTextBuf *pkt);
s32 func_00343CE0(UnkTextBuf *pkt);
s32 func_00343D10(UnkTextBuf *pkt);
s32 func_00343DB0(UnkTextBuf *pkt);
s32 func_00343E00(UnkTextBuf *pkt);
s32 func_00343EC0(UnkTextBuf *pkt);
s32 func_003444D0(UnkTextBuf *pkt);
s32 func_003444F0(UnkTextBuf *pkt);
s32 func_00344510(UnkTextBuf *pkt);
s32 func_00344530(UnkTextBuf *pkt);
void func_00342C40(UnkTextBuf *pkt, u8 *side);
void func_00342ED0(UnkTextBuf *pkt, u8 *side);
void func_00343050(UnkTextBuf *pkt);
void func_003431A0(UnkTextBuf *pkt);
s32 func_00349090(UnkTextBuf *pkt);
void func_00347920(UnkTextBuf *pkt, s32 arg1, UnkActor *rec);
s32 func_00349300(UnkTextBuf *pkt, s32 arg1);
s32 func_00349960(UnkTextBuf *pkt, s32 arg1, u8 *ops);
s32 func_00349C20(UnkTextBuf *pkt, s32 arg1, u8 *ops);
s32 func_00343AF0(UnkTextBuf *pkt, UnkTextBuf *text);
s32 func_00343F60(UnkTextBuf *pkt, UnkTextBuf *text);
s32 func_00344110(UnkTextBuf *pkt);
s32 func_00344260(UnkTextBuf *pkt, UnkTextBuf *text);
s32 func_00345340(UnkTextBuf *pkt);
s32 func_00345390(UnkTextBuf *pkt);
void func_003453C0(UnkTextBuf *pkt, s32 arg1, u8 flags, s32 id);
void func_003455E0(UnkTextBuf *pkt, s32 arg1, u8 flags, s32 id, s32 pos);
void func_00349E60(UnkTextBuf *pkt, s32 x, s32 y, s32 w, s32 h);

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

UnkIntList *__ct__10UnkIntListFv(UnkIntList *list) {
    list->head = 0;
    list->count = 0;
    return list;
}

/* The list's deleting destructor. */
UnkIntList *__dt__10UnkIntListFv(UnkIntList *list, s32 flags) {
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

void func_00341DC0(UnkTextBuf *pkt, u8 *arg1) {
    if (arg1[3] == 0) {
        func_0030B790(pkt, func_0030BEF0(D_004FDFD0->msgs, 1, 1, 0));
    } else {
        func_0030B790(pkt, func_0030BEF0(D_004FDFD0->msgs, 1, 2, 0));
    }
}

#ifdef NON_MATCHING
void func_00341E40(UnkTextBuf *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    s32 base;
    s32 i;

    s32 state;
    s32 value;

    func_00305E80(D_004FDFD0, D_004FDFD0->objs[side]);
    base = D_004FDFD0->sides[side]->base + D_0050A250.saveSlot * 3;
    for (i = 0; i < 4; i++) {
        func_0030A320(pkt, base + 1 + i);
        state = D_00509930.entries[base + i].round;
        if (state == 0xFE || (state > 0 && state < 100)) {
            value = D_00509930.entries[base + i].unk0B[4];
            if (value < 25) {
                pkt->data[pkt->writePos++] = value;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
            value = D_00509930.entries[base + i].unk40;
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

void func_00341FF0(UnkTextBuf *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    UnkTextWindow *unit = func_00305E80(D_004FDFD0, D_004FDFD0->objs[side]);

    func_0030A2E0(pkt, (unit->width << 8) / 32);
    func_0030A2E0(pkt, (unit->height << 8) / 8);
}

/* Builds the selected actor's command menu packet: the entries the actor allows (bits of
 * D_00503378, counted in D_00503370), the window size from the count, one byte per entry
 * (0x13-0x17, 0xA5, 0xA6, 0x61) and 0xF0 up to eight. */
extern "C" void func_00342090(UnkTextBuf *pkt) {
    UnkUnit unit;
    UnkActor *actor;
    UnkActorInfo *info;
    u8 notMine;
    u8 over;
    s32 i;

    func_0031C120(&unit, D_004FE0D0->units[0x2D]);
    actor = &D_004FEA30[D_0050323B];
    over = 0;
    notMine = D_0048FF30 == actor->info->owner ? 0 : 1;
    D_00503378 = 0;
    D_00503370 = 0;
    func_003270B0();
    info = actor->info;
    if ((u16)actor->unk140 > D_004906A8[info->owner].unk00) {
        over = 1;
    }
    if (notMine != 0 || info->bits11.bit0) {
        D_00503378 |= 0x100;
        D_00503370++;
    } else if (info->bits10.bit3 == 1) {
        if (!info->bits11.bit1 && over == 0) {
            D_0050323C = 0;
            D_00503378 |= 4;
            D_00503370++;
        }
        D_00503378 |= 0x100;
        D_00503370++;
    } else {
        func_00393C50();
        info = actor->info;
        if (!info->bits11.bit1 && over == 0) {
            D_0050323C = 0;
            D_00503378 |= 8;
            D_00503370++;
        }
        if (actor->bits155.bit0 && over == 0 && actor->info->fields11b.kind != 3 && D_0050323B != 0 &&
            D_0050323B != 0x10) {
            D_00503378 |= 0x10;
            D_00503370++;
        }
        info = actor->info;
        if (!info->bits11.bit1 && info->fields11b.kind != 3 && func_003919D0(actor)) {
            D_00503378 |= 0x20;
            D_00503370++;
        }
        info = actor->info;
        if (!info->bits11.bit1 && info->fields11b.kind != 3 && over == 0 &&
            func_00393540(actor)) {
            D_00503378 |= 0x40;
            D_00503370++;
        }
        info = actor->info;
        if (!info->bits11.bit1 && info->fields11b.kind != 3 && actor->bits134.bit7) {
            D_00503378 |= 0x80;
            D_00503370++;
        }
        info = actor->info;
        if (!info->bits11.bit1) {
            D_00503378 |= 0x100;
            D_00503370++;
        }
        info = actor->info;
        if (info->bits11.bit1 == 1 || func_00318890(0x404)) {
            D_00503378 |= 0x400;
            D_00503370++;
        }
    }
    func_0030A2E0(pkt, D_00503370 * 0x300 - 0x200);
    func_0030A2E0(pkt, D_00503370 * 0x300 - 0x200);
    func_0030A2E0(pkt, D_00503370 * 0x18);
    func_0030A2E0(pkt, D_00503370 * 0x18);
    func_0030A2E0(pkt, D_00503370 * 0x18);
    func_0030A2E0(pkt, D_00503370 * 0x300);
    if (D_00503378 & 4) {
        pkt->data[pkt->writePos++] = 0x13;
    }
    if (D_00503378 & 8) {
        pkt->data[pkt->writePos++] = 0x14;
    }
    if (D_00503378 & 0x10) {
        pkt->data[pkt->writePos++] = 0x15;
    }
    if (D_00503378 & 0x20) {
        pkt->data[pkt->writePos++] = 0x16;
    }
    if (D_00503378 & 0x40) {
        pkt->data[pkt->writePos++] = 0xA6;
    }
    if (D_00503378 & 0x80) {
        pkt->data[pkt->writePos++] = 0xA5;
    }
    if (D_00503378 & 0x100) {
        pkt->data[pkt->writePos++] = 0x17;
    }
    if (D_00503378 & 0x400) {
        pkt->data[pkt->writePos++] = 0x61;
    }
    for (i = D_00503370; i < 8; i++) {
        pkt->data[pkt->writePos++] = 0xF0;
    }
    func_0031C370(&unit, 0);
}

void func_00342700(UnkTextBuf *pkt) {
    if (D_0048FDE0.vars.side == 0) {
        func_0030A2E0(pkt, 0x40);
    } else {
        func_0030A2E0(pkt, 0x41);
    }
}

void func_00342740(UnkTextBuf *pkt) {
    func_0030A2E0(pkt, D_004FDFD0->cursor->index + 0x30);
}

void func_00342760(UnkTextBuf *pkt) {
    u8 index = D_004FDFD0->cursor->index;

    pkt->data[pkt->writePos++] = D_00424258[index];
    func_0030A2E0(pkt, index + 0x20);
}

void func_003427A0(UnkTextBuf *pkt) {
    func_0030A2E0(pkt, D_004FDFD0->cursor->index + 0x28);
}

void func_003427C0(UnkTextBuf *pkt) {
    UnkActor *state = D_004FE0E0.target;

    if (state->info->owner != 0) {
        pkt->data[pkt->writePos++] = 0x24;
    } else {
        pkt->data[pkt->writePos++] = 0x22;
    }
    func_0030A2E0(pkt, state->info->unk08 * 0x1400 / state->unk138);
    func_0030A800(pkt, state->info->unk08, 4);
    func_0030A800(pkt, state->unk138, 4);
}

void func_00342890(UnkTextBuf *pkt) {
    UnkActor *state = D_004FE0E0.attacker;

    if (state->info->owner != 0) {
        pkt->data[pkt->writePos++] = 0x24;
    } else {
        pkt->data[pkt->writePos++] = 0x22;
    }
    func_0030A2E0(pkt, state->info->unk08 * 0x1400 / state->unk138);
    func_0030A800(pkt, state->info->unk08, 4);
    func_0030A800(pkt, state->unk138, 4);
}

void func_00342960(UnkTextBuf *pkt) {
    s32 i;

    for (i = 0; i < 8; i++) {
        pkt->data[pkt->writePos++] = D_00424258[i];
        func_0030A800(pkt, D_004206D0[D_0048FDE0.vars.unk14E][i], 3);
    }
}

#ifdef NON_MATCHING
void func_003429F0(UnkTextBuf *pkt) {
    s32 i;

    for (i = 0; i < 8; i++) {
        pkt->data[pkt->writePos++] = D_00424258[i];
        func_0030A800(pkt, D_0041BE60[func_0036A5B0(D_005033A0, D_004FE920, D_004FE922)][i], 3);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_003429F0);
#endif

void func_00342A90(UnkTextBuf *pkt) {
    func_0030A320(pkt, D_004FE920);
    func_0030A320(pkt, D_004FE922);
}

void func_00342AD0(UnkTextBuf *pkt) {
    s32 player = D_00503230.current == 0 ? 0 : 1;
    UnkActor *rec;

    if (D_00503230.current == 0) {
        rec = &D_004FEA30[func_0032E310(0, 0)];
    } else {
        rec = &D_004FEA30[func_0032E310(0x10, 0)];
    }
    pkt->data[pkt->writePos++] = D_00424258[rec->unk136];
    func_0030A800(pkt, D_0048FDE0.players[player].unk14, 3);
}

void func_00342BC0(UnkTextBuf *pkt) {
    func_0030A320(pkt, D_0048FDE0.players[0].unk0E);
    func_0030A320(pkt, D_0048FDE0.players[0].unk02);
    func_0030A320(pkt, D_0048FDE0.players[0].unk0C);
}

void func_00342C10(UnkTextBuf *pkt) {
    func_0030A320(pkt, D_0048FDE0.players[D_0048FDE0.vars.side].unk02);
}

#ifdef NON_MATCHING
void func_00342C40(UnkTextBuf *pkt, u8 *side) {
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
void func_00342ED0(UnkTextBuf *pkt, u8 *side) {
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

void func_00343050(UnkTextBuf *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    UnkTextWindow *unit = func_00305E80(D_004FDFD0, D_004FDFD0->objs[side]);

    if ((u16)func_003189D0(0x445, 2) == 3) {
        func_0030A2E0(pkt, 0xF24);
    } else {
        func_0030A2E0(pkt, 0xF22);
    }
    func_0030A2E0(pkt, ((unit->width + 0x10) << 8) / 32);
    func_0030A2E0(pkt, ((unit->height + 0x10) << 8) / 8);
    func_0030A2E0(pkt, ((unit->width + 0x10) << 8) / 32);
    func_0030A2E0(pkt, unit->height - 2);
    func_0030A2E0(pkt, ((unit->width + 0x10) << 8) / 32);
}

void func_003431A0(UnkTextBuf *pkt) {
    u8 side = pkt->data[pkt->readPos++];

    func_00305E80(D_004FDFD0, D_004FDFD0->objs[side]);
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
    if (D_0050A250.port == 0) {
        func_0030A2E0(pkt, 0x201);
        func_0030A2E0(pkt, 0x18);
    } else if (D_0050A250.port == 1) {
        func_0030A2E0(pkt, 0x202);
        func_0030A2E0(pkt, 0x18);
    } else {
        func_0030A2E0(pkt, 0x201);
        func_0030A2E0(pkt, 0xFFE8);
    }
    func_0030A2E0(pkt, D_0050A250.saveSlot + 0x220);
    func_0030A2E0(pkt, 0x228);
    if (D_0050A250.saveSlot == 0) {
        func_0030A2E0(pkt, 0xFFBC);
        func_0030A2E0(pkt, 0x44);
    } else if (D_0050A250.saveSlot == 8) {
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
s32 func_00343AF0(UnkTextBuf *pkt, UnkTextBuf *text) {
    UnkTextWindow *mem = (UnkTextWindow *)func_0014F420(0x1A64);
    UnkTextWindow *font = mem;
    s32 len;
    u16 width;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x28);
    }
    if (D_0048FDE0.vars.side == 0) {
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

s32 func_00343C40(UnkTextBuf *pkt) {
    s32 index = D_004FDFD0->cursor->sindex;

    pkt->data[pkt->writePos++] = index + 8;
    return 1;
}

s32 func_00343C70(UnkTextBuf *pkt) {
    u8 index = D_004FDFD0->cursor->index;

    pkt->data[pkt->writePos++] = D_00424258[index];
    s32 offset = D_00424270[index];
    pkt->data[pkt->writePos++] = offset + 0x10;
    return 1;
}

s32 func_00343CE0(UnkTextBuf *pkt) {
    pkt->data[pkt->writePos++] = D_004FDFD0->cursor->index;
    return 1;
}

s32 func_00343D10(UnkTextBuf *pkt) {
    s32 index = D_004FDFD0->cursor2->index;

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

s32 func_00343DB0(UnkTextBuf *pkt) {
    s32 value = D_004FDFD0->cursor2->value;

    pkt->data[pkt->writePos++] = value + D_0048FDE0.vars.stage * 5 - 5;
    return 1;
}

s32 func_00343E00(UnkTextBuf *pkt) {
    u16 value = D_004FDFD0->cursor2->value;

    if (func_00318890(value + D_0048FDE0.vars.stage * 5 + 0x31C) && (u16)func_003189D0(0x445, 2) == 0) {
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    pkt->data[pkt->writePos++] = value + 0x1E;
    return 1;
}

s32 func_00343EC0(UnkTextBuf *pkt) {
    if ((u16)func_003189D0(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = 5;
        pkt->data[pkt->writePos++] = 5;
    } else {
        pkt->data[pkt->writePos++] = 0x14;
        pkt->data[pkt->writePos++] = 0x14;
    }
    return 1;
}

s32 func_00343F60(UnkTextBuf *pkt, UnkTextBuf *text) {
    UnkTextWindow *mem = (UnkTextWindow *)func_0014F420(0x1A64);
    UnkTextWindow *font = mem;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x28);
    }
    pkt->data[pkt->writePos++] = D_00424258[D_0048FDE0.players[0].unk11];
    pkt->data[pkt->writePos++] = D_00424260[D_0048FDE0.players[0].unk11];
    if ((u16)func_003189D0(0x445, 2) == 2) {
        func_0030A2E0(pkt, 0x98 - (u16)func_0030EBA0(font, D_00490680, 0) / 2);
        func_0030A2E0(pkt, 0x3F);
        func_0030B790(text, D_00490680);
        text->data[text->writePos++] = 0x1F;
    } else {
        func_0030A2E0(pkt, 0x98 - (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->msgs, 1, 1, 0), 0) / 2);
        func_0030A2E0(pkt, 1);
    }
    func_0030C4F0(font, 1);
    return 1;
}

s32 func_00344110(UnkTextBuf *pkt) {
    s32 index = D_004FDFD0->cursor2->value % 5;
    s32 flag = index + D_0048FDE0.vars.stage * 5 - 5;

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

#ifdef NON_MATCHING
s32 func_00344260(UnkTextBuf *pkt, UnkTextBuf *text) {
    UnkBattleCursor *cursor = D_004FDFD0->cursor2;
    UnkTextWindow *mem = (UnkTextWindow *)func_0014F420(0x1A64);
    UnkTextWindow *font = mem;
    u8 card;
    UnkCardData *data;
    s32 width;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x28);
    }
    card = D_004242A0[(u8)(cursor->value % 5 + (D_0048FDE0.vars.stage * 5 - 5))];
    if ((u16)func_003189D0(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = D_00424258[D_0048FDE0.players[1].unk11];
        pkt->data[pkt->writePos++] = D_00424260[D_0048FDE0.players[1].unk11];
        func_0030A2E0(pkt, 0x98 - (u16)func_0030EBA0(font, D_0048FDE0.players[0].unk2C, 0) / 2);
        func_0030A2E0(pkt, 0x3F);
        func_0030B790(text, D_0048FDE0.players[0].unk2C);
        text->data[text->writePos++] = 0x1F;
    } else {
        data = func_0038C420(card);
        width = (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->msgs, 1, card, 0), 0);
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

s32 func_003444D0(UnkTextBuf *pkt) {
    func_0030A2E0(pkt, 0x30);
    return 1;
}

s32 func_003444F0(UnkTextBuf *pkt) {
    func_0030A2E0(pkt, 0x13C);
    return 1;
}

s32 func_00344510(UnkTextBuf *pkt) {
    func_0030A2E0(pkt, 0x34);
    return 1;
}

s32 func_00344530(UnkTextBuf *pkt) {
    s32 n = D_004934C8.menu.countByte;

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

s32 func_00345340(UnkTextBuf *pkt) {
    func_0030A380(pkt, 0x70, D_0048FDE0.players[D_0048FDE0.vars.side].unk02, 3);
    return 1;
}

s32 func_00345390(UnkTextBuf *pkt) {
    func_0030AC60(pkt, D_0048FDE0.vars.round, 2);
    return 1;
}

/* Three marks from flags (bits 1/0, 3/2 or id 0x115, 5/4): 0x30 with 0x201, 0x39 with
 * 0x202, else 0x5C with 0xFFF0. */
void func_003453C0(UnkTextBuf *pkt, s32 arg1, u8 flags, s32 id) {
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
void func_003455E0(UnkTextBuf *pkt, s32 arg1, u8 flags, s32 id, s32 pos) {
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
s32 func_00349090(UnkTextBuf *pkt) {
    UnkTextWindow *mem = (UnkTextWindow *)func_0014F420(0x1A64);
    UnkTextWindow *font = mem;
    s32 width;
    s32 x;
    s32 n;
    s32 middle;
    s32 right;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x100, 0x20);
    }
    width = (func_0030EBA0(font, func_0030BEF0(D_004FDFD0->msgs, 2, 0, 0), 0) + 7) / 8 * 8;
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
s32 func_00349300(UnkTextBuf *pkt, s32 arg1) {
    s32 width;
    s32 text;
    UnkActor *rec = &D_004FEA30[func_0032E310(0xFE, 0)];
    UnkTextWindow *mem;
    UnkTextWindow *font;

    text = Actor_cardRecordId(rec);
    mem = (UnkTextWindow *)func_0014F420(0x1A64);
    font = mem;
    if (mem != NULL) {
        font = func_0030C410(mem, 0x100, 0x20);
    }
    pkt->data[pkt->writePos++] = 0;
    width = func_0030EBA0(font, func_0030BEF0(D_004FDFD0->msgs, 2, text, 0), 0);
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

INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349500);

#ifdef NON_MATCHING
/* Script opcode: a framed box of the operands' size (rounded up to 8) centred on the screen,
 * with a 16-pixel border, then the operands' kind byte and text number. */
s32 func_00349960(UnkTextBuf *pkt, s32 arg1, u8 *ops) {
    u8 kind = ops[0];
    u16 text = ops[2] << 8 | ops[1];
    s32 width = ((ops[4] << 8 | ops[3]) + 7) / 8 * 8;
    s32 height = ((ops[6] << 8 | ops[5]) + 7) / 8 * 8;
    s32 x = 0x140 - (width + 0x20) / 2;
    s32 columns;
    s32 rows;

    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, 0);
    func_0030A2E0(pkt, x + 0x10);
    func_0030A2E0(pkt, 0);
    columns = width / 8;
    func_0030A2E0(pkt, columns << 8);
    width = x + 0x10 + width;
    func_0030A2E0(pkt, width);
    func_0030A2E0(pkt, 0);
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, 0x10);
    rows = height / 8;
    func_0030A2E0(pkt, rows << 8);
    func_0030A2E0(pkt, width);
    func_0030A2E0(pkt, 0x10);
    func_0030A2E0(pkt, rows << 8);
    func_0030A2E0(pkt, x);
    func_0030A2E0(pkt, height + 0x10);
    func_0030A2E0(pkt, x + 0x10);
    func_0030A2E0(pkt, height + 0x10);
    func_0030A2E0(pkt, columns << 8);
    func_0030A2E0(pkt, width);
    func_0030A2E0(pkt, height + 0x10);
    func_0030A2E0(pkt, x + 8);
    func_0030A2E0(pkt, 8);
    func_0030A2E0(pkt, (columns + 2) << 8);
    func_0030A2E0(pkt, (rows + 2) << 8);
    func_0030A2E0(pkt, x + 0x10);
    func_0030A2E0(pkt, 8);
    pkt->data[pkt->writePos++] = kind;
    func_0030A2E0(pkt, text);
    D_0048FD40.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349960);
#endif

/* Script opcode: a box of the operands' size (rounded up to 8) centred on the screen. */
#ifdef NON_MATCHING
s32 func_00349C20(UnkTextBuf *pkt, s32 arg1, u8 *ops) {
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
    D_0048FD40.pos += 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00349C20);
#endif

/* A 16-pixel-cornered box at (x, y), w by h: its corners, edges and middle. */
#ifdef NON_MATCHING
void func_00349E60(UnkTextBuf *pkt, s32 x, s32 y, s32 w, s32 h) {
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
