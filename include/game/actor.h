#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H

#include "common.h"
#include "alchemy/igTypes.h"
#include "game/placement.h"

/* The battle actors (docs/game-engine.md, "Battle actors"): 32 records of 0x240 bytes at
 * g_board_actors, one per monster on the board, each pointing to its card data (ActorInfo). */

#ifdef __cplusplus
class igObject;
#else
typedef struct igObject igObject;
#endif

/* Eight one-bit flags in a byte. */
typedef struct Flags8 {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} Flags8;

inline Vec4::Vec4(const UnkActorVec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}

/* The card data an actor points to at 0x130: entry `index` of the 0x28-byte records at
 * g_battle_state + 0x3A0 (actor_reset). */
typedef struct ActorInfo {
    /* 0x00 */ u16 unk00; /* actor_reset sets 0xFFFF after clearing the record; no reader found */
    /* 0x02 */ u16 id;
    /* 0x04 */ u8 owner;
    /* 0x05 */ u8 level;
    /* 0x06 */ u8 exp; /* 100 of these make a level (script_op_exp_level_up) */
    /* 0x07 */ u8 scriptCounter;
    /* 0x08 */ u16 hp;
    /* 0x0A */ u16 unk0A; /* set from Actor 0x13A next to hp (actor_set_card modes 1 and 3);
                          * no reader through the info pointer found */
    /* 0x0C */ u16 variantHp; /* the HP slot of the element-variant stats (info bit 3 of 0x10 set):
                          * filled from and kept at most Actor 0x13C (actor_set_card mode 1,
                          * actor_clamp_stats); actor_set_card mode 3 saves hp here as the actor
                          * goes back to its card's own stats */
    /* 0x0E */ u16 cardHp; /* the HP slot of the card's own stats (info bit 3 of 0x10 clear):
                          * filled from and kept at most Actor 0x13E. Damage lowers only hp, yet
                          * the battle AI (game_3BC880) treats this as the HP a hit must reach to
                          * knock the actor out and as its health percentage */
    /* 0x10 */ Flags8 bits10;
    /* 0x11 */ union {
        Flags8 bits11;
        struct {
            u8 : 3;
            u8 state : 2;
            u8 : 3;
        } fields11;
        struct {
            u8 : 5;
            u8 kind : 2;
            u8 : 1;
        } fields11b;
    };
    /* 0x12 */ s16 scale; /* the model size in percent: cur.scale is this / 100 */
    /* 0x14 */ u8 unk14; /* cleared by actor_set_card modes 1 and 3; the AI's criterion 12
                        * (ai_crit12_value) scores 5 times it, at most 15; no other writer found */
    /* 0x15 */ u8 evolvesLeft;
    /* 0x16 */ u16 effectCard;
    /* 0x18 */ u16 effectFlags;
    /* 0x1A */ u16 effectAmount;
    /* 0x1C */ u8 effectCounter;
    /* 0x1D */ u8 unk1D; /* actor_effect_start's fourth argument: script_op_card_effect_result
                        * passes the effect card form's byte 0x07 (the D_00423AC0 index);
                        * no reader through the info pointer found */
    /* 0x1E */ u8 x; /* the board position, cells of ten units (script_op_actors_save_layout) */
    /* 0x1F */ u8 z;
    /* 0x20 */ u16 unk20; /* 0x20, 0x22: the first two values of the actor's int list (0x210,
                         * the ids its stage entries are created from), saved by
                         * script_op_actors_save_layout and appended back with bit 16 set by
                         * script_op_actors_restore_layout */
    /* 0x22 */ u16 unk22;
    /* 0x24 */ char pad24[4];
} ActorInfo;

/* An 8-byte attack record of an actor (0x170): its id and a flag byte (bit 0 set: in use). */
typedef struct UnkActorSkill {
    /* 0x0 */ u16 id;
    /* 0x2 */ char pad2[4];
    /* 0x6 */ Flags8 bits;
    /* 0x7 */ char pad7;
} UnkActorSkill;

/* A 14-byte record of g_player_char_data, one per player character (31; player_char_data_get
 * returns one): element at 0x06, timer period at 0x09 and three limits at 0x0A. */
typedef struct PlayerCharData {
    /* 0x0 */ char pad0[9];
    /* 0x9 */ u8 time;
    /* 0xA */ u8 limits[3];
    /* 0xD */ char padD;
} PlayerCharData;

struct IntNode;

/* The int list of game_341B00: the first node and the node count. Constructed by
 * __ct__7IntListFv (0x341C30) and destroyed by __dt__7IntListFv (0x341C40); the
 * game's own callers show both, and a local's destructor gets the flag -1. */
struct IntList {
    IntList();
    IntList(const IntList &other); /* 0x2EFEA0, game_2E7D50 */
    ~IntList();

    /* 0x00 */ IntNode *head;
    /* 0x04 */ s32 count;
};

/* Eight one-byte ids in a struct of their own: the actor's implicit copy (script_op_show_attack_bonus_stats)
 * copies one in four 2-byte steps, where a plain u8[8] member would be copied by __copy. */
typedef struct UnkIds8 {
    u8 v[8];
} UnkIds8;

/* Eight floats (the actor's copy moves 0x218-0x237 through FPRs). */
typedef struct UnkFloat8 {
    f32 v[8];
} UnkFloat8;

/* A clip object of an actor: the slot in its clip table (0x108) and the index in that slot, as
 * actor_play_clip_object takes them. The actor copy moves the pair through FPRs, as MWCC copies
 * any 8-byte two-word struct. */
typedef struct ActorClip {
    s32 slot, index;
} ActorClip;

/* The part of an actor before its list (0x000-0x210). Its constructor is out of line
 * (__ct__9ActorBaseFv, 0x2D77C0, game_2D2310): it calls the members' constructors,
 * including igMatrix44f's for 0x34 and 0x178 (docs/game-engine.md 3.11). */
struct ActorBase {
    ActorBase();

    /* 0x000 */ union {
        Transform cur;
        UnkPlacement place; /* 0x034: the matrix (place.m) */
    };
    /* 0x074 */ u16 entry;
    /* 0x076 */ u16 owner;
    /* 0x078 */ u32 flags;
    /* 0x07C */ char pad07C[4];
    /* 0x080 */ Transform prev;
    /* 0x0B4 */ Transform saved; /* script_op_actor_save_pose copies cur here */
    /* 0x0E8 */ igVec4f unkE8; /* D_00437420 turned by the actor's matrix (func_00377B90) */
    /* 0x0F8 */ igVec4f unkF8; /* turned by the matrix of xform_build_matrix (actor_sync_entry) */
    /* 0x108 */ Clip *unk108[4]; /* the clip slots (ActorClip.slot) */
    /* 0x118 */ f32 unk118; /* copied through an FPR (__ct__14UnkPlacementExFRC14UnkPlacementEx) */
    /* 0x11C */ ActorClip clip; /* the clip object playing (actor_play_clip_object sets it) */
    /* 0x124 */ ActorClip nextClip; /* played once the playing clip's track ends
                                     * (actor_play_next_clip_object); -1 for none */
    /* 0x12C */ u8 index;
    /* 0x12D */ char pad12D[3];
    /* 0x130 */ ActorInfo *info;
    /* 0x134 */ union {
        char pad134;
        Flags8 bits134;
    };
    /* 0x135 */ u8 unk135; /* the card record's byte 0x00 (actor_calc_base_stats); indexes the two
                           * glyph tables D_00424220/D_00424240 on the status screens, and
                           * board_attack_range_update marks no range when it is 0 */
    /* 0x136 */ u8 element;
    /* 0x137 */ u8 unk137; /* 3 at actor_spawn, 10 from actor_calc_base_stats; no reader found */
    /* The stats in use (maxHp, 0x142, 0x144) are copied by actor_calc_base_stats from the card's
     * own set (0x13E, 0x14A, 0x14C) or, with info bit 3 of 0x10 set, from the element-variant
     * set (0x13C, 0x146, 0x148) of card record 0x116 + the card's byte 0x11. */
    /* 0x138 */ u16 maxHp;
    /* 0x13A */ u16 unk13A; /* copied to info 0x0A by actor_set_card; no writer found */
    /* 0x13C */ u16 variantMaxHp;
    /* 0x13E */ u16 cardMaxHp; /* 0x160 after the tile, cell and effect bonuses; shown as the card's
                           * HP on the status screens (game_34A070) */
    /* 0x140 */ s16 cost;
    /* 0x142 */ s16 attack; /* battle_attack_calc_at multiplies the attacker's by 100 */
    /* 0x144 */ u16 defense; /* battle_attack_calc_at multiplies the target's by 100 */
    /* 0x146 */ u16 variantAttack;
    /* 0x148 */ u16 variantDefense;
    /* 0x14A */ u16 cardAttack; /* 0x162 after the bonuses (script_op_current_actor_stat_diff) */
    /* 0x14C */ u16 cardDefense; /* 0x164 after the bonuses (script_op_target_stat_diff) */
    /* 0x14E */ char pad14E[4];
    /* 0x152 */ u8 movePattern;
    /* 0x153 */ u8 attackPattern;
    /* 0x154 */ union {
        char pad154;
        struct {
            u8 : 4;
            u8 size : 3; /* board footprint kind: 3 is 4x4, 2/5/6 3x3, 1 2x2 (board_cursor_hit_test) */
            u8 : 1;
        } fields154;
    };
    /* 0x155 */ union {
        Flags8 bits155;
        struct {
            u8 : 1;
            u8 mode : 3;
            u8 : 4;
        } fields155;
    };
    /* 0x156 */ u16 unk156; /* a list line's mark state: 0 none; 1 when the actor is picked or
                           * unpicked (script_op_menu_actor_toggle_pick, script_op_pick_list_build)
                           * or reaches 100 exp (script_op_side_exp_commit); the line ops draw
                           * the mark's extra text at 1 and set 2 (script_op_player_first_actor_level,
                           * script_op_card_list_rows), and list lines open with byte 0 above 0,
                           * else 1; cleared for all 32 actors by script_op_side_level_sum */
    /* 0x158 */ u16 value;
    /* 0x15A */ s16 gain; /* from the card record's 0x0C scaled by level (actor_calc_base_stats);
                            * script_op_points_add_actor_gain adds it to the owner's gain */
    /* 0x15C */ u8 expGain; /* experience gained, at most 100 and 0 at level 9 (actor_add_exp);
                           * the status screen shows info exp plus this */
    /* The card record's bytes 0x12, 0x13 and 0x14 scaled by level like the other stats
     * (actor_calc_base_stats), each shown on the level-up screen (script_op_level_up_stats)
     * and used as a multiplier by the tile and cell bonuses. */
    /* 0x15D */ u8 unk15D;
    /* 0x15E */ u8 unk15E;
    /* 0x15F */ u8 unk15F;
    /* The card's own HP, attack and defense from its CardData 0x04/0x06/0x08 scaled by level
     * (the leader card 0x115's from its player's record), before any bonus
     * (actor_calc_base_stats). */
    /* 0x160 */ u16 cardBaseHp;
    /* 0x162 */ u16 cardBaseAttack;
    /* 0x164 */ u16 cardBaseDefense;
    /* 0x166 */ char pad166[2];
    /* 0x168 */ u16 power;
    /* 0x16A */ char pad16A[2];
    /* 0x16C */ f32 unk16C; /* grows by g_frame_time each frame while the actor is live
                          * (board_actors_frame_update); no reader found */
    /* 0x170 */ UnkActorSkill skills[1];
    /* 0x178 */ char unk178[0x40];
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ u8 attackIndex; /* the index in skills of the attack being used (battle_script_attack) */
    /* 0x1C5 */ u8 unk1C5;
    /* 0x1C6 */ u8 unk1C6;
    /* 0x1C8 */ union {
        s32 unk1C8;
        f32 unk1C8f; /* the actor's copy moves it through an FPR */
    };
    /* 0x1CC */ s32 unk1CC;
    /* 0x1D0 */ s32 unk1D0;
    /* 0x1D4 */ u8 ids0; /* a scalar: the actor's copy stores it at a fixed offset */
    /* 0x1D5 */ UnkIds8 ids1;
    /* 0x1DD */ UnkIds8 ids2;
    /* 0x1E5 */ UnkIds8 ids3;
    /* 0x1ED */ UnkIds8 ids4;
    /* 0x1F5 */ u8 unk1F5; /* counted down once per turn (battle_script_end_turn) */
    /* 0x1F6 */ u8 unk1F6; /* 0 to 2: picks one of three jump offsets (script_op_4155F0_35) */
    /* 0x1F8 */ u16 unk1F8;
    /* 0x1FA */ u16 unk1FA;
    /* 0x1FC */ s16 baseY;
    /* 0x200 */ f32 unk200;
    /* 0x204 */ s32 unk204;
    /* 0x208 */ s32 unk208;
    /* 0x20C */ u16 unk20C;
    /* 0x210 */
};

/* One of the 32 battle actors at g_board_actors. Its list is a member: the game's local actors
 * (script_op_card_list_sort, script_op_item_list_sort) construct it after ActorBase, and script_op_show_attack_bonus_stats copies it
 * through IntList's copy constructor. */
struct Actor : ActorBase {
    /* 0x210 */ IntList list;
    /* 0x218 */ union {
        igObject *effects[8];
        UnkFloat8 effectsF; /* the actor's copy moves these words through FPRs */
    };
    /* 0x238 */ UnkIds8 effectIds;
    /* 0x240 */
};

/* Copies an actor's transform and matrix to another actor (game_2E1850, game_2CF6A0). */
inline void UnkActor_copyPose(Actor *dst, Actor *src) {
    dst->cur.pos.x = src->cur.pos.x;
    dst->cur.pos.y = src->cur.pos.y;
    dst->cur.pos.z = src->cur.pos.z;
    dst->cur.pos.w = src->cur.pos.w;
    dst->cur.rot.x = src->cur.rot.x;
    dst->cur.rot.y = src->cur.rot.y;
    dst->cur.rot.z = src->cur.rot.z;
    dst->cur.rot.w = src->cur.rot.w;
    dst->cur.scale.x = src->cur.scale.x;
    dst->cur.scale.y = src->cur.scale.y;
    dst->cur.scale.z = src->cur.scale.z;
    dst->cur.scale.w = src->cur.scale.w;
    dst->cur.flags = src->cur.flags;
    dst->place.m = src->place.m;
}

/* An actor's card record: its card id, or for card 0x115 the record 0x136 + 4 * unk136 plus a
 * tier from its level (script_op_switch_card_kind, battle_screen_actor_effect_text; Actor_cardId below reads `actor->info`
 * twice). */
inline u16 Actor_cardRecordId(Actor *actor) {
    ActorInfo *info = actor->info;
    u16 id = info->id;

    if (id == 0x115) {
        s32 level = info->level;
        u8 tier;

        if (level < 3) {
            tier = 0;
        } else if (level < 6) {
            tier = 1;
        } else if (level < 8) {
            tier = 2;
        } else {
            tier = 3;
        }
        return tier + (actor->element * 4 + 0x136);
    }
    return id;
}

/* The same card record, reading `actor->info` again for the level (actor_level_reached,
 * actor_card_mask_allows and actor_set_acted in game_38C400; board_effect_direction_update and board_effect_range_update in
 * game_35A5E0; game_3AC190). */
static inline u16 Actor_cardId(Actor *actor) {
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
        return rank + (actor->element * 4 + 0x136);
    }
    return id;
}

#ifdef __cplusplus
extern "C" {
#endif

/* The 32 actors. */
extern Actor g_board_actors[32];

/* The 0x18 bytes after the actors (actors_init clears them with the actors), one object:
 * script_op_selected_hit reloads `selected` after a store to the attack block. */
typedef struct ActorSelection {
    /* 0x00 */ Actor *savedAttacker;
    /* 0x04 */ Actor *savedTarget;
    /* 0x08 */ u8 unk08; /* the actor of script actor code 0xF9 (actor_resolve_special); no
                         * store found besides the clear in actors_init */
    /* 0x09 */ u8 unk09; /* the same for code 0xFA */
    /* 0x0A */ char pad0A;
    /* 0x0B */ u8 current;  /* the current actor's index */
    /* 0x0C */ char pad0C;
    /* 0x0D */ u8 selected;
} ActorSelection;

extern ActorSelection g_actor_selection;

/* A view of TempActor for the functions that call its constructors (__ct__9ActorBaseFv,
 * __ct__7IntListFv) and the list's destructor explicitly: `info` pointed at `infoData`
 * (script_op_selected_hit, script_op_shop_toggle_sell, battle_side_items_value,
 * script_op_item_list_toggle, script_op_card_list_sort, script_op_item_list_sort, game_34A070's
 * five status opcodes, game_37E970's two, game_353BD0's three). Kept as a
 * view while the bare ones only match that way (TempActor's comment). */
typedef struct UnkTempActor {
    /* 0x000 */ igVec4f pos;
    /* 0x010 */ char pad010[0x120];
    /* 0x130 */ ActorInfo *info;
    /* 0x134 */ union {
        u8 state[0x3C]; /* Actor::bits134 on, copied whole (script_op_level_up_stats) */
        struct {
            char pad134[0xC];
            /* 0x140 */ u16 unk140; /* Actor::cost, read unsigned */
        } stats;
    };
    /* 0x170 */ char pad170[0xA0];
    /* 0x210 */ u8 list[0x30];
    /* 0x240 */ ActorInfo infoData;
} UnkTempActor;

/* A stack actor with its own card record behind it (`info` pointed at `infoData`): battle script
 * opcodes build one to read a card's stats. Its implicit constructor calls __ct__9ActorBaseFv and
 * __ct__7IntListFv, its destructor __dt__7IntListFv (flag -1) at each return. 0x268 bytes.
 * The matched users (game_34A070, game_37E970, game_3AC190) keep the UnkTempActor view below:
 * there the game holds &list in a saved register of its own from the IntList constructor to the
 * destructors, while the implicit constructor addresses it from `this` (one saved register and
 * 16 bytes of frame fewer). */
struct TempActor : Actor {
    /* 0x240 */ ActorInfo infoData;
};

/* Turns a script actor code into an actor slot (game_32B1C0), -1 for none. */
s32 actor_resolve_code(s32 code, s32 start);
s32 actor_set_clip(struct StageEntry *entry, s32 anim);
s32 actor_find_by_owner(s32 owner, s32 start);
bool actor_is_idle(Actor *actor);
void actor_add_cell_bonus(Actor *actor, s32);
void actor_clamp_stats(Actor *actor);
void actor_play_clip_object(Actor *actor, s32 slot, s32 index, s32 rangeEnd, s32 mode, f32 start, f32 endFallback, f32 value90, f32 end);
s32 actor_can_pay_cost(Actor *actor);
void actor_dim_if_cannot_act(Actor *actor, s32 b);
u8 *actor_id_table(Actor *actor, s32 kind);
void actor_restore_pose(Actor *actor);
s32 actor_change_owner(s32 slot, s32 from, s32 to);
f32 actor_facing_snap(u8 slot);
s32 actor_find_free(s32 start);
s32 actor_in_attack(Actor *actor);
s32 actor_is_visible(Actor *actor);
void actor_reset(Actor *actor);
void actor_set_current(void);
s32 actor_step_to_free_cell(u8 slot, f32 range);
void actors_init(void);
f32 func_0032B480(Actor *actor, s32 index);
s32 func_0032D6E0(void);
void actor_show(u8 slot, s32 on);
void actors_end_turn(void);
void actor_add_tile_bonus_mode(Actor *actor, s32 id, s32 setElement, s32 mode);
u16 actor_card_price(Actor *actor);
s32 actor_cell_rule_result(Actor *actor);
void actor_effect_apply(Actor *actor);
void actor_effect_tick(Actor *actor);
s32 actor_level_reached(Actor *actor);
void actor_recalc_stats_mode(Actor *actor, s32 mode);
s32 actor_set_acted(Actor *actor, s32 on); /* returns the flag it stores (game_38C400) */
s32 func_0039AEE0(Actor *actor, s32 mode);
void actor_set_level(Actor *actor, s32 level);
void actor_fade_alpha(Actor *actor, s32 b, s32 c, s32 d, s32 e);
void actor_sync_entry(Actor *actor);
void func_00373860(struct Anim2D *item, s32 on);
s32 actor_node_matrix(StageEntry *entry, igMatrix44f *out, s32 node);
void actor_reapply_state(StageEntry *entry);
void actor_request_anim(StageEntry *entry, s32 index);
s32 actor_request_cancel(StageEntry *entry);
void actor_mask_cells(s64 *set, u8 *range, s32 on);
void actor_mask_rect(s64 *set, s32 x0, s32 y0, s32 x1, s32 y1, s32 on);
void actor_play_next_clip_object(Actor *actor);
/* The per-frame actor update (game_32B1C0); game_frame passes g_board_actors, which it does not read. */
void actors_update(Actor *unused);

#ifdef __cplusplus
}
#endif

#endif
