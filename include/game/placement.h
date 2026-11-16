#ifndef GAME_PLACEMENT_H
#define GAME_PLACEMENT_H

#include "common.h"
#include "alchemy/igTypes.h"
#include "game/worldpos.h"

/* game_2E7D50's placements. All four copy constructors are out of line in game_2E7D50 and copy
 * member by member. The game's were most likely implicit; they are written here as explicit
 * member-initialiser copies because MWCC inlines an implicit one into its user (ruling types13).
 * C++ only. */

/* A 16-byte float vector of its own class (copied member-wise, not through UnkWorldPos). */
class UnkPlaceVec {
public:
    f32 x, y, z, w;
    UnkPlaceVec() {}
    UnkPlaceVec(const UnkPlaceVec &other);
};

/* Twelve floats and a word. */
class UnkFloat12 {
public:
    f32 m[12];
    s32 w;
    UnkFloat12() {}
    UnkFloat12(const UnkFloat12 &other);
};

typedef struct UnkPlaceF4 {
    f32 x, y, z, w;
} UnkPlaceF4;

typedef struct UnkFloat2 {
    f32 x, y;
} UnkFloat2;

typedef struct UnkShorts4 {
    s16 v[4];
} UnkShorts4;

typedef struct UnkWords15 {
    s32 w[15];
} UnkWords15;

/* Three vectors, a word and a matrix (0x74 bytes). */
class UnkPlacement {
public:
    /* 0x00 */ UnkWorldPos a;
    /* 0x10 */ UnkPlaceVec b;
    /* 0x20 */ UnkWorldPos c;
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
    /* 0x080 */ UnkFloat12 f0;
    /* 0x0B4 */ UnkFloat12 f1;
    /* 0x0E8 */ UnkWorldPos v0;
    /* 0x0F8 */ UnkWorldPos v1;
    /* 0x108 */ UnkPlaceF4 unk108;
    /* 0x118 */ f32 unk118;
    /* 0x11C */ UnkFloat2 unk11C;
    /* 0x124 */ UnkFloat2 unk124;
    /* 0x12C */ u8 unk12C;
    /* 0x130 */ s32 unk130;
    /* 0x134 */ UnkWords15 words;
    /* 0x170 */ UnkShorts4 unk170;
    /* 0x178 */ igMatrix44f m;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    UnkPlacementEx() {}
    UnkPlacementEx(const UnkPlacementEx &other);
};

#endif
