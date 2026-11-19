#ifndef GAME_FOGSET_H
#define GAME_FOGSET_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igFogAttr.h"
#include "alchemy/igFogStateAttr.h"
#include "game/track.h"

/* hand: rename48. The scene's fog (0x28 bytes, g_fog_set; made by game_systems_create and
 * scene_objects_create, deleted by scene_objects_delete): an attribute set holding a fog attribute and a fog
 * state, created disabled. func_00379360-func_003794F0 (game_378090) animate it: the colour and
 * position at 0x0C-0x20 are copied into the fog's colour and near/far values once the state is
 * enabled, bit 0 of 0x24 marks a pending copy (hand: rename49, was UnkFade and DebugFont). */
class UnkFogSet {
public:
    /* 0x00 */ igRef<igAttrSet> set;
    /* 0x04 */ igRef<igFogAttr> fog;
    /* 0x08 */ igRef<igFogStateAttr> state;
    /* 0x0C */ f32 r;
    /* 0x10 */ f32 g;
    /* 0x14 */ f32 b;
    /* 0x18 */ f32 a;
    /* 0x1C */ f32 fogNear; /* copied into the fog's near and far distances */
    /* 0x20 */ f32 fogFar;
    /* 0x24 */ s32 flags; /* bit 0: copy colour and range into the fog when enabled */
    UnkFogSet();  /* 0x379030 */
    ~UnkFogSet(); /* 0x3791A0, deleting (short flag) */
    static void *operator new(size_t size) { return operator_new(size); }
    static void operator delete(void *object) { func_0014F780(object); }
};

#endif
