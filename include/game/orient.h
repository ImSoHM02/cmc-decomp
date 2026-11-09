#ifndef GAME_ORIENT_H
#define GAME_ORIENT_H

#include "alchemy/igTypes.h"

/* The direction vector turned by a rotation matrix (bss 0x4FE090, 0x20 bytes reserved):
   func_00312150 copies it and transforms it by the matrix of three angles, func_0036E510
   transforms it by the camera matrix (both through func_001DD370, whose source is an
   igVec4f), and func_00312240 reads its x, y and z. */
extern igVec4f D_004FE090;

#endif
