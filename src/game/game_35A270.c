#include "common.h"
#include "alchemy/igObject.h"

/* Two battle-screen packet builders, then the board at D_005033A0 (0x500 bytes,
 * func_0035A690 constructs it, func_0035AB40 is its deleting destructor).
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef igRef<igObject> UnkObjRef;

/* A command packet (game_341B00): bytes from 0x10, read at readPos and written at writePos. */
typedef struct UnkPacket {
    /* 0x00 */ s32 readPos;
    /* 0x04 */ s32 writePos;
    /* 0x08 */ char pad08[8];
    /* 0x10 */ u8 data[1];
} UnkPacket;

/* The battle manager at D_004FDFD0 (game_300F70): only the member this file reads. */
typedef struct UnkBattleMgr {
    /* 0x0000 */ char pad0000[0x3884];
    /* 0x3884 */ void *unk3884;
} UnkBattleMgr;

/* The int list of game_341B00 (func_00341C30 constructs, func_00341C40 destroys). */
typedef struct UnkIntNode UnkIntNode;
typedef struct UnkIntList {
    /* 0x00 */ UnkIntNode *head;
    /* 0x04 */ s32 count;
} UnkIntList;

typedef struct UnkSize {
    u8 w;
    u8 h;
} UnkSize;

/* A 16-byte cell of the board grid. */
typedef struct UnkCell {
    /* 0x00 */ char pad00[2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad04[0xA];
    /* 0x0E */ u8 bit0E_0 : 2;
    /* 0x0E */ u8 kind : 2;
    /* 0x0F */ char pad0F;
} UnkCell;

/* 8-byte entries of the board's table at 0xFE. */
typedef struct UnkBoardEntry {
    /* 0x00 */ u8 used : 1;
    /* 0x01 */ char pad01[7];
} UnkBoardEntry;

/* The board at D_005033A0 (0x500 bytes). */
typedef struct UnkBoard {
    /* 0x000 */ s32 unk00;
    /* 0x004 */ UnkSize *sizes[8];
    /* 0x024 */ s32 size;
    /* 0x028 */ u8 unk28[8];
    /* 0x030 */ UnkCell *cells;
    /* 0x034 */ s32 unk34;
    /* 0x038 */ s32 unk38;
    /* 0x03C */ s32 unk3C;
    /* 0x040 */ s32 unk40;
    /* 0x044 */ u8 unk44;
    /* 0x045 */ u8 unk45;
    /* 0x046 */ u8 unk46;
    /* 0x047 */ u8 unk47;
    /* 0x048 */ u8 unk48;
    /* 0x049 */ char pad49[3];
    /* 0x04C */ s32 unk4C;
    /* 0x050 */ u8 unk50[4];
    /* 0x054 */ s32 unk54;
    /* 0x058 */ UnkObjRef ref58;
    /* 0x05C */ UnkObjRef ref5C;
    /* 0x060 */ UnkObjRef ref60;
    /* 0x064 */ UnkObjRef ref64;
    /* 0x068 */ UnkObjRef ref68;
    /* 0x06C */ UnkObjRef ref6C;
    /* 0x070 */ UnkObjRef ref70;
    /* 0x074 */ UnkObjRef ref74;
    /* 0x078 */ UnkObjRef ref78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ UnkObjRef ref80;
    /* 0x084 */ UnkObjRef ref84;
    /* 0x088 */ s32 unk88;
    /* 0x08C */ char pad8C[0x20];
    /* 0x0AC */ UnkIntList listAC;
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ UnkObjRef refB8;
    /* 0x0BC */ UnkObjRef refBC;
    /* 0x0C0 */ UnkObjRef refC0;
    /* 0x0C4 */ UnkObjRef refC4;
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ UnkIntList listCC;
    /* 0x0D4 */ u8 unkD4;
    /* 0x0D5 */ u8 unkD5;
    /* 0x0D6 */ char padD6[2];
    /* 0x0D8 */ s32 unkD8;
    /* 0x0DC */ s32 unkDC;
    /* 0x0E0 */ s32 unkE0;
    /* 0x0E4 */ UnkObjRef refE4;
    /* 0x0E8 */ UnkObjRef refE8;
    /* 0x0EC */ UnkObjRef refEC;
    /* 0x0F0 */ UnkObjRef refF0;
    /* 0x0F4 */ s32 unkF4;
    /* 0x0F8 */ s32 unkF8;
    /* 0x0FC */ u8 unkFC;
    /* 0x0FD */ u8 unkFD;
    /* 0x0FE */ UnkBoardEntry entries[128];
    /* 0x4FE */ char pad4FE[2];
    UnkBoard();
} UnkBoard;

extern "C" {

extern u16 D_0048FDB4;
extern UnkBattleMgr *D_004FDFD0;
extern UnkBoard *D_005033A0;
extern void *D_005055C0;

void *func_0014F420(u32 size);
void func_0014F780(void *p);
void func_0030A2E0(UnkPacket *pkt, u16 value);
void func_0030B830(UnkPacket *pkt, s32 group, s32 n, s32 arg3);
char *func_0030BEF0(void *table, s32 group, s32 n, s32 arg3);
void *func_0030C410(void *font, s32 w, s32 h);
void func_0030C4F0(void *font, s32 flags);
s32 func_0030EBA0(void *font, const char *text, s32 arg2);
UnkIntNode *func_00341B00(UnkIntNode *node, s32 flags);
UnkIntList *func_00341C30(UnkIntList *list);
UnkIntList *func_00341C40(UnkIntList *list, s32 flags);
void func_00349E60(UnkPacket *pkt, s32 x, s32 y, s32 w, s32 h);
void func_003A5010(void *p, s32 flags);

s32 func_0035A270(UnkPacket *pkt, UnkPacket *text);
s32 func_0035A3A0(UnkPacket *pkt, UnkPacket *text);
s32 func_0035A580(void);
s32 func_0035A590(void);
s32 func_0035A5A0(void);
s32 func_0035A5B0(void);
s32 func_0035A5C0(void);
s32 func_0035A5D0(void);
void func_0035A5E0(void);
void func_0035A640(void);
UnkBoard *func_0035A690(UnkBoard *board);
UnkBoard *func_0035AB40(UnkBoard *board, s32 flags);
void func_0035CD70(UnkBoard *board, s32 arg1);

}

/* Draws a box sized to message 0x400 of group 6 and centres the message in it. */
s32 func_0035A270(UnkPacket *pkt, UnkPacket *text) {
    void *mem = func_0014F420(0x1A64);
    void *font = mem;
    s32 width;
    s32 boxWidth;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x20);
    }
    width = (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 6, 0x400, 0), 0);
    boxWidth = (width + 0x47) / 8 * 8;
    func_00349E60(pkt, 0x140 - boxWidth / 2, 0, boxWidth, 0x30);
    func_0030A2E0(pkt, 0x140 - width / 2);
    func_0030A2E0(pkt, 0);
    func_0030B830(text, 6, 0x400, 0);
    func_0030C4F0(font, 1);
    return 1;
}

/* Two lines: message 0x402 of group 6, then message D_0048FDB4 of group 2 followed by
 * message 0x404 of group 6; the box takes the wider line. */
#ifdef NON_MATCHING
s32 func_0035A3A0(UnkPacket *pkt, UnkPacket *text) {
    void *mem = func_0014F420(0x1A64);
    void *font = mem;
    u16 id;
    u16 width1;
    u16 width2;
    s32 width;
    s32 boxWidth;

    if (mem != NULL) {
        font = func_0030C410(mem, 0x280, 0x20);
    }
    id = D_0048FDB4;
    width1 = (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 6, 0x402, 0), 0);
    width2 = (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 2, id, 0), 0);
    width2 = (u16)(width2 + (u16)func_0030EBA0(font, func_0030BEF0(D_004FDFD0->unk3884, 6, 0x404, 0), 0));
    width = width2 < width1 ? width1 : width2;
    boxWidth = (width + 0x47) / 8 * 8;
    func_00349E60(pkt, 0x140 - boxWidth / 2, 0, boxWidth, 0x50);
    func_0030A2E0(pkt, 0x140 - width1 / 2);
    func_0030B830(text, 2, id, 0);
    func_0030A2E0(pkt, 0x140 - width2 / 2);
    func_0030C4F0(font, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035A3A0);
#endif

s32 func_0035A580(void) {
    return 1;
}

s32 func_0035A590(void) {
    return 1;
}

s32 func_0035A5A0(void) {
    return 1;
}

s32 func_0035A5B0(void) {
    return 1;
}

s32 func_0035A5C0(void) {
    return 1;
}

s32 func_0035A5D0(void) {
    return 1;
}

/* Recreates the board. */
void func_0035A5E0(void) {
    void *mem;
    UnkBoard *board;

    if (D_005033A0 != NULL) {
        func_0035AB40(D_005033A0, 1);
        D_005033A0 = NULL;
    }
    mem = func_0014F420(0x500);
    board = (UnkBoard *)mem;
    if (mem != NULL) {
        board = func_0035A690((UnkBoard *)mem);
    }
    D_005033A0 = board;
}

/* Deletes the board and the object at D_005055C0. */
void func_0035A640(void) {
    if (D_005055C0 != NULL) {
        func_003A5010(D_005055C0, 1);
        D_005055C0 = NULL;
    }
    func_0035AB40(D_005033A0, 1);
    D_005033A0 = NULL;
}

/* The board's inline constructor: clears every member and the entry table. */
#ifdef NON_MATCHING
UnkBoard *func_0035A690(UnkBoard *board) {
    s32 i;

    board->ref58._ptr = NULL;
    board->ref5C._ptr = NULL;
    board->ref60._ptr = NULL;
    board->ref64._ptr = NULL;
    board->ref68._ptr = NULL;
    board->ref6C._ptr = NULL;
    board->ref70._ptr = NULL;
    board->ref74._ptr = NULL;
    board->ref78._ptr = NULL;
    board->ref80._ptr = NULL;
    board->ref84._ptr = NULL;
    func_00341C30(&board->listAC);
    board->refB8._ptr = NULL;
    board->refBC._ptr = NULL;
    board->refC0._ptr = NULL;
    board->refC4._ptr = NULL;
    func_00341C30(&board->listCC);
    board->refE4._ptr = NULL;
    board->refE8._ptr = NULL;
    board->refEC._ptr = NULL;
    board->refF0._ptr = NULL;
    board->unkD8 = -1;
    board->unk00 = 0;
    board->unk54 = 0;
    board->unk7C = 0;
    board->unk88 = -1;
    board->unkDC = 0;
    board->unkE0 = 0;
    board->size = 0;
    board->cells = NULL;
    board->unk34 = 0;
    board->unk38 = 0;
    board->unk3C = 0;
    board->unk40 = 0;
    board->unk44 = 0;
    board->unk45 = 0;
    board->unk46 = 0xB;
    board->unk47 = 0;
    board->unk48 = 0;
    board->unk4C = 0;
    board->unkD4 = 0;
    board->unkD5 = 0;
    board->sizes[0] = NULL;
    board->sizes[1] = NULL;
    board->sizes[2] = NULL;
    board->sizes[3] = NULL;
    board->sizes[4] = NULL;
    board->sizes[5] = NULL;
    board->sizes[6] = NULL;
    board->sizes[7] = NULL;
    board->unk28[0] = 0;
    board->unk28[1] = 0;
    board->unk28[2] = 0;
    board->unk28[3] = 0;
    board->unk28[4] = 0;
    board->unk28[5] = 0;
    board->unk28[6] = 0;
    board->unk28[7] = 0;
    board->unk50[0] = 0;
    board->unk50[1] = 0;
    board->unk50[2] = 0;
    board->unk50[3] = 0;
    func_00341B00(board->listAC.head, 1);
    board->listAC.head = NULL;
    board->listAC.count = 0;
    func_00341B00(board->listCC.head, 1);
    board->listCC.head = NULL;
    board->listCC.count = 0;
    board->unkB4 = 0;
    board->unkC8 = -1;
    board->unkF4 = 0;
    board->unkFD = 0;
    board->unkF8 = 0;
    board->unkFC = 0;
    board->refEC = NULL;
    board->refF0 = NULL;
    board->refB8 = NULL;
    board->refC4 = NULL;
    board->refBC = NULL;
    for (i = 0; i < 128; i++) {
        board->entries[i].used = 0;
    }
    return board;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035A690);
#endif

/* The board's deleting destructor: the body clears it, then the members' destructors run. */
UnkBoard *func_0035AB40(UnkBoard *board, s32 flags) {
    if (board != NULL) {
        func_0035CD70(board, 1);
        board->refF0.~igRef();
        board->refEC.~igRef();
        board->refE8.~igRef();
        board->refE4.~igRef();
        func_00341C40(&board->listCC, -1);
        board->refC4.~igRef();
        board->refC0.~igRef();
        board->refBC.~igRef();
        board->refB8.~igRef();
        func_00341C40(&board->listAC, -1);
        board->ref84.~igRef();
        board->ref80.~igRef();
        board->ref78.~igRef();
        board->ref74.~igRef();
        board->ref70.~igRef();
        board->ref6C.~igRef();
        board->ref68.~igRef();
        board->ref64.~igRef();
        board->ref60.~igRef();
        board->ref5C.~igRef();
        board->ref58.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(board);
        }
    }
    return board;
}

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035B070);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035C240);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035CB90);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035CD70);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035D580);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035D610);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035DFA0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E0B0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E140);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E1D0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E3E0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E490);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E500);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E540);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E650);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E730);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E810);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E910);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035EA20);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035EB20);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035EBB0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035EC40);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035ECB0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035ED20);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035EFE0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035F250);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035F770);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035F950);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035FE40);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360360);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360860);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360D70);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360DF0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360E80);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003613E0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003618A0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00361900);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00361920);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00361A70);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00361BA0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00362380);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00362940);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00362BF0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003631A0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00363B20);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00363BD0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364420);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003646D0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364820);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364D50);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364D60);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364ED0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003651C0);
