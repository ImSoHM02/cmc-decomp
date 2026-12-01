#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igTypes.h"
#include "alchemy/igLightAttr.h"
#include "alchemy/igLightStateAttr.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igLightSet.h"
#include "alchemy/igLightList.h"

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

/* A light of a stage entry's light set (constructor light_init; not the 0x48-byte Light of
 * g_light_set): position, two colour vectors, and three Alchemy objects at 0x30-0x38
 * (func_001096F0 and func_00109100 make the first two). Colour 1 is the one actor_fade_to and
 * actor_fade_color animate (anim_value_start), handing it to the light attribute at 0x30
 * through its slot 0x7C (setAmbient) when the fade has no time. */
typedef struct EntryLight {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ igVec4f color0;
    /* 0x20 */ igVec4f color1;
    /* 0x30 */ igRef<igLightAttr> ref30;
    /* 0x34 */ igRef<igLightStateAttr> ref34;
    /* 0x38 */ igRef<igLightStateAttr> ref38;
    /* 0x3C */ char unk3C[4];
    EntryLight();
} EntryLight;

/* A stage entry's light set (0x60 bytes, StageEntry.lights; constructor lightset_init,
 * destructor lightset_delete): eleven igLightSet nodes (made by lightset_init, their _lights take
 * each light's igLightAttr), eleven scene nodes and two lights
 * (lightset_set_light makes them, lightset_remove_light drops one; game_337FF0 deletes the set
 * once both are gone). Not game_3239B0's 64-slot set of g_light_set. */
typedef struct EntryLightSet {
    /* 0x00 */ igRef<igLightSet> refs[11];
    /* 0x2C */ igRef<igAttrSet> nodes[11]; /* their _attributes take the lights' state (lightset_set_light) */
    /* 0x58 */ EntryLight *lights[2];
} EntryLightSet;

class igNode;
class igLightingStateAttr;
class igLightStateSet;
extern "C" void ig_free(void *p);

/* The stage's light set (g_light_set, game_3239B0): 64 slots, the slots a layer uses, and the group
 * they hang from. The name is in its constructor's mangled symbol (__ct__8LightSet), so a
 * rename needs a symbol row first. */
struct LightSet {
    /* 0x000 */ Light *lights[64];
    /* 0x100 */ Light *active[64];
    /* 0x200 */ s32 activeCount;
    /* 0x204 */ igRef<igAttrSet> root; /* holds the lighting state, the lights and the state set (stage_lights_build_scene) */
    /* 0x208 */ igRef<igLightingStateAttr> lighting;
    /* 0x20C */ igRef<igLightStateSet> stateSet;
    /* 0x210 */ s32 unk210;
    /* 0x214 */ s32 count;
    LightSet();  /* 0x3259B0 */
    ~LightSet(); /* 0x325B90, deleting (short flag) */
    static void operator delete(void *object) { ig_free(object); }
};

/* The stage's light set, made by game_objects_create and deleted by game_objects_delete
 * (game_2AB7A0). Script opcodes index its lights by the board's lightIndex. */
extern "C" LightSet *g_light_set;

/* Called each frame by game_frame while there is a scene and a light set (game_3239B0). */
extern "C" void stage_lights_update(LightSet *set);
/* Rebuilds the light set's scene nodes (game_3239B0); game_draw_frame runs it. */
extern "C" void stage_lights_build_scene(LightSet *set);

extern "C" {
/* The light set's slots (game_3239B0): the first free one, a slot taking a shared light, and a
 * slot cleared. */
s32 stage_lights_find_free(LightSet *set);
s32 stage_lights_set_shared(LightSet *set, s32 index, igLightAttr *attr, igLightStateAttr *state);
s32 stage_lights_remove(LightSet *set, s32 index);
/* A stage entry's light set (game_32E630): its destructor and one light dropped. */
EntryLightSet *lightset_delete(EntryLightSet *set, s32 flags);
s32 lightset_remove_light(EntryLightSet *set, s32 index);
igLightStateAttr *stage_light_off_state(Light *light);
}

#endif /* GAME_LIGHT_H */
