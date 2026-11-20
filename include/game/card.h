#ifndef GAME_CARD_H
#define GAME_CARD_H

#include "common.h"

/* The card tables (docs/game-engine.md, "Battle actors"). */

/* A 0x1C-byte card record of g_card_data (313 of them, by card id; card_data_get in game_38C400
 * returns one). Read by game_2D2310, game_2E1850, game_34A070, game_353BD0, game_37E970,
 * game_38C400 and game_3AC190. */
typedef struct CardData {
    /* 0x00 */ u8 unk00; /* nonzero for a real card (game_2D2310) */
    /* 0x01 */ u8 element : 4; /* the actor's unk136 (actor_set_card) */
    /* 0x01 */ u8 unk01_4 : 4;
    /* 0x02 */ u8 kind; /* low five bits (game_2D2310's switch) */
    /* 0x03 */ char pad03;
    /* 0x04 */ u16 unk04; /* printed with 4 digits (func_00351DC0) */
    /* 0x06 */ char pad06[2];
    /* 0x08 */ u16 unk08; /* printed with 4 digits (func_00351DC0) */
    /* 0x0A */ u16 cost; /* compared with the player's points (actor_can_pay_cost) */
    /* 0x0C */ u16 unk0C; /* added to the player's total (game_2E1850); printed with 3 digits */
    /* 0x0E */ char pad0E[3];
    /* 0x11 */ u8 unk11; /* plus 0x116, the id of another card record (game_353BD0) */
    /* 0x12 */ char pad12[3];
    /* 0x15 */ u8 exp; /* the experience a defeated card gives (game_3AC190) */
    /* 0x16 */ char pad16[5];
    /* 0x1B */ u8 unk1B; /* script register value + 0xAF when nonzero (game_37E970) */
} CardData;

#ifdef __cplusplus
extern "C" {
#endif

extern CardData g_card_data[313];

CardData *card_data_get(s32 index);

#ifdef __cplusplus
}
#endif

#endif
