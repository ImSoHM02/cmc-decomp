/* The 2D image objects of the bank g_image2d_bank (the source still calls their type UnkLight):
 * each is loaded from an id as textured rectangles with CLUTs, has a pose, four
 * colour slots, a draw level, flags and a small script, and is updated and drawn as CLUT
 * quads each frame. Also the ss* blend function attributes' slot functions. */
#include "common.h"
#include "game/texture.h"
#include <string.h>
#include "alchemy/igMetaObject.h"
#include "alchemy/ssExBlendFunctionAttr.h"
extern "C" void xform_reset(void *pose);
extern "C" void func_0014F780(void *p);
extern "C" void func_0014F610(void *p);

/* A list of `count` items at unk0 (func_00340150 releases one) and a block at unk4. */
typedef struct UnkRec33D {
    /* 0x0 */ void **unk0;
    /* 0x4 */ void *unk4;
    /* 0x8 */ u16 count;
    /* 0xA */ s16 unkA;

    ~UnkRec33D();
    static void operator delete(void *p) { func_0014F780(p); }
} UnkRec33D;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A colour with two words (image2d_init sets grey 0xCD, alpha 0x80). */
typedef struct UnkLightColor {
    /* 0x0 */ u8 r, g, b, a;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ struct UnkLightColor *next; /* a list of colours (colornode_list_changed) */
} UnkLightColor;

extern "C" void func_0014F780(void *p);

typedef struct UnkLight {
    /* 0x00 */ f32 x; /* a pose from 0x00 to 0x34 (xform_reset) */
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char pad0C[0x24];
    /* 0x30 */ u32 poseFlags; /* the pose's flags; bits 0-1 mark it changed */
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u32 flags;
    /* 0x3C */ u8 level;
    /* 0x3D */ u8 unk3D;
    /* 0x3E */ u16 rectCount;
    /* 0x40 */ u16 unk40;
    /* 0x42 */ u16 unk42;
    /* 0x44 */ UnkLightColor slots[4];
    /* 0x74 */ struct Image2DRect *entries; /* rectCount of them, 0x6C bytes each */
    /* 0x78 */ s32 unk78;
    /* 0x7C */ char pad7C[4];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ struct UnkLight *self;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ u16 unk8C;
    /* 0x8E */ u16 unk8E;
    /* 0x90 */ u16 unk90;
    /* 0x92 */ u16 unk92;
    /* 0x94 */ f32 unk94;
    /* 0x98 */ f32 unk98;
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ f32 wait; /* script wait in frames (image2d_run_script) */
    /* 0xA4 */ u8 *script; /* light script, run by image2d_run_script */
    /* 0xA8 */ char anim[4]; /* tracked by anim_stop_in_range */

    ~UnkLight();
    void operator delete(void *p) { func_0014F780(p); }
} UnkLight;

/* A bitset with its own storage. */
typedef struct Bitset {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 *bits;
    /* 0x08 */ u16 count;
} Bitset;

/* A 0xA8-byte image2d object of the bank g_image2d_bank (view; game_2B7750's Image2DEntry). */
typedef struct UnkBankEntry33D {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ u32 flags;
    /* 0x3C */ char pad3C[0x6C];
} UnkBankEntry33D;

/* A list of bank entry pointers (image2d_bank_step_stages, given g_image2d_bank). */
typedef struct UnkBankList33D {
    /* 0x0 */ UnkBankEntry33D **entries;
    /* 0x4 */ char pad4[4];
    /* 0x8 */ u16 count;
} UnkBankList33D;

/* A rectangle of floats (game_337FF0's UnkRectF). */
typedef struct UnkRectF33D {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
} UnkRectF33D;

typedef struct UnkVec4f33D {
    f32 x, y, z, w;
} UnkVec4f33D;

/* An object image2d_rect_reset resets while flags bit 0 is clear (view): a textured rectangle,
 * its bounds and four corners (image2d_rect_setup). */
typedef struct Image2DRect {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ UnkVec4f33D corners[4];
    /* 0x58 */ u8 colors[4][4]; /* one RGBA per corner, reset to grey 0xCD with alpha 0x80 */
    /* 0x68 */ UnkTexture *texture;
} Image2DRect;

extern "C" {

extern void *_Meta__21ssExBlendFunctionAttr;
extern void *_Meta__19ssBlendFunctionAttr;
extern igMetaObject *(*D_005032F0)();
extern void *D_005032E8;
int func_0015D920(igMetaObject *meta, bool recursive);
extern igMetaObject *_Meta__19igBlendFunctionAttr;

void *operator_new(u32 size);
void func_0014F780(void *p);
s32 anim_find_in_range(u32 start, u32 end);
void image2d_rect_reset(Image2DRect *slot);
void image2d_reset(UnkLight *light);
void image2d_free(UnkLight *light);
void image2d_rects_dealloc(void *p);
void image2d_set_visible(UnkLight *light, s32 on);
void image2d_set_level(UnkLight *light, s32 level);
void bitset_init(Bitset *set, s32 arg1, u16 count);

}

#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igObjectList.h"

/* A draw command (0x30 bytes; game_31DE60's DrawCommand). */
typedef struct UnkDrawState33D {
    /* 0x00 */ s32 index;
    /* 0x04 */ struct UnkDrawState33D *next;
    /* 0x08 */ s32 type;
    /* 0x0C */ void *user;
    /* 0x10 */ s32 prim;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u32 flags;
    /* 0x20 */ s32 texture;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ void *callback;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ char pad2D[3];
} UnkDrawState33D;

/* A view of scene.h's Scene (g_scene), the fields used here. Not folded yet: scene.h includes
 * game/layer2d.h, whose ColorChannel prototypes (colornode_set_color, colornode_get_color) clash
 * with this unit's UnkLightColor view of the same channel; fold both together. UnkDrawState33D is
 * scene.h's DrawCommand (0x14 firstVertex, 0x16 primCount) and 0x18458 is buffers.vertices. */
typedef struct UnkRenderer33D {
    /* 0x00000 */ char pad00[0x94];
    /* 0x00094 */ igVisualContext *context;
    /* 0x00098 */ char pad98[0x3A4];
    /* 0x0043C */ UnkDrawState33D cmds[0x800];
    /* 0x1843C */ u16 cmdCount;
    /* 0x1843E */ char pad1843E[0x1A];
    /* 0x18458 */ void *vertices;
    /* 0x1845C */ u16 buffer;
    /* 0x1845E */ u16 vertexCount;
} UnkRenderer33D;

extern "C" {
extern UnkRenderer33D *g_scene;
s32 ig_object_is_of_type(igObject *object, igMetaObject *meta);
void func_001B3A40(igPsx2VisualContext *context, int handle);
void func_0014F610(void *p);
void texture_free_clut_handles(UnkTexture *set);
}
/* Frees the context handles of a texture's CLUT set through the visual context
 * (igPsx2VisualContext) and drops the set's CLUT references. */
#ifdef NON_MATCHING
void texture_free_clut_handles(UnkTexture *set) {
    igPsx2VisualContext *cast;
    igVisualContext *current;
    s32 i;

    if ((set->flags & 1) && (set->flags & 2)) {
        current = g_scene->context;
        if (current != NULL && ig_object_is_of_type(current, igPsx2VisualContext::_Meta)) {
            cast = (igPsx2VisualContext *)current;
        } else {
            cast = NULL;
        }
        igRef<igPsx2VisualContext> context = cast;

        if (set->clutHandles != NULL) {
            for (i = 0; i < set->clutCount; i++) {
                func_001B3A40(context, set->clutHandles[i]);
            }
            if (set->clutHandles != NULL) {
                func_0014F610(set->clutHandles);
            }
        }
        set->clutCount = 0;
        set->clut = NULL;
        set->cluts = NULL;
        set->clutHandle = -1;
        set->clutHandles = NULL;
        set->flags &= ~2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", texture_free_clut_handles);
#endif

#include "alchemy/igClut.h"
/* Sets the CLUT set up from `cluts` when flag bit 0 is set and bits 1-2 are clear: marks it
 * (bit 2), takes the first CLUT as current and holds the list, and the handles if given. */
extern "C" void texture_set_cluts_with_handles(UnkTexture *set, igObjectList **cluts, s32 *handles, s16 count) {
    u32 flags = set->flags;

    if ((flags & 1) && !(flags & 6)) {
        igObject *object;
        igClut *cast;

        set->flags = flags | 4;
        set->clutCount = count;
        object = ((igObject **)(*cluts)->_data)[0];
        if (object != NULL && ig_object_is_of_type(object, igClut::_Meta)) {
            cast = (igClut *)object;
        } else {
            cast = NULL;
        }
        set->clut = cast;
        set->cluts = *cluts;
        if (handles != NULL) {
            set->clutHandle = *handles;
            set->clutHandles = handles;
        }
    }
}

extern "C" {
Image2DRect *image2d_rect_init(Image2DRect *slot);
}

/* Drops both references and clears flag bit 2 when flag bits 0 and 2 are set. */
extern "C" void texture_drop_cluts(UnkTexture *obj) {
    if ((obj->flags & 1) && (obj->flags & 4)) {
        obj->clutCount = 0;
        obj->clut = NULL;
        obj->cluts = NULL;
        obj->clutHandle = -1;
        obj->clutHandles = NULL;
        obj->flags &= ~4;
    }
}

extern "C" {
void image2d_rect_release(Image2DRect *slot);
}

/* The rectangle constructor image2d_load and image2d_copy hand to the array new
 * (func_001003A0): resets the rectangle (image2d_rect_reset) and returns it. */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_rect_init);

/* Deleting destructor of a textured rectangle: releases it (image2d_rect_release) and frees it when
 * `flags` > 0; image2d_free passes it to the array delete. Returns the rectangle. */
extern "C" Image2DRect *image2d_rect_destroy(Image2DRect *obj, s32 flags) {
    if (obj) {
        image2d_rect_release(obj);
        if ((s16)flags > 0) {
            func_0014F780(obj);
        }
    }
    return obj;
}

/* A corner at the origin with w 1.0. */
static inline void func_0033D810_corner(UnkVec4f33D *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = v->x;
    v->w = 1.0f;
}

/* A grey corner colour, alpha 0x80. */
static inline void func_0033D810_color(u8 *c) {
    c[0] = 0xCD;
    c[1] = 0xCD;
    c[2] = 0xCD;
    c[3] = 0x80;
}

/* Resets a rectangle that is not set up (flags bit 0): no texture, corners at the origin with
 * w 1.0, grey corner colours and empty bounds. */
extern "C" void image2d_rect_reset(Image2DRect *slot) {
    if (!(slot->flags & 1)) {
        slot->flags = 0;
        slot->unk14 = 0;
        slot->texture = 0;
        func_0033D810_corner(&slot->corners[0]);
        func_0033D810_corner(&slot->corners[1]);
        func_0033D810_corner(&slot->corners[2]);
        func_0033D810_corner(&slot->corners[3]);
        func_0033D810_color(slot->colors[0]);
        func_0033D810_color(slot->colors[1]);
        func_0033D810_color(slot->colors[2]);
        func_0033D810_color(slot->colors[3]);
        slot->unk10 = 0.0f;
        slot->unk8 = 0.0f;
        slot->unkC = 0.0f;
        slot->unk4 = 0.0f;
    }
}

class igImage;
extern "C" void texture_cut_image(UnkTexture *slot, igImage *source, UnkRectF33D *rect);

static inline void func_0033D8E0_set(UnkVec4f33D *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

/* Sets a texture's two visual-context modes (0x21C, 0x224) on or off. */
static inline void func_0033D8E0_mode(Image2DRect *slot, int on) {
    igVisualContext *context = g_scene->context;
    UnkTexture *tex = slot->texture;

    context->vfunc21C(tex->texture, on);
    context->vfunc224(tex->texture, on);
}

extern "C" {
UnkTexture *__ct__10UnkTextureFv(void *mem); /* the constructor called for its return value */
}

/* Sets a rectangle up once (flags bit 0): its bounds, four corners and a texture cut from the
 * image; flags bit 1 selects the texture's two visual-context modes. */
extern "C" void image2d_rect_setup(Image2DRect *slot, igImage *image, UnkRectF33D *rect, s32 flags) {
    void *mem;

    UnkTexture *tex;

    if (!(slot->flags & 1)) {
        slot->flags = 1;
        slot->unk4 = rect->unk0;
        slot->unk8 = rect->unk4;
        slot->unkC = rect->unk8;
        slot->unk10 = rect->unkC;
        func_0033D8E0_set(&slot->corners[0], rect->unkC, rect->unk4, 0.0f, 1.0f);
        func_0033D8E0_set(&slot->corners[1], rect->unk8, rect->unk4, 0.0f, 1.0f);
        func_0033D8E0_set(&slot->corners[2], rect->unkC, rect->unk0, 0.0f, 1.0f);
        func_0033D8E0_set(&slot->corners[3], rect->unk8, rect->unk0, 0.0f, 1.0f);
        mem = UnkTexture::operator new(sizeof(UnkTexture));
        tex = (UnkTexture *)mem;
        if (mem) {
            tex = __ct__10UnkTextureFv(mem);
        }
        slot->texture = tex;
        texture_cut_image(slot->texture, image, rect);
        slot->texture->refs++;
        if (flags & 2) {
            func_0033D8E0_mode(slot, 1);
        } else {
            func_0033D8E0_mode(slot, 0);
        }
    }
}

typedef struct UnkQuad33D {
    f32 x, y, z, w;
} UnkQuad33D;

/* A rectangle with its corners and a counted reference at 0x68 (image2d_rect_copy's view). */
typedef struct UnkRectRef33D {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 bottom;
    /* 0x0C */ f32 right;
    /* 0x10 */ f32 left;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ UnkQuad33D corners[4];
    /* 0x58 */ char pad58[0x10];
    /* 0x68 */ igObject *ref;
} UnkRectRef33D;

/* Copies src into dst unless dst is in use (flags bit 0), marking it in use and counting the
 * reference. */
extern "C" void image2d_rect_copy(UnkRectRef33D *dst, UnkRectRef33D *src) {
    if (!(dst->flags & 1)) {
        dst->flags = src->flags | 1;
        dst->top = src->top;
        dst->bottom = src->bottom;
        dst->right = src->right;
        dst->left = src->left;
        dst->corners[0].x = src->corners[0].x;
        dst->corners[0].y = src->corners[0].y;
        dst->corners[0].z = src->corners[0].z;
        dst->corners[0].w = src->corners[0].w;
        dst->corners[1].x = src->corners[1].x;
        dst->corners[1].y = src->corners[1].y;
        dst->corners[1].z = src->corners[1].z;
        dst->corners[1].w = src->corners[1].w;
        dst->corners[2].x = src->corners[2].x;
        dst->corners[2].y = src->corners[2].y;
        dst->corners[2].z = src->corners[2].z;
        dst->corners[2].w = src->corners[2].w;
        dst->corners[3].x = src->corners[3].x;
        dst->corners[3].y = src->corners[3].y;
        dst->corners[3].z = src->corners[3].z;
        dst->corners[3].w = src->corners[3].w;
        dst->ref = src->ref;
        dst->ref->_refCount++;
    }
}

/* Releases a rectangle's texture (counted down by texture_release, deleted at 0) and resets the
 * rectangle (image2d_rect_reset). */
void image2d_rect_release(Image2DRect *slot) {
    if (slot->flags & 1) {
        if (slot->texture && texture_release(slot->texture)) {
            delete slot->texture;
        }
        slot->flags &= ~1;
    }
    image2d_rect_reset(slot);
}

/* Hands the CLUT list `value` and its count on to the slot's texture (texture_set_cluts) while
 * the slot is in use (image2d_load passes the count in a2; this function keeps it there). */
extern "C" void image2d_rect_set_cluts(Image2DRect *slot, igRef<igObjectList> value, u16 count) {
    if (slot->flags & 1) {
        texture_set_cluts(slot->texture, value, count);
    }
}
extern "C" {
void func_0033DD40(Image2DRect *slot, u32 *colors, u16 arg2, u16 arg3);
}

#ifdef NON_MATCHING
typedef struct UnkCorner33D {
    f32 x, y, z, w;
} UnkCorner33D;

/* A rectangle (bounds at 0x4-0x10) with four corner vectors at 0x18. */
typedef struct UnkRect33D {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 bottom;
    /* 0x0C */ f32 right;
    /* 0x10 */ f32 left;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ UnkCorner33D corners[4];
} UnkRect33D;

extern "C" void func_001DB8C0(igMatrix44f *m, UnkCorner33D *out, UnkCorner33D *in, s32 count);

/* When flags bit 0 is set: the rectangle's corners relative to pos, less half a pixel, at depth
 * 0, transformed in place by m (func_001DB8C0). */
extern "C" void image2d_rect_transform(UnkRect33D *rect, igMatrix44f *m, f32 *pos) {
    if (rect->flags & 1) {
        f32 x = rect->left - pos[0];
        f32 y = rect->bottom - pos[1];
        f32 w = rect->right - rect->left;
        f32 h = rect->top - rect->bottom;
        UnkCorner33D *c = rect->corners;

        c[0].x = x - 0.5f;
        c[0].y = y - 0.5f;
        c[0].z = 0.0f;
        c[0].w = 1.0f;
        c[1].x = x + w - 0.5f;
        c[1].y = y - 0.5f;
        c[1].z = 0.0f;
        c[1].w = 1.0f;
        c[2].x = x - 0.5f;
        c[2].y = y + h - 0.5f;
        c[2].z = 0.0f;
        c[2].w = 1.0f;
        c[3].x = x + w - 0.5f;
        c[3].y = y + h - 0.5f;
        c[3].z = 0.0f;
        c[3].w = 1.0f;
        func_001DB8C0(m, c, c, 4);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_rect_transform);
#endif

/* Per-frame update of one textured rectangle with the object's four colours (image2d_update
 * passes them); the rest of its 1504 bytes is not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033DD40);

#include "alchemy/igClut.h"

/* A textured quad: four corners, a 0x10-byte block passed to func_00316A20, its CLUT set. */
typedef struct UnkClutQuad33D {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char pad04[0x14];
    /* 0x18 */ UnkQuad33D corners[4];
    /* 0x58 */ char unk58[0x10];
    /* 0x68 */ UnkTexture *cluts;
} UnkClutQuad33D;

extern "C" {
void func_00316A20(void *vertices, u16 start, f32 *uv, f32 *pos, void *arg4, s32 count, s32 arg6, f32 z);
void store_s32(s32 *slot, s32 value);
void scene_list_append(UnkRenderer33D *scene, s32 list, UnkDrawState33D *cmd);
UnkDrawState33D *image2d_rect_draw(UnkClutQuad33D *quad, s32 list, s32 index, s32 clut, u32 flags);
}
/* Draws a rectangle as a CLUT quad: four vertices, the CLUT picked by index, and a type-3 draw
 * command appended with scene_list_append. */
UnkDrawState33D *image2d_rect_draw(UnkClutQuad33D *quad, s32 list, s32 index, s32 clut, u32 flags) {
    u16 start;
    f32 uv[8];
    f32 pos[8];
    UnkTexture *set;
    UnkDrawState33D *cmd;
    UnkRenderer33D *scene;
    void *vertices;

    if (!(quad->flags & 1)) {
        return NULL;
    }
    scene = g_scene;
    vertices = scene->vertices;
    start = scene->vertexCount;
    scene->vertexCount += 4;
    uv[0] = 0.0f;
    uv[1] = 0.0f;
    pos[0] = quad->corners[0].x;
    pos[1] = quad->corners[0].y;
    uv[2] = 1.0f;
    uv[3] = 0.0f;
    pos[2] = quad->corners[1].x;
    pos[3] = quad->corners[1].y;
    uv[4] = 0.0f;
    uv[5] = 1.0f;
    pos[4] = quad->corners[2].x;
    pos[5] = quad->corners[2].y;
    uv[6] = 1.0f;
    uv[7] = 1.0f;
    pos[6] = quad->corners[3].x;
    pos[7] = quad->corners[3].y;
    func_00316A20(vertices, start, uv, pos, quad->unk58, 4, 1, quad->corners[0].z);
    set = quad->cluts;
    if ((set->flags & 6) && clut >= 0 && clut < set->clutCount) {
        igObject *object = ((igObject **)set->cluts->_data)[clut];
        igClut *cast;

        if (object != NULL && ig_object_is_of_type(object, igClut::_Meta)) {
            cast = (igClut *)object;
        } else {
            cast = NULL;
        }
        set->clut = cast;
        set->clutHandle = set->clutHandles[clut];
    }
    scene = g_scene;
    cmd = &scene->cmds[scene->cmdCount++];
    cmd->type = 3;
    cmd->user = NULL;
    cmd->index = -1;
    cmd->callback = NULL;
    cmd->prim = 4;
    store_s32(&cmd->index, index);
    cmd->unk14 = start;
    cmd->unk16 = 2;
    cmd->flags = flags & 0x60000000;
    cmd->texture = quad->cluts->texture;
    cmd->unk24 = quad->cluts->clutHandle;
    scene_list_append(g_scene, list, cmd);
    return cmd;
}

/* UnkLight's constructor: grey colour slots, then the reset of image2d_reset. Returns the
 * object. */
extern "C" UnkLight *image2d_init(UnkLight *light) {
    UnkLightColor *c = light->slots;
    UnkLightColor *end = light->slots + 4;

    do {
        c->r = 0xCD;
        c->g = 0xCD;
        c->b = 0xCD;
        c->a = 0x80;
        c->unk4 = 0;
        c->next = 0;
        c++;
    } while (c != end);
    light->flags = 0;
    image2d_reset(light);
    return light;
}

UnkLight::~UnkLight() {
    image2d_free(this);
}

/* 1 when the entry is in use (flag bit 0) and an animation runs on its address range
 * (anim_find_in_range), else 0. */
extern "C" bool image2d_is_animating(UnkBankEntry33D *entry) {
    if (!(entry->flags & 1)) {
        return false;
    }
    return anim_find_in_range((u32)entry, (u32)(entry + 1)) ? 1 : 0;
}

extern "C" void image2d_update_pose(UnkLight *light);

/* Copies the corner of each entry that sits at a corner of the light's area (0x40 by 0x42) to
 * that corner's slot of out. */
extern "C" void image2d_get_corners(UnkLight *light, UnkVec4f33D *out) {
    Image2DRect *e;
    s32 i;

    if (light->flags & 1) {
        e = light->entries;
        image2d_update_pose(light);
        for (i = 0; i < light->rectCount; i++, e++) {
            if (e->unk10 == 0.0f && e->unk4 == 0.0f) {
                out[0].x = e->corners[0].x;
                out[0].y = e->corners[0].y;
                out[0].z = e->corners[0].z;
                out[0].w = e->corners[0].w;
            } else if (e->unk10 == (f32)light->unk40 && e->unk4 == 0.0f) {
                out[1].x = e->corners[1].x;
                out[1].y = e->corners[1].y;
                out[1].z = e->corners[1].z;
                out[1].w = e->corners[1].w;
            } else if (e->unk10 == 0.0f && e->unk4 == (f32)light->unk42) {
                out[2].x = e->corners[2].x;
                out[2].y = e->corners[2].y;
                out[2].z = e->corners[2].z;
                out[2].w = e->corners[2].w;
            } else if (e->unk10 == (f32)light->unk40 && e->unk4 == (f32)light->unk42) {
                out[3].x = e->corners[3].x;
                out[3].y = e->corners[3].y;
                out[3].z = e->corners[3].z;
                out[3].w = e->corners[3].w;
            }
        }
    }
}

#ifdef NON_MATCHING
/* NonMatching: 2.3 keeps rectCount in a register across the loop and lays the texture test out as
 * one beqz; see docs/hard-functions.md */
/* Sums the texture bytes (unkA * unkC * unkE / 8) of every entry whose texture is set. */
extern "C" s32 image2d_texture_bytes(UnkLight *light) {
    s32 sum;
    s32 i;

    if (!(light->flags & 1)) {
        return 0;
    }
    sum = 0;
    for (i = 0; i < light->rectCount; i++) {
        UnkTexture *tex = light->entries[i].texture;
        s32 n = 0;
        if (tex->flags & 1) {
            n = (tex->width * tex->height * tex->depth) >> 3;
        }
        sum += n;
    }
    return sum;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_texture_bytes);
#endif

/* Shows (on) or hides an object in use by setting or clearing flag 8, the bit image2d_bank_queue_draw
 * needs. */
void image2d_set_visible(UnkLight *light, s32 on) {
    if (light->flags & 1) {
        if (on) {
            light->flags |= 8;
        } else {
            light->flags &= ~8;
        }
    }
}

extern "C" void xform_mirror_x(UnkLight *light, s32 flip);
extern "C" void xform_mirror_y(UnkLight *light, s32 flip);

/* Replaces (mode < 0), sets (mode > 0) or clears (mode 0) the light's flag bits 16-30 given
 * in `bits`, then applies the changed bits (as layer2d_unit_set_flags does for a unit). */
extern "C" void image2d_set_flags(UnkLight *light, u32 bits, s32 mode) {
    if (light->flags & 1) {
        if (mode < 0) {
            light->flags = (light->flags & 0x8000FFFF) | (bits & 0x7FFF0000);
        } else if (mode != 0) {
            light->flags |= bits & 0x7FFF0000;
        } else {
            light->flags &= ~bits | 0x8000FFFF;
        }
        if (bits & 0x10000) {
            xform_mirror_x(light, light->flags & 0x10000);
        }
        if (bits & 0x20000) {
            xform_mirror_y(light, light->flags & 0x20000);
        }
        if (bits & 0xB0000) {
            light->poseFlags |= 3;
        }
        if (bits & 0x60040000) {
            light->flags |= 0x100;
        }
    }
}

/* Misses: the game keeps the compare in $v1, 2.3 in $at (docs/hard-functions.md). */
void image2d_set_level(UnkLight *light, s32 level) {
    if (level < 0) {
        level = 0;
    }
    if (level >= 64) {
        level = 63;
    }
    light->level = level;
}

extern "C" void colornode_set_color(UnkLightColor *slot, void *color, s32 frames, s32 packed);

/* Sets one of a light's four colour slots (colornode_set_color), or all four when `slot` is out of
 * range, then marks the colours changed (flags 0x40000). */
extern "C" void image2d_set_color(UnkLight *light, s32 slot, void *color, s32 frames, s32 packed) {
    s32 i;
    s32 last;

    if (light->flags & 1) {
        i = (slot < 0 || slot >= 4) ? 0 : slot;
        last = (slot < 0 || slot >= 4) ? 3 : slot;
        for (; i <= last; i++) {
            colornode_set_color(&light->slots[i], color, frames, packed);
        }
        light->flags |= 0x40000;
    }
}

/* Resets an unused light (flags bit 0 clear): grey slots, its pose, depth 318. */
void image2d_reset(UnkLight *light) {
    if (!(light->flags & 1)) {
        light->flags = 0;
        light->level = 0;
        light->unk3D = 0;
        light->rectCount = 0;
        light->unk40 = 0;
        light->unk42 = 0;
        light->entries = NULL;
        light->unk88 = 0;
        light->unk8C = 0;
        light->unk8E = 0;
        light->unk90 = 0;
        light->unk92 = 0;
        light->unk94 = 0.0f;
        light->unk98 = 0.0f;
        light->slots[0].r = 0xCD;
        light->slots[0].g = 0xCD;
        light->slots[0].b = 0xCD;
        light->slots[0].a = 0x80;
        light->slots[0].unk4 = 0;
        light->slots[0].next = 0;
        light->slots[1].r = 0xCD;
        light->slots[1].g = 0xCD;
        light->slots[1].b = 0xCD;
        light->slots[1].a = 0x80;
        light->slots[1].unk4 = 0;
        light->slots[1].next = 0;
        light->slots[2].r = 0xCD;
        light->slots[2].g = 0xCD;
        light->slots[2].b = 0xCD;
        light->slots[2].a = 0x80;
        light->slots[2].unk4 = 0;
        light->slots[2].next = 0;
        light->slots[3].r = 0xCD;
        light->slots[3].g = 0xCD;
        light->slots[3].b = 0xCD;
        light->slots[3].a = 0x80;
        light->slots[3].unk4 = 0;
        light->slots[3].next = 0;
        light->unk80 = 2;
        light->self = light;
        light->unk78 = -1;
        light->unk9C = 0;
        light->wait = 0;
        light->script = 0;
        xform_reset(light);
        light->z = 318.0f;
        light->unk34 = 0;
    }
}

/* Builds an object from an id: loads the image (image_load), cuts it into textured rectangles
 * (func_0033C690, image2d_rect_setup), takes the CLUTs (texture_set_cluts_with_handles, image2d_rect_set_cluts) and counts it
 * in g_image2d_live_count. */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_load);

extern "C" {
void anim_stop_in_range(UnkLight *light, char *anim);
void func_00100110(Image2DRect *array, Image2DRect *(*destructor)(Image2DRect *, s32), void (*dealloc)(void *), s32 sized);
extern s32 g_image2d_live_count;
void *func_001003A0(void *block, Image2DRect *(*constructor)(Image2DRect *), Image2DRect *(*destructor)(Image2DRect *, s32), s32 size, s32 count);
}

/* Copies a light into one that is off: its flags (bits 0-2, turned on), settings and an entry
 * array of the same size (the runtime's array new, func_001003A0), each entry copied with its
 * texture counted (image2d_rect_copy); marks the pose changed and counts the light in g_image2d_live_count. */
extern "C" void image2d_copy(UnkLight *light, UnkLight *from) {
    s32 i;
    s32 off;
    u16 n;

    if (!(light->flags & 1)) {
        light->flags = (from->flags & 7) | 1;
        light->unk88 = from->unk88;
        light->unk8C = from->unk8C;
        light->unk8E = from->unk8E;
        light->unk92 = from->unk92;
        light->unk94 = from->unk94;
        light->unk98 = from->unk98;
        light->unk90 = from->unk90;
        light->unk40 = from->unk40;
        light->unk42 = from->unk42;
        light->rectCount = from->rectCount;
        n = light->rectCount;
        light->entries = (Image2DRect *)func_001003A0(operator_new(n * sizeof(Image2DRect) + 0x10), image2d_rect_init,
                                                     image2d_rect_destroy, sizeof(Image2DRect), n);
        light->poseFlags |= 3;
        light->slots[0].unk4 |= 1;
        i = 0;
        for (off = 0; i < light->rectCount; i++) {
            image2d_rect_copy((UnkRectRef33D *)((u8 *)light->entries + off), (UnkRectRef33D *)((u8 *)from->entries + off));
            off += sizeof(Image2DRect);
        }
        g_image2d_live_count++;
    }
}

/* Turns a light off: stops its animation, releases each entry's texture (image2d_rect_release) and
 * the entry array (the runtime's array delete, func_00100110), counts it out of g_image2d_live_count,
 * then resets it (image2d_reset). */
extern "C" void image2d_free(UnkLight *light) {
    s32 i;
    s32 off;

    if (light->flags & 1) {
        anim_stop_in_range(light, light->anim);
        if (light->entries != NULL) {
            i = 0;
            for (off = 0; i < light->rectCount; i++) {
                image2d_rect_release((Image2DRect *)((u8 *)light->entries + off));
                off += sizeof(Image2DRect);
            }
            func_00100110(light->entries, image2d_rect_destroy, image2d_rects_dealloc, 0);
        }
        light->flags &= ~1;
        g_image2d_live_count--;
    }
    image2d_reset(light);
}

/* The deallocator image2d_free hands to the array delete for the rectangle array. */
extern "C" void image2d_rects_dealloc(void *p) {
    func_0014F780(p);
}

extern "C" void image2d_run_script(UnkLight *light);
extern "C" void image2d_update_pose(UnkLight *light);
extern "C" u32 colornode_changed_bits(UnkLightColor *obj);
extern "C" u32 colornode_list_changed(UnkLightColor *c);
extern "C" void func_0033DD40(Image2DRect *slot, u32 *colors, u16 arg2, u16 arg3);
extern "C" void colornode_get_color(UnkLightColor *c, u32 *out);

/* Per-frame update of an object in use: script (image2d_run_script), pose (image2d_update_pose), then the
 * colours scaled by their parents passed to each rectangle (func_0033DD40). */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_update);

/* Whether any colour node of a list carries a change mark (colornode_changed_bits). */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", colornode_list_changed);

/* A colour node's change marks: bits 0-1 of its word at 4. */
extern "C" u32 colornode_changed_bits(UnkLightColor *obj) {
    return obj->unk4 & 3;
}

/* Updates the object's pose and world matrix (layer2d_matrix_mul, layer2d_unit_world_matrix)
 * when it changed. */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_update_pose);

/* Draws each textured rectangle of an object as a CLUT quad (image2d_rect_draw). */
extern "C" void image2d_draw(UnkLight *light) {
    u32 flags = light->flags;
    s32 i;
    s32 off;

    if (flags & 1) {
        i = 0;
        if (flags & 8) {
            for (off = 0; i < light->rectCount; i++) {
                image2d_rect_draw((UnkClutQuad33D *)((u8 *)light->entries + off), light->level, light->unk78, light->unk3D, light->flags);
                off += sizeof(Image2DRect);
            }
        }
    }
}

#ifdef NON_MATCHING
extern f32 g_frame_time;
extern "C" void xform_move_x_to(UnkLight *light, s32 arg1, s32 arg2, f32 target);
extern "C" void xform_move_y_to(UnkLight *light, s32 arg1, s32 arg2, f32 target);

/* Runs the object's script (0xA4) while its frame wait (0xA0, counted down by g_frame_time) is
 * out. */
extern "C" void image2d_run_script(UnkLight *light) {
    u8 *op;

    if ((light->flags & 1) && !(light->flags & 0x08000000)) {
        if (light->script == NULL) {
            return;
        }
        while ((op = light->script) != NULL) {
            switch (op[0]) {
            case 0x80:
                xform_move_x_to(light, 0, 0, (s16)(op[1] | (op[2] << 8)));
                op += 3;
                break;
            case 0x81:
                xform_move_y_to(light, 0, 0, (s16)(op[1] | (op[2] << 8)));
                op += 3;
                break;
            case 0x82:
                xform_move_x_to(light, 0, 0, (s8)op[1] + light->x);
                op += 2;
                break;
            case 0x83:
                xform_move_y_to(light, 0, 0, (s8)op[1] + light->y);
                op += 2;
                break;
            case 0xE0:
                op += (s8)op[1] + 1;
                break;
            case 0xE1:
                op += (s16)(op[1] | (op[2] << 8)) + 1;
                break;
            case 0xFD:
                if (light->unk9C <= 0) {
                    light->unk9C = op[1];
                }
                if (--light->unk9C > 0) {
                    op += (s16)(op[2] | (op[3] << 8)) + 2;
                } else {
                    op += 4;
                }
                break;
            case 0xFE:
                if (light->wait <= 0.0f) {
                    light->wait = (u16)(op[1] | (op[2] << 8));
                } else {
                    light->wait -= g_frame_time;
                }
                if (light->wait <= 0.0f) {
                    op += 3;
                }
                break;
            case 0xFF:
                op = NULL;
                break;
            }
            light->script = op;
            if (!(light->wait <= 0.0f)) {
                break;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_run_script);
#endif

/* Constructs the bank base: empty list, no block, count 0. Returns it. */
extern "C" UnkRec33D *func_0033FF40(UnkRec33D *rec) {
    rec->unk0 = 0;
    rec->unk4 = 0;
    rec->count = 0;
    rec->unkA = 0;
    return rec;
}

/* NonMatching: the game pads the loop's join label after a branch-likely (difference 33's open case); see docs/hard-functions.md */
extern "C" void func_00340150(UnkRec33D *rec, s32 index);

/* Releases each item that is set (func_00340150), then frees the block at unk4. */
UnkRec33D::~UnkRec33D() {
    if (unk0 != NULL) {
        s32 i;
        for (i = 0; i < count; i++) {
            if (unk0[i] != NULL) {
                func_00340150(this, i);
            }
        }
        if (unk4 != NULL) {
            func_0014F610(unk4);
        }
    }
}

/* Sets a bitset up for `count` bits: (count + 7) / 8 bytes allocated and zeroed. */
void bitset_init(Bitset *set, s32 arg1, u16 count) {
    s32 size;

    set->unk0 = arg1;
    set->count = count;
    size = (count + 7) >> 3;
    set->bits = (u8 *)operator_new(size);
    memset(set->bits, 0, size);
}

extern "C" void image2d_copy(UnkLight *light, UnkLight *from);
extern "C" void image2d_load(UnkLight *light, s32 arg1, u32 *id, u32 flags);

/* Finds a live light whose id is *id: copies it into the light at handle (image2d_copy),
 * else sets that light up from id (image2d_load). */
extern "C" void image2d_load_or_copy(UnkRec33D *rec, s32 handle, u32 *id, s32 arg3, u32 flags) {
    s32 i;
    UnkLight *light;

    for (i = 0; i < rec->count; i++) {
        light = (UnkLight *)rec->unk0[i];
        if ((light->flags & 1) && light->unk88 == *id) {
            break;
        }
    }
    if (i < rec->count) {
        image2d_copy((UnkLight *)rec->unk0[handle], (UnkLight *)rec->unk0[i]);
    } else {
        image2d_load((UnkLight *)rec->unk0[handle], arg3, id, flags);
    }
}

/* Frees the object at slot `index` of the bank (image2d_free). */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340150);

/* Called by anim2d_res_create_2d and anim2d_inst_create_2d on the bank; not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_003401E0);

/* Called by script opcode script_op_anim2d_borrow_object; not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340270);

/* NonMatching: the game makes 0xE000 with `li` and an `and` for the first test (ours `andi`); see docs/hard-functions.md */
#ifdef NON_MATCHING
extern "C" void image2d_update(UnkLight *light);

/* Per-frame update of the bank: objects at stage 0 (flags bits 13-15) are updated
 * (image2d_update), objects past stage 2 freed (func_00340150). */
extern "C" void image2d_bank_update(UnkRec33D *rec) {
    s32 i;

    for (i = 0; i < rec->count; i++) {
        UnkLight *light = (UnkLight *)rec->unk0[i];
        if ((light->flags & 0xE000) > 0x4000) {
            func_00340150(rec, i);
        } else if ((light->flags & 0xE000) == 0) {
            image2d_update(light);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_bank_update);
#endif

extern "C" void scene_list_push(UnkRenderer33D *scene, s32 list, s32 *node);

/* A light that is on (flags bit 0) and shown (bit 3). */
static inline bool func_00340390_shown(UnkLight *light) {
    return (light->flags & 1) && (light->flags & 8);
}

/* Hands every light that is on and shown, at stage 0 and without flags 0x100000 or
 * 0x4000000, to the renderer's list at its level (scene_list_push). */
extern "C" void image2d_bank_queue_draw(UnkRec33D *rec) {
    UnkLight *light;
    u8 shown;
    s32 i;

    for (i = rec->count; --i >= 0;) {
        light = (UnkLight *)rec->unk0[i];
        shown = func_00340390_shown(light);
        if (shown) {
            if (!(light->flags & 0xE000) && !(light->flags & 0x100000) && !(light->flags & 0x4000000)) {
                scene_list_push(g_scene, light->level, &light->unk78);
            }
        }
    }
}

#ifdef NON_MATCHING
/* Moves every entry at stage 1 or 2 (flags bits 13-15) on to the next stage. The game keeps
 * 0xE000 in a register for the stage test (docs/hard-functions.md). */
extern "C" void image2d_bank_step_stages(UnkBankList33D *list) {
    s32 i;
    for (i = 0; i < list->count; i++) {
        u32 *p = &list->entries[i]->flags;
        u32 flags = *p;
        u32 stage = flags & 0xE000;
        if (stage >= 0x2000 && stage <= 0x4000) {
            *p = (flags & ~0xE000) | ((flags + 0x2000) & 0xE000);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_bank_step_stages);
#endif

#ifdef NON_MATCHING
extern "C" {
void scene_load_matrices(UnkRenderer33D *scene);
}

/* Draws the CLUT quads (image2d_rect_draw, as image2d_draw) of every light that is on and shown,
 * at stage 0 and with flag 0x100000, starting the renderer's frame (scene_load_matrices) before the
 * first; whether any was drawn. */
extern "C" s32 image2d_bank_draw_quads(UnkRec33D *rec) {
    UnkLight *light;
    u8 shown;
    s32 i;
    UnkLight *drawn;
    s32 j;
    igVisualContext *context;
    s32 off;

    context = NULL;

    for (i = rec->count; --i >= 0;) {
        light = (UnkLight *)rec->unk0[i];
        shown = func_00340390_shown(light);
        if (shown) {
            if (!(light->flags & 0xE000) && (light->flags & 0x100000)) {
                if (context == NULL) {
                    context = g_scene->context;
                    scene_load_matrices(g_scene);
                }
                drawn = (UnkLight *)rec->unk0[i];
                u32 flags = drawn->flags;

                if (flags & 1) {
                    j = 0;
                    if (flags & 8) {
                        for (off = 0; j < drawn->rectCount; j++) {
                            image2d_rect_draw((UnkClutQuad33D *)((u8 *)drawn->entries + off), drawn->level,
                                          drawn->unk78, drawn->unk3D, drawn->flags);
                            off += sizeof(Image2DRect);
                        }
                    }
                }
            }
        }
    }
    return context != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", image2d_bank_draw_quads);
#endif

/* Points igBlendFunctionAttr's abstract proxy at this module's factory (D_005032F0) when there
 * is one. */
extern "C" void func_00340610(void) {
    if (D_005032F0) {
        _Meta__19igBlendFunctionAttr->_abstractProxy = D_005032F0;
    }
}

#ifdef NON_MATCHING
/* ssExBlendFunctionAttr's 0x2C slot: igBlendFunctionAttr's own, clearing this unit's cached pointer. */
extern "C" void func_00340630(ssExBlendFunctionAttr *self) {
    if (!func_0015D920(self->getMeta(), true)) {
        D_005032E8 = NULL;
    }
    self->igBlendFunctionAttr::vfunc2C();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340630);
#endif

/* Returns the meta held at _Meta__21ssExBlendFunctionAttr (an ss* class's getMeta slot). */
extern "C" void *func_00340680(void) {
    return _Meta__21ssExBlendFunctionAttr;
}

/* Passes slot 0x30 on to igObject's own (reset). */
extern "C" void func_00340690(ssExBlendFunctionAttr *self, bool reset) {
    self->igObject::vfunc30(reset);
}

#ifdef NON_MATCHING
extern "C" {
extern char D_00459190[];
void func_001B8B80(void *attr, s32 arg);
void func_003406A0(ssExBlendFunctionAttr *self, igVisualContext *context);
}
/* ssExBlendFunctionAttr's 0x60 slot: takes the context's blend source and destination, and
   finds the context's "igMultiTextureExt" extension (D_005032E8) on first use, then passes it
   to func_001B8B80 with 0. NonMatching: one argument-move pair and v0/v1; see docs/hard-functions.md */
void func_003406A0(ssExBlendFunctionAttr *self, igVisualContext *context) {
    self->setSrc(context->vfunc260());
    self->setDst(context->vfunc268());
    if (D_005032E8 == NULL) {
        D_005032E8 = context->vfunc60(D_00459190);
    }
    func_001B8B80(D_005032E8, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_003406A0);
#endif

extern "C" {
void func_001B8B80(void *attr, s32 arg);
void func_001B8B90(void *attr, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_00340760(ssExBlendFunctionAttr *self, igVisualContext *context);
}
/* ssExBlendFunctionAttr's 0x58 slot: sets the blend on the context, using the shared attr
   (D_005032E8) with the colour's alpha for the modes it handles itself. */
void func_00340760(ssExBlendFunctionAttr *self, igVisualContext *context) {
    if (!self->_haveVertexColor) {
        if (self->_src == 0 && self->_dst == 3) {
            func_001B8B80(D_005032E8, 1);
            func_001B8B90(D_005032E8, 2, 0, 0, 1, 0x80, 0);
        } else {
            func_001BD000(context, self->_src, self->_dst, self->_blendConstant, self->_blendStage);
        }
    } else {
        igVec4f color;
        context->vfunc190(color);
        s32 alpha = (u8)(128.0f * color.w);
        if (self->_src == 4 && self->_dst == 5) {
            func_001B8B80(D_005032E8, 1);
            func_001B8B90(D_005032E8, 0, 1, 2, 1, alpha, 0);
        } else if (self->_src == 4 && self->_dst == 1) {
            func_001B8B80(D_005032E8, 1);
            func_001B8B90(D_005032E8, 0, 2, 2, 1, alpha, 0);
        } else if (self->_src == 0 && self->_dst == 3) {
            func_001B8B80(D_005032E8, 1);
            func_001B8B90(D_005032E8, 2, 0, 2, 1, alpha, 0);
        } else {
            func_001B8B80(D_005032E8, 0);
            ((igPsx2VisualContext *)context)->igPsx2VisualContext::vfunc26C(self->_src, self->_dst);
        }
    }
}

#ifdef NON_MATCHING
#include "alchemy/ssBlendFunctionAttr.h"
extern "C" {
extern char D_004591B0[];
extern void *D_005032F8;
void func_00340950(ssBlendFunctionAttr *self, igVisualContext *context);
}
/* ssBlendFunctionAttr's 0x60 slot: as ssExBlendFunctionAttr's, with the alpha reset to 1.0
   and its own extension pointer (D_005032F8). NonMatching: as func_003406A0. */
void func_00340950(ssBlendFunctionAttr *self, igVisualContext *context) {
    self->setSrc(context->vfunc260());
    self->setDst(context->vfunc268());
    self->_alpha = 1.0f;
    if (D_005032F8 == NULL) {
        D_005032F8 = context->vfunc60(D_004591B0);
    }
    func_001B8B80(D_005032F8, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340950);
#endif

#include "alchemy/ssBlendFunctionAttr.h"
#include "alchemy/igMetaField.h"
extern igMetaField *igMaterialAttr_k_diffuse;
extern "C" {
extern void *D_005032F8;
void func_00340A10(ssBlendFunctionAttr *self, igVisualContext *context);
}
/* ssBlendFunctionAttr's 0x58 slot: as ssExBlendFunctionAttr's, its alpha taken from the linked
   material's diffuse colour when there is one. */
void func_00340A10(ssBlendFunctionAttr *self, igVisualContext *context) {
    if (!self->_haveVertexColor) {
        if (self->_src == 0 && self->_dst == 3) {
            func_001B8B80(D_005032F8, 1);
            func_001B8B90(D_005032F8, 2, 0, 0, 1, 0x80, 0);
        } else {
            func_001BD000(context, self->_src, self->_dst, self->_blendConstant, self->_blendStage);
        }
    } else {
        if (self->_linkMaterial != NULL) {
            self->_alpha =
                ((igVec4f *)((char *)self->_linkMaterial + igMaterialAttr_k_diffuse->_offset))->w;
        }
        s32 alpha = (u8)(128.0f * self->_alpha);
        if (self->_src == 4 && self->_dst == 5) {
            func_001B8B80(D_005032F8, 1);
            func_001B8B90(D_005032F8, 0, 1, 2, 1, alpha, 0);
        } else if (self->_src == 4 && self->_dst == 1) {
            func_001B8B80(D_005032F8, 1);
            func_001B8B90(D_005032F8, 0, 2, 2, 1, alpha, 0);
        } else if (self->_src == 0 && self->_dst == 3) {
            func_001B8B80(D_005032F8, 1);
            func_001B8B90(D_005032F8, 2, 0, 2, 1, alpha, 0);
        } else {
            func_001B8B80(D_005032F8, 0);
            ((igPsx2VisualContext *)context)->igPsx2VisualContext::vfunc26C(self->_src, self->_dst);
        }
    }
}

/* Returns the meta held at _Meta__19ssBlendFunctionAttr (an ss* class's getMeta slot). */
extern "C" void *func_00340C10(void) {
    return _Meta__19ssBlendFunctionAttr;
}
