/* The stage lights and the effects list: the light set g_light_set (64 slots, built by
 * __ct__8LightSet), each light's Alchemy attributes and colour animation, and the effects of
 * the stage entries (effect_list_set_entry, effect_list_show). Later in the unit come the scene clear colour
 * (scene_set_clear_color), the board marker that follows an actor's cell (board_marker_move_to_actor) and the
 * cursor hit test on the actors' board footprints (board_cursor_hit_test). Between them sit two attack
 * helpers (battle_attack_states_reset, battle_attack_face_actors) and the board cell helpers; the unit ends with actor
 * pose and clip helpers (actor_restore_pose, actor_id_table, actor_clip_release). */
#include "common.h"
#include "alchemy/igMemoryPool.h"
#include <math.h>
#include <string.h>
#include "game/scenegraph.h"
#include "game/scene.h"
#include "alchemy/igObject.h"
#include "alchemy/igTypes.h"
#include "alchemy/igLightAttr.h"
#include "alchemy/igLightStateAttr.h"
#include "alchemy/igLightStateSet.h"
#include "alchemy/igLightingStateAttr.h"
#include "alchemy/igMetaField.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/anim.h"
#include "game/stage.h"
#include "game/actorlists.h"
#include "game/worldpos.h"
#include "game/light.h"
#include "game/board.h"
#include "game/color.h"
#include "game/track.h"
#include "alchemy/igTransform.h"
#include "alchemy/igTimeTransform.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igAttrList.h"
#include "alchemy/igLightSet.h"
#include "alchemy/igLightList.h"
#include "alchemy/igLightStateAttrList.h"
extern "C" {
typedef struct UnkCellList3239 {
    /* 0x000 */ s32 *items[64];
    /* 0x100 */ s32 unk100;
    /* 0x104 */ s32 hit; /* the item board_cursor_hit_test found under the cursor */
} UnkCellList3239;
extern UnkCellList3239 *g_hit_areas;
s32 byte_rect_contains(s32 *item, u16 x, u16 z);
}
extern "C" s32 node_visit_tree(void *list, void *meta, s32 (*callback)(void), void *arg);

/* The stage's lights and the effects list (docs/game-engine.md, "Lights"). Compiled as C++, so
 * the func_XXXXXXXX names are declared extern "C" below. */

/* A stage light: Light (game/light.h). */

/* An effect: particle pages, a blend amount and the scene object drawn with (0x403C bytes:
 * effect_list_add_node allocates that and fills the two colours at 0x4034 from the node name). */
struct Effect {
    /* 0x0000 */ char pad0000[0xC];
    /* 0x000C */ igObject *refC;
    /* 0x0010 */ igObject *ref10;
    /* 0x0014 */ igRef<igNode> ref14;
    /* 0x0018 */ igVec4f unk18[512];
    /* 0x2018 */ igVec4f unk2018[512];
    /* 0x4018 */ s16 unk4018;
    /* 0x401A */ char pad401A[2];
    /* 0x401C */ f32 unk401C;
    /* 0x4020 */ f32 unk4020;
    /* 0x4024 */ s32 unk4024;
    /* 0x4028 */ u32 flags;
    /* 0x402C */ s32 unk402C;
    /* 0x4030 */ s32 id;
    /* 0x4034 */ u8 color[4]; /* RGBA from hex digit pairs of the node name (effect_list_add_node); effect_update packs it into a colour word */
    /* 0x4038 */ u8 color2[4]; /* a second RGBA read the same way */
    Effect(s32 arg); /* 0x323E30 */
};

/* The effects list (g_effect_list): the current stage entry, then 16 slots. */
typedef struct EffectList {
    /* 0x00 */ s32 entry; /* the stage entry new effects take as their id (effect_list_add_node) */
    /* 0x04 */ Effect *effects[16];
} EffectList;

/* Sets the coordinates and reads the cell's height. */
inline void CellPos::set(u16 newX, u16 newZ) {
    x = newX;
    z = newZ;
    height = (g_board->cells + (x + z * g_board->grids[g_board->gridIndex]->w))->height;
}

/* Sets the four components (the arguments are read last to first). */
inline void setVec4(igVec4f &v, f32 x, f32 y, f32 z, f32 w) {
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

/* Points a light state at a light. */
inline void setLight(igLightStateAttr *state, igLightAttr *attr) {
    state->_light = attr;
}

/* The cell index of a position, -1 outside the current grid. */
inline s32 UnkGridBoard_index(Board *board, s32 x, s32 z) {
    BoardGrid *size;
    s32 w;
    if (x < 0 || z < 0) {
        return -1;
    }
    size = board->grids[board->gridIndex];
    w = size->w;
    if (x > w - 1 || size->h - 1 < z) {
        return -1;
    }
    return x + z * w;
}

extern "C" {

extern igVec3f D_00437308;
extern s32 D_004FE878;
extern f32 D_004FE874;
extern igMetaField *D_0046EF40;

f32 acosf(f32 x);
void anim_stop_in_range(void *start, void *end);
void anim_start(u32 value, s32 offset, u32 base, u32 target, s32 type, s32 count, u32 mode, f32 time);
void effect_update(Effect *effect);
void xform_turn_to_angles(void *pose, igVec4f *angles, s32 time, s32 mode);
void *xform_move_to(void *pose, igVec4f *pos, s32 time, s32 mode);
igVec4f *xform_get_angles(Transform *pose);
void actor_sync_entry(Actor *actor);
IntList *__ct__7IntListFv(void *p);
IntList *__dt__7IntListFv(void *p, s32 flags);
igObject *instantiateFromPool__19igLightingStateAttrFP12igMemoryPool(void *pool);
void stage_light_make_attrs(Light *light);
Light *stage_light_init(Light *light, f32 r, f32 g, f32 b);
Light *stage_light_init_shared(Light *light, igLightAttr *attr, igLightStateAttr *state);
Light *stage_light_delete(Light *light, s32 flags);
void stage_light_set_type(Light *light, s32 type);
igLightStateAttr *stage_light_off_state(Light *light);
void stage_light_set_color_rgb(Light *light, u8 *color, s32 time, s32 packed);
void stage_light_set_color(Light *light, igVec4f *color, s32 time, s32 packed);
void stage_light_set_direction(Light *light, f32 x, f32 y, f32 z);
void stage_light_update(Light *light);
void stage_light_aim(Light *light, f32 x, f32 y, f32 z);
s32 stage_lights_set(LightSet *set, s32 index, igVec4f *dir, u8 *color);
void cell_pos_set(CellPos *pos, u16 x, u16 z);
igRef<igObject> effect_build_geometry(void);

s32 effect_list_add_node(void); void effect_list_set_entry(EffectList *list, s32 entry, s32 value); void effect_list_show(EffectList *list, s32 id, s32 show);

s32 board_cursor_mark_actor(void); s32 board_cursor_move_by_pad(void); s32 board_cursor_hit_test(void);
igVec4f cell_snap(Actor *actor);
void board_marker_move_to_actor(s32 id); BoardCell *board_cell_under(Board *board, Vec4 pos); void board_marker_place_entries(s32 index, s32 place);
s32 board_markers_update(void);   
s32 actor_clip_load_step(void); s32 script_file_load_step(void); void actor_clip_release(Actor *actor, s32 slot);
void *int_list_pair_delete(void *p, s32 flags);
void func_00325090(void);
void func_003250A0(void);
void func_003250B0(void);
s32 stage_lights_set_shared(LightSet *set, s32 index, igLightAttr *attr, igLightStateAttr *state);
s32 stage_lights_remove(LightSet *set, s32 index);
void stage_lights_update(LightSet *set);
igRef<igObject> stage_light_get_transform(Light *light);
void stage_lights_release_root(LightSet *set);
igTransform *ig_transform_instantiate_from_pool(igMemoryPool *pool);
void func_00161B00(igObjectList *list, igObject *object);
void stage_lights_enable_layer(LightSet *set, s32 layer);
igNode *stage_lights_attach_node(LightSet *set, igNode *child);
s32 stage_lights_detach_node(LightSet *set, igNode *child);
void scene_set_clear_color(LightSet *set, ColorRGBA color);
void battle_attack_face_actors(void);
void cell_pos_from_world(CellPos *pos, f32 x, f32 z);
s32 board_cell_index(s32 x, s32 z);
void board_marker_move_to_cell(BoardMarker *marker, u16 x, u16 z);
void board_marker_reset(void);
void board_marker_set_mode(s32 value);
void effect_list_clear(void *p);
Effect *effect_delete(Effect *effect, s32 flags);
void effect_list_remove_slot(EffectList *list, s32 index);
void effect_list_remove_id(EffectList *list, s32 id);
void effect_list_update(EffectList *list);
s32 stage_lights_find_free(LightSet *set);
void battle_attack_states_reset(void);
void board_marker_move_entries(s32 index, igVec3f *pos, s32 time, s32 mode);
void actor_place(Actor *actor, igVec3f *pos, f32 angle);
}

/* Builds an effect's drawable: an igGeometry and an igAttrSet with a blend function, its
 * vertices written through vtxwriter_lock. __ct__6EffectFi keeps the result at 0x14. */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", effect_build_geometry);

/* Effect(s32): the draft is in docs/hard-functions.md; the two page arrays come out
 * as __construct_array calls here and as inline empty loops in the game. */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", __ct__6EffectFi);

/* Takes the effect's object off g_scene's group, releases its three references and frees it
 * when flags > 0 (the deleting destructor written out); returns effect. */
Effect *effect_delete(Effect *effect, s32 flags) {
    if (effect) {
        g_scene->attrSets[9]->removeChild(effect->ref14._ptr);
        if (effect->ref14._ptr) {
            igObjectRef::release(effect->ref14._ptr);
        }
        effect->ref14._ptr = NULL;
        if (effect->refC) {
            igObjectRef::release(effect->refC);
        }
        if (effect->ref10) {
            igObjectRef::release(effect->ref10);
        }
        effect->ref14.~igRef();
        if ((s16)flags > 0) {
            ig_free(effect);
        }
    }
    return effect;
}

/* Updates one effect (effect_list_update runs it on every effect with flags bit 0); it reads
 * g_frame_time, so it is likely a per-frame step. The body is not read in detail yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", effect_update);

/* Clears an effects list: the entry at 0x00 and its 16 slots. */
void effect_list_clear(void *p) {
    memset(p, 0, 0x44);
}

/* Deletes the effect in slot index, or every effect when index is negative. */
#ifdef NON_MATCHING
void effect_list_remove_slot(EffectList *list, s32 index) {
    if (index < 0) {
        s32 i;
        for (i = 0; i < 16; i++) {
            Effect **slot = &list->effects[i];
            if (*slot) {
                effect_delete(*slot, 1);
                *slot = NULL;
            }
        }
    } else {
        Effect **slot = &list->effects[index];
        if (*slot) {
            effect_delete(*slot, 1);
            *slot = NULL;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", effect_list_remove_slot);
#endif

/* Deletes every effect whose id (0x4030) is id; stage_entry_remove calls it for a removed entry. */
#ifdef NON_MATCHING
void effect_list_remove_id(EffectList *list, s32 id) {
    s32 i;
    for (i = 0; i < 16; i++) {
        Effect **slot = &list->effects[i];
        if (*slot && (*slot)->id == id) {
            effect_delete(*slot, 1);
            *slot = NULL;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", effect_list_remove_id);
#endif

/* Runs effect_update on every effect that has flags bit 0 set. */
void effect_list_update(EffectList *list) {
    s32 i;
    for (i = 0; i < 16; i++) {
        Effect *effect = list->effects[i];
        if (effect && (effect->flags & 1)) {
            effect_update(effect);
        }
    }
}

/* The node_visit_tree callback of effect_list_set_entry: for a scene node whose name has one of two
 * three-letter prefixes it makes an effect in the first free slot of g_effect_list (once, keeping
 * the slot in *arg), stores bytes read from hex digit pairs of the name at 0x4034-0x4037, gives
 * it an igTransformRecorder and wraps the node's children (group_wrap_children); unverified. */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", effect_list_add_node);

#ifdef NON_MATCHING
/* Makes `entry` the list's stage entry: runs effect_list_add_node over the entry's scene list (with -1)
 * and sets 0x402C of every effect of that entry to `value`. */
extern "C" void effect_list_set_entry(EffectList *list, s32 entry, s32 value) {
    s32 arg = -1;
    s32 i;

    list->entry = entry;
    node_visit_tree(g_stage->entries[entry]->root, NULL, effect_list_add_node, &arg);
    for (i = 0; i < 16; i++) {
        Effect *effect = list->effects[i];
        if (effect == NULL) {
            continue;
        }
        if (effect->id == entry) {
            effect->unk402C = value;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", effect_list_set_entry);
#endif

/* difference 19 (the loop's branch-likely slot); the game also tests `show` again in the else
 * arm (row in docs/hard-functions.md) */
#ifdef NON_MATCHING
/* Shows (show != 0: full blend, flag 4, hung under the view's group) or hides every effect of
 * the list whose id is `id`. */
extern "C" void effect_list_show(EffectList *list, s32 id, s32 show) {
    s32 i;

    for (i = 0; i < 16; i++) {
        Effect *effect = list->effects[i];
        if (effect == NULL) {
            continue;
        }
        if (effect->id != id) {
            continue;
        }
        if (show) {
            effect->unk401C = 1.0f;
            effect->unk4020 = 1.0f;
            effect->flags |= 4;
            if (!(effect->flags & 1)) {
                effect->flags &= ~2;
                effect->flags |= 1;
                g_scene->attrSets[9]->appendChild(effect->ref14._ptr);
            }
        } else {
            if (effect->flags & 1) {
                effect->flags &= ~1;
                g_scene->attrSets[9]->removeChild(effect->ref14._ptr);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", effect_list_show);
#endif

#ifdef NON_MATCHING
/* Sets the value at 0x401C of every effect with this id (0x4020 too, unless the value repeats
 * and 0x4020 is already at or below it) and sets their flags bit 1. 3 diffs: the game shares
 * the two 0x4020 stores (docs/hard-functions.md). */
extern "C" void effect_list_set_value(EffectList *list, s32 id, f32 value) {
    s32 i;
    for (i = 0; i < 16; i++) {
        Effect *effect = list->effects[i];
        if (effect == NULL) {
            continue;
        }
        if (effect->id == id) {
            if (effect->unk401C == value) {
                if (effect->unk4020 > value) {
                    effect->unk4020 = value;
                }
            } else {
                effect->unk4020 = value;
            }
            effect->unk401C = value;
            effect->flags |= 2;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", effect_list_set_value);
#endif

/* Builds the two int lists of game_337FF0's IntListPair at 0x00 and 0x08; returns p. The second
 * argument is not used. */
#ifdef NON_MATCHING
void *int_list_pair_init(void *p, void *scene) {
    __ct__7IntListFv(p);
    __ct__7IntListFv((char *)p + 8);
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", int_list_pair_init);
#endif

/* Destroys the two int lists that int_list_pair_init built and frees p when flags > 0; returns p. */
void *int_list_pair_delete(void *p, s32 flags) {
    if (p) {
        __dt__7IntListFv((char *)p + 8, -1);
        __dt__7IntListFv(p, -1);
        if ((s16)flags > 0) {
            ig_free(p);
        }
    }
    return p;
}

/* Does nothing; game_337FF0 calls it from its colour functions. */
void func_00325090(void) {
}

/* Does nothing; entry_chain_set_alpha calls it. */
void func_003250A0(void) {
}

/* Does nothing; stage_update calls it with an entry's object at 0x11C. */
void func_003250B0(void) {
}

/* Gives a new light its own igLightAttr (black ambient and specular, direction -D_00437308)
 * and an enabled igLightStateAttr pointing at it, with every reference empty. */
void stage_light_make_attrs(Light *light) {
    igVec4f ambient;
    igVec4f specular;
    igVec3f dir;
    light->mask = -1;
    light->transform._ptr = NULL;
    light->group._ptr = NULL;
    light->time._ptr = NULL;
    light->flags = 0;
    light->ambient.x = 0.0f;
    light->ambient.y = 0.0f;
    light->ambient.z = 0.0f;
    light->ambient.w = 1.0f;
    light->attr = igLightAttr::instantiateFromPool(NULL);
    ambient.x = 0.0f;
    ambient.y = 0.0f;
    ambient.z = 0.0f;
    ambient.w = 1.0f;
    light->attr->setAmbient(ambient);
    specular.x = 0.0f;
    specular.y = 0.0f;
    specular.z = 0.0f;
    specular.w = 1.0f;
    light->attr->setSpecular(specular);
    dir.x = -D_00437308.x;
    dir.y = -D_00437308.y;
    dir.z = -D_00437308.z;
    light->attr->setDirection(dir);
    light->state = igLightStateAttr::instantiateFromPool(NULL);
    setLight(light->state, light->attr);
    light->state->setEnabled(true);
    light->state2._ptr = NULL;
}

/* Builds a light that owns its attributes (stage_light_make_attrs) and sets its diffuse colour to
 * (r, g, b, 1) at once; returns light. */
Light *stage_light_init(Light *light, f32 r, f32 g, f32 b) {
    igVec4f color;
    stage_light_make_attrs(light);
    color.x = r;
    color.y = g;
    color.z = b;
    color.w = 1.0f;
    stage_light_set_color(light, &color, 0, 0);
    return light;
}

/* Builds a light on attributes that belong to someone else (flag 4): the type follows the
 * attribute's light type and the diffuse colour is copied from it; returns light. */
#ifdef NON_MATCHING
Light *stage_light_init_shared(Light *light, igLightAttr *attr, igLightStateAttr *state) {
    igVec4f *diffuse;
    light->flags = 4;
    light->mask = -1;
    light->transform._ptr = NULL;
    light->group._ptr = NULL;
    light->state2._ptr = NULL;
    light->time._ptr = NULL;
    light->ambient.x = 0.0f;
    light->ambient.y = 0.0f;
    light->ambient.z = 0.0f;
    light->ambient.w = 1.0f;
    light->attr = attr;
    light->state = state;
    switch (attr->_lightType) {
    case 1:
        light->type = 1;
        break;
    default:
        light->type = 0;
        break;
    }
    diffuse = (igVec4f *)((char *)attr + D_0046EF40->_offset);
    setVec4(light->diffuse, diffuse->x, diffuse->y, diffuse->z, diffuse->w);
    return light;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", stage_light_init_shared);
#endif

/* Releases the light's references (the attributes and transform only when it owns them) and
 * frees it when flags > 0; returns light. */
Light *stage_light_delete(Light *light, s32 flags) {
    if (light) {
        if (!(light->flags & 4)) {
            igObjectRef::release(light->attr);
            igObjectRef::release(light->state);
        }
        if (light->transform._ptr && !(light->flags & 4)) {
            igObjectRef::release(light->transform._ptr);
        }
        if (light->group._ptr) {
            igObjectRef::release(light->group._ptr);
        }
        if (light->time._ptr) {
            igObjectRef::release(light->time._ptr);
        }
        if (light->state2._ptr) {
            igObjectRef::release(light->state2._ptr);
        }
        if ((s16)flags > 0) {
            ig_free(light);
        }
    }
    return light;
}

/* Sets the light type, 0 or 1, in the igLightAttr (marking it changed) and at 0x24. */
void stage_light_set_type(Light *light, s32 type) {
    switch (type) {
    case 0: {
        igLightAttr *attr = light->attr;
        attr->_lightType = (IG_GFX_LIGHT_TYPE)0;
        attr->_changed = true;
        break;
    }
    case 1: {
        igLightAttr *attr = light->attr;
        attr->_lightType = (IG_GFX_LIGHT_TYPE)1;
        attr->_changed = true;
        break;
    }
    }
    light->type = type;
}

/* Returns the light's second state attribute (0x40), a disabled igLightStateAttr on the same
 * igLightAttr, making it the first time; scene_lighting_off uses it to switch the light off. */
igLightStateAttr *stage_light_off_state(Light *light) {
    if (!light->state2._ptr) {
        light->state2._ptr = igLightStateAttr::instantiateFromPool(NULL);
        setLight(light->state2._ptr, light->attr);
        light->state2->setEnabled(false);
    }
    return light->state2._ptr;
}

/* Sets the diffuse colour from three bytes (0-255) through stage_light_set_color, with the same time
 * and packed count and mode. */
#ifdef NON_MATCHING
void stage_light_set_color_rgb(Light *light, u8 *color, s32 time, s32 packed) {
    igVec4f target;
    target.x = (u32)color[0] / 255.0f;
    target.y = (u32)color[1] / 255.0f;
    target.z = (u32)color[2] / 255.0f;
    target.w = 1.0f;
    stage_light_set_color(light, &target, time, packed);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", stage_light_set_color_rgb);
#endif

/* Sets the diffuse colour at once when time is 0, else starts an animation of value type 0xB
 * towards it over time (packed: count - 1 in the low byte, mode above). Marks the light for
 * stage_light_update. */
void stage_light_set_color(Light *light, igVec4f *color, s32 time, s32 packed) {
    u16 count = (packed & 0xFF) + 1;
    s32 mode = (u16)(packed >> 8);
    if (!(mode & 0x1028)) {
        anim_stop_in_range(light, &light->ambient);
    }
    if (time == 0) {
        light->diffuse.x = color->x;
        light->diffuse.y = color->y;
        light->diffuse.z = color->z;
        light->diffuse.w = color->w;
    } else {
        anim_start((u32)light, 0, (u32)light, (u32)color, 0xB, count, mode | 0x8000, (f32)time);
    }
    light->flags |= 0x80000001;
}

/* Points the light's igLightAttr along (x, y, z) and marks the light for stage_light_update. */
void stage_light_set_direction(Light *light, f32 x, f32 y, f32 z) {
    igVec3f dir;
    dir.x = x;
    dir.y = y;
    dir.z = z;
    light->attr->setDirection(dir);
    light->flags |= 0x80000000;
}

/* The light's per-frame step: while it is marked, copies the diffuse and ambient colours to the
 * igLightAttr, and clears the marks once no animation runs on the light. */
void stage_light_update(Light *light) {
    s32 busy = 0;
    if (light->flags & 0x80000000) {
        switch (light->type) {
        case 0:
            busy = anim_find_in_range((u32)light, (u32)light + 0x48);
            break;
        case 1:
            busy = anim_find_in_range((u32)light, (u32)light + 0x48);
            break;
        }
        if (light->flags & 1) {
            igVec4f diffuse;
            igVec4f ambient;
            diffuse.x = light->diffuse.x;
            diffuse.y = light->diffuse.y;
            diffuse.z = light->diffuse.z;
            diffuse.w = light->diffuse.w;
            ambient.x = light->ambient.x;
            ambient.y = light->ambient.y;
            ambient.z = light->ambient.z;
            ambient.w = light->ambient.w;
            light->attr->setDiffuse(diffuse);
            light->attr->setAmbient(ambient);
        }
        if (!busy) {
            light->flags &= ~3;
        }
    }
    if (!busy) {
        light->flags &= 0x7FFFFFFC;
    }
}

/* Points the light along (x, y, z), or along (-1, -1, -1) when x + y + z is 0, without marking
 * it; used when stage_lights_set makes a new light. */
void stage_light_aim(Light *light, f32 x, f32 y, f32 z) {
    igVec3f dir;
    if (z + (x + y) == 0.0f) {
        x = -1.0f;
        y = x;
        z = x;
    }
    dir.x = x;
    dir.y = y;
    dir.z = z;
    light->attr->setDirection(dir);
}

/* Empties the 64 slots, makes the light state set and an enabled lighting state, and puts a
 * default light in slot 0 (pointing down -z, black). */
#ifdef NON_MATCHING
LightSet::LightSet() {
    s32 i;
    igVec4f dir;
    u8 color[4];

    count = 0;
    for (i = 0; i < 64; i++) {
        lights[i] = NULL;
    }
    root = (igAttrSet *)NULL;
    stateSet.instantiate(NULL);
    lighting.instantiate(NULL);
    lighting->setEnabled(true);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;
    dir.w = 1.0f;
    color[0] = 0;
    color[1] = 0;
    color[2] = 0;
    color[3] = 0;
    stage_lights_set(this, 0, &dir, color);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", __ct__8LightSetFv);
#endif

/* Destroys each light (stage_light_delete); the compiler releases the three references and frees
 * the set (deleting destructor). */
LightSet::~LightSet() {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lights[i] != NULL) {
            stage_light_delete(lights[i], 1);
            lights[i] = NULL;
        }
    }
}

/* Returns the first empty slot of the light set, or -1 when all 64 are used. */
s32 stage_lights_find_free(LightSet *set) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (!set->lights[i]) {
            return i;
        }
    }
    return -1;
}

/* Sets light index of the set from a direction and three colour bytes: a missing light is
 * made (a light whose type is not 0 is deleted first), and an existing one is re-aimed and given the
 * colour at once. Returns 0. */
#ifdef NON_MATCHING
s32 stage_lights_set(LightSet *set, s32 index, igVec4f *dir, u8 *color) {
    Light **slot = &set->lights[index];
    Light *light;
    if (*slot && (*slot)->type != 0) {
        stage_light_delete(*slot, 1);
        *slot = NULL;
        set->count--;
    }
    light = *slot;
    if (!light) {
        Light *made = (Light *)operator_new(sizeof(Light));
        if (made) {
            f32 x = dir->x;
            f32 y = dir->y;
            f32 z = dir->z;
            f32 b = (u32)color[2] / 255.0f;
            f32 g = (u32)color[1] / 255.0f;
            stage_light_init(made, (u32)color[0] / 255.0f, g, b);
            stage_light_set_type(made, 0);
            stage_light_aim(made, x, y, z);
        }
        *slot = made;
        set->count++;
    } else {
        igVec3f d;
        igVec4f c;
        f32 x = dir->x;
        f32 y = dir->y;
        f32 z = dir->z;
        if (z + (x + y) == 0.0f) {
            x = -1.0f;
            y = -1.0f;
            z = -1.0f;
        }
        d.x = x;
        d.y = y;
        d.z = z;
        light->attr->setDirection(d);
        c.z = (u32)color[2] / 255.0f;
        c.y = (u32)color[1] / 255.0f;
        c.x = (u32)color[0] / 255.0f;
        c.w = 1.0f;
        anim_stop_in_range(light, &light->ambient);
        light->diffuse.x = c.x;
        light->diffuse.y = c.y;
        light->diffuse.z = c.z;
        light->diffuse.w = c.w;
        light->flags |= 0x80000001;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", stage_lights_set);
#endif

/* Puts a light on borrowed attributes (stage_light_init_shared) in slot index, deleting the light that
 * was there; returns 0. */
s32 stage_lights_set_shared(LightSet *set, s32 index, igLightAttr *attr, igLightStateAttr *state) {
    Light *light;
    Light **slot = &set->lights[index];
    if (*slot) {
        stage_light_delete(*slot, 1);
        *slot = NULL;
        set->count--;
    }
    light = (Light *)operator_new(sizeof(Light));
    if (light) {
        light = stage_light_init_shared(light, attr, state);
    }
    *slot = light;
    set->count++;
    return 0;
}

/* Deletes light index of the set; slot 0, the default light, is never removed. Returns 1. */
s32 stage_lights_remove(LightSet *set, s32 index) {
    if (index) {
        Light **slot = &set->lights[index];
        if (*slot) {
            stage_light_delete(*slot, 1);
            *slot = NULL;
            set->count--;
        }
    }
    return 1;
}

/* Runs stage_light_update on each light of the set, once per frame from game_frame. */
#ifdef NON_MATCHING
void stage_lights_update(LightSet *set) {
    s32 left = set->count;
    if (left) {
        s32 i = 0;
        do {
            Light *light = *(Light **)((char *)set + i);
            if (light) {
                stage_light_update(light);
                left--;
            }
            i += 4;
        } while (left);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", stage_lights_update);
#endif

/* Rebuilds the light set's scene objects from its lights: lists every light in the active array,
 * puts the type-0 lights (and type-1 ones without a transform) in a new igLightSet under a new
 * igTransform, disables every active light's state attribute and gathers them in a new
 * igLightStateSet, and makes a new root igAttrSet holding the lighting state, the transform, the
 * transforms of type-1 lights (a borrowed light, flag 4, is re-placed at its stage entry's pose
 * and time base first) and the state set. With no lights it drops the root. */
#ifdef NON_MATCHING
void stage_lights_build_scene(LightSet *set) {
    igRef<igTransform> transform(ig_transform_instantiate_from_pool(NULL), igTakeReference());
    igNewRef<igLightSet> lightSet(NULL);
    s32 i;

    set->activeCount = 0;
    for (i = 0; i < 64; i++) {
        if (set->lights[i]) {
            if (set->lights[i]->type == 0) {
                func_00161B00(lightSet->_lights, set->lights[i]->attr);
            } else if (set->lights[i]->type == 1) {
                if (stage_light_get_transform(set->lights[i]) == NULL) {
                    func_00161B00(lightSet->_lights, set->lights[i]->attr);
                }
            }
            set->active[set->activeCount++] = set->lights[i];
        }
    }
    if (set->activeCount) {
        set->stateSet.instantiate(NULL);
        for (i = 0; i < set->activeCount; i++) {
            set->active[i]->state->setEnabled(false);
            func_00161B00(set->stateSet->_lightEnables, set->active[i]->state);
        }
        set->root.instantiate(NULL);
        func_00161B00(set->root->_attributes, set->lighting);
        transform->appendChild(lightSet);
        set->root->appendChild(transform);
        for (i = 0; i < set->activeCount; i++) {
            if ((set->active[i]->flags & 4) && set->active[i]->type == 1) {
                if (stage_light_get_transform(set->active[i])) {
                    /* A borrowed light: its transform follows its stage entry. */
                    StageEntry *entry = g_stage->entries[set->active[i]->tag];
                    igTransform *group = (igTransform *)set->active[i]->group._ptr;
                    if (entry) {
                        igTimeTransform *time;
                        group->vfunc74();
                        group->applyMatrix(&entry->pose.m);
                        time = (igTimeTransform *)set->active[i]->time._ptr;
                        time->setBiasLong(entry->track->timeBase);
                        set->root->appendChild(time);
                    }
                }
            } else if (set->active[i]->type == 1) {
                set->root->appendChild((igNode *)stage_light_get_transform(set->active[i])._ptr);
            }
        }
        set->root->appendChild(set->stateSet);
    } else {
        set->root = (igAttrSet *)NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", stage_lights_build_scene);
#endif

/* Returns a counted reference to the light's transform (0x2C). */
igRef<igObject> stage_light_get_transform(Light *light) {
    return light->transform;
}

/* Drops the set's root node and light state set (0x204, 0x20C). */
void stage_lights_release_root(LightSet *set) {
    set->root = (igAttrSet *)NULL;
    set->stateSet = (igLightStateSet *)NULL;
}

/* Enables the state attribute of each active light whose mask has bit layer and disables the
 * others. */
void stage_lights_enable_layer(LightSet *set, s32 layer) {
    s32 i;
    for (i = 0; i < set->activeCount; i++) {
        Light *light = set->active[i];
        igLightStateAttr *state = light->state;
        if (light->mask & (1 << layer)) {
            state->setEnabled(true);
        } else {
            state->setEnabled(false);
        }
    }
}

/* Hangs child under the light state set and returns the root above it, so a traversal of the
 * root sees the lights; without a root it returns child. */
igNode *stage_lights_attach_node(LightSet *set, igNode *child) {
    if (set->root._ptr) {
        set->stateSet._ptr->appendChild(child);
        child = set->root._ptr;
    }
    return child;
}

/* Takes child off the light state set again (stage_lights_attach_node's pair); returns 0. */
s32 stage_lights_detach_node(LightSet *set, igNode *child) {
    if (set->root._ptr) {
        set->stateSet._ptr->removeChild(child);
    }
    return 0;
}

#ifdef NON_MATCHING
void scene_set_clear_color(LightSet *set, ColorRGBA color) {
    f32 b = (u32)color.b / 255.0f;
    Scene *scene = g_scene;
    scene->clearColor[0] = (u32)color.r / 255.0f;
    scene->clearColor[1] = (u32)color.g / 255.0f;
    scene->clearColor[2] = b;
    scene->clearColor[3] = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", scene_set_clear_color);
#endif

/* Clears the attacker and target states of g_attack (0x1C bytes each, 0x1A set to 0xFFFF) and
 * three attack flags; script_op_attack_setup runs it first. */
void battle_attack_states_reset(void) {
    s32 off = 0;
    D_004FE878 = 0;
    D_004FE874 = -1.0f;
    memset(&g_attack.attackerState, 0, 0x1C);
    g_attack.attackerState.unk18 = 0;
    g_attack.attackerState.unk1A = 0xFFFF;
    memset(&g_attack.targetState, 0, 0x1C);
    g_attack.targetState.unk18 = 0;
    g_attack.targetState.unk1A = 0xFFFF;
    g_attack.flags.bit1 = off;
    g_attack.flags.bit7 = off;
    g_attack.flags2.bit0 = off;
}

/* Turns the attacker and the target to face each other, and the actor of code 0x1D (when in
 * use) the way the attacker faces. */
#ifdef NON_MATCHING
void battle_attack_face_actors(void) {
    Actor *from = g_attack.attacker;
    Actor *to = g_attack.target;
    f32 dz = to->cur.pos.z - from->cur.pos.z;
    f32 dx = to->cur.pos.x - from->cur.pos.x;
    f32 dy = 0.0f;
    f32 inv = 1.0f / sqrtf(dz * dz + (dx * dx + dy));
    f32 angle;
    Actor *actor;
    igVec4f angles;
    igVec4f angles2;
    igVec4f angles3;
    dz *= inv;
    dx *= inv;
    angle = acosf(dz);
    if (dx < 0.0f) {
        angle *= -1.0f;
    }
    angles.x = 0.0f;
    angles.y = angle;
    angles.z = 0.0f;
    angles.w = 1.0f;
    xform_turn_to_angles(from, &angles, 0x32, 0);
    angles2.x = 0.0f;
    angles2.y = 3.141592f + angle;
    angles2.z = 0.0f;
    angles2.w = 1.0f;
    xform_turn_to_angles(to, &angles2, 0x32, 0);
    actor = &g_board_actors[actor_resolve_code(0x1D, 0)];
    if (actor->flags & 1) {
        angles3.x = 0.0f;
        angles3.y = angle;
        angles3.z = 0.0f;
        angles3.w = 1.0f;
        xform_turn_to_angles(actor, &angles3, 0x32, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", battle_attack_face_actors);
#endif

/* Sets pos to the board cell under world (x, z): cells are 10 units wide. */
void cell_pos_from_world(CellPos *pos, f32 x, f32 z) {
    u16 cellX = x / 10.0f;
    cell_pos_set(pos, cellX, (u32)(z / 10.0f) & 0xFFFF);
}

/* Stores cell (x, z) in pos with the height of that cell of g_board's current grid. */
void cell_pos_set(CellPos *pos, u16 x, u16 z) {
    BoardCell *cell;
    pos->x = x;
    pos->z = z;
    cell = &g_board->cells[pos->x + pos->z * g_board->grids[g_board->gridIndex]->w];
    pos->height = cell->height;
}

/* Returns the index of cell (x, z) in g_board's current grid, or -1 outside it. */
s32 board_cell_index(s32 x, s32 z) {
    BoardGrid *size;
    s32 w;
    if (x < 0 || z < 0) {
        return -1;
    }
    size = g_board->grids[g_board->gridIndex];
    w = size->w;
    if (x > w - 1 || size->h - 1 < z) {
        return -1;
    }
    return x + z * w;
}

/* Puts the marker on cell (x, z): stores the cell and its height and sets its world position
 * to the cell's centre, 0.4 above the cell. */
#ifdef NON_MATCHING
void board_marker_move_to_cell(BoardMarker *marker, u16 x, u16 z) {
    marker->cell.set(x, z);
    marker->pos.y = 1.25f * marker->cell.height;
    marker->pos.x = marker->cell.x * 10 + 5;
    marker->pos.z = marker->cell.z * 10 + 5;
    marker->pos.y = 0.4f + marker->pos.y;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_marker_move_to_cell);
#endif

/* Clears the board marker g_board_marker and sets both its actor ids to 0xFFFF (none). */
void board_marker_reset(void) {
    memset(&g_board_marker, 0, 0x80);
    g_board_marker.selectedActor = 0xFFFF;
    g_board_marker.id2 = 0xFFFF;
}

/* Sets the marker's mode (script_op_board_cam_next_view): 1 settles it on the cell under its position at
 * that cell's height and sets flag bit 0; 2 clears bit 0; any other mode clears bits 0-2. */
void board_marker_set_mode(s32 value) {
    s32 mode = (u8)value;
    if (g_board_marker.entries[0]) {
        if (mode == 1) {
            if (!(g_board_marker.flags & 1)) {
                f32 z = g_board_marker.pos.z;
                Board *board;
                s32 cellZ;
                s32 cellX;
                BoardCell *cell;
                g_board_marker.cell.x = g_board_marker.pos.x / 10.0f;
                g_board_marker.cell.z = z / 10.0f;
                board = g_board;
                cell = &board->cells[g_board_marker.cell.x + g_board_marker.cell.z * board->grids[board->gridIndex]->w];
                g_board_marker.cell.height = cell->height;
                cellZ = (u16)(g_board_marker.pos.z / 10.0f);
                cellX = (u16)(g_board_marker.pos.x / 10.0f);
                g_board_marker.pos.y = 0.4f + 1.25f * board->cells[UnkGridBoard_index(board, cellX, cellZ)].height;
            }
            g_board_marker.flags |= 1;
        } else if (mode == 2) {
            g_board_marker.flags &= 0xFE;
            g_board_marker.stepState = 0;
        } else {
            g_board_marker.flags &= 0xFE;
            g_board_marker.flags &= 0xFB;
            g_board_marker.flags &= 0xFD;
            g_board_marker.stepState = 0;
        }
    }
}

/* While the cursor entry is placed (g_board_marker.flags bit 0), looks for the board actor on the
 * cursor cell and marks it; marker opcodes of game_2C3500 and handlers in game_2D2310,
 * game_341B00 and game_3A63C0 call it.
 * - The first of the 32 actors with flags bits 0 and 1 set, owner (info 0x04) not 3, standing on
 *   g_board_marker.cell (its position / 10): flags bit 1 set and bit 2 cleared; with a marker entry
 *   entries[2], that entry moves to the actor (xform_move_to) and turns to its snapped facing
 *   (actor_facing_snap, xform_turn_to_angles), and pos.y becomes 0.4 + 1.25 * the height of the
 *   board cell under pos (cell index -1 when pos is off the board).
 * - No such actor: flags bit 1 cleared and bit 2 set. */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_cursor_mark_actor);

/* Moves the board cursor's position (g_board_marker.pos x and z) from the pad, for the cell
 * editors (script_op_edit_cell_heights/ids).
 * With the stick (pad 0x130/0x131) or the held d-pad (0x100 bits 0x10-0x80; diagonals at 0.7)
 * it steps along the camera heading (1.5 times faster while 0x2000 is held), refusing a step
 * into a cell whose tile fails func_00366360 unless flag 0x42D is set; it clamps to the board,
 * sets g_board_marker.cell and puts the height pos.y at 0.4 + 1.25 * the cell's height.
 * Without input it eases the position halfway to the centre of the cursor cell each frame. */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_cursor_move_by_pad);

/* Tests what the board cursor is on: an actor's footprint (returns 1-5, keeping the actor in
 * g_board_marker.id2) or else an item of g_hit_areas (returns 6); 0 for nothing (handbook 7.4). */
#ifdef NON_MATCHING
s32 board_cursor_hit_test(void) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < 32; i++) {
        Actor *actor = &g_board_actors[i];

        if (actor->flags & 1) {
            u16 x = (u32)(actor->cur.pos.x / 10.0f);
            u16 z = (u32)(actor->cur.pos.z / 10.0f);
            s32 size;

            switch (actor->fields154.size) {
            case 1:
                size = 2;
                break;
            case 6:
            case 5:
            case 2:
                size = 3;
                break;
            case 3:
                size = 4;
                break;
            default:
                size = 1;
                break;
            }
            if (x <= g_board_marker.cell.x && g_board_marker.cell.x < x + size && z <= g_board_marker.cell.z && g_board_marker.cell.z < z + size) {
                g_board_marker.id2 = i;
                if (g_board_marker.selectedActor == i) {
                    switch (actor->info->owner) {
                    case 0:
                        result = 4;
                        break;
                    case 3:
                        result = 5;
                        break;
                    default:
                        result = 2;
                        break;
                    }
                } else {
                    g_board_marker.selectedActor = i;
                    switch (actor->info->owner) {
                    case 0:
                        result = 1;
                        break;
                    case 1:
                        result = 2;
                        break;
                    case 2:
                        result = 3;
                        break;
                    case 3:
                        result = 5;
                        break;
                    default:
                        result = 0;
                        break;
                    }
                }
                break;
            }
        }
    }
    if (result == 0) {
        g_board_marker.id2 = 0xFFFF;
        if (g_hit_areas != NULL) {
            for (i = 0; i < 64; i++) {
                if (g_hit_areas->items[i] != NULL && byte_rect_contains(g_hit_areas->items[i], g_board_marker.cell.x, g_board_marker.cell.z)) {
                    result = 6;
                    g_hit_areas->hit = i;
                    break;
                }
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_cursor_hit_test);
#endif

#ifdef NON_MATCHING
/* Moves the board marker onto actor id's cell (g_board_marker.selectedActor's when it is not
 * 0xFFFF): when the cell changed, stores the cell and its height and puts both marker poses at
 * its centre, 0.4 above the cell. */
void board_marker_move_to_actor(s32 id) {
    if (g_board_marker.selectedActor != 0xFFFF) {
        id = g_board_marker.selectedActor;
    }
    g_board_marker.stepState = 0;
    igVec4f pos = cell_snap(&g_board_actors[id]);
    pos.y = 0.4f + g_board->worldHeight(pos);
    s32 oldX = (s16)(g_board_marker.pos.x / 10.0f);
    s32 oldZ = (s16)(g_board_marker.pos.z / 10.0f);
    s32 newX = (s16)(pos.x / 10.0f);
    s32 newZ = (s16)(pos.z / 10.0f);
    if (oldX == newX && oldZ == newZ) {
        return;
    }
    g_board_marker.cell.x = pos.x / 10.0f;
    g_board_marker.cell.z = pos.z / 10.0f;
    g_board_marker.cell.height = g_board->cellUnder(pos)->height;
    pos.y = 0.4f + g_board->worldHeight(pos);
    pos.x = 5.0f + 10.0f * g_board_marker.cell.x;
    pos.z = 5.0f + 10.0f * g_board_marker.cell.z;
    g_board_marker.pos.x = pos.x;
    g_board_marker.pos.y = pos.y;
    g_board_marker.pos.z = pos.z;
    if (g_board_marker.entries[0]) {
        xform_move_to(g_board_marker.entries[0], &pos, 0, 0);
    }
    if (g_board_marker.entries[1]) {
        xform_move_to(g_board_marker.entries[1], &pos, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_marker_move_to_actor);
#endif

#ifdef NON_MATCHING
/* The board cell under pos: cells are 10 units, rows grids[gridIndex]->w wide. */
BoardCell *board_cell_under(Board *board, Vec4 pos) {
    return &board->cells[(s32)pos.x / 10 + (s32)pos.z / 10 * board->grids[board->gridIndex]->w];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_cell_under);
#endif

#ifdef NON_MATCHING
/* Moves the board marker's stage entry index, or all four when index is negative, to pos
 * through xform_move_to (arg2 and arg3 passed on). */
void board_marker_move_entries(s32 index, igVec3f *pos, s32 time, s32 mode) {
    s32 i;
    s32 last;
    if (index < 0) {
        i = 0;
        last = 3;
    } else {
        i = index;
        last = index;
    }
    for (; i <= last; i++) {
        void *entry = g_board_marker.entries[i];
        if (entry) {
            igVec4f p;
            setVec4(p, pos->x, pos->y, pos->z, 1.0f);
            xform_move_to(entry, &p, time, mode);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_marker_move_entries);
#endif

/* Places (place != 0) or takes off the board marker entry index, or all four when index is
 * negative: placing snaps the cursor cell to g_board_marker.pos (pos.y to 0.4 + 1.25 times the
 * cell height) and moves each entry whose flag bit (1, 4, 0, 2 for entries 0-3) is clear to the
 * cell centre, setting the bit; taking off clears the bits. The game inlines
 * board_marker_move_entries. */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_marker_place_entries);

/* Per-frame update of the board markers (game_frame), driven by g_board_marker.flags.
 * Flag 0x20: shows or hides the entry at g_board_marker (entry_show, flag 1).
 * Flag 1 (camera state not 0xD): puts the cursor entry (entries[1]) at the cursor position 1.0
 *   above a height blended from the four cells around it (1.25 per step); a neighbour that
 *   func_0036A670 rejects snaps the position to the cell centre unless flag 0x42D is set.
 * Flag 2 (and not flag 0x45F): turns entries[3] slowly and keeps it shown, else hides
 *   it and entries[2].
 * Last, the cursor position (pos) goes through the camera's matrix at 0xC8
 *   into viewPos. */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", board_markers_update);

/* Puts the actor back at its saved pose: copies it to cur and moves and turns the stage entry
 * there (actor_place). */
void actor_restore_pose(Actor *actor) {
    igVec4f *rot;
    igVec3f pos;
    actor->cur.pos.x = actor->saved.pos.x;
    actor->cur.pos.y = actor->saved.pos.y;
    actor->cur.pos.z = actor->saved.pos.z;
    actor->cur.pos.w = actor->saved.pos.w;
    actor->cur.rot.x = actor->saved.rot.x;
    actor->cur.rot.y = actor->saved.rot.y;
    actor->cur.rot.z = actor->saved.rot.z;
    actor->cur.rot.w = actor->saved.rot.w;
    actor->cur.scale.x = actor->saved.scale.x;
    actor->cur.scale.y = actor->saved.scale.y;
    actor->cur.scale.z = actor->saved.scale.z;
    actor->cur.scale.w = actor->saved.scale.w;
    actor->cur.flags = actor->saved.flags;
    actor->cur.flags |= 3;
    rot = xform_get_angles(&actor->saved);
    pos.x = actor->saved.pos.x;
    pos.y = actor->saved.pos.y;
    pos.z = actor->saved.pos.z;
    actor_place(actor, &pos, rot->y);
}

/* Moves the actor's stage entry to pos with y angle angle and copies the entry's pose to cur,
 * scaled by the info's size (0x12) / 100; nothing for an actor not in use. */
void actor_place(Actor *actor, igVec3f *pos, f32 angle) {
    if (actor->flags & 1) {
        StageEntry *entry = g_stage->entries[actor->entry];
        igVec4f p;
        igVec4f angles;
        f32 scale;
        angles.x = 0.0f;
        angles.y = angle;
        angles.z = 0.0f;
        angles.w = 1.0f;
        xform_turn_to_angles(entry, &angles, 0, 0);
        setVec4(p, pos->x, pos->y, pos->z, 1.0f);
        xform_move_to(entry, &p, 0, 0);
        actor->cur.pos.x = entry->pose.t.pos.x;
        actor->cur.pos.y = entry->pose.t.pos.y;
        actor->cur.pos.z = entry->pose.t.pos.z;
        actor->cur.pos.w = entry->pose.t.pos.w;
        actor->cur.rot.x = entry->pose.t.rot.x;
        actor->cur.rot.y = entry->pose.t.rot.y;
        actor->cur.rot.z = entry->pose.t.rot.z;
        actor->cur.rot.w = entry->pose.t.rot.w;
        actor->cur.scale.x = entry->pose.t.scale.x;
        actor->cur.scale.y = entry->pose.t.scale.y;
        actor->cur.scale.z = entry->pose.t.scale.z;
        actor->cur.scale.w = entry->pose.t.scale.w;
        actor->cur.flags = entry->pose.t.flags;
        actor->cur.flags |= 3;
        scale = (u32)(u16)actor->info->unk12 / 100.0f;
        actor->cur.scale.x = scale;
        actor->cur.scale.y = scale;
        actor->cur.scale.z = actor->cur.scale.x;
        actor->cur.scale.w = 1.0f;
        actor_sync_entry(actor);
    }
}

/* Returns the actor's id table kind (0-4: ids0 to ids4), or NULL. */
u8 *actor_id_table(Actor *actor, s32 kind) {
    switch (kind) {
    case 0:
        return &actor->ids0;
    case 1:
        return actor->ids1.v;
    case 2:
        return actor->ids2.v;
    case 3:
        return actor->ids3.v;
    case 4:
        return actor->ids4.v;
    }
    return NULL;
}

/* One step of loading a clip file's data into an actor's clip slot (script_op_actor_clip_load and
 * game_37E970 call it until it returns below 0): through stage_start_clip_data,
 * stage_entry_create_parts, actor_clip_slot_set, stage_clips_loading and
 * scene_is_built; returns the next step, or -1 when done. Not read in detail (asm). */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", actor_clip_load_step);

/* One step of loading a script file for script_op_script_file_run, in the manner of
 * actor_clip_load_step (stage_entry_create_parts, stage_clips_loading, scene_is_built);
 * returns the next step, below 0 when done. Not read in detail (asm). */
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", script_file_load_step);

extern "C" {
void actor_clip_slot_clear(Actor *actor, s32 slot);
s32 actor_effect_remove(Actor *actor, s32 slot, s32 index);
s32 stage_entry_stop_chain(Stage *stage, s32 slot);
}
/* Releases clip slot slot of the actor: when it is the current slot (0x11C) calls actor_play_clip_object
 * with the cell at 0x124 (or 0, 0), then stops the slot's effects (actor_effect_remove), clears the clip slot and stops the stage
 * entry chains of id table slot, setting the ids to 0xFF. Slot 0 has one entry, the others 8. */
#ifdef NON_MATCHING
void actor_clip_release(Actor *actor, s32 slot) {
    s32 i;
    u8 *ids;

    switch (slot) {
    case 0:
        ids = &actor->ids0;
        break;
    case 1:
        ids = actor->ids1.v;
        break;
    case 2:
        ids = actor->ids2.v;
        break;
    case 3:
        ids = actor->ids3.v;
        break;
    case 4:
        ids = actor->ids4.v;
        break;
    default:
        ids = NULL;
        break;
    }
    if (actor->clip.slot == slot) {
        if (actor->nextClip.slot >= 0 && actor->nextClip.index >= 0) {
            actor_play_clip_object(actor, actor->nextClip.slot, actor->nextClip.index, 3, 0, -1.0f, -1.0f, -1.0f, -1.0f);
        } else {
            actor_play_clip_object(actor, 0, 0, 3, 0, -1.0f, -1.0f, -1.0f, -1.0f);
        }
        actor->unk1D0 = 0;
    }
    for (i = 0; i < 8; i++) {
        actor_effect_remove(actor, slot, i);
        if (slot == 0) {
            break;
        }
    }
    actor_clip_slot_clear(actor, slot);
    for (i = 0; i < 8; i++) {
        if (ids[i] != 0xFF) {
            stage_entry_stop_chain(g_stage, ids[i]);
            ids[i] = 0xFF;
        }
        if (slot == 0) {
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3239B0", actor_clip_release);
#endif
