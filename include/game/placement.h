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

typedef struct UnkWords15 {
    s32 w[15];
} UnkWords15;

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
    /* 0x134 */ UnkWords15 words;
    /* 0x170 */ UnkActorSkill unk170;
    /* 0x178 */ igMatrix44f m;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    UnkPlacementEx() {}
    UnkPlacementEx(const UnkPlacementEx &other);
};

#endif
