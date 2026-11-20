#include "common.h"
#include <string.h>
#include "game/anim.h"
#include "game/track.h"
#include "alchemy/igObject.h"
#include "alchemy/igResource.h"
#include "alchemy/igNode.h"
#include "alchemy/igVolume.h"
#include "alchemy/igAABox.h"
#include "alchemy/igGeometry.h"
#include "alchemy/igGeometryList.h"
#include "alchemy/igTraversal.h"
#include "alchemy/igSimpleShader.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igAttrList.h"
#include "alchemy/igDepthStateAttr.h"
#include "alchemy/igSceneInfo.h"
#include "alchemy/igTextureList.h"
#include "alchemy/igTextureAttr.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igArenaMemoryPool.h"
#include "alchemy/igGeometryAttr.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igImage.h"
#include "alchemy/igClut.h"
#include "game/layer2d.h"
#include "game/battle.h"

/* The 2D layer and the engine glue around it (docs/game-engine.md 3.16): scene helpers that
 * walk Alchemy node trees (geometry lists, render lists, depth attributes, bounds, shaders),
 * the game flags read and written as numbers, the memory pool set g_pool_set, the image
 * loaders ("q_" and BMP), and the 2D layer g_layer2d with its models (an image file's
 * textures and sprite records) and units (a sprite of a model placed, coloured and
 * animated on screen). */

/* The game's renderer (g_scene); only its visual context is known. */
typedef struct UnkRenderer {
    /* 0x00 */ char pad00[0x94];
    /* 0x94 */ igVisualContext *context;
} UnkRenderer;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A counted slot of PoolSet: constructed by pool_slot_init, destroyed by pool_slot_delete. */
typedef struct UnkSlot4 {
    /* 0x00 */ igObject *value;
} UnkSlot4;

/* The pool manager func_001595F0 returns (class unknown). */
class UnkPoolManager : public igObject {
public:
    virtual igMemoryPool *getPool(s32 index); /* 0x54 */
    virtual void unk58();
    virtual void setPool(s32 index, igMemoryPool *pool); /* 0x5C */
};

/* The pool set (g_pool_set): the default pool at 0x40 and arena pools; four counted slots
 * at 0x50 (mem_pools_init makes slot 1). */
typedef struct PoolSet {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ igMemoryPool *fallback;
    /* 0x44 */ igRef<igMemoryPool> arena44;
    /* 0x48 */ igMemoryPool *arena48;
    /* 0x4C */ igMemoryPool *arena4C;
    /* 0x50 */ igMemoryPool *slots[4];
} PoolSet;

typedef struct UnkAllocOwner {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ igMemoryPool *allocator;
} UnkAllocOwner;

/* A geometry's render list as scene_build_render_lists builds it. */
typedef struct UnkRenderList {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ s32 state; /* -1 until built */
    /* 0x14 */ igAttrList *attributes;
} UnkRenderList;

/* A meta field's offset in its object. */
typedef struct UnkMetaFieldView {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 _offset;
} UnkMetaFieldView;

/* A counted reference made by func_00202E40 and destroyed by func_0010A4D0. */
typedef struct UnkAttrRef {
    /* 0x00 */ igObject *object;
} UnkAttrRef;

/* An animation as its callbacks see it: the animated value at 0x04. */
typedef struct UnkAnimRef {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 *value;
} UnkAnimRef;

extern "C" {

/* Bit masks 1 << n for n = 0..7. */
extern u8 g_bit_masks[8];
/* The game's flags, one bit each (more than the 0x9A bytes the split gives: flags up to 0xA00). */
extern u8 g_game_flags[];
void flag_set_number(u16 first, u16 count, u16 value);
u16 flag_get_number(u16 first, u16 count);
void flag_inc_number(u16 first, u16 count);
void flag_dec_number(u16 first, u16 count);
extern igObject *g_current_mem_pool;
/* The geometry scene_geometry_collect collects (static initialiser #12). */
extern igRef<igGeometryList> g_scene_geometry_list;

extern igMetaObject *_Meta__9igAttrSet; /* igAttrSet::_Meta */
extern UnkRenderer *g_scene;
int printf(const char *fmt, ...);
/* Byte 0x9A of the game flags (flag 0x4D2 picks the pool in mem_set_resource_pool), split off by splat. */
extern u8 D_0048FE7E[];
extern PoolSet *g_pool_set;
s32 func_00153DC0(void);
UnkPoolManager *func_001595F0(void);
void mem_pools_init(void);
void __construct_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void __dl__FPv(void *p);
void func_0014F610(void *p);
void mem_print_pools(void);
PoolSet *pool_set_init(PoolSet *set);
UnkSlot4 *pool_slot_delete(UnkSlot4 *slot, s32 flags);
s32 mem_can_alloc(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align);
void mem_set_resource_pool(igMemoryPool *pool);
s32 image_load(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
s32 image_load_q(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
s32 image_load_bmp(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
void image_loader_free(igObjectRef *ref0, igObjectRef *ref1, void **buffer);
void sprite_record_init(SpriteRecord *rec, s32 u, s32 v, s32 w, s32 h, u16 id, s32 texW,
                   s32 texH, s32 index, f32 px, f32 py);
void sprite_record_get_corners(SpriteRecord *rec, UnkLayerVec4 *out, s32 alignX, s32 alignY);
void xform_move_to(Layer2DUnit *unit, UnkLayerVec4 *pos, s32 arg2, s32 arg3);
void xform_scale_to(Layer2DUnit *unit, UnkLayerVec4 *scale, s32 arg2, s32 arg3);
s32 layer2d_unit_changed_self(Layer2DUnit *unit);
void layer2d_unit_set_scale(Layer2DUnit *unit, s32 sx, s32 sy);
void layer2d_text_remove(s32 index);
u8 layer2d_unit_get_alpha(Layer2DUnit *unit, s32 channel);
void layer2d_scroll_clamp(UnkAnimRef *anim, Layer2DUnit *unit);
s32 layer2d_model_release_pending(Layer2D *set);
s32 layer2d_unit_free(Layer2D *set, s32 index);
s32 layer2d_unit_create(Layer2D *set, s32 index, s32 *key, u8 *data, u32 flags);
/* An animation of the value at `value` from `base` to `*target` (header view: game_32E630
 * declares count and mode u16; the callers here pass them unmasked). */
void anim_start(u32 value, s32 arg1, u32 base, u32 target, s32 type, s32 count, u32 mode,
                   f32 time);
void *operator_new(u32 size);
Layer2DModel *layer2d_model_init(Layer2DModel *model, u8 *data, s32 *key, u32 flags);
Layer2DUnit *layer2d_unit_init(Layer2DUnit *unit, s32 model, u32 flags);
void scene_list_push(UnkRenderer *renderer, u16 layer, s32 *node);
void layer2d_update(Layer2D *set);
void layer2d_draw(Layer2D *set);
void xform_reset(Layer2DUnit *unit);
/* Out-of-line copies of Alchemy inlines placed after zlib (0x278FA0-0x2790A0). */
igMetaObject *func_00278FA0(void);
igMetaObject *func_00278FB0(void);
igObject *func_00278FC0(UnkAttrRef *ref);
s32 func_00278FD0(igObject *object, igMetaObject *meta);
igMetaObject *func_00279010(void);
void func_00279020(igGeometry *geometry, s32 arg1);
u8 func_00279030(igObject *object);
igObject *func_00279050(igObject *attr);
igObject *func_00279070(igAttrList *list, s32 index);
igAttrList *func_00279090(igRef<igAttrList> *ref);
s32 func_002790A0(igGeometry *geometry);
void func_00202E40(UnkAttrRef *ref, igObject *object);
void func_0010A4D0(UnkAttrRef *ref, s32 flags);
s32 func_001A8930(igObject *object, s32 arg1, s32 arg2);
u8 func_00112170(UnkRenderList *list, igVisualContext *context);
/* The meta field giving the geometry's render list (its offset at 0x08). */
extern UnkMetaFieldView *D_00473D78;
void scene_build_render_lists(void);
void func_001B3A40(igPsx2VisualContext *context, igObject *object);
void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
void func_00105460(igObjectRef *ref);
void func_001054E0(igObjectRef *ref);
igObject *func_001B3BE0(igPsx2VisualContext *context, s32 size, s32 arg2);
void func_001B3E20(igPsx2VisualContext *context, igObject *object, igClut *clut);
Layer2DUnit *layer2d_unit_copy(Layer2DUnit *unit, Layer2DUnit *other);
void image_copy_rect4(u8 *dst, s32 stride, s32 arg2, s32 x, s32 y, u8 *src, s32 width, s32 height);
void image_copy_rect8(u8 *dst, s32 stride, s32 arg2, s32 x, s32 y, u8 *src, s32 width, s32 height);
void layer2d_model_prefix_textures(Layer2DModel *model, s32 arg1);
/* Registers `callback(anim, arg)` on the animation of the value at `value` (game_2AFC10). */
void anim_set_callback(void *value, void (*callback)(UnkAnimRef *, Layer2DUnit *), Layer2DUnit *arg);
void anim_stop_in_range(u32 start, u32 end);
Layer2DModel *layer2d_model_delete(Layer2DModel *model, s32 flags);
void layer2d_unit_move_offset(Layer2DUnit *unit, UnkLayerVec2 offset, s32 frames, s32 packed);
void layer2d_unit_move_offset_x(Layer2DUnit *unit, s32 arg1, s32 arg2, f32 target);
void layer2d_unit_move_offset_y(Layer2DUnit *unit, s32 arg1, s32 arg2, f32 target);
void xform_mirror_x(Layer2DUnit *unit, u32 on);
void xform_mirror_y(Layer2DUnit *unit, u32 on);
void func_0014F780(void *p);
void func_001D9B90(igMatrix44f *out, igMatrix44f *a, igMatrix44f *b);
Layer2DUnit *layer2d_unit_delete(Layer2DUnit *unit, s32 flags);
void layer2d_unit_set_model(Layer2DUnit *unit, u16 model);
s32 layer2d_unit_update(Layer2DUnit *unit);
void layer2d_unit_rebuild(Layer2DUnit *unit);
void layer2d_matrix_mul(igMatrix44f *m, igMatrix44f *other);
void layer2d_unit_world_matrix(Layer2DUnit *unit, igMatrix44f *out);
s32 layer2d_unit_changed(Layer2DUnit *unit);
void xform_build_matrix(Layer2DUnit *unit, igMatrix44f *out);
void func_001DB8C0(igMatrix44f *m, UnkLayerVec4 *out, UnkLayerVec4 *in, s32 count);
s32 layer2d_model_release(Layer2D *set, s32 index);
void scene_prefix_textures(igSceneInfo *scene);

void func_00161B00(igObjectList *list, igObject *object);
void func_0013AA20(igDataList *list, s32 index);
igObject *scene_node_set_depth_off(igObject *object, s32 disable);
/* igAABox's corners (0x1D41C0) and its growth by a point (0x1D4FB0). */
void func_001D41C0(igAABox *box, igVec3f *corners);
void func_001D4FB0(igAABox *box, igVec3f *point);
igNode *scene_node_grow_box(igNode *node, igMatrix44f *matrix, igAABox *box);
s32 ig_object_is_of_type(igObject *object, igMetaObject *meta);
void shaderbuf_add(ShaderBuffers *buffers, igObject *object);
s32 scene_geometry_select(void *traversal, igObject *object);
void scene_geometry_collect(igNode *root);
igNode *scene_node_clear_bound(igNode *node);
igNode *func_003186D0(igNode *node);
igObject *scene_shader_collect(igObject *object, ShaderBuffers *buffers);

s32 scene_node_set_found(void *arg0, u8 *found);
void *scene_node_count(void *arg0, s32 *count);
void flag_set(u16 flag);
void flag_clear(u16 flag);
void flag_toggle(u16 flag);
s32 flag_test(u16 flag);
s32 bitset_test(u8 *bits, u16 bit);
UnkSlot4 *pool_slot_init(UnkSlot4 *slot);
void *pool_set_get(PoolSet *set, s32 index);
void *mem_alloc_zeroed(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align);
void pool_set_make_current(PoolSet *set, s32 index);
s32 layer2d_unit_get_texture(Layer2DUnit *unit);
void layer2d_unit_attach_obj(Layer2DUnit *unit, u8 type);

}

/* Replaces the pool in `*ref` with a new arena pool (the release before the new pool is made;
 * three times in mem_pools_init). */
static inline void UnkAllocator_create(igMemoryPool **ref) {
    igMemoryPool *old = *ref;

    if (old) {
        igObjectRef::release(old);
    }
    *ref = igArenaMemoryPool::instantiateFromPool(NULL);
}

/* The node-select function of scene_geometry_collect's traversal: adds every igGeometry whose flag 4
 * is set to g_scene_geometry_list. */
s32 scene_geometry_select(void *traversal, igObject *object) {
    igMetaObject *meta = igGeometry::_Meta;

    if (object->getMeta() == meta && (((igNode *)object)->_flags & 4)) {
        func_00161B00(g_scene_geometry_list, object);
    }
    return 2;
}

/* Collects the flagged geometry under `root` into a new list at g_scene_geometry_list. */
void scene_geometry_collect(igNode *root) {
    g_scene_geometry_list = NULL;
    if (g_scene_geometry_list._ptr) {
        igRef<igGeometryList>::release(g_scene_geometry_list._ptr);
    }
    g_scene_geometry_list._ptr = igGeometryList::instantiateFromPool(NULL);
    igNewRef<igTraversal> traversal(NULL);
    traversal->_nodeSelectProcEnabled = true;
    traversal->_nodeSelectProc = (void *)scene_geometry_select;
    traversal->apply(root);
}

#ifdef NON_MATCHING
/* Builds the render list of every geometry scene_geometry_collect collected: gives each list the
 * geometry's attributes, then builds it in the visual context, inside a begin/end pair (slot
 * 0x340) when one of the geometry attributes has vertex data or a drawable attribute is
 * found. */
void scene_build_render_lists(void) {
    s32 count = g_scene_geometry_list->_count;
    s32 i;

    for (i = 0; i < count; i++) {
        igGeometry *geometry = ((igGeometry **)g_scene_geometry_list->_data)[i];
        UnkRenderList *list = *(UnkRenderList **)((u8 *)geometry + D_00473D78->_offset);

        if (list->attributes == NULL) {
            igAttrList *attributes = geometry->_attributes;

            if (attributes) {
                igObjectRef::addRef(attributes);
            }
            if (list->attributes) {
                igObjectRef::release(list->attributes);
            }
            list->attributes = attributes;
        }
        if (list->state == -1) {
            s32 n = func_002790A0(geometry);
            s32 found = 0;
            s32 j;

            for (j = 0; j < n; j++) {
                igObject *attr = func_00279070(func_00279090(&geometry->_attributes), j);

                if (ig_object_is_of_type(attr, igGeometryAttr::getStaticMeta())) {
                    if (func_00279030(func_00279050(attr)) > 0) {
                        func_00279020(geometry, 0);
                        found = 1;
                        break;
                    }
                } else if (func_00278FD0(attr, func_00279010())) {
                    UnkAttrRef ref;
                    s32 drawable;

                    func_00202E40(&ref, attr);
                    drawable = func_001A8930(func_00278FC0(&ref), 5, 0);
                    func_0010A4D0(&ref, -1);
                    if (drawable) {
                        func_00279020(geometry, 0);
                        found = 1;
                        break;
                    }
                } else if (!ig_object_is_of_type(attr, func_00278FB0())) {
                    ig_object_is_of_type(attr, func_00278FA0());
                }
            }
            if (found) {
                g_scene->context->vfunc340(1);
                if (func_00112170(list, g_scene->context) < 0) {
                    printf(">> buildRenderList error!!\n");
                }
                g_scene->context->vfunc340(0);
            } else if (func_00112170(list, g_scene->context) < 0) {
                printf(">> buildRenderList error!!\n");
            }
        } else {
            printf(">> render list has been created\n");
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", scene_build_render_lists);
#endif

#ifdef NON_MATCHING
/* Hands every texture of a scene to the renderer's visual context ("prefixTextures"). */
void scene_prefix_textures(igSceneInfo *scene) {
    if (scene != NULL) {
        igTextureList *textures = scene->_textures;
        s32 i;

        if (textures != NULL) {
            for (i = 0; i < textures->_count; i++) {
                ((igTextureAttr **)textures->_data)[i]->vfunc58(g_scene->context);
            }
        }
    } else {
        printf(">> prefixTextures : warning : igSceneInfo is NULL\n");
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", scene_prefix_textures);
#endif

#ifdef NON_MATCHING
/* A node walker's callback (func_002AE8B0): on an igAttrSet, adds a disabled igDepthStateAttr
 * when `disable` is set, else removes every igDepthStateAttr from its attributes. */
igObject *scene_node_set_depth_off(igObject *object, s32 disable) {
    igAttrSet *cast;

    if (object != NULL && ig_object_is_of_type(object, _Meta__9igAttrSet)) {
        cast = (igAttrSet *)object;
    } else {
        cast = NULL;
    }
    igRef<igAttrSet> set = cast;
    if (set) {
        if (disable) {
            igRef<igDepthStateAttr> attr(igDepthStateAttr::instantiateFromPool(NULL),
                                         igTakeReference());
            attr->setEnabled(false);
            func_00161B00(set->_attributes, attr);
        } else {
            s32 i;

            for (i = 0; i < set->_attributes->_count; i++) {
                igMetaObject *meta = igDepthStateAttr::_Meta;

                if (((igObject **)set->_attributes->_data)[i]->getMeta() == meta) {
                    igAttrList *list = set->_attributes;
                    igObject *item = ((igObject **)list->_data)[i];

                    if (item) {
                        igObjectRef::release(item);
                    }
                    func_0013AA20(list, i);
                    ((igObject **)list->_data)[list->_count] = NULL;
                }
            }
        }
    }
    return object;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", scene_node_set_depth_off);
#endif

/* A node walker's callback: drops the node's bound. */
igNode *scene_node_clear_bound(igNode *node) {
    node->_bound = NULL;
    return node;
}

#ifdef NON_MATCHING
/* A node walker's callback: grows `box` by the node's igAABox bound moved by the translation
 * row of `matrix`. */
igNode *scene_node_grow_box(igNode *node, igMatrix44f *matrix, igAABox *box) {
    igVolume *volume = node->_bound;
    igAABox *bound;
    s32 i;

    if (volume != NULL && ig_object_is_of_type(volume, igAABox::_Meta)) {
        bound = (igAABox *)volume;
    } else {
        bound = NULL;
    }
    igAABox scratch;
    igVec3f corners[8];
    if (bound != NULL) {
        f32 x = matrix->m[3][0];
        f32 y = matrix->m[3][1];
        f32 z = matrix->m[3][2];

        func_001D41C0(bound, corners);
        for (i = 0; i < 8; i++) {
            corners[i].x += x;
            corners[i].y += y;
            corners[i].z += z;
            func_001D4FB0(box, &corners[i]);
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", scene_node_grow_box);
#endif

/* A node walker's callback: drops the node's bound, as scene_node_clear_bound does (a second copy
 * the stage script opcodes use). Returns the node. */
igNode *func_003186D0(igNode *node) {
    node->_bound = NULL;
    return node;
}

/* A node walker's callback: sets `*found` and returns 0 (the stage script opcodes use it
 * to learn whether a walk met any node; what the 0 tells the walker is not known). */
s32 scene_node_set_found(void *arg0, u8 *found) {
    *found = 1;
    return 0;
}

/* A node walker's callback: counts the nodes it is given and returns the node
 * (shaderbuf_collect sizes its shader buffers with it). */
void *scene_node_count(void *arg0, s32 *count) {
    (*count)++;
    return arg0;
}

/* A node walker's callback: hands every igSimpleShader to shaderbuf_add and counts it. */
igObject *scene_shader_collect(igObject *object, ShaderBuffers *buffers) {
    igSimpleShader *shader;

    if (object != NULL && ig_object_is_of_type(object, igSimpleShader::_Meta)) {
        shader = (igSimpleShader *)object;
    } else {
        shader = NULL;
    }
    if (shader != NULL) {
        shaderbuf_add(buffers, shader);
        buffers->unkC++;
    }
    return object;
}

/* Sets game flag `flag` (bit flag & 7 of byte flag >> 3 of g_game_flags). */
void flag_set(u16 flag) {
    s32 mask = g_bit_masks[flag & 7];

    g_game_flags[flag >> 3] |= mask;
}

/* Clears game flag `flag`. Misses: the game loads the mask with lb and inverts it with
 * xori/andi (docs/hard-functions.md). */
#ifdef NON_MATCHING
void flag_clear(u16 flag) {
    s32 mask = g_bit_masks[flag & 7];

    g_game_flags[flag >> 3] &= ~mask;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", flag_clear);
#endif

/* Flips game flag `flag`. */
void flag_toggle(u16 flag) {
    s32 mask = g_bit_masks[flag & 7];

    g_game_flags[flag >> 3] ^= mask;
}

/* Returns whether game flag `flag` is set (1 or 0). */
s32 flag_test(u16 flag) {
    return (g_game_flags[flag >> 3] & g_bit_masks[flag & 7]) != 0;
}

#ifdef NON_MATCHING
/* Stores `value` (clamped to `count` bits) in the `count` game flags from `first`, low bit
 * first; nothing when the range passes flag 0xA00 or is wider than 16. */
void flag_set_number(u16 first, u16 count, u16 value) {
    u16 max;
    u16 bit;
    s32 i;

    if (first + count < 0xA00 && count <= 16) {
        bit = 1;
        max = (1 << count) - 1;
        if (value > max) {
            value = max;
        }
        for (i = 0; i < count; i++) {
            if (value & bit) {
                g_battle_state.vars.flags[first >> 3] |= g_bit_masks[first & 7];
            } else {
                g_battle_state.vars.flags[first >> 3] &= ~(s8)g_bit_masks[first & 7];
            }
            first++;
            bit <<= 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", flag_set_number);
#endif

#ifdef NON_MATCHING
/* Reads the `count` game flags from `first` as a number, low bit first (0 out of range). */
u16 flag_get_number(u16 first, u16 count) {
    u16 value = 0;
    u16 bit;
    s32 i;

    if (first + count < 0xA00 && count <= 16) {
        bit = 1;
        for (i = 0; i < count; i++) {
            if (g_battle_state.vars.flags[first >> 3] & g_bit_masks[first & 7]) {
                value |= bit;
            }
            first++;
            bit <<= 1;
        }
    }
    return value;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", flag_get_number);
#endif

#ifdef NON_MATCHING
/* Adds one to the number in the `count` game flags from `first`, unless it is at its maximum. */
void flag_inc_number(u16 first, u16 count) {
    u16 value = 0;
    u16 next;
    u16 flag;
    u16 bit;
    u16 max;
    s32 i;

    if (first + count < 0xA00 && count <= 16) {
        flag = first;
        bit = 1;
        for (i = 0; i < count; i++) {
            if (g_battle_state.vars.flags[flag >> 3] & g_bit_masks[flag & 7]) {
                value |= bit;
            }
            flag++;
            bit <<= 1;
        }
    }
    if (value < (1 << count) - 1) {
        next = value + 1;
        if (first + count < 0xA00 && count <= 16) {
            bit = 1;
            max = (1 << count) - 1;
            if (next > max) {
                next = max;
            }
            for (i = 0; i < count; i++) {
                if (next & bit) {
                    g_battle_state.vars.flags[first >> 3] |= g_bit_masks[first & 7];
                } else {
                    g_battle_state.vars.flags[first >> 3] &= ~(s8)g_bit_masks[first & 7];
                }
                first++;
                bit <<= 1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", flag_inc_number);
#endif

#ifdef NON_MATCHING
/* Takes one from the number in the `count` game flags from `first`, unless it is 0. */
void flag_dec_number(u16 first, u16 count) {
    u16 value = 0;
    u16 next;
    u16 flag;
    u16 bit;
    u16 max;
    s32 i;

    if (first + count < 0xA00 && count <= 16) {
        flag = first;
        bit = 1;
        for (i = 0; i < count; i++) {
            if (g_battle_state.vars.flags[flag >> 3] & g_bit_masks[flag & 7]) {
                value |= bit;
            }
            flag++;
            bit <<= 1;
        }
    }
    if (value != 0) {
        next = (s16)value - 1;
        if (first + count < 0xA00 && count <= 16) {
            bit = 1;
            max = (1 << count) - 1;
            if (next > max) {
                next = max;
            }
            for (i = 0; i < count; i++) {
                if (next & bit) {
                    g_battle_state.vars.flags[first >> 3] |= g_bit_masks[first & 7];
                } else {
                    g_battle_state.vars.flags[first >> 3] &= ~(s8)g_bit_masks[first & 7];
                }
                first++;
                bit <<= 1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", flag_dec_number);
#endif

/* Returns whether bit `bit` of the byte array `bits` is set, laid out as the game flags are
 * (byte bit >> 3, mask g_bit_masks[bit & 7]). */
s32 bitset_test(u8 *bits, u16 bit) {
    return (g_bit_masks[bit & 7] & bits[bit >> 3]) != 0;
}

/* Prints the current and default memory pools and the allocated size. */
void mem_print_pools(void) {
    printf("currentMemPool = 0x%x\n", g_default_mem_pool);
    printf("defaultMemPool = 0x%x\n", g_current_mem_pool);
    printf("   alloc size  = %d\n", func_00153DC0());
}

#ifdef NON_MATCHING
/* Sets the memory pools up: grows the manager's pool 0, makes the pool set g_pool_set with
 * the default pool and three arena pools (0x133333 bytes for every pool index but 3, 9
 * and 0x13, 0x40000 for index 3, 0x80000 for slot 1, which also becomes D_00470910's pool), then
 * makes the set's default current. */
void mem_pools_init(void) {
    UnkPoolManager *manager = func_001595F0();
    igMemoryPool *root = manager->getPool(0);
    PoolSet *set;
    igObject *def;
    igMemoryPool *arena;
    igMemoryPool *pool;
    void *block1;
    void *block2;
    void *block3;

    root->vfunc9C(0x1A8CD00);
    set = (PoolSet *)operator_new(0x60);
    if (set) {
        set = pool_set_init(set);
    }
    g_pool_set = set;
    g_pool_set->fallback = g_default_mem_pool;
    def = g_default_mem_pool;
    if (def != NULL && ig_object_is_of_type(def, igArenaMemoryPool::_Meta)) {
        arena = (igMemoryPool *)def;
    } else {
        arena = NULL;
    }
    g_pool_set->arena44 = arena;

    block1 = root->alloc(0x133333, 0x80);
    UnkAllocator_create(&g_pool_set->arena48);
    g_pool_set->arena48->init(block1, 0x133333, 1);
    g_pool_set->arena48->vfunc9C(0x133333);
    g_pool_set->arena48->vfunc84(0x133333);
    g_pool_set->arena48->vfuncA4(0x133333);
    g_pool_set->arena48->vfunc70();
    pool = g_pool_set->arena48;
    manager->setPool(0, pool);
    manager->setPool(1, pool);
    manager->setPool(2, pool);
    manager->setPool(4, pool);
    manager->setPool(5, pool);
    manager->setPool(6, pool);
    manager->setPool(7, pool);
    manager->setPool(8, pool);
    manager->setPool(0xA, pool);
    manager->setPool(0xB, pool);
    manager->setPool(0xC, pool);
    manager->setPool(0xD, pool);
    manager->setPool(0xE, pool);
    manager->setPool(0xF, pool);
    manager->setPool(0x10, pool);
    manager->setPool(0x11, pool);
    manager->setPool(0x12, pool);
    manager->setPool(0x14, pool);
    manager->setPool(0x15, pool);
    manager->setPool(0x16, pool);

    block2 = root->alloc(0x40000, 0x80);
    UnkAllocator_create(&g_pool_set->arena4C);
    g_pool_set->arena4C->init(block2, 0x40000, 1);
    g_pool_set->arena4C->vfunc9C(0x40000);
    g_pool_set->arena4C->vfunc84(0x40000);
    g_pool_set->arena4C->vfuncA4(0x40000);
    g_pool_set->arena4C->vfunc70();
    manager->setPool(3, g_pool_set->arena4C);

    block3 = root->alloc(0x80000, 0x80);
    UnkAllocator_create(&g_pool_set->slots[1]);
    g_pool_set->slots[1]->init(block3, 0x80000, 1);
    g_pool_set->slots[1]->vfunc9C(0x80000);
    g_pool_set->slots[1]->vfunc84(0x80000);
    g_pool_set->slots[1]->vfuncA4(0x80000);
    g_pool_set->slots[1]->vfunc70();
    D_00470910->setTemporaryMemoryPool(g_pool_set->slots[1]);
    pool_set_make_current(g_pool_set, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", mem_pools_init);
#endif

#ifdef NON_MATCHING
/* PoolSet's constructor: clears 0x44-0x4C and constructs the four slots. */
PoolSet *pool_set_init(PoolSet *set) {
    set->arena44._ptr = NULL;
    set->arena48 = NULL;
    set->arena4C = NULL;
    __construct_array(set->slots, (void *)pool_slot_init, (void *)pool_slot_delete, 4, 4);
    return set;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", pool_set_init);
#endif

/* UnkSlot4's constructor: an empty slot. Returns the slot. */
UnkSlot4 *pool_slot_init(UnkSlot4 *slot) {
    slot->value = 0;
    return slot;
}

/* UnkSlot4's deleting destructor: releases the slot's object. */
UnkSlot4 *pool_slot_delete(UnkSlot4 *slot, s32 flags) {
    if (slot) {
        if (slot->value) {
            igObjectRef::release(slot->value);
        }
        if ((s16)flags > 0) {
            __dl__FPv(slot);
        }
    }
    return slot;
}

/* Returns pool `index` (0-3) of the set, or its default pool when `index` is out of range
 * or the slot is empty. */
void *pool_set_get(PoolSet *set, s32 index) {
    if (index >= 0 && index < 4 && set->slots[index] != NULL) {
        return set->slots[index];
    }
    return set->fallback;
}

/* Allocates `size` bytes through the owner's allocator and clears them. */
void *mem_alloc_zeroed(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align) {
    void *p;
    u32 n = size;

    p = owner->allocator->alloc(size, align);
    memset(p, 0, n);
    return p;
}

/* Makes pool `index` of the set Alchemy's current pool (g_current_mem_pool), or the set's
 * default pool when `index` is negative or its slot is empty. */
void pool_set_make_current(PoolSet *set, s32 index) {
    if (index >= 0 && set->slots[index] != NULL) {
        g_current_mem_pool = set->slots[index];
    } else {
        g_current_mem_pool = set->fallback;
    }
}

/* Checks that `size` bytes can be allocated through the owner's allocator (allocates, clears
 * and frees them). */
s32 mem_can_alloc(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align) {
    void *p;
    u32 n = size;

    p = owner->allocator->alloc(size, align);

    memset(p, 0, n);
    if (p == NULL) {
        return 0;
    }
    if (p) {
        func_0014F610(p);
    }
    return 1;
}

/* Makes `pool` (or slot 2 of g_pool_set while game flag 0x4D2 is set) the pool of both
 * of D_00470910's references. */
void mem_set_resource_pool(igMemoryPool *pool) {
    if ((D_0048FE7E[0] & g_bit_masks[2]) ? 1 : 0) {
        if (g_pool_set->slots[2] != NULL) {
            D_00470910->setDataMemoryPool(g_pool_set->slots[2]);
            D_00470910->setObjectMemoryPool(g_pool_set->slots[2]);
        }
    } else {
        if (pool == NULL) {
            return;
        }
        D_00470910->setDataMemoryPool(pool);
        D_00470910->setObjectMemoryPool(pool);
    }
}

#ifdef NON_MATCHING
/* Copies a width x height block of 4-bit pixels (two per byte) from `src` to (x, y) of a page
 * `stride` pixels wide. */
void image_copy_rect4(u8 *dst, s32 stride, s32 arg2, s32 x, s32 y, u8 *src, s32 width, s32 height) {
    s32 skip;
    s32 row;
    s32 i;

    dst += (x + y * stride) >> 1;
    skip = (stride - width) >> 1;
    for (row = 0; row < height; row++) {
        for (i = 0; i < width; i += 2) {
            *dst++ = *src++;
        }
        dst += skip;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", image_copy_rect4);
#endif

#ifdef NON_MATCHING
/* Copies a width x height block of 8-bit pixels from `src` to (x, y) of a page `stride` pixels
 * wide. */
void image_copy_rect8(u8 *dst, s32 stride, s32 arg2, s32 x, s32 y, u8 *src, s32 width, s32 height) {
    s32 row;
    s32 i;

    dst += x + y * stride;
    for (row = 0; row < height; row++) {
        for (i = 0; i < width; i++) {
            *dst++ = *src++;
        }
        dst += stride - width;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", image_copy_rect8);
#endif

/* Loads an image by its magic: "q_"/"Q_" through image_load_q, "BM" through image_load_bmp;
 * PNG is recognised but not loaded. */
s32 image_load(void *arg0, void *arg1, void *arg2, u8 *data, s32 size) {
    s32 byte1 = data[1] << 8;
    s32 magic = (u16)(data[0] | byte1);

    if (magic == 0x5F71 || magic == 0x5F51) {
        return image_load_q(arg0, arg1, arg2, data, size);
    }
    if (magic == 0x4D42) {
        return image_load_bmp(arg0, arg1, arg2, data, size);
    }
    if ((data[3] << 24 | (byte1 | data[2] << 16)) == 0x474E5000) {
        return 0;
    }
    return 0;
}

/* image_load's loader for the "q_"/"Q_" magic (the game's own image format): fills igImages,
 * a CLUT list and sprite records (sprite_record_init), copying pixel blocks with image_copy_rect4
 * and image_copy_rect8. Not decompiled; the outputs are read from layer2d_model_init's use. */
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", image_load_q);

/* image_load's BMP loader ("BM"): checks the size fits first (mem_can_alloc), then fills
 * the same outputs as image_load_q. Not decompiled. */
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", image_load_bmp);

/* Drops two references and frees a buffer (an image loader's clean-up). */
void image_loader_free(igObjectRef *ref0, igObjectRef *ref1, void **buffer) {
    if (ref0) {
        *ref0 = NULL;
    }
    if (ref1) {
        *ref1 = NULL;
    }
    if (buffer && *buffer) {
        func_0014F610(*buffer);
    }
}

/* Fills a sprite record: the four corners of a w x h quad with its pivot (px, py) at the
 * origin, and the texture coordinates of the (u, v, w, h) rectangle of a texW x texH page. */
void sprite_record_init(SpriteRecord *rec, s32 u, s32 v, s32 w, s32 h, u16 id, s32 texW,
                   s32 texH, s32 index, f32 px, f32 py) {
    rec->pos[0].x = -px;
    rec->pos[0].y = -py;
    rec->pos[0].z = 0.0f;
    rec->pos[0].w = 1.0f;
    rec->pos[1].x = w - px;
    rec->pos[1].y = -py;
    rec->pos[1].z = 0.0f;
    rec->pos[1].w = 1.0f;
    rec->pos[2].x = -px;
    rec->pos[2].y = h - py;
    rec->pos[2].z = 0.0f;
    rec->pos[2].w = 1.0f;
    rec->pos[3].x = w - px;
    rec->pos[3].y = h - py;
    rec->pos[3].z = 0.0f;
    rec->pos[3].w = 1.0f;
    rec->u0 = (f32)u / texW;
    rec->v0 = (f32)v / texH;
    rec->id = id;
    rec->u1 = (f32)(u + w) / texW;
    rec->v1 = (f32)(v + h) / texH;
    rec->px = px;
    rec->py = py;
    rec->index = index;
}

#ifdef NON_MATCHING
/* Writes a sprite record's corners into `out`, moved by the alignment: 0 the pivot, 1 the
 * left/top edge, 2 the right/bottom edge, 3 the centre (per axis). */
void sprite_record_get_corners(SpriteRecord *rec, UnkLayerVec4 *out, s32 alignX, s32 alignY) {
    if (alignX == 0 && alignY == 0) {
        out[0].x = rec->pos[0].x;
        out[0].y = rec->pos[0].y;
        out[0].z = rec->pos[0].z;
        out[0].w = rec->pos[0].w;
        out[1].x = rec->pos[1].x;
        out[1].y = rec->pos[1].y;
        out[1].z = rec->pos[1].z;
        out[1].w = rec->pos[1].w;
        out[2].x = rec->pos[2].x;
        out[2].y = rec->pos[2].y;
        out[2].z = rec->pos[2].z;
        out[2].w = rec->pos[2].w;
        out[3].x = rec->pos[3].x;
        out[3].y = rec->pos[3].y;
        out[3].z = rec->pos[3].z;
        out[3].w = rec->pos[3].w;
    } else {
        f32 w = rec->pos[1].x - rec->pos[0].x;
        f32 h = rec->pos[2].y - rec->pos[0].y;
        f32 y;
        f32 x;

        y = x = 0.0f;

        switch (alignX) {
        case 0:
            x = -rec->px;
            break;
        case 1:
            break;
        case 2:
            x = -w;
            break;
        case 3:
            x = -w / 2.0f;
            break;
        }
        switch (alignY) {
        case 0:
            y = -rec->py;
            break;
        case 1:
            y = 0.0f;
            break;
        case 2:
            y = -h;
            break;
        case 3:
            y = -h / 2.0f;
            break;
        }
        out[0].x = x;
        out[0].y = y;
        out[0].z = 0.0f;
        out[0].w = 1.0f;
        out[1].x = x + w;
        out[1].y = y;
        out[1].z = 0.0f;
        out[1].w = 1.0f;
        out[2].x = x;
        out[2].y = y + h;
        out[2].z = 0.0f;
        out[2].w = 1.0f;
        out[3].x = x + w;
        out[3].y = y + h;
        out[3].z = 0.0f;
        out[3].w = 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", sprite_record_get_corners);
#endif

#ifdef NON_MATCHING
/* Layer2DModel's constructor: loads the image file `data` (up to four images, a CLUT list and the
 * sprite records), makes a texture in the visual context for each image (from pool slot 0
 * of g_pool_set), a CLUT object per CLUT, and sets the textures' filtering by flag 2. */
Layer2DModel *layer2d_model_init(Layer2DModel *model, u8 *data, s32 *key, u32 flags) {
    s32 result;
    s32 i;

    __construct_array(model->images, (void *)func_001054E0, (void *)func_00105460, 4, 4);
    model->objectList._ptr = NULL;
    u32 byte1 = data[1] << 8;
    u16 magic = data[0] | byte1;

    if (magic == 0x5F71 || magic == 0x5F51) {
        result = image_load_q(model->images, &model->objectList, &model->records, data,
                               (flags & 4) | 0x60000);
    } else if (magic == 0x4D42) {
        result = image_load_bmp(model->images, &model->objectList, &model->records, data,
                               (flags & 4) | 0x60000);
    } else if ((data[3] << 24 | (byte1 | data[2] << 16)) == 0x474E5000) {
        result = 0;
    } else {
        result = 0;
    }
    model->flags = flags & 6;
    model->refs = 0;
    model->key = *key;
    model->objects = NULL;
    model->objectCount = result & 0xFFFF;
    model->recordCount = (u32)result >> 16;
    switch (model->images[0]->_pfmt) {
    case 7:
        model->bpp = 32;
        break;
    case 5:
        model->bpp = 24;
        break;
    case 0xA:
        model->bpp = 16;
        break;
    case 8:
        model->bpp = 16;
        break;
    case 0x10000:
        model->bpp = 8;
        break;
    case 0x10001:
        model->bpp = 4;
        break;
    default:
        model->bpp = 0;
        break;
    }
    model->textureCount = 0;
    for (i = 0; i < 4; i++) {
        if (model->images[i]) {
            model->widths[i] = model->images[i]->_px;
            model->heights[i] = model->images[i]->_py;
            model->textureCount++;
            model->textures[i] = g_scene->context
                                   ->createTexture(model->images[i]->_px, model->images[i]->_py,
                                                   model->images[i]->_pfmt, 0, 0);
        }
    }
    if (model->objectList) {
        igPsx2VisualContext *cast;
        igVisualContext *current;

        model->objects = (igObject **)operator_new(model->objectCount * 4);
        current = g_scene->context;
        if (current != NULL && ig_object_is_of_type(current, igPsx2VisualContext::_Meta)) {
            cast = (igPsx2VisualContext *)current;
        } else {
            cast = NULL;
        }
        igRef<igPsx2VisualContext> context = cast;
        for (i = 0; i < model->objectCount; i++) {
            igObject *clut;

            if (model->bpp == 4) {
                model->objects[i] = func_001B3BE0(context, 0x10, 0);
            } else {
                model->objects[i] = func_001B3BE0(context, 0x100, 1);
            }
            clut = ((igObject **)((igDataList *)model->objectList._ptr)->_data)[i];
            if (clut == NULL || !ig_object_is_of_type(clut, igClut::_Meta)) {
                clut = NULL;
            }
            func_001B3E20(context, model->objects[i], (igClut *)clut);
        }
    }
    pool_set_make_current(g_pool_set, 0);
    for (i = 0; i < model->textureCount; i++) {
        g_scene->context->loadTexture(model->textures[i], model->images[i]);
    }
    pool_set_make_current(g_pool_set, -1);
    igVisualContext *context = g_scene->context;
    for (i = 0; i < model->textureCount; i++) {
        if (flags & 2) {
            context->vfunc21C(model->textures[i], 1);
            context->vfunc224(model->textures[i], 1);
        } else {
            context->vfunc21C(model->textures[i], 0);
            context->vfunc224(model->textures[i], 0);
        }
        context->vfunc214(model->textures[i], 0, 0);
    }
    return model;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_model_init);
#endif

#ifdef NON_MATCHING
/* Layer2DModel's deleting destructor: drops its images and frees its textures in the visual
 * context, hands its objects back to the igPsx2VisualContext, frees its buffers; then the
 * members' destructors (written out, as the compiler-generated destructor runs them). */
Layer2DModel *layer2d_model_delete(Layer2DModel *model, s32 flags) {
    s32 i;

    if (model) {
        {
            igPsx2VisualContext *cast;
            igVisualContext *current;

            for (i = 0; i < model->textureCount; i++) {
                model->images[i] = NULL;
                g_scene->context->freeTexture(model->textures[i]);
            }
            current = g_scene->context;
            if (current != NULL && ig_object_is_of_type(current, igPsx2VisualContext::_Meta)) {
                cast = (igPsx2VisualContext *)current;
            } else {
                cast = NULL;
            }
            igRef<igPsx2VisualContext> context = cast;
            if (model->objectList) {
                for (i = 0; i < model->objectCount; i++) {
                    func_001B3A40(context, model->objects[i]);
                }
                model->objectList = NULL;
                if (model->objects) {
                    if (model->objects) {
                        func_0014F610(model->objects);
                    }
                    model->objects = NULL;
                }
            }
            if (model->records) {
                if (model->records) {
                    func_0014F610(model->records);
                }
                model->records = NULL;
            }
        }
        model->objectList.~igRef();
        __destroy_arr(model->images, (void *)func_00105460, 4, 4);
        if ((s16)flags > 0) {
            func_0014F780(model);
        }
    }
    return model;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_model_delete);
#endif

#ifdef NON_MATCHING
/* Passes each of the model's textures to the renderer's visual context (slot 0x214). */
void layer2d_model_prefix_textures(Layer2DModel *model, s32 arg1) {
    igVisualContext *context = g_scene->context;
    s32 i;

    for (i = 0; i < model->textureCount; i++) {
        context->vfunc214(model->textures[i], arg1, arg1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_model_prefix_textures);
#endif

#ifdef NON_MATCHING
/* Layer2DUnit's constructor: on model `model` with `flags`, white-grey channels, no parent. */
Layer2DUnit *layer2d_unit_init(Layer2DUnit *unit, s32 model, u32 flags) {
    s32 i;

    for (i = 0; i < 4; i++) {
        unit->channels[i].color.r = 0xCD;
        unit->channels[i].color.g = 0xCD;
        unit->channels[i].color.b = 0xCD;
        unit->channels[i].color.a = 0x80;
        unit->channels[i].bits = 0;
        unit->channels[i].parent = NULL;
    }
    unit->model = model;
    unit->flags = flags;
    unit->layer = 0;
    unit->record = 0;
    unit->spriteId = 0;
    unit->scrollU = 0.0f;
    unit->scrollV = 0.0f;
    unit->offset.x = 1.0f;
    unit->offset.y = 1.0f;
    unit->hasBlock = 0;
    unit->self = unit;
    unit->key = -1;
    for (i = 0; i < 4; i++) {
        unit->channels[i].color.r = 0xCD;
        unit->channels[i].color.g = 0xCD;
        unit->channels[i].color.b = 0xCD;
        unit->channels[i].color.a = 0x80;
        unit->channels[i].bits = 0;
        unit->channels[i].parent = NULL;
    }
    xform_reset(unit);
    unit->pos.z = 318.0f;
    unit->parent = NULL;
    return unit;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_init);
#endif

#ifdef NON_MATCHING
/* Layer2DUnit's copy constructor: the other unit's model, flags (bits 3-7 and 16-30), layer, key,
 * scroll, offset, colours, pose, change bits (marked changed) and parent. */
Layer2DUnit *layer2d_unit_copy(Layer2DUnit *unit, Layer2DUnit *other) {
    s32 i;

    for (i = 0; i < 4; i++) {
        unit->channels[i].color.r = 0xCD;
        unit->channels[i].color.g = 0xCD;
        unit->channels[i].color.b = 0xCD;
        unit->channels[i].color.a = 0x80;
        unit->channels[i].bits = 0;
        unit->channels[i].parent = NULL;
    }
    unit->flags = other->flags & 0x7FFF00F8;
    unit->layer = other->layer;
    unit->hasBlock = 0;
    unit->self = unit;
    unit->key = -1;
    store_s32(&unit->key, other->key);
    unit->model = other->model;
    unit->record = other->record;
    unit->spriteId = other->spriteId;
    /* The game loads and stores this byte twice (probably two members or views at 0xD8). */
    unit->type = other->type;
    unit->scrollU = other->scrollU;
    unit->scrollV = other->scrollV;
    unit->offset.x = other->offset.x;
    unit->offset.y = other->offset.y;
    unit->channels[0].color.r = other->channels[0].color.r;
    unit->channels[0].color.g = other->channels[0].color.g;
    unit->channels[0].color.b = other->channels[0].color.b;
    unit->channels[0].color.a = other->channels[0].color.a;
    unit->channels[0].bits |= 1;
    unit->channels[1].color.r = other->channels[1].color.r;
    unit->channels[1].color.g = other->channels[1].color.g;
    unit->channels[1].color.b = other->channels[1].color.b;
    unit->channels[1].color.a = other->channels[1].color.a;
    unit->channels[1].bits |= 1;
    unit->channels[2].color.r = other->channels[2].color.r;
    unit->channels[2].color.g = other->channels[2].color.g;
    unit->channels[2].color.b = other->channels[2].color.b;
    unit->channels[2].color.a = other->channels[2].color.a;
    unit->channels[2].bits |= 1;
    unit->channels[3].color.r = other->channels[3].color.r;
    unit->channels[3].color.g = other->channels[3].color.g;
    unit->channels[3].color.b = other->channels[3].color.b;
    unit->channels[3].color.a = other->channels[3].color.a;
    unit->channels[3].bits |= 1;
    xform_reset(unit);
    unit->pos.z = 318.0f;
    unit->parent = NULL;
    unit->pos.x = other->pos.x;
    unit->pos.y = other->pos.y;
    unit->pos.z = other->pos.z;
    unit->pos.w = other->pos.w;
    unit->rot.x = other->rot.x;
    unit->rot.y = other->rot.y;
    unit->rot.z = other->rot.z;
    unit->rot.w = other->rot.w;
    unit->scale.x = other->scale.x;
    unit->scale.y = other->scale.y;
    unit->scale.z = other->scale.z;
    unit->scale.w = other->scale.w;
    unit->dirty = other->dirty;
    unit->dirty |= 3;
    unit->parent = other->parent;
    return unit;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_copy);
#endif

/* Layer2DUnit's deleting destructor. */
Layer2DUnit *layer2d_unit_delete(Layer2DUnit *unit, s32 flags) {
    if (unit) {
        xform_move_to(unit, &unit->pos, 0, 0);
        xform_scale_to(unit, &unit->scale, 0, 0);
        anim_stop_in_range((u32)unit, (u32)&unit->block);
        if ((s16)flags > 0) {
            func_0014F780(unit);
        }
    }
    return unit;
}

/* Switches the unit to model `model`: releases the old one and takes a reference to the new. */
void layer2d_unit_set_model(Layer2DUnit *unit, u16 model) {
    Layer2DModel *m;

    layer2d_model_release(g_layer2d, unit->model);
    unit->model = model;
    m = g_layer2d->models[unit->model];
    m->refs++;
    m->flags &= ~0xE000;
}

/* Returns the texture handle the unit's sprite record draws from (the model's handle at
 * 0x30 for the record's value index). */
s32 layer2d_unit_get_texture(Layer2DUnit *unit) {
    Layer2DModel *model = g_layer2d->models[unit->model];
    SpriteRecord *record = &model->records[unit->record];

    return model->textures[record->index];
}

#ifdef NON_MATCHING
/* Sets (mode > 0), clears (mode 0) or keeps (mode < 0) the unit's flag bits 16-30 in `bits`,
 * then applies the changed visibility bits. */
void layer2d_unit_set_flags(Layer2DUnit *unit, u32 bits, s32 mode) {
    if (mode < 0) {
        unit->flags = (u64)unit->flags;
    } else if (mode != 0) {
        unit->flags |= bits & 0x7FFF0000;
    } else {
        unit->flags &= ~bits | 0x8000FFFF;
    }
    if (bits & 0x10000) {
        xform_mirror_x(unit, unit->flags & 0x10000);
    }
    if (bits & 0x20000) {
        xform_mirror_y(unit, unit->flags & 0x20000);
    }
    if (bits & 0xF30000) {
        unit->dirty |= 3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_set_flags);
#endif

#ifdef NON_MATCHING
/* Updates a unit for the frame: -1 when it is waiting on anim_find_in_range, 0 when hidden, else
 * rebuilds it and latches its change bits. */
s32 layer2d_unit_update(Layer2DUnit *unit) {
    if ((unit->flags & 0x4000000) && !anim_find_in_range((u32)unit, (u32)&unit->block)) {
        return -1;
    }
    if (!(unit->flags & 0x80)) {
        return 0;
    }
    layer2d_unit_rebuild(unit);
    unit->dirty = (unit->dirty & 3) ? unit->dirty | 8 : unit->dirty & ~8;
    unit->dirty &= ~3;
    unit->channels[0].bits = (unit->channels[0].bits & 1) ? unit->channels[0].bits | 2 : unit->channels[0].bits & 2;
    unit->channels[0].bits &= ~1;
    unit->channels[1].bits = (unit->channels[1].bits & 1) ? unit->channels[1].bits | 2 : unit->channels[1].bits & 2;
    unit->channels[1].bits &= ~1;
    unit->channels[2].bits = (unit->channels[2].bits & 1) ? unit->channels[2].bits | 2 : unit->channels[2].bits & 2;
    unit->channels[2].bits &= ~1;
    unit->channels[3].bits = (unit->channels[3].bits & 1) ? unit->channels[3].bits | 2 : unit->channels[3].bits & 2;
    unit->channels[3].bits &= ~1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_update);
#endif

#ifdef NON_MATCHING
/* Rebuilds the unit's corners when it or a parent changed: the record's corners, aligned by
 * flag bits 20-23, through the unit's matrix (times its parents' with z dropped), less half
 * a pixel. */
void layer2d_unit_rebuild(Layer2DUnit *unit) {
    s32 dirty;

    if (unit->parent) {
        dirty = layer2d_unit_changed_self(unit) || layer2d_unit_changed(unit->parent);
    } else {
        dirty = layer2d_unit_changed_self(unit);
    }
    if (dirty) {
        UnkLayerVec4 *row;
        UnkLayerVec4 t;
        igMatrix44f world;
        igMatrix44f unused;

        xform_build_matrix(unit, &world);
        if (unit->parent) {
            /* The game calls __ct__11igMatrix44fFv here, Alchemy's out-of-line copy of this
             * constructor (it calls func_001D9A20 and returns the matrix). */
            igMatrix44f parent;

            layer2d_unit_world_matrix(unit->parent, &parent);
            world.m[3][2] = 0.0f;
            layer2d_matrix_mul(&world, &parent);
        }
        sprite_record_get_corners(&g_layer2d->models[unit->model]->records[unit->record], unit->corners,
                      (unit->flags & 0x300000) >> 20, (unit->flags & 0xC00000) >> 22);
        row = (UnkLayerVec4 *)world.m[3];
        t.x = row->x - 0.5f;
        t.y = row->y - 0.5f;
        t.z = row->z;
        t.w = row->w;
        row->x = t.x;
        row->y = t.y;
        row->z = t.z;
        row->w = t.w;
        func_001DB8C0(&world, unit->corners, unit->corners, 4);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_rebuild);
#endif

/* m = m * other. */
inline void layer2d_matrix_mul(igMatrix44f *m, igMatrix44f *other) {
    func_001D9B90(m, m, other);
}

/* The unit's matrix times its parent's world matrix, the unit's translation z dropped first. */
inline void layer2d_unit_world_matrix(Layer2DUnit *unit, igMatrix44f *out) {
    xform_build_matrix(unit, out);
    if (unit->parent) {
        igMatrix44f parent;

        layer2d_unit_world_matrix(unit->parent, &parent);
        out->m[3][2] = 0.0f;
        layer2d_matrix_mul(out, &parent);
    }
}

#ifdef NON_MATCHING
/* Whether the unit or one of its parents changed. */
s32 layer2d_unit_changed(Layer2DUnit *unit) {
    if (unit->parent) {
        return layer2d_unit_changed_self(unit) || layer2d_unit_changed(unit->parent);
    }
    return layer2d_unit_changed_self(unit);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_changed);
#endif

/* The unit's own change bits (0, 1 and 3). */
s32 layer2d_unit_changed_self(Layer2DUnit *unit) {
    return unit->dirty & 0xB;
}

#ifdef NON_MATCHING
/* Sets a unit up: layer (0-63), record of its model (clamped), position, scale and flags. */
void layer2d_unit_setup(Layer2DUnit *unit, s32 layer, s32 record, s32 x, s32 y, s32 sx, s32 sy, u32 flags) {
    Layer2DModel *model;
    UnkLayerVec4 pos;

    if (layer < 0) {
        layer = 0;
    }
    if (layer >= 0x40) {
        layer = 0x3F;
    }
    unit->layer = layer;
    model = g_layer2d->models[unit->model];
    if (record >= model->recordCount) {
        record = model->recordCount - 1;
    }
    if (record < 0) {
        record = 0;
    }
    unit->record = record;
    unit->spriteId = model->records[record].id;
    unit->texture = g_layer2d->models[unit->model]->textures[g_layer2d->models[unit->model]->records[unit->record].index];
    unit->flags = flags | 0x88;
    pos.x = x;
    pos.y = y;
    pos.z = 318.0f;
    pos.w = 1.0f;
    xform_move_to(unit, &pos, 0, 0);
    layer2d_unit_set_scale(unit, sx, sy);
    unit->dirty |= 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_setup);
#endif

/* Sets the unit's scale in 1/256ths. */
void layer2d_unit_set_scale(Layer2DUnit *unit, s32 sx, s32 sy) {
    UnkLayerVec4 scale;

    scale.x = sx / 256.0f;
    scale.y = sy / 256.0f;
    scale.z = 1.0f;
    scale.w = 1.0f;
    xform_scale_to(unit, &scale, 0, 0);
    xform_mirror_x(unit, unit->flags & 0x10000);
    xform_mirror_y(unit, unit->flags & 0x20000);
    unit->dirty |= 3;
}

/* Sets one of the unit's channels, or all four when `channel` is negative. */
void layer2d_unit_set_color(Layer2DUnit *unit, s32 channel, UnkRGBA *color, s32 arg3, s32 arg4) {
    if (channel < 0) {
        colornode4_set_color(unit->channels, color, arg3, arg4);
    } else {
        colornode_set_color(&unit->channels[channel], color, arg3, arg4);
    }
}

/* Sets the alpha of one channel's colour, or of all four when `channel` is negative. */
void layer2d_unit_set_alpha(Layer2DUnit *unit, s32 channel, u8 alpha, s32 arg3, s32 arg4) {
    if (channel < 0) {
        UnkRGBA colors[4];
        s32 i;

        for (i = 0; i < 4; i++) {
            colors[i].r = unit->channels[i].color.r;
            colors[i].g = unit->channels[i].color.g;
            colors[i].b = unit->channels[i].color.b;
            colors[i].a = unit->channels[i].color.a;
            colors[i].a = alpha;
        }
        colornode4_set_colors(unit->channels, colors, arg3, arg4);
    } else {
        UnkRGBA color;

        color.r = unit->channels[channel].color.r;
        color.g = unit->channels[channel].color.g;
        color.b = unit->channels[channel].color.b;
        color.a = unit->channels[channel].color.a;
        color.a = alpha;
        colornode_set_color(&unit->channels[channel], &color, arg3, arg4);
    }
}

/* Sets the unit's sprite id to `value`, or to its record's id when `value` is negative
 * (layer2d_sort_units and the renderer's batching in game_31DE60 compare it). */
void layer2d_unit_set_sprite_id(Layer2DUnit *unit, s32 value) {
    if (value < 0) {
        value = g_layer2d->models[unit->model]->records[unit->record].id;
    }
    unit->spriteId = value;
}

/* Animates the unit's u scroll towards `target`, kept in [0, 1]. */
void layer2d_unit_scroll_u(Layer2DUnit *unit, s32 arg1, s32 arg2, f32 target) {
    anim_value_start(&unit->scrollU, &target, arg1, 7, arg2);
    anim_set_callback(&unit->scrollU, layer2d_scroll_clamp, unit);
    while (unit->scrollU < 0.0f) {
        unit->scrollU += 1.0f;
    }
    while (unit->scrollU > 1.0f) {
        unit->scrollU -= 1.0f;
    }
}

/* Animates the unit's v scroll towards `target`, kept in [0, 1]. */
void layer2d_unit_scroll_v(Layer2DUnit *unit, s32 arg1, s32 arg2, f32 target) {
    anim_value_start(&unit->scrollV, &target, arg1, 7, arg2);
    anim_set_callback(&unit->scrollV, layer2d_scroll_clamp, unit);
    while (unit->scrollV < 0.0f) {
        unit->scrollV += 1.0f;
    }
    while (unit->scrollV > 1.0f) {
        unit->scrollV -= 1.0f;
    }
}

/* Moves the unit's offset to `offset` now, or animates it there over `frames` frames; the low
 * byte of `packed` is a count less one, the high bits a mode (as track_set_alpha). */
void layer2d_unit_move_offset(Layer2DUnit *unit, UnkLayerVec2 offset, s32 frames, s32 packed) {
    u32 mode;
    s32 count;

    count = (packed & 0xFF) + 1;
    mode = (packed >> 8) & 0xFFFFFF;

    if (!(mode & 0x1028)) {
        anim_stop_in_range((u32)&unit->offset.x, (u32)&unit->texture);
    }
    if (frames == 0) {
        unit->offset.x = offset.x;
        unit->offset.y = offset.y;
    } else {
        anim_start((u32)&unit->offset.x, 0, (u32)&unit->offset.x, (u32)&offset.x, 7, count, mode, frames);
        anim_start((u32)&unit->offset.y, 0, (u32)&unit->offset.y, (u32)&offset.y, 7, count, mode | 0x8000, frames);
    }
}

/* Animates the unit's x offset towards `target`. */
void layer2d_unit_move_offset_x(Layer2DUnit *unit, s32 arg1, s32 arg2, f32 target) {
    anim_value_start(&unit->offset.x, &target, arg1, 7, arg2);
}

/* Animates the unit's y offset towards `target`. */
void layer2d_unit_move_offset_y(Layer2DUnit *unit, s32 arg1, s32 arg2, f32 target) {
    anim_value_start(&unit->offset.y, &target, arg1, 7, arg2);
}

/* Rebuilds the unit and copies out its four corners. */
void layer2d_unit_get_corners(Layer2DUnit *unit, UnkLayerVec4 *out) {
    layer2d_unit_rebuild(unit);
    out[0].x = unit->corners[0].x;
    out[0].y = unit->corners[0].y;
    out[0].z = unit->corners[0].z;
    out[0].w = unit->corners[0].w;
    out[1].x = unit->corners[1].x;
    out[1].y = unit->corners[1].y;
    out[1].z = unit->corners[1].z;
    out[1].w = unit->corners[1].w;
    out[2].x = unit->corners[2].x;
    out[2].y = unit->corners[2].y;
    out[2].z = unit->corners[2].z;
    out[2].w = unit->corners[2].w;
    out[3].x = unit->corners[3].x;
    out[3].y = unit->corners[3].y;
    out[3].z = unit->corners[3].z;
    out[3].w = unit->corners[3].w;
}

#ifdef NON_MATCHING
/* The unit's record corners through its matrix, less half a pixel. */
void layer2d_unit_record_corners(Layer2DUnit *unit, UnkLayerVec4 *out) {
    Layer2DModel *model;
    UnkLayerVec4 *row;
    UnkLayerVec4 t;
    s32 i;
    igMatrix44f world;

    xform_build_matrix(unit, &world);
    model = g_layer2d->models[unit->model];
    for (i = 0; i < 4; i++) {
        out[i].x = model->records[unit->record].pos[i].x;
        out[i].y = model->records[unit->record].pos[i].y;
        out[i].z = model->records[unit->record].pos[i].z;
        out[i].w = model->records[unit->record].pos[i].w;
    }
    row = (UnkLayerVec4 *)world.m[3];
    t.x = row->x - 0.5f;
    t.y = row->y - 0.5f;
    t.z = row->z;
    t.w = row->w;
    row->x = t.x;
    row->y = t.y;
    row->z = t.z;
    row->w = t.w;
    func_001DB8C0(&world, out, out, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_record_corners);
#endif

#ifdef NON_MATCHING
/* The mean alpha of one channel, or of all four when `channel` is out of range (the count
 * starts at one). */
u8 layer2d_unit_get_alpha(Layer2DUnit *unit, s32 channel) {
    UnkRGBA color;
    s32 first = (channel >= 0 && channel < 4) ? channel : 0;
    s32 last = (channel >= 0 && channel < 4) ? channel : 3;
    u32 sum = 0;
    u32 count = 1;
    s32 i;

    for (i = first; i <= last; i++) {
        colornode_get_color(&unit->channels[i], &color);
        sum += unit->channels[i].color.a;
        count++;
    }
    return sum / count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_get_alpha);
#endif

/* Shows the unit (flag 0x8) when `on` is set, else hides it. */
void layer2d_unit_show(Layer2DUnit *unit, s32 on) {
    if (on) {
        unit->flags |= 8;
    } else {
        unit->flags &= ~8;
    }
}

/* Parents the unit to the unit of battle object `type` (g_battle_mgr->objs): stores the
 * type at 0xD8 and sets flag bits 4-6 to 2 (their meaning is not known). */
void layer2d_unit_attach_obj(Layer2DUnit *unit, u8 type) {
    unit->flags &= ~0x70;
    unit->flags |= 0x20;
    unit->type = type;
    unit->parent = (Layer2DUnit *)g_battle_mgr->objs[type]->unit;
}

/* The scroll animations' callback: keeps the value in [0, 1]. */
void layer2d_scroll_clamp(UnkAnimRef *anim, Layer2DUnit *unit) {
    f32 *value = anim->value;

    while (*value < 0.0f) {
        *value += 1.0f;
    }
    while (*value > 1.0f) {
        *value -= 1.0f;
    }
}

#ifdef NON_MATCHING
/* Layer2D's constructor: no units, no models. */
Layer2D *layer2d_init(Layer2D *set) {
    s32 i;

    set->count = 0;
    for (i = 0; i < 0x500; i++) {
        set->units[i] = NULL;
    }
    for (i = 0; i < 0x140; i++) {
        set->models[i] = NULL;
    }
    return set;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_init);
#endif

/* Layer2D's deleting destructor: frees every unit and model. */
Layer2D *layer2d_delete(Layer2D *set, s32 flags) {
    s32 i;

    if (set) {
        for (i = 0; i < 0x500; i++) {
            if (set->units[i] != NULL) {
                layer2d_unit_free(set, i);
            }
        }
        for (i = 0; i < 0x140; i++) {
            if (set->models[i] != NULL) {
                layer2d_model_delete(set->models[i], 1);
            }
        }
        if ((s16)flags > 0) {
            func_0014F780(set);
        }
    }
    return set;
}

/* Whether a model is marked for release (state 0x2000). */
s32 layer2d_model_release_pending(Layer2D *set) {
    s32 i;

    for (i = 0; i < 0x140; i++) {
        if (set->models[i] != NULL && (set->models[i]->flags & 0x2000)) {
            return 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
/* Drops a reference to model `index` of the set: returns -1 for no model, 0 once it is marked
 * for release (state 0x2000), 1 when it is still used or was freed (states above 0x4000). */
inline s32 layer2d_model_release(Layer2D *set, s32 index) {
    if (index < 0x140) {
        Layer2DModel **slot = &set->models[index];

        if (*slot != NULL) {
            u32 state;

            if (!((*slot)->flags & 0xE000)) {
                (*slot)->refs--;
            }
            if ((*slot)->refs > 0) {
                return 1;
            }
            state = (*slot)->flags & 0xE000;
            if (state == 0) {
                (*slot)->flags |= 0x2000;
                return 0;
            }
            if (state > 0x4000) {
                layer2d_model_delete(*slot, 1);
                *slot = NULL;
                return 1;
            }
            return 1;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_model_release);
#endif

#ifdef NON_MATCHING
/* Creates unit `index` on the model whose key is `*key`, loading the model from `data` into a
 * free slot when none has it; 1 when the unit exists or nothing could be made, else 0. */
s32 layer2d_unit_create(Layer2D *set, s32 index, s32 *key, u8 *data, u32 flags) {
    Layer2DUnit **slot = &set->units[index];
    Layer2DUnit *unit;
    Layer2DModel *model;
    s32 i;

    if (*slot != NULL) {
        return 1;
    }
    for (i = 0; i < 0x140; i++) {
        if (set->models[i] != NULL && set->models[i]->key == *key && set->models[i]->key != -1) {
            break;
        }
    }
    if (i == 0x140) {
        for (i = 0; i < 0x140; i++) {
            if (set->models[i] == NULL) {
                break;
            }
        }
        if (i >= 0x140 || data == NULL) {
            return 1;
        }
        model = (Layer2DModel *)operator_new(0x58);
        if (model) {
            model = layer2d_model_init(model, data, key, flags);
        }
        set->models[i] = model;
    }
    unit = (Layer2DUnit *)operator_new(0xE0);
    if (unit) {
        layer2d_unit_init(unit, i, flags);
    }
    *slot = unit;
    (*slot)->block = NULL;
    model = set->models[i];
    model->refs++;
    model->flags &= ~0xE000;
    set->count++;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_create);
#endif

#ifdef NON_MATCHING
/* Frees unit `index` of the set and drops its model; -1 when there is no unit. */
s32 layer2d_unit_free(Layer2D *set, s32 index) {
    Layer2DUnit **slot = &set->units[index];
    Layer2DUnit *unit;
    s32 model;

    if (*slot != NULL) {
        layer2d_text_remove(index);
        if ((*slot)->block) {
            unit_wave_delete((*slot)->block, 1);
        }
        unit = *slot;
        model = unit->model;
        if (unit) {
            if (unit) {
                xform_move_to(unit, &unit->pos, 0, 0);
                xform_scale_to(unit, &unit->scale, 0, 0);
                anim_stop_in_range((u32)unit, (u32)&unit->block);
            }
            func_0014F780(unit);
        }
        *slot = NULL;
        layer2d_model_release(set, model);
        set->count--;
        return 1;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_unit_free);
#endif

#ifdef NON_MATCHING
/* The layer's frame: updates every unit, frees units being released (state above 0x4000) or
 * whose update failed, then frees the models being released. */
void layer2d_update(Layer2D *set) {
    s32 left = set->count;
    s32 i;

    for (i = 0; left != 0; i++) {
        Layer2DUnit *unit = set->units[i];

        if (unit != NULL) {
            u32 state = unit->flags & 0xE000;

            if (state > 0x4000) {
                layer2d_unit_free(set, i);
            } else if (state == 0 && layer2d_unit_update(unit) < 0) {
                layer2d_unit_free(set, i);
            }
            left--;
        }
    }
    for (i = 0; i < 0x140; i++) {
        if (set->models[i] != NULL && (set->models[i]->flags & 0xE000) > 0x4000) {
            layer2d_model_release(set, i);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_update);
#endif

#ifdef NON_MATCHING
/* Bubble-sorts `count` units: by model, then key (0x38), then for one model by sprite id
 * and flag bits 28-30. */
void layer2d_sort_units(Layer2D *set, Layer2DUnit **units, s32 count) {
    s32 limit = count - 1;
    s32 passes = limit;
    s32 last;
    s32 swap;
    s32 i;

    if (limit > 0) {
        do {
            last = 0;
            for (i = 0; i < limit; i++) {
                Layer2DUnit *a = units[i];
                Layer2DUnit *b = units[i + 1];

                swap = 0;
                if (b->model < a->model || b->key < a->key) {
                    swap = 1;
                } else if (a->model == b->model) {
                    if (b->spriteId < a->spriteId) {
                        swap = 1;
                    } else if ((b->flags & 0x60000000) < (a->flags & 0x60000000)) {
                        swap = 1;
                    } else if ((b->flags & 0x10000000) < (a->flags & 0x10000000)) {
                        swap = 1;
                    }
                }
                if (swap) {
                    units[i] = b;
                    units[i + 1] = a;
                    last = i + 1;
                }
            }
            limit = last;
        } while (--passes > 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_sort_units);
#endif

#ifdef NON_MATCHING
/* Hands every shown unit (flag 8, state 0, a non-zero scale, flag 27 clear) to the renderer's
 * layer list. */
void layer2d_draw(Layer2D *set) {
    s32 left = set->count;
    s32 i;

    for (i = 0; left != 0; i++) {
        Layer2DUnit *unit = set->units[i];

        if (unit != NULL) {
            if ((unit->flags & 8) && !(unit->flags & 0xE000) && unit->scale.x != 0.0f &&
                unit->scale.y != 0.0f && !(unit->flags & 0x8000000)) {
                scene_list_push(g_scene, unit->layer, &unit->key);
            }
            left--;
        }
    }
    set->vertexBase = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", layer2d_draw);
#endif
