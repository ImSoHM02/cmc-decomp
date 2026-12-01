#include "common.h"
#include "game/random.h"
#include "game/modelfit.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/board.h"
#include "game/stage.h"
#include "game/card.h"

/* The actors' card data: stats from the card tables, level and HP upkeep, the sound ids of a
 * card and the battle-state card records (docs/game-engine.md, "Battle actors"). Compiled as
 * C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The object node_cluts_mark_dirty finds under a node: an RGBA word at 0x3C (actor_node_pulse_color). */
typedef struct UnkNodeColor {
    /* 0x00 */ char pad00[0x3C];
    /* 0x3C */ u32 rgba;
} UnkNodeColor;

#include "alchemy/igAttrList.h"
#include "alchemy/igTextureBindAttr.h"
#include "alchemy/igTextureAttr.h"
#include "alchemy/igImage.h"
#include "alchemy/igClut.h"
#include "game/flags.h"

/* The node node_cluts_mark_dirty looks under: 0x24 holds an object whose list at 0x8 starts with the
 * node's attribute list. */
typedef struct UnkNodeAttrHolder {
    /* 0x00 */ char pad00[0x8];
    /* 0x08 */ igDataList *lists;
} UnkNodeAttrHolder;

typedef struct UnkAttrNode {
    /* 0x00 */ char pad00[0x24];
    /* 0x24 */ UnkNodeAttrHolder *holder;
} UnkAttrNode;
extern "C" {
extern PlayerCharData g_player_char_data[31];
extern u32 D_00493374; /* a frame counter (actor_node_pulse_color) */

/* 19 rules for a card on a board cell: the card id, the result id and the level it needs,
 * and two minimums per side for the cell's counts (actor_cell_rule_result, actor_cell_rule_met). */
typedef struct CardCellRule {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 result : 9;
    /* 0x02 */ u16 level : 7;
    /* 0x04 */ u8 needA[8];
    /* 0x0C */ u8 needB[8];
} CardCellRule;
extern CardCellRule g_card_cell_rules[19];

extern const u8 D_004242F8[];
extern BattleCard g_battle_cards[];

void entry_chain_set_color(StageEntry *entry, u8 *color, s32 frames, s32 mode);
s32 func_0036AA70(Board *board, s32 side);

s32 script_op_nop_459710_30(void);
s32 script_op_nop_459710_31(void);
PlayerCharData *player_char_data_get(s32 index);
CardModelFit *card_model_fit_get(s32 index);
s32 battle_exp_level_scale(s32 index, u16 value);
void actor_recalc_stats(Actor *actor);
s32 actor_element_bonus(Actor *actor, s32 id, s32 side, s32 scale);
void actor_add_tile_bonus(Actor *actor, s32 id, s32 setElement);
void actor_add_cell_bonus_at(Actor *actor, s32 setElement, u32 x, u32 z, s32 mode);
void actor_effect_start(Actor *actor, u16 a, u16 b, u16 c, u8 d, s32 e);
s32 actor_card_variant_id_pct(Actor *actor, s32 id, s32 percent);
u16 actor_card_variant_id(Actor *actor, s32 id);
s32 actor_element_variant_id_pct(Actor *actor, u16 id, s32 percent);
u16 actor_element_variant_id(Actor *actor, u16 id);
void func_00396840(Actor *actor);
s32 actor_can_act(Actor *actor);
s32 actor_card_mask_allows(Actor *actor, Actor *other);
void actor_add_exp(Actor *actor, s32 amount);
void battle_card_remove(s32 index);
void battle_item_free(s32 index);
void battle_part_free(s32 index);
s32 battle_card_add(s32 index, s32 id, s32 level, u8 exp);
u8 battle_item_take(s32 id, s32 level, u8 value, s32 flag);
s32 actor_calc_base_stats(void); void actor_set_card(Actor *actor, s32 id, s32 mode);
void xform_scale_to(void *entry, void *scale, s32 a2, s32 a3);
 void actor_effect_apply(Actor *actor); s32 actor_set_acted(Actor *actor, s32 on);
s32 actor_can_use_card_effect(void); s32 actor_can_evolve(Actor *actor); s32 actor_cell_rule_result(Actor *actor); s32 actor_cell_rule_met(Actor *actor);
s32 battle_side_items_value(u8 side); s32 battle_card_parts_missing(u16 id, u8 side); s32 battle_strength_share(void);
s32 actor_effect_mark_update(Actor *actor); s32 actor_cell_marker_update(Actor *actor); void *actor_node_pulse_color(void *node, Actor *actor); UnkNodeColor *node_cluts_mark_dirty(void *node);
void actor_refresh_dim(Actor *actor); void board_actors_frame_update(void); void actors_clear_marks(void); s32 actor_card_effect_can_target(void);
s32 actor_card_effect_target_mask(void); s32 actor_card_effect_list_targets(void); s32 actor_card_effect_list_targets_at(void); s32 battle_effect_damage_list(void);
s32 battle_effect_heal_list(void); void actor_list_foes_on_cells(Actor *actor, u8 *list, u16 *count); s32 battle_effect_defeats_any(Actor *actor, u8 *list, u16 count); s32 actor_attached_node_update(Actor *actor);
s32 battle_part_take(s32 card, s32 kind, s32 value, s32 flag);

s32 func_0036C130(Board *board, s32 id);
s32 intlist_get(IntList *list, s32 index);
void *xform_move_to(void *pose, void *target, s32 time, s32 flags);
void xform_move_y_to(StageEntry *entry, s32 time, s32 mode, f32 y);
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32, s32, s32, u32 flags);
s32 actor_clip_owner(StageEntry *entry);
void entry_show(StageEntry *entry, s32 on);
StageEntry *entry_link_next(void *link);
s32 entry_link_flags(void *link);
void entry_chain_track_setup(StageEntry *entry, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
void entry_set_flags(StageEntry *entry, u32 mask, s32 on);
void entry_chain_set_alpha(StageEntry *entry, s32 alpha, s32 frames, s32 mode);

}

/* The board cell index under a position (board_cell_index_at written inline). */
static inline s32 board_cell_of(UnkActorVec4 pos) {
    s32 x = pos.x;
    s32 z = pos.z;
    return x / 10 + z / 10 * g_board->grids[g_board->gridIndex]->w;
}

s32 script_op_nop_459710_30(void) {
    return 1;
}

s32 script_op_nop_459710_31(void) {
    return 1;
}

/* Returns record `index` of g_player_char_data (31 records of 14 bytes, one per player character: the
 * element at 0x06 that script_op_opponent_name shows, the timer period and limits at 0x09 that
 * battle_player_timer_update reads), or NULL when out of range. */
#ifdef NON_MATCHING
PlayerCharData *player_char_data_get(s32 index) {
    PlayerCharData *base = g_player_char_data;
    PlayerCharData *rec = &base[index];

    if (rec < base || rec >= &base[31]) {
        return NULL;
    }
    return &g_player_char_data[index];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", player_char_data_get);
#endif

/* Returns the card data record of g_card_data for card id `index` (element, cost), or NULL when
 * the id is out of range. */
#ifdef NON_MATCHING
CardData *card_data_get(s32 index) {
    CardData *base = g_card_data;
    CardData *rec = &base[index];

    if (rec < base || rec >= &base[313]) {
        return NULL;
    }
    return &g_card_data[index];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", card_data_get);
#endif

/* Returns card `index`'s record of g_card_model_fit (277 records of 16 bytes: the model's position,
 * scale and offset, as game_2D9980 and game_37E970 read them), or NULL when out of range. */
#ifdef NON_MATCHING
CardModelFit *card_model_fit_get(s32 index) {
    CardModelFit *base = g_card_model_fit;
    CardModelFit *rec = &base[index];

    if (rec < base || rec >= &base[277]) {
        return NULL;
    }
    return &g_card_model_fit[index];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", card_model_fit_get);
#endif

/* Scales an experience amount by a level difference: value * D_004242F8[diff] / 10, the signed
 * difference clamped to -8..8 (script_op_exp_award). */
#ifdef NON_MATCHING
s32 battle_exp_level_scale(s32 index, u16 value) {
    if ((s8)index > 8) {
        index = 8;
    } else if ((s8)index < -8) {
        index = -8;
    }
    return (u16)(value * D_004242F8[(s8)index] / 10);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_exp_level_scale);
#endif

/* Computes an actor's base stats (0x136-0x164 of the actor) from its card data (g_card_data,
 * D_0041AB90), its level and its player's record; script_op_selected_next_level_change runs it on
 * a copy one level up. The second argument is info bit 3 of 0x10 from actor_recalc_stats_mode. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_calc_base_stats);

/* Gives the actor card `id`: sets its element from the card data (except in mode 2; the leader
 * card 0x115 takes its player's), recomputes its stats through actor_recalc_stats, refills or saves
 * its HP and the other info values by mode (1 fills them, 3 keeps the old HP in unk0C) and resets
 * its scale to 100%. */
#ifdef NON_MATCHING
void actor_set_card(Actor *actor, s32 id, s32 mode) {
    CardData *card = &g_card_data[id];
    f32 size;
    igVec4f scale;

    actor->info->id = id;
    if (mode != 2) {
        actor->stats.element = card->element;
    }
    if (id == 0x115) {
        actor->stats.element = g_battle_state.players[actor->info->owner & 1].element;
    }
    actor_recalc_stats(actor);
    if (mode == 3) {
        actor->info->variantHp = actor->info->hp;
        actor->info->hp = actor->info->cardHp = actor->stats.maxHp;
        actor->info->unk0A = actor->stats.unk13A;
        actor->info->unk14 = 0;
    } else if (mode == 1) {
        CardForm *form;

        actor->info->hp = actor->stats.maxHp;
        actor->info->unk0A = actor->stats.unk13A;
        actor->info->variantHp = actor->stats.variantMaxHp;
        actor->info->cardHp = actor->stats.cardMaxHp;
        form = &D_0041AB90[Actor_cardId(actor)];
        actor->info->evolvesLeft = form->evolveLimit;
        actor->info->unk14 = 0;
    }
    actor->info->scale = 100;
    size = (u32)(u16)actor->info->scale / 100.0f;
    scale.x = size;
    scale.y = size;
    scale.z = size;
    scale.w = 1.0f;
    xform_scale_to(actor, &scale, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_set_card);
#endif

/* Clamps the actor's stats to their minimums (10, 1 or 20) and its current HP (info unk08) and
 * the info values unk0C and unk0E to their maximums unk138, unk13C and unk13E. */
void actor_clamp_stats(Actor *actor) {
    if ((u16)actor->stats.attack < 10) {
        actor->stats.attack = 10;
    }
    if (actor->stats.cardAttack < 10) {
        actor->stats.cardAttack = 10;
    }
    if (actor->stats.defense <= 0) {
        actor->stats.defense = 1;
    }
    if (actor->stats.cardDefense <= 0) {
        actor->stats.cardDefense = 1;
    }
    if (actor->stats.variantDefense <= 0) {
        actor->stats.variantDefense = 1;
    }
    if (actor->stats.maxHp < 20) {
        actor->stats.maxHp = 20;
    }
    if (actor->stats.cardMaxHp < 20) {
        actor->stats.cardMaxHp = 20;
    }
    if (actor->stats.variantMaxHp < 20) {
        actor->stats.variantMaxHp = 20;
    }
    if (actor->info->hp > actor->stats.maxHp) {
        actor->info->hp = actor->stats.maxHp;
    }
    if (actor->info->variantHp > actor->stats.variantMaxHp) {
        actor->info->variantHp = actor->stats.variantMaxHp;
    }
    if (actor->info->cardHp > actor->stats.cardMaxHp) {
        actor->info->cardHp = actor->stats.cardMaxHp;
    }
}

/* Recomputes the actor's stats with actor_recalc_stats_mode in mode 0 (actor_set_card calls it). */
void actor_recalc_stats(Actor *actor) {
    actor_recalc_stats_mode(actor, 0);
}

/* Recomputes the actor's stats: base stats from actor_calc_base_stats first, then bonuses from the table
 * D_00421140 and the player records (players[].unk14) on 0x138-0x168. What the mode argument selects
 * is not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_recalc_stats_mode);

/* Returns `scale` times the element bonus of table entry `id` for `side` (through the board view
 * when there is one, else g_tile_side_bonus); 0 when the actor's effect flags have 0x40 and its effect
 * element is `side` or 0xF. */
s32 actor_element_bonus(Actor *actor, s32 id, s32 side, s32 scale) {
    u16 flags = actor->info->effectFlags;
    u8 element = flags & 0xF;

    if (flags & 0x40) {
        if (element == side || element == 0xF) {
            return 0;
        }
    }
    if (g_board != NULL) {
        return scale * board_tile_side_bonus(g_board, (u8)id, side);
    }
    return scale * g_tile_side_bonus[(u8)id][side];
}

/* Adds the tile bonuses of actor_add_tile_bonus_mode with its last argument 0. */
void actor_add_tile_bonus(Actor *actor, s32 id, s32 setElement) {
    actor_add_tile_bonus_mode(actor, id, setElement, 0);
}

/* Adds board tile bonuses (ten board_tile_side_bonus lookups) to the actor's stats 0x13E-0x168.
 * `id` is the tile id board_tile_side_bonus takes; with `setElement` 1 it may set the actor's
 * element (0x136); `mode` non-zero skips clearing its eight local counters first. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_add_tile_bonus_mode);

/* Two signed counts per entry, indexed by a card record's byte 7: D_00423AC0 holds the first of
 * each pair and the split symbol D_00423AC2 the second (actor_effect_apply). */
typedef struct UnkCardCount {
    /* 0x0 */ s16 value;
    /* 0x2 */ s16 other;
} UnkCardCount;

extern "C" {
extern UnkCardCount D_00423AC0[];
extern UnkCardCount D_00423AC2[];
}
/* Adds the cell bonuses of actor_add_cell_bonus_at for the cell the actor stands on (its position / 10). */
void actor_add_cell_bonus(Actor *actor, s32 setElement) {
    actor_add_cell_bonus_at(actor, setElement, actor->cur.pos.x / 10.0f, actor->cur.pos.z / 10.0f, 0);
}

/* Adds board cell bonuses (board_cell_side_value for cell x, z) to the actor's stats 0x13E-0x168. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_add_cell_bonus_at);

#ifdef NON_MATCHING
/* Applies an actor's card effect: kind info->unk18 adds or takes info->unk1A (clamped at 0) from
 * one of its stat groups; kind 5 adds the two counts of D_00423AC0 picked by the card record's
 * byte 7 and leaves the second in info->unk1A. Does nothing while info->unk1C is 0. */
void actor_effect_apply(Actor *actor) {
    ActorInfo *info = actor->info;
    u8 kind = info->effectFlags;
    CardForm *form = &D_0041AB90[info->effectCard];
    s16 v = info->effectAmount;
    s32 count = info->effectCounter;
    u8 pair = form->unk07;

    if (count > 0) {
        switch (kind) {
        case 1: {
            u16 n = v;
            actor->stats.attack += n;
            actor->stats.cardAttack += n;
            if (D_0041AB90[Actor_cardRecordId(actor)].type == 1) {
                if (D_0041AB90[Actor_cardRecordId(actor)].sub == 4 ||
                    D_0041AB90[Actor_cardRecordId(actor)].sub == 1) {
                    actor->stats.power += n;
                }
            }
            break;
        }
        case 2: {
            u16 n = v;
            if ((u16)actor->stats.attack - v > 0) {
                actor->stats.attack -= n;
            } else {
                actor->stats.attack = 0;
            }
            if (actor->stats.cardAttack - v > 0) {
                actor->stats.cardAttack -= n;
            } else {
                actor->stats.cardAttack = 0;
            }
            if (D_0041AB90[Actor_cardRecordId(actor)].type == 1) {
                if (D_0041AB90[Actor_cardRecordId(actor)].sub == 4 ||
                    D_0041AB90[Actor_cardRecordId(actor)].sub == 1) {
                    if (actor->stats.power - v < 0) {
                        actor->stats.power = 0;
                    } else {
                        actor->stats.power += n;
                    }
                }
            }
            break;
        }
        case 3: {
            u16 n = v;
            actor->stats.defense += n;
            actor->stats.cardDefense += n;
            actor->stats.variantDefense += n;
            break;
        }
        case 4: {
            u16 n = v;
            if (actor->stats.defense - v > 0) {
                actor->stats.defense -= n;
            } else {
                actor->stats.defense = 0;
            }
            if (actor->stats.cardDefense - v > 0) {
                actor->stats.cardDefense -= n;
            } else {
                actor->stats.cardDefense = 0;
            }
            if (actor->stats.variantDefense - v > 0) {
                actor->stats.variantDefense -= n;
            } else {
                actor->stats.variantDefense = 0;
            }
            break;
        }
        case 8: {
            u16 n = v;
            actor->stats.cost += n;
            break;
        }
        case 9: {
            u16 n = v;
            if ((u16)actor->stats.cost - v > 0) {
                actor->stats.cost -= n;
            } else {
                actor->stats.cost = 0;
            }
            break;
        }
        case 5: {
            v = D_00423AC0[pair].value;
            if (v + (u16)actor->stats.attack > 0) {
                actor->stats.attack += v;
            } else {
                actor->stats.attack = 0;
            }
            if (v + actor->stats.cardAttack > 0) {
                actor->stats.cardAttack += v;
            } else {
                actor->stats.cardAttack = 0;
            }
            v = D_00423AC2[pair].value;
            if (v + actor->stats.defense > 0) {
                actor->stats.defense += v;
            } else {
                actor->stats.defense = 0;
            }
            if (v + actor->stats.cardDefense > 0) {
                actor->stats.cardDefense += v;
            } else {
                actor->stats.cardDefense = 0;
            }
            if (v + actor->stats.variantDefense > 0) {
                actor->stats.variantDefense += v;
            } else {
                actor->stats.variantDefense = 0;
            }
            break;
        }
        }
    }
    actor->info->effectAmount = v;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_effect_apply);
#endif

/* True when the actor's level has reached its card record's minLevel in D_0041AB90, or game flag
 * 0x464 is set. */
s32 actor_level_reached(Actor *actor) {
    if (flag_test(0x464)) {
        return 1;
    }
    return actor->info->level >= D_0041AB90[Actor_cardId(actor)].minLevel;
}

/* Starts a timed effect on the actor: values a, b (the kind, read by actor_effect_apply), c (the
 * amount) and d go to info 0x16-0x1D, and twice `e` to the counter at 0x1C. */
#ifdef NON_MATCHING
void actor_effect_start(Actor *actor, u16 a, u16 b, u16 c, u8 d, s32 e) {
    actor->info->effectCard = a;
    actor->info->effectFlags = b;
    actor->info->effectAmount = c;
    actor->info->unk1D = d;
    actor->info->effectCounter = (s8)e * 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_effect_start);
#endif

/* Counts the actor's timed effect down by one (info 0x1C); at 0 the effect kind (info 0x18) is
 * cleared. */
void actor_effect_tick(Actor *actor) {
    u8 *count = &actor->info->effectCounter;
    s32 value = *count;

    if (value > 0) {
        *count = value - 1;
        if (actor->info->effectCounter == 0) {
            actor->info->effectFlags = 0;
        }
    }
}

/* True when the actor's info bit 3 of 0x10 is set and its player's points (g_battle_state.players[].points) cover the
 * card's cost in g_card_data. What bit 3 marks is not clear yet. */
#ifdef NON_MATCHING
s32 actor_can_pay_cost(Actor *actor) {
    ActorInfo *info = actor->info;
    CardData *card = &g_card_data[info->id];

    if (info->bits10.bit3) {
        if (g_battle_state.players[info->owner].points >= card->cost) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_can_pay_cost);
#endif

/* Sets the actor's info bit 0 of 0x11 to `on` and returns it; turning it on for a type-10 card
 * of form 1 that can evolve (bit 3 of 0x10 clear, level reached or game flag 0x464) and has
 * bit 7 of 0x10 clear sets that bit 7 instead, clears bit 1 of 0x11 and returns the old bit 0. */
s32 actor_set_acted(Actor *actor, s32 on) {
    if (on) {
        if (!actor->info->bits10.bit3 && D_0041AB90[Actor_cardId(actor)].type == 10) {
            bool ok;

            if (flag_test(0x464)) {
                ok = true;
            } else {
                ok = actor->info->level >= D_0041AB90[Actor_cardId(actor)].minLevel;
            }
            if (ok && D_0041AB90[Actor_cardId(actor)].sub == 1 && !actor->info->bits10.bit7) {
                actor->info->bits11.bit1 = 0;
                actor->info->bits10.bit7 = on;
                return actor->info->bits11.bit0;
            }
        }
        return actor->info->bits11.bit0 = on;
    }
    actor->info->bits10.bit7 = on;
    actor->info->bits11.bit0 = on;
    return actor->info->bits11.bit0;
}

/* Returns 1 when the actor can use its card's effect now (the command menu, the AI and
 * script_op_actor_command_menu ask), else 0. The effect is the 14-byte D_0041AB90 record of its card (card
 * 0x115 by element 0x136 and level band).
 * Gates: the actor's level reaches the record's (top nibble of byte 0x0B) unless flag 0x464,
 *   the owner's points (players[].points) reach its cost at 0x08, and a counted effect (0x0A) has uses
 *   left (info 0x15).
 * Targets, by the record's kind (low nibble of byte 0): kinds 1, 2, 7, 8 and 9 need an actor in
 *   range (board_effect_range_show) that passes actor_card_effect_can_target with kind-specific conditions;
 *   kind 6 tests board cell values by a sub-kind (board_cell_side_value, func_0036AA70, below
 *   100) and may store the side mask and value in D_004934E5/D_004934E6; kinds 0xC and 0xD look
 *   at cell and actor flags. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_can_use_card_effect);

/* Whether the actor can evolve now: bit 3 of its card data clear, its level reaching the
 * card's minimum (or game flag 0x464 set), a type-4 card and either no unk0A or unk15 above 0. */
s32 actor_can_evolve(Actor *actor) {
    bool ok;

    if (actor->info->bits10.bit3 == 0) {
        if (flag_test(0x464)) {
            ok = true;
        } else {
            ok = actor->info->level >= D_0041AB90[Actor_cardId(actor)].minLevel;
        }
        if (ok && D_0041AB90[Actor_cardId(actor)].type == 4) {
            CardForm *form = &D_0041AB90[Actor_cardId(actor)];

            if (form->evolveLimit != 0) {
                if (actor->info->evolvesLeft > 0) {
                    return 1;
                }
            } else {
                return 1;
            }
        }
    }
    return 0;
}

/* Returns the result id of the first rule in g_card_cell_rules for the actor's card whose level the
 * actor has and whose per-side cell minimums the board meets (game flag 0x4A6 overrides both),
 * else -1. */
#ifdef NON_MATCHING
s32 actor_cell_rule_result(Actor *actor) {
    s32 index = (s32)(actor->cur.pos.x / 10.0f) + (s32)(actor->cur.pos.z / 10.0f) * g_board->grids[g_board->gridIndex]->w;
    s32 i;
    s32 j;
    s32 ok;

    for (i = 0; i < 19; i++) {
        if (g_card_cell_rules[i].id == actor->info->id) {
            if (actor->info->level >= g_card_cell_rules[i].level || flag_test(0x4A6)) {
                ok = 1;
                for (j = 0; j < 8; j++) {
                    s32 count = board_cell_side_value(g_board, index, j) + func_0036AA70(g_board, j);
                    if (count < g_card_cell_rules[i].needA[j] || count < g_card_cell_rules[i].needB[j]) {
                        ok = 0;
                        break;
                    }
                }
                if (flag_test(0x4A6)) {
                    ok = 1;
                }
                if (ok) {
                    return g_card_cell_rules[i].result;
                }
            }
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_cell_rule_result);
#endif

/* True when a rule of g_card_cell_rules for the actor's card applies where it stands: the actor has the
 * rule's level, battle_card_parts_missing holds for the rule's result card and the owner, and the cell counts
 * of each side meet both minimums (game flag 0x4A6 overrides the level and the counts). */
#ifdef NON_MATCHING
s32 actor_cell_rule_met(Actor *actor) {
    s32 index = (s32)(actor->cur.pos.x / 10.0f) + (s32)(actor->cur.pos.z / 10.0f) * g_board->grids[g_board->gridIndex]->w;
    s32 i;
    s32 j;
    s32 ok;

    for (i = 0; i < 19; i++) {
        if (g_card_cell_rules[i].id == actor->info->id) {
            if (actor->info->level >= g_card_cell_rules[i].level || flag_test(0x4A6)) {
                if (battle_card_parts_missing(g_card_cell_rules[i].result, actor->info->owner)) {
                    ok = 1;
                    for (j = 0; j < 8; j++) {
                        s32 count = board_cell_side_value(g_board, index, j) + func_0036AA70(g_board, j);
                        if (count < g_card_cell_rules[i].needA[j] || count < g_card_cell_rules[i].needB[j]) {
                            ok = 0;
                            break;
                        }
                    }
                    if (flag_test(0x4A6)) {
                        ok = 1;
                    }
                    if (ok) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_cell_rule_met);
#endif

/* actor_card_variant_id's id with the HP percent given by the caller: card id + owner << 9, plus 0x800
 * under 50%; the leader card 0x115 takes 0xC00 + its player's bytes 0x12 and 0x13 (plus 0x80).
 * script_op_actor_swap_hp_variant passes the result to stage_entry_create, so it is a stage entry id. */
s32 actor_card_variant_id_pct(Actor *actor, s32 id, s32 percent) {
    s32 owner = actor->info->owner;
    s32 sound;

    id &= 0xFFFF;
    if (id == 0x115) {
        sound = (u16)(g_battle_state.players[(u16)owner].leaderFileIndex + (g_battle_state.players[(u16)owner].leaderFileGroup * 8 + 0xC00));
        if (actor->stats.maxHp != 0 && percent < 0x32) {
            sound = (u16)(sound + 0x80);
        }
    } else {
        sound = (u16)(id + ((u8)owner << 9));
        if (actor->stats.maxHp != 0 && percent < 0x32) {
            sound = (u16)(sound + 0x800);
        }
    }
    return (u16)sound;
}

/* The id of actor_card_variant_id_pct with the percent worked out from the actor's HP and maximum. */
#ifdef NON_MATCHING
u16 actor_card_variant_id(Actor *actor, s32 id) {
    ActorInfo *info = actor->info;
    u8 owner = info->owner;
    u16 sound;

    id &= 0xFFFF;
    if (id == 0x115) {
        sound = g_battle_state.players[(u16)owner].leaderFileIndex + (g_battle_state.players[(u16)owner].leaderFileGroup * 8 + 0xC00);
        if (actor->stats.maxHp != 0 && (u16)(info->hp * 100 / actor->stats.maxHp) < 0x32) {
            sound += 0x80;
        }
    } else {
        sound = id + (owner << 9);
        if (actor->stats.maxHp != 0 && (u16)(info->hp * 100 / actor->stats.maxHp) < 0x32) {
            sound += 0x800;
        }
    }
    return sound;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_card_variant_id);
#endif

/* 0xCC0 + three times the card's element, plus 2 under 50% HP (percent from the caller). */
s32 actor_element_variant_id_pct(Actor *actor, u16 id, s32 percent) {
    s32 sound = (u16)(g_card_data[id].element * 3 + 0xCC0);

    if (actor->stats.maxHp > 0 && actor->info->hp > 0 && percent < 0x32) {
        sound = (u16)(sound + 2);
    }
    return (u16)sound;
}

/* 0xCC0 + three times the card's element, plus 1 under 50% HP and 2 under 20%; the opcodes that
 * set the attacker or target card put it in script register 1. */
#ifdef NON_MATCHING
u16 actor_element_variant_id(Actor *actor, u16 id) {
    u16 sound = g_card_data[id].element * 3 + 0xCC0;

    if (actor->stats.maxHp > 0 && actor->info->hp > 0) {
        u16 percent = actor->info->hp * 100 / actor->stats.maxHp;

        if (percent < 0x14) {
            sound += 2;
        } else if (percent < 0x32) {
            sound += 1;
        }
    }
    return sound;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_element_variant_id);
#endif

/* Sets the actor's card level, clamped to 1..9. */
void actor_set_level(Actor *actor, s32 level) {
    if (level <= 0) {
        actor->info->level = 1;
    } else if (level > 9) {
        actor->info->level = 9;
    } else {
        actor->info->level = level;
    }
}

#ifdef NON_MATCHING
extern "C" {
void *__ct__9ActorBaseFv(u8 *object);
IntList *__ct__7IntListFv(void *list);
IntList *__dt__7IntListFv(void *list, s32 flags);
}

/* The strength of side's items in play: each present, flagged item loaded into a stack actor
 * and its unk158 summed. */
s32 battle_side_items_value(u8 side) {
    UnkTempActor temp;
    Actor *actor;
    BattleItem *item;
    s32 total = 0;
    s32 i;

    __ct__9ActorBaseFv((u8 *)&temp);
    __ct__7IntListFv(temp.list);
    temp.info = &temp.infoData;
    if (side < 2) {
        actor = (Actor *)&temp;
        for (i = 0; i < 50; i++) {
            if (g_battle_state.items[i].present && g_battle_state.items[i].selected) {
                item = &g_battle_state.items[i];
                actor->info->id = item->id;
                actor->info->level = g_battle_state.items[i].level;
                actor_set_card(actor, item->id, 1);
                total += actor->stats.value;
            }
        }
    } else {
        __dt__7IntListFv(temp.list, -1);
        return 0;
    }
    __dt__7IntListFv(temp.list, -1);
    return total;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_side_items_value);
#endif

/* True when any of card id's five parts (two-byte records at 0xF08, bit 0 present) is missing:
 * in the side's saved copy while game flag 0x445 reads 2, else in the live state (side 1 always). */
s32 battle_card_parts_missing(u16 id, u8 side) {
    s32 base = id * 5;
    s32 i;
    s32 off;
    s32 off2;
    s32 j;

    if (flag_get_number(0x445, 2) == 2) {
        for (i = 0, off = base * 2; i < 5; i++, off += 2) {
            if (!(((u8 *)g_battle_state_copies.cur[side])[0xF08 + off] & 1)) {
                return 1;
            }
        }
        return 0;
    }
    if (side == 1) {
        return 1;
    }
    for (j = 0, off2 = base * 2; j < 5; j++, off2 += 2) {
        if (!(((u8 *)&g_battle_state)[0xF08 + off2] & 1)) {
            return 1;
        }
    }
    return 0;
}

/* Lists the groups of neighbouring actors of the side to move (g_battle_player) that match a card
 * combination, for the command menu (msg_field_command_menu), the AI and two script opcodes.
 * Candidates: placed actors (flag 0x78 bit 0) of slots 0-15 or 16-31 whose word 0x140 is below
 *   the player's 0x8C8 (or flag 0x4A6), with their cells; two candidates are neighbours when
 *   their cells are at most one apart in x and z.
 * Groups: each of the 18 entries of D_004240C0 names up to five cards of the D_00423E20 table
 *   (18-byte records, card id in the low 9 bits, a level in the top 7 of byte 1); groups of 2, 3
 *   or 5 linked actors with those cards (and the level unless flag 0x4A6) whose result passes
 *   battle_card_parts_missing and whose summed words 0x140 stay within the player's 0x8C8 are
 *   added once each to g_actor_groups (16-byte records: actor mask, result at 0x08, cost at 0x0A,
 *   0 under flag 0x4A6), counted in D_005051A0.
 * Last, every actor in a listed group gets bit 7 of byte 0x134. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_find_card_combos);

/* Returns side 0's share, in percent, of both sides' strength (at least 1 each); func_003C45C0
 * tries game flag 0x456 both ways when it is 70 or more.
 * - Per side (slots 0-15, 16-31): the placed members' HP (info 0x08, slots after the leader)
 *   summed and scaled by the leader's HP over its maximum (0x138), plus the members' 0x144 sum.
 * - From that it takes the other side's 0x142 sum times that side's cost percentage: 100, or its
 *   per-turn points gain (BattlePlayer.gain, 0x8C8 + side * 0x54 + 4) * 100 / its members' summed
 *   Actor.cost when that sum reaches the gain: the share of the side's costs one turn's gain pays. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_strength_share);

/* Shows the mark of an actor's timed effect (info 0x18, the kind actor_effect_apply reads) as a
 * stage entry beside it; board_actors_frame_update calls it per actor. Returns 1 when the mark is placed.
 * - The actor's mark entry is the stage entry with flag 0x800000 whose 0x17E is this actor. When
 *   bit 1 of the actor's 0x78 is clear the entry loses the flag and is stopped (stage_entry_stop).
 *   It loses the flag and fades out (entry_chain_set_alpha over 0x14) when the effect kind or its counter
 *   (0x1C) is 0 without info 0x10 bit 6, when g_board flag 1 or 2 is clear or 0x10000 set, in
 *   camera state 13, or with game flag 0x4AC or 0x4D8.
 * - Otherwise the kind picks a clip (2, 3, 4, 9, 8 to 1-5; 10 and 11 to 0xA; 16, 0x20 and 0x40 to
 *   8; info 0x10 bit 6 to 0xB) from g_board's list at 0xCC at 0x12 + that; the actor's entry is
 *   made once from it (stage_entry_create, flags 0x800000 and 0x40000, owner at 0x17E), takes
 *   the actor model's alpha (fade over 0x14), sits 4 units from the actor along the unit vector
 *   g_camera 0x74 - 0x00 (xform_move_to) and is scaled to 1.1 (xform_scale_to). */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_effect_mark_update);

#ifdef NON_MATCHING
/* Shows the marker of a board actor standing on a marked cell (kinds 1-4): hops the actor down and
 * back onto its cell and puts a marker entry under it; returns 1 when a marker was placed. */
s32 actor_cell_marker_update(Actor *actor) {
    s32 index = actor - g_board_actors;
    u32 flags = g_board->flags;
    bool skip = false;

    s32 kind;
    s32 list;
    s32 i;
    StageEntry *entry;

    if (!(flags & 1)) {
        skip = true;
    }
    if (!(flags & 2)) {
        skip = true;
    }
    if (flags & 0x10000) {
        skip = true;
    }
    if (actor->flags & 0x5800) {
        skip = true;
    }
    if (flags & 0x80000) {
        skip = true;
    }
    if (skip) {
        return 0;
    }
    if (!actor_is_idle(actor)) {
        return 0;
    }

    kind = (u8)func_0036C130(g_board, g_board->cellAt(actor->cur.pos)->id);
    if (kind == 0) {
        actor->flags &= ~0x2000;
        return 0;
    }
    if (!(actor->flags & 0x2000)) {
        f32 x = actor->cur.pos.x;
        f32 z = actor->cur.pos.z;
        igVec4f target(x, g_board->worldHeight(actor->cur.pos), z, 1.0f);

        xform_move_to(actor, &target, rand_n(20) * 4, 0x8004);
        actor->flags |= 0x2000;
        return 0;
    }
    if (!(actor->flags & 2)) {
        return 0;
    }
    switch (kind) {
    case 3:
    case 4:
        list = intlist_get(&g_board->stageEntries, kind);
        break;
    default:
        list = intlist_get(&g_board->stageEntries, kind + 2);
        break;
    }
    if (list < 0) {
        return 0;
    }
    switch (kind) {
    case 1:
    case 2: {
        f32 x = actor->cur.pos.x;
        f32 z = actor->cur.pos.z;
        igVec4f low(x, g_board->worldHeight(actor->cur.pos) - 0.5f, z, 1.0f);

        xform_move_to(actor, &low, 60, 0x808004);
        igVec4f high(x, g_board->worldHeight(actor->cur.pos), z, 1.0f);
        xform_move_to(actor, &high, 60, 0xA004);
        for (i = 0; i < 256; i++) {
            entry = g_stage->entries[i];
            if (entry != NULL && (entry->flags & 0x200000) && &g_board_actors[entry->actor17C] == actor) {
                break;
            }
        }
        if (i == 256) {
            entry = g_stage->entries[stage_entry_create(g_stage, -1, actor_clip_owner(g_stage->entries[list]), -2, 0, 0, 0x20)];
        }
        entry_show(entry, 1);
        if (entry_link_next(entry->unk120) != NULL && (entry_link_flags(entry_link_next(entry->unk120)->unk120) & 2)) {
            entry_chain_track_setup(entry_link_next(entry->unk120), 0, 1, 0.0f, 0.0f, -1.0f, 0.0f);
        }
        if (entry->track != NULL) {
            entry->track->setup(0, 1, 0.0f, 0.0f, -1.0f, 0.0f);
        }
        entry_set_flags(entry, 0x20000, 1);
        xform_move_to(entry, actor, 0, 0);
        xform_move_y_to(entry, 0, 0, 0.2f + actor->cur.pos.y);
        entry_set_flags(entry, 0x200000, 1);
        ColorRGBA color = g_stage->entries[actor->entry]->track->color;
        entry_chain_set_alpha(entry, color.a, 0, 0);
        entry->actor17C = index;
        return 1;
    }
    case 3:
    case 4: {
        list = intlist_get(&g_board->stageEntries, kind);
        for (i = 0; i < 256; i++) {
            StageEntry *other = g_stage->entries[i];

            if (other != NULL && board_cell_of(other->pose.t.pos) == board_cell_of(actor->cur.pos) &&
                (other->flags & 0x200000) && other->actor17C == index) {
                return 0;
            }
        }
        f32 x = actor->cur.pos.x;
        f32 z = actor->cur.pos.z;
        igVec4f low(x, g_board->worldHeight(actor->cur.pos) - 0.5f, z, 1.0f);

        xform_move_to(actor, &low, 60, 0x808004);
        igVec4f high(x, g_board->worldHeight(actor->cur.pos), z, 1.0f);
        xform_move_to(actor, &high, 58, 0xA004);
        entry = g_stage->entries[stage_entry_create(g_stage, -1, actor_clip_owner(g_stage->entries[list]), -2, 0, 0, 0x20)];
        entry_show(entry, 1);
        if (entry_link_next(entry->unk120) != NULL && (entry_link_flags(entry_link_next(entry->unk120)->unk120) & 2)) {
            entry_chain_track_setup(entry_link_next(entry->unk120), 0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
        }
        if (entry->track != NULL) {
            entry->track->setup(0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
        }
        entry_set_flags(entry, 0x200000, 1);
        entry_set_flags(entry, 0x40000, 1);
        xform_move_to(entry, actor, 0, 0);
        xform_move_y_to(entry, 0, 0, 0.2f + g_board->worldHeight(actor->cur.pos));
        ColorRGBA color = g_stage->entries[actor->entry]->track->color;
        entry_chain_set_alpha(entry, color.a, 0, 0);
        entry->actor17C = index;
        return 1;
    }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_cell_marker_update);
#endif

/* Pulses the colour of the object under `node` with the frame counter D_00493374 (dark for 32
 * frames, up over 32 and down over 16): from (0x23, 0x1E, 2) towards a colour set by the
 * actor's info state 1 and its side (bit 3 of 0x10 or owner 1); alpha 0x80. */
void *actor_node_pulse_color(void *node, Actor *actor) {
    UnkNodeColor *color = node_cluts_mark_dirty(node);
    u32 time = D_00493374;
    u8 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;

    if (time < 0x20) {
        t = 0;
    } else if (time < 0x40) {
        t = time - 0x20;
    } else {
        t = (0x50 - time) * 2;
    }
    if (actor->info->fields11.state == 1) {
        if (actor->info->bits10.bit3 || actor->info->owner == 1) {
            r = t * 0xDC / 32 + 0x23;
            g = t * 0xA1 / 32 + 0x1E;
            b = t * 0x7E / 32 + 2;
        } else {
            r = t * 0xDC / 32 + 0x23;
            g = t * 0xE1 / 32 + 0x1E;
            b = t * 0xFD / 32 + 2;
        }
        a = 0x80;
    } else {
        if (actor->info->bits10.bit3 || actor->info->owner == 1) {
            r = t * 0xDC / 32 + 0x23;
            g = t * 0x7B / 32 + 0x1E;
            b = t * 0x31 / 32 + 2;
        } else {
            r = t * 0xDC / 32 + 0x23;
            g = t * 0xE1 / 32 + 0x1E;
            b = t * 0xFD / 32 + 2;
        }
        a = 0x80;
    }
    color->rgba = a << 24 | b << 16 | g << 8 | r;
    return node;
}

/* Marks the palette of every texture bound in `node`'s first attribute list dirty and returns
 * the last one's colour data (actor_node_pulse_color writes its first entry). */
UnkNodeColor *node_cluts_mark_dirty(void *node) {
    s32 i;
    UnkNodeColor *color;
    igAttrList *attrs = ((igAttrList **)((UnkAttrNode *)node)->holder->lists->_data)[0];

    for (i = 0; i < attrs->_count; i++) {
        igObject *attr = ((igObject **)attrs->_data)[i];
        igMetaObject *meta = igTextureBindAttr::_Meta;

        if (meta == attr->getMeta()) {
            igClut *clut = ((igTextureBindAttr *)attr)->_texture->getImage(0)->_pClut;

            clut->_clutDirty = true;
            color = (UnkNodeColor *)clut->_pData;
        }
    }
    return color;
}
extern "C" {
void func_00396840(Actor *actor);
}

/* Empty; board_actors_frame_update calls it. */
void func_00396840(Actor *actor) {
}

/* Dims a live actor that actor_can_act refuses: marks it with bit 2 of info byte 0x11 and fades
 * its stage entry to grey (0x0F) over `frames` frames. actors_clear_marks undoes it. */
void actor_dim_if_cannot_act(Actor *actor, s32 frames) {
    u8 color[4];
    StageEntry *entry;

    color[0] = 0xFF;
    color[1] = 0xFF;
    color[2] = 0xFF;
    color[3] = 0x80;
    if ((actor->flags & 1) && !(actor->flags & 0x8000) && actor_can_act(actor) == 0) {
        actor->info->bits11.bit2 = 1;
        entry = g_stage->entries[actor->entry];
        color[0] = 0xF;
        color[1] = 0xF;
        color[2] = 0xF;
        color[3] = 0x80;
        entry_chain_set_color(entry, color, frames, 0);
    }
}

/* Refreshes the dimming of a live actor: one of the active side (g_battle_state.vars.side) that
 * actor_can_act refuses gets info bit 2 of 0x11 and fades to grey (0x0F) over 60 frames; any
 * other live, shown actor loses the bit and fades back to white. */
#ifdef NON_MATCHING
void actor_refresh_dim(Actor *actor) {
    u8 color[4];
    u8 side;
    StageEntry *entry;

    color[0] = 0xFF;
    color[1] = 0xFF;
    color[2] = 0xFF;
    color[3] = 0x80;
    side = g_battle_state.vars.side;
    if (actor->flags & 1) {
        if (side == actor->info->owner && !(actor->flags & 0x8000) && actor_can_act(actor) == 0) {
            actor->info->bits11.bit2 = 1;
            entry = g_stage->entries[actor->entry];
            color[0] = 0xF;
            color[1] = 0xF;
            color[2] = 0xF;
            color[3] = 0x80;
            entry_chain_set_color(entry, color, 0x3C, 0);
            return;
        }
    }
    if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
        actor->info->bits11.bit2 = 0;
        entry = g_stage->entries[actor->entry];
        color[0] = 0xFF;
        color[1] = 0xFF;
        color[2] = 0xFF;
        color[3] = 0x80;
        entry_chain_set_color(entry, color, 0x3C, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_refresh_dim);
#endif

/* True when the actor is live, bit 0 of its info byte 0x11 is clear and its player's points
 * (players[].points) reach the actor's value at 0x140; that bit 0 marks a spent actor and 0x140 a cost
 * is a guess. */
s32 actor_can_act(Actor *actor) {
    ActorInfo *info = actor->info;
    s32 owner = info->owner;

    if (!(actor->flags & 1)) {
        return 0;
    }
    if (info->bits11.bit0) {
        return 0;
    }
    return g_battle_state.players[(u8)owner].points >= (u16)actor->stats.cost;
}

extern "C" {
extern f32 g_frame_time;
extern void *_Meta__14igSimpleShader;
s32 stage_entry_stop_chain(Stage *stage, s32 slot);
void node_visit_tree_exact_children(void *node, void *meta, void *(*visit)(void *, Actor *), Actor *arg);
}

/* Per-frame update of the 32 board actors. While the board shows marks (g_board flags 1 and 2, not
 * 0x10000) it first stops every effect-mark stage entry (flag 0x800000) whose actor (0x17E) is no longer
 * live. Then for each live actor not flagged 0x8000: actor_cell_marker_update (at most 4 markers placed
 * per frame), actor_effect_mark_update, actor_attached_node_update when 0x1B8 is set, the 0x16C timer,
 * and, unless g_board 0xFD is set, the colour pulse (node_visit_tree_exact_children with igSimpleShader's meta and actor_node_pulse_color on
 * its entry's 0xC4 node) while info state bits are set; a live actor flagged 0x20000 has its stage entry moved to its
 * position offset by the saved pose (y lowered by 3) and scaled to its scale. */
void board_actors_frame_update(void) {
    Actor *actor = g_board_actors;
    s32 i;
    s32 marks = 0;
    u32 flags = g_board->flags;

    if ((flags & 1) && (flags & 2) && !(flags & 0x10000) && g_stage != NULL) {
        for (i = 0; i < 256; i++) {
            StageEntry *entry = g_stage->entries[(u32)i];
            if (entry != NULL && (entry->flags & 0x800000) && !(g_board_actors[entry->actor17E].flags & 1)) {
                entry->flags &= ~0x800000;
                stage_entry_stop_chain(g_stage, i);
            }
        }
    }
    for (i = 0; i < 32; i++) {
        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            if (marks < 4) {
                marks += actor_cell_marker_update(actor);
            }
            actor_effect_mark_update(actor);
            if (actor->unk1B8 != 0) {
                actor_attached_node_update(actor);
            }
            actor->stats.unk16C += g_frame_time;
            if (g_board->topView == 0) {
                func_00396840(actor);
                if (actor->info->fields11.state != 0) {
                    node_visit_tree_exact_children(g_stage->entries[actor->entry]->refC4, _Meta__14igSimpleShader, actor_node_pulse_color, actor);
                }
            }
        }
        if ((actor->flags & 1) && (actor->flags & 0x20000)) {
            StageEntry *entry = g_stage->entries[actor->entry];
            UnkActorVec4 pos = actor->cur.pos;
            f32 dx = actor->saved.pos.x;
            f32 dy = actor->saved.pos.y;
            f32 dz = actor->saved.pos.z;

            pos.x -= dx;
            pos.y = pos.y + dy - 3.0f;
            pos.z += dz;
            xform_move_to(entry, &pos, 0, 0);
            xform_scale_to(entry, &actor->cur.scale, 0, 0);
        }
        actor++;
    }
}

#ifdef NON_MATCHING
/* For each of the 32 actors: a live actor marked with info bit 2 loses the mark and gets the
 * plain colour back over 30 frames; then actor_set_acted(actor, 0) and info bit 1 cleared. */
void actors_clear_marks(void) {
    u8 i;
    Actor *actor = g_board_actors;

    for (i = 0; i < 32; i++) {
        if (actor->flags & 1) {
            u8 color[4];

            color[0] = 0xFF;
            color[1] = 0xFF;
            color[2] = 0xFF;
            color[3] = 0x80;
            if ((actor->flags & 1) && !(actor->flags & 0x8000) && actor->info->bits11.bit2) {
                actor->info->bits11.bit2 = 0;
                entry_chain_set_color(g_stage->entries[actor->entry], color, 30, 0);
            }
        }
        actor_set_acted(actor, 0);
        actor->info->bits11.bit1 = 0;
        actor++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actors_clear_marks);
#endif

/* True when the actor's card record (D_0041AB90) has no element mask or its mask has the bit of
 * the other actor's element (unk136). */
s32 actor_card_mask_allows(Actor *actor, Actor *other) {
    CardForm *form = &D_0041AB90[Actor_cardId(actor)];
    u8 mask = form->mask;

    if (mask != 0 && !(mask & (1 << other->stats.element))) {
        return 0;
    }
    return 1;
}

/* Returns 1 when `target` may receive the card effect of `actor` (its D_0041AB90 record, card
 * 0x115 mapped by element and level), else 0; actor_can_use_card_effect, the three target finders below and
 * the enemy AI ask it.
 * Refusals first: a target whose own record is type 0xA, sub 4 with the actor's element bit in
 *   its mask; for a type-7 record (sub 1 or 2: no info bit 3, not card 0x115) a target with an
 *   effect counter or info bit 6, and with sub bit 0x40 no positive entry in
 *   g_tile_side_bonus's row vars.unk14E; for type 8 a target with an effect counter or info bit 6.
 * Byte 2 bits: 0x80 not card 0x115, 0x40 info bit 3 clear, 0x20 bit 3 set or card 0x115, 0x10
 *   not the actor itself; byte 3, when set, must equal 1 << the target's element (0x136).
 * Byte 2's low nibble picks the side: 0 the other owner, 1 the same owner, 3 the actor itself,
 *   4 the other owner while game flag 0x456 is set and the same owner while it is clear, 2 none. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_card_effect_can_target);

/* Sets bit i of `*mask` for each of the 32 board actors that `actor`'s card effect can reach
 * now: live (0x78 bit 0), accepted by actor_card_effect_can_target and standing on a cell of the effect range
 * (cell flag 0x40, board_mark_effect_range). script_op_4243C0_22 calls it.
 * Record type 1 takes any such actor, type 2 one below its maximum HP (info 0x08 < 0x138),
 *   types 7 and 8 one without an effect counter (info 0x1C).
 * Type 6 (cell values) sets all 32 bits when a range cell's value for the record's sub-kind
 *   qualifies (board_cell_side_value, func_0036AA70; above 0 and below 100 for a positive
 *   D_00423A70 entry, above 0 for a negative one). */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_card_effect_target_mask);

/* Lists the board actors `actor`'s card effect can reach now (the same tests per record type as
 * actor_card_effect_target_mask): their indices go to `list` and their number to `*count`; for a type-6 record
 * `*count` becomes 1 on the first qualifying range cell, with nothing listed.
 * script_op_list_fill_roll, func_003C45C0 and ai_choose_effect_targets call it. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_card_effect_list_targets);

/* actor_card_effect_list_targets for one cell: when cell (x, z) is in the effect range (flag 0x40) it lists the
 * actors accepted by actor_card_effect_can_target that stand on that cell (`list`, `*count`).
 * Types 1, 2, 7 and 8 test as in actor_card_effect_target_mask, except that a type-1 record of kind 3 lists
 *   every such actor whose own cell has the second effect mark (flag 0x80); type 9 asks info bit 3 clear when its sub is 6,
 *   else no effect counter; type 0xC also needs actor_cell_rule_met.
 * Type 6 counts the cell when its value qualifies (board_cell_side_value_at, func_0036AA70);
 *   type 0xD lists g_current_actor when the cell's byte 0x0E bit 0 is clear.
 * script_op_jump_if_list_at_cursor calls it with the cursor cell. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_card_effect_list_targets_at);

/* Fills out[i] with the damage the actor's card effect would deal to each of the `count` actors
 * listed in `targets`, when its card record (D_0041AB90) is of type 1: form 3 shares the actor's
 * power (0x168) over the targets, rounded up, form 4 asks battle_attack_calc, others give the
 * power capped at the target's HP. Used by the enemy AI (game_3BC880). */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_effect_damage_list);

/* Fills out[i] with the HP the actor's card effect would restore to each of the `count` actors in
 * `targets`, when its card record (D_0041AB90) is of type 2: the actor's power (0x168, shared
 * over D_004934D6 actors for form 3, rounded up), capped at what each target lacks of its maximum
 * HP (0x138). Used by the enemy AI (game_3BC880). */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_effect_heal_list);

#ifdef NON_MATCHING
/* Lists the placed actors that belong to the other side of `actor`, are not card 0x115 and
 * stand on a cell with flag 0x40: their indices go to `list`, their number to `count`. */
void actor_list_foes_on_cells(Actor *actor, u8 *list, u16 *count) {
    Actor *other = g_board_actors;
    s32 i;

    *count = 0;
    for (i = 0; i < 32; i++, other++) {
        if (other->flags & 1) {
            if (actor->info->owner != other->info->owner) {
                if (other->info->id != 0x115) {
                    Board *board = g_board;
                    if (board->cells[(s32)(other->cur.pos.x / 10.0f) + (s32)(other->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w].flags & 0x40) {
                        list[(*count)++] = i;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_list_foes_on_cells);
#endif

/* True when the actor's damaging card effect (type 1 in D_0041AB90, worked out as in
 * battle_effect_damage_list) would take all the HP of one of the `count` listed actors of the other side. */
#ifdef NON_MATCHING
s32 battle_effect_defeats_any(Actor *actor, u8 *list, u16 count) {
    s32 i;
    s16 limit;
    AttackSideState state;
    u8 owner = actor->info->owner;

    if (D_0041AB90[Actor_cardId(actor)].type == 1) {
        if (D_0041AB90[Actor_cardId(actor)].sub == 3) {
            limit = (count + actor->stats.power - 1) / count;
        } else {
            limit = (s16)actor->stats.power;
        }
        for (i = 0; i < count; i++) {
            Actor *target = &g_board_actors[list[i]];

            if (owner != target->info->owner) {
                state.damage = 0;
                if (D_0041AB90[Actor_cardId(actor)].sub == 4) {
                    battle_attack_calc(&state, actor, target, 0, 1);
                } else {
                    u16 hp;

                    state.hit = 1;
                    hp = target->info->hp;
                    if (hp - limit > 0) {
                        state.damage = limit;
                    } else {
                        state.damage = hp;
                    }
                }
                state.counterDamage = 0;
                if (state.damage >= target->info->hp) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_effect_defeats_any);
#endif

/* Keeps an actor on the board node it stands on (unk1B8, an igTransform that script_op_actors_attach_to_entry_nodes
 * finds with a downward ray probe and stores with the actor's matrix relative to it at 0x178);
 * board_actors_frame_update calls it each frame while unk1B8 is set.
 * - Sets the matrix of the actor's entry and of each entry chained after it (0x128) to the node's
 *   world matrix (node_get_world_matrix) times the relative matrix; with a board entry slot in
 *   unk1C0 (g_board->entrySlots) each also takes that entry's colour (entry_chain_set_color) and an offset
 *   from it and the current grid's colour bytes 0x1C-0x1F (actor_fade_to).
 * - Sets the entry at unk1BC (actor_spawn makes it from the board's first stage clip) the same way,
 *   0.2 higher. */
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_attached_node_update);

/* Sets the counter at info 0x11 (fields11b.kind) to `mode` when positive, adds one when
 * negative and clears it at 0; returns the new value. script_op_side_tile_effects steps it
 * for actors on cells 0x820, 0x826 and 0x82D. */
s32 func_0039AEE0(Actor *actor, s32 mode) {
    if ((s8)mode > 0) {
        actor->info->fields11b.kind = mode;
    } else if ((s8)mode < 0) {
        actor->info->fields11b.kind = actor->info->fields11b.kind + 1;
    } else if ((s8)mode == 0) {
        actor->info->fields11b.kind = 0;
    }
    return (u8)(s8)actor->info->fields11b.kind;
}

/* Adds `amount` (at least 1) to the actor's experience counter at 0x15C, at most 100; at level 9
 * the counter is 0 instead. */
#ifdef NON_MATCHING
void actor_add_exp(Actor *actor, s32 amount) {
    if (actor->info->level < 9) {
        if (amount == 0) {
            amount = 1;
        }
        actor->stats.expGain += (u8)amount;
        if (actor->stats.expGain > 100) {
            actor->stats.expGain = 100;
        }
    } else {
        actor->stats.expGain = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", actor_add_exp);
#endif

/* The actor's value at 0x158 scaled by its card's high nibble at 0x01 (kinds 0 and 3 lower it
 * by a fifth and a tenth, 1 and 5/6 raise it by a quarter and a half), at most 999. */
extern "C" u16 actor_card_price(Actor *actor) {
    u16 value = actor->stats.value;

    switch (g_card_data[actor->info->id].unk01_4) {
    case 0:
        value -= value * 2 / 10;
        break;
    case 3:
        value = value - value / 10;
        break;
    case 1:
        value = value * 2 - value * 3 / 4;
        break;
    case 5:
    case 6:
        value = value * 2 - value / 2;
        break;
    case 2:
    case 4:
    case 7:
    case 8:
        break;
    }
    if (value > 999) {
        value = 999;
    }
    return value;
}

/* Removes battle card slot `index` when it is in use: frees its item record (unk4 of
 * g_battle_state.cards) through battle_item_free and clears the slot's flags. */
void battle_card_remove(s32 index) {
    u16 *flags = &g_battle_cards[index].flags;

    if (*flags & 1) {
        battle_item_free(g_battle_state.cards[index].unk4);
        *flags = 0;
    }
}

/* Frees item record `index` (the active player's saved copy while game flag 0x445 reads 2, else
 * the live one) and the part record it holds (battle_part_free). */
#ifdef NON_MATCHING
void battle_item_free(s32 index) {
    u8 player = g_battle_state.vars.side;
    BattleItem *item;

    if (flag_get_number(0x445, 2) == 2) {
        item = &g_battle_state_copies.cur[player]->items[index];
        if (item->present) {
            battle_part_free(item->sub + item->id * 5);
            item->present = 0;
        }
    } else {
        item = &g_battle_state.items[index];
        if (item->present) {
            battle_part_free(item->sub + item->id * 5);
            item->present = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_item_free);
#endif

/* Frees part record `index` (the active player's saved copy while game flag 0x445 reads 2, else
 * the live one). */
#ifdef NON_MATCHING
void battle_part_free(s32 index) {
    u8 player = g_battle_state.vars.side;
    BattlePart *part;

    if (flag_get_number(0x445, 2) == 2) {
        part = &g_battle_state_copies.cur[player]->parts[index];
        if (part->present) {
            part->present = 0;
            part->flag13 = 0;
        }
    } else {
        part = &g_battle_state.parts[index];
        if (part->present) {
            part->present = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_part_free);
#endif

/* Fills battle card slot `index` when it is free: in use, card `id` at `level`, `exp` kept in byte
 * 3, and an item record taken for it (battle_item_take) kept in byte 4. Returns `index`. */
s32 battle_card_add(s32 index, s32 id, s32 level, u8 exp) {
    if (!(g_battle_cards[(u8)index].flags & 1)) {
        BattleCard *card;

        g_battle_cards[(u8)index].flags = 1;
        card = &g_battle_state.cards[(u8)index];
        card->word.id = id;
        card->word.level = level;
        g_battle_state.cards[(u8)index].exp = exp;
        card->word.flag4 = 0;
        card->word.unk6_5 = 0;
        g_battle_state.cards[(u8)index].unk4 = battle_item_take(id, level, exp, 1);
    }
    return index;
}

#ifdef NON_MATCHING
/* Takes the first free one of the 50 item records (the active player's in the second battle mode,
 * flag 0x445) for card `id` and its first free part record (battle_part_take), and returns its
 * number, 50 when all are taken; card 0x115 takes only a part record and returns 50. */
u8 battle_item_take(s32 id, s32 level, u8 value, s32 flag) {
    u8 player = g_battle_state.vars.side;
    s32 i;

    if ((u16)id == 0x115) {
        battle_part_take(id, level, value, 1);
        return 0x32;
    }
    if (flag_get_number(0x445, 2) == 2) {
        BattleState *state = g_battle_state_copies.cur[player];

        i = 0;
        do {
            if (!state->items[i].present) {
                BattleItem *item = &state->items[i];

                item->present = 1;
                item->selected = flag;
                item->id = id;
                item->outOfUse = 0;
                item->level = level;
                item->exp = value;
                item->sub = battle_part_take(id, level, value, 1);
                break;
            }
            i++;
        } while (i < 0x32);
    } else {
        i = 0;
        do {
            if (!g_battle_state.items[i].present) {
                BattleItem *item = &g_battle_state.items[i];

                item->present = 1;
                item->selected = flag;
                item->id = id;
                item->outOfUse = 0;
                item->level = level;
                item->exp = value;
                item->sub = battle_part_take(id, level, value, 1);
                break;
            }
            i++;
        } while (i < 0x32);
    }
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38C400", battle_item_take);
#endif

/* Takes the first free one of card `id`'s five part records (the active player's in the second
 * battle mode, flag 0x445) and returns its number, 5 when all are taken; card 0x115 always
 * takes its first. */
s32 battle_part_take(s32 card, s32 kind, s32 value, s32 flag) {
    s32 i = 0;
    u8 player = g_battle_state.vars.side;
    s32 id = (u16)card;
    s32 j;

    if (id == 0x115) {
        BattlePart *part = &g_battle_state.parts[id * 5];

        part->present = 1;
        part->slotted = flag;
        part->level = kind;
        part->exp = value;
    } else if (flag_get_number(0x445, 2) == 2) {
        BattleState *state = g_battle_state_copies.cur[player];

        j = id * 5;
        do {
            if (!state->parts[j].present) {
                BattlePart *part = &state->parts[j];

                part->present = 1;
                part->slotted = flag;
                part->level = kind;
                part->exp = value;
                break;
            }
            i++;
            j++;
        } while (i < 5);
    } else {
        j = id * 5;
        do {
            if (!g_battle_state.parts[j].present) {
                BattlePart *part = &g_battle_state.parts[j];

                part->present = 1;
                part->slotted = flag;
                part->level = kind;
                part->exp = value;
                break;
            }
            i++;
            j++;
        } while (i < 5);
    }
    return (u8)i;
}

