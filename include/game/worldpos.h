#ifndef GAME_WORLDPOS_H
#define GAME_WORLDPOS_H

#include "common.h"
#include "alchemy/igTypes.h"

/* A position in the world (x and z in board units of 10 per cell; board_cell_index_at turns it into
 * a cell index). Converted inline from an igVec4f; its copy constructor is out of line
 * (game_2BFB00), so passing one by value copies it through that call. The actors' positions,
 * the camera's board lookups and game_2E7D50's placements use it. C++ only. */
class UnkWorldPos {
public:
    f32 x, y, z, w;
    UnkWorldPos() {}
    UnkWorldPos(const igVec4f &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    /* From an actor's position, member-wise (defined in game/actor.h). */
    inline UnkWorldPos(const struct UnkActorVec4 &v);
    UnkWorldPos(const UnkWorldPos &other);
};

#endif
