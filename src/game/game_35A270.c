#include "common.h"
#include "alchemy/igObject.h"
#include <string.h>

/* Two battle-screen packet builders, then the board at D_005033A0 (0x500 bytes,
 * func_0035A690 constructs it, func_0035AB40 is its deleting destructor).
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef igRef<igObject> UnkObjRef;

typedef struct UnkVec3 {
    f32 x;
    f32 y;
    f32 z;
} UnkVec3;

typedef struct UnkVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} UnkVec4;

/* The records of the terrain table around D_004198EC (0x1C bytes; a bonus at 0x06). */
typedef struct UnkTerrain {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u16 unk06;
    /* 0x08 */ char pad08[0x14];
} UnkTerrain;

/* The camera object of D_005040E8 (virtual 0x78 updates it). */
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
} UnkView;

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

/* An RGBA colour, copied byte by byte. */
typedef struct UnkColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UnkColor;

/* A grid (0x58 bytes; func_003613E0 constructs it, func_003618A0 is its deleting destructor):
 * width, height, the cell data at 0x04 and a colour at 0x50. */
typedef struct UnkSize {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ void *data;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ char unk0C[0x10];
    /* 0x1C */ UnkColor unk1C;
    /* 0x20 */ UnkVec4 unk20;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ char pad38[0x18];
    /* 0x50 */ UnkColor color;
    /* 0x54 */ char pad54[4];
} UnkSize;

/* The cell's bit byte at 0x0E (func_003646D0 sets bit 0 and bit 1; game_32B1C0 reads a 2-bit
 * kind at bits 2-3). Copied as one byte. */
typedef struct UnkCellBits {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 kind : 2;
} UnkCellBits;

/* A 16-byte cell of the board grid. */
typedef struct UnkCell {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ s8 height;
    /* 0x0D */ u8 unk0D;
    /* 0x0E */ UnkCellBits bits;
    /* 0x0F: padding, not copied with the cell (func_00361920) */
} UnkCell;

/* 8-byte entries of the board's table at 0xFE. */
typedef struct UnkBoardEntry {
    /* 0x00 */ u8 used : 1;
    /* 0x01 */ char pad01[7];
} UnkBoardEntry;

/* A counted list of an Alchemy object (count at 0x08). */
typedef struct UnkCountList {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
} UnkCountList;

/* An Alchemy object with a list at 0x1C (the board's reference at 0xE4). */
class UnkListOwner : public igObject {
public:
    /* 0x08 */ char pad08[0x14];
    /* 0x1C */ UnkCountList *list;
};

/* The track view of a stage entry's object at 0xCC (vtable at 0xA4, game_32E630). */
class UnkEntryTrack {
public:
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ UnkColor color;
    /* 0x44 */ char pad44[0x60];
    /* 0xA4 vtable */
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void setColor(s32 arg0, s32 arg1, f32 r, f32 g, f32 b, f32 a);
};

/* The object func_002C4410 returns for a stage entry's member at 0x120. */
typedef struct UnkEntryLink {
    /* 0x000 */ char pad000[0x120];
    /* 0x120 */ char unk120[4];
} UnkEntryLink;

/* A stage entry (D_004869B0->entries): only the members this file uses. */
typedef struct UnkStageEntry {
    /* 0x000 */ char pad000[0xCC];
    /* 0x0CC */ UnkEntryTrack *track;
    /* 0x0D0 */ char padD0[0x24];
    /* 0x0F4 */ u16 unkF4;
    /* 0x0F6 */ char padF6[0x2A];
    /* 0x120 */ char unk120[4];
    /* 0x124 */ struct UnkStageEntry *prev;
    /* 0x128 */ struct UnkStageEntry *next;
    /* 0x12C */ char pad12C[0x44];
    /* 0x170 */ UnkIntList *unk170;
} UnkStageEntry;

typedef struct UnkStage {
    /* 0x0000 */ char pad0000[0x6E00];
    /* 0x6E00 */ UnkStageEntry *entries[256];
} UnkStage;

/* A board file: offsets of its blocks. */
typedef struct UnkBoardData {
    /* 0x00 */ s32 offsets[4];
} UnkBoardData;

/* The option byte D_00492640: func_0035EFE0 tests bits 4 and 5 together. */
typedef struct UnkOptionBits {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} UnkOptionBits;

/* The card data of a battle actor (0x130; UnkBattleInfo in game_341B00). */
typedef struct UnkActorInfo {
    /* 0x00 */ char pad00[2];
    /* 0x02 */ u16 id;
    /* 0x04 */ u8 owner;
    /* 0x05 */ u8 level;
    /* 0x06 */ char pad06[0xA];
    /* 0x10 */ UnkOptionBits bits10;
} UnkActorInfo;

/* The 0x240-byte battle actors at D_004FEA30 (UnkRecord240 / UnkSlotActor elsewhere). */
typedef struct UnkActor {
    /* 0x000 */ UnkVec4 pos;
    /* 0x010 */ char pad010[0x68];
    /* 0x078 */ u32 flags;
    /* 0x07C */ char pad07C[0xB4];
    /* 0x130 */ UnkActorInfo *info;
    /* 0x134 */ char pad134;
    /* 0x135 */ u8 unk135;
    /* 0x136 */ u8 unk136;
    /* 0x137 */ char pad137[0x1E];
    /* 0x155 */ UnkOptionBits bits155;
    /* 0x156 */ char pad156[0xEA];
} UnkActor;

/* The 14-byte card records of D_0041AB90: a 3-bit kind at bits 12-14 of the first halfword. */
typedef struct UnkCardDef {
    /* 0x00 */ u16 unk00 : 12;
    /* 0x00 */ u16 kind : 3;
    /* 0x02 */ u8 flags02;
    /* 0x03 */ char pad03[3];
    /* 0x06 */ u8 type : 5;
    /* 0x07 */ char pad07[7];
} UnkCardDef;

typedef void (*UnkActorStep1)(UnkActor *actor);
typedef void (*UnkActorStep)(UnkActor *actor, s32 arg1);

/* The objects of the table D_005055B8 (func_003A4780 is their deleting destructor). */
typedef struct UnkObj3A4780 UnkObj3A4780;

/* The board at D_005033A0 (0x500 bytes). */
typedef struct UnkBoard {
    /* 0x000 */ u32 flags;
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
    /* 0x054 */ UnkColor *colors;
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
    /* 0x0B4 */ UnkIntList **lists;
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
    /* 0x0DC */ s32 idCount;
    /* 0x0E0 */ s32 *ids;
    /* 0x0E4 */ igRef<UnkListOwner> refE4;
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
extern UnkStage *D_004869B0;
extern void *D_004869B8;
extern void *D_00486518;
extern UnkObj3A4780 **D_005055B8;

void func_0014F610(void *p);
UnkObjRef func_002143F0(UnkListOwner *owner, s32 index);
s32 func_002AC000(UnkStage *stage, const char *name, s32 arg2);
s32 func_002AD3D0(UnkStage *stage, s32 arg1, s32 arg2, u32 flags, void *data, s32 size);
void func_002ADCC0(UnkStage *stage, s32 id);
void func_002C4210(UnkEntryLink *link, s32 arg1, s32 arg2, f32 r, f32 g, f32 b, f32 a);
s32 func_002C4400(void *arg0);
UnkEntryLink *func_002C4410(void *arg0);
void func_00321EE0(void *arg0, s32 kind, igObject *object);
void func_00326140(void *arg0, s32 arg1);
void func_00341CB0(UnkIntList *list, s32 value);
s32 func_00341D70(UnkIntList *list, s32 index);
void func_003A4780(UnkObj3A4780 *obj, s32 flags);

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
void func_0035CB90(UnkBoard *board, u8 kind, s32 arg2, s32 arg3, UnkBoardData *data);
void func_0035CD70(UnkBoard *board, s32 flags);
s32 func_0035D580(const char *name);
void func_0035DFA0(UnkBoard *board, u16 id, s32 index);
void func_0035E0B0(UnkBoard *board, const char *name);
void func_0035E140(UnkVec3 *out, UnkBoard *board, s32 x, s32 y);
void func_0035E1D0(UnkBoard *board, u8 *data);
void func_0035E3E0(UnkBoard *board, s32 index);
void func_0035E490(UnkBoard *board, void *data, s32 index);
void func_0035E500(UnkBoard *board, u32 mask, s32 mode);
void func_0035E540(UnkBoard *board, s32 on);
void func_0035E650(UnkBoard *board, s32 arg1);
void func_0035E730(UnkBoard *board, s32 arg1);
void func_0035E810(UnkBoard *board, UnkColor *color, s32 arg2, s32 arg3);
void func_0035E910(UnkBoard *board, s32 alpha, s32 arg2, s32 arg3);
void func_0035EA20(UnkBoard *board, s32 arg1, s32 arg2, s32 arg3);
void func_0035EB20(UnkBoard *board, s32 i, UnkColor *color, s32 arg3, s32 arg4);
void func_0035EBB0(UnkBoard *board, s32 i, s32 alpha, s32 arg3, s32 arg4);
void func_0035EC40(UnkBoard *board, u16 mask);
void func_0035ECB0(UnkBoard *board, u16 mask);
UnkObjRef func_0035ED20(UnkBoard *board, u32 flags, s32 arg3, s32 arg4);
UnkObjRef func_003674E0(UnkBoard *board, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5);
void func_00321EC0(void *arg0, s32 kind, igObject *object);
void func_0035EFE0(UnkBoard *board);
void func_0035F250(UnkBoard *board, s32 show);
UnkObjRef func_00369D30(UnkBoard *board, s32 arg1, s32 arg2, f32 arg3);
extern UnkOptionBits D_00492640;
void func_00360D70(UnkBoard *board);
void func_00360DF0(UnkBoard *board);
void func_00361900(UnkSize *size, s32 arg1);
void func_00361A70(UnkBoard *board, UnkColor color, s32 arg2, s32 arg3);
void func_00325D30(void *arg0, s32 arg1, void *arg2, void *arg3);
void func_0033B490(UnkStageEntry *entry, UnkColor *color, s32 arg2, s32 arg3);
void func_00363B20(UnkActor *actor, s32 arg1);
void func_003631A0(UnkActor *actor, s32 arg1);
void func_00364ED0(UnkActor *actor);
void func_00364820(u8 index, s32 arg1);
void func_00364D50(u8 index);
void func_003646D0(u8 index);
void func_00364D60(u8 index);
void func_003651C0(u8 index, s32 mode);
void func_00362BF0(UnkActor *actor);
void *func_002C26B0(UnkVec4 *out, UnkVec4 *pos);
s32 func_002C2630(UnkBoard *board, void *pos);
s32 func_003A4EF0(UnkObj3A4780 **table);
void func_00362380(UnkActor *actor);
void func_00363BD0(UnkActor *actor, s32 arg1);
extern UnkActor D_004FEA30[];
extern UnkCardDef D_0041AB90[];
s32 func_0036BE80(UnkBoard *board, u16 id);
UnkSize *func_003613E0(void *mem, void *data, s32 arg2, s32 arg3);
UnkSize *func_00360E80(void *mem, u8 *data);
void func_00361920(UnkSize *size, s32 w, s32 h);
void func_0035F770(UnkBoard *board);
void func_00326870(void *arg0, UnkColor color);
void func_00379360(UnkView *view, UnkVec4 *range, s32 arg2, s32 arg3);
void func_00379400(UnkView *view, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
s32 func_00318890(u16 flag);
extern UnkView *D_005040E8;
extern u16 D_0048FF26;
extern UnkTerrain D_004198EC;
extern UnkTerrain D_00419908;
extern UnkTerrain D_0041995C;
extern UnkTerrain D_00419978;
extern UnkTerrain D_004199B0;
UnkSize *func_003618A0(UnkSize *size, s32 flags);

extern void *D_004FE0B8;
void *func_00319640(void *owner, s32 arg1, u32 size, s32 align);
void func_00338EA0(UnkStageEntry *entry, s32 on);
void func_00339030(UnkStageEntry *entry, s32 arg1);
void func_003391A0(UnkStageEntry *entry, s32 arg1);
void func_00339E10(UnkStageEntry *entry, UnkColor *color, s32 arg2, s32 arg3);
void func_0033A190(UnkStageEntry *entry, u8 alpha, s32 arg2, s32 arg3);
void func_0033A450(UnkStageEntry *entry, s32 arg1, s32 arg2, s32 arg3);

}

/* Stage entry `id` (every function from func_0035E0B0 on indexes the stage this way). */
static inline UnkStageEntry *Stage_entry(s32 id) {
    return D_004869B0->entries[id];
}

/* Whether slot `i` of the board's entry ids holds an entry (func_0035CD70, func_0035E540 and
 * eight more test it as a materialised bool). */
static inline bool Board_isValid(UnkBoard *board, s32 i) {
    return i >= 0 && i < board->idCount && board->ids[i] >= 0;
}

/* The card record of an actor: its card id, or for card 0x115 the record
 * 0x136 + 4 * actor[0x136] + rank, the rank from its level (func_00364D60 and twice in
 * func_00364ED0; func_00349300 in game_341B00 has the same block). */
static inline u16 Actor_cardId(UnkActor *actor) {
    u16 id = actor->info->id;
    s32 level;
    u8 rank;

    if (id == 0x115) {
        level = actor->info->level;
        if (level < 3) {
            rank = 0;
        } else if (level < 6) {
            rank = 1;
        } else if (level < 8) {
            rank = 2;
        } else {
            rank = 3;
        }
        id = rank + (actor->unk136 * 4 + 0x136);
    }
    return id;
}

/* The board's buffer free: the null test is part of it (func_0035CD70, func_003618A0). */
static inline void Board_free(void *p) {
    if (p != NULL) {
        func_0014F610(p);
    }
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
    board->flags = 0;
    board->colors = NULL;
    board->unk7C = 0;
    board->unk88 = -1;
    board->idCount = 0;
    board->ids = NULL;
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
    board->lists = NULL;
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

/* Loads a board: creates its stage entry from the data's first block, builds the grid from the
 * second (func_0035E1D0) and, when the third block is larger than 0x400 bytes, one int list
 * per grid cell and layer (16 per cell) from 0xFF-terminated byte runs. */
#ifdef NON_MATCHING
void func_0035CB90(UnkBoard *board, u8 kind, s32 arg2, s32 arg3, UnkBoardData *data) {
    s32 offset = data->offsets[1] + 4;
    u8 *p;
    s32 i;
    s32 j;
    UnkIntList *list;
    void *mem;

    board->unkD8 = func_002AD3D0(D_004869B0, arg2, arg3, 0x60000020, (u8 *)data + data->offsets[0],
                                 offset - data->offsets[0]);
    func_0035E1D0(board, (u8 *)data + offset);
    offset = data->offsets[2] + 8;
    if ((u32)((data->offsets[3] + 0xC) - offset) > 0x400) {
        p = (u8 *)data + offset;
        D_005033A0->lists = (UnkIntList **)func_0014F420(
            D_005033A0->sizes[0]->w * D_005033A0->sizes[0]->h * 16 * sizeof(UnkIntList *));
        for (i = 0; i < D_005033A0->sizes[0]->w * D_005033A0->sizes[0]->h; i++) {
            for (j = 0; j < 16; j++) {
                mem = func_0014F420(sizeof(UnkIntList));
                list = (UnkIntList *)mem;
                if (mem != NULL) {
                    list = func_00341C30((UnkIntList *)mem);
                }
                D_005033A0->lists[i * 16 + j] = list;
                while (*p != 0xFF) {
                    func_00341CB0(list, *p);
                    p++;
                }
                p++;
            }
        }
        board->flags |= 0x20000;
    }
    board->unk44 = kind;
    board->flags |= 1;
    board->unk45 = board->unk46 = 0xB;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035CB90);
#endif

/* Clears the board: deletes the objects of D_005055B8, the cell lists, the stage entries it
 * made, the grids and the references, and releases the references through D_00486518. */
#ifdef NON_MATCHING
void func_0035CD70(UnkBoard *board, s32 flags) {
    s32 i;
    s32 j;
    UnkObj3A4780 **slot;
    UnkStageEntry *entry;

    if (D_005055B8 != NULL) {
        for (i = 0; i < 64; i++) {
            slot = &D_005055B8[i];
            if (*slot != NULL) {
                if (*slot != NULL) {
                    func_003A4780(*slot, 1);
                    *slot = NULL;
                }
            }
        }
    }
    if (D_005033A0->lists != NULL) {
        for (i = 0; i < D_005033A0->sizes[0]->w * D_005033A0->sizes[0]->h; i++) {
            for (j = 0; j < 16; j++) {
                func_00341C40(D_005033A0->lists[i * 16 + j], 1);
            }
        }
        Board_free(D_005033A0->lists);
        D_005033A0->lists = NULL;
    }
    if (flags & 1) {
        for (i = 0; i < board->listCC.count; i++) {
            func_002ADCC0(D_004869B0, func_00341D70(&board->listCC, i));
        }
        func_00341B00(board->listCC.head, 1);
        board->listCC.head = NULL;
        board->listCC.count = 0;
    }
    func_00326140(D_004869B8, board->unk40);
    if (board->refE4 != NULL) {
        func_00321EE0(D_00486518, 6, board->refE4);
        for (i = 0; i < (board->refE4->list != NULL ? board->refE4->list->count : 0); i++) {
            func_002143F0(board->refE4, i);
        }
        board->refE4 = NULL;
    }
    if (board->unkD8 >= 0) {
        func_002ADCC0(D_004869B0, board->unkD8);
        board->unkD8 = -1;
    }
    for (i = 0; i < D_005033A0->idCount; i++) {
        if (Board_isValid(board, i)) {
            entry = Stage_entry(board->ids[i]);
            if (entry->unk170 != NULL) {
                func_00341C40(entry->unk170, 1);
                entry->unk170 = NULL;
            }
            func_002ADCC0(D_004869B0, board->ids[i]);
        }
    }
    if (board->idCount > 0) {
        Board_free(board->ids);
        Board_free(board->colors);
        board->ids = NULL;
        board->colors = NULL;
    }
    board->idCount = 0;
    board->ref6C = NULL;
    board->ref70 = NULL;
    board->ref74 = NULL;
    board->ref78 = NULL;
    for (i = 0; i < 8; i++) {
        if (board->sizes[i] != NULL) {
            func_003618A0(board->sizes[i], 1);
            board->sizes[i] = NULL;
        }
    }
    if (board->cells != NULL) {
        Board_free(board->cells);
        board->cells = NULL;
    }
    if (board->ref5C != NULL) {
        func_00321EE0(D_00486518, 0xA, board->ref5C);
        board->ref5C = NULL;
    }
    if (D_005033A0->ref58 != NULL) {
        func_00321EE0(D_00486518, 9, board->ref58);
        board->ref58 = NULL;
    }
    if (board->refB8 != NULL) {
        func_00321EE0(D_00486518, 9, board->refB8);
        board->refB8 = NULL;
    }
    if (board->ref60 != NULL) {
        func_00321EE0(D_00486518, 8, board->ref60);
        board->ref60 = NULL;
    }
    if (board->ref64 != NULL) {
        func_00321EE0(D_00486518, 1, board->ref64);
        board->ref64 = NULL;
    }
    if (board->ref68 != NULL) {
        func_00321EE0(D_00486518, 9, board->ref68);
        board->ref68 = NULL;
    }
    if (board->ref80 != NULL) {
        func_00321EE0(D_00486518, 9, board->ref80);
        board->ref80 = NULL;
    }
    if (board->refC4 != NULL) {
        func_00321EE0(D_00486518, 9, board->refC4);
        board->refC4 = NULL;
    }
    if (board->refBC != NULL) {
        func_00321EE0(D_00486518, 9, board->refBC);
        board->refBC = NULL;
    }
    if (board->ref84 != NULL) {
        func_00321EE0(D_00486518, 1, board->ref84);
        board->ref84 = NULL;
    }
    board->flags = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035CD70);
#endif

/* The number after the first '_' of a name, or -1 when nothing follows it. */
#ifdef NON_MATCHING
s32 func_0035D580(const char *name) {
    s32 i;
    s32 n;

    for (i = 0; name[i] != 0; i++) {
        if (name[i] == '_') {
            break;
        }
    }
    i++;
    if (name[i] == 0) {
        return -1;
    }
    n = 0;
    while (name[i] >= '0' && name[i] <= '9') {
        n = n * 10 + (name[i] - '0');
        i++;
    }
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035D580);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035D610);

/* Links stage entry `index` after the board's entry and stores `id` in it; first resets the
 * colours of its attached object and track. */
#ifdef NON_MATCHING
void func_0035DFA0(UnkBoard *board, u16 id, s32 index) {
    UnkStageEntry *entry = D_004869B0->entries[index];
    UnkStageEntry *parent = D_004869B0->entries[D_005033A0->unkD8];

    if (func_002C4410(&entry->unk120) != NULL &&
        (func_002C4400(&func_002C4410(&entry->unk120)->unk120) & 2)) {
        func_002C4210(func_002C4410(&entry->unk120), 0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
    }
    if (entry->track != NULL) {
        entry->track->setColor(0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
    }
    if (parent->next != NULL) {
        parent->next->prev = entry;
        entry->next = parent->next;
    }
    entry->prev = parent;
    parent->next = entry;
    entry->unkF4 = id;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035DFA0);
#endif

/* Unlinks the stage entry named `name`. */
#ifdef NON_MATCHING
void func_0035E0B0(UnkBoard *board, const char *name) {
    UnkStageEntry *entry = Stage_entry(func_002AC000(D_004869B0, name, 0));

    if (entry->prev != NULL && entry->next != NULL) {
        entry->prev->next = entry->next;
        entry->next->prev = entry->prev;
    } else if (entry->prev != NULL) {
        entry->prev->next = NULL;
    } else if (entry->next != NULL) {
        entry->next->prev = NULL;
    }
    entry->prev = NULL;
    entry->next = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E0B0);
#endif

/* The position of cell (x, y) of the current grid: x * 10 + 5, its height * 1.25, y * 10 + 5. */
#ifdef NON_MATCHING
void func_0035E140(UnkVec3 *out, UnkBoard *board, s32 x, s32 y) {
    f32 px = 5.0f + 10.0f * x;
    f32 pz = 5.0f + 10.0f * y;
    f32 py = 1.25f * board->cells[x + y * board->sizes[board->size]->w].height;

    out->x = px;
    out->y = py;
    out->z = pz;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E140);
#endif

/* Builds the grids from a table of self-relative offsets (a grid per entry, up to two equal
 * offsets), makes grid 0 current and sets the stage's colour and the camera from it. */
#ifdef NON_MATCHING
void func_0035E1D0(UnkBoard *board, u8 *data) {
    s32 i;
    s32 start;
    void *mem;
    UnkSize *size;
    UnkVec4 range;
    UnkColor color;

    board->flags |= 1;
    memset(board->sizes, 0, sizeof(board->sizes));
    for (i = 0; i >= 0; i++) {
        start = ((s32 *)data)[i] + i * 4;
        if (start == ((s32 *)data)[i + 1] + (i + 1) * 4) {
            i = -2;
        } else {
            mem = func_0014F420(0x58);
            size = (UnkSize *)mem;
            if (mem != NULL) {
                size = func_00360E80(mem, data + start);
            }
            board->sizes[i] = size;
        }
    }
    board->size = 0;
    board->cells = (UnkCell *)func_0014F420(
        board->sizes[board->size]->w * board->sizes[board->size]->h * 16);
    memcpy(board->cells, board->sizes[0]->data,
           board->sizes[board->size]->w * board->sizes[board->size]->h * 16);
    color.r = board->sizes[0]->unk1C.r;
    color.g = board->sizes[0]->unk1C.g;
    color.b = board->sizes[0]->unk1C.b;
    color.a = board->sizes[0]->unk1C.a;
    func_00326870(D_004869B8, color);
    board->unk40 = 0;
    func_00361900(board->sizes[0], board->unk40);
    size = board->sizes[board->size];
    if (size->unk30 > 0.0f) {
        range = size->unk20;
        func_00379360(D_005040E8, &range, 0, 0);
        func_00379400(D_005040E8, 0, 0, board->sizes[board->size]->unk30,
                      board->sizes[board->size]->unk34);
        D_005040E8->camera->update(1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E1D0);
#endif

/* Makes grid `index` current: the cells are a copy of its cell data. */
#ifdef NON_MATCHING
void func_0035E3E0(UnkBoard *board, s32 index) {
    UnkSize *size;

    if (board->cells != NULL) {
        Board_free(board->cells);
    }
    size = board->sizes[index];
    board->cells = (UnkCell *)func_00319640(D_004FE0B8, -2, size->w * size->h * 16, 0x10);
    size = board->sizes[index];
    memcpy(board->cells, size->data, size->w * size->h * 16);
    board->size = index;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E3E0);
#endif

/* Creates grid `index` from its data. */
void func_0035E490(UnkBoard *board, void *data, s32 index) {
    void *mem = func_0014F420(0x58);
    UnkSize *size = (UnkSize *)mem;

    if (mem != NULL) {
        size = func_003613E0(mem, data, 0, 0);
    }
    board->sizes[index] = size;
}

/* Sets (mode < 0), adds (mode > 0) or clears (mode 0) flag bits. */
void func_0035E500(UnkBoard *board, u32 mask, s32 mode) {
    if (mode < 0) {
        board->flags = mask;
    } else if (mode != 0) {
        board->flags |= mask;
    } else {
        board->flags &= ~mask;
    }
}

/* Shows or hides the board's stage entry and every entry it made. */
#ifdef NON_MATCHING
void func_0035E540(UnkBoard *board, s32 on) {
    s32 i;

    if (on) {
        board->flags |= 2;
    } else {
        board->flags &= ~2;
    }
    if (board->unkD8 >= 0) {
        func_00338EA0(Stage_entry(board->unkD8), on);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_00338EA0(Stage_entry(board->ids[i]), on);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E540);
#endif

#ifdef NON_MATCHING
void func_0035E650(UnkBoard *board, s32 arg1) {
    s32 i;

    if (board->unkD8 >= 0) {
        func_00339030(Stage_entry(board->unkD8), arg1);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_00339030(Stage_entry(board->ids[i]), arg1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E650);
#endif

#ifdef NON_MATCHING
void func_0035E730(UnkBoard *board, s32 arg1) {
    s32 i;

    if (board->unkD8 >= 0) {
        func_003391A0(Stage_entry(board->unkD8), arg1);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_003391A0(Stage_entry(board->ids[i]), arg1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E730);
#endif

/* Sets the colour of the board's stage entry and of every entry it made. */
#ifdef NON_MATCHING
void func_0035E810(UnkBoard *board, UnkColor *color, s32 arg2, s32 arg3) {
    s32 i;

    if (board->unkD8 >= 0) {
        func_00339E10(Stage_entry(board->unkD8), color, arg2, arg3);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_00339E10(Stage_entry(board->ids[i]), color, arg2, arg3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E810);
#endif

/* Sets the alpha of the board's stage entry and of every entry it made. */
#ifdef NON_MATCHING
void func_0035E910(UnkBoard *board, s32 alpha, s32 arg2, s32 arg3) {
    s32 i;

    if (board->unkD8 >= 0) {
        func_0033A190(Stage_entry(board->unkD8), alpha, arg2, arg3);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_0033A190(Stage_entry(board->ids[i]), alpha, arg2, arg3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035E910);
#endif

#ifdef NON_MATCHING
void func_0035EA20(UnkBoard *board, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;

    if (board->unkD8 >= 0) {
        func_0033A450(Stage_entry(board->unkD8), arg1, arg2, arg3);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_0033A450(Stage_entry(board->ids[i]), arg1, arg2, arg3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035EA20);
#endif

/* Sets the colour of the entry the board made at `i`. */
void func_0035EB20(UnkBoard *board, s32 i, UnkColor *color, s32 arg3, s32 arg4) {
    if (Board_isValid(board, i)) {
        func_00339E10(Stage_entry(board->ids[i]), color, arg3, arg4);
    }
}

/* Sets the alpha of the entry the board made at `i`. */
void func_0035EBB0(UnkBoard *board, s32 i, s32 alpha, s32 arg3, s32 arg4) {
    if (Board_isValid(board, i)) {
        func_0033A190(Stage_entry(board->ids[i]), alpha, arg3, arg4);
    }
}

/* Sets flag bits in every cell of the current grid. */
#ifdef NON_MATCHING
void func_0035EC40(UnkBoard *board, u16 mask) {
    UnkCell *cell = board->cells;
    s32 i;

    for (i = 0; i < board->sizes[board->size]->w * board->sizes[board->size]->h; i++) {
        cell->flags |= mask;
        cell++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035EC40);
#endif

/* Keeps only the flag bits `mask` in every cell of the current grid. */
#ifdef NON_MATCHING
void func_0035ECB0(UnkBoard *board, u16 mask) {
    UnkCell *cell = board->cells;
    s32 i;

    for (i = 0; i < board->sizes[board->size]->w * board->sizes[board->size]->h; i++) {
        cell->flags &= mask;
        cell++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035ECB0);
#endif

/* Recreates the board's highlight objects (D_005033A0's func_003674E0): the one at 0x60 when
 * `flags` has bit 14 or 15, then the one at 0x58, each released and re-added through
 * D_00486518. */
#ifdef NON_MATCHING
UnkObjRef func_0035ED20(UnkBoard *board, u32 flags, s32 arg3, s32 arg4) {
    if (flags & 0xC000) {
        if (board->ref60 != NULL) {
            func_00321EE0(D_00486518, 8, board->ref60);
            board->ref60 = NULL;
        }
        board->ref60 = func_003674E0(D_005033A0, 0x1000, 0, -1, arg4, 0.1f);
        func_00321EC0(D_00486518, 8, board->ref60);
    }
    if (board->ref58 != NULL) {
        func_00321EE0(D_00486518, 9, board->ref58);
        board->ref58 = NULL;
    }
    board->ref58 = func_003674E0(D_005033A0, flags, 0, arg3, arg4, 0.1f);
    func_00321EC0(D_00486518, 9, board->ref58);
    return UnkObjRef();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035ED20);
#endif

/* Clears cell flag bits 0, 4 and 6, releases the highlights at 0xB8 and 0x60, and remakes the
 * one at 0x58 when both option bits of D_00492640 are set. */
#ifdef NON_MATCHING
void func_0035EFE0(UnkBoard *board) {
    UnkCell *cell = board->cells;
    s32 i;

    for (i = 0; i < board->sizes[board->size]->w * board->sizes[board->size]->h; i++) {
        cell->flags &= 0xFFAE;
        cell++;
    }
    if (board->ref58 != NULL) {
        func_00321EE0(D_00486518, 9, board->ref58);
        board->ref58 = NULL;
        if (D_00492640.bit4 & D_00492640.bit5) {
            board->ref58 = func_003674E0(D_005033A0, 0x20, 0, -1, 0x20000000, 0.1f);
            func_00321EC0(D_00486518, 9, board->ref58);
        }
    }
    if (board->refB8 != NULL) {
        func_00321EE0(D_00486518, 9, board->refB8);
        board->refB8 = NULL;
    }
    if (board->ref60 != NULL) {
        func_00321EE0(D_00486518, 8, board->ref60);
        board->ref60 = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035EFE0);
#endif

/* Remakes the highlights at 0x58 and 0x64 (show) or releases them; the kind passed to
 * D_00486518 is 10 while flag 0x200000 is set (state byte 0x45 = 0xD), else 9. */
#ifdef NON_MATCHING
void func_0035F250(UnkBoard *board, s32 show) {
    u32 flags;
    s32 mode;
    s32 oldKind = (board->flags & 0x200000) ? 0xA : 9;
    s32 kind = 9;

    if (board->unk45 == 0xD) {
        board->flags |= 0x200000;
        kind = 0xA;
    } else {
        board->flags &= ~0x200000;
    }
    if (show) {
        if (board->ref58 != NULL) {
            func_00321EE0(D_00486518, oldKind, board->ref58);
            board->ref58 = NULL;
        }
        if (board->ref64 != NULL) {
            func_00321EE0(D_00486518, 1, board->ref64);
            board->ref64 = NULL;
        }
        flags = D_005033A0->flags;
        mode = 0x20;
        if (flags & 0x40) {
            mode |= 0x600;
        }
        if (flags & 0x80) {
            mode |= 0x40;
        }
        if (flags & 0x100) {
            mode |= 0x80;
        }
        board->ref58 = func_003674E0(D_005033A0, mode, 0, -1, 0x20000000, 0.1f);
        board->ref64 = func_00369D30(D_005033A0, 0, 0x40000000, 0.2f);
        func_00321EC0(D_00486518, 1, board->ref64);
        func_00321EC0(D_00486518, kind, board->ref58);
        return;
    }
    if (board->ref58 != NULL) {
        func_00321EE0(D_00486518, oldKind, board->ref58);
        board->ref58 = NULL;
        flags = D_005033A0->flags;
        if (flags & 0x40) {
            board->ref58 = func_003674E0(D_005033A0, 0x600, 0, -1, 0x20000000, 0.1f);
            func_00321EC0(D_00486518, kind, board->ref58);
        } else if (flags & 0x80) {
            board->ref58 = func_003674E0(D_005033A0, 0xC0, 0, -1, 0x20000000, 0.1f);
            func_00321EC0(D_00486518, kind, board->ref58);
        }
    }
    if (board->ref64 != NULL) {
        func_00321EE0(D_00486518, 1, board->ref64);
        board->ref64 = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035F250);
#endif

/* In stages 2, 0x13, 0x17 and 0x31, adds a terrain bonus to the value at 0x06 of every cell
 * whose id is a special terrain (0x600-0x602 depend on game flag 0x43E). */
#ifdef NON_MATCHING
void func_0035F770(UnkBoard *board) {
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    UnkCell *cell;

    if (D_0048FF26 == 2 || D_0048FF26 == 0x17 || D_0048FF26 == 0x13 || D_0048FF26 == 0x31) {
        h = board->sizes[board->size]->h;
        w = board->sizes[board->size]->w;
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                cell = &board->cells[x + y * board->sizes[board->size]->w];
                switch (cell->id) {
                case 0xA12:
                    cell->unk06 += D_0041995C.unk06;
                    break;
                case 0xB02:
                    cell->unk06 += D_00419978.unk06;
                    break;
                case 0x325:
                    cell->unk06 += D_004199B0.unk06;
                    break;
                case 0x600:
                case 0x601:
                case 0x602:
                    if (func_00318890(0x43E)) {
                        cell->unk06 += D_00419908.unk06;
                    } else {
                        cell->unk06 += D_004198EC.unk06;
                    }
                    break;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035F770);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035F950);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_0035FE40);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360360);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360860);

/* Saves the colour of every entry the board made (their tracks' colour at 0x40). */
#ifdef NON_MATCHING
void func_00360D70(UnkBoard *board) {
    s32 i;

    for (i = 0; i < board->idCount; i++) {
        if (board->ids[i] >= 0) {
            board->colors[i] = D_004869B0->entries[board->ids[i]]->track->color;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360D70);
#endif

/* Restores the colours func_00360D70 saved. */
#ifdef NON_MATCHING
void func_00360DF0(UnkBoard *board) {
    s32 i;

    for (i = 0; i < board->idCount; i++) {
        if (board->ids[i] >= 0) {
            func_00339E10(D_004869B0->entries[board->ids[i]], &board->colors[i], 0, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360DF0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00360E80);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003613E0);

/* The grid's deleting destructor. */
UnkSize *func_003618A0(UnkSize *size, s32 flags) {
    if (size != NULL) {
        Board_free(size->data);
        if ((s16)flags > 0) {
            func_0014F780(size);
        }
    }
    return size;
}

void func_00361900(UnkSize *size, s32 arg1) {
    func_00325D30(D_004869B8, arg1, &size->unk0C, &size->unk08);
}

/* Resizes a grid to w x h, keeping the cells that still fit. */
#ifdef NON_MATCHING
void func_00361920(UnkSize *size, s32 w, s32 h) {
    UnkCell *cells = (UnkCell *)func_00319640(D_004FE0B8, -2, h * (w * 16), 0x10);
    s32 x;
    s32 y;

    for (y = 0; y < size->h; y++) {
        for (x = 0; x < size->w; x++) {
            if (x < w && y < h) {
                UnkCell *dst = &cells[x + y * w];
                UnkCell *src = &((UnkCell *)size->data)[x + y * size->w];

                dst->id = src->id;
                dst->flags = src->flags;
                dst->unk04 = src->unk04;
                dst->unk05 = src->unk05;
                dst->unk06 = src->unk06;
                dst->unk08 = src->unk08;
                dst->unk0A = src->unk0A;
                dst->height = src->height;
                dst->unk0D = src->unk0D;
                dst->bits = src->bits;
            }
        }
    }
    Board_free(size->data);
    size->data = cells;
    size->w = w;
    size->h = h;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00361920);
#endif

/* Sets the current grid's colour and the colour of the board's stage entry and of every entry
 * it made. */
#ifdef NON_MATCHING
void func_00361A70(UnkBoard *board, UnkColor color, s32 arg2, s32 arg3) {
    UnkSize *size = board->sizes[board->size];
    s32 i;

    size->color.r = color.r;
    size->color.g = color.g;
    size->color.b = color.b;
    size->color.a = color.a;
    if (board->unkD8 >= 0) {
        func_0033B490(Stage_entry(board->unkD8), &color, arg2, arg3);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_0033B490(Stage_entry(board->ids[i]), &color, arg2, arg3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00361A70);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00361BA0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00362380);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00362940);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00362BF0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003631A0);

/* Sets cell flag 0x40 on every cell of the current grid whose id func_0036BE80 counts. */
#ifdef NON_MATCHING
void func_00363B20(UnkActor *actor, s32 arg1) {
    UnkCell *cell = D_005033A0->cells;
    s32 i;

    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h;
         i++) {
        if (func_0036BE80(D_005033A0, cell->id) > 0) {
            cell->flags |= 0x40;
        }
        cell++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00363B20);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00363BD0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364420);

/* Clears cell flag 1 and every cell's mark (byte 0x04 = 0xFF, bits 0-1), then runs
 * func_00362380 on actor `index`; the step list is a local copy of the template D_00417150. */
#ifdef NON_MATCHING
void func_003646D0(u8 index) {
    UnkActor *actor = &D_004FEA30[index];
    UnkActorStep1 steps[1] = { func_00362380 };
    UnkCell *cell = D_005033A0->cells;
    s32 i;

    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h;
         i++) {
        cell->flags &= ~1;
        cell++;
    }
    cell = D_005033A0->cells;
    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h;
         i++) {
        cell->unk04 = 0xFF;
        cell->bits.bit0 = 0;
        cell->bits.bit1 = 0;
        cell++;
    }
    steps[0](actor);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003646D0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364820);

void func_00364D50(u8 index) {
    func_00364820(index, 0);
}

/* Clears cell flag 0x80 and, for a card whose kind (bits 12-14 of its record in D_0041AB90) is
 * 3, runs func_00363BD0 on actor `index` twice (0, then 1). Card 0x115 picks its record by
 * level, as func_00349300 does. */
#ifdef NON_MATCHING
void func_00364D60(u8 index) {
    UnkActor *actor = &D_004FEA30[index];
    UnkActorStep steps[1] = { func_00363BD0 };
    UnkCell *cell = D_005033A0->cells;
    s32 i;
    u16 kind;

    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h;
         i++) {
        cell->flags &= ~0x80;
        cell++;
    }
    kind = D_0041AB90[Actor_cardId(actor)].kind;
    if (kind == 3) {
        steps[0](actor, 0);
        steps[0](actor, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364D60);
#endif

/* Clears cell flags 0x40 and 0x80 and every cell's mark, then runs the actor's step: the
 * second of the template D_00417168 once for a card of type 0x15, else the first with 0 and 1;
 * a card with flag 0x10 also clears flags 0x40/0x80 on the actor's own cell. */
#ifdef NON_MATCHING
void func_00364ED0(UnkActor *actor) {
    UnkActorStep steps[2] = { func_003631A0, func_00363B20 };
    UnkCell *cell = D_005033A0->cells;
    s32 i;
    s32 x;
    s32 z;

    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h;
         i++) {
        cell->flags &= ~0xC0;
        cell++;
    }
    cell = D_005033A0->cells;
    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h;
         i++) {
        cell->unk04 = 0xFF;
        cell->bits.bit0 = 0;
        cell->bits.bit1 = 0;
        cell++;
    }
    if (D_0041AB90[Actor_cardId(actor)].type == 0x15) {
        steps[1](actor, 0);
    } else {
        steps[0](actor, 0);
        steps[0](actor, 1);
    }
    if (D_0041AB90[Actor_cardId(actor)].flags02 & 0x10) {
        x = actor->pos.x / 10.0f;
        z = actor->pos.z / 10.0f;
        D_005033A0->cells[x + z * D_005033A0->sizes[D_005033A0->size]->w].flags &= ~0xC0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_00364ED0);
#endif

/* Clears cell flag 0x10 and, unless the actor's card has bit 3 of 0x10 set (mode 2 ignores
 * it) or byte 0x135 is 0, resets every cell's byte 0x05 to 0xFF and bits 0-1, runs
 * func_00362BF0 on the actor and sets bit 0 of 0x155 when an active actor of another side (or
 * any side with game flag 0x43D) stands on a cell with flag 0x10, or func_003A4EF0 reports
 * one. */
#ifdef NON_MATCHING
void func_003651C0(u8 index, s32 mode) {
    UnkActor *actor = &D_004FEA30[index];
    UnkActorStep1 steps[1] = { func_00362BF0 };
    UnkCell *cell = D_005033A0->cells;
    UnkActor *other;
    UnkBoard *board;
    UnkVec4 pos;
    UnkVec4 out;
    s32 i;

    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h;
         i++) {
        cell->flags &= ~0x10;
        cell++;
    }
    if ((u8)mode != 2 && actor->info->bits10.bit3) {
        return;
    }
    if (actor->unk135 == 0) {
        return;
    }
    cell = D_005033A0->cells;
    for (i = 0; i < D_005033A0->sizes[D_005033A0->size]->w * D_005033A0->sizes[D_005033A0->size]->h;
         i++) {
        cell->unk05 = 0xFF;
        cell->bits.bit0 = 0;
        cell->bits.bit1 = 0;
        cell++;
    }
    steps[0](actor);
    actor->bits155.bit0 = 0;
    for (i = 0; i < 32; i++) {
        other = &D_004FEA30[i];
        if (!(other->flags & 1)) {
            continue;
        }
        if (actor->info->owner != other->info->owner || func_00318890(0x43D)) {
            pos = other->pos;
            board = D_005033A0;
            if (board->cells[func_002C2630(board, func_002C26B0(&out, &pos))].flags & 0x10) {
                actor->bits155.bit0 = 1;
                break;
            }
        }
    }
    if (!actor->bits155.bit0 && D_005055B8 != NULL && func_003A4EF0(D_005055B8) > 0) {
        actor->bits155.bit0 = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A270", func_003651C0);
#endif
