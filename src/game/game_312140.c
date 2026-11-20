/* Scene helpers the game uses around Alchemy: look angles of a direction, scene-graph walks
 * (world matrices, blend-material links, group child moves), the attribute makers that add
 * render-state attributes to an igAttrSet (attrlist_*), igGeometryAttr creation and the vertex
 * writers that fill a vertex array's positions, colours and uvs. */
#include "common.h"
#include "game/scene.h"
#include "alchemy/igBlendStateAttr.h"
#include "alchemy/ssBlendFunctionAttr.h"
#include "alchemy/igDepthWriteStateAttr.h"
#include "alchemy/igDepthStateAttr.h"
#include "alchemy/igCullFaceAttr.h"
#include "alchemy/igMaterialModeAttr.h"
#include "alchemy/igTextureAttr.h"
#include "alchemy/igTextureBindAttr.h"
#include "alchemy/igGeometryAttr.h"
#include "alchemy/igTransform.h"
#include "alchemy/igMatrixStack.h"
#include "alchemy/igDataPumpInfo.h"
#include "alchemy/igDataPumpList.h"
#include "alchemy/igActor.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igAttrList.h"
#include "alchemy/igAppearance.h"
#include "alchemy/igSkin.h"
#include "game/orient.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A device class called through its vtable. MWCC's vtables start with 8 bytes (RTTI and
 * offset), so the first virtual function is at 0x08; only unk68 is known. */
struct VtxLock;

class UnkDevice {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void lock(VtxLock *lock, s32 arg); /* 0x64 */
    virtual void unk68(VtxLock *lock, s32 arg);
};

/* A lock request on one of a vertex array's streams (the device's slot 0x64 locks it and fills
 * in the data pointer and stride, slot 0x68 unlocks it). */
typedef struct VtxLock {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 type; /* 0 positions, 2 colours, 3 texture coordinates */
    /* 0x08 */ s32 first;
    /* 0x0C */ s32 count;
    /* 0x10 */ u8 *data;
    /* 0x14 */ s32 stride;
    /* 0x18 */ s32 unk18;
} VtxLock;

typedef struct VtxPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} VtxPos;

typedef struct VtxColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} VtxColor;

typedef struct UnkVtxUv {
    /* 0x00 */ f32 u;
    /* 0x04 */ f32 v;
} UnkVtxUv;

/* A vertex writer: vtxwriter_lock locks the streams of `device`, vtxwriter_put_quad writes a quad,
 * vtxwriter_unlock unlocks them. */
typedef struct VtxWriter {
    /* 0x00 */ UnkDevice *device;
    /* 0x04 */ u8 *uvs;
    /* 0x08 */ u8 *positions;
    /* 0x0C */ u8 *colors;
    /* 0x10 */ s32 uvStride;
    /* 0x14 */ s32 positionStride;
    /* 0x18 */ s32 colorStride;
    /* 0x1C */ VtxLock uvLock;
    /* 0x38 */ VtxLock positionLock;
    /* 0x54 */ VtxLock colorLock;
} VtxWriter;

/* A reference-counted Alchemy object (made by instantiateFromPool__18igTextureStateAttrFP12igMemoryPool, freed by ig_object_release) with
 * the slots after igObject's that this unit calls; held through igRef. */
class UnkRefObject : public igObject {
public:
    virtual s32 unk54(); /* a node's parent count */
    virtual UnkRefObject *unk58(s32 index); /* a node's parent */
    virtual s32 unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78(s32 arg);
    virtual void unk7C(void *arg);
};

/* Attributes whose slot 0x7C takes a value (igCullFaceAttr, ssBlendFunctionAttr) where
 * igTextureBindAttr's takes the texture. */
class UnkValueAttr {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78(s32 arg);
    virtual void unk7C(s32 value);
};

/* The vertex format word igGeometryAttr's slot 0x78 takes (geomattr_create): bit 0 positions,
 * bit 1 normals, bit 2 colours, bits 16-19 the number of texture coordinate sets. */
class UnkVertexFormat {
public:
    void setPositions(bool on) {
        if (on) {
            value |= 1;
        } else {
            value &= ~1;
        }
    }
    void setColors(bool on) {
        if (on) {
            value |= 4;
        } else {
            value &= ~4;
        }
    }
    void setNormals(bool on) {
        if (on) {
            value |= 2;
        } else {
            value &= ~2;
        }
    }
    void setUvSets(u8 count) {
        value &= 0xFFF0FFFF;
        value |= count << 16;
    }

    /* 0x00 */ u32 value;
};

/* igGeometryAttr's slots 0x78 (make the vertex array) and 0x94 (set the primitives), a view. */
class UnkGeometryAttr {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void configure(UnkVertexFormat *format, s32 vertexCount, s32 arg2, void *context); /* 0x78 */
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void setPrimitives(s32 primitive, s32 count, s32 first); /* 0x94 */
};

/* The attribute attrlist_add_material_mode sets the mode of (a view). */
class UnkMaterialModeAttr : public UnkRefObject {
public:
    /* 0x08 */ char pad08[4];
    /* 0x0C */ s32 mode;
};

/* ssBlendFunctionAttr with its counted material reference at 0x2C (node_link_blend_materials), a view. */
class UnkBlendFunctionView : public UnkRefObject {
public:
    /* 0x08 */ char pad08[0x20];
    /* 0x28 */ u8 haveVertexColor;
    /* 0x29 */ char pad29[3];
    /* 0x2C */ igRef<UnkRefObject> material;
};

typedef struct UnkOwner {
    /* 0x00 */ char pad00[0x20];
    /* 0x20 */ void *attributes; /* attribute list (igAttrSet) */
} UnkOwner;

/* An Alchemy data list: the count at 0x08, the untyped element array at 0x10 (a typed list
 * casts it to its element type). */
typedef struct UnkList {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 capacity;
    /* 0x10 */ void *data;
} UnkList;

/* A node with children (an igGroup: the child list at 0x1C), a view. */
class UnkGroupView : public UnkRefObject {
public:
    /* 0x08 */ char pad08[0x14];
    /* 0x1C */ struct UnkList *children;
};
/* A transform's source, an igTransformSequence (slot 0xFC is its getAnimationDuration), a view. */
/* A transform's source (slot 0xFC returns a count node_tree_anim_duration takes the maximum of), a view. */
class UnkSourceView {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void getMatrix(igMatrix44f *matrix, s64 time); /* 0x54 */
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void unkC8();
    virtual void unkCC();
    virtual void unkD0();
    virtual void unkD4();
    virtual void unkD8();
    virtual void unkDC();
    virtual void unkE0();
    virtual void unkE4();
    virtual void unkE8();
    virtual void unkEC();
    virtual void unkF0();
    virtual void unkF4();
    virtual void unkF8();
    virtual s32 getAnimationDuration(); /* igTransformSequence::getAnimationDuration (long) */
};

/* An igTransform: its source at 0x68, a view. */
class UnkTransformView : public UnkRefObject {
public:
    /* 0x08 */ char pad08[0x18];
    /* 0x20 */ igMatrix44f matrix;
    /* 0x60 */ char pad60[8];
    /* 0x68 */ UnkSourceView *source;
};

typedef struct AttrSetView {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ UnkList *children;
    /* 0x20 */ UnkList *attributes;
} AttrSetView;

extern "C" {

extern void *_Meta__7igGroup;
extern void *_Meta__9igAttrSet;
extern void *_Meta__19ssBlendFunctionAttr;
extern void *_Meta__14igMaterialAttr;
extern s32 D_004419E0[];
extern s32 D_004419E4[];

UnkRefObject *instantiateFromPool__18igTextureStateAttrFP12igMemoryPool(s32 arg);
s32 ig_object_is_of_type(UnkRefObject *object, void *meta);
UnkRefObject *attrlist_get(AttrSetView *owner, s32 index);
UnkRefObject *group_get_child(AttrSetView *owner, s32 index);
s32 group_child_count(AttrSetView *owner);
UnkRefObject *group_cast(UnkRefObject *object);
UnkRefObject *objlist_get(UnkList *list, s32 index);
void func_00161B00(void *arg0, UnkRefObject *object);
void vtxwriter_lock(VtxWriter *holder, UnkDevice *device, u32 flags, s32 first, s32 count);
void vtxwriter_unlock(VtxWriter *holder);
void vtxwriter_put_quad(VtxWriter *holder, VtxPos *positions, VtxColor *colors, UnkVtxUv *uvs);
void attrlist_add_texture_state(UnkOwner *owner, s32 arg);
UnkRefObject *instantiateFromPool__19igLightingStateAttrFP12igMemoryPool(void *pool);
igRef<ssBlendFunctionAttr> attrlist_add_blend_function(UnkOwner *owner, s32 flags, u32 mode);
VtxLock *func_001A6FF0(VtxLock *lock);
s32 vtx_write_rect(UnkDevice *vertices, s32 start, f32 *rect, VtxColor *colors, s32 step, f32 z);
igResult func_00161CD0(void *list, UnkRefObject *item, s32 arg);
void func_00214250(void *group, UnkRefObject *child);
void func_00214590(void *group, UnkRefObject *child);
igRef<UnkRefObject> func_002143F0(UnkGroupView *group, s32 index);
s32 attrlist_remove_type(AttrSetView *owner, void *meta);
UnkRefObject *attrlist_find_type(AttrSetView *owner, void *meta);
UnkRefObject *group_wrap_children(UnkRefObject *node, UnkRefObject *target);
UnkGroupView *group_take_children(UnkGroupView *group, UnkGroupView *source);
UnkRefObject *attrlist_find_type_inherited(AttrSetView *owner, void *meta);
void node_link_blend_materials(UnkRefObject *node);
s32 node_tree_anim_duration(UnkRefObject *node, s32 depth);
void node_get_world_matrix(igMatrix44f *out, UnkRefObject *node, s64 frame);
/* Writes count vertices from start: positions from the x/y points at depth z and colours packed RGBA (stepping colors by step). */
void vtx_write_points_2d(UnkDevice *vertices, s32 start, UnkVtxUv *points, VtxColor *colors, u32 count,
                   s32 step, f32 z);
/* Writes count vertices from start: x/y/z positions and colours packed RGBA (stepping colors by step). */
void vtx_write_points(UnkDevice *vertices, s32 start, VtxPos *points, VtxColor *colors, u32 count,
                   s32 step);
void func_00312140(void);
igRef<UnkRefObject> attrlist_add_blend_state(UnkOwner *owner, s32 mode);
igRef<igTextureAttr> attrlist_add_texture_bind(UnkOwner *owner, s32 image);
void attrlist_add_lighting_state(UnkOwner *owner, s32 value);
igRef<UnkRefObject> attrlist_add_depth_write_state(UnkOwner *owner, s32 enabled);
void attrlist_add_depth_state(UnkOwner *owner, s32 enabled);
igRef<UnkRefObject> attrlist_add_cull_face(UnkOwner *owner);
void attrlist_add_material_mode(UnkOwner *owner, s32 mode);
s32 func_00316530(void *a, void *b);
igRef<UnkRefObject> geomattr_create(s32 primitive, s32 count, s32 vertexCount, u32 flags);
void *func_003174A0(void **p);
void *func_003174B0(void **p);
void *func_00317880(void **p);

}

/* Inline type tests, one per class (the game repeats them in group_wrap_children, node_link_blend_materials,
 * node_tree_anim_duration and more; the meta is read after the null test). group_cast is the
 * out-of-line one of igGroup (_Meta__7igGroup). */
static inline UnkRefObject *UnkGroup_cast(UnkRefObject *object) {
    if (object != NULL && ig_object_is_of_type(object, _Meta__7igGroup)) {
        return object;
    }
    return NULL;
}

/* The child count (the game reads it again on every pass). */
static inline s32 UnkGroup_count(UnkGroupView *group) {
    s32 count = 0;

    if (group->children != NULL) {
        count = group->children->count;
    }
    return count;
}

static inline UnkRefObject *UnkAttrSet_cast(UnkRefObject *object) {
    if (object != NULL && ig_object_is_of_type(object, _Meta__9igAttrSet)) {
        return object;
    }
    return NULL;
}

static inline UnkRefObject *UnkTransform_cast(UnkRefObject *object) {
    if (object != NULL && ig_object_is_of_type(object, igTransform::_Meta)) {
        return object;
    }
    return NULL;
}

/* An empty function; msg_glyphs_add_glyph calls it (role unknown). */
void func_00312140(void) {
}

extern "C" void func_001DA4B0(igMatrix44f *m, f32 x, f32 y, f32 z);
extern "C" void func_001DD370(igVec4f *dst, igVec4f *src, igMatrix44f *m);
extern "C" f32 sqrtf(f32 x);
/* out = D_004FE090 transformed by the rotation matrix of the three angles (0x1DA4B0,
   0x1DD370), then scaled to unit length over all four components. */
extern "C" void math_angles_to_direction(igVec4f *out, igVec3f *angles) {
    igMatrix44f m;
    func_001DA4B0(&m, angles->x, angles->y, angles->z);
    *out = D_004FE090;
    func_001DD370(out, out, &m);
    f32 inv = 1.0f / sqrtf(out->x * out->x + out->y * out->y + out->z * out->z + out->w * out->w);
    out->x *= inv;
    out->y *= inv;
    out->z *= inv;
    out->w *= inv;
}

/* Misses on one reload and the D_004FE090 dot's operand order (docs/hard-functions.md). */
#ifdef NON_MATCHING
extern "C" f32 asinf(f32 x);
extern "C" f32 acosf(f32 x);
extern "C" void func_001DC880(igVec4f *out, const igVec4f *a, const igVec4f *b);
extern "C" const igVec4f D_004373E0;

static inline f32 dot3(const igVec4f &a, const igVec4f &b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Look angles of a direction: pitch from the asin of y over the length; yaw from the acos of
   the direction's xz part (normalised, projected on the unit direction) against D_004FE090,
   its sign from the cross product's y; z 0, w 1. */
void math_direction_to_angles(igVec4f *out, const igVec4f *direction) {
    f32 len = sqrtf(direction->x * direction->x + direction->y * direction->y +
                    direction->z * direction->z + direction->w * direction->w);

    if (len <= 0.0f) {
        igVec4f angles(D_004373E0);

        *out = angles;
        return;
    }
    f32 pitch = asinf(direction->y / len);
    igVec4f axis(*direction);
    axis.w = 0.0f;
    f32 inv = 1.0f / sqrtf(axis.dot(axis));
    axis.x *= inv;
    axis.y *= inv;
    axis.z *= inv;

    igVec4f flat;
    flat[0] = direction->x;
    flat[1] = direction->y;
    flat[2] = direction->z;
    flat[3] = direction->w;
    flat[1] = 0.0f;
    flat[3] = 0.0f;
    f32 scale = 1.0f / sqrtf(flat[0] * flat[0] + flat[1] * flat[1] + flat[2] * flat[2] + flat[3] * flat[3]);
    flat[0] *= scale;
    flat[1] *= scale;
    flat[2] *= scale;
    flat[3] *= scale;

    igVec4f side;
    func_001DC880(&side, &flat, &D_004FE090);
    f32 d = dot3(axis, flat);
    flat[0] *= d;
    flat[1] *= d;
    flat[2] *= d;
    flat[3] *= d;
    f32 c = dot3(flat, D_004FE090) / d;
    if (c < -1.0f) {
        c = -1.0f;
    }
    if (c > 1.0f) {
        c = 1.0f;
    }
    f32 yaw;
    if (side.y < 0.0f) {
        yaw = acosf(c);
    } else {
        yaw = -acosf(c);
    }
    out->x = pitch;
    out->y = yaw;
    out->z = 0.0f;
    out->w = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", math_direction_to_angles);
#endif

/* Fills out with a smooth curve through the count points (16 bytes apart) of points: steps vec3s
 * per segment, count - 1 segments; returns the number written. effect_update calls it twice with
 * its two point rings (steps = 0x200 / count).
 * Each point's tangent is half the sum of the unit directions to its neighbours (the end points have
 * their own cases, not read). For each segment the two tangents are scaled by 2.5 times the segment's length
 * times a share from their dot products with the segment's direction, and steps points of a cubic
 * between the two ends are written (the basis is not read). */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", effect_trail_curve);

#ifdef NON_MATCHING
/* Walks the tree under node: in each igAttrSet whose ssBlendFunctionAttr has _haveVertexColor set, links the set's igMaterialAttr (attrlist_find_type_inherited) as the blend's _linkMaterial. */
void node_link_blend_materials(UnkRefObject *node) {
    void *meta = _Meta__9igAttrSet;
    UnkGroupView *group;
    s32 i;

    if (meta == node->getMeta()) {
        AttrSetView *set = (AttrSetView *)UnkAttrSet_cast(node);
        UnkBlendFunctionView *attr = (UnkBlendFunctionView *)attrlist_find_type(set, _Meta__19ssBlendFunctionAttr);

        if (attr != NULL && attr->haveVertexColor) {
            UnkRefObject *material = attrlist_find_type_inherited(set, _Meta__14igMaterialAttr);

            if (material != NULL) {
                attr->material = material;
            }
        }
    }
    group = (UnkGroupView *)UnkGroup_cast(node);
    if (group != NULL) {
        for (i = 0; i < UnkGroup_count(group); i++) {
            node_link_blend_materials(((UnkRefObject **)group->children->data)[i]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_link_blend_materials);
#endif

#ifdef NON_MATCHING
/* A meta field (igMetaField view): its object's member at `offset`. */
class UnkMetaFieldView : public UnkRefObject {
public:
    /* 0x08 */ s32 offset;
};

extern "C" {
extern void *_Meta__20igObjectRefMetaField;
extern void *_Meta__15igLongMetaField;
extern void *_Meta__30igDataPumpVec4fLinearInterface;
extern void *_Meta__16igDataPumpSource;
extern char D_004418A0[]; /* "_dpi" */
extern char D_004418A8[]; /* "_source" */
extern char D_004418B0[]; /* "_timeDuration" */
/* The meta object's field of that name (0x15DB50). */
UnkMetaFieldView *func_0015DB50(void *meta, const char *name);
}

static inline UnkMetaFieldView *UnkObjectRefField_cast(UnkMetaFieldView *field) {
    if (field != NULL && ig_object_is_of_type(field, _Meta__20igObjectRefMetaField)) {
        return field;
    }
    return NULL;
}

static inline UnkMetaFieldView *UnkLongField_cast(UnkMetaFieldView *field) {
    if (field != NULL && ig_object_is_of_type(field, _Meta__15igLongMetaField)) {
        return field;
    }
    return NULL;
}

/* An object's member through its meta field of that name. */
static inline UnkRefObject *UnkObject_refField(UnkRefObject *object, char *name) {
    UnkMetaFieldView *field = UnkObjectRefField_cast(func_0015DB50(object->getMeta(), name));
    return *(UnkRefObject **)((u8 *)object + field->offset);
}

static inline s64 UnkObject_longField(UnkRefObject *object, char *name) {
    UnkMetaFieldView *field = UnkLongField_cast(func_0015DB50(object->getMeta(), name));
    return *(s64 *)((u8 *)object + field->offset);
}

static inline UnkRefObject *UnkPumpInterface_cast(UnkRefObject *object) {
    if (object != NULL && ig_object_is_of_type(object, _Meta__30igDataPumpVec4fLinearInterface)) {
        return object;
    }
    return NULL;
}

static inline UnkRefObject *UnkPumpSource_cast(UnkRefObject *object) {
    if (object != NULL && ig_object_is_of_type(object, _Meta__16igDataPumpSource)) {
        return object;
    }
    return NULL;
}

/* The time duration of the last data pump's source: each pump's "_dpi" interface, its
   "_source" and that source's "_timeDuration", found through the meta fields. */
extern "C" s64 datapump_info_get_duration(igDataPumpInfo *info) {
    s64 duration = 0;
    igDataPumpList *list = info->getDataPumpList();
    s32 i;

    for (i = 0; i < list->getCount(); i++) {
        UnkRefObject *pump = (UnkRefObject *)list->get(i);
        UnkRefObject *dpi = UnkPumpInterface_cast(UnkObject_refField(pump, D_004418A0));
        UnkRefObject *source = UnkPumpSource_cast(UnkObject_refField(dpi, D_004418A8));

        duration = UnkObject_longField(source, D_004418B0);
    }
    return duration;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", datapump_info_get_duration);
#endif

#ifdef NON_MATCHING
/* Returns the longest getAnimationDuration of the igTransformSequences driving the igTransforms under node,
 * or depth when that is larger (callers pass 0); cam_anim_play and cam_anim_start store it as the length. */
s32 node_tree_anim_duration(UnkRefObject *node, s32 depth) {
    void *meta = igTransform::_Meta;
    UnkGroupView *group;
    s32 i;

    if (node->getMeta() == meta) {
        UnkTransformView *transform =
            (UnkTransformView *)UnkTransform_cast(node);
        UnkSourceView *source = transform->source;

        if (source != NULL) {
            s32 value = source->getAnimationDuration();

            if (depth < value) {
                depth = value;
            }
        }
    }
    group = (UnkGroupView *)UnkGroup_cast(node);
    if (group != NULL) {
        for (i = 0; i < UnkGroup_count(group); i++) {
            depth = node_tree_anim_duration(((UnkRefObject **)group->children->data)[i], depth);
        }
    }
    return depth;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_tree_anim_duration);
#endif

/* node_tree_clone's pump copy: for each data pump in the pump info src (arg1) whose _destObj is the
 * old node (arg0), makes a new igDataPump that drives the same _destMetaFieldName of the new node
 * (arg2, setDestination) and adds it to the pump info dest (arg3, addDataPump). Its interface ("_dpi")
 * is a new object of the old one's kind (Vec4f linear, Float linear, Vec3f linear or Vec4f bezier)
 * sharing the old "_source"; a pump with another interface kind is copied without one. */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", datapump_info_copy_node_pumps);

#ifdef NON_MATCHING
/* NonMatching: the igAttrSet loop keeps &_attributes in a register; see docs/hard-functions.md */
/* Moves from igDataPumpInfo src to dest every data pump whose _destObj is node, then does the same for
 * the nodes below it: an igAttrSet's attributes, an igActor's skinned graph (its appearance's skin) and
 * a group's children (func_00333900 is the caller). */
extern "C" void datapump_info_move_tree(igDataPumpInfo *dest, UnkRefObject *node, igDataPumpInfo *src) {
    s32 i;
    igDataPumpList *list = src->getDataPumpList();
    void *meta;

    for (i = 0; i < list->getCount(); i++) {
        igRef<igDataPump> pump = list->get(i);

        if (pump->_destObj._ptr == node) {
            dest->addDataPump(pump);
            src->removeDataPump(pump);
        }
    }
    meta = _Meta__9igAttrSet;
    if (node->getMeta() == meta) {
        for (i = 0; i < ((igAttrSet *)node)->_attributes->getCount(); i++) {
            datapump_info_move_tree(dest, (UnkRefObject *)((igAttrSet *)node)->_attributes->get(i), src);
        }
    } else {
        meta = igActor::_Meta;
        if (node->getMeta() == meta) {
            igAppearance *appearance = ((igActor *)node)->_appearance;

            if (appearance != NULL && appearance->_skin != NULL) {
                datapump_info_move_tree(dest, (UnkRefObject *)(igNode *)appearance->_skin->_skinnedGraph, src);
            }
        }
    }
    if (ig_object_is_of_type(node, _Meta__7igGroup)) {
        for (i = 0; i < UnkGroup_count((UnkGroupView *)node); i++) {
            datapump_info_move_tree(dest, ((UnkRefObject **)((UnkGroupView *)node)->children->data)[i], src);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", datapump_info_move_tree);
#endif

/* node_tree_clone's copy of an igSimpleShader (arg1) into the new one (arg0): a new igShaderData
 * with the old one's pass count (slot 0x54), and for each pass new copies of its two attribute
 * lists (func_00226B50 for the list at 0x08, func_00226C10 for the one at 0x0C). In them each
 * igMaterialAttr becomes a new one with the same ambient, diffuse, emission, specular and the
 * 0x0C value, each igColorAttr a new one with the same colour (the second list takes the copies
 * made for the first), and any other attribute is shared. Then the new shader takes the data
 * (slot 0xA8), the old "_isTransparent" (by meta field name) and the old slot 0xA4 value. */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_clone_simple_shader);

/* Fills dest, the copy node_tree_clone made of the igActor src: a new igAnimationCombiner,
 * igAppearance and igSkin, the skin's graph (src 0x2C) copied with node_tree_clone (same pump infos),
 * then the bone data through func_001FDFB0/func_001FF4A0 and the lists at 0x20-0x28 (this tail and
 * the pools D_00473B30/D_00473B38 are not read yet). */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_clone_actor);

/* Copies the scene graph under node into *out (scene_build's copy of a clip's graph); returns 0.
 * igGeometry and igInterpretedShader nodes are shared (out takes a reference); any other node becomes a
 * new object of its own meta (func_0015D610) with its name (or ""), the 0x14 value (slot 0x6C) and 0x0C.
 * igAttrSet: each attribute goes into the new set's list: an igColorAttr and an igMaterialAttr
 * (ambient, diffuse, emission, specular) as new objects, an ssBlendFunctionAttr with 0x28 set as a new
 * one with the same pair, any other attribute shared; with a destination pump info (arg3) the pumps of
 * the source pump info (arg2) that drive the old colour or material are made again for the new one (datapump_info_copy_node_pumps).
 * igTransform (slot 0x8C with the matrix at 0x20, the reference at 0x68, slot 0x90 with 0x60),
 * igBillboard (0x20-0x38), igActor (node_clone_actor), igSimpleShader (node_clone_simple_shader),
 * igModelViewMatrixBoneSelect (0x20), igBlendMatrixSelect (its index list at 0x28) and the bit-mask
 * switch D_00472980 (each bit appended with func_00202A00) copy their fields. A group's children are
 * copied by recursion and added with func_00214250; the D_00472958 group adds each copy with its
 * 64-bit key from the list at 0x20 (func_0022B160). */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_tree_clone);

void vtxwriter_lock(VtxWriter *holder, UnkDevice *device, u32 flags, s32 first, s32 count) {
    holder->device = device;
    if (flags & 1) {
        holder->positionLock.first = first;
        holder->positionLock.count = count;
        holder->positionLock.type = 0;
        holder->positionLock.unk00 = 0;
        device->lock(&holder->positionLock, 1);
        holder->positions = holder->positionLock.data;
        holder->positionStride = holder->positionLock.stride;
    } else {
        holder->positions = NULL;
    }
    if (flags & 2) {
        holder->colorLock.first = first;
        holder->colorLock.count = count;
        holder->colorLock.type = 2;
        holder->colorLock.unk00 = 0;
        device->lock(&holder->colorLock, 1);
        holder->colors = holder->colorLock.data;
        holder->colorStride = holder->colorLock.stride;
    } else {
        holder->colors = NULL;
    }
    if (flags & 8) {
        holder->uvLock.first = first;
        holder->uvLock.count = count;
        holder->uvLock.type = 3;
        holder->uvLock.unk00 = 0;
        device->lock(&holder->uvLock, 1);
        holder->uvs = holder->uvLock.data;
        holder->uvStride = holder->uvLock.stride;
    } else {
        holder->uvs = NULL;
    }
}

void vtxwriter_unlock(VtxWriter *holder) {
    if (holder->positions != NULL) {
        holder->device->unk68(&holder->positionLock, 0);
    }
    if (holder->colors != NULL) {
        holder->device->unk68(&holder->colorLock, 0);
    }
    if (holder->uvs != NULL) {
        holder->device->unk68(&holder->uvLock, 0);
    }
}

#ifdef NON_MATCHING
void vtxwriter_put_quad(VtxWriter *holder, VtxPos *positions, VtxColor *colors, UnkVtxUv *uvs) {
    *(VtxPos *)holder->positions = positions[0];
    holder->positions += holder->positionStride;
    *(VtxPos *)holder->positions = positions[1];
    holder->positions += holder->positionStride;
    *(VtxPos *)holder->positions = positions[2];
    holder->positions += holder->positionStride;
    *(VtxPos *)holder->positions = positions[3];
    holder->positions += holder->positionStride;
    if (holder->colors != NULL && colors != NULL) {
        *(u32 *)holder->colors = colors[0].r | (colors[0].g << 8) | (colors[0].b << 16) |
                                 (colors[0].a << 24);
        holder->colors += holder->colorStride;
        *(u32 *)holder->colors = colors[1].r | (colors[1].g << 8) | (colors[1].b << 16) |
                                 (colors[1].a << 24);
        holder->colors += holder->colorStride;
        *(u32 *)holder->colors = colors[2].r | (colors[2].g << 8) | (colors[2].b << 16) |
                                 (colors[2].a << 24);
        holder->colors += holder->colorStride;
        *(u32 *)holder->colors = colors[3].r | (colors[3].g << 8) | (colors[3].b << 16) |
                                 (colors[3].a << 24);
        holder->colors += holder->colorStride;
    }
    if (holder->uvs != NULL && uvs != NULL) {
        *(UnkVtxUv *)holder->uvs = uvs[0];
        holder->uvs += holder->uvStride;
        *(UnkVtxUv *)holder->uvs = uvs[1];
        holder->uvs += holder->uvStride;
        *(UnkVtxUv *)holder->uvs = uvs[2];
        holder->uvs += holder->uvStride;
        *(UnkVtxUv *)holder->uvs = uvs[3];
        holder->uvs += holder->uvStride;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", vtxwriter_put_quad);
#endif

/* Makes an ssBlendFunctionAttr from flag bits 29-30 (src/dst pair from D_004419E0) and adds it to owner's attribute list, with a blend state on when mode bit 0 is set; with no bits, only a blend state off when mode bit 0. Returns the blend function (empty when not made). */
igRef<ssBlendFunctionAttr> attrlist_add_blend_function(UnkOwner *owner, s32 flags, u32 mode) {
    igRef<ssBlendFunctionAttr> function(ssBlendFunctionAttr::instantiateFromPool(NULL),
                                        igTakeReference());

    if (flags & 0x60000000) {
        s32 index = ((flags & 0x60000000) >> 29) - 1;

        if (mode & 1) {
            igRef<UnkRefObject> blend((UnkRefObject *)igBlendStateAttr::instantiateFromPool(NULL),
                                      igTakeReference());

            blend->unk78(1);
            func_00161B00(owner->attributes, blend._ptr);
        }
        function.instantiate(NULL);
        ((UnkRefObject *)function._ptr)->unk78(D_004419E0[index * 2]);
        ((UnkValueAttr *)function._ptr)->unk7C(D_004419E4[index * 2]);
        function->_haveVertexColor = false;
        func_00161B00(owner->attributes, (UnkRefObject *)function._ptr);
    } else if (mode & 1) {
        igRef<UnkRefObject> blend((UnkRefObject *)igBlendStateAttr::instantiateFromPool(NULL),
                                  igTakeReference());

        blend->unk78(0);
        func_00161B00(owner->attributes, blend._ptr);
    }
    return function;
}

/* Makes an igBlendStateAttr (on or off), adds it to owner's attribute list when owner is given, and returns it. */
igRef<UnkRefObject> attrlist_add_blend_state(UnkOwner *owner, s32 mode) {
    igRef<UnkRefObject> attr((UnkRefObject *)igBlendStateAttr::instantiateFromPool(NULL),
                             igTakeReference());

    attr->unk78(mode);
    if (owner != NULL) {
        func_00161B00(owner->attributes, attr._ptr);
    }
    return attr;
}

/* The compiler also emits igRef<UnkRefObject>'s destructor out of line
 * (__dt__21igRef<12UnkRefObject>Fv); the original linker dead-stripped it, and tools/cc.py
 * does too. */
void attrlist_add_texture_state(UnkOwner *owner, s32 arg) {
    igRef<UnkRefObject> ref(instantiateFromPool__18igTextureStateAttrFP12igMemoryPool(0), igTakeReference());

    ref->unk78(arg);
    func_00161B00(owner->attributes, ref._ptr);
}

/* Makes an igTextureAttr for image index image and adds an igTextureBindAttr for it to owner's attribute list; returns the texture attr (none for image -1). */
igRef<igTextureAttr> attrlist_add_texture_bind(UnkOwner *owner, s32 image) {
    igRef<igTextureAttr> texture;

    if (image != -1) {
        texture.instantiate(NULL);
        texture->_texId = image;
        {
            igRef<UnkRefObject> bind((UnkRefObject *)igTextureBindAttr::instantiateFromPool(NULL),
                                     igTakeReference());

            bind->unk7C(texture._ptr);
            func_00161B00(owner->attributes, bind._ptr);
        }
    }
    return texture;
}

/* Makes an igLightingStateAttr set by value and adds it to owner's attribute list when owner is given. */
void attrlist_add_lighting_state(UnkOwner *owner, s32 value) {
    igRef<UnkRefObject> attr(instantiateFromPool__19igLightingStateAttrFP12igMemoryPool(NULL), igTakeReference());

    attr->unk78(value);
    if (owner != NULL) {
        func_00161B00(owner->attributes, attr._ptr);
    }
}

/* Makes an igDepthWriteStateAttr (on or off), adds it to owner's attribute list when owner is given, and returns it. */
igRef<UnkRefObject> attrlist_add_depth_write_state(UnkOwner *owner, s32 enabled) {
    igRef<UnkRefObject> attr((UnkRefObject *)igDepthWriteStateAttr::instantiateFromPool(NULL),
                             igTakeReference());

    attr->unk78(enabled);
    if (owner != NULL) {
        func_00161B00(owner->attributes, attr._ptr);
    }
    return attr;
}

/* Makes an igDepthStateAttr (on or off) and adds it to owner's attribute list when owner is given. */
void attrlist_add_depth_state(UnkOwner *owner, s32 enabled) {
    igRef<UnkRefObject> attr((UnkRefObject *)igDepthStateAttr::instantiateFromPool(NULL),
                             igTakeReference());

    attr->unk78(enabled);
    if (owner != NULL) {
        func_00161B00(owner->attributes, attr._ptr);
    }
}

/* Makes an igCullFaceAttr with culling off (slot 0x7C 1, slot 0x78 0), adds it to owner's attribute list when owner is given, and returns it. */
igRef<UnkRefObject> attrlist_add_cull_face(UnkOwner *owner) {
    igRef<UnkRefObject> attr((UnkRefObject *)igCullFaceAttr::instantiateFromPool(NULL),
                             igTakeReference());

    ((UnkValueAttr *)attr._ptr)->unk7C(1);
    attr->unk78(0);
    if (owner != NULL) {
        func_00161B00(owner->attributes, attr._ptr);
    }
    return attr;
}

/* Makes an igMaterialModeAttr with mode and adds it to owner's attribute list when owner is given. */
void attrlist_add_material_mode(UnkOwner *owner, s32 mode) {
    igRef<UnkRefObject> attr((UnkRefObject *)igMaterialModeAttr::instantiateFromPool(NULL),
                             igTakeReference());

    ((UnkMaterialModeAttr *)attr._ptr)->mode = mode;
    if (owner != NULL) {
        func_00161B00(owner->attributes, attr._ptr);
    }
}

#ifdef NON_MATCHING
/* Removes the first attribute of type meta from owner's attribute list; returns 1, or 0 when there is none. */
s32 attrlist_remove_type(AttrSetView *owner, void *meta) {
    s32 i;

    for (i = 0; i < owner->attributes->count; i++) {
        UnkRefObject *item = ((UnkRefObject **)owner->attributes->data)[i];

        if (item->getMeta() == meta) {
            func_00161CD0(owner->attributes, item, 0);
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", attrlist_remove_type);
#endif

#ifdef NON_MATCHING
/* Returns the first attribute of type meta in owner's attribute list, or NULL. */
UnkRefObject *attrlist_find_type(AttrSetView *owner, void *meta) {
    s32 i;

    for (i = 0; i < owner->attributes->count; i++) {
        UnkRefObject *item = ((UnkRefObject **)owner->attributes->data)[i];

        if (item->getMeta() == meta) {
            return item;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", attrlist_find_type);
#endif

/* Returns the first attribute of type meta in node's attribute list when node is an igAttrSet, else looks in its first parent (slot 0x58), and so on up the tree; NULL at the root (m2c draft). */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", attrlist_find_type_inherited);

/* Returns entry index of owner's attribute list. */
UnkRefObject *attrlist_get(AttrSetView *owner, s32 index) {
    return ((UnkRefObject **)owner->attributes->data)[index];
}

/* Returns whether the two pointers are equal (attrlist_find_type_inherited's compare). */
s32 func_00316530(void *a, void *b) {
    return b == a;
}

/* Makes an igGeometryAttr for count primitives of the given type over vertexCount vertices, with the vertex format of flags (1 positions, 2 colours, 4 normals, 8 one uv set), in the scene's visual context; returns it. */
igRef<UnkRefObject> geomattr_create(s32 primitive, s32 count, s32 vertexCount, u32 flags) {
    igRef<UnkRefObject> attr((UnkRefObject *)igGeometryAttr::instantiateFromPool(NULL),
                             igTakeReference());
    UnkVertexFormat format;

    format.value = 0;
    format.setPositions((flags & 1) ? true : false);
    format.setColors((flags & 2) ? true : false);
    format.setNormals((flags & 4) ? true : false);
    format.setUvSets((flags & 8) ? 1 : 0);
    ((UnkGeometryAttr *)attr._ptr)->configure(&format, vertexCount, 4, g_scene->context);
    ((UnkGeometryAttr *)attr._ptr)->setPrimitives(primitive, count, 0);
    return attr;
}

#ifdef NON_MATCHING
void vtx_write_points_2d(UnkDevice *vertices, s32 start, UnkVtxUv *points, VtxColor *colors, u32 count,
                   s32 step, f32 z) {
    VtxLock positionLock;
    VtxLock colorLock;
    u8 *p;
    s32 stride;
    u8 *c;
    s32 colorStride;
    u32 i;

    func_001A6FF0(&positionLock);
    func_001A6FF0(&colorLock);
    positionLock.first = start;
    positionLock.count = count;
    positionLock.type = 0;
    positionLock.unk00 = 0;
    vertices->lock(&positionLock, 1);
    colorLock.first = start;
    colorLock.count = count;
    colorLock.type = 2;
    colorLock.unk00 = 0;
    p = positionLock.data;
    stride = positionLock.stride;
    vertices->lock(&colorLock, 1);
    c = colorLock.data;
    colorStride = colorLock.stride;
    for (i = 0; i < count; i++) {
        *(UnkVtxUv *)p = *points;
        ((f32 *)p)[2] = z;
        *(u32 *)c = colors->r | (colors->g << 8) | (colors->b << 16) | (colors->a << 24);
        points++;
        p += stride;
        colors += step;
        c += colorStride;
    }
    vertices->unk68(&positionLock, 0);
    vertices->unk68(&colorLock, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", vtx_write_points_2d);
#endif

#ifdef NON_MATCHING
void vtx_write_points(UnkDevice *vertices, s32 start, VtxPos *points, VtxColor *colors, u32 count,
                   s32 step) {
    VtxLock positionLock;
    VtxLock colorLock;
    u8 *p;
    s32 stride;
    u8 *c;
    s32 colorStride;
    u32 i;

    func_001A6FF0(&positionLock);
    func_001A6FF0(&colorLock);
    positionLock.first = start;
    positionLock.count = count;
    positionLock.type = 0;
    positionLock.unk00 = 0;
    vertices->lock(&positionLock, 1);
    colorLock.first = start;
    colorLock.count = count;
    colorLock.type = 2;
    colorLock.unk00 = 0;
    p = positionLock.data;
    stride = positionLock.stride;
    vertices->lock(&colorLock, 1);
    c = colorLock.data;
    colorStride = colorLock.stride;
    for (i = 0; i < count; i++) {
        *(VtxPos *)p = *points;
        *(u32 *)c = colors->r | (colors->g << 8) | (colors->b << 16) | (colors->a << 24);
        points++;
        p += stride;
        colors += step;
        c += colorStride;
    }
    vertices->unk68(&positionLock, 0);
    vertices->unk68(&colorLock, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", vtx_write_points);
#endif

/* Writes a textured quad's vertices (uvs with the corners; image2d_rect_draw, sprite_draw); not read in detail yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316A20);

#ifdef NON_MATCHING
/* Writes a rectangle's four corners (rect: two y then two x values) at depth z and four packed colours from start; returns 4, the vertex count. */
s32 vtx_write_rect(UnkDevice *vertices, s32 start, f32 *rect, VtxColor *colors, s32 step, f32 z) {
    VtxLock positionLock;
    VtxLock colorLock;
    u8 *p;
    s32 stride;
    u8 *c;

    func_001A6FF0(&positionLock);
    func_001A6FF0(&colorLock);
    positionLock.first = start;
    positionLock.count = 4;
    positionLock.type = 0;
    positionLock.unk00 = 0;
    vertices->lock(&positionLock, 1);
    colorLock.first = start;
    colorLock.count = 4;
    colorLock.type = 2;
    colorLock.unk00 = 0;
    p = positionLock.data;
    stride = positionLock.stride;
    vertices->lock(&colorLock, 1);
    ((f32 *)p)[0] = rect[3];
    ((f32 *)p)[1] = rect[1];
    ((f32 *)p)[2] = z;
    p += positionLock.stride;
    ((f32 *)p)[0] = rect[2];
    ((f32 *)p)[1] = rect[1];
    ((f32 *)p)[2] = z;
    p += positionLock.stride;
    ((f32 *)p)[0] = rect[3];
    ((f32 *)p)[1] = rect[0];
    ((f32 *)p)[2] = z;
    p += positionLock.stride;
    ((f32 *)p)[0] = rect[2];
    ((f32 *)p)[1] = rect[0];
    ((f32 *)p)[2] = z;
    c = colorLock.data;
    *(u32 *)c = colors->r | (colors->g << 8) | (colors->b << 16) | (colors->a << 24);
    c += colorLock.stride;
    colors += step;
    *(u32 *)c = colors->r | (colors->g << 8) | (colors->b << 16) | (colors->a << 24);
    c += colorLock.stride;
    colors += step;
    *(u32 *)c = colors->r | (colors->g << 8) | (colors->b << 16) | (colors->a << 24);
    c += colorLock.stride;
    colors += step;
    *(u32 *)c = colors->r | (colors->g << 8) | (colors->b << 16) | (colors->a << 24);
    vertices->unk68(&positionLock, 0);
    vertices->unk68(&colorLock, 0);
    return 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", vtx_write_rect);
#endif

#ifdef NON_MATCHING
/* Moves every child of group node under group target, then adds target as node's child; returns node. */
UnkRefObject *group_wrap_children(UnkRefObject *node, UnkRefObject *target) {
    UnkGroupView *group = (UnkGroupView *)UnkGroup_cast(node);
    UnkRefObject *dest = UnkGroup_cast(target);

    if (group->unk5C()) {
        s32 count = group->children != NULL ? group->children->count : 0;
        s32 i;

        for (i = 0; i < count; i++) {
            UnkRefObject *child = ((UnkRefObject **)group->children->data)[0];

            func_00214250(dest, child);
            func_00214590(group, child);
        }
    }
    func_00214250(group, dest);
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", group_wrap_children);
#endif

#ifdef NON_MATCHING
/* Moves every child of source under group; returns group. */
UnkGroupView *group_take_children(UnkGroupView *group, UnkGroupView *source) {
    s32 count = source->children != NULL ? source->children->count : 0;
    s32 i;

    for (i = 0; i < count; i++) {
        func_00214250(group, ((UnkRefObject **)source->children->data)[0]);
        {
            func_002143F0(source, 0);
        }
    }
    return group;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", group_take_children);
#endif

/* Walks the group tree under node depth first, calling visit(child, arg) on each child of type meta (any child when meta is NULL); returns NULL as soon as visit returns 0, else node (as node_visit_tree_with_matrix without matrices). */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_visit_tree);

/* Returns child index of a group (the list at 0x1C). */
UnkRefObject *group_get_child(AttrSetView *owner, s32 index) {
    return ((UnkRefObject **)owner->children->data)[index];
}

/* Returns the number of children of a group, 0 without a list. */
s32 group_child_count(AttrSetView *owner) {
    return owner->children != NULL ? owner->children->count : 0;
}

/* Returns `object` if it is of the type described by _Meta__7igGroup, else NULL. */
UnkRefObject *group_cast(UnkRefObject *object) {
    if (object != NULL && ig_object_is_of_type(object, _Meta__7igGroup)) {
        return object;
    }
    return NULL;
}

/* Returns element index of an object list. */
UnkRefObject *objlist_get(UnkList *list, s32 index) {
    return ((UnkRefObject **)list->data)[index];
}

/* Returns the pointer p holds. node_visit_tree and node_find_by_name call it on a group's child list
 * reference (0x1C) to get the list; likely an inline reference getter the compiler emitted out of line. */
void *func_003174A0(void **p) {
    return *p;
}

/* Returns the pointer p holds; the same two callers use it to test a group's child list reference
 * (0x1C) for NULL before reading the list. */
void *func_003174B0(void **p) {
    return *p;
}

/* Calls visit(child, arg) on each child of group node whose meta is exactly meta, and node_visit_tree(child,
 * meta, visit, arg) on every child; returns NULL as soon as either gives 0, else node (m2c draft). */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003174C0);

/* Returns the first node below group node whose name is name (strcmp), searching each child, its children
 * and their subtrees in turn; NULL when there is none (m2c draft; cam_anim_get_view is the caller). */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_find_by_name);

extern "C" char D_004418E8[];

/* An object's name, or an empty string when it has none. */
extern "C" const char *object_get_name(igNamedObject *object) {
    if (object->_name._string != NULL) {
        return object->_name._string;
    }
    return D_004418E8;
}

/* Returns the pointer p holds; node_find_by_name calls it on a node's name (0x08) and uses D_004418E8 when
 * it is NULL. */
void *func_00317880(void **p) {
    return *p;
}

/* From group node, follows the first child of type meta (ig_object_is_of_type) down the tree and returns
 * the last one found, or node when it has no such child (m2c draft). */
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_descend_first_of_type);

#ifdef NON_MATCHING
/* Walks the scene graph under `node` depth first: `visit` is called with each child of type
 * `meta` (any child when it is NULL) and the world matrix `matrix` (the transforms on the way
 * multiplied in). Returns NULL as soon as `visit` returns 0, else `node`. */
extern "C" UnkRefObject *node_visit_tree_with_matrix(UnkRefObject *node, void *meta,
                                       s32 (*visit)(UnkRefObject *, igMatrix44f *, s32),
                                       igMatrix44f *matrix, s32 arg) {
    UnkGroupView *group = (UnkGroupView *)UnkGroup_cast(node);

    if (group != NULL) {
        UnkTransformView *transform = (UnkTransformView *)UnkTransform_cast(node);
        s32 count;
        s32 i;

        if (transform != NULL) {
            func_001D9B90(matrix, &transform->matrix, matrix);
        }
        count = UnkGroup_count(group);
        for (i = 0; i < count; i++) {
            UnkRefObject *child = ((UnkRefObject **)group->children->data)[i];

            if (meta == NULL || ig_object_is_of_type(child, meta)) {
                if (visit(child, matrix, arg) == 0) {
                    return NULL;
                }
            }
            igMatrix44f local = *matrix;
            if (node_visit_tree_with_matrix(child, meta, visit, &local, arg) == NULL) {
                return NULL;
            }
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_visit_tree_with_matrix);
#endif

#ifdef NON_MATCHING
/* Builds node's world matrix in out: the igTransform matrices from node up through its first parents (slot 0x58), each taken from its animation source at frame (60 per second) when frame >= 0. */
void node_get_world_matrix(igMatrix44f *out, UnkRefObject *node, s64 frame) {
    igMatrix44f world;
    igMatrix44f local;

    func_001D9A20(&world);
    do {
        void *meta = igTransform::_Meta;

        if (node->getMeta() == meta) {
            if (frame >= 0) {
                UnkSourceView *source = ((UnkTransformView *)node)->source;

                if (source != NULL) {
                    source->getMatrix(&local, frame * 1000000000 / 60);
                } else {
                    func_001D9F90(&local, &((UnkTransformView *)node)->matrix);
                }
            } else {
                func_001D9F90(&local, &((UnkTransformView *)node)->matrix);
            }
            func_001D9B90(&world, &world, &local);
        }
        if (node->unk54() > 0) {
            node = node->unk58(0);
        } else {
            node = NULL;
        }
    } while (node != NULL);
    func_001D9F90(out, &world);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", node_get_world_matrix);
#endif
