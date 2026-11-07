#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include "common.h"
#include "game/actor.h"
#include "game/ai.h"

/* The battle's shared state (docs/game-engine.md, "Event scripts" and "Battle actors"): the
 * attack in progress (attacker D_004FE0E0, target D_004FE0E4, a state block per side at
 * D_004FE10C/D_004FE128, the flags D_004FE148) and the battle state block at D_0048FDE0. */

/* A side's attack state (0x1C bytes): D_004FE10C for the attacker and D_004FE128 for the target.
 * func_0032B620 computes an attack into it (the damage at 0x06), func_0032BFF0 and
 * func_0032C2A0 update it from an actor's record. The split names some members on their own
 * (D_004FE112, D_004FE11E, D_004FE120; D_004FE13A, D_004FE13C). */
typedef struct UnkSlotState {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ char pad02[4];
    /* 0x06 */ s16 damage;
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
    /* 0x17 */ char pad17[5];
} UnkSlotState;

/* The attack flags at D_004FE148 (func_002E1080 sets mode 3 and bit 2; func_002E1420 jumps on
 * the mode). */
typedef struct UnkAttackFlags {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 side : 2;
    u8 mode : 2;
    u8 bit7 : 1;
} UnkAttackFlags;

/* A player record of the battle state (0x54 bytes from 0x8C8, indexed by the player
 * D_0048FF30; the split names members D_004906A8-D_0049070D). */
typedef struct UnkPlayer {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ char pad04[0x14];
    /* 0x18 */ u32 unk18;
    /* 0x1C */ UnkBits8 bits1C;
    /* 0x1D */ char pad1D[0x37];
} UnkPlayer;

/* The AI settings from 0x948: 0x80 bytes into the player records, so the second player's
 * record and the first actors' settings share bytes (both layouts come from the code; see
 * docs/game-structs.md). */
typedef struct UnkBattleAIParams {
    /* 0x00 */ char pad00[0x80];
    /* 0x80 */ UnkAIParam params[32];
} UnkBattleAIParams;

/* The battle state block at D_0048FDE0 (view): game flags from 0x04 (func_003189D0), the
 * actors' card records from 0x3A0, the player records from 0x8C8 and 400 8-byte records from
 * 0x19F8 (func_002E0110 clears them). */
typedef struct UnkBattleState {
    /* 0x0000 */ char pad0000[0x3A0];
    /* 0x03A0 */ UnkActorInfo infos[32];
    /* 0x08A0 */ char pad08A0[0x28];
    /* 0x08C8 */ union {
        UnkPlayer players[2];
        UnkBattleAIParams ai;
    };
    /* 0x0F08 */ char pad0F08[0xAF0];
    /* 0x19F8 */ u8 records[0x190][8];
} UnkBattleState;

/* A text buffer (game_309F50's UnkTextBuf; the packets of game_341B00 are the same type). */
typedef struct UnkPanelText {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 count;
    /* 0x08 */ char pad08[8];
    /* 0x10 */ u8 buf[0x100];
} UnkPanelText;

/* A text panel of the manager's message table (game_309F50's UnkTextWindow, 0x1A64 bytes;
 * view). func_00305E80 returns one for an object of the manager. */
typedef struct UnkBattlePanel {
    /* 0x0000 */ char pad0000[0x404];
    /* 0x0404 */ u8 chars[0x402];
    /* 0x0806 */ u16 pos;
    /* 0x0808 */ char pad0808[4];
    /* 0x080C */ UnkPanelText text;
    /* 0x091C */ char pad091C[0x1100];
    /* 0x1A1C */ u32 flags;
    /* 0x1A20 */ s16 x;
    /* 0x1A22 */ s16 y;
    /* 0x1A24 */ char pad1A24[8];
    /* 0x1A2C */ s16 unk1A2C;
    /* 0x1A2E */ s16 unk1A2E;
    /* 0x1A30 */ u16 unk1A30;
    /* 0x1A32 */ u16 unk1A32;
    /* 0x1A34 */ char pad1A34[8];
    /* 0x1A3C */ f32 unk1A3C;
    /* 0x1A40 */ char pad1A40[0xC];
    /* 0x1A4C */ f32 speed;
    /* 0x1A50 */ u8 unk1A50_0 : 7;
    /* 0x1A50 */ u8 cursor : 1;
    /* 0x1A51 */ char pad1A51[3];
    /* 0x1A54 */ u8 unk1A54_0 : 1;
    /* 0x1A54 */ u8 unk1A54_1 : 7;
} UnkBattlePanel;

/* The manager's message table at 0x3884 (game_309F50's UnkMsgTable; view). */
typedef struct UnkBattleMsgs {
    /* 0x000 */ char pad000[0x200];
    /* 0x200 */ UnkBattlePanel *panels[64];
} UnkBattleMsgs;

/* An object of the manager's table (view; game_2F8650 has a fuller one). */
typedef struct UnkBattleObj {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ s32 flags;
} UnkBattleObj;

/* A side's 0x78-byte record (view; game_2F8650 has the field types of its copy). */
typedef struct UnkBattleSide {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ u16 base;
    /* 0x0E */ char pad0E[0xA];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
} UnkBattleSide;

/* A cursor of the manager: its position at 0x0A. */
typedef struct UnkBattleCursor {
    /* 0x00 */ char pad00[0xA];
    /* 0x0A */ union {
        u8 index;
        s8 sindex;
        u16 value;
    };
} UnkBattleCursor;

/* The 0x3A88-byte battle manager at D_004FDFD0 (game_300F70). */
typedef struct UnkBattleMgr {
    /* 0x0000 */ UnkBattleObj *objs[84];
    /* 0x0150 */ UnkBattleSide *sides[3];
    /* 0x015C */ UnkBattleCursor *cursor;
    /* 0x0160 */ char pad0160[0xC];
    /* 0x016C */ UnkBattleCursor *cursor2;
    /* 0x0170 */ char pad0170[0x3714];
    /* 0x3884 */ UnkBattleMsgs *msgs;
    /* 0x3888 */ UnkPanelText *texts[64];
    /* 0x3988 */ UnkPanelText *texts2[64];
} UnkBattleMgr;

#ifdef __cplusplus
extern "C" {
#endif

extern UnkBattleMgr *D_004FDFD0;

extern UnkBattleState D_0048FDE0;
extern u8 D_0048FF30;

/* The attack in progress: attacker, target and two more actors (func_0032E310 codes 0xFC/0xFB). */
extern UnkActor *D_004FE0E0;
extern UnkActor *D_004FE0E4;
extern UnkActor *D_004FE0E8;
extern UnkActor *D_004FE0EC;

extern UnkSlotState D_004FE10C;
extern s16 D_004FE112;
extern u16 D_004FE11E;
extern UnkBits8 D_004FE120;
extern UnkSlotState D_004FE128;
extern u16 D_004FE13A;
extern UnkBits8 D_004FE13C;
extern UnkAttackFlags D_004FE148;
extern UnkBits8 D_004FE149;
extern u8 D_004FE14A;

/* Computes an attack of `actor` on `target` from cell (x, z) into `state`. */
void func_0032B620(UnkSlotState *state, UnkActor *actor, UnkActor *target, s32 attack, s32 arg4, s16 x,
                   s16 z);
void func_0032BFF0(UnkSlotState *state, UnkActor *actor);
/* func_0032B620 from the attacker's own cell. */
void func_0032C250(UnkSlotState *state, UnkActor *actor, UnkActor *target, s32 attack, s32 arg4);
/* func_0032C2A0; the callers pass the attack id and 0, which it does not use. */
void func_0032C290(UnkSlotState *state, UnkActor *actor, UnkActor *other, s32 attack, s32 arg4);
void func_0032C2A0(UnkSlotState *state, UnkActor *actor, UnkActor *other);

#ifdef __cplusplus
}
#endif

#endif
