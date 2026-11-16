#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"
#include "game/shop.h"
#include <math.h>
#include <string.h>
#include "alchemy/igAABox.h"

/* The ray probe state at D_00505628. */
typedef struct UnkRayProbe {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ u8 hit;
    /* 0x05 */ char pad05[3];
    /* 0x08 */ s32 unk08;
    /* 0x0C */ char pad0C[0x18];
    /* 0x24 */ igVec3f origin;
    /* 0x30 */ igVec3f direction;
    /* 0x3C */ f32 length;
    /* 0x40 */ igVec3f unit;
    /* 0x4C */ f32 unk4C;
} UnkRayProbe;
extern "C" UnkRayProbe *D_00505628;
extern "C" void func_00317B10(void *node, s32 arg1, s32 arg2, igMatrix44f *matrix, s32 arg4);
extern "C" {
/* The 32 entries of D_005053B0 (bit 0 used, bit 1 done), followed by the u16 D_005055B0. */
typedef struct UnkWaitEntry {
    /* 0x0 */ u16 flags;
    /* 0x2 */ u8 id;   /* func_003AD6D0: the attack's id less 0x12D */
    /* 0x3 */ u8 cellX; /* the field cell it waits on */
    /* 0x4 */ u8 cellZ;
    /* 0x5 */ char pad5[3];
    /* 0x8 */ u8 *code; /* where the script waits */
    /* 0xC */ s32 unkC;
} UnkWaitEntry;
extern UnkWaitEntry D_005053B0[32];
extern u16 D_005055B0;
}

/* Event-script opcode handlers: most are stubs that return 1; the ones here work on the battle
 * cards' list object D_005055B8, the camera and the attack state (docs/game-engine.md, "Event
 * scripts"). Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The flag byte at D_005055B2. */
typedef struct UnkPanelFlags {
    u8 bit0 : 1;
    u8 bit1 : 1;
} UnkPanelFlags;

/* An item of D_005055B8 (view). */
typedef struct UnkPanelItem {
    /* 0x00 */ char pad00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ char pad08[4];
    /* 0x0C */ u8 *script;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
} UnkPanelItem;

/* The 0x108-byte object at D_005055B8, created by func_003ADFD0. */
typedef struct UnkPanelList {
    /* 0x000 */ UnkPanelItem *items[65];
    /* 0x104 */ s32 current;
} UnkPanelList;

/* A board cell (0x10 bytes; view): flag 0x40 marks the cells func_003AC870 picks from. */
typedef struct UnkBoardCell3AC {
    /* 0x00 */ u16 id; /* func_003AD980 */
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad04[8];
    /* 0x0C */ s8 height;
    /* 0x0D */ char pad0D[3];
} UnkBoardCell3AC;

/* An 8-byte timed record of the board (128 at 0xFE): func_003AD2C0 counts them down and hands the
 * value of the first one at zero to the script. */
typedef struct UnkBoardTimer {
    /* 0x00 */ u8 used : 1;
    /* 0x00 */ u8 unk0_1 : 7;
    /* 0x01 */ u8 unk1_0 : 3;
    /* 0x01 */ u8 count : 5;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ u16 value;
    /* 0x06 */ char pad06[2];
} UnkBoardTimer;

/* The board D_005033A0 (view; game_35A5E0 has the full one). */
typedef struct UnkBoardView {
    /* 0x000 */ u32 flags;
    /* 0x004 */ u8 *sizes[8]; /* width and height first */
    /* 0x024 */ s32 size;
    /* 0x028 */ char pad28[8];
    /* 0x030 */ struct UnkBoardCell3AC *cells; /* width * height of them, row by row */
    /* 0x034 */ char pad34[0x11];
    /* 0x045 */ u8 unk45;
    /* 0x046 */ u8 unk46;
    /* 0x047 */ u8 unk47;
    /* 0x048 */ char pad48[0x98];
    /* 0x0E0 */ s32 *ids;
    /* 0x0E4 */ char padE4[0x1A];
    /* 0x0FE */ UnkBoardTimer timers[128];
} UnkBoardView;

extern "C" {

extern s32 (*jtbl_00424590[])(void);
extern s32 (*jtbl_00424610[])(void);
extern s32 (*jtbl_00424640[])(void);

extern u16 D_004FE966;
extern u8 D_004FE96A;
extern UnkBoardView *D_005033A0;
extern UnkPanelFlags D_005055B2;
extern UnkPanelList *D_005055B8;

/* The stack actor func_003ADD90 builds for an attack that has no monster on the board: an
 * UnkActor (__ct__12UnkActorBaseFv constructs it) with its list and its own card data behind it. */
typedef struct UnkTempActor {
    /* 0x000 */ igVec4f pos;
    /* 0x010 */ char pad010[0x120];
    /* 0x130 */ UnkActorInfo *info;
    /* 0x134 */ char pad134[0xDC];
    /* 0x210 */ u8 list[0x30];
    /* 0x240 */ UnkActorInfo infoData;
} UnkTempActor;

/* The six angles func_003ADCB0 walks through, in degrees. */
typedef struct UnkAngleTable {
    f32 v[6];
} UnkAngleTable;

extern const UnkAngleTable D_004245F0;

void *__nw__FUi(u32 size);
void func_002B3100(UnkPose *saved, UnkCamNode *cam);
void __ct__12UnkActorBaseFv(UnkTempActor *actor);
void func_002FF330(s32 a, s32 b, s32 c, f32 d);
s32 func_003189D0(s32 a, s32 b);
void *__ct__10UnkIntListFv(void *list);
void __dt__10UnkIntListFv(void *list, s32 flags);
void func_0038D180(UnkTempActor *actor, s32 id, s32 arg);
void *func_002B0730(UnkPose *pose);
void func_002B0870(UnkCamNode *cam, void *angles, s32 time, s32 mode);
void func_002B2860(UnkCamNode *cam, s32 time, s32 mode, f32 value);
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, s32 kind, s32 arg);
void func_00338EA0(UnkStageEntry *entry, s32 arg1);
void func_0036DCC0(u8 mode, s32 arg);
void func_003A4780(UnkPanelItem *item, s32 arg);
void func_003A4A80(UnkPanelItem *item);
void func_003A4AE0(UnkPanelItem *item);
UnkPanelList *func_003A4B00(UnkPanelList *list);
void func_003A4B30(UnkPanelList *list, s32 arg);
void func_003A4BC0(UnkPanelList *list, u8 a, u8 b, s32 c, u8 d, u8 e, u8 f, u8 g, s32 h, s32 i);
void func_003A4CC0(UnkPanelList *list, u8 a, u8 b, u8 *script);
s32 func_003A4E30(UnkPanelList *list, u8 a, s32 *out);
s32 func_003A4EA0(UnkPanelList *list, u8 a, s32 *out);
void func_003D6D90(s64 *set, s32 x0, s32 y0, s32 x1, s32 y1, s32 on);
s32 func_003B1070(void);
s32 func_003AC190(void); s32 func_003AC1A0(void); s32 func_003AC1B0(void); s32 func_003AC1C0(void);
s32 func_003AC240(void); s32 func_003AC280(void); s32 func_003AC870(void); s32 func_003ACB10(void);
s32 func_003ACF90(void); s32 func_003AD2C0(void); s32 func_003AD4D0(void); s32 func_003AD4E0(void);
s32 func_003AD510(void); s32 func_003AD5C0(void); s32 func_003AD670(void); s32 func_003AD6D0(void);
s32 func_003AD980(void); s32 func_003ADB80(void); s32 func_003ADCB0(void); s32 func_003ADD90(void);
s32 func_003ADED0(void); s32 func_003ADEE0(void); s32 func_003ADEF0(void); s32 func_003ADF00(void);
s32 func_003ADF10(void); s32 func_003ADF20(void); s32 func_003ADF30(void); s32 func_003ADF40(void);
s32 func_003ADF50(void); s32 func_003ADF60(void); s32 func_003ADF70(void); s32 func_003ADF80(void);
s32 func_003ADF90(void); s32 func_003ADFA0(void); s32 func_003ADFD0(void); s32 func_003AE050(void);
s32 func_003AE0F0(void); s32 func_003AE180(void); s32 func_003AE2E0(void); s32 func_003AE3E0(void);
s32 func_003AE470(void); s32 func_003AE500(void); s32 func_003AE610(void); s32 func_003AE6C0(void);
s32 func_003AE7C0(void); s32 func_003AE940(void); s32 func_003AEC20(void); s32 func_003AF810(void);
s32 func_003AF840(void); s32 func_003AFAF0(void); s32 func_003AFC10(void); s32 func_003AFC30(void);
s32 func_003AFC50(void); s32 func_003AFC80(void); s32 func_003B02E0(void);
s32 func_003B1040(void); s32 func_003B1110(void);
s32 func_003B1500(void); s32 func_003B1780(void); s32 func_003B18C0(void);

}

s32 func_003AC190(void) {
    return 1;
}

s32 func_003AC1A0(void) {
    return 1;
}

s32 func_003AC1B0(void) {
    return 1;
}

s32 func_003AC1C0(void) {
    u8 *msg = func_0030BEF0(D_004FDFD0->msgs, 11, 2, 0);
    UnkActor *actor = &D_004FEA30[D_00503230.current];
    D_0048FD40.regs[0].w = msg[actor->info->id * 2 + 1] + 0x120;
    return 1;
}

s32 func_003AC240(void) {
    func_0030BEF0(D_004FDFD0->msgs, 11, 2, 0);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AC280);

#ifdef NON_MATCHING
/* NonMatching: the cell height index (the game divides z by 10 before x, mult z by the width) and one loop scheduling swap; see docs/hard-functions.md */
extern "C" {
extern u8 D_0050323B;
void func_00364820(u8 index, s32 arg1);
s32 func_002B75F0(s32 range);
s32 func_002AC000(UnkStage *stage, s32 id, s32 start);
u16 func_002AF9B0(u16 id);
void func_002B03F0(UnkPose *pose, UnkActorVec4 *target, s32 time, s32 flags);
}

/* Script opcode: picks one of the first 50 board cells with flag 0x40 (func_002B75F0) and moves
 * every stage entry with the id func_002AF9B0(op[0..1]) at once (func_002B03F0) to its centre,
 * at 1.25 times its height. */
extern "C" s32 func_003AC870(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 raw = op[0] | op[1] << 8;
    s32 count = 0;
    s32 xs[50];
    s32 ys[50];
    s8 x;
    s8 y;
    UnkBoardCell3AC *cell;
    s32 pick;
    f32 fx;
    f32 fz;
    f32 fy;
    u16 id;
    s32 i;

    func_00364820(D_0050323B, 1);
    cell = D_005033A0->cells;
    for (y = 0; y < D_005033A0->sizes[D_005033A0->size][1] && count < 50; y++) {
        for (x = 0; x < D_005033A0->sizes[D_005033A0->size][0] && count < 50; x++) {
            if (cell->flags & 0x40) {
                xs[count] = x;
                ys[count] = y;
                count++;
            }
            cell++;
        }
    }
    pick = func_002B75F0(count);
    fx = xs[pick] * 10 + 5;
    fz = ys[pick] * 10 + 5;
    fy = 1.25f * D_005033A0->cells[(s32)(fz / 10.0f) * D_005033A0->sizes[D_005033A0->size][0] + (s32)(fx / 10.0f)].height;
    id = func_002AF9B0(raw);

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[i];
        UnkActorVec4 target;
        target.x = fx;
        target.y = fy;
        target.z = fz;
        target.w = 1.0f;
        func_002B03F0(&entry->pose, &target, 0, 0);
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AC870);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003ACB10);

/* The 14-byte card records of D_0041AB90 (game_38C400's UnkCardForm). */
typedef struct UnkCardForm3AC {
    /* 0x0 */ u16 type : 4;
    /* 0x0 */ u16 sub : 8;
    /* 0x0 */ u16 kind : 3;
    /* 0x0 */ u16 unk0_15 : 1;
    /* 0x2 */ char pad2[5];
    /* 0x7 */ u8 unk07;
    /* 0x8 */ char pad8[6];
} UnkCardForm3AC;

/* Two signed counts per entry of D_00423AC0, indexed by a card record's byte 7. */
typedef struct UnkCardPair {
    /* 0x0 */ s16 a;
    /* 0x2 */ s16 b;
} UnkCardPair;

extern "C" {
extern UnkCardForm3AC D_0041AB90[];
extern UnkCardPair D_00423AC0[];
s32 func_0032E310(s32 arg0, s32 arg1);
}

#ifdef NON_MATCHING
s32 func_003ACF90(void) {
    UnkActor *actor = &D_004FEA30[func_0032E310(0xFE, 0)];
    u8 type;
    u16 sub;
    u16 pair;
    UnkCardForm3AC *form;

    func_0032E310(0xFB, 0);
    type = D_0041AB90[Actor_cardId(actor)].type;
    sub = D_0041AB90[Actor_cardId(actor)].sub;
    form = &D_0041AB90[Actor_cardId(actor)];
    pair = form->unk07;
    D_0048FD40.regs[0].w = 0x83;
    D_0048FD40.regs[2].w = 0;
    if (type != 1 && type != 2 && type != 3) {
        if (type == 7) {
            D_0048FD40.regs[1].w = 0x11;
            switch (sub) {
            case 1:
            case 3:
            case 9:
                D_0048FD40.regs[1].w = 0x11;
                break;
            case 2:
            case 4:
            case 8:
                D_0048FD40.regs[1].w = 0x12;
                break;
            case 5:
                if (D_00423AC0[pair].a > 0 || D_00423AC0[pair].b > 0) {
                    D_0048FD40.regs[1].w = 0x11;
                } else {
                    D_0048FD40.regs[1].w = 0x12;
                }
                break;
            }
            if (sub & 0x40) {
                D_0048FD40.regs[1].w = 0x11;
            }
            if (sub & 0x20) {
                D_0048FD40.regs[1].w = 0x11;
            }
        } else if (type == 6) {
            switch (sub) {
            case 1:
            case 4:
            case 5:
            case 8:
            case 9:
                D_0048FD40.regs[1].w = 0x11;
                break;
            case 2:
            case 3:
            case 6:
            case 7:
                D_0048FD40.regs[1].w = 0x12;
                break;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003ACF90);
#endif

extern "C" {
extern s8 D_004917D8[][8];
extern s8 D_00492458[];
extern s32 D_00505620;
void func_0036AAD0(UnkBoardView *board, UnkBoardTimer *timer);
}
/* Script opcode on the board's timers: with op[0] clear, clears D_004917D8 and D_00492458 and
 * counts every used timer down by one (calling func_0036AAD0 while it is above 1), then starts the
 * scan at -1; else steps the scan: a used timer at zero hands its value to register 0 and is freed
 * (pos += 3), any other one waits (0), and past the last the script jumps to op[1..2] + 3. */
extern "C" s32 func_003AD2C0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 i;

    if (op[0] == 0) {
        memset(D_004917D8, 0, 0xC80);
        memset(D_00492458, 0, 8);
        for (i = 0; i < 0x80; i++) {
            if (D_005033A0->timers[i].used && D_005033A0->timers[i].count > 0) {
                if (D_005033A0->timers[i].count > 1) {
                    func_0036AAD0(D_005033A0, &D_005033A0->timers[i]);
                }
                D_005033A0->timers[i].count--;
            }
        }
        D_00505620 = -1;
        D_0048FD40.pos += 1;
        return 1;
    }
    D_00505620++;
    if (D_00505620 <= 0x7F) {
        if (D_005033A0->timers[D_00505620].used && D_005033A0->timers[D_00505620].count == 0) {
            D_0048FD40.regs[0].w = D_005033A0->timers[D_00505620].value;
            D_005033A0->timers[D_00505620].used = 0;
            D_0048FD40.pos += 3;
            return 1;
        }
        return 0;
    }
    D_0048FD40.pos = (s16)(op[2] << 8 | op[1]);
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_003AD4D0(void) {
    return 1;
}

s32 func_003AD4E0(void) {
    return jtbl_00424590[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
/* Script opcode: clears the 32 wait entries and both panel flags. */
s32 func_003AD510(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        D_005053B0[i].flags = 0;
        D_005053B0[i].unkC = 0;
    }
    D_005055B2.bit0 = 0;
    D_005055B2.bit1 = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AD510);
#endif

/* Script opcode: takes the first free wait entry and points it at the s16 operand's offset
 * from the operand. */
s32 func_003AD5C0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkWaitEntry *e = D_005053B0;
    u8 i;

    for (i = 0; i < 32; i++, e++) {
        if (!(e->flags & 1)) {
            e->flags |= 1;
            e->code = op + (s16)((op[1] << 8) | op[0]);
            break;
        }
    }
    D_005055B0 |= 1;
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_003AD670(void) {
    UnkWaitEntry *e = D_005053B0;
    s32 i;
    for (i = 0; i < 32; i++, e++) {
        if (e->flags & 1) {
            if (!(e->flags & 2)) {
                return 0x80;
            }
        }
    }
    D_005055B0 = 0;
    return 0x81;
}

/* Script opcode: the scripted hit for the wait entries. Each used entry not yet handled (bit 3,
 * set here) looks for the active actor standing on its field cell and runs the attack with the
 * stack actor of id `entry id + 0x12D`; the first hit becomes the current actor. The cells are
 * compared as u8 on both sides (the game masks each operand at the compare). */
s32 func_003AD6D0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkWaitEntry *e = D_005053B0;
    UnkTempActor temp;
    s32 i;

    __ct__12UnkActorBaseFv(&temp);
    __ct__10UnkIntListFv(temp.list);
    temp.info = &temp.infoData;
    for (i = 0; i < 32; i++, e++) {
        if ((e->flags & 1) && !(e->flags & 8)) {
            s32 j;
            UnkActor *actor;
            u16 id;
            s32 cellX;
            s32 cellZ;

            e->flags |= 8;
            cellX = e->cellX;
            cellZ = e->cellZ;
            id = e->id;
            actor = D_004FEA30;
            for (j = 0; j < 32; j++, actor++) {
                if (actor->flags & 1) {
                    s32 z = (u8)(actor->cur.pos.z / 10.0f);
                    if ((u8)cellX == (u8)(u32)(actor->cur.pos.x / 10.0f) && (u8)cellZ == (u8)z) {
                        func_0038D180(&temp, id + 0x12D, 1);
                        temp.pos.x = actor->cur.pos.x;
                        temp.pos.y = actor->cur.pos.y;
                        temp.pos.z = actor->cur.pos.z;
                        temp.pos.w = actor->cur.pos.w;
                        temp.info->level = 1;
                        func_0032C250(&D_004FE0E0.attackerState, (UnkActor *)&temp, actor, 0, 0);
                        if (D_004FE0E0.attackerState.damage > 0) {
                            D_004FE0E0.target = actor;
                            D_00503230.current = j;
                            D_00503230.selected = j;
                            D_004FE966 = j;
                            if (actor->info->owner == 0) {
                                D_005055B2.bit0 = 1;
                            } else {
                                D_005055B2.bit1 = 1;
                            }
                            D_0048FD40.pos += 2;
                            __dt__10UnkIntListFv(temp.list, -1);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
    __dt__10UnkIntListFv(temp.list, -1);
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: marks wait entries for the actors with bit unk136 set in op[1] standing on a
 * board cell whose id is op[2..3]: each such actor takes the next free entry (from where the last
 * one left off), with its cell and the attack id op[0]; then sets bit 0 of D_005055B0. */
s32 func_003AD980(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 cell;
    u8 id;
    u8 mask;
    UnkWaitEntry *e;
    UnkActor *actor;
    u8 i;
    s32 x;
    s32 z;

    e = D_005053B0;
    actor = D_004FEA30;
    mask = op[1];
    id = op[0];
    cell = (u16)((op[3] << 8) | op[2]);
    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            if (mask & (1 << actor->unk136)) {
                x = (u8)(actor->cur.pos.x / 10.0f);
                z = (u8)(actor->cur.pos.z / 10.0f);

                if ((u16)cell == D_005033A0->cells[(u8)x + z * D_005033A0->sizes[D_005033A0->size][0]].id) {
                    u8 j;

                    for (j = 0; j < 32; j++, e++) {
                        if (!(e->flags & 1)) {
                            e->flags |= 1;
                            e->flags |= 2;
                            e->flags |= 4;
                            e->cellX = x;
                            e->cellZ = z;
                            e->id = id;
                            break;
                        }
                    }
                }
            }
        }
    }
    D_005055B0 |= 1;
    D_0048FD40.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AD980);
#endif

s32 func_003ADB80(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 which = op[2];
    if (which == 0) {
        if (D_005055B2.bit0) {
            D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
            return 0x81;
        }
    } else if (which == 1) {
        if (D_005055B2.bit1) {
            D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
            return 0x81;
        }
    } else if (which == 2) {
        if (D_005055B2.bit0 && D_005055B2.bit1) {
            D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
            return 0x81;
        }
    }
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_003ADCB0(void) {
    UnkAngleTable table = D_004245F0;
    UnkActor *actor = D_004FE0E0.target;
    igVec4f *src = (igVec4f *)func_002B0730((UnkPose *)actor);
    igVec4f rot;
    s32 index = D_0048FD40.step;
    f32 y = src->y;
    f32 x = src->x;
    rot.x = x;
    rot.y = y;
    rot.z = (3.141592f * table.v[index]) / 180.0f;
    rot.w = 1.0f;
    func_002B0870((UnkCamNode *)actor, &rot, 0, 0);
    if (D_0048FD40.step == 5) {
        return 1;
    }
    D_0048FD40.step += 1;
    return 0x80;
}

s32 func_003ADD90(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkTempActor temp;
    UnkActor *target;
    __ct__12UnkActorBaseFv(&temp);
    __ct__10UnkIntListFv(temp.list);
    temp.info = &temp.infoData;
    target = &D_004FEA30[D_00503230.selected];
    func_0038D180(&temp, *op + 0x12D, 1);
    temp.pos.x = target->cur.pos.x;
    temp.pos.y = target->cur.pos.y;
    temp.pos.z = target->cur.pos.z;
    temp.pos.w = target->cur.pos.w;
    temp.info->level = 1;
    func_0032C250(&D_004FE0E0.attackerState, (UnkActor *)&temp, target, 0, 0);
    if (D_004FE0E0.attackerState.damage > 0) {
        D_004FE0E0.target = target;
        D_00503230.current = D_00503230.selected;
        D_004FE966 = D_00503230.selected;
    }
    D_0048FD40.pos += 1;
    __dt__10UnkIntListFv(temp.list, -1);
    return 1;
}

s32 func_003ADED0(void) {
    return 1;
}

s32 func_003ADEE0(void) {
    return 1;
}

s32 func_003ADEF0(void) {
    return 1;
}

s32 func_003ADF00(void) {
    return 1;
}

s32 func_003ADF10(void) {
    return 1;
}

s32 func_003ADF20(void) {
    return 1;
}

s32 func_003ADF30(void) {
    return 1;
}

s32 func_003ADF40(void) {
    return 1;
}

s32 func_003ADF50(void) {
    return 1;
}

s32 func_003ADF60(void) {
    return 1;
}

s32 func_003ADF70(void) {
    return 1;
}

s32 func_003ADF80(void) {
    return 1;
}

s32 func_003ADF90(void) {
    return 1;
}

s32 func_003ADFA0(void) {
    return jtbl_00424610[D_0048FD40.args[0]]();
}

s32 func_003ADFD0(void) {
    if (D_0048FD40.code[D_0048FD40.pos] != 0) {
        UnkPanelList *list = (UnkPanelList *)__nw__FUi(0x108);
        if (list != NULL) {
            list = func_003A4B00(list);
        }
        D_005055B8 = list;
    } else {
        func_003A4B30(D_005055B8, 1);
    }
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_003AE050(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_003A4BC0(D_005055B8, op[0], op[1], (u16)((op[3] << 8) | op[2]), op[6], op[7], op[8], op[9], (u16)((op[5] << 8) | op[4]), op[10]);
    D_0048FD40.pos += 11;
    return 1;
}

/* The stage entry behind a board index. */
static inline UnkStageEntry *UnkPanelList_entry(s32 index) {
    s32 id = D_005033A0->ids[index];
    return id < 0 ? NULL : D_004869B0->entries[id];
}

s32 func_003AE0F0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    if (D_005055B8 != NULL) {
        UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
        if (item != NULL) {
            if (*op != 0) {
                func_003A4A80(item);
            } else {
                func_003A4AE0(item);
            }
        }
    }
    D_0048FD40.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_003AE180(void) {
    s32 hit = 0;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    u16 value = (op[2] << 8) | op[1];
    if (item != NULL) {
        switch (op[0]) {
        case 0:
            if (item->unk04 == value) {
                hit = 1;
            }
            break;
        case 1:
            if ((item->unk04 * 100) / item->unk06 < value) {
                hit = 1;
            }
            break;
        case 2:
            if ((item->unk04 * 100) / item->unk06 > value) {
                hit = 1;
            }
            break;
        }
    }
    if (hit) {
        D_0048FD40.pos = (u16)((op[4] << 8) | op[3]);
        D_0048FD40.pos += 5;
    } else {
        D_0048FD40.pos += 5;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE180);
#endif

#ifdef NON_MATCHING
s32 func_003AE2E0(void) {
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    s32 grow = D_0048FD40.code[D_0048FD40.pos];
    u8 *size;
    s32 x0 = item->unk10 - grow;
    s32 y0;
    s32 x1;
    s32 y1;
    if (x0 < 0) {
        x0 = 0;
    }
    y0 = item->unk11 - grow;
    if (y0 < 0) {
        y0 = 0;
    }
    x1 = item->unk12 + grow;
    size = D_005033A0->sizes[D_005033A0->size];
    if (x1 >= size[0]) {
        x1 = size[0] - 1;
    }
    y1 = item->unk13 + grow;
    if (y1 >= size[1]) {
        y1 = size[1] - 1;
    }
    func_003D6D90(&D_004934C8.mask, (u8)x0, (u8)y0, (u8)(x1 - x0 + 1), (u8)(y1 - y0 + 1), 1);
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE2E0);
#endif

s32 func_003AE3E0(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    func_003A4CC0(D_005055B8, op[0], op[1], op + ((op[5] << 24) | (op[4] << 16) | (op[3] << 8) | op[2]) + 2);
    D_0048FD40.pos += 6;
    return 1;
}

s32 func_003AE470(void) {
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    if (item != NULL) {
        if (item->script != NULL) {
            D_0048FD40.stack[D_0048FD40.depth++] = D_0048FD40.code + D_0048FD40.pos;
            D_0048FD40.code = item->script;
            D_0048FD40.pos = 0;
        }
    }
    return 1;
}

#ifdef NON_MATCHING
s32 func_003AE500(void) {
    UnkPanelItem **slot;
    if (D_0048FD40.code[D_0048FD40.pos] != 0) {
        func_00338EA0(UnkPanelList_entry(D_005055B8->items[D_005055B8->current]->unk01), 0);
        slot = &D_005055B8->items[D_005055B8->current];
        if (*slot != NULL) {
            func_003A4780(*slot, 1);
            *slot = NULL;
        }
    } else {
        slot = &D_005055B8->items[D_005055B8->current];
        if (*slot != NULL) {
            func_003A4780(*slot, 1);
            *slot = NULL;
        }
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE500);
#endif

s32 func_003AE610(void) {
    s32 out;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u8 arg = op[1];
    switch (op[0]) {
    case 0:
        if (func_003A4E30(D_005055B8, arg, &out)) {
            D_005055B8->current = out;
        }
        break;
    case 1:
        if (func_003A4EA0(D_005055B8, arg, &out)) {
            D_005055B8->current = out;
        }
        break;
    case 2:
        D_005055B8->current = arg;
        break;
    }
    return 1;
}

#ifdef NON_MATCHING
s32 func_003AE6C0(void) {
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    if (D_0048FD40.code[D_0048FD40.pos] != 0) {
        func_00338EA0(UnkPanelList_entry(item->unk01), 1);
    } else {
        func_00338EA0(UnkPanelList_entry(item->unk01), 0);
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE6C0);
#endif

extern "C" {
s32 func_002AC000(UnkStage *stage, s32 id, s32 start);
u16 func_002AF9B0(u16 id);
void func_002B03F0(UnkPose *pose, UnkActorVec4 *target, s32 time, s32 flags);
}
/* Script opcode: moves every stage entry with the id func_002AF9B0(op[0..1]) at once
 * (func_002B03F0) to the centre of the current panel item's area (5 units a cell). */
extern "C" s32 func_003AE7C0(void) {
    s32 i;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    u16 raw = op[0] | op[1] << 8;
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    f32 x = (item->unk10 + item->unk12) * 10 / 2;
    f32 z = (item->unk11 + item->unk13) * 10 / 2;
    u16 id = func_002AF9B0(raw);

    for (i = func_002AC000(D_004869B0, id, 0); i >= 0; i = func_002AC000(D_004869B0, id, i + 1)) {
        UnkStageEntry *entry = D_004869B0->entries[i];
        UnkActorVec4 target;
        target.x = x;
        target.y = 0.0f;
        target.z = z;
        target.w = 1.0f;
        func_002B03F0(&entry->pose, &target, 0, 0);
    }
    D_0048FD40.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE940);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AEC20);

s32 func_003AF810(void) {
    return jtbl_00424640[D_0048FD40.args[0]]();
}

s32 func_003AF840(void) {
    igVec4f *src;
    igVec4f rot;
    if (D_004FE96A & 0x10) {
        return 1;
    }
    func_002B3100(&D_004877F8->saved, D_004877F8);
    switch (D_005033A0->unk45) {
    case 11:
        src = (igVec4f *)func_002B0730((UnkPose *)D_004877F8);
        rot.x = src->x;
        rot.y = src->y;
        rot.z = src->z;
        rot.w = src->w;
        rot.x += 0.17453289f;
        if (rot.y < -1.570796f) {
            rot.y = -3.141592f;
        } else if (!(rot.y <= 1.570796f)) {
            rot.y = 3.141592f;
        } else {
            rot.y = 0.0f;
        }
        func_002B0870(D_004877F8, &rot, 30, 0);
        func_002B2860(D_004877F8, 30, 0, 120.0f);
        func_0036DCC0(D_005033A0->unk45, 0);
        func_002FF330(10, 0x40, 0, 120.0f);
        D_004FE96A |= 0x10;
        break;
    case 12:
        src = (igVec4f *)func_002B0730((UnkPose *)D_004877F8);
        rot.x = src->x;
        rot.y = src->y;
        rot.z = src->z;
        rot.w = src->w;
        rot.x += 0.17453289f;
        if (rot.y < -1.570796f) {
            rot.y = -3.141592f;
        } else if (!(rot.y <= 1.570796f)) {
            rot.y = 3.141592f;
        } else {
            rot.y = 0.0f;
        }
        func_002B0870(D_004877F8, &rot, 30, 0);
        func_002B2860(D_004877F8, 30, 0, 170.0f);
        func_0036DCC0(D_005033A0->unk45, 0);
        func_002FF330(10, 0x40, 0, 120.0f);
        D_004FE96A |= 0x10;
        break;
    case 13:
        break;
    }
    return 1;
}

s32 func_003AFAF0(void) {
    if (!(D_004FE96A & 0x10)) {
        return 1;
    }
    switch (D_005033A0->unk45) {
    case 11:
    case 23:
        func_002B0870(D_004877F8, func_002B0730(&D_004877F8->saved), 12, 0);
        func_002B2860(D_004877F8, 12, 0, D_004877F8->savedUnk84);
        D_004FE96A &= 0xEF;
        break;
    case 12:
    case 24:
        func_002B0870(D_004877F8, func_002B0730(&D_004877F8->saved), 12, 0);
        func_002B2860(D_004877F8, 12, 0, D_004877F8->savedUnk84);
        D_004FE96A &= 0xEF;
        break;
    case 13:
        break;
    }
    return 1;
}

s32 func_003AFC10(void) {
    D_004FE96A &= 0xEF;
    return 1;
}

s32 func_003AFC30(void) {
    D_005033A0->unk47 = D_005033A0->unk45;
    return 1;
}

s32 func_003AFC50(void) {
    u8 mode = D_005033A0->unk47;
    D_005033A0->unk45 = mode;
    func_0036DCC0(mode, 0);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AFC80);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B02E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B0460);

/* The context func_003B0460 reads: only unkC (a node) is used there. */
typedef struct UnkGeomVisit {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ char pad10[0x40];
} UnkGeomVisit;
extern "C" s32 func_003B0460(s32 arg0, s32 node, UnkGeomVisit *ctx);
extern "C" s32 func_003B0DD0(s32 node, s32 arg1) {
    UnkGeomVisit ctx;
    ctx.unk0C = arg1;
    func_003B0460(0, node, &ctx);
    return node;
}

extern "C" u8 func_003B0E10(igVec3f *origin, igVec3f *direction, void *node, f32 arg4, s32 arg3) {
    if (node != NULL) {
        igRef<igAABox> box(igAABox::instantiateFromPool(NULL), igTakeReference());
        igVec3f *unit;
        f32 inv;

        sqrt(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
        igMatrix44f matrix;
        D_00505628->hit = 0;
        D_00505628->unk08 = 0;
        D_00505628->origin = *origin;
        D_00505628->direction = *direction;
        D_00505628->length = sqrtf(D_00505628->direction.x * D_00505628->direction.x +
                                   D_00505628->direction.y * D_00505628->direction.y +
                                   D_00505628->direction.z * D_00505628->direction.z);
        D_00505628->unit = D_00505628->direction;
        unit = &D_00505628->unit;
        inv = 1.0f / sqrtf(unit->x * unit->x + unit->y * unit->y + unit->z * unit->z);
        unit->x *= inv;
        unit->y *= inv;
        unit->z *= inv;
        D_00505628->unk4C = arg4;
        igMatrix44f world(matrix);
        func_00317B10(node, 0, arg3, &world, 0);
        *direction = D_00505628->direction;
    }
    return D_00505628->hit;
}

/* Declared next to its one user. MWCC holds back the code of a function that uses a class
   template's members (func_003B0E10's igRef) until the next file-scope declaration that is not
   a function definition, so this one also keeps func_003B0E10 in its place (game55). */
extern s32 (*jtbl_00424660[])(void);

s32 func_003B1040(void) {
    return jtbl_00424660[D_0048FD40.args[0]]();
}

s32 func_003B1070(void) {
    UnkSlotState *state = &D_004FE0E0.attackerState;
    D_004FE0E0.attacker = &D_004FEA30[0];
    D_004FE0E0.target = &D_004FEA30[1];
    D_004FE966 = 1;
    state->bit14_0 = 1;
    state->damage = 10;
    D_0048FDE0.players[0].unk1D = 50;
    D_0048FDE0.players[0].unk1E = 100;
    D_0048FDE0.players[0].unk20 = 1000;
    D_0048FDE0.players[1].unk1D = 50;
    D_0048FDE0.players[1].unk1E = 100;
    D_0048FDE0.players[1].unk20 = 1000;
    return 1;
}

/* A 0x1C-byte card record of D_00417800 (view; game_2E1850). */
typedef struct UnkCardExp {
    /* 0x00 */ char pad00[0x15];
    /* 0x15 */ u8 exp; /* the experience a defeated card gives */
    /* 0x16 */ char pad16[6];
} UnkCardExp;
extern "C" UnkCardExp D_00417800[];
extern "C" s32 func_0038C510(s8 diff, u16 value);
extern "C" void func_0039AFA0(UnkActor *actor, u16 amount);

s32 func_003B1110(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkSlotState *state = &D_004FE0E0.attackerState;
    s32 which;
    if ((u16)func_003189D0(0x445, 2)) {
        D_0048FD40.pos += 1;
        return 1;
    }
    which = op[0];
    if (which == 0) {
        UnkActor *actor = D_004FE0E0.attacker;
        UnkActor *other;
        UnkActorInfo *otherInfo;
        UnkActorInfo *info;
        UnkCardExp *card;
        if (actor == NULL) {
            D_0048FD40.pos += 1;
            return 1;
        }
        other = D_004FE0E0.target;
        if (other == NULL) {
            D_0048FD40.pos += 1;
            return 1;
        }
        otherInfo = other->info;
        info = actor->info;
        if (info->owner == otherInfo->owner) {
            D_0048FD40.pos += 1;
            return 1;
        }
        card = &D_00417800[otherInfo->id];
        if (state->damage != 0 && state->bit14_0) {
            if (state->unk15 != 0) {
                func_0039AFA0(actor, func_0038C510(otherInfo->level - info->level, card->exp));
            } else {
                func_0039AFA0(actor, func_0038C510(otherInfo->level - info->level, card->exp / 10));
            }
        }
        D_004FE966 = actor - D_004FEA30;
    } else if (which == 1) {
        UnkActor *other = D_004FE0E0.attacker;
        UnkActor *actor;
        UnkCardExp *card;
        if (other == NULL) {
            D_0048FD40.pos += 1;
            return 1;
        }
        actor = D_004FE0E0.target;
        if (actor == NULL) {
            D_0048FD40.pos += 1;
            return 1;
        }
        if (other->info->owner == actor->info->owner) {
            D_0048FD40.pos += 1;
            return 1;
        }
        card = &D_00417800[other->info->id];
        if (state->damage != 0 && state->unk0A != 0 && state->bit14_0) {
            if (state->bit14_3) {
                func_0039AFA0(actor, func_0038C510(other->info->level - actor->info->level, card->exp));
            } else {
                func_0039AFA0(actor, func_0038C510(other->info->level - actor->info->level, card->exp / 10));
            }
        }
        D_004FE966 = actor - D_004FEA30;
    } else if (which == 2) {
        UnkActor *actor = D_004FE0E0.attacker;
        if (actor == NULL) {
            D_0048FD40.pos += 1;
            return 1;
        }
        actor->unk15C = 0;
    } else if (which == 2) {
        UnkActor *actor = D_004FE0E0.target;
        if (actor == NULL) {
            D_0048FD40.pos += 1;
            return 1;
        }
        actor->unk15C = 0;
    }
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_003B1500(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 which;
    if ((u16)func_003189D0(0x445, 2)) {
        D_0048FD40.pos += (s16)((op[2] << 8) | op[1]);
        D_0048FD40.pos += 1;
        return 1;
    }
    which = op[0];
    if (which == 0) {
        UnkActor *actor = D_004FE0E0.attacker;
        D_004FE966 = actor - D_004FEA30;
        if (actor->unk15C == 0 || !(actor->flags & 1)) {
            D_0048FD40.pos += (s16)((op[2] << 8) | op[1]);
            D_0048FD40.pos += 1;
            return 1;
        }
    } else if (which == 1) {
        UnkActor *actor = D_004FE0E0.target;
        D_004FE966 = actor - D_004FEA30;
        if (actor->unk15C == 0 || !(actor->flags & 1)) {
            D_0048FD40.pos += (s16)((op[2] << 8) | op[1]);
            D_0048FD40.pos += 1;
            return 1;
        }
    } else {
        UnkActor *actor = &D_004FEA30[D_004FE966];
        if (actor->unk15C == 0 || !(actor->flags & 1)) {
            D_0048FD40.pos += (s16)((op[2] << 8) | op[1]);
            D_0048FD40.pos += 1;
            return 1;
        }
    }
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_003B1780(void) {
    UnkActor *actor;
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    s32 which = op[0];
    if (which == 0) {
        D_004FE966 = D_004FE0E0.attacker - D_004FEA30;
    } else if (which == 1) {
        D_004FE966 = D_004FE0E0.target - D_004FEA30;
    }
    actor = &D_004FEA30[D_004FE966];
    if (actor->info->exp < 100) {
        D_0048FD40.pos += (s16)((op[2] << 8) | op[1]);
        D_0048FD40.pos += 1;
        return 1;
    }
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_003B18C0(void) {
    UnkActor *actor;
    s32 which = D_0048FD40.code[D_0048FD40.pos];
    if (which == 0) {
        actor = D_004FE0E0.attacker;
    } else if (which == 1) {
        actor = D_004FE0E0.target;
    } else if (which != 0) {
        actor = &D_004FEA30[D_004FE966];
    }
    actor->info->exp += actor->unk15C;
    actor->unk15C = 0;
    D_0048FD40.pos += 1;
    return 1;
}
