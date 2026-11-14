#ifndef GAME_FOGSET_H
#define GAME_FOGSET_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igFogAttr.h"
#include "alchemy/igFogStateAttr.h"
#include "game/track.h"

/* hand: rename48. The scene's fog (0x28 bytes, D_005040E8; made by func_002A96B0 and
 * func_002A9900, deleted by func_002A97E0): an attribute set holding a fog attribute and a fog
 * state, created disabled. game_378090's UnkFade (func_00379360-func_003794F0) and game_2CB350's
 * UnkView are views of the same object: the colour and position at 0x0C-0x20 are copied into
 * the fog's colour and near/far values, bit 0 of 0x24 marks a pending copy. */
class UnkFogSet {
public:
    /* 0x00 */ igRef<igAttrSet> set;
    /* 0x04 */ igRef<igFogAttr> fog;
    /* 0x08 */ igRef<igFogStateAttr> state;
    /* 0x0C */ f32 r;
    /* 0x10 */ f32 g;
    /* 0x14 */ f32 b;
    /* 0x18 */ f32 a;
    /* 0x1C */ f32 x;
    /* 0x20 */ f32 y;
    /* 0x24 */ s32 flags;
    UnkFogSet();  /* 0x379030 */
    ~UnkFogSet(); /* 0x3791A0, deleting (short flag) */
    static void *operator new(size_t size) { return func_0014F420(size); }
    static void operator delete(void *object) { func_0014F780(object); }
};

#endif
