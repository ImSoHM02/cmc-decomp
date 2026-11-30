/* Stage actors' looks and the 2D image bank's setup: an actor's clip, parts, blending
 * (igOverrideAttrSet with a blend function and a material), colour and alpha fades, lights
 * taken from its scene, node matrices and screen projection; a track's shader buffers
 * (_isTransparent); the bank singleton g_image2d_bank and the textures (Texture) of its
 * objects: images cut into rectangles, CLUT sets and their context handles. */
#include "common.h"
#include "game/scene.h"
#include "game/stage.h"
#include "game/actorlists.h"
#include "game/texture.h"
#include "game/light.h"
#include "game/image2d.h"
#include "alchemy/igThreadManager.h"
#include "alchemy/igThread.h"
#include "alchemy/igImage.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igLightStateSet.h"
#include "alchemy/igLightSet.h"
#include "alchemy/igLightList.h"
#include "alchemy/igTransform.h"
#include "alchemy/igTimeTransform.h"
#include "alchemy/igLightStateAttrList.h"
#include "alchemy/igLightStateAttr.h"
#include "alchemy/igIntList.h"
#include "alchemy/igModelViewMatrixBoneSelect.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igClut.h"
#include "alchemy/igObjectList.h"
#include "alchemy/igOverrideAttrSet.h"
#include "alchemy/igAttrList.h"
#include "alchemy/igMaterialAttr.h"
#include "alchemy/ssBlendFunctionAttr.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"

/* The scene an actor draws into (view): the group its parts hang under. */
class UnkMatrixSource337;

typedef struct UnkActorScene {
    /* 0x00 */ char pad00[0x20];
    /* 0x20 */ UnkMatrixSource337 *source; /* the matrices when useMatrices is clear */
    /* 0x24 */ igMatrix44f *matrices;
    /* 0x28 */ char pad28[4];
    /* 0x2C */ void *group;
    /* 0x30 */ char pad30[0x49];
    /* 0x79 */ u8 useMatrices;
    /* 0x7A */ char pad7A[2];
    /* 0x7C */ igMatrix44f m7C;
    /* 0xBC */ igMatrix44f mBC;
} UnkActorScene;

/* A part an actor attaches (view): the clip keys it holds. */
typedef struct UnkActorPart {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ igIntList *keys;

    s32 getKeyCount() const {
        s32 count = 0;

        if (keys != NULL) {
            count = keys->getCount();
        }
        return count;
    }
} UnkActorPart;

extern "C" {
u32 func_002AC750(Stage *stage, s32 value);
void func_002001E0(void *group, UnkActorPart *part);
}

/* A rectangle of floats: right, left, bottom, top (view). */
typedef struct UnkRectF {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
} UnkRectF;

extern void *g_pool_set;

extern "C" igThreadManager *D_00470B30;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkEntryRef {
    /* 0x00 */ StageEntry *entry;
    /* 0x04 */ s32 index;
    /* 0x08 */ s32 record;
    /* 0x0C */ char pad0C[8];
    /* 0x14 */ s32 unk14;
} UnkEntryRef;

typedef struct UnkRequest {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u8 active;
    /* 0x0D */ char pad0D[3];
    /* 0x10 */ struct UnkRequest *self;
} UnkRequest;

/* A view of StageEntry (stage.h; same names where the two agree). It stays a view because its
 * matched users treat 0xC8 as a raw pointer they retain and release by hand (actor_set_held_object)
 * where StageEntry has an igRef that stage_entry_delete releases, 0xD4/0xD8 as arrays of eleven
 * objects where StageEntry has s32 words, and 0xB4/0xC0/0xC4 as raw pointers (fold16). The functions
 * that read none of those take StageEntry * (fold20). */
typedef struct UnkActor2 {
    /* 0x000 */ s32 unk000;
    /* 0x004 */ char pad004[0xB0];
    /* 0x0B4 */ struct UnkActorScene *scene;
    /* 0x0B8 */ char pad0B8[8];
    /* 0x0C0 */ void *unkC0;
    /* 0x0C4 */ void *unkC4;
    /* 0x0C8 */ igObject *heldObject;
    /* 0x0CC */ Track *track;
    /* 0x0D0 */ char pad0D0[4];
    /* 0x0D4 */ igObject **unkD4; /* 11 objects (actor_request_cancel) */
    /* 0x0D8 */ igObject **unkD8; /* 11 objects (actor_switch_clip) */
    /* 0x0DC */ igRef<igOverrideAttrSet> attrs; /* actor_set_blend */
    /* 0x0E0 */ igRef<igMaterialAttr> material;
    /* 0x0E4 */ char pad0E4[0xC];
    /* 0x0F0 */ u32 flags;
    /* 0x0F4 */ char pad0F4[2];
    /* 0x0F6 */ u16 slot; /* also the tag of its lights (actor_remove_lights) */
    /* 0x0F8 */ u16 clip;
    /* 0x0FA */ s16 clipSlot; /* read signed by actor_request_cancel */
    /* 0x0FC */ char pad0FC[2];
    /* 0x0FE */ u16 unkFE;
    /* 0x100 */ u16 *remap;
    /* 0x104 */ u16 remapCount; /* actor_build_remap */
    /* 0x106 */ char pad106[6];
    /* 0x10C */ EntryLightSet *lights;
    /* 0x110 */ char pad110[0xC];
    /* 0x11C */ IntListPair *lists; /* made by actor_make_lists */
    /* 0x120 */ char pad120[8];
    /* 0x128 */ struct UnkActor2 *next;
} UnkActor2;

extern "C" void *operator_new(u32 size);
extern "C" void func_0014F780(void *p);

extern "C" {

extern s32 D_00441A30[];
extern void *_Meta__15igLightStateSet;
extern void *_Meta__10igLightSet;

void track_apply_colors(void *track);
void node_visit_tree_exact_children(void *arg0, void *arg1, igObject *(*callback)(igObject *, u16), u16 arg3);
EntryLightSet *lightset_delete(EntryLightSet *set, s32 flags);
s32 lightset_remove_light(EntryLightSet *set, s32 index);
s32 actor_set_clip(UnkActor2 *actor, s32 value);
void actor_set_clip_by_index(UnkActor2 *actor, s32 index);
s32 actor_clip_owner(StageEntry *actor);
s32 actor_remap_index(StageEntry *actor, s32 value);
s32 func_0033AFB0(StageEntry *actor);
igObject *actor_scene_add_light_enables(igObject *node, u16 arg);
igObject *actor_scene_hang_light_transforms(igObject *node, u16 arg);
void func_0033BB80(UnkActor2 *actor);
UnkEntryRef *entryref_init(UnkEntryRef *ref, s32 index);
void func_0033BD10(UnkRequest *request);
void shaderbuf_free(ShaderBuffers *buffers);
void image2d_bank_create(void);
Image2DBank *image2d_bank_init(Image2DBank *singleton);
void *image2d_slot_init(void *obj);

}

/* Applies a stage entry's tint, the RGBA bytes at 0x40 of its track 0xCC, in the draw pass
 * stage_entries_apply_tint runs over the shown entries with a track:
 * - actor_request_anim(-1), then track_apply_tint(track, 0xD4, whether there is no material
 *   attribute at 0xE0);
 * - when the tint's colour is not white (entry_tint_init first when 0x110 is unset), or when it is
 *   white and 0x110 is set, starts a value animation over 10 (anim_value_start) of the colour
 *   node at 0x10C->0x58 to the tint (rgb / 255, alpha / 128) less the g_scene colour at 0x80;
 * - with a material attribute at 0xE0, sets its diffuse to the tint (and the same colour into
 *   the attribute at 0xE4). */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", entry_apply_tint);

/* Passes the entry's track (0xCC) to track_apply_colors. */
extern "C" void entry_apply_colors(StageEntry *actor) {
    track_apply_colors(actor->track);
}

/* Sets (on > 0) or clears (on 0) the bits of `mask` that fall in 0x7FFF0000 in the flags (0xF0) of
 * a stage entry and of the entries chained after it (next, 0x128, then entry_link_next); a
 * negative `on` leaves them. Callers pass 0x10000000 when an entry stops, 0x20000/0x40000 from
 * the script opcodes. */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", entry_set_flags);

/* Splits the actor's model into the scene's 11 attribute-set slots (actor_switch_clip with -1):
 * returns how many children it moved, 0 telling actor_switch_clip it cannot.
 * - Empties both 11-entry tables (unkD4, unkD8), or allocates them (0x2C bytes each) the first time.
 * - For each child of the igGroup at unkBC named "group<N>" (first letter in either case, no
 *   number counting as 1, N below 10), slot D_00441A30[N]: makes an igAttrSet there in unkD4 once,
 *   with the attributes of the list at unkC4 + 0x20; the child goes under it, directly, or with
 *   unkB0 set under an igTransform with that object's matrix (unkB0 + 0x20, slot 0x8C) inside an
 *   igTimeTransform; it is removed from unkBC (func_00214590) and kept in unkD8[slot].
 * The sets later go to the scene's slots with scene_attrset_add_node (index = slot). */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_split_model_groups);

extern "C" {
s32 func_00214590(void *item, void *list);
s32 scene_attrset_remove_node(Scene *scene, s32 index, void *obj);
s32 actor_request_cancel(UnkActor2 *actor);
}

/* Takes back a pending flag-4 request: the object at heldObject off the list at unkC0, else the
 * attribute slot clipSlot, else each of the 11 objects at unkD4; returns the result or the count. */
s32 actor_request_cancel(UnkActor2 *actor) {
    s32 count;
    s32 i;

    if (actor->flags & 4) {
        actor->flags &= ~4;
        if (actor->heldObject != NULL) {
            return func_00214590(actor->heldObject, actor->unkC0);
        }
        if (actor->clipSlot >= 0) {
            return scene_attrset_remove_node(g_scene, actor->clipSlot, actor->unkC0);
        }
        count = -1;
        if (actor->unkD4 != NULL) {
            for (i = 0; i < 11; i++) {
                if (actor->unkD4[i] != NULL && 0 <= scene_attrset_remove_node(g_scene, i, actor->unkD4[i])) {
                    count++;
                }
            }
        }
        return count;
    }
    return -1;
}

#ifdef NON_MATCHING
extern "C" {
int func_00214250(igGroup *group, igNode *child);
void scene_attrset_add_node(Scene *scene, s32 index, void *obj);
s32 actor_request_cancel(UnkActor2 *actor);
void actor_request_anim(UnkActor2 *actor, s32 index);
}

/* NonMatching: two argument loads swap round the clipSlot call; see docs/hard-functions.md */
/* Puts in a flag-4 request for animation `index` (any running one when negative) if it runs:
 * the object at heldObject under the group at unkC0, else attribute slot clipSlot, else each of the 11
 * objects at unkD4; otherwise, or when the clip's byte 0x43 is clear, takes it back. */
void actor_request_anim(UnkActor2 *actor, s32 index) {
    s32 i;

    if (actor->track->color.a != 0) {
        if ((index < 0 && actor->unkFE != 0) || (index >= 0 && (actor->unkFE & (1 << index)))) {
            if (!(actor->flags & 4)) {
                if (actor->heldObject != NULL) {
                    func_00214250((igGroup *)actor->heldObject, (igNode *)actor->unkC0);
                } else if (actor->clipSlot >= 0) {
                    scene_attrset_add_node(g_scene, actor->clipSlot, actor->unkC0);
                } else {
                    for (i = 0; i < 11; i++) {
                        if (actor->unkD4[i] != NULL) {
                            scene_attrset_add_node(g_scene, i, actor->unkD4[i]);
                        }
                    }
                }
                actor->flags |= 4;
            }
        } else {
            actor_request_cancel(actor);
        }
    } else {
        actor_request_cancel(actor);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_request_anim);
#endif

/* Shows or hides a stage entry and the entries chained after it (next, 0x128, then
 * entry_link_next): shown sets all six part bits at 0xFE (0x3F), hidden clears them, first taking
 * back a pending request at 0xB0 (actor_request_cancel) when any part was shown. actor_show
 * passes its `on` here. */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", entry_show);

/* Returns the actor's first word. */
extern "C" s32 func_00339010(UnkActor2 *actor) {
    return actor->unk000;
}

/* Returns the actor's halfword at 0xFE (the six parts' shown bits, see actor_reapply_state). */
extern "C" u16 func_00339020(StageEntry *actor) {
    return actor->unkFE;
}

/* Shows one of the actor's parts (actor_reapply_state calls it for each set bit of 0xFE). */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_show_part);

/* Hides one of the actor's parts (actor_reapply_state calls it for each clear bit of 0xFE). */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_hide_part);

#ifdef NON_MATCHING
extern "C" {
s32 actor_split_model_groups(UnkActor2 *actor);
void entry_show(UnkActor2 *actor, s32 on);
s32 actor_switch_clip(UnkActor2 *actor, s32 value);
}

/* NonMatching: s1/s2 swapped in the release loop; see docs/hard-functions.md */
/* Switches the actor's clip to `value`: -1 asks actor_split_model_groups to load one (1 when it cannot);
 * any other value releases the 11 objects of each set at unkD4 and unkD8 and frees both
 * tables. A running animation is stopped and restarted round the change. */
s32 actor_switch_clip(UnkActor2 *actor, s32 value) {
    igObject **slot;
    s32 i;
    igObject *old;

    if (value != actor->clipSlot) {
    if (value == -1) {
        if (actor->unkD4 == NULL && actor_split_model_groups(actor) == 0) {
            return 1;
        }
    } else if (actor->unkD4 != NULL) {
        for (i = 0; i < 11; i++) {
            slot = &actor->unkD4[i];
            old = *slot;
            if (old != NULL) {
                old->_refCount--;
                if ((old->_refCount & 0x7FFFFF) == 0) {
                    ig_object_release(old);
                }
            }
            *slot = NULL;
            slot = &actor->unkD8[i];
            old = *slot;
            if (old != NULL) {
                old->_refCount--;
                if ((old->_refCount & 0x7FFFFF) == 0) {
                    ig_object_release(old);
                }
            }
            *slot = NULL;
        }
        if (actor->unkD4 != NULL) {
            func_0014F610(actor->unkD4);
        }
        if (actor->unkD8 != NULL) {
            func_0014F610(actor->unkD8);
        }
        actor->unkD4 = NULL;
        actor->unkD8 = NULL;
    }
    if (actor->unkFE != 0) {
        entry_show(actor, 0);
        actor->clipSlot = value;
        entry_show(actor, 1);
    } else {
        actor->clipSlot = value;
    }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_switch_clip);
#endif

extern "C" {
s32 func_00214590(void *item, void *list);
void entry_show(UnkActor2 *actor, s32 on);
s32 actor_switch_clip(UnkActor2 *actor, s32 value);
void shaderbuf_collect(ShaderBuffers *buffers, void *list);
}

/* Sets the actor's clip to `value` (actor_switch_clip) and passes it on down the chain at `next`:
 * the shader buffers are cleared first and refilled after, and an object held at heldObject is
 * taken off its list and released, a running animation stopped and restarted round it. */
s32 actor_set_clip(UnkActor2 *actor, s32 value) {
    bool restart;
    igObject *old;
    void *list;
    ShaderBuffers *buffers;

    if (actor->track != NULL) {
        shaderbuf_free(&actor->track->buffers);
    }
    if (actor->heldObject != NULL) {
        func_00214590(actor->heldObject, actor->unkC0);
        restart = false;
        if (actor->unkFE != 0) {
            entry_show(actor, 0);
            restart = true;
        }
        old = actor->heldObject;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                ig_object_release(old);
            }
        }
        actor->heldObject = NULL;
        actor->clipSlot = 0xB;
        actor_switch_clip(actor, value);
        if (restart) {
            entry_show(actor, 1);
        }
    } else {
        actor_switch_clip(actor, value);
    }
    if (actor->track != NULL) {
        if (actor->scene != NULL) {
            list = actor->scene;
        } else {
            list = actor->unkC0;
        }
        buffers = &actor->track->buffers;
        shaderbuf_collect(buffers, list);
    }
    if (actor->next != NULL) {
        actor_set_clip(actor->next, value);
    }
    return 0;
}

/* Sets the actor's clip to D_00441A30[index] (actor_set_clip), or to -1 for a negative index. */
void actor_set_clip_by_index(UnkActor2 *actor, s32 index) {
    if (index < 0) {
        actor_set_clip(actor, -1);
    } else {
        actor_set_clip(actor, D_00441A30[index]);
    }
}

extern "C" {
s32 func_00214590(void *item, void *list);
void entry_show(UnkActor2 *actor, s32 on);
s32 actor_set_held_object(UnkActor2 *actor, igObject *obj);
}

/* Swaps the object held at heldObject: the old one is taken off the list at unkC0 and released, the
 * new one referenced; a running animation (unkFE) is stopped first and restarted after. */
s32 actor_set_held_object(UnkActor2 *actor, igObject *obj) {
    bool restart = false;
    igObject *old;

    if (actor->heldObject != obj) {
        if (actor->heldObject != NULL) {
            func_00214590(actor->heldObject, actor->unkC0);
            old = actor->heldObject;
            if (old != NULL) {
                old->_refCount--;
                if ((old->_refCount & 0x7FFFFF) == 0) {
                    ig_object_release(old);
                }
            }
            actor->heldObject = NULL;
        }
        if (actor->unkFE != 0) {
            entry_show(actor, 0);
            restart = true;
        }
        if (obj != NULL) {
            obj->_refCount++;
        }
        old = actor->heldObject;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                ig_object_release(old);
            }
        }
        actor->heldObject = obj;
        actor->clipSlot = 0xB;
        if (restart) {
            entry_show(actor, 1);
        }
    }
    return 0;
}

extern "C" {
void entry_set_flags(UnkActor2 *actor, u32 mask, s32 on);
void actor_show_part(UnkActor2 *actor, s32 part);
void actor_hide_part(UnkActor2 *actor, s32 part);
}

#ifdef NON_MATCHING
/* NonMatching: the game copies the else arm's `move a0` into the branch slot and keeps the
 * original (slot filler in copy mode), and loads flagsF0 before saving the actor; see
 * docs/hard-functions.md */
/* Applies the actor's state again: its flags (entry_set_flags), its clip (actor_set_clip) and
 * each of its six parts, shown (actor_show_part) or hidden (actor_hide_part) by unkFE's bits. */
extern "C" void actor_reapply_state(UnkActor2 *actor) {
    s32 i;

    entry_set_flags(actor, actor->flags, -1);
    actor_set_clip(actor, actor->clipSlot);
    for (i = 0; i < 6; i++) {
        if (actor->unkFE & (1 << i)) {
            actor_show_part(actor, i);
        } else {
            actor_hide_part(actor, i);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_reapply_state);
#endif

/* Replaces the entry's own colour bytes 0x106-0x109 (the scale entry_chain_set_color applies) with
 * the four bytes at `color`, keeping the colour they scale: the track's bytes 0x40-0x43 are divided
 * by the old bytes and multiplied by the new ones (RGB over 255, alpha over 128), after their
 * running animations are stopped (anim_stop_in_range); then the same for the next entry of the
 * chain (0x128). script_op_actor_set_own_color calls it. */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", entry_chain_set_own_color);

extern "C" {
s32 ig_object_is_of_type(igObject *object, igMetaObject *meta);
void func_00161B00(igAttrList *list, igObject *object);
igResult func_00161CD0(igAttrList *list, igObject *object, s32 arg);
igObject *attrlist_find_type(igAttrSet *set, igMetaObject *meta);
void group_wrap_children(void *node, void *set);
void group_take_children(void *node, igObject *set);
extern igMetaObject *_Meta__19ssBlendFunctionAttr;
extern s32 D_004419E0[];
extern s32 D_004419E4[];
void actor_set_blend(UnkActor2 *actor, s32 flags);
}

/* The game's checked downcast to its blend function (meta _Meta__19ssBlendFunctionAttr). */
static inline ssBlendFunctionAttr *UnkBlend_cast(igObject *object) {
    if (object != NULL && ig_object_is_of_type(object, _Meta__19ssBlendFunctionAttr)) {
        return (ssBlendFunctionAttr *)object;
    }
    return NULL;
}

/* Sets up the actor's attribute set (made on first use): finds or adds its blend function and
 * its material (white diffuse and ambient), then with a blend mode in flags bits 29-30 sets the
 * blend's source and destination from the mode's pair and links the material, else takes the
 * blend function out of the set again (and the set off the node when that empties it). */
void actor_set_blend(UnkActor2 *actor, s32 flags) {
    if (actor->attrs == NULL) {
        actor->attrs.instantiate(NULL);
        group_wrap_children(actor->unkC4, actor->attrs._ptr);
    }
    igRef<ssBlendFunctionAttr> blend;
    igMetaObject *meta = _Meta__19ssBlendFunctionAttr;
    igObject *found = attrlist_find_type(igDynamicCast<igAttrSet>(actor->attrs), meta);
    if (found == NULL) {
        blend.instantiate(NULL);
        func_00161B00(actor->attrs->_attributes, blend);
    } else {
        blend = UnkBlend_cast(found);
    }
    igRef<igMaterialAttr> material;
    igMetaObject *materialMeta = igMaterialAttr::_Meta;
    found = attrlist_find_type(igDynamicCast<igAttrSet>(actor->attrs), materialMeta);
    if (found == NULL) {
        material.instantiate(NULL);
        igVec4f diffuse(1.0f, 1.0f, 1.0f, 1.0f);
        material->setDiffuse(diffuse);
        igVec4f ambient(1.0f, 1.0f, 1.0f, 1.0f);
        material->setAmbient(ambient);
        func_00161B00(actor->attrs->_attributes, material);
        actor->material = material;
    } else {
        material = igDynamicCast<igMaterialAttr>(found);
    }
    s32 mode = flags & 0x60000000;
    if (mode != 0) {
        s32 index = (mode >> 29) - 1;

        blend->setSrc((IG_GFX_BLENDING_FUNCTION)D_004419E0[index * 2]);
        blend->setDst((IG_GFX_BLENDING_FUNCTION)D_004419E4[index * 2]);
        igMaterialAttr *link;
        ssBlendFunctionAttr *function = blend._ptr;
        if ((link = material._ptr) != NULL) {
            link->_refCount++;
        }
        igMaterialAttr *old = function->_linkMaterial;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                ig_object_release(old);
            }
        }
        function->_linkMaterial = link;
    } else {
        func_00161CD0(actor->attrs->_attributes, blend, 0);
        if (actor->attrs->_attributes->_count == 0) {
            group_take_children(actor->unkC4, actor->attrs._ptr);
        }
        func_00214590(actor->unkC4, actor->attrs._ptr);
    }
}

/* Sets the colour of stage entry `entry` and of every entry after it in its chain (next, 0x128):
 * `color` (four bytes) is scaled by the entry's own colour bytes at 0x106-0x109 (RGB / 255, alpha
 * / 128) and stored in its track's bytes 0x40-0x43 (track at 0xCC), at once when `frames` is 0 or
 * else animated over `frames` (anim_start per byte, count (mode & 0xFF) + 1, flags mode >> 8; old
 * animations of those bytes stopped with anim_stop_in_range unless the flags have 0x1028). With
 * lists at 0x11C the colour also goes to them as four floats (func_00325090). board_set_color,
 * board_entry_set_color and script_op_entry_set_color call it. */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", entry_chain_set_color);

/* Sets the alpha of stage entry `entry` and of every entry after it in its chain (next, 0x128),
 * the alpha twin of entry_chain_set_color: `alpha` is scaled by the entry's own alpha byte 0x109
 * (/ 128) and stored in its track's byte 0x43 (track at 0xCC), at once when `frames` is 0 or
 * else animated over `frames` (anim_start, count (mode & 0xFF) + 1, flags mode >> 8 | 0x8000; old
 * animations of the byte stopped with anim_stop_in_range unless the flags have 0x1028). With
 * lists at 0x11C it also calls func_003250A0 (empty) with alpha / 128. The first two entries
 * are written out; from the third on it goes through track_set_alpha and calls itself on the
 * next (entry_link_next). Fades of actors, boards and markers call it. */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", entry_chain_set_alpha);

/* entry_chain_set_color without the alpha: sets the red, green and blue of stage entry `entry`
 * and of every entry after it in its chain (next, 0x128), each scaled by the entry's bytes
 * 0x106-0x108 (/ 255), into its track's bytes 0x40-0x42, at once when `frames` is 0 or else
 * animated (anim_start per byte, count (mode & 0xFF) + 1, flags mode >> 8; the old animations of
 * 0x40-0x43 stopped unless the flags have 0x1028). The lists at 0x11C get the three as floats
 * with the alpha they already hold (func_00325090). The track's alpha byte is left alone. */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", entry_chain_set_rgb);

/* Returns the owner of the actor's clip record in g_stage. */
s32 actor_clip_owner(StageEntry *actor) {
    Clip *clip = &g_stage->clips[actor->clip];

    return clip->owner;
}

#ifdef NON_MATCHING
/* The object a clip holds at 0x18 (func_00332D20); virtual 0x64 maps an id to an index. */
class UnkClipObj337 : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual s32 indexOf(s32 id);
};

extern "C" {
igRef<UnkClipObj337> func_00332D20(Clip *clip);
}

/* Makes the actor's remap table: for each of the `count` ids, the index the actor's clip object
 * gives for it (0xFFFF: none). Returns how many ids were found. */
extern "C" s32 actor_build_remap(StageEntry *actor, s32 *ids, s32 count) {
    s32 found;
    s32 i;

    if (actor->remap != NULL) {
        func_0014F610(actor->remap);
    }
    actor->remap = (u16 *)operator_new(count * 2);
    found = 0;
    for (i = 0; i < count; i++) {
        actor->remap[i] = func_00332D20(&g_stage->clips[actor->clip])->indexOf(ids[i]);
        if (actor->remap[i] != 0xFFFF) {
            found++;
        }
    }
    actor->remapCount = count;
    return found;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_build_remap);
#endif

/* Maps an index through the actor's remap table, or returns it unchanged when there is none. */
s32 actor_remap_index(StageEntry *actor, s32 value) {
    if (actor->remap != NULL) {
        return actor->remap[value];
    }
    return value;
}

/* What gives an actor scene's matrices when it keeps none itself (view). */
class UnkMatrixSource337 : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual igMatrix44f *vfunc64();
};

extern "C" {
void func_001D9B90(igMatrix44f *out, igMatrix44f *a, igMatrix44f *b);
}

/* Matrix `index` of the actor's scene (mapped through the actor's remap table) times the
 * scene's two matrices at 0x7C and 0xBC, into `out`; 0 when done, 1 when the actor has no
 * remap table or the result's translation w is the 0xFFC00000 NaN. */
extern "C" s32 actor_node_matrix(UnkActor2 *actor, igMatrix44f *out, s32 index) {
    igMatrix44f m;
    UnkActorScene *scene;
    igMatrix44f *matrices;

    if (actor->remap != NULL) {
        index = actor->remap != NULL ? actor->remap[index] : index;
        scene = actor->scene;
        if (scene->useMatrices) {
            matrices = scene->matrices;
        } else {
            matrices = scene->source->vfunc64();
        }
        func_001D9B90(&m, &matrices[index], &scene->m7C);
        func_001D9B90(&m, &m, &scene->mBC);
        igVec4f t(*(igVec4f *)m.m[3]);
        if (*(s32 *)&t.w == 0xFFC00000) {
            return 1;
        }
        *out = m;
        return 0;
    }
    return 1;
}

#ifdef NON_MATCHING
extern "C" {
extern CamNodes *g_camera_nodes;
CamNode *camera_nodes_get(CamNodes *slots, s32 index);
igMatrix44f *camera_node_get_projection(CamNode *cam);
void func_001DD3F0(igVec4f *out, igVec4f *in, igMatrix44f *m);
}

/* NonMatching: 1.0f and 2.0f in each other's FPR; see docs/hard-functions.md */
/* Projects the point `pos` + `offset` through camera node `index` (0 when negative) onto the
 * 640x448 screen: out[0] and out[1] are its x and y. */
extern "C" void camera_node_project(igVec4f *pos, f32 *out, s32 index, igVec4f *offset) {
    igVec4f v;
    CamNode *cam;

    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z;
    v.w = pos->w;
    if (index < 0) {
        index = 0;
    }
    cam = camera_nodes_get(g_camera_nodes, index);
    v.x += offset->x;
    v.y += offset->y;
    v.z += offset->z;
    v.w += offset->w;
    v.w = 1.0f;
    func_001DD3F0(&v, &v, &cam->matrix);
    func_001DD3F0(&v, &v, camera_node_get_projection(cam));
    out[0] = 640.0f * (1.0f + v.x / v.z) / 2.0f;
    out[1] = 448.0f * (1.0f - v.y / v.z) / 2.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", camera_node_project);
#endif

extern "C" {
void refarray_copy(RefArray *array, RefArray *from);
s32 refarray_set(RefArray *array, s32 index, igRef<igObject> value);
}

/* Sets reference `index` of the actor's array, filling the array from its clip's first when it
 * is empty. */
extern "C" s32 actor_set_ref(StageEntry *actor, s32 index, igRef<igObject> value) {
    if (actor->track->count == 0) {
        Clip *clip = &g_stage->clips[actor->clip];
        refarray_copy(actor->track, clip->refs);
    }
    return refarray_set(actor->track, index, value);
}

extern "C" {
Image2D *image2d_init(void *obj);
StageEntry *entry_link_next(void *link);
s32 entry_link_flags(void *link);
void entry_chain_pause(StageEntry *entry);
}

/* Copies the current reference of entry `index`'s track into the actor's reference 0, sets the
 * actor's track to that track's time (setFrameRange), runs entry_chain_pause on the linked entry when its
 * link has flag 2, and pauses the actor's track. */
extern "C" void actor_show_entry(StageEntry *actor, s32 index) {
    StageEntry *src = g_stage->entries[index];

    actor_set_ref(actor, 0, src->track->data[src->track->unk28]);
    actor->track->setFrameRange(0, src->track->getTime(), 0.0f);
    if (entry_link_next(actor->unk120) && (entry_link_flags(entry_link_next(actor->unk120)->unk120) & 2)) {
        entry_chain_pause(entry_link_next(actor->unk120));
    }
    actor->track->pause();
}

extern "C" {
int func_00214250(igGroup *group, igNode *child);
void func_002001D0(void *list, igObject *object);
}

/* Makes a bone select for matrix `index` (mapped through the entry's table when it has one)
 * holding `node`, adds it to the entry's object list and returns it; NULL for a negative
 * index. */
extern "C" igRef<igObject> actor_bone_select_add(StageEntry *entry, s32 index, igNode *node, u8 id) {
    s32 matrix = entry->remap != NULL ? entry->remap[index] : index;

    if (matrix >= 0) {
        igRef<igModelViewMatrixBoneSelect> select(igModelViewMatrixBoneSelect::instantiateFromPool(NULL),
                                                  igTakeReference());

        select->_matrixIndex = matrix;
        func_00214250(select, node);
        func_002001D0(entry->model->_appearance, select);
        return (igModelViewMatrixBoneSelect *)select;
    }
    return NULL;
}

extern "C" {
s32 actor_part_detach(UnkActor2 *actor, UnkActorPart *part);
}

/* Detaches a part: counts down the wait of each clip it keys (flag 0x800 once it reaches 0),
 * then removes it from the scene's group. */
extern "C" s32 actor_part_detach(UnkActor2 *actor, UnkActorPart *part) {
    s32 i;
    s32 offset;
    u32 index;

    if (part != NULL) {
        for (i = 0, offset = 0; i < part->getKeyCount(); offset += 4, i++) {
            index = func_002AC750(g_stage, *(s32 *)(part->keys->getData() + offset));
            if (index < 320) {
                Clip *clip = &g_stage->clips[index];

                if (clip->wait != 0) {
                    clip->wait--;
                }
                if (clip->wait == 0) {
                    clip->flags |= 0x800;
                }
            }
        }
        func_002001E0(actor->scene->group, part);
    }
    return 0;
}

/* Removes light 1 from the actor's light set (lightset_remove_light) and deletes the set once
 * both its lights are gone; returns 0. */
s32 func_0033AFB0(StageEntry *actor) {
    if (actor->lights != NULL) {
        lightset_remove_light(actor->lights, 1);
        if (((u32)actor->lights->lights[0] | (u32)actor->lights->lights[1]) == 0) {
            lightset_delete(actor->lights, 1);
            actor->lights = NULL;
        }
    }
    return 0;
}

/* actor_fade_color's diffuse twin (script_op_actor_fade_diffuse's work): starts light 1 of the actor's light
 * set (made on first use as there) towards the colour `rgba` (red, green and blue over 255, alpha
 * over 128) over `time` in colour 0 (anim_value_start kind 0xB); returns 0.
 * - A new light 1 points along -z and takes the colour as both its colours (actor_fade_color makes
 *   it black).
 * - With no time the colour goes to the light attribute at once through slot 0x78 (setDiffuse). */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_fade_diffuse);

extern "C" {
EntryLightSet *lightset_init(void *mem, void *arg1, igObject **objects);
s32 lightset_set_light(EntryLightSet *set, s32 index, igVec4f *a, igVec4f *b, igVec4f *c);
s32 anim_value_start(void *value, void *target, s32 frames, s32 kind, s32 mode);
s32 actor_fade_to(UnkActor2 *actor, void *target, s32 time, s32 mode);
}

#ifdef NON_MATCHING
/* NonMatching: the red conversion takes f1 where the game converts in f0; see docs/hard-functions.md */
/* actor_fade_to's colour twin: starts the actor's light set (made on first use) towards the
 * colour `rgba` (red, green and blue over 255, alpha over 128) over `time`. */
extern "C" s32 actor_fade_color(UnkActor2 *actor, u8 *rgba, s32 time, s32 mode) {
    EntryLight *light;
    void *mem;
    igVec4f color;

    if (actor->lights == NULL) {
        if (actor->clipSlot < 0) {
            mem = operator_new(0x60);
            if (mem != NULL) {
                mem = lightset_init(mem, actor->unkC4, actor->unkD4);
            }
            actor->lights = (EntryLightSet *)mem;
        } else {
            mem = operator_new(0x60);
            if (mem != NULL) {
                mem = lightset_init(mem, actor->unkC4, NULL);
            }
            actor->lights = (EntryLightSet *)mem;
        }
    }
    if (actor->lights->lights[1] == NULL) {
        igVec4f a;
        igVec4f c;
        igVec4f b;

        a.x = 0.0f;
        a.y = 0.0f;
        a.z = -1.0f;
        a.w = 1.0f;
        EntryLightSet *set = actor->lights;
        b.x = 0.0f;
        c.x = 0.0f;
        b.y = 0.0f;
        c.y = 0.0f;
        b.z = 0.0f;
        c.z = 0.0f;
        b.w = 1.0f;
        c.w = 1.0f;
        lightset_set_light(set, 1, &a, &b, &c);
    }
    color.x = (u32)rgba[0] / 255.0f;
    color.y = (u32)rgba[1] / 255.0f;
    color.z = (u32)rgba[2] / 255.0f;
    color.w = (u32)rgba[3] / 128.0f;
    light = actor->lights->lights[1];
    anim_value_start(&light->color1, &color, time, 10, mode);
    if (time == 0) {
        light->ref30->setAmbient(light->color1);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_fade_color);
#endif

/* Starts light 1 of the actor's light set (made on first use, from unkC4 and, with no clip set, the
 * objects at unkD4) towards `target` over `time`; with no time the target is applied at once. */
s32 actor_fade_to(UnkActor2 *actor, void *target, s32 time, s32 mode) {
    EntryLight *light;
    void *mem;

    if (actor->lights == NULL) {
        if (actor->clipSlot < 0) {
            mem = operator_new(0x60);
            if (mem != NULL) {
                mem = lightset_init(mem, actor->unkC4, actor->unkD4);
            }
            actor->lights = (EntryLightSet *)mem;
        } else {
            mem = operator_new(0x60);
            if (mem != NULL) {
                mem = lightset_init(mem, actor->unkC4, NULL);
            }
            actor->lights = (EntryLightSet *)mem;
        }
    }
    if (actor->lights->lights[1] == NULL) {
        igVec4f a;
        igVec4f c;
        igVec4f b;

        a.x = 0.0f;
        a.y = 0.0f;
        a.z = -1.0f;
        a.w = 1.0f;
        EntryLightSet *set = actor->lights;
        b.x = 0.0f;
        c.x = 0.0f;
        b.y = 0.0f;
        c.y = 0.0f;
        b.z = 0.0f;
        c.z = 0.0f;
        b.w = 1.0f;
        c.w = 1.0f;
        lightset_set_light(set, 1, &a, &b, &c);
    }
    light = actor->lights->lights[1];
    anim_value_start(&light->color1, target, time, 10, mode);
    if (time == 0) {
        light->ref30->setAmbient(light->color1);
    }
    return 0;
}

#ifdef NON_MATCHING
/* NonMatching: colouring only, the game has `has` in v1 and the count in v0; see docs/hard-functions.md */
extern "C" {
void *int_list_pair_delete(IntListPair *lists, s32 flags);
}

/* Makes the actor's lists from its scene (or unkC0 without one); if they hold anything the
 * actor gets flag 0x40000000 (actor_set_blend), else they are freed again. */
extern "C" void actor_make_lists(UnkActor2 *actor) {
    void *mem = operator_new(0x20);
    IntListPair *lists = (IntListPair *)mem;

    if (mem != NULL) {
        lists = (IntListPair *)int_list_pair_init(mem, actor->scene ? (void *)actor->scene : actor->unkC0);
    }
    actor->lists = lists;
    bool has = actor->lists->first.count ? 1 : 0;
    if (has) {
        actor_set_blend(actor, 0x40000000);
    } else {
        int_list_pair_delete(actor->lists, 1);
        actor->lists = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_make_lists);
#endif


typedef struct UnkLightSet337 {
    /* 0x000 */ Light *lights[64];
} UnkLightSet337;

extern "C" {
extern UnkLightSet337 *g_light_set;
extern s64 D_00493380;
igGroup *ig_transform_instantiate_from_pool(igMemoryPool *pool);
s32 stage_lights_find_free(UnkLightSet337 *set);
s32 stage_lights_set_shared(UnkLightSet337 *set, s32 index, igLightAttr *light, igLightStateAttr *state);
s32 stage_lights_remove(UnkLightSet337 *set, s32 index);
}

/* Misses on the loop entry (docs/hard-functions.md). */
#ifdef NON_MATCHING

/* Scene walk callback: for an igLightStateSet, adds each of its light enables to the game's light
 * set and tags the new light with `arg`. */
igObject *actor_scene_add_light_enables(igObject *node, u16 arg) {
    if (node->hasMeta(igLightStateSet::_Meta)) {
        igLightStateSet *set = (igLightStateSet *)node;
        s32 i;
        for (i = 0; i < set->_lightEnables->_count; i++) {
            igLightStateAttr *enable = ((igLightStateAttr **)set->_lightEnables->_data)[i];
            s32 index = stage_lights_find_free(g_light_set);
            stage_lights_set_shared(g_light_set, index, enable->_light, enable);
            g_light_set->lights[index]->tag = arg;
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_scene_add_light_enables);
#endif

#ifdef NON_MATCHING
/* Scene walk callback: for an igLightSet whose first child is a transform, hangs that transform
 * under a new group and time transform (igTimeTransform, started at the clock D_00493380) on
 * every game light (g_light_set) of the set. */
igObject *actor_scene_hang_light_transforms(igObject *node, u16 arg) {
    if (node->hasMeta(igLightSet::_Meta)) {
        igLightSet *set = (igLightSet *)node;
        s32 i;

        i = 0;
        if (0 < set->_lights->_count) do {
            igLightAttr *attr = set->_lights->get(i);
            s32 j;

            for (j = 0; j < 64; j++) {
                Light *light = g_light_set->lights[j];

                if (light != NULL && light->attr == attr) {
                    igNode *child = set->getParent(0);

                    if (child->hasMeta(igTransform::_Meta)) {
                        child->getParent(0);
                        light->transform._ptr = child;
                        light->group._ptr = ig_transform_instantiate_from_pool(NULL);
                        light->time._ptr = igTimeTransform::instantiateFromPool(NULL);
                        ((igTransform *)light->transform._ptr)->vfunc74();
                        ((igTransform *)light->transform._ptr)->updateMatrix(D_00493380);
                        func_00214250((igGroup *)light->group._ptr, (igNode *)light->transform._ptr);
                        func_00214250((igGroup *)light->time._ptr, (igNode *)light->group._ptr);
                    }
                }
            }
        } while (++i < set->_lights->_count);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", actor_scene_hang_light_transforms);
#endif

/* Misses on the order of the argument loads (docs/hard-functions.md). */
#ifdef NON_MATCHING
void func_0033BB80(UnkActor2 *actor) {
    if (!flag_test(0x443)) {
        node_visit_tree_exact_children(actor->unkC0, _Meta__15igLightStateSet, actor_scene_add_light_enables, actor->slot);
        node_visit_tree_exact_children(actor->unkC0, _Meta__10igLightSet, actor_scene_hang_light_transforms, actor->slot);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033BB80);
#endif

/* Removes from the game's light set every light of kind bit 2 tagged with the actor's lightTag. */
extern "C" void actor_remove_lights(UnkActor2 *actor) {
    s32 i;

    if (!flag_test(0x443)) {
        for (i = 0; i < 64; i++) {
            Light *light = g_light_set->lights[i];
            if (light != NULL && (light->flags & 4) && light->tag == actor->slot) {
                stage_lights_remove(g_light_set, i);
            }
        }
    }
}

/* Fills a reference to stage entry `index`: the entry, its index and its clip. Returns the
 * reference. */
UnkEntryRef *entryref_init(UnkEntryRef *ref, s32 index) {
    StageEntry *entry = g_stage->entries[index];

    ref->entry = entry;
    ref->index = index;
    ref->record = entry->clip;
    ref->unk14 = 0;
    return ref;
}

/* A deleting destructor with nothing to destroy: frees the object when `flags` > 0. Returns it. */
extern "C" void *func_0033BCC0(void *obj, s32 flags) {
    if (obj) {
        if ((s16)flags > 0) {
            func_0014F780(obj);
        }
    }
    return obj;
}

/* Marks a request active and hands it to the stage renderer (slot 0x60). */
void func_0033BD10(UnkRequest *request) {
    request->active = 1;
    request->self = request;
    g_stage->renderer->vfunc60(&request->active, 1);
}

/* A request that owns a stage entry (flag 0x800). */
typedef struct UnkOwnerReq {
    /* 0x00 */ StageEntry *obj;
    /* 0x04 */ char pad04[0x10];
    /* 0x14 */ u32 flags;
} UnkOwnerReq;

extern "C" {
Fader *fader_delete(void *p, s32 flags);
IntList *__dt__7IntListFv(void *p, s32 flags);
StageEntry *stage_entry_delete(void *p, s32 flags);
s32 request_destroy_owned(UnkOwnerReq *req);
}

/* Destroys the owned object when flag 0x800 is set: its two parts, its references and its base
 * (stage_entry_delete), then frees it and clears flags 0x400 and 0x800. */
s32 request_destroy_owned(UnkOwnerReq *req) {
    StageEntry *obj = req->obj;

    if (req->flags & 0x800) {
        if (obj->fader != NULL) {
            fader_delete(obj->fader, 1);
        }
        if (obj->linkedSlots != NULL) {
            __dt__7IntListFv(obj->linkedSlots, 1);
        }
        if (obj != NULL) {
            obj->object.~igRef();
            obj->node.~igRef();
            stage_entry_delete(obj, 0);
            func_0014F780(obj);
        }
        req->flags &= ~0xC00;
        return 1;
    }
    return 0;
}

/* A job the loader thread runs for the stage (stage_loader_job_run; view). */
typedef struct UnkStageJob {
    /* 0x00 */ u8 type;
    /* 0x01 */ char pad01[3];
    /* 0x04 */ void *data;
} UnkStageJob;

/* Job 1's data: an entry slot to drop (view). */
typedef struct UnkSlotJob {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 slot;
    /* 0x08 */ char pad08[0xC];
    /* 0x14 */ u32 flags;
} UnkSlotJob;

/* Jobs 2 and 4's data: a file opened by name, and two references (view). */
typedef struct UnkFileJob {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ igObject *ref4;
    /* 0x08 */ igObject *ref8;
    /* 0x0C */ char pad0C[0x14];
    /* 0x20 */ u32 flags;
    /* 0x24 */ char pad24[8];
    /* 0x2C */ void *file;
    /* 0x30 */ char pad30[8];
    /* 0x38 */ char name[1];
} UnkFileJob;

extern "C" {
extern void *D_00470910;
extern void *g_effect_list;
void *func_001689F0(void *core, const char *name);
void effect_list_remove_id(void *p, s32 slot);
void clip_read_infos(s32 *out, void *data);
void scene_teardown(s32 value);
void scene_build(StageEntry *entry);
void func_0033C050(void);
void stage_loader_job_run(igResult *status, UnkStageJob *job);
}

/* The stage's loader-thread job callback (game_objects_create installs it): runs one job with the
 * stage marked busy (unk7618), then sets *status to D_0042B270 (D_0042B278 with no job). */
void stage_loader_job_run(igResult *status, UnkStageJob *job) {
    if (job == NULL) {
        func_0033C050();
        status->_code = D_0042B278._code;
        return;
    }
    g_stage->unk7618 = 1;
    switch (job->type) {
    case 0: {
        StageEntry *entry = (StageEntry *)job->data;

        scene_build(entry);
        entry->flags |= 2;
        entry->flags |= 0x10;
        break;
    }
    case 1: {
        UnkSlotJob *slot = (UnkSlotJob *)job->data;
        s32 id = slot->unk00;

        g_stage->entries[slot->slot] = NULL;
        scene_teardown(id);
        if (g_effect_list != NULL) {
            effect_list_remove_id(g_effect_list, slot->slot);
        }
        slot->flags |= 0x800;
        break;
    }
    case 2: {
        UnkFileJob *file = (UnkFileJob *)job->data;

        file->file = func_001689F0(D_00470910, file->name);
        file->flags |= 8;
        break;
    }
    case 3: {
        s32 result;

        clip_read_infos(&result, job->data);
        break;
    }
    case 4: {
        UnkFileJob *file = (UnkFileJob *)job->data;
        igObject *old;

        old = file->ref8;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                ig_object_release(old);
            }
        }
        file->ref8 = NULL;
        old = file->ref4;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                ig_object_release(old);
            }
        }
        file->ref4 = NULL;
        file->flags |= 0x40;
        break;
    }
    }
    g_stage->unk7618 = 0;
    func_0033C050();
    status->_code = D_0042B270._code;
}

/* Calls slot 0xDC of the calling thread's igThread. */
extern "C" void func_0033C050(void) {
    D_00470B30->getCurrentThread()->vfuncDC();
}

#ifdef NON_MATCHING
extern "C" {
extern void *_Meta__14igSimpleShader;
void *func_0014F490(u32 size, s32 arg1);
s32 node_visit_tree(void *list, void *meta, void *callback, void *arg);
void *scene_node_count(void *node, s32 *count);
igObject *scene_shader_collect(igObject *object, ShaderBuffers *buffers);
}

/* NonMatching: two argument moves swap at the first call; see docs/hard-functions.md */
/* Fills the shader buffers from the igSimpleShaders under `list`: counts them
 * (scene_node_count), then allocates the two tables and collects them (scene_shader_collect). */
void shaderbuf_collect(ShaderBuffers *buffers, void *list) {
    buffers->unkC = 0;
    buffers->count = 0;
    buffers->data0 = NULL;
    buffers->data4 = NULL;
    node_visit_tree(list, _Meta__14igSimpleShader, (void *)scene_node_count, &buffers->count);
    if (buffers->count > 0) {
        buffers->data0 = func_0014F490(buffers->count * 4, 1);
        buffers->data4 = func_0014F490(buffers->count * 4, 1);
        node_visit_tree(list, _Meta__14igSimpleShader, (void *)scene_shader_collect, buffers);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", shaderbuf_collect);
#endif

/* Frees both shader tables and zeroes the counts. */
void shaderbuf_free(ShaderBuffers *buffers) {
    if (buffers->count > 0) {
        if (buffers->data4 != NULL) {
            func_0014F610(buffers->data4);
        }
        if (buffers->data0 != NULL) {
            func_0014F610(buffers->data0);
        }
        buffers->unkC = 0;
        buffers->count = 0;
        buffers->data0 = NULL;
        buffers->data4 = NULL;
    }
}

typedef struct UnkShaderList337 {
    /* 0x00 */ s32 *transparent;
    /* 0x04 */ igObject **objects;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 used;
} UnkShaderList337;

extern "C" {
extern char D_00459180[];
igMetaField *func_0015DB50(igMetaObject *meta, const char *name);
void shaderbuf_add(UnkShaderList337 *buffers, igObject *obj);
}

/* Adds `obj` to the shader buffers at slot unkC, with its _isTransparent byte beside it. */
void shaderbuf_add(UnkShaderList337 *buffers, igObject *obj) {
    igMetaField *field = func_0015DB50(obj->getMeta(), D_00459180);

    buffers->objects[buffers->used] = obj;
    buffers->transparent[buffers->used] = *(u8 *)((u32)obj + field->_offset);
}

#ifdef NON_MATCHING
/* NonMatching: the loop offset's start and one addu order, as shaderbuf_restore_transparent; see docs/hard-functions.md */
/* Sets each collected shader's _isTransparent byte to whether `transparent` is set. */
extern "C" void shaderbuf_set_transparent(UnkShaderList337 *buffers, s32 transparent) {
    s32 i;

    for (i = 0; i < buffers->count; i++) {
        igMetaField *field = func_0015DB50(buffers->objects[i]->getMeta(), D_00459180);

        *(u8 *)((u32)buffers->objects[i] + field->_offset) = transparent != 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", shaderbuf_set_transparent);
#endif

#ifdef NON_MATCHING
/* NonMatching: the loop offset's start and one addu order; see docs/hard-functions.md */
/* Puts back each collected shader's _isTransparent byte from the saved table. */
extern "C" void shaderbuf_restore_transparent(UnkShaderList337 *buffers) {
    s32 i;

    for (i = 0; i < buffers->count; i++) {
        igMetaField *field = func_0015DB50(buffers->objects[i]->getMeta(), D_00459180);

        *(u8 *)((u32)buffers->objects[i] + field->_offset) = buffers->transparent[i] != 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", shaderbuf_restore_transparent);
#endif

/* An empty slot of the base track's vtable (0x1C). */
extern "C" void func_0033C370(void) {
}

/* Deletes the singleton at g_image2d_bank. */
extern "C" void image2d_bank_delete(void) {
    if (g_image2d_bank != NULL) {
        delete g_image2d_bank;
    }
    g_image2d_bank = NULL;
}

/* Creates the singleton at g_image2d_bank (`new`, written out with its calls) if there is none. */
void image2d_bank_create(void) {
    Image2DBank *p;

    if (g_image2d_bank == NULL) {
        p = (Image2DBank *)operator_new(sizeof(Image2DBank));
        if (p != NULL) {
            p = image2d_bank_init(p);
        }
        g_image2d_bank = p;
    }
}

/* Constructs the bank singleton: its base (func_0033FF40), the 24 slots (image2d_slot_init) and a
 * pointer to each (image2d_bank_base_init sets up its bitset). */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", image2d_bank_init);

/* The compiler-made constructor of a bank slot: image2d_init. Returns the slot. */
void *image2d_slot_init(void *obj) {
    image2d_init(obj);
    return obj;
}

#ifdef NON_MATCHING
typedef struct UnkRectI337 {
    /* 0x00 */ s32 bottom;
    /* 0x04 */ s32 top;
    /* 0x08 */ s32 right;
    /* 0x0C */ s32 left;
} UnkRectI337;

/* NonMatching: known difference 22 (mult1); see docs/hard-functions.md */
/* 1 when every byte of `rect` in the image at `pixels` (`bits` bits a pixel, `pitch` bytes a
 * row) is zero, or the rectangle is empty; 0 at the first set byte. */
extern "C" s32 image_rect_is_empty(u8 *pixels, s32 bits, s32 pitch, UnkRectI337 *rect) {
    s32 x0 = (rect->left * bits) >> 3;
    s32 x1 = (rect->right * bits) >> 3;
    s32 skip = pitch - (x1 - x0);
    s32 x;
    s32 y;
    u8 *p;

    if (rect->right - rect->left <= 0) {
        return 1;
    }
    if (rect->bottom - rect->top <= 0) {
        return 1;
    }
    p = pixels + pitch * rect->top + x0;
    for (y = rect->top; y <= rect->bottom; y++) {
        for (x = x0; x < x1; x++) {
            if (*p != 0) {
                return 0;
            }
            p++;
        }
        p += skip;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", image_rect_is_empty);
#endif

/* Cuts a w x h image into rectangles for image2d_load, skipping empty parts: returns an array of
 * 16-byte float rectangles (from mem_alloc_zeroed on g_pool_set) and their number in *count.
 * - The image is seen as a grid of 64-pixel blocks over the square next_power_of_two(max(w, h));
 *   a block counts when image_rect_is_empty finds pixels in it (clipped to w and h).
 * - From each block still marked, the run of marked blocks to the right and the rows below it
 *   give a rectangle, its sides cut to powers of two (prev_power_of_two), at most 512 and at most
 *   twice as long as wide; its blocks are unmarked. Each rectangle is stored as row end, row start,
 *   column end, column start in pixels. */
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", image_cut_rects);

extern "C" {
void texture_clear(Texture *tex);
}

Texture::Texture() {
    flags = 0;
    texture_clear(this);
}

/* Counts the texture down (texture_release); the three references are then released. */
Texture::~Texture() {
    texture_release(this);
}

/* Clears a binding unless bit 0 of its flags keeps it, releasing its three references. */
extern "C" void texture_clear(Texture *binding) {
    if (!(binding->flags & 1)) {
        binding->refs = 0;
        binding->clutCount = 0;
        binding->width = 0;
        binding->height = 0;
        binding->depth = 0;
        binding->image = NULL;
        binding->texture = -1;
        binding->clut = NULL;
        binding->cluts = NULL;
        binding->clutHandle = -1;
        binding->clutHandles = NULL;
    }
}

extern "C" {
void *pool_set_get(void *set, s32 index);
}

/* Makes the texture's igImage from a rectangle of the source image. */
extern "C" void texture_cut_image(Texture *slot, igImage *source, UnkRectF *rect) {
    void *pool;
    igVisualContext *context;
    unsigned int width;
    unsigned int height;
    IG_GFX_TEXTURE_FORMAT format;
    igImage *image;
    s32 texture;

    if (slot->flags & 1) {
        return;
    }
    slot->flags |= 1;
    slot->width = rect->unk8 - rect->unkC;
    slot->height = rect->unk0 - rect->unk4;
    switch (source->_pfmt) {
    case 0x10001:
        slot->depth = 4;
        break;
    case 0x10000:
        slot->depth = 8;
        break;
    case 8:
        slot->depth = 0x10;
        break;
    case 10:
        slot->depth = 0x10;
        break;
    case 5:
        slot->depth = 0x18;
        break;
    case 7:
        slot->depth = 0x20;
        break;
    default:
        slot->depth = 0;
        break;
    }
    pool = pool_set_get(g_pool_set, -2);
    slot->image.instantiate((igMemoryPool *)pool);
    slot->image->setFormat(source->_pfmt);
    slot->image->vfunc58(source, (s32)rect->unkC, (s32)rect->unk4, slot->width, slot->height);
    width = slot->image->_px;
    height = slot->image->_py;
    format = slot->image->_pfmt;
    slot->texture = g_scene->context->createTexture(width, height, format, 0, 0);
    image = slot->image;
    texture = slot->texture;
    g_scene->context->loadTexture(texture, image);
    context = g_scene->context;
    context->setTextureMinFilter(slot->texture, 0);
    context->setTextureMagFilter(slot->texture, 0);
    context->setTextureWrap(slot->texture, 0, 0);
}

extern "C" {
void texture_free_clut_handles(void);
}

/* Counts down a kept binding; at 0 frees its texture and image, drops the keep bit and clears it
 * (texture_clear). 0 while it is still counting, else 1. */
extern "C" s32 texture_release(Texture *binding) {
    if (!(binding->flags & 1)) {
        return 1;
    }
    binding->refs--;
    if (binding->refs > 0) {
        return 0;
    }
    texture_free_clut_handles();
    texture_drop_cluts(binding);
    if (binding->texture >= 0) {
        g_scene->context->freeTexture(binding->texture);
    }
    if (binding->image != NULL) {
        binding->image = NULL;
    }
    binding->flags &= ~1;
    texture_clear(binding);
    return 1;
}

#ifdef NON_MATCHING
extern "C" {
igObject *func_001B3BE0(igPsx2VisualContext *context, s32 size, s32 arg2);
void func_001B3E20(igPsx2VisualContext *context, s32 handle, igClut *clut);
}

/* Sets the CLUT set up from `cluts` when flag bit 0 is set and bits 1-2 are clear: marks it
 * (bit 1), holds the list and takes its first CLUT as current, then makes a context handle for
 * each CLUT (16 or 256 entries by the bit depth) and loads the CLUT into it. */
extern "C" void texture_set_cluts(Texture *set, igRef<igObjectList> cluts, u16 count) {
    u32 flags = set->flags;

    if ((flags & 1) && !(flags & 6)) {
        igObject *object;
        igClut *cast;
        igPsx2VisualContext *psx2;
        igVisualContext *current;
        s32 i;

        set->flags = flags | 2;
        set->clutCount = count;
        set->cluts = cluts;
        object = ((igObject **)set->cluts->_data)[0];
        if (object != NULL && ig_object_is_of_type(object, igClut::_Meta)) {
            cast = (igClut *)object;
        } else {
            cast = NULL;
        }
        set->clut = cast;
        set->clutHandles = (s32 *)func_0014F490(set->clutCount * 4, 1);
        current = g_scene->context;
        if (current != NULL && ig_object_is_of_type(current, igPsx2VisualContext::_Meta)) {
            psx2 = (igPsx2VisualContext *)current;
        } else {
            psx2 = NULL;
        }
        igRef<igPsx2VisualContext> context = psx2;
        for (i = 0; i < set->clutCount; i++) {
            igObject *clut;

            if (set->depth == 4) {
                set->clutHandles[i] = (s32)func_001B3BE0(context, 0x10, 0);
            } else {
                set->clutHandles[i] = (s32)func_001B3BE0(context, 0x100, 1);
            }
            clut = ((igObject **)set->cluts->_data)[i];
            if (clut == NULL || !ig_object_is_of_type(clut, igClut::_Meta)) {
                clut = NULL;
            }
            func_001B3E20(context, set->clutHandles[i], (igClut *)clut);
        }
        set->clutHandle = set->clutHandles[0];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", texture_set_cluts);
#endif
