#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igTypes.h"
#include "alchemy/igLightAttr.h"
#include "alchemy/igLightStateAttr.h"

/* A light of the game's light set g_light_set (0x48 bytes): the colour animated towards its
 * target and the Alchemy attribute that receives it. Flag 4: the two attributes belong to
 * someone else (a light enable of a scene's igLightStateSet). Used by game_3239B0 (the light set
 * and its lights) and game_337FF0 (actor scene lights). */
typedef struct Light {
    /* 0x00 */ igVec4f diffuse;
    /* 0x10 */ igVec4f ambient;
    /* 0x20 */ s32 mask; /* bit per layer the light state attribute is on for */
    /* 0x24 */ s32 type;
    /* 0x28 */ u32 flags;
    /* 0x2C */ igRef<igObject> transform; /* an igTransform of the scene (actor_scene_hang_light_transforms) */
    /* 0x30 */ igRef<igObject> group;     /* an igGroup holding it */
    /* 0x34 */ igRef<igObject> time;      /* an igTimeTransform holding the group */
    /* 0x38 */ igLightAttr *attr;
    /* 0x3C */ igLightStateAttr *state;
    /* 0x40 */ igRef<igLightStateAttr> state2;
    /* 0x44 */ u16 tag; /* the owning actor's lightTag (actor_remove_lights) */
    /* 0x46 */ u16 pad46;
} Light;

#endif /* GAME_LIGHT_H */
