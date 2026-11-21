#ifndef GAME_MODELFIT_H
#define GAME_MODELFIT_H

#include "common.h"

/* A 16-byte record of g_card_model_fit, one per card (277; card_model_fit_get in game_38C400
 * returns one): the position script_op_actor_move_card_pos moves the card's actor to (x, y, z in
 * tenths, game_37E970), and the card model's scale in hundredths and offset in tenths that
 * battle_fit_target_model applies to monster ids below 0x115 (game_2D9980). */
typedef struct CardModelFit {
    /* 0x0 */ u16 unk0; /* a second scale in percent, read only by script_op_attack_pair_place (game_37E970) */
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ s16 z;
    /* 0x8 */ u16 scale;
    /* 0xA */ s16 offsetX;
    /* 0xC */ s16 offsetY;
    /* 0xE */ s16 offsetZ;
} CardModelFit;

#ifdef __cplusplus
extern "C" {
#endif

extern CardModelFit g_card_model_fit[277];

#ifdef __cplusplus
}
#endif

#endif
