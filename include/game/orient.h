#ifndef GAME_ORIENT_H
#define GAME_ORIENT_H

#include "alchemy/igTypes.h"

/* The direction vector turned by a rotation matrix (bss 0x4FE090, 0x20 bytes reserved):
   func_00312150 copies it and transforms it by the matrix of three angles, cam_anim_get_view
   transforms it by the camera matrix (both through func_001DD370, whose source is an
   igVec4f), and func_00312240 reads its x, y and z. */
extern igVec4f D_004FE090;

/* The unit vector the game turns by an actor's or the camera's matrix (rodata 0x437420):
   func_00377B90 keeps the result in the actor's unkE8, entry_face_camera and func_0032B480 turn
   it the same way. */
extern const igVec4f D_00437420;

#ifdef __cplusplus
extern "C" {
#endif

/* Writes the look angles of `direction` to `out`: x from the asin of y over the length,
   y and z from the direction turned back through D_004FE090; a zero vector gives the
   constant angles at D_004373E0. An out parameter, not a returned vector: cam_anim_get_view
   passes the same vector as both arguments with no copy, which an assignment from a
   returned value does not compile to. */
void func_00312240(igVec4f *out, const igVec4f *direction);

#ifdef __cplusplus
}
#endif

#endif
