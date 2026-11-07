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

#ifdef __cplusplus
extern "C" {
#endif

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
