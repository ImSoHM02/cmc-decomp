#ifndef GAME_WORLDPOS_H
#define GAME_WORLDPOS_H

#include "common.h"
#include "alchemy/igTypes.h"

/* A position in the world (x and z in board units of 10 per cell; board_cell_index_at turns it into
 * a cell index). Converted inline from an igVec4f; its copy constructor is out of line
 * (game_2BFB00), so passing one by value copies it through that call. The actors' positions,
 * the camera's board lookups and game_2E7D50's placements use it. An igVec4f itself: the actor's
 * 0xF8 goes to the Alchemy vector transform (ig_vec4f_transform_vector) by address. C++ only. */
class Vec4 : public igVec4f {
public:
    Vec4() {}
    Vec4(const igVec4f &v) : igVec4f(v) {}
    /* From an actor's position, member-wise (defined in game/actor.h). */
    inline Vec4(const struct UnkActorVec4 &v);
    Vec4(const Vec4 &other);
};

#endif
