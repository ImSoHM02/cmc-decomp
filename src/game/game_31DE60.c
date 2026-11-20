#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igPrimLengthArray.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igFrustCullTraversal.h"
#include "alchemy/igLongTimer.h"
#include "alchemy/igAlphaStateAttr.h"
#include "alchemy/igAlphaFunctionAttr.h"
#include "alchemy/igTextureStateAttr.h"
#include "game/anim.h"
#include "game/layer2d.h"

/* The 2D scene renderer. It holds the 2D layer g_layer2d (game/layer2d.h): creating it,
 * drawing its units in batches, and the units' animated values and colour channels; then the
 * scene object g_scene: its eight screen lights (coloured rectangles drawn as quads), its draw
 * commands and their 64 lists, its cull traversals, the clear colour and blend modes, and the
 * screen sprites. Compiled as C++ (configure.py), so functions that keep their
 * func_XXXXXXXX names are declared extern "C". */

/* A light (0x2C bytes; eight in UnkScene from 0x18478, the last one the ambient light). */
typedef struct UnkLight {
    /* 0x00 */ s32 rect[4]; /* bottom, top, right, left */
    /* 0x10 */ UnkRGBA colors[4];
    /* 0x20 */ u32 flags;
    /* 0x24 */ u32 list; /* the draw list of its quad, 0-63 */
    /* 0x28 */ s32 pass; /* the light pass its quad is drawn in (draw command 0x00), -1 none */
} UnkLight;

typedef struct UnkLightSet {
    /* 0x000 */ UnkLight lights[8];
    /* 0x160 */ union {
        u32 flags; /* bits 0-7 the lights that are on, 0x10000 animating */
        u8 on;
    };
} UnkLightSet;

/* The scene's double-buffered vertex arrays (UnkScene 0x18448; its destructor destroys the
 * members in reverse order, the two arrays with their element types' destructors). */
typedef struct UnkVertexBuffers {
    /* 0x00 */ igRef<igPrimLengthArray> arrays1[2]; /* the strip lengths (visual context slot 0xF4) */
    /* 0x08 */ igRef<igVertexArray> arrays0[2];
    /* 0x10 */ igRef<igVertexArray> vertices;
} UnkVertexBuffers;

/* A draw command (0x30 bytes; UnkScene keeps them from 0x43C, scene_add_quad makes one,
 * scene_draw_command draws one). */
typedef struct DrawCommand {
    /* 0x00 */ s32 index; /* the light, or -1 */
    /* 0x04 */ struct DrawCommand *next;
    /* 0x08 */ s32 type;
    /* 0x0C */ void *user;
    /* 0x10 */ s32 prim; /* the primitive kind (4 for quads, two triangles of a strip) in the low half, else in the high half */
    /* 0x14 */ u16 firstVertex;
    /* 0x16 */ u16 primCount;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u32 flags;
    /* 0x20 */ s32 texture;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 (*callback)(struct DrawCommand *state);
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ char pad2D[3];
} DrawCommand;

/* The attribute state an UnkAttr points to (0x0C flags, 0x4C mode). */
typedef struct UnkAttrState {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u32 flags;
    /* 0x10 */ char pad10[0x3C];
    /* 0x4C */ s32 mode;
} UnkAttrState;

/* A view of the scene's 11 igFrustCullTraversal objects (UnkScene 0xC8). */
class UnkAttr : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual void vfunc64();
    virtual void vfunc68(igVisualContext *context);
    /* 0x08 */ char pad08[0x3C];
    /* 0x44 */ UnkAttrState *state;
    /* 0x48 */ char pad48[0x9C];
    /* 0xE4 */ u32 flagsE4;
};

/* The scene object g_scene (size unknown; offsets above 0x18000). */
extern "C" void func_0014F780(void *p);

typedef struct UnkScene {
    /* 0x00000 */ igMatrix44f matrix00;
    /* 0x00040 */ igMatrix44f matrix40;
    /* 0x00080 */ f32 unk80[4];
    /* 0x00090 */ igObjectRef ref90;
    /* 0x00094 */ igRef<igVisualContext> renderer;
    /* 0x00098 */ igLongTimer *obj98;
    /* 0x0009C */ igRef<igAttrSet> attrSets[11];
    /* 0x000C8 */ igRef<UnkAttr> attrs[11];
    /* 0x000F4 */ s32 unkF4;
    /* 0x000F8 */ s32 unkF8[11];
    /* 0x00124 */ igObjectRef ref124;
    /* 0x00128 */ igObjectRef ref128;
    /* 0x0012C */ igRef<igAlphaFunctionAttr> unk12C;
    /* 0x00130 */ igRef<igAlphaStateAttr> unk130;
    /* 0x00134 */ igRef<igTextureStateAttr> unk134;
    /* 0x00138 */ u8 unk138;
    /* 0x00139 */ char pad00139[3];
    /* 0x0013C */ DrawCommand *others[64];
    /* 0x0023C */ DrawCommand *heads[64];
    /* 0x0033C */ DrawCommand *tails[64];
    /* 0x0043C */ DrawCommand cmds[0x800];
    /* 0x1843C */ u16 cmdCount;
    /* 0x1843E */ char pad1843E[2];
    /* 0x18440 */ igRef<igPrimLengthArray> vertices1;
    /* 0x18444 */ u16 count1;
    /* 0x18446 */ char pad18446[2];
    /* 0x18448 */ UnkVertexBuffers buffers;
    /* 0x1845C */ u16 buffer;
    /* 0x1845E */ u16 vertexCount;
    /* 0x18460 */ igRef<igVertexArray> screenVertices;
    /* 0x18464 */ u16 lightMask;
    /* 0x18466 */ char pad18466[2];
    /* 0x18468 */ u32 flags18468; /* bit 31: the clear colour is animating */
    /* 0x1846C */ UnkRGBA clear;
    /* 0x18470 */ s32 unk18470;
    /* 0x18474 */ s32 unk18474;
    /* 0x18478 */ UnkLightSet lights;
    UnkScene(); /* 0x320A10, called by game_systems_create and scene_objects_create */ /* hand: rename48 */
    ~UnkScene(); /* 0x321470 */
    static void operator delete(void *object) { func_0014F780(object); }
} UnkScene;

/* A screen sprite (sprite_init constructs, sprite_delete deletes): a quad of four vec4
 * corners at 0x38, its size at 0x88, two members at 0xA0 (destructor func_00106D50). */
typedef struct UnkVec4f {
    f32 x, y, z, w;
} UnkVec4f;

typedef struct UnkSprite {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char pad0C[0x28];
    /* 0x34 */ s32 unk34;
    /* 0x38 */ UnkVec4f corners[4];
    /* 0x78 */ UnkVec4f center;
    /* 0x88 */ u16 width;
    /* 0x8A */ u16 height;
    /* 0x8C */ u16 texWidth;
    /* 0x8E */ u16 texHeight;
    /* 0x90 */ UnkRGBA colors[4];
    /* 0xA0 */ igRef<igVertexArray> refs[2];
    /* 0xA8 */ u16 unkA8;
    /* 0xAA */ char padAA[2];
    /* 0xAC */ s32 unkAC;
} UnkSprite;

/* The global at g_pool_set: the memory pool new scene objects come from at 0x44. */
typedef struct UnkPoolHolder {
    /* 0x00 */ char pad00[0x44];
    /* 0x44 */ igMemoryPool *pool;
} UnkPoolHolder;

/* One counted reference (func_003213D0 is its deleting destructor). */
typedef struct UnkRefHolder {
    igObjectRef ref;
} UnkRefHolder;

typedef struct UnkSlot4 {
    /* 0x00 */ s32 value;
} UnkSlot4;

extern "C" {

extern UnkScene *g_scene;
igObject *app_get_window(void);
igObject *func_002A8E10(void);
void func_001DAA00(igMatrix44f *matrix, f32 left, f32 right, f32 bottom, f32 top, f32 nearVal, f32 farVal);
void func_001DA0B0(igMatrix44f *matrix, const igVec3f *translation);
void layer2d_draw_unit_batch(Layer2D *mgr, Layer2DUnit **units, u16 base, u16 first, s32 count);
}

/* Whether two units need separate draw batches (their 0xD4, 0xC2, 0x38 or flag bits 28-30
 * differ); inlined in layer2d_draw_units. */
static inline bool UnkUnit_newBatch(Layer2DUnit *a, Layer2DUnit *b) {
    if (a->texture == b->texture) {
        if (a->spriteId == b->spriteId && a->key == b->key) {
            if (((a->flags ^ b->flags) & 0x70000000) == 0) {
                return false;
            }
        }
        return true;
    }
    return true;
}

/* Takes `count` vertices from the scene's vertex counter and returns the first (both of
 * layer2d_draw_units's batch calls). */
static inline u16 UnkScene_takeVertices(u16 count) {
    u16 *counter = &g_scene->vertexCount;
    u16 first = *counter;
    *counter = first + count;
    return first;
}

extern "C" {
extern u32 g_scene_blend_bits;
extern UnkPoolHolder *g_pool_set;
void __dl__FPv(void *p);
s32 ig_object_is_of_type(igObject *object, igMetaObject *meta);
void func_001B3F80(igObject *context, s32 arg);
void scene_set_blend_mode(UnkScene *scene, u32 bits);
s32 next_power_of_two(s32 n);
void func_002AFD20(void *pose);
void *mem_alloc_zeroed(void *owner, s32 arg1, u32 size, s32 align);
void func_0014F610(void *p);
void image2d_draw(void *object);
void anim2d_draw(void *object);
void layer2d_draw_wave_unit(Layer2DUnit *unit);

void func_00161B00(void *list, void *item);
void func_00213830(UnkAttr *attr, f32 value);
void func_00213880(UnkAttr *attr, f32 value);
void func_001EA350(void);
void func_0010A3D0(void);
/* __dt__17igRef<9igAttrSet>Fv (0x227E90, alchemy_1DDC30's copy); C can't spell the name. */
void func_00227E90(void);
void __construct_array(void *array, void (*ctor)(void), void (*dtor)(void), u32 size, u32 count);
void func_002AFC10(UnkRGBA *color, s32 arg1, s32 arg2, s32 arg3);
void __destroy_arr(void *array, void (*dtor)(void), u32 size, u32 count);
void func_00106D50(void);
void func_001C3BE0(igObject *context, s32 arg1, s32 arg2);
void sprite_reset(struct UnkSprite *sprite, s32 arg);
extern char D_00441A60[];
void vtx_write_rect(void *vertices, u16 start, f32 *rect, UnkRGBA *colors, s32 arg, f32 z);
extern s32 D_004419E0[][2];
extern s32 D_004419E4[][2];
void func_001B8B80(void *attr, s32 arg);
void func_001B8B90(void *attr, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u32 g_traversal_masks[11];
void func_00214250(void *object, s32 arg);
void func_00214590(void *object, s32 arg);
s32 anim_find_value(void *value);
void scene_release_traversals(UnkScene *scene);
void scene_create_traversals(UnkScene *scene);
}

/* The object if it is an igPsx2VisualContext, else NULL. */
static inline igObject *UnkScene_psx2Context(igObject *object) {
    if (object && ig_object_is_of_type(object, igPsx2VisualContext::_Meta)) {
        return object;
    }
    return NULL;
}

extern "C" {

void *memcpy(void *dst, const void *src, u32 n);
void anim_stop_value(void *value);
s32 anim_find_in_range(u32 start, u32 end);
void light_set_color(s32 index, UnkRGBA *color, s32 frames, s32 packed);


void *memset(void *dst, int c, u32 n);
void *operator_new(u32 size);
void func_0014F780(void *p);
void anim_stop_in_range(u32 start, u32 end);
/* base and target are addresses passed as integers (the game sets a2 and a3 before a1). */
void anim_start(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);
void anim_set_callback(void *value, void (*callback)(void *, ColorChannel *), void *arg);

void layer2d_step_model_phases(Layer2D *mgr);
s32 layer2d_free_slot_below(Layer2D *mgr, s32 count);
void layer2d_create(void);
void layer2d_destroy(void);
UnkUnitBlock *layer2d_unit_new_wave(Layer2DUnit *unit);
UnkUnitBlock *unit_wave_init(UnkUnitBlock *block);
void unit_wave_set_shape(UnkUnitBlock *block, f32 x, f32 y, s32 arg1, s32 arg2, u32 flags);
void unit_wave_set_phase(UnkUnitBlock *block, f32 start, f32 target, u32 frames, s32 mode);
void colornode_mark_dirty(void *value, ColorChannel *node);
UnkRGBA *rgba_init(UnkRGBA *color);
void colornode4_mark_dirty(void *value, ColorChannel *nodes);
void light_set_rect(s32 index, s32 *value, s32 frames, s32 packed);
void light_set_alpha(s32 index, u8 alpha, s32 frames, s32 packed);
void light_set_blend(s32 index, u32 bits);
void light_set_list(s32 index, u32 value, s32 frames, u16 count);
void light_set_pass(s32 index, s32 value);
void scene_lights_update(void);
void scene_lights_draw(void);
void scene_lights_reset(void);
void scene_draw_command(DrawCommand *state);
UnkRefHolder *func_003213D0(UnkRefHolder *holder, s32 flags);
UnkSlot4 *func_00321450(UnkSlot4 *slot);
UnkSlot4 *func_00321460(UnkSlot4 *slot);
void scene_unbind_arrays(UnkScene *scene);
void scene_rebuild_traversals(UnkScene *scene);
void scene_traversal_set_mode1(UnkScene *scene, s32 index);
void scene_traversal_set_mode2(UnkScene *scene, s32 index);
void scene_traversals_reset(UnkScene *scene);
void scene_traversal_set_mode0(UnkScene *scene, s32 index);
void scene_apply_frame_state(UnkScene *scene);
void scene_attrset_add_node(UnkScene *scene, s32 index, s32 arg);
void scene_attrset_remove_node(UnkScene *scene, s32 index, s32 arg);
void scene_fade_clear_color(UnkScene *scene, UnkRGBA *target, s32 arg2, s32 arg4);
void scene_load_matrices(UnkScene *scene);
void scene_list_append(UnkScene *scene, s32 list, DrawCommand *cmd);
void scene_list_push(UnkScene *scene, s32 list, DrawCommand *cmd);
DrawCommand *scene_add_quad(UnkScene *scene, u32 list, s32 index, UnkRGBA *colors, u32 flags, f32 x, f32 y, f32 w, f32 h, f32 z);
void scene_draw_fullscreen_quad(UnkScene *scene, UnkRGBA *colors, f32 z);
UnkSprite *sprite_delete(UnkSprite *sprite, s32 flags);
void sprite_stop_and_reset(UnkSprite *sprite, s32 arg);
s32 sprite_multitex_callback(DrawCommand *state);
void sprite_set_size(UnkSprite *sprite, u32 width, u32 height);
Layer2DUnit *layer2d_find_unit_by_model_id(Layer2D *mgr, s32 id);
s32 layer2d_find_slot_by_model_id(Layer2D *mgr, s32 id);
void light_set_colors(s32 index, UnkRGBA *colors, s32 frames, s32 packed);
void sprite_animate_corner_color(UnkSprite *sprite, s32 corner, s32 arg2, s32 arg3, s32 arg4);
igRef<igVertexArray> scene_new_vertex_array(UnkScene *scene, u32 flags, s32 count);
UnkSprite *sprite_init(UnkSprite *sprite, s32 arg);
u16 scene_draw_light_lists(UnkScene *scene, s32 light);
void layer2d_draw_units(Layer2D *mgr, Layer2DUnit **units, s32 count, s32 sort);
void scene_draw_object_lists(UnkScene *scene);
/* unit prototypes end */

}

/* Steps each model's phase (flag bits 13-15) from 1 to 2 or from 2 to 3; other phases stay. */
#ifdef NON_MATCHING
void layer2d_step_model_phases(Layer2D *mgr) {
    s32 i;
    for (i = 0; i < 0x140; i++) {
        Layer2DModel *model = mgr->models[i];
        if (model) {
            u32 phase = model->flags & 0xE000;
            if (phase >= 0x2000 && phase <= 0x4000) {
                model->flags = (model->flags & ~0xE000) | ((model->flags + 0x2000) & 0xE000);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", layer2d_step_model_phases);
#endif

/* Draws `count` units (sorted first when `sort` is set) in batches: a new batch starts when
 * UnkUnit_newBatch says two neighbours differ, and each batch goes to layer2d_draw_unit_batch. */
#ifdef NON_MATCHING
void layer2d_draw_units(Layer2D *mgr, Layer2DUnit **units, s32 count, s32 sort) {
    igVisualContext *renderer;
    u16 base;
    Layer2DUnit *prev;
    s32 start;
    s32 i;
    if (sort) {
        layer2d_sort_units(mgr, units, count);
    }
    renderer = g_scene->renderer;
    renderer->vfuncE4(g_scene->buffers.vertices);
    base = mgr->vertexBase;
    prev = NULL;
    start = 0;
    for (i = 0; i < count; i++) {
        Layer2DUnit *unit = units[i];
        if (prev && UnkUnit_newBatch(prev, unit)) {
            layer2d_draw_unit_batch(mgr, &units[start], base, UnkScene_takeVertices((i - start) * 4), i - start);
            start = i;
        }
        prev = unit;
    }
    renderer->vfuncE4(g_scene->buffers.vertices);
    layer2d_draw_unit_batch(mgr, &units[start], base, UnkScene_takeVertices((i - start) * 4), i - start);
    mgr->vertexBase += count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", layer2d_draw_units);
#endif

/* Writes the vertices of one batch of units (from vertex `base`) and queues its draw command
 * through scene_list_append (asm only; read from its callers). */
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", layer2d_draw_unit_batch);

/* Returns the first unit whose model has the id `id`, or NULL. */
#ifdef NON_MATCHING
Layer2DUnit *layer2d_find_unit_by_model_id(Layer2D *mgr, s32 id) {
    Layer2D *units = g_layer2d;
    s32 i;
    for (i = 0; i < 0x500; i++) {
        Layer2DUnit *unit = mgr->units[i];
        if (unit && units->models[unit->model]->key == id) {
            return mgr->units[i];
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", layer2d_find_unit_by_model_id);
#endif

/* Returns the highest free unit slot below `count` (capped at 0x4FF), or -1. */
s32 layer2d_free_slot_below(Layer2D *mgr, s32 count) {
    s32 i;
    if (count > 0x500) {
        count = 0x4FF;
    }
    for (i = count - 1; i >= 0; i--) {
        if (mgr->units[i] == NULL) {
            return i;
        }
    }
    return -1;
}

/* Returns the highest free unit slot, or -1. */
s32 layer2d_free_slot(Layer2D *mgr) {
    s32 i;
    for (i = 0x4FF; i >= 0; i--) {
        if (mgr->units[i] == NULL) {
            return i;
        }
    }
    return -1;
}

/* Returns the slot of the first unit whose model has the id `id`, or -1. */
#ifdef NON_MATCHING
s32 layer2d_find_slot_by_model_id(Layer2D *mgr, s32 id) {
    Layer2D *units = g_layer2d;
    s32 i;
    for (i = 0; i < 0x500; i++) {
        Layer2DUnit *unit = mgr->units[i];
        if (unit && units->models[unit->model]->key == id) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", layer2d_find_slot_by_model_id);
#endif

/* Allocates and constructs g_layer2d. */
void layer2d_create(void) {
    Layer2D *mgr = (Layer2D *)operator_new(0x1904);
    if (mgr) {
        layer2d_init(mgr);
    }
    g_layer2d = mgr;
}

/* Destroys and frees g_layer2d and clears the pointer. */
void layer2d_destroy(void) {
    Layer2D *mgr = g_layer2d;
    if (mgr) {
        layer2d_delete(mgr, 0);
        func_0014F780(mgr);
    }
    g_layer2d = NULL;
}

/* Gives a unit a new zeroed wave block (unit 0xDC: span, amplitude, phase) and returns it. */
UnkUnitBlock *layer2d_unit_new_wave(Layer2DUnit *unit) {
    UnkUnitBlock *mem = (UnkUnitBlock *)operator_new(0x10);
    UnkUnitBlock *block = mem;
    if (mem) {
        block = unit_wave_init(mem);
    }
    unit->block = block;
    unit->hasBlock = 1;
    unit->self = unit;
    unit->key = -1;
    return unit->block;
}

/* Draws a wave unit (draw type 1) as a triangle strip of width + 1 columns, each moved by
 * amplitude * sin(phase + i * span / (n - 1)) (block 0x08, 0x0C, 0x04): two temporary arrays of
 * positions and texture coordinates go to the scene vertices with the unit colours
 * (func_00316A20), then a strip command is appended to the list of the unit layer. Asm only
 * (hard-functions row). */
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", layer2d_draw_wave_unit);

/* Zeroes a wave block and returns it. */
UnkUnitBlock *unit_wave_init(UnkUnitBlock *block) {
    memset(block, 0, 0x10);
    return block;
}

/* Stops the wave block's animations and frees it when `flags` asks (deleting destructor form). */
UnkUnitBlock *unit_wave_delete(UnkUnitBlock *block, s32 flags) {
    if (block) {
        anim_stop_in_range((u32)block, (u32)(block + 1));
        if ((s16)flags > 0) {
            func_0014F780(block);
        }
    }
    return block;
}

/* Animates the wave's span (block x) and amplitude (block y) and sets `flags` in its flags. */
void unit_wave_set_shape(UnkUnitBlock *block, f32 x, f32 y, s32 arg1, s32 arg2, u32 flags) {
    block->flags |= flags;
    anim_value_start(&block->x, &x, arg1, 7, arg2);
    anim_value_start(&block->y, &y, arg1, 7, arg2);
}

/* Animates the wave's phase (block value) from `start` to `target` over `frames` (at once when 0). */
void unit_wave_set_phase(UnkUnitBlock *block, f32 start, f32 target, u32 frames, s32 mode) {
    anim_stop_in_range((u32)&block->value, (u32)(block + 1));
    if (frames == 0) {
        block->value = target;
    }
    anim_start((u32)&block->value, 0, (u32)&start, (u32)&target, 7, 0, mode, frames);
}

/* Sets up, colours and shows layer units (layer2d_unit_setup, layer2d_unit_set_color,
 * layer2d_unit_show) for script op 415E10_9, starting from the table D_00416AE0; asm only, not
 * read further, so unnamed. */
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031F1A0);

/* Sets one colour node's colour, or animates it over `frames` (packed: count and mode, see
 * the handbook), and marks the node dirty. */
#ifdef NON_MATCHING
void colornode_set_color(ColorChannel *node, UnkRGBA *color, s32 frames, s32 packed) {
    UnkRGBA target;
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    target.r = color->r;
    target.g = color->g;
    target.b = color->b;
    target.a = color->a;
    if ((mode & 0x1028) == 0) {
        anim_stop_in_range((u32)node, (u32)&node->bits);
    }
    if (frames == 0) {
        node->color = target;
    } else {
        anim_start((u32)node, 0, (u32)node, (u32)&target, 2, count, mode | 0x8000, frames);
        anim_set_callback(node, colornode_mark_dirty, node);
    }
    node->bits |= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", colornode_set_color);
#endif

/* Animation callback: marks a colour node dirty (bit 0). */
void colornode_mark_dirty(void *value, ColorChannel *node) {
    node->bits |= 1;
}

#ifdef NON_MATCHING
/* The game inlines the recursive call once (its out-of-line constructor call is in the
 * inner copy only); this is that form written out. */
void colornode_get_color(ColorChannel *node, UnkRGBA *out) {
    ColorChannel *parent;
    out->r = node->color.r;
    out->g = node->color.g;
    out->b = node->color.b;
    out->a = node->color.a;
    parent = node->parent;
    if (parent) {
        u8 r = parent->color.r;
        u8 g = parent->color.g;
        u8 b = parent->color.b;
        u8 a = parent->color.a;
        if (parent->parent) {
            UnkRGBA up;
            rgba_init(&up);
            colornode_get_color(parent->parent, &up);
            r = r * up.r / 205;
            g = g * up.g / 205;
            b = b * up.b / 205;
            a = a * up.a / 128;
        }
        out->r = out->r * r / 205;
        out->g = out->g * g / 205;
        out->b = out->b * b / 205;
        out->a = out->a * a / 128;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", colornode_get_color);
#endif

/* The empty constructor of a 4-byte colour; returns its argument. */
UnkRGBA *rgba_init(UnkRGBA *color) {
    return color;
}

/* Sets or animates four colour nodes to one colour. */
#ifdef NON_MATCHING
void colornode4_set_color(ColorChannel *nodes, UnkRGBA *color, s32 frames, s32 packed) {
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    s32 i;
    if ((mode & 0x1028) == 0) {
        anim_stop_in_range((u32)nodes, (u32)&nodes[4]);
    }
    if (frames == 0) {
        nodes[0].color = *color;
        nodes[1].color = *color;
        nodes[2].color = *color;
        nodes[3].color = *color;
    } else {
        UnkRGBA from[4];
        UnkRGBA to[4];
        for (i = 0; i < 4; i++) {
            from[i] = nodes[i].color;
        }
        to[0] = *color;
        to[1] = *color;
        to[2] = *color;
        to[3] = *color;
        anim_start((u32)nodes, 0, (u32)from, (u32)to, 14, count, mode | 0x8000, frames);
        anim_set_callback(nodes, colornode4_mark_dirty, nodes);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", colornode4_set_color);
#endif

/* Sets or animates four colour nodes to four colours. */
#ifdef NON_MATCHING
void colornode4_set_colors(ColorChannel *nodes, UnkRGBA *colors, s32 frames, s32 packed) {
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    s32 i;
    if ((mode & 0x1028) == 0) {
        anim_stop_in_range((u32)nodes, (u32)&nodes[4]);
    }
    if (frames == 0) {
        for (i = 0; i < 4; i++) {
            nodes[i].color = colors[i];
        }
    } else {
        UnkRGBA from[4];
        for (i = 0; i < 4; i++) {
            from[i] = nodes[i].color;
        }
        anim_start((u32)nodes, 0, (u32)from, (u32)colors, 14, count, mode | 0x8000, frames);
        anim_set_callback(nodes, colornode4_mark_dirty, nodes);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", colornode4_set_colors);
#endif

/* Animation callback: marks four colour nodes dirty. */
void colornode4_mark_dirty(void *value, ColorChannel *nodes) {
    nodes[0].bits |= 1;
    nodes[1].bits |= 1;
    nodes[2].bits |= 1;
    nodes[3].bits |= 1;
}

/* Stores `value` into `*slot`. */
void store_s32(s32 *slot, s32 value) {
    *slot = value;
}

/* Draws one draw command: applies its blend mode when it changed, binds its texture, then
 * runs its callback or draws its primitives. */
void scene_draw_command(DrawCommand *state) {
    igVisualContext *renderer = g_scene->renderer;
    if ((state->flags ^ g_scene_blend_bits) & 0x60000000) {
        scene_set_blend_mode(g_scene, state->flags & 0x60000000);
        g_scene_blend_bits = state->flags & 0x60000000;
    }
    if (state->texture != -1) {
        renderer->vfunc1F0(state->texture, 0);
        {
            igObjectRef context = UnkScene_psx2Context(renderer);
            if (state->unk24 >= 0) {
                func_001B3F80(context, state->unk24);
            }
            renderer->vfunc1C8(0, 1);
        }
    } else {
        renderer->vfunc1C8(0, 0);
    }
    if (state->callback == NULL || !state->callback(state)) {
        if (state->prim & 0xFFFF) {
            renderer->vfunc110(state->prim, state->primCount, state->firstVertex);
        } else {
            renderer->vfunc11C(state->prim >> 16, state->primCount, state->firstVertex, state->unk18);
        }
    }
}

/* Sets or animates light `index`'s rectangle (bottom, top, right, left). */
#ifdef NON_MATCHING
void light_set_rect(s32 index, s32 *value, s32 frames, s32 packed) {
    UnkLight *light;
    UnkLightSet *set;
    s32 count;
    s32 mode;
    set = &g_scene->lights;
    light = &set->lights[index];
    count = (u16)((packed & 0xFF) + 1);
    mode = (u16)(packed >> 8);
    if ((mode & 0x1028) == 0) {
        anim_stop_in_range((u32)light, (u32)light->colors);
    }
    if (frames == 0) {
        memcpy(light, value, 0x10);
        set->flags &= ~0x10000;
    } else {
        anim_start((u32)light, 0, (u32)light, (u32)value, 9, count, mode | 0x8000, frames);
        set->flags |= 0x10000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", light_set_rect);
#endif

/* Sets or animates light `index`'s colour; alpha 0 turns the light off. */
#ifdef NON_MATCHING
void light_set_color(s32 index, UnkRGBA *color, s32 frames, s32 packed) {
    UnkLightSet *set;
    s32 count;
    UnkLight *light;
    s32 mode;

    set = &g_scene->lights;
    light = &set->lights[index];
    count = (u16)((packed & 0xFF) + 1);
    mode = (u16)(packed >> 8);
    if ((mode & 0x1028) == 0) {
        anim_stop_in_range((u32)light->colors, (u32)&light->flags);
    }
    if (frames == 0) {
        memcpy(light->colors, color, 4);
        if (color->a == 0) {
            g_scene->lights.flags &= ~(1 << index);
        } else {
            g_scene->lights.flags |= 1 << index;
        }
        set->flags &= ~0x10000;
    } else {
        anim_start((u32)light->colors, 0, (u32)light->colors, (u32)color, 2, count, mode | 0x8000, frames);
        set->flags |= 0x10000;
        g_scene->lights.flags |= 1 << index;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", light_set_color);
#endif

/* Sets or animates light `index`'s four corner colours; colour 0's alpha 0 turns it off. */
#ifdef NON_MATCHING
void light_set_colors(s32 index, UnkRGBA *colors, s32 frames, s32 packed) {
    UnkLightSet *set = &g_scene->lights;
    UnkLight *light = &set->lights[index];
    s32 count = (u16)((packed & 0xFF) + 1);
    u16 mode = packed >> 8;
    s32 i;
    if ((mode & 0x1028) == 0) {
        anim_stop_in_range((u32)light->colors, (u32)&light->flags);
    }
    if (frames == 0) {
        memcpy(light->colors, colors, 0x10);
        if (colors[0].a == 0) {
            g_scene->lights.flags &= ~(1 << index);
        } else {
            g_scene->lights.flags |= 1 << index;
        }
        set->flags &= ~0x10000;
    } else {
        for (i = 0; i < 4; i++) {
            if (i == 3) {
                mode |= 0x8000;
            }
            anim_start((u32)&light->colors[i], 0, (u32)&light->colors[i], (u32)&colors[i], 2, count, mode,
                          frames);
        }
        set->flags |= 0x10000;
        g_scene->lights.flags |= 1 << index;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", light_set_colors);
#endif

/* Sets or animates light `index`'s alpha, keeping its colour. */
#ifdef NON_MATCHING
void light_set_alpha(s32 index, u8 alpha, s32 frames, s32 packed) {
    UnkLight *light = &g_scene->lights.lights[index];
    UnkRGBA color;
    anim_stop_in_range((u32)light->colors, (u32)&light->flags);
    memcpy(&color, light->colors, 4);
    color.a = alpha;
    light_set_color(index, &color, frames, packed);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", light_set_alpha);
#endif

/* Sets light `index`'s blend bits (29-30). */
#ifdef NON_MATCHING
void light_set_blend(s32 index, u32 bits) {
    UnkLight *light = &g_scene->lights.lights[index];
    light->flags = (light->flags & 0x9FFFFFFF) | bits;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", light_set_blend);
#endif

/* Sets or animates the draw list of light `index`'s quad (clamped to 63). */
#ifdef NON_MATCHING
void light_set_list(s32 index, u32 value, s32 frames, u16 count) {
    UnkLightSet *set = &g_scene->lights;
    UnkLight *light = &set->lights[index];
    anim_stop_value(&light->list);
    if (value >= 0x40) {
        value = 0x3F;
    }
    if (frames == 0) {
        light->list = value;
    } else {
        anim_start((u32)&light->list, 0, (u32)&light->list, (u32)&value, 6, count, 0, frames);
        set->flags |= 0x10000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", light_set_list);
#endif

/* Sets the light pass of light `index`'s quad. */
void light_set_pass(s32 index, s32 value) {
    g_scene->lights.lights[index].pass = value;
}

/* Clears the light set and makes light 7 the full-screen light (448 x 640, list 63, blend 1). */
#ifdef NON_MATCHING
void scene_lights_reset(void) {
    s32 rect[4];
    UnkLightSet *set;
    UnkLight *light;
    memset(&g_scene->lights, 0, sizeof(UnkLightSet));
    g_scene->unk18474 = 0;
    g_scene->lights.lights[7].pass = -1;
    g_scene->lights.lights[7].pass = -1;
    g_scene->lights.lights[7].pass = -1;
    g_scene->lights.lights[7].pass = -1;
    g_scene->lights.lights[7].pass = -1;
    g_scene->lights.lights[7].pass = -1;
    g_scene->lights.lights[7].pass = -1;
    g_scene->lights.lights[7].pass = -1;
    rect[0] = 0x1C0;
    rect[1] = 0;
    rect[2] = 0x280;
    rect[3] = 0;
    set = &g_scene->lights;
    light = &set->lights[7];
    anim_stop_in_range((u32)light, (u32)light->colors);
    memcpy(light, rect, 0x10);
    set->flags &= ~0x10000;
    light = &g_scene->lights.lights[7];
    anim_stop_value(&light->list);
    light->list = 0x3F;
    light = &g_scene->lights.lights[7];
    light->flags = (light->flags & 0x9FFFFFFF) | 0x20000000;
    g_scene->lights.lights[7].pass = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_lights_reset);
#endif

/* Per-frame light update: copies colour 0 to colours 1-3 of each light that is on and clears
 * the animating bit once no animation is left. */
#ifdef NON_MATCHING
void scene_lights_update(void) {
    UnkLightSet *set = &g_scene->lights;
    UnkLight *light = set->lights;
    s32 mask = set->on;
    while (mask) {
        if (mask & 1) {
            s32 i;
            for (i = 1; i < 4; i++) {
                memcpy(&light->colors[i], &light->colors[0], 4);
            }
            /* The game clears bit i (4 here), not the light's bit. */
            if (light->colors[0].a == 0) {
                g_scene->lights.flags &= ~(1 << i);
            }
        }
        mask >>= 1;
        light++;
    }
    if (set->flags & 0x10000) {
        if (!anim_find_in_range((u32)set, (u32)(set + 1))) {
            set->flags &= ~0x10000;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_lights_update);
#endif

/* Queues a quad (z 318) for each light that is on. */
#ifdef NON_MATCHING
void scene_lights_draw(void) {
    UnkLightSet *set = &g_scene->lights;
    UnkLight *light = set->lights;
    s32 mask = set->on;
    while (mask) {
        if (mask & 1) {
            u32 flags = light->flags & 0x60000000;
            if (flags == 0) {
                flags |= 0x20000000;
            }
            scene_add_quad(g_scene, light->list, light->pass, light->colors, flags,
                          (f32)light->rect[3], (f32)light->rect[1],
                          (f32)(light->rect[2] - light->rect[3]),
                          (f32)(light->rect[0] - light->rect[1]), 318.0f);
        }
        mask >>= 1;
        light++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_lights_draw);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", __ct__8UnkSceneFv);

/* Deleting destructor of one counted reference: releases it and frees the holder when asked. */
UnkRefHolder *func_003213D0(UnkRefHolder *holder, s32 flags) {
    if (holder) {
        if (holder->ref._ptr) {
            igObjectRef::release(holder->ref._ptr);
        }
        if ((s16)flags > 0) {
            __dl__FPv(holder);
        }
    }
    return holder;
}

UnkSlot4 *func_00321450(UnkSlot4 *slot) {
    slot->value = 0;
    return slot;
}

UnkSlot4 *func_00321460(UnkSlot4 *slot) {
    slot->value = 0;
    return slot;
}

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", __dt__8UnkSceneFv);

/* Unbinds the scene's vertex arrays and textures from the visual context. */
void scene_unbind_arrays(UnkScene *scene) {
    igVisualContext *renderer = scene->renderer;
    renderer->vfuncE4(NULL);
    renderer->vfunc408(0, 0);
    renderer->vfuncF4(NULL);
    renderer->vfuncE8(0);
}

/* Releases and rebuilds the scene's 11 attribute sets and cull traversals. */
void scene_rebuild_traversals(UnkScene *scene) {
    scene_release_traversals(scene);
    scene_create_traversals(scene);
    scene->unk138 = 0;
}

/* Creates the attribute sets and cull traversals that are missing and sets each traversal's
 * mask from g_traversal_masks. */
#ifdef NON_MATCHING
void scene_create_traversals(UnkScene *scene) {
    s32 i;
    for (i = 0; i < 11; i++) {
        if (scene->attrSets[i] == NULL) {
            igMemoryPool *pool = g_pool_set->pool;
            if (scene->attrSets[i]._ptr) {
                igObjectRef::release(scene->attrSets[i]._ptr);
            }
            scene->attrSets[i]._ptr = igAttrSet::instantiateFromPool(pool);
            func_00161B00(scene->attrSets[i]->_attributes, scene->unk130);
            func_00161B00(scene->attrSets[i]->_attributes, scene->unk12C);
            func_00161B00(scene->attrSets[i]->_attributes, scene->unk134);
        }
        if (scene->attrs[i] == NULL) {
            igMemoryPool *pool = g_pool_set->pool;
            UnkAttrState *state;
            u32 mask;
            if (scene->attrs[i]._ptr) {
                igObjectRef::release(scene->attrs[i]._ptr);
            }
            scene->attrs[i]._ptr = (UnkAttr *)igFrustCullTraversal::instantiateFromPool(pool);
            scene->attrs[i]->vfunc68(scene->renderer);
            func_00213830(scene->attrs[i], 1.2f);
            func_00213880(scene->attrs[i], 1.2f);
            scene->attrs[i]->flagsE4 |= 0x200;
            state = scene->attrs[i]->state;
            mask = g_traversal_masks[i];
            if (mask) {
                state->flags |= mask;
                state->mode = 1;
            } else {
                state->flags &= ~1;
            }
        }
        scene->unkF8[i] = 0;
    }
    scene_traversals_reset(scene);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_create_traversals);
#endif

/* Releases the 11 cull traversals. */
void scene_release_traversals(UnkScene *scene) {
    s32 i;
    for (i = 0; i < 11; i++) {
        scene->attrs[i] = NULL;
    }
}

/* Applies g_traversal_masks's mask to traversal `index` with mode 1. */
void scene_traversal_set_mode1(UnkScene *scene, s32 index) {
    UnkAttr *attr = scene->attrs[index];
    UnkAttrState *state;
    index = g_traversal_masks[index];
    state = attr->state;
    if (index) {
        state->flags |= index;
        state->mode = 1;
    } else {
        state->flags &= ~1;
    }
}

/* Applies g_traversal_masks's mask to traversal `index` with mode 2. */
void scene_traversal_set_mode2(UnkScene *scene, s32 index) {
    UnkAttr *attr = scene->attrs[index];
    UnkAttrState *state;
    index = g_traversal_masks[index];
    state = attr->state;
    if (index) {
        state->flags |= index;
        state->mode = 2;
    } else {
        state->flags &= ~1;
    }
}

/* Applies g_traversal_masks's masks to all 11 traversals with mode 1. */
#ifdef NON_MATCHING
void scene_traversals_reset(UnkScene *scene) {
    s32 i;
    for (i = 0; i < 11; i++) {
        UnkAttrState *state = scene->attrs[i]->state;
        u32 mask = g_traversal_masks[i];
        if (mask) {
            state->flags |= mask;
            state->mode = 1;
        } else {
            state->flags &= ~1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_traversals_reset);
#endif

/* Applies g_traversal_masks's mask to traversal `index` with mode 0. */
#ifdef NON_MATCHING
void scene_traversal_set_mode0(UnkScene *scene, s32 index) {
    UnkAttr *attr = scene->attrs[index];
    u32 mask = g_traversal_masks[index];
    UnkAttrState *state = attr->state;
    if (mask) {
        state->flags |= mask;
    } else {
        state->flags &= ~1;
    }
    state->mode = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_traversal_set_mode0);
#endif

/* Sends the clear colour (stepping its animation) and the alpha test and colour state to the
 * visual context at the start of a frame. */
#ifdef NON_MATCHING
void scene_apply_frame_state(UnkScene *scene) {
    igVisualContext *renderer = scene->renderer;
    renderer->vfunc2BC(scene->clear.r | (scene->clear.g << 8) | (scene->clear.b << 16) |
                       (scene->clear.a << 24));
    if (!anim_find_value(&scene->clear)) {
        scene->flags18468 &= ~0x80000000;
    }
    renderer->vfunc358(1);
    renderer->vfunc368(0.015625f);
    renderer->vfunc120(0);
    renderer->vfunc1C0(scene->unk80);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_apply_frame_state);
#endif

/* Adds a node to attribute set `index` (func_00214250; likely igGroup's append). */
void scene_attrset_add_node(UnkScene *scene, s32 index, s32 arg) {
    func_00214250(scene->attrSets[index], arg);
}

/* Removes a node from attribute set `index` (func_00214590, igGroup's remove by pointer). */
void scene_attrset_remove_node(UnkScene *scene, s32 index, s32 arg) {
    func_00214590(scene->attrSets[index], arg);
}

/* Animates the clear colour towards `target`. */
void scene_fade_clear_color(UnkScene *scene, UnkRGBA *target, s32 arg2, s32 arg4) {
    anim_value_start(&scene->clear, target, arg2, 2, arg4);
    scene->flags18468 |= 0x80000000;
}

/* Applies blend mode `bits` (draw flag bits 29-30; 0 turns blending off) to the visual context. */
void scene_set_blend_mode(UnkScene *scene, u32 bits) {
    igVisualContext *renderer = scene->renderer;
    void *attr = renderer->vfunc60(D_00441A60);
    u32 blend;
    func_001B8B80(attr, 0);
    blend = bits & 0x60000000;
    if (blend) {
        s32 mode = (blend >> 29) - 1;
        if (mode != 2) {
            renderer->vfunc25C(D_004419E0[mode][0]);
            renderer->vfunc264(D_004419E4[mode][0]);
        } else {
            func_001B8B80(attr, 1);
            func_001B8B90(attr, 2, 0, 0, 1, 0x80, 0);
        }
        renderer->vfunc254(1);
    } else {
        renderer->vfunc254(0);
    }
}

/* Draws the queued quads of light pass `light`; with -1 it draws all, empties the lists and
 * swaps the vertex buffers. Returns the new buffer index. */
#ifdef NON_MATCHING
u16 scene_draw_light_lists(UnkScene *scene, s32 light) {
    s32 i;
    scene->renderer->vfuncE4(scene->buffers.vertices);
    scene->renderer->vfuncF4(scene->vertices1);
    g_scene_blend_bits = 0;
    for (i = 0; i < 64; i++) {
        DrawCommand *cmd;
        for (cmd = scene->heads[i]; cmd; cmd = cmd->next) {
            if (light == cmd->index) {
                scene_draw_command(cmd);
                cmd->flags &= ~0x1000000;
            }
        }
        if (light == -1) {
            scene->heads[i] = NULL;
        }
    }
    if (light == -1) {
        scene->buffer = scene->buffer ? 0 : 1;
        scene->buffers.vertices = scene->buffers.arrays0[scene->buffer];
        scene->vertexCount = 0;
        scene->renderer->vfuncE4(scene->buffers.vertices);
        scene->vertices1 = scene->buffers.arrays1[scene->buffer];
        scene->count1 = 0;
        scene->renderer->vfuncF4(scene->vertices1);
        scene->cmdCount = 0;
        scene->lightMask = 0;
        scene->vertexCount = 0;
    }
    return scene->buffer;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_draw_light_lists);
#endif

/* Draws the 64 object lists in order (units batched through layer2d_draw_units) and empties them. */
/* @scene_draw_object_lists */
void scene_draw_object_lists(UnkScene *scene) {
    Layer2DUnit **units;
    s32 n;
    s32 i;

    n = 0;
    units = (Layer2DUnit **)mem_alloc_zeroed(g_pool_set, 0, 0x1400, 0x10);
    for (i = 0; i < 64; i++) {
        DrawCommand *cmd;
        for (cmd = scene->others[i]; cmd; cmd = cmd->next) {
            switch (cmd->type) {
            case 0:
                units[n++] = (Layer2DUnit *)cmd->user;
                ((Layer2DUnit *)cmd->user)->flags &= ~0x1000000;
                break;
            case 1:
                layer2d_draw_wave_unit((Layer2DUnit *)cmd->user);
                break;
            case 2:
                image2d_draw(cmd->user);
                break;
            case 3:
            case 4:
                break;
            case 5:
                anim2d_draw(cmd->user);
                break;
            }
        }
        if (n) {
            layer2d_draw_units(g_layer2d, units, n, 1);
            n = 0;
        }
        scene->others[i] = NULL;
    }
    if (units) {
        func_0014F610(units);
    }
}

/* Loads the scene's projection (0x00) and view (0x40) matrices into the visual context. */
void scene_load_matrices(UnkScene *scene) {
    scene->renderer->vfunc320(0, &scene->matrix00);
    scene->renderer->vfunc320(1, &scene->matrix40);
}

/* Appends a draw command to light list `list` and marks its light in the light mask. */
void scene_list_append(UnkScene *scene, s32 list, DrawCommand *cmd) {
    s32 index;
    if (scene->heads[list]) {
        scene->tails[list]->next = cmd;
    } else {
        scene->heads[list] = cmd;
    }
    scene->tails[list] = cmd;
    cmd->next = NULL;
    cmd->flags |= 0x1000000;
    index = cmd->index;
    if (index != -1) {
        s32 bit = (u16)(1 << index);
        g_scene->lightMask |= bit;
    }
}

/* Pushes a draw command in front of list `list`: quads (type 3) to the light lists, others to
 * the object lists. */
void scene_list_push(UnkScene *scene, s32 list, DrawCommand *cmd) {
    s32 index;
    if (cmd->type != 3) {
        if (scene->others[list]) {
            cmd->next = scene->others[list];
        } else {
            cmd->next = NULL;
        }
        scene->others[list] = cmd;
    } else {
        if (scene->heads[list]) {
            cmd->next = scene->heads[list];
        } else {
            scene->tails[list] = cmd;
            cmd->next = NULL;
        }
        scene->heads[list] = cmd;
        index = cmd->index;
        if (index != -1) {
            s32 bit = (u16)(1 << index);
            g_scene->lightMask |= bit;
        }
    }
}

/* Makes a quad draw command from a rectangle and four colours and pushes it on list `list`. */
#ifdef NON_MATCHING
DrawCommand *scene_add_quad(UnkScene *scene, u32 list, s32 index, UnkRGBA *colors, u32 flags, f32 x, f32 y, f32 w, f32 h, f32 z) {
    void *vertices = scene->buffers.vertices;
    DrawCommand *cmd = &scene->cmds[scene->cmdCount++];
    u16 start;
    f32 rect[4];
    cmd->type = 3;
    cmd->user = NULL;
    cmd->index = -1;
    cmd->callback = NULL;
    cmd->type = 3;
    cmd->user = cmd;
    cmd->index = -1;
    cmd->prim = 4;
    cmd->index = index;
    start = scene->vertexCount;
    cmd->firstVertex = start;
    scene->vertexCount += 4;
    cmd->primCount = 2;
    cmd->texture = -1;
    cmd->unk24 = -1;
    cmd->flags = flags;
    rect[0] = y + h;
    rect[1] = y;
    rect[2] = x + w;
    rect[3] = x;
    vtx_write_rect(vertices, start, rect, colors, 1, z);
    scene_list_push(scene, list, cmd);
    return cmd;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_add_quad);
#endif

igRef<igVertexArray> scene_new_vertex_array(UnkScene *scene, u32 flags, s32 count) {
    igRef<igVertexArray> array;
    u32 format = 0;
    igMemoryPool *pool;
    bool on;
    on = (flags & 1) ? true : false;
    if (on) {
        format |= 1;
    } else {
        format &= ~1;
    }
    on = (flags & 2) ? true : false;
    if (on) {
        format |= 4;
    } else {
        format &= ~4;
    }
    on = (flags & 4) ? true : false;
    if (on) {
        format |= 2;
    } else {
        format &= ~2;
    }
    format &= 0xFFF0FFFF;
    on = (flags & 8) ? true : false;
    format |= (u8)on << 16;
    pool = g_pool_set->pool;
    if (array._ptr) {
        igObjectRef::release(array._ptr);
    }
    array._ptr = igVertexArray::instantiateFromPool(pool);
    array->vfunc58(&format, count, 6, scene->renderer);
    return array;
}

/* Draws a full-screen quad (640 x 448) in four colours at once. */
/* `z` goes on to vtx_write_rect unchanged (camera_node_draw_points passes 320.0f). */
#ifdef NON_MATCHING
void scene_draw_fullscreen_quad(UnkScene *scene, UnkRGBA *colors, f32 z) {
    igVisualContext *renderer = scene->renderer;
    f32 rect[4];
    rect[0] = 448.0f;
    rect[1] = 0.0f;
    rect[2] = 640.0f;
    rect[3] = 0.0f;
    vtx_write_rect(scene->screenVertices, 0, rect, colors, 0, z);
    renderer->vfuncE4(scene->screenVertices);
    renderer->vfunc110(4, 2, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", scene_draw_fullscreen_quad);
#endif

/* Constructs a screen sprite. */
#ifdef NON_MATCHING
UnkSprite *sprite_init(UnkSprite *sprite, s32 arg) {
    __construct_array(sprite->refs, func_001EA350, func_00106D50, 4, 2);
    sprite_reset(sprite, arg);
    return sprite;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", sprite_init);
#endif

/* Destroys a screen sprite and frees it when `flags` asks. */
UnkSprite *sprite_delete(UnkSprite *sprite, s32 flags) {
    if (sprite) {
        sprite_stop_and_reset(sprite, 1);
        __destroy_arr(sprite->refs, func_00106D50, 4, 2);
        if ((s16)flags > 0) {
            func_0014F780(sprite);
        }
    }
    return sprite;
}

/* Animates one corner colour of a sprite, or all four when `corner` is out of range. */
#ifdef NON_MATCHING
void sprite_animate_corner_color(UnkSprite *sprite, s32 corner, s32 arg2, s32 arg3, s32 arg4) {
    s32 first;
    s32 last;
    s32 i;
    if (corner < 0) {
        first = 0;
    } else if (corner < 4) {
        first = corner;
    } else {
        first = 0;
    }
    if (corner < 0) {
        last = 3;
    } else if (corner < 4) {
        last = corner;
    } else {
        last = 3;
    }
    for (i = first; i <= last; i++) {
        func_002AFC10(&sprite->colors[i], arg2, arg3, arg4);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", sprite_animate_corner_color);
#endif

#ifdef NON_MATCHING
void sprite_set_size(UnkSprite *sprite, u32 width, u32 height) {
    s32 half;
    s32 th;
    s32 tw;
    sprite->corners[0].x = 0.0f;
    sprite->corners[0].y = 0.0f;
    sprite->corners[0].z = 0.0f;
    sprite->corners[0].w = 1.0f;
    sprite->corners[1].x = width;
    sprite->corners[1].y = 0.0f;
    sprite->corners[1].z = 0.0f;
    sprite->corners[1].w = 1.0f;
    sprite->corners[2].x = 0.0f;
    sprite->corners[2].y = height;
    sprite->corners[2].z = 0.0f;
    sprite->corners[2].w = 1.0f;
    sprite->corners[3].x = width;
    sprite->corners[3].y = height;
    sprite->corners[3].z = 0.0f;
    sprite->corners[3].w = 1.0f;
    sprite->width = width;
    sprite->height = height;
    sprite->texWidth = next_power_of_two((u16)width);
    sprite->texHeight = next_power_of_two((u16)height);
    sprite->center.x = sprite->width / 2;
    sprite->center.y = sprite->height / 2;
    sprite->center.z = 0.0f;
    sprite->center.w = 1.0f;
    tw = sprite->texWidth;
    th = sprite->texHeight;
    half = tw >> 1;
    if (half >= th) {
        sprite->texHeight = half;
    } else if (th < tw) {
        sprite->texHeight = tw;
    } else {
        sprite->texWidth = th;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", sprite_set_size);
#endif

/* Resets a sprite (zero size, white transparent corners) and creates its two vertex arrays. */
#ifdef NON_MATCHING
void sprite_reset(UnkSprite *sprite, s32 arg) {
    s32 i;
    sprite->width = 0;
    sprite->height = 0;
    sprite->texWidth = 0;
    sprite->texHeight = 0;
    sprite->unkA8 = 0;
    sprite->corners[0].x = 0.0f;
    sprite->corners[0].y = sprite->corners[0].x;
    sprite->corners[0].z = sprite->corners[0].x;
    sprite->corners[0].w = 1.0f;
    sprite->corners[1].x = 0.0f;
    sprite->corners[1].y = sprite->corners[1].x;
    sprite->corners[1].z = sprite->corners[1].x;
    sprite->corners[1].w = 1.0f;
    sprite->corners[2].x = 0.0f;
    sprite->corners[2].y = sprite->corners[2].x;
    sprite->corners[2].z = sprite->corners[2].x;
    sprite->corners[2].w = 1.0f;
    sprite->corners[3].x = 0.0f;
    sprite->corners[3].y = sprite->corners[3].x;
    sprite->corners[3].z = sprite->corners[3].x;
    sprite->corners[3].w = 1.0f;
    sprite->colors[0].r = 0xFF;
    sprite->colors[0].g = 0xFF;
    sprite->colors[0].b = 0xFF;
    sprite->colors[0].a = 0;
    sprite->colors[1].r = 0xFF;
    sprite->colors[1].g = 0xFF;
    sprite->colors[1].b = 0xFF;
    sprite->colors[1].a = 0;
    sprite->colors[2].r = 0xFF;
    sprite->colors[2].g = 0xFF;
    sprite->colors[2].b = 0xFF;
    sprite->colors[2].a = 0;
    sprite->colors[3].r = 0xFF;
    sprite->colors[3].g = 0xFF;
    sprite->colors[3].b = 0xFF;
    sprite->colors[3].a = 0;
    func_002AFD20(sprite);
    sprite->unk08 = 318.0f;
    sprite->unk34 = 0;
    if (sprite->refs[0] == NULL) {
        for (i = 0; i < 2; i++) {
            sprite->refs[i] = scene_new_vertex_array(g_scene, 0xB, 4);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", sprite_reset);
#endif

/* Stops a sprite's animations and resets it. */
void sprite_stop_and_reset(UnkSprite *sprite, s32 arg) {
    anim_stop_in_range((u32)sprite, (u32)&sprite->unkAC);
    sprite_reset(sprite, arg);
}

/* Draw callback that sets up multitexture blending for a sprite quad. */
s32 sprite_multitex_callback(DrawCommand *state) {
    igVisualContext *renderer = g_scene->renderer;
    igObjectRef context = UnkScene_psx2Context(renderer);
    void *attr;
    attr = renderer->vfunc60(D_00441A60);
    func_001B8B80(attr, 1);
    func_001B8B90(attr, 0, 1, 2, 1, state->unk2C, 0);
    renderer->vfunc1C8(0, 1);
    func_001C3BE0(context, 0, 0);
    return 0;
}

/* Draws one screen sprite: transforms its corners when 0x30 has any of bits 0xB, writes its four
 * vertices, then queues a quad on list 63 with sprite_multitex_callback as callback when it has no vertex
 * array of its own (0xA0), else draws it at once (asm only; from the m2c draft). */
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", sprite_draw);
