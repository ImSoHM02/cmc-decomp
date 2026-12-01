#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include "common.h"
#include "game/actor.h"
#include "game/ai.h"
#include "game/message.h"

/* The battle's shared state (docs/game-engine.md, "Event scripts" and "Battle actors"): the
 * attack in progress (attacker g_attack, target D_004FE0E4, a state block per side at
 * D_004FE10C/D_004FE128, the flags g_attack_flags) and the battle state block at g_battle_state. */

/* A side's attack state (0x1C bytes): D_004FE10C for the attacker and D_004FE128 for the target.
 * battle_attack_calc_at computes an attack into it (the damage at 0x06), battle_attack_settle and
 * battle_attack_roll_hits update it from an actor's record. The split names some members on their own
 * (D_004FE112, D_004FE11E, D_004FE120; D_004FE13A, D_004FE13C). */
typedef struct AttackSideState {
    /* 0x00 */ u16 targetHp; /* the HP of the actor the damage falls on: battle_attack_calc_at copies the
                           * target's info hp, battle_attack_settle its own actor's before the cap */
    /* 0x02 */ u16 attackerHp; /* the attacker's info hp (battle_attack_calc_at) */
    /* 0x04 */ u16 effectiveAttack; /* the attacker's attack (Actor 0x142) as this attack uses it:
                          * battle_attack_calc_at works it in hundredths through the element-pair
                          * and other multipliers and stores it rounded up; script_op_attack_preview
                          * prints it beside the damage */
    /* 0x06 */ s16 damage;
    /* 0x08 */ s16 rawDamage; /* the damage as battle_attack_calc_at works it out (stored with damage);
                           * battle_attack_roll_hits scales it by game flags 0x413-0x41C and
                           * battle_attack_settle copies it into damage before the hit rules */
    /* 0x0A */ s16 counterDamage; /* the HP the attacker loses in return: battle_attack_calc_at works it out
                          * as a share of the damage (a quarter or a half by the element pair's
                          * flags 0x10000/0x8000, or a percent from the target's card or info);
                          * script_op_actor_hp_drop takes it off the attacker, script_op_exp_award
                          * gives the target experience for it; zeroed on a knock-out or a heal */
    /* 0x0C */ char pad0C[2]; /* battle_attack_calc_at stores 0x0A's value here too */
    /* 0x0E */ u16 hitChance;
    /* 0x10 */ u16 unk10; /* a percent chance: battle_attack_roll_hits sets bit14_1 when rand() % 100
                           * is below it; battle_attack_calc_at stores 1 */
    /* 0x12 */ u16 unk12; /* only stored, by script_op_4410D0_104 (a 16-bit operand); no reader found */
    /* 0x14 */ u8 hit : 1; /* the attack hits (battle_attack_roll_hits; battle_attack_settle) */
    /* 0x14 */ u8 bit14_1 : 1; /* rolled against unk10 by battle_attack_roll_hits, set or cleared by
                                * script_op_4410D0_94 and tested by script_op_4410D0_103; the game code
                                * draws no other effect from it, so its role is up to the scripts */
    /* 0x14 */ u8 bit14_2 : 1;
    /* 0x14 */ u8 bit14_3 : 1;
    /* 0x15 */ u8 knockedOut;
    /* 0x16 */ u8 bit16_0 : 1;
    /* 0x17 */ char pad17;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u16 unk1A;
} AttackSideState;

/* The attack flags at g_attack_flags (battle_script_attack sets mode 3 and bit 2; script_op_jump_on_attack_mode jumps on
 * the mode). */
typedef struct AttackFlags {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 side : 2;
    u8 mode : 2;
    u8 bit7 : 1;
} AttackFlags;

/* The bits at BattlePlayer + 0x1C: script_op_battle_init clears bits 2-7 as one field. */
typedef struct BattlePlayerBits {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bits2 : 6;
} BattlePlayerBits;

/* A player record of the battle state (0x54 bytes from 0x8C8, indexed by the player
 * g_battle_player; the split named members from 0x8C8 to 0x92D). */
typedef struct BattlePlayer {
    /* 0x00 */ u16 points;
    /* 0x02 */ u16 pointsBound;
    /* 0x04 */ u16 gain; /* added to the points up to pointsBound (script_op_points_add_gain) */
    /* 0x06 */ u16 gainBound; /* the upper bound of gain (script_op_points_add_actor_gain) */
    /* 0x08 */ s16 valueLeft; /* valueLimit less the picked cards' value (script_op_item_list_window);
                          * the first player's is added to the money reward bonus
                          * (script_op_money_reward_compute); cleared by script_op_player_values_set */
    /* 0x0A */ s16 unk0A; /* set from an operand by script_op_player_values_set; no reader found */
    /* 0x0C */ u16 valueLimit;
    /* 0x0E */ u8 cardLimit;
    /* 0x0F */ u8 liveActorCount; /* the side's live actors as script_op_count_live_actors last counted them */
    /* 0x10 */ u8 character;
    /* 0x11 */ u8 element;
    /* 0x12 */ u8 leaderFileIndex; /* the leader's file id is 0x400 + 8 * leaderFileGroup
                          * + leaderFileIndex (script_op_player_read_leader,
                          * script_op_actor_restore_read_card) and its stage entry 0xC00 + the same
                          * (actor_card_variant_id_pct); script_op_cursor_save stores menu cursors
                          * in leaderFileGroup (row 0), element (row 1) and leaderFileIndex (row 2) */
    /* 0x13 */ u8 leaderFileGroup;
    /* 0x14 */ u8 elementPower; /* 0 to 100: times the actor's 0x15D, it picks and scales the
                         * D_00421140 bonuses of the player's element (actor_recalc_stats_mode) */
    /* 0x15 */ u8 unk15; /* a count battle_player_timer_update raises up to a limit of g_player_char_data */
    /* 0x16 */ char pad16[2];
    /* 0x18 */ f32 turnTimer; /* a timer: battle_player_timer_update adds the frame time g_frame_time */
    /* 0x1C */ BattlePlayerBits bits1C;
    /* 0x1D */ u8 elementPowerBase; /* the base of 0x14: byte 0x08 of the character's g_player_char_data record */
    /* The leader card 0x115's stats (actor_calc_base_stats): its gain and HP are 0x1E and 0x20
     * plus a tenth of 400 - 0x1E and of 999 - 0x20 per step of the nibbles 0x24 high and 0x25 low
     * (0 to 9; the point allocation screen's rows 0 and 1, script_op_points_edit), its defense
     * 0x22 as stored. script_op_players_points_init starts the points and gain from the gain. */
    /* 0x1E */ s16 leaderGain;
    /* 0x20 */ s16 leaderHp;
    /* 0x22 */ s16 leaderDefense;
    /* 0x24 */ u8 elementLevel : 4; /* 0 to 9, the point allocation screen's row 2 (script_op_points_apply):
                               * script_op_duelists_setup raises the first player's 0x14 from 0x1D
                               * by a tenth of 100 - 0x1D per step */
    /* 0x24 */ u8 gainLevel : 4;
    /* 0x25 */ u8 hpLevel : 4;
    /* 0x25 */ u8 unk25_4 : 2; /* cleared by script_op_battle_init */
    /* 0x25 */ u8 unk25_6 : 2;
    /* 0x26 */ char pad26[2];
    /* 0x28 */ u32 money;
    /* 0x2C */ u8 unk2C[0x28]; /* not a field of this player: 0x8C8 + i * 0x54 + 0x2C is
                               * 0x8A0 + (i + 1) * 0x54, the name heading the next duelist record
                               * (Duelist.name): game_341B00 prints the second player's name
                               * through players[0], and game_2E7D50 writes the default name
                               * there as it does at 0x8A0 */
} BattlePlayer;

/* The AI settings from 0x948: 0x80 bytes into the player records, so the second player's
 * record and the first actors' settings share bytes (both layouts come from the code; see
 * docs/game-structs.md). */
typedef struct UnkBattleAIParams {
    /* 0x00 */ char pad00[0x80];
    /* 0x80 */ AISettings params[32];
} UnkBattleAIParams;

/* The 16-bit word at 0x6 of a BattleCard: the card's level and id. */
typedef struct BattleCardWord {
    u16 level : 4; /* copied to the actor's level (script_op_card_set_level) */
    u16 flag4 : 1; /* set by script_op_actor_card_mark */
    u16 unk6_5 : 1;
    u16 id : 9;
    u16 unk6_15 : 1;
} BattleCardWord;

/* A 10-byte card record of the battle state (0x198; game_2F8650 reads them). */
typedef struct BattleCard {
    /* 0x0 */ u16 flags; /* bit 0: present */
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 exp; /* battle_card_add's fourth argument; copied to the actor's exp (script_op_card_set_level) */
    /* 0x4 */ u8 unk4; /* battle_item_take's result, released with battle_item_free */
    /* 0x5 */ char pad5;
    /* 0x6 */ BattleCardWord word; /* its own struct: script_op_set_attacker_card takes its address */
    /* 0x8 */ u16 unk8;
} BattleCard;

/* A 4-byte record of the battle state (0x2D8, 50 of them; battle_item_free, battle_side_items_value). */
typedef struct BattleItem {
    /* 0x0 */ u16 present : 1;
    /* 0x0 */ u16 selected : 1;
    /* 0x0 */ u16 sub : 3;
    /* 0x0 */ u16 id : 9;
    /* 0x0 */ u16 outOfUse : 1; /* set: the item is out of use (not selectable, drawn grey, left out of the value-limit checks) */
    /* 0x0 */ u16 unk0_15 : 1;
    /* 0x2 */ u16 level : 4;
    /* 0x2 */ u16 exp : 8; /* the card's experience: copied from and to the part record's bits 1-7
                               * (script_op_slot_put_part) and the actor's info exp */
    /* 0x2 */ u16 unk2_12 : 4;
} BattleItem;

/* A 2-byte record of the battle state (0xF08, five per card; battle_part_free). */
typedef struct BattlePart {
    /* 0x0 */ u16 present : 1;
    /* 0x0 */ u16 exp : 7;
    /* 0x1 */ u16 level : 4;
    /* 0x0 */ u16 slotted : 1; /* the part sits in an item slot: set when a new part goes straight
                               * into a free item (game flag 0x463), cleared on a sale; the part
                               * lists and counts split parts by it (free or slotted) */
    /* 0x0 */ u16 flag13 : 1; /* flag12 as it was when the state was copied (game_37E970 sets it in
                               * each copy from present and flag12); the group-combo opcodes carry
                               * it over while game flag 0x445 is 2 */
    /* 0x0 */ u16 unk0_14 : 2;
} BattlePart;

/* A duelist record of the battle state block (0x54 bytes from g_battle_state + 0x8A0, split name
 * the split once named it D_00490680; script_op_battle_init clears both with 0xA8 bytes and writes them field by field). From
 * 0x28 on it is BattlePlayer: the code reads the points and the rest through the `players` view
 * at 0x8C8 + side * 0x54, and the names through this one (game_341B00, game_34A070). */
typedef struct Duelist {
    /* 0x00 */ u8 name[0x28]; /* ended by 0x1F */
    /* 0x28 */ s16 unk28; /* BattlePlayer.unk00, the points */
    /* 0x2A */ s16 unk2A; /* BattlePlayer.unk02 */
    /* 0x2C */ char pad2C[0xA];
    /* 0x36 */ u8 unk36;
    /* 0x37 */ char pad37;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39;
    /* 0x3A */ u8 unk3A;
    /* 0x3B */ u8 unk3B;
    /* 0x3C */ u8 unk3C;
    /* 0x3D */ u8 unk3D;
    /* 0x3E */ char pad3E[2];
    /* 0x40 */ s32 unk40; /* BattlePlayer.unk18 (stored 0) */
    /* 0x44 */ u8 unk44_0 : 1;
    /* 0x44 */ u8 unk44_1 : 1;
    /* 0x44 */ u8 unk44_2 : 6;
    /* 0x45 */ u8 unk45;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ u8 unk4C_0 : 4;
    /* 0x4C */ u8 unk4C_4 : 4;
    /* 0x4D */ u8 unk4D_0 : 4;
    /* 0x4D */ u8 unk4D_4 : 2;
    /* 0x4D */ u8 unk4D_6 : 2;
    /* 0x4E */ char pad4E[2];
    /* 0x50 */ s32 unk50; /* BattlePlayer.money */
} Duelist;

/* The first 0x198 bytes of the battle state block: what script_op_context_save saves with the script
 * context. Its own struct from 0x0 so the s64 at 0x158 sits 8-aligned (MWCC 2.3 C++ has
 * anonymous unions but no anonymous structs, so the block can't overlay it in place). */
typedef struct BattleVars {
    /* 0x0000 */ s32 unk0; /* kept over a restored save (script_op_context_restore) */
    /* 0x0004 */ u8 flags[0x140]; /* the game flags 0-0x9FF, one bit each (g_game_flags; game_317E20) */
    /* 0x0144 */ u16 unk144; /* a message file base (split name g_script_file_id) */
    /* 0x0146 */ u16 boardNumber;
    /* 0x0148 */ u8 stage;
    /* 0x0149 */ u8 stageEntry; /* the current entry of the stage list, stage * 5 - 5 plus the cursor (five
                             * entries a stage): it indexes the limits rows D_00424160 and the
                             * flags 0x321/0x341 + entry, and picks the AI planner */
    /* 0x014A */ u8 unk14A; /* a progress count: 0 at a new game (script_op_battle_init), the debug
                          * script picker sets it to the picked file - 1, script_op_4410D0_59
                          * counts it up, and the save writes it to its entry's 0x09 beside
                          * round and 0x14B; nothing found reads it back in play */
    /* 0x014B */ u8 unk14B;
    /* 0x014C */ u16 unk14C; /* a turn count: battle_script_end_turn raises it up to 9999 on every
                           * turn but the first (round stops at 99); two battle setups in
                           * game_2E7D50 reset it to 1 with unk14A 0 */
    /* 0x014E */ u8 bonusTile; /* the tile whose side bonuses actor_add_tile_bonus applies in the card
                            * lists of game_2D2310 and the debug stat views; set by
                            * script_op_bonus_tile_set, edited by the debug tile editors */
    /* 0x014F */ u8 round; /* counted up when play is back at the first player */
    /* 0x0150 */ u8 side; /* the player whose turn it is (g_battle_player) */
    /* 0x0151 */ u8 unk151; /* counted up to 0xFF by each save (script_op_card_save_battle) */
    /* 0x0152 */ char pad0152[6];
    /* 0x0158 */ s64 unk158; /* split name D_0048FF38; compared with a saved copy's (script_op_card_list_cursor_to_record) */
    /* 0x0160 */ s16 unk160;
    /* 0x0162 */ char pad0162[0xC];
    /* 0x016E */ u16 unk16E[10]; /* a file of message group 0xE per page, 0xFFFF for none (game_2E7D50, split name D_0048FF4E) */
    /* 0x0182 */ u8 playTimeState;
    /* 0x0183 */ u8 playHours;
    /* 0x0184 */ u8 playMinutes;
    /* 0x0185 */ u8 playSeconds;
    /* 0x0186 */ u8 unk186;
    /* 0x0187 */ u8 unk187;
    /* 0x0188 */ char pad0188[2];
    /* 0x018A */ Flags8 bits18A; /* bit 0: the first player; bit 1: tested by script_op_jump_on_bit1 */
    /* Per side (script_op_player_vars_set; bits18A.bit1 swaps which side a player takes): the
     * cell script_op_marker_to_player_cell moves the marker to, and the angle in degrees placed
     * actors turn to (actors below slot 0x10 take entry 0; script_op_actor_place_on_cell). */
    /* 0x018B */ u8 sideCellX[2];
    /* 0x018D */ u8 sideCellZ[3];
    /* 0x0190 */ s16 sideAngle[2]; /* every read is lh */
    /* 0x0194 */ char pad0194[4];
} BattleVars;

/* The battle state block at g_battle_state (0x2868 bytes): the head (`vars`, game flags from
 * 0x04), the actors' card records from 0x3A0, the two duelist records (Duelist) from 0x8A0
 * and 400 8-byte records from 0x19F8 (battle_script_begin clears them). The code indexes the
 * duelists two ways: their names from 0x8A0 (unk8A0) and everything else from 0x8C8 +
 * side * 0x54, the `players` view, which starts 0x28 into each record. Only a named member
 * could overlay `duelists` at 0x8A0 on `players` (anonymous structs don't compile), so the
 * block keeps `players` and the head of the first record as `unk8A0`. */
typedef struct BattleState {
    /* 0x0000 */ BattleVars vars;
    /* 0x0198 */ BattleCard cards[32];
    /* 0x02D8 */ BattleItem items[50];
    /* 0x03A0 */ ActorInfo infos[32];
    /* 0x08A0 */ u8 player0Name[0x28]; /* the first duelist's name (Duelist.name) */
    /* 0x08C8 */ union {
        BattlePlayer players[2];
        UnkBattleAIParams ai;
    };
    /* 0x0F08 */ BattlePart parts[0x578];
    /* 0x19F8 */ u8 records[0x190][8];
    /* 0x2678 */ char pad2678[0x1F0]; /* the tail no unit reads by name (the copies are 0x2868 bytes: game_37E970's memcpy) */
} BattleState;

/* A list node of an object's unit keys (battle_obj_set_layer, battle_obj_free_units). */
typedef struct UnkKeyNode {
    /* 0x0 */ s32 key; /* a slot of g_layer2d */
    /* 0x4 */ char pad4[4];
    /* 0x8 */ struct UnkKeyNode *next;
} UnkKeyNode;

/* An object's list of unit keys: actor.h's IntList seen as plain data (game_300F70 destroys it
 * with __dt__7IntListFv). */
typedef struct UnkKeyList {
    /* 0x0 */ UnkKeyNode *head;
    /* 0x4 */ s32 count;
} UnkKeyList;

/* An object of the battle manager (0x1470 bytes, battle_obj_create): a message text on screen
 * with its window (the manager's window of the same index), position, scale and fade, optionally
 * following an actor. game_300F70 builds, updates and deletes it; used by the battle
 * script units (game_2E7D50,
 * game_2F8650, game_2F9AF0, game_30A050, game_341B00, game_378090, game_37E970, game_39B9F0). */
typedef struct BattleObj {
    /* 0x0000 */ f32 x;
    /* 0x0004 */ f32 y;
    /* 0x0008 */ char pad0008[0x28];
    /* 0x0030 */ u32 changed; /* redraw bits, set by battle_obj_on_anim_end and game_30A050 */
    /* 0x0034 */ struct BattleObj *base; /* the object this one is placed from (game_2F8650) */
    /* 0x0038 */ s32 flags; /* 8: reload the message; 0x10: follow `actor`; 0x10000/0x20000: x/y centred */
    /* 0x003C */ u16 msg; /* message number in group 0xF (battle_obj_set_msg) */
    /* 0x003E */ char pad003E;
    /* 0x003F */ u8 layer; /* the units' layer base (battle_obj_set_layer) */
    /* 0x0040 */ union {
        u8 unit[0x38]; /* starts with the parent of the 2D-layer units of this type
                        * (layer2d_unit_attach_obj) */
        struct {
            f32 x, y;
        } unitPos; /* that parent's position (battle_obj_apply_position) */
    };
    /* 0x0078 */ union {
        char scale[0x20]; /* a transform whose scale (at 0x98) xform_scale_to animates */
        struct {
            f32 x, y;
        } xformPos; /* its position, moved by xform_move_x_to and xform_move_y_to */
    };
    /* 0x0098 */ char anim098[0x18];
    /* 0x00B0 */ s16 posX; /* the object's position (battle_obj_apply_position moves it there) */
    /* 0x00B2 */ s16 posY;
    /* 0x00B4 */ char animB4[9];
    /* 0x00BD */ u8 alpha; /* faded by battle_obj_fade_to */
    /* 0x00BE */ char animBE[0xD6];
    /* 0x0194 */ MsgBuf text; /* the message text (battle_obj_set_text); destroyed by battle_obj_delete */
    /* 0x13A4 */ char pad13A4[4];
    /* 0x13A8 */ UnkKeyList keys;
    /* 0x13B0 */ u8 actor; /* index into g_board_actors (battle_obj_update) */
    /* 0x13B1 */ char pad13B1[3];
    /* 0x13B4 */ f32 dx; /* screen offset from the actor, animated (game_2F8650) */
    /* 0x13B8 */ f32 dy;
    /* 0x13BC */ char pad13BC[0xA8];
    /* 0x1464 */ u8 unk1464;
    /* 0x1465 */ u8 unk1465;
    /* 0x1466 */ u8 unk1466;
    /* 0x1467 */ char pad1467[9];
} BattleObj;

/* An 8-byte entry of a side's record; its assignment is the out-of-line func_002F8DE0
 * (game_2F8650). */
struct UnkSideCell {
    /* 0x0 */ u8 a;
    /* 0x1 */ u8 b;
    /* 0x2 */ u16 c;
    /* 0x4 */ u16 d;
    /* 0x6 */ s16 e;

    UnkSideCell &operator=(const UnkSideCell &o);
};

typedef struct UnkBytes4 {
    u8 b[4];
} UnkBytes4;

typedef struct UnkBytes2 {
    u8 b[2];
} UnkBytes2;

/* The 0x78-byte menu state of a message window (BattleMgr::menus, one per window number up to 48,
 * made by battle_obj_create): item count at 0x02 in rows of 0x06, the cursor at 0x0A, the chosen
 * item at 0x0C (script_op_settings_menu and script_op_points_edit copy the cursor there; the script
 * jumps by it) and the scroll at 0x0E. Field types from game_2F8650's exact copy. Its empty
 * destructor is the game's: battle_obj_create and battle_obj_remove (game_300F70) delete menus
 * through it (without one the deletes compile 16 bytes shorter). */
typedef struct WindowMenu {
    /* 0x00 */ u8 pageCount; /* count / 0x04 rounded up, the page count (window_menu_setup); its only
                          * reader, script_op_side_var_copy's redraw, passes it back to
                          * window_menu_setup as the per-page argument that becomes 0x04 */
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u16 count;
    /* 0x04 */ u16 pageSize; /* the entries per page: window_menu_setup's third argument, 5 for the
                           * stage pages (script_op_stage_page_to_side); script_op_card_list_input
                           * wraps the chosen entry up and down within it */
    /* 0x06 */ u8 columns;
    /* 0x07 */ u8 pageRows; /* 0x04 / columns rounded up, the rows of a page (window_menu_setup);
                          * no reader found */
    /* 0x08 */ u8 originX;
    /* 0x09 */ u8 originY;
    /* 0x0A */ union {
        u16 cursor;
        u8 index;  /* its low byte, as game_341B00 reads it */
        s8 sindex;
    };
    /* 0x0C */ u16 chosen;
    /* 0x0E */ u16 scroll;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 stepX;
    /* 0x1A */ u16 stepY;
    /* 0x1C */ UnkBytes4 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ UnkBytes2 unk22;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ UnkSideCell cells[8];
    /* 0x66: two bytes of padding; the struct copy in script_op_side_copy skips them */
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s16 unk6C[5];

    ~WindowMenu() {}

    /* The first visible row's offset of the cursor at 0x0A in a list scrolled to 0x0E. */
    s32 pageBase() {
        if (cursor < scroll) {
            return cursor + ((count + columns - 1) / columns) * columns - scroll;
        }
        return cursor - scroll;
    }
} WindowMenu;

/* The 0x3A88-byte battle manager at g_battle_mgr (battle_mgr_create): 84 objects (the n-th has the
 * message table's window n) and a side record per window up to 48 (battle_obj_create), three
 * message buffers, the message table and the text buffers. Built by game_300F70, which deletes and
 * recreates the menus by window number through `menus` (as several script units read them). */
typedef struct BattleMgr {
    /* 0x0000 */ BattleObj *objs[84];
    /* 0x0150 */ WindowMenu *menus[64]; /* by window number (battle_obj_create makes 0-48); the script
                                         * units name 3 (the shop and points cursor), 4
                                         * (script_op_card_list_cursor_to_record), 7 (the stage
                                         * character cursor) and 13 (script_op_settings_menu) */
    /* 0x0250 */ MsgBuf lists[3]; /* built by msg_buf_init, destroyed by msg_buf_delete */
    /* 0x3880 */ u8 flags; /* bit 0: battle_mgr_update does nothing */
    /* 0x3881 */ char pad3881[3];
    /* 0x3884 */ MsgTable *msgs;
    /* 0x3888 */ MsgBuf *texts[64]; /* battle_obj_clear_texts */
    /* 0x3988 */ MsgBuf *texts2[64];
} BattleMgr;

/* A flag byte with a three-bit step (view of D_00505222; game_378090, game_39B9F0). */
typedef struct UnkMenuFlags {
    u8 bit0 : 1;
    u8 count : 3;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} UnkMenuFlags;

#ifdef __cplusplus
extern "C" {
#endif

extern BattleMgr *g_battle_mgr;

/* Objects of the battle manager on their windows (defined in game_300F70). The callback takes the
 * object as its anim_set_callback argument. */
f32 battle_obj_bottom(BattleObj *obj);
void battle_obj_on_anim_end(void *value, void *obj);

extern BattleState g_battle_state;

/* Two saved copies of g_battle_state per side, each 0x2868 bytes on the heap (script_op_state_copies_alloc
 * allocates them, script_op_state_copies_free frees them): cur is saved and restored piecewise by
 * script_op_state_save/_restore and read in the second battle mode (game flag 0x445 equal to 2), saved
 * takes the whole state (script_op_state_save op 3). */
typedef struct BattleStateCopies {
    /* 0x00 */ BattleState *cur[2];
    /* 0x08 */ BattleState *saved[2];
    /* 0x10 */ u16 picks[2]; /* each side's part pick (script_op_side_pick_part), 0xFFFF for none */
    /* 0x14 */ u16 lowestValue; /* the lowest item value script_op_stage_values_load finds */
} BattleStateCopies;

extern BattleStateCopies g_battle_state_copies;

/* The battle's sound (script bank 0xFE; script_op_battle_sound_from_attacker and script_op_battle_sound_from_attacker_alt set it). One object:
 * script_op_battle_sound_from_attacker stores 0x83 before its zero, in statement order. */
typedef struct BattleSound {
    /* 0x0 */ u8 bank;
    /* 0x1 */ u8 variant;
    /* 0x2 */ s16 sound;
} BattleSound;

extern BattleSound g_battle_sound;

/* The attack in progress, one object: attacker, target and two more actors (actor_resolve_code codes
 * 0xFC/0xFB), a state block per side, the flags. script_op_attack_setup stores the four actors in order
 * and script_op_attack_select swaps them pair by pair, which separate globals do not give. */
typedef struct BattleAttack {
    /* 0x00 */ Actor *attacker;
    /* 0x04 */ Actor *target;
    /* 0x08 */ Actor *attacker2;
    /* 0x0C */ Actor *target2;
    /* 0x10 */ char pad10[0x1C];
    /* 0x2C */ AttackSideState attackerState;
    /* 0x48 */ AttackSideState targetState;
    /* 0x64 */ s32 timer;
    /* 0x68 */ AttackFlags flags;
    /* 0x69 */ Flags8 flags2;
    /* 0x6A */ u8 unk6A;
    /* 0x6B */ u8 count; /* the actors in order (script_op_attack_each) */
    /* 0x6C */ char pad6C[4];
    /* 0x70 */ u8 order[0x20]; /* g_board_actors indices */
    /* 0x90 */ AttackSideState saved[32]; /* attackerState per entry of order (script_op_attack_each) */
    /* 0x410 */ AttackSideState saved2[32]; /* targetState per entry */
    /* 0x790 */ u8 index; /* the next entry of order */
} BattleAttack;

extern BattleAttack g_attack;


/* Computes an attack of `actor` on `target` from cell (x, z) into `state`. */
void battle_attack_calc_at(AttackSideState *state, Actor *actor, Actor *target, s32 attack, s32 mode, s16 x,
                   s16 z);
void battle_attack_settle(AttackSideState *state, Actor *actor);
/* battle_attack_calc_at from the attacker's own cell. */
void battle_attack_calc(AttackSideState *state, Actor *actor, Actor *target, s32 attack, s32 mode);
/* battle_attack_roll_hits; the callers pass the attack id and 0, which it does not use. */
void battle_attack_roll(AttackSideState *state, Actor *actor, Actor *other, s32 attack, s32);
void battle_attack_roll_hits(AttackSideState *state, Actor *actor, Actor *other);
void battle_obj_load_msg(BattleObj *obj);
void battle_obj_clear_texts(BattleObj *obj);
void battle_mgr_destroy(void);
MsgWindow *battle_mgr_get_panel(BattleMgr *mgr, BattleObj *obj);
void battle_obj_apply_position(BattleObj *obj);
void battle_mgr_create(void);
void battle_obj_set_text(BattleObj *obj, const void *src, u32 size);
void battle_attack_face_actors(void);
void battle_attack_states_reset(void);
s32 battle_items_any_within_value_limit(void);
void battle_side_clear(u8 side);
/* Collects the card combinations of linked actors into g_actor_groups (game_38C400). */
void battle_find_card_combos(void);

#ifdef __cplusplus
}
#endif

#endif
