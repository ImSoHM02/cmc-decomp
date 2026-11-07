#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"

/* Event-script opcode handlers for the stage and the board (docs/game-engine.md, "Event
 * scripts"). Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The board at D_005033A0 (view; game_35A5E0 has the full one). */
typedef struct UnkBoard {
    /* 0x000 */ u32 flags;
    /* 0x004 */ void *sizes[8];
    /* 0x024 */ s32 size;
    /* 0x028 */ char pad028[0x1E];
    /* 0x046 */ u8 unk46;
    /* 0x047 */ char pad047[0x91];
    /* 0x0D8 */ s32 unkD8;
    /* 0x0DC */ s32 idCount;
    /* 0x0E0 */ s32 *ids;
} UnkBoard;

/* A colour with alpha, passed by address (view; game_35A5E0's UnkColor). */
typedef struct UnkColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UnkColor;

/* The camera object of D_005040E8 (view): virtual 0x78 updates it (game_35A5E0). */
class UnkCamera {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void update(s32 arg);
};

typedef struct UnkView {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ UnkCamera *camera;
    /* 0x0C */ char pad0C[0x18];
    /* 0x24 */ u32 flags;
} UnkView;

extern "C" {

extern s32 (*jtbl_00415540[])(void);
extern s32 (*jtbl_004155F0[])(void);

extern UnkBits8 D_00492640;
extern igVec4f D_00493650;
extern UnkStageEntry *D_004FE910[4];
extern u16 D_004FE966;
extern u8 D_004FE96A;
extern UnkBoard *D_005033A0;
extern UnkView *D_005040E8;

s32 func_002ABFC0(UnkStage *stage, UnkStageEntry *entry);
s32 func_002ADCC0(UnkStage *stage, s32 slot);
void func_00318810(u16 flag);
s32 func_00328830(void);
void func_0032DE30(s32 arg0);
s32 func_0032E310(s32 code, s32 start);
UnkStageEntry *func_002CF4B0(UnkActor *actor);
void func_0032E630(s32 arg0, s32 arg1, s32 arg2);
s32 func_0032F510(UnkEntryTrack *track);
void func_00338610(UnkStageEntry *entry, u32 value, s32 arg);
void func_00338EA0(UnkStageEntry *entry, s32 arg1);
void func_00339460(UnkStageEntry *entry, s32 arg1);
void func_0035CD70(UnkBoard *board, s32 flags);
void func_0035E3E0(UnkBoard *board, s32 index);
void func_0035E540(UnkBoard *board, s32 on);
void func_0035E650(UnkBoard *board, s32 arg1);
void func_0035E730(UnkBoard *board, s32 arg1);
void func_0035E810(UnkBoard *board, UnkColor *color, s32 arg2, s32 arg3);
void func_0035E910(UnkBoard *board, s32 alpha, s32 arg2, s32 arg3);
void func_0035EA20(UnkBoard *board, UnkColor *color, s32 arg2, s32 arg3);
void func_0035EB20(UnkBoard *board, s32 i, UnkColor *color, s32 arg3, s32 arg4);
void func_0035EBB0(UnkBoard *board, s32 i, s32 alpha, s32 arg3, s32 arg4);
void func_0035EFE0(UnkBoard *board);
void func_0035F250(UnkBoard *board, s32 on);
void func_003654B0(s32 arg0);
void func_003654C0(s32 arg0);
void func_0036C770(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_00379360(UnkView *view, igVec4f *range, s32 arg2, s32 arg3);
void func_00379400(UnkView *view, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

s32 func_002CB350(void); s32 func_002CB410(void); s32 func_002CB520(void); s32 func_002CB5B0(void);
s32 func_002CB610(void); s32 func_002CB640(void); s32 func_002CB650(void); s32 func_002CB6B0(void);
s32 func_002CB780(void); s32 func_002CBD40(void); s32 func_002CC570(void); s32 func_002CC870(void);
s32 func_002CCC60(void); s32 func_002CCDF0(void); s32 func_002CCEE0(void); s32 func_002CCF20(void);
s32 func_002CCF70(void); s32 func_002CCFC0(void); s32 func_002CD160(void); s32 func_002CD170(void);
s32 func_002CD180(void); s32 func_002CD190(void); s32 func_002CD3B0(void); s32 func_002CD3F0(void);
s32 func_002CD400(void); s32 func_002CD4E0(void); s32 func_002CD510(void); s32 func_002CD530(void);
s32 func_002CD540(void); s32 func_002CD5E0(void); s32 func_002CD5F0(void); s32 func_002CD750(void);
s32 func_002CD7F0(void); s32 func_002CD880(void); s32 func_002CD920(void); s32 func_002CDA70(void);
s32 func_002CDAF0(void); s32 func_002CDC00(void); s32 func_002CDE00(void); s32 func_002CDEF0(void);
s32 func_002CDFD0(void); s32 func_002CDFF0(void); s32 func_002CE010(void); s32 func_002CE140(void);
s32 func_002CE160(void); s32 func_002CE220(void); s32 func_002CE2A0(void); s32 func_002CE320(void);
s32 func_002CE3F0(void); s32 func_002CE580(void); s32 func_002CE5B0(void); s32 func_002CE860(void);
s32 func_002CE980(void); s32 func_002CEAA0(void); s32 func_002CECB0(void); s32 func_002CF120(void);
s32 func_002CF1B0(void); s32 func_002CF300(void); s32 func_002CF360(void); s32 func_002CF4D0(void);
s32 func_002CF520(void); s32 func_002CF530(void); s32 func_002CF540(void);

}

/* Whether slot `i` of the board's entry ids holds an entry (game_35A5E0). */
static inline bool Board_isValid(UnkBoard *board, s32 i) {
    return i >= 0 && i < board->idCount && board->ids[i] >= 0;
}

/* The stage entry of an id, none for a negative id (game_35A5E0). */
static inline UnkStageEntry *Stage_entry(s32 id) {
    if (id < 0) {
        return NULL;
    }
    return D_004869B0->entries[id];
}

s32 func_002CB350(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 actor = func_0032E310(op[0], 0);

    func_00328830();
    if (actor == D_004FE966) {
        D_0048FD9C += 1;
        D_0048FD9C += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    D_0048FD9C += 3;
    return 1;
}

s32 func_002CB410(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    switch (func_00328830()) {
    case 1:
    case 4:
        D_0048FD9C = (s16)((op[3] << 8) | op[2]);
        D_0048FD9C += 4;
        return 1;
    case 2:
        D_0048FD9C = (s16)((op[5] << 8) | op[4]);
        D_0048FD9C += 6;
        return 1;
    default:
        D_0048FD9C = (s16)((op[1] << 8) | op[0]);
        D_0048FD9C += 2;
        return 1;
    }
}

#ifdef NON_MATCHING
/* Releases the four stage entries the script holds. */
s32 func_002CB520(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_004FE910[i]) {
            func_002ADCC0(D_004869B0, func_002ABFC0(D_004869B0, D_004FE910[i]));
            D_004FE910[i] = 0;
        }
    }
    D_004FE96A = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CB520);
#endif

s32 func_002CB5B0(void) {
    D_004FE966 = func_0032E310(D_0048FD40[D_0048FD9C], 0);
    D_0048FD9C += 1;
    return 1;
}

s32 func_002CB610(void) {
    return jtbl_00415540[D_0048FDA1]();
}

s32 func_002CB640(void) {
    return 1;
}

s32 func_002CB650(void) {
    u8 on = D_0048FD40[D_0048FD9C] ? 1 : 0;

    func_0035E540(D_005033A0, on);
    D_0048FD9C += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Shows or hides the stage entry of board slot op[0]. */
s32 func_002CB6B0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 on = op[1] ? 1 : 0;
    s32 i = op[0];
    UnkBoard *board = D_005033A0;

    if (Board_isValid(board, i)) {
        func_00338EA0(Stage_entry(board->ids[i]), on);
    }
    D_0048FD9C += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CB6B0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CB780);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CBD40);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CC570);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CC870);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CCC60);

#ifdef NON_MATCHING
/* Calls func_00338610 on the stage entries of board slots op[0]..op[1]. */
s32 func_002CCDF0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u32 value = op[3] | (op[4] << 8) | (op[5] << 16) | (op[6] << 24);
    s32 last = op[1];
    s32 i = op[0];
    u8 arg = op[2];
    s32 k;

    for (k = i; k <= last; k++) {
        func_00338610(D_004869B0->entries[D_005033A0->ids[k]], value, arg);
    }
    D_0048FD9C += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CCDF0);
#endif

s32 func_002CCEE0(void) {
    D_005033A0->unk46 = D_0048FD40[D_0048FD9C];
    D_0048FD9C += 1;
    return 1;
}

s32 func_002CCF20(void) {
    func_003654B0(D_0048FD40[D_0048FD9C]);
    D_0048FD9C += 1;
    return 1;
}

s32 func_002CCF70(void) {
    func_003654C0(D_0048FD40[D_0048FD9C]);
    D_0048FD9C += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CCFC0);

s32 func_002CD160(void) {
    return 1;
}

s32 func_002CD170(void) {
    return 1;
}

s32 func_002CD180(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CD190);

s32 func_002CD3B0(void) {
    func_0035EFE0(D_005033A0);
    D_005033A0->flags &= ~0x2008;
    return 1;
}

s32 func_002CD3F0(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Waits for the track of the stage entry of board slot op[0]. */
s32 func_002CD400(void) {
    UnkBoard *board = D_005033A0;
    s32 i = D_0048FD40[D_0048FD9C];

    if (Board_isValid(board, i) && !func_0032F510(Stage_entry(board->ids[i])->track)) {
        return 0x80;
    }
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CD400);
#endif

s32 func_002CD4E0(void) {
    func_0035CD70(D_005033A0, 0);
    func_00318810(0x4A5);
    return 1;
}

s32 func_002CD510(void) {
    D_0048FD9C += 1;
    return 1;
}

s32 func_002CD530(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002CD540(void) {
    igVec4f range = D_00493650;

    func_00379360(D_005040E8, &range, 0, 0);
    func_00379400(D_005040E8, 0, 0, 10000.0f, 10000.0f);
    D_005040E8->flags &= ~1;
    D_005040E8->camera->update(0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CD540);
#endif

s32 func_002CD5E0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CD5F0);

#ifdef NON_MATCHING
s32 func_002CD750(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 g = op[1];
    u8 b = op[2];
    u8 a = op[3];
    s32 arg2 = (u16)(op[4] | (op[5] << 8));
    s32 arg3 = (u16)(op[6] | (op[7] << 8));
    UnkColor color;

    color.r = op[0];
    color.g = g;
    color.b = b;
    color.a = a;
    func_0035E810(D_005033A0, &color, arg2, arg3);
    D_0048FD9C += 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CD750);
#endif

#ifdef NON_MATCHING
s32 func_002CD7F0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    func_0035E910(D_005033A0, (u8)op[0], (u16)(op[1] | (op[2] << 8)), (u16)(op[3] | (op[4] << 8)));
    D_0048FD9C += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CD7F0);
#endif

s32 func_002CD880(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 g = op[1];
    u8 b = op[2];
    s32 arg2 = (u16)(op[3] | (op[4] << 8));
    s32 arg3 = (u16)(op[5] | (op[6] << 8));
    UnkColor color;

    color.r = op[0];
    color.g = g;
    color.b = b;
    color.a = 0x80;
    func_0035EA20(D_005033A0, &color, arg2, arg3);
    D_0048FD9C += 7;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CD920);

s32 func_002CDA70(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 code = op[0];
    u8 on = op[1] ? 1 : 0;

    if (on) {
        func_0035E650(D_005033A0, code);
    } else {
        func_0035E730(D_005033A0, code);
    }
    D_0048FD9C += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CDAF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CDC00);

#ifdef NON_MATCHING
/* Calls func_0035EB20 with a colour on board slots op[0]..op[1]. */
s32 func_002CDE00(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 i = op[0];
    s32 last = op[1];
    s32 arg2 = (u16)(op[6] | (op[7] << 8));
    s32 arg3 = (u16)(op[8] | (op[9] << 8));
    UnkColor color;

    color.r = op[2];
    color.g = op[3];
    color.b = op[4];
    color.a = op[5];
    for (; i <= last; i++) {
        func_0035EB20(D_005033A0, i, &color, arg2, arg3);
    }
    D_0048FD9C += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CDE00);
#endif

#ifdef NON_MATCHING
/* Calls func_0035EBB0 on board slots op[0]..op[1]. */
s32 func_002CDEF0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 i = op[0];
    s32 last = op[1];
    u8 alpha = op[2];
    s32 arg2 = (u16)(op[3] | (op[4] << 8));
    s32 arg3 = (u16)(op[5] | (op[6] << 8));

    for (; i <= last; i++) {
        func_0035EBB0(D_005033A0, i, alpha, arg2, arg3);
    }
    D_0048FD9C += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CDEF0);
#endif

s32 func_002CDFD0(void) {
    D_0048FD9C += 5;
    return 1;
}

s32 func_002CDFF0(void) {
    D_0048FD9C += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CE010);

s32 func_002CE140(void) {
    D_0048FD9C += 8;
    return 1;
}

/* Sets or clears bit 5 of D_00492640 and tells the board bit 4 and bit 5. */
s32 func_002CE160(void) {
    if (D_0048FD40[D_0048FD9C]) {
        D_00492640.bit5 = 1;
    } else {
        D_00492640.bit5 = 0;
    }
    func_0035F250(D_005033A0, (u8)(D_00492640.bit4 & D_00492640.bit5));
    D_0048FD9C += 1;
    return 1;
}

s32 func_002CE220(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 i = op[0];
    UnkBoard *board = D_005033A0;

    if (board->sizes[i] == NULL) {
        D_0048FD9C += 1;
        return 1;
    }
    func_0035E3E0(board, i);
    D_0048FD9C += 1;
    return 1;
}

s32 func_002CE2A0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    func_0036C770(op[1], D_004869B0->entries[D_005033A0->unkD8]->clip, op[0], 0);
    D_0048FD9C += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002CE320(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    s32 i = op[0];
    s8 arg = op[1];
    UnkBoard *board = D_005033A0;

    if (Board_isValid(board, i)) {
        func_00339460(Stage_entry(board->ids[i]), arg);
    }
    D_0048FD9C += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CE320);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CE3F0);

s32 func_002CE580(void) {
    return jtbl_004155F0[D_0048FDA1]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CE5B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CE860);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CE980);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CEAA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CECB0);

s32 func_002CF120(void) {
    UnkActor *actor = &D_004FEA30[func_0032E310(D_0048FD40[D_0048FD9C], 0)];

    if (func_0032F510(D_004869B0->entries[actor->entry]->track)) {
        D_0048FD9C += 1;
        return 1;
    }
    return 0x80;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CF1B0);

s32 func_002CF300(void) {
    func_0032DE30((u8)func_0032E310(D_0048FD40[D_0048FD9C], 0));
    D_0048FD9C += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CF360);

/* The stage entry of an actor. */
UnkStageEntry *func_002CF4B0(UnkActor *actor) {
    return D_004869B0->entries[actor->entry];
}

s32 func_002CF4D0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    func_0032E630(op[0], op[1], op[2]);
    D_0048FD9C += 3;
    return 1;
}

s32 func_002CF520(void) {
    return 1;
}

s32 func_002CF530(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", func_002CF540);

