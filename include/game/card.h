#ifndef GAME_CARD_H
#define GAME_CARD_H

#include "common.h"

/* The card tables (docs/game-engine.md, "Battle actors"). */

/* A 0x1C-byte card record of g_card_data (313 of them, by card id; card_data_get in game_38C400
 * returns one). Read by game_2D2310, game_2D9980, game_2E1850, game_34A070, game_353BD0, game_37E970,
 * game_38C400 and game_3AC190. */
typedef struct CardData {
    /* 0x00 */ u8 unk00; /* nonzero for a real card (game_2D2310) */
    /* 0x01 */ u8 element : 4; /* the actor's unk136 (actor_set_card) */
    /* 0x01 */ u8 unk01_4 : 4;
    /* 0x02 */ u8 kind; /* low five bits (game_2D2310's switch) */
    /* 0x03 */ char pad03;
    /* 0x04 */ u16 hp; /* the card's HP before level scaling: actor_calc_base_stats starts the
                          * actor's 0x160 (0x13C for the variant record) from it; printed with
                          * 4 digits (script_op_shop_card_stats) */
    /* 0x06 */ u16 attack; /* the card's attack, the same way into 0x162 (or 0x146); added to a
                           * board cell's threatDamage for cards 301-308 (board_add_terrain_bonus) */
    /* 0x08 */ u16 defense; /* the card's defense, into 0x164 (or 0x148); printed with 4 digits
                          * (script_op_shop_card_stats) */
    /* 0x0A */ u16 cost; /* compared with the player's points (actor_can_pay_cost) */
    /* 0x0C */ u16 gain; /* actor_calc_base_stats starts the actor's gain (0x15A) from it, and
                          * script_op_points_add_from_actors adds it to the owner's points */
    /* 0x0E */ u16 price; /* the shop price: script_op_shop_toggle_mark adds it to the marked
                           * total that script_op_shop_buy_marked takes from g_money;
                           * actor_calc_base_stats starts the actor's value (0x158) from it */
    /* 0x10 */ char pad10;
    /* 0x11 */ u8 unk11; /* plus 0x116, the id of another card record (game_353BD0) */
    /* 0x12 */ u8 elementBonusScale; /* copied to the actor's elementBonusScale (actor_calc_base_stats) */
    /* 0x13 */ u8 cellBonusScale; /* copied to the actor's cellBonusScale (actor_calc_base_stats) */
    /* 0x14 */ u8 tileBonusScale; /* copied to the actor's tileBonusScale (actor_calc_base_stats) */
    /* 0x15 */ u8 exp; /* the experience a defeated card gives (game_3AC190) */
    /* 0x16 */ char pad16[5];
    /* 0x1B */ u8 unk1B; /* script register value + 0xAF when nonzero (game_37E970) */
} CardData;

/* A 14-byte card form record of D_0041AB90, one per card record id (Actor_cardId,
 * Actor_cardRecordId). Read by game_2D2310, game_2D9980, game_34A070, game_35A5E0, game_37E970,
 * game_38C400, game_3A63C0 and game_3AC190. */
typedef struct CardForm {
    /* 0x0 */ u16 type : 4; /* game_3A63C0's attr */
    /* 0x0 */ u16 sub : 8; /* game_3A63C0's value, game_2D2310's kind */
    /* 0x0 */ u16 kind : 3;
    /* 0x0 */ u16 unk0_15 : 1;
    /* 0x2 */ u8 flags02; /* bit 4 tested by game_35A5E0 */
    /* 0x3 */ u8 mask;
    /* 0x4 */ u16 power; /* the actor's power (0x168) starts from it (actor_calc_base_stats) */
    /* 0x6 */ u8 unk06_0 : 5; /* game_35A5E0 compares it with 0x15 */
    /* 0x7 */ u8 unk07; /* the index of D_00423AC0 (actor_effect_apply) */
    /* 0x8 */ s16 cost; /* game_37E970 */
    /* 0xA */ u8 evolveLimit; /* how many times an evolution form may evolve, 0 for no limit: the start
                       * of the actor's evolvesLeft (actor_set_card, actor_can_evolve) */
    /* 0xB */ u8 unk0B_0 : 4; /* script_op_card_effect_result passes it as actor_effect_start's
                             * last argument, which stores twice it in effectCounter */
    /* 0xB */ u8 minLevel : 4;
    /* 0xC */ char padC[2];
} CardForm;

#ifdef __cplusplus
extern "C" {
#endif

extern CardData g_card_data[313];
extern CardForm D_0041AB90[];

CardData *card_data_get(s32 index);

#ifdef __cplusplus
}
#endif

#endif
