#ifndef GAME_PLACEMENT_H
#define GAME_PLACEMENT_H

#include "common.h"
#include "alchemy/igTypes.h"
#include "game/worldpos.h"

/* game_2E7D50's placements. All four copy constructors are out of line in game_2E7D50 and copy
 * member by member. The game's were most likely implicit; they are written here as explicit
 * member-initialiser copies because MWCC inlines an implicit one into its user.
 * C++ only. */

/* A 16-byte float vector of its own class (copied member-wise, not through Vec4). */
class UnkPlaceVec {
public:
    f32 x, y, z, w;
    UnkPlaceVec() {}
    UnkPlaceVec(const UnkPlaceVec &other);
};

/* A 4-float vector of the game's own: igVec4f's layout and member-wise copy constructor, but
 * the implicit assignment (a whole-vector assignment in the game, `pos = other->cur.pos` in
 * game_35A5E0, does not compile as a call of igVec4f's member-wise operator=). */
typedef struct UnkActorVec4 {
    f32 x, y, z, w;
    UnkActorVec4() {}
    UnkActorVec4(const UnkActorVec4 &other) : x(other.x), y(other.y), z(other.z), w(other.w) {}
} UnkActorVec4;

/* An actor's position, rotation and scale with a flag word: the current copy at 0x00 and the
 * previous frame's at 0x80 (actors_update). Its default constructor is out of line
 * (game_2D2310, called by ActorBase's) and so is its copy constructor (game_2E7D50). */
class Transform {
public:
    /* 0x00 */ UnkActorVec4 pos;
    /* 0x10 */ UnkActorVec4 rot;
    /* 0x20 */ UnkActorVec4 scale;
    /* 0x30 */ u32 flags;
    Transform() {}
    Transform(const Transform &other);
};


class Clip;

/* The actor's four clip slots (0x108, the stage clips actor_play_clip_object's slot index picks).
 * The copy constructor moves the block through FPRs as it moves any 16-byte four-word struct. */
typedef struct UnkPlaceF4 {
    Clip *slots[4];
} UnkPlaceF4;

typedef struct UnkFloat2 {
    f32 x, y;
} UnkFloat2;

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

/* An 8-byte attack record of an actor (0x170): its id and a flag byte (bit 0 set: in use).
 * The actor head's copy constructor copies it in four 2-byte steps. */
typedef struct UnkActorSkill {
    /* 0x0 */ u16 id;
    /* 0x2 */ char pad2[4];
    /* 0x6 */ Flags8 bits;
    /* 0x7 */ char pad7;
} UnkActorSkill;

/* The actor's card stats and battle state (0x134-0x16F of an actor): one member, so the actor
 * head's copy constructor copies the block as one 4-aligned struct, word by word. */
typedef struct ActorStats {
    /* 0x00 */ union {
        char pad134;
        Flags8 bits134;
    };
    /* 0x01 */ u8 unk135; /* the card record's byte 0x00 (actor_calc_base_stats); indexes the two
                           * glyph tables D_00424220/D_00424240 on the status screens, and
                           * board_attack_range_update marks no range when it is 0 */
    /* 0x02 */ u8 element;
    /* 0x03 */ u8 unk137; /* 3 at actor_spawn, 10 from actor_calc_base_stats; no reader found */
    /* The stats in use (maxHp, 0x142, 0x144) are copied by actor_calc_base_stats from the card's
     * own set (0x13E, 0x14A, 0x14C) or, with info bit 3 of 0x10 set, from the element-variant
     * set (0x13C, 0x146, 0x148) of card record 0x116 + the card's byte 0x11. */
    /* 0x04 */ u16 maxHp;
    /* 0x06 */ u16 unk13A; /* copied to info 0x0A by actor_set_card; no writer found */
    /* 0x08 */ u16 variantMaxHp;
    /* 0x0A */ u16 cardMaxHp; /* 0x160 after the tile, cell and effect bonuses; shown as the card's
                           * HP on the status screens (game_34A070) */
    /* 0x0C */ s16 cost;
    /* 0x0E */ s16 attack; /* battle_attack_calc_at multiplies the attacker's by 100 */
    /* 0x10 */ u16 defense; /* battle_attack_calc_at multiplies the target's by 100 */
    /* 0x12 */ u16 variantAttack;
    /* 0x14 */ u16 variantDefense;
    /* 0x16 */ u16 cardAttack; /* 0x162 after the bonuses (script_op_current_actor_stat_diff) */
    /* 0x18 */ u16 cardDefense; /* 0x164 after the bonuses (script_op_target_stat_diff) */
    /* 0x1A */ char pad14E[4];
    /* 0x1E */ u8 movePattern;
    /* 0x1F */ u8 attackPattern;
    /* 0x20 */ union {
        char pad154;
        struct {
            u8 : 4;
            u8 size : 3; /* board footprint kind: 3 is 4x4, 2/5/6 3x3, 1 2x2 (board_cursor_hit_test) */
            u8 : 1;
        } fields154;
    };
    /* 0x21 */ union {
        Flags8 bits155;
        struct {
            u8 : 1;
            u8 mode : 3;
            u8 : 4;
        } fields155;
    };
    /* 0x22 */ u16 unk156;
    /* 0x24 */ u16 value;
    /* 0x26 */ s16 gain; /* from the card record's 0x0C scaled by level (actor_calc_base_stats);
                            * script_op_points_add_actor_gain adds it to the owner's gain */
    /* 0x28 */ u8 expGain; /* experience gained, at most 100 and 0 at level 9 (actor_add_exp);
                           * the status screen shows info exp plus this */
    /* The card record's bytes 0x12, 0x13 and 0x14 scaled by level like the other stats
     * (actor_calc_base_stats), each shown on the level-up screen (script_op_level_up_stats)
     * and used as a multiplier by the tile and cell bonuses. */
    /* 0x29 */ u8 unk15D;
    /* 0x2A */ u8 unk15E;
    /* 0x2B */ u8 unk15F;
    /* The card's own HP, attack and defense from its CardData 0x04/0x06/0x08 scaled by level
     * (the leader card 0x115's from its player's record), before any bonus
     * (actor_calc_base_stats). */
    /* 0x2C */ u16 cardBaseHp;
    /* 0x2E */ u16 cardBaseAttack;
    /* 0x30 */ u16 cardBaseDefense;
    /* 0x32 */ char pad166[2];
    /* 0x34 */ u16 power;
    /* 0x36 */ char pad16A[2];
    /* 0x38 */ f32 unk16C; /* grows by g_frame_time each frame while the actor is live (board_actors_frame_update) */
} ActorStats;

/* Three vectors, a word and a matrix (0x74 bytes). */
class UnkPlacement {
public:
    /* 0x00 */ Vec4 a;
    /* 0x10 */ UnkPlaceVec b;
    /* 0x20 */ Vec4 c;
    /* 0x30 */ s32 flags;
    /* 0x34 */ igMatrix44f m;
    UnkPlacement() {}
    UnkPlacement(const UnkPlacement &other);
};

/* A placement with two float blocks, two vectors, a word block and a matrix (0x1C4 bytes). */
class UnkPlacementEx {
public:
    /* 0x000 */ UnkPlacement place;
    /* 0x074 */ u16 unk74;
    /* 0x076 */ u16 unk76;
    /* 0x078 */ s32 unk78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ Transform f0;
    /* 0x0B4 */ Transform f1;
    /* 0x0E8 */ Vec4 v0;
    /* 0x0F8 */ Vec4 v1;
    /* 0x108 */ UnkPlaceF4 unk108;
    /* 0x118 */ f32 unk118;
    /* 0x11C */ UnkFloat2 unk11C;
    /* 0x124 */ UnkFloat2 unk124;
    /* 0x12C */ u8 unk12C;
    /* 0x130 */ s32 unk130;
    /* 0x134 */ ActorStats stats;
    /* 0x170 */ UnkActorSkill unk170;
    /* 0x178 */ igMatrix44f m;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    UnkPlacementEx() {}
    UnkPlacementEx(const UnkPlacementEx &other);
};

#endif
