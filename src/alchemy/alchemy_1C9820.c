/* Volumes, math helpers and math meta-fields (handbook 2.6). The file holds the vertex morph and
   blend loops of the particle code; the volume classes igVolume, igAABox, igSphere, igPlane and
   igRay with the twelve tables of their free functions (intersection, extend-by, contains, ray
   and point tests, transform, empty, centre), filled per class at registration; the vector,
   matrix and quaternion routines (igMatrix44f builders, transforms, inverse and determinant,
   look-at and projections, interpolation, colour packing); the typed lists of those values
   (igVec2fList to igMatrix44fList, igVolumeList); and the meta-field types that read, write,
   parse and print them (igVec2fMetaField to igMatrix44fMetaField). */
#include "common.h"
#include <ctype.h>
#include <math.h>
#include <string.h>
/* First, in this order, so that the typed lists' template instances are instantiated in the
   order the original's tail shows: MWCC 3.0b52 emits every igTDataList vfunc54 in reverse
   order of instantiation, then the igTObjectList members in reverse order of instantiation,
   then every vfunc44 in the vfunc54s' reverse. The original runs from
   igTDataList<igMatrix44f>::getElementSize (0x1DD7C0) through igTObjectList<igVec3fList>, <igRay>,
   <igVolume> (0x1DD8D0-0x1DD8F0) to igTDataList<igMatrix44f>::clean (0x1DDC00). The
   static lists' addresses (0x472758-0x4727B0) are in the same order as the function lists'
   includes. */
#include "alchemy/igIntersectionFunctionList.h"
#include "alchemy/igExtendByFunctionList.h"
#include "alchemy/igContainsFunctionList.h"
#include "alchemy/igRayIntersectionFunctionList.h"
#include "alchemy/igExtendByRayFunctionList.h"
#include "alchemy/igContainsRayFunctionList.h"
#include "alchemy/igExtendByVecFunctionList.h"
#include "alchemy/igContainsVecFunctionList.h"
#include "alchemy/igTransformFunctionList.h"
#include "alchemy/igEmptyFunctionList.h"
#include "alchemy/igIsEmptyFunctionList.h"
#include "alchemy/igGetCenterFunctionList.h"
#include "alchemy/igVec2fList.h"
#include "alchemy/igVec4fList.h"
#include "alchemy/igVec4ucList.h"
#include "alchemy/igQuaternionfList.h"
#include "alchemy/igMatrix44fList.h"
#include "alchemy/igVolumeList.h"
#include "alchemy/igRayList.h"
#include "alchemy/igVec3fListList.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/igAABox.h"
#include "alchemy/igContainsFunctionList.h"
#include "alchemy/igContainsRayFunctionList.h"
#include "alchemy/igContainsVecFunctionList.h"
#include "alchemy/igDataList.h"
#include "alchemy/igEmptyFunctionList.h"
#include "alchemy/igExtendByFunctionList.h"
#include "alchemy/igExtendByRayFunctionList.h"
#include "alchemy/igExtendByVecFunctionList.h"
#include "alchemy/igGetCenterFunctionList.h"
#include "alchemy/igIntersectionFunctionList.h"
#include "alchemy/igIsEmptyFunctionList.h"
#include "alchemy/igMatrix44fList.h"
#include "alchemy/igMatrix44fMetaField.h"
#include "alchemy/igMath.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igObject.h"
#include "alchemy/igPlane.h"
#include "alchemy/igQuaternionfList.h"
#include "alchemy/igRay.h"
#include "alchemy/igRayIntersectionFunctionList.h"
#include "alchemy/igRayList.h"
#include "alchemy/igSphere.h"
#include "alchemy/igTransformFunctionList.h"
#include "alchemy/igVec2fList.h"
#include "alchemy/igVec2fMetaField.h"
#include "alchemy/igVec3fList.h"
#include "alchemy/igVec3fListList.h"
#include "alchemy/igVec3fMetaField.h"
#include "alchemy/igVec4fArrayMetaField.h"
#include "alchemy/igVec4fList.h"
#include "alchemy/igVec4fMetaField.h"
#include "alchemy/igVec4ucList.h"
#include "alchemy/igVec4ucMetaField.h"
#include "alchemy/igVectorBlending.h"
#include "alchemy/igVectorMorphing.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igPointSpriteExt.h"
#include "alchemy/igVolume.h"
#include "alchemy/igVolumeList.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* ig_object_list_get_static_meta();
extern "C" igMetaObject* ig_object_get_static_meta();
extern "C" igObjectRef ig_object_list_ark_register();
extern "C" igObjectRef func_0015F280();
extern "C" void func_001CF120();
extern "C" void func_001CF2B0();
extern "C" void func_001CF6C0();
extern "C" void func_001CF880();
extern "C" void func_001CFA90();
extern "C" void func_001CFD60();
extern "C" void func_001D00B0();
extern "C" void func_001D0380();
extern "C" void func_001D0610();
extern "C" void func_001D0930();
extern "C" void func_001D1020();
extern "C" void func_001D1270();
extern "C" void func_001D3FA0();
/* tools/alchemy_twins.py: end */
#include "alchemy/igMetaObject.h" /* hand */
#include "alchemy/igMemoryRefMetaField.h" /* hand */
/* hand. Module functions of this unit named by address; signatures read from the code. */
extern "C" void func_001D9840(igVolume* volume, const igVec3f* point);
extern "C" void ig_matrix44f_set_rotation(igMatrix44f* matrix, const igVec3f* axis, float angle);
extern "C" void ig_matrix44f_set_rotation_angles(igMatrix44f* matrix, float x, float y, float z);
extern "C" void ig_matrix44f_set_rotation_quaternion(igMatrix44f* matrix, const igQuaternionf* quat);
extern "C" void ig_matrix44f_pre_multiply(igMatrix44f* m, const igMatrix44f* other);
extern "C" void ig_matrix44f_multiply(igMatrix44f* out, const igMatrix44f* a, const igMatrix44f* b);
extern const float D_00437430[4];
extern const float D_004372C8[3];
/* hand. Routines stored in function pointers by 0x1D8170 and 0x1D83D0; arguments of 0x1D80B0 and 0x1D81A0 read from their bodies. */
extern "C" void func_001D7F90(float* src, unsigned int count, float* weights, unsigned char* indices, unsigned int influences, igMatrix44f* matrices, char* dst, int dstStride);
extern "C" void func_001D80B0(float* src, unsigned int count, float* weights, unsigned char* indices, int indexStride, igMatrix44f* matrices, char* dst, int dstStride);
extern "C" void func_001D81A0(float* base, float** targets, float* weights, unsigned int count, unsigned int targetCount, float* dst, int dstStride);
extern "C" void func_001D8250();
extern "C" void (*D_00472738)(float*, unsigned int, float*, unsigned char*, unsigned int, igMatrix44f*, char*, int);
extern "C" void (*D_00472740)(float*, unsigned int, float*, unsigned char*, int, igMatrix44f*, char*, int);
extern "C" void (*D_00472748)(float*, float**, float*, unsigned int, unsigned int, float*, int);
extern "C" void (*D_00472750)();
extern "C" igMetaField* ig_meta_object_find_meta_field(igMetaObject* meta, const char* name);
extern "C" igObject* func_00160A90(igObject* object, int mode); /* clones object into its own pool (mode as func_00160A30) */
extern "C" void func_0015DAA0(igMetaObject* meta, int index, igMetaField* field);
extern "C" void ig_matrix44f_get_adjoint(igMatrix44f* self, const igMatrix44f* src, float adjoint[4][4]);
extern "C" float ig_matrix44f_get_determinant(const igMatrix44f* m);
/* hand end */
#include "alchemy/__internalObjectList.h" /* hand */
#include "alchemy/igEnumMetaField.h" /* hand */
#include "alchemy/igFloatMetaField.h" /* hand */
extern "C" void ig_vec3f_transform_vector(igVec3f* out, const igVec3f* v, const igMatrix44f* matrix);
extern "C" IG_MATH_SPATIAL_REGION func_001DC520(const igVec3f* v);
extern "C" void func_001D5FB0(igPlane* plane, const igMatrix44f* matrix);
extern "C" void func_001D6E20(igSphere* sphere, const igMatrix44f* matrix);
extern "C" void ig_vec3f_transform_point(igVec3f* dst, const igVec3f* src, const igMatrix44f* matrix); /* hand */
/* hand. The volume function tables (created by func_001D8400): one entry per volume
   class (igMetaObject::_id), or per pair of classes for the two-volume ones. Element types
   from the entries the file registers; the return of the ray-intersection entries is unknown. */
class igVolume;
class igRay;
typedef void (*igExtendByFunction)(igVolume* a, igVolume* b);
typedef bool (*igRayIntersectionFunction)(igVolume* volume, igRay* ray);
typedef void (*igExtendByRayFunction)(igVolume* volume, igRay* ray);
typedef int (*igContainsRayFunction)(igVolume* volume, igRay* ray);
typedef void (*igExtendByVecFunction)(igVolume* volume, const igVec3f* point);
typedef int (*igContainsVecFunction)(igVolume* volume, const igVec3f* point);
typedef void (*igTransformFunction)(igVolume* volume, const igMatrix44f* matrix);
typedef void (*igEmptyFunction)(igVolume* volume);
typedef bool (*igIsEmptyFunction)(igVolume* volume);
typedef void (*igGetCenterFunction)(igVolume* volume, igVec3f* center);
extern "C" igIntersectionFunctionList* D_00472758;
extern "C" igExtendByFunctionList* D_00472760;
extern "C" igContainsFunctionList* D_00472768;
extern "C" igRayIntersectionFunctionList* D_00472770;
extern "C" igExtendByRayFunctionList* D_00472778;
extern "C" igContainsRayFunctionList* D_00472780;
extern "C" igExtendByVecFunctionList* D_00472788;
extern "C" igContainsVecFunctionList* D_00472790;
extern "C" igTransformFunctionList* D_00472798;
extern "C" igEmptyFunctionList* D_004727A0;
extern "C" igIsEmptyFunctionList* D_004727A8;
extern "C" igGetCenterFunctionList* D_004727B0;
extern "C" igIntersectionFunction func_001D91E0(igMetaObject* a, igMetaObject* b);
extern "C" igExtendByFunction func_001D9230(igMetaObject* a, igMetaObject* b);
extern "C" igRayIntersectionFunction func_001D9280(igMetaObject* meta);
extern "C" int func_001D9710(igVolume* a, igVolume* b);
extern "C" igContainsVecFunction func_001D92A0(igMetaObject* meta);
extern "C" igExtendByVecFunction func_001D92C0(igMetaObject* meta);
extern "C" igTransformFunction func_001D92E0(igMetaObject* meta);
extern "C" igGetCenterFunction func_001D9300(igMetaObject* meta);
/* igFloatMetaField's instance (alchemy_1169E0), made by its registerClass. */
extern "C" igMetaField* D_0046FF28;
/* Parses count components of elementSize bytes (floats or bytes) from a string; the count read. */
extern "C" int func_001D55A0(const char* string, void* values, int count, int elementSize,
                             bool isFloat);
/* The volume functions the function lists hold (0x1D4290-0x1D9000). */
extern "C" void func_001D4290(igAABox* box, int region, igVec3f* corner);
extern "C" void func_001D43A0(igAABox* box, const igMatrix44f* matrix);
extern "C" void func_001D4FB0(igAABox* box, const igVec3f* point);
extern "C" bool func_001D60B0(igPlane* plane, igAABox* box);
extern "C" void func_001D41C0(igAABox* box, igVec3f* corners);
extern "C" void func_001D6840(igPlane* plane, const igVec3f* point);
extern "C" void func_001D9890(igVolume* volume, const igVec3f* points, int count);
extern "C" int func_001D67F0(igPlane* plane, const igVec3f* point);
/* Meta-field factories and default setters (alchemy_1169E0). */
extern "C" igMetaField* func_001252B0(igMemoryPool* pool); /* makes an igIntMetaField */
extern "C" igMetaField* ig_float_meta_field_instantiate_from_pool(igMemoryPool* pool); /* makes an igFloatMetaField */
extern "C" igMetaField* func_00128E30(igMemoryPool* pool); /* makes an igEnumMetaField */
extern "C" void ig_int_meta_field_set_default_value(igMetaField* field, int value);
extern "C" void ig_float_meta_field_set_default_value(igMetaField* field, float value);
extern "C" void func_001D7C70(igMetaField* field, const igVec3f* value);
/* The meta-field instances the creators below make once (other files name some by address). */
extern "C" igMetaField* D_00472590; /* igVec4ucMetaField */
extern "C" igMetaField* D_004725A0; /* igVec4fMetaField */
extern "C" igMetaField* D_004725B0; /* igVec4fArrayMetaField */
extern "C" igMetaField* D_004725C8; /* igVec3fMetaField */
extern "C" igMetaField* D_004725D8; /* igVec2fMetaField */
extern "C" igMetaField* D_00472648; /* igMatrix44fMetaField */

/* hand. The vertex record the morph and blend loops (0x1C9820-0x1CEFFF) walk with a
   stride: each getter returns one attribute's components, the weighted adds work on float
   arrays of 1 to 4 components. Attribute roles unknown; named by offset. */
struct UnkMorphVertex {
    float _00[3];
    float _0C[3];
    float _18[3];
    float _24[4];
    float _34[4];
    float _44[4];
    float _54[2];
    float _5C[2];
    float _64[2];
};

class igMetaEnum;
/* Builds an igMetaEnum from its name, member names and values (0x15BF90). */
extern "C" igMetaEnum* ig_meta_enum_create(const char* name, const char** names, int* values,
                                     int count);
/* The meta-field type list (created in func_00135060) and its append (0x14CFB0). */
extern __internalObjectList* D_00470AE8;
extern "C" int func_0014CFB0(__internalObjectList* list, igObject* object);
extern "C" igMemoryPool* func_001523F0();
extern "C" void func_0015C6B0(igMetaField* field);
extern "C" void func_0015E080(void (*function)());
extern "C" void func_001CF2E0();
extern "C" void func_001D3FB0();
extern "C" void func_001D5D90();
extern "C" void func_001D6C10();
extern "C" void func_001D8170();
extern "C" void func_001D83D0();
extern "C" void func_001D8400();
extern "C" void func_001D8510(igMetaObject* meta);
extern "C" void func_001D8C00();
extern "C" void func_001D9A10();

/* The morph and blend loops (0x1C9820-0x1CEFFF, handbook 2.6), probably the igParticleArray
   update functions that func_001A5B90 picks from the table at 0x3F30A0. Each is
   `(count, first, base, stride, target, sink, t)`: for the vertices first to first + count - 1
   it reads the record at `base + i * stride` (a 0x7C-byte igParticle record: igVec3f position
   terms at 0x00, 0x0C, 0x18, igVec4f colour terms at 0x24, 0x34, 0x44, size terms at 0x54, 0x5C,
   0x64), sums each value as `v0 + v1 * t` or `v0 + v1 * t + v2 * t * t` through the small
   getters and weighted adds, and writes vertex i. With a sink (an igPointSpriteExt) the values
   go through the sink's slots 0x88 (position) and 0x90 (packed colour) and func_001A6F80 or
   func_001A6FA0 (size), with target held as the sink's `_vertexArray` during the loop; without
   one they go to target's slots 0x6C, 0x9C, 0xCC (float size) and 0xD4 (size pair). Colours are
   packed by ig_vec4f_pack_color(&colour, 1). There is one loop per combination of position, colour and
   size terms; the comment above each says which. */

/* Morph loop, position only: each vertex's 0x00 vector plus its 0x0C vector times t, through
   sink's slot 0x88 (with target as its `_vertexArray` meanwhile) or target's slot 0x6C. The reads
   are inline, without the getters below. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9820);

/* Morph loop, position and a float size: 0x00 + 0x0C * t, and the 0x54 float plus the 0x5C float
   times t, through sink (slot 0x88 and func_001A6F80) or target's slots 0x6C and 0xCC. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9A30);

extern "C" void func_001C9EF0(igVec2f* out, const igVec2f* a, const igVec2f* b, float t);
extern "C" float* func_001C9F20(UnkMorphVertex* vertex);
extern "C" float* func_001C9F30(UnkMorphVertex* vertex);
extern "C" void func_001C9F40(igVec3f* out, const igVec3f* a, const igVec3f* b, float t);
extern "C" float* func_001C9F80(UnkMorphVertex* vertex);
extern "C" float* func_001C9F90(UnkMorphVertex* vertex);
extern "C" void func_001A6FA0(igPointSpriteExt* ext, int index, igVec2f size);

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   and its 0x54 pair plus its 0x5C pair times t, through sink (slot 0x88 and func_001A6FA0,
   holding a reference to target meanwhile), or target's slots 0x6C and 0xD4 with no sink. */
extern "C" void func_001C9C90(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    igVec3f value;
    igVec2f pair;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setPointSpriteSize(i, pair);
        }
    }
}

#ifdef NON_MATCHING
/* FP registers only: the original numbers each a component above b * t (row in hard-functions.md) */
/* Weighted add of two floats, out = a + b * t (as func_001C9F40). */
extern "C" void func_001C9EF0(igVec2f* out, const igVec2f* a, const igVec2f* b, float t) {
    out->set(a->x + b->x * t, a->y + b->y * t);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9EF0);
#endif

/* Returns a pointer to the vertex record's 0x5C field (the size's term multiplied by t). */
extern "C" float* func_001C9F20(UnkMorphVertex* vertex) {
    return vertex->_5C;
}

/* Returns a pointer to the vertex record's 0x54 field (the size). */
extern "C" float* func_001C9F30(UnkMorphVertex* vertex) {
    return vertex->_54;
}

/* Weighted add of three floats, out = a + b * t, through igVec3f::set (its by-value parameters
   number the three sums in the original's order). */
extern "C" void func_001C9F40(igVec3f* out, const igVec3f* a, const igVec3f* b, float t) {
    out->set(a->x + b->x * t, a->y + b->y * t, a->z + b->z * t);
}

/* Returns a pointer to the vertex record's 0x0C field (the position's term multiplied by t). */
extern "C" float* func_001C9F80(UnkMorphVertex* vertex) {
    return vertex->_0C;
}

/* Returns a pointer to the vertex record's 0x00 field (the position). */
extern "C" float* func_001C9F90(UnkMorphVertex* vertex) {
    return vertex->_00;
}

extern "C" void func_001A6F80(igPointSpriteExt* ext, int index, float size);
extern "C" void func_001CA210(float* out, const float* a, const float* b, const float* c, float t,
                              float u);
extern "C" float* func_001CA230(UnkMorphVertex* vertex);

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   and its 0x54 value plus 0x5C times t plus 0x64 times t * t, through sink (slot 0x88 and
   func_001A6F80, holding a reference to target meanwhile), or target's slots 0x6C and 0xCC. */
extern "C" void func_001C9FA0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            sink->setPosition(i, &value);
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            target->setPosition(i, &value);
            target->setPointSpriteSize(i, size);
        }
    }
}

/* out = a + b * t + c * u, one component. */
extern "C" void func_001CA210(float* out, const float* a, const float* b, const float* c, float t,
                              float u) {
    out[0] = a[0] + b[0] * t + c[0] * u;
}

/* Returns a pointer to the vertex record's 0x64 field (the size's term multiplied by t * t). */
extern "C" float* func_001CA230(UnkMorphVertex* vertex) {
    return vertex->_64;
}

extern "C" void func_001CA4D0(igVec2f* out, const igVec2f* a, const igVec2f* b, const igVec2f* c,
                              float t, float u);

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   and its 0x54 pair plus 0x5C times t plus 0x64 times t * t, through sink (slot 0x88 and
   func_001A6FA0, holding a reference to target meanwhile), or target's slots 0x6C and 0xD4. */
extern "C" void func_001CA240(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            sink->setPosition(i, &value);
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            target->setPosition(i, &value);
            target->setPointSpriteSize(i, pair);
        }
    }
}

#ifdef NON_MATCHING
/* FP registers only (row in hard-functions.md) */
/* Two-weight add of two floats, out = a + b * t + c * u. */
extern "C" void func_001CA4D0(igVec2f* out, const igVec2f* a, const igVec2f* b, const igVec2f* c,
                              float t, float u) {
    out->set(a->x + b->x * t + c->x * u, a->y + b->y * t + c->y * u);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA4D0);
#endif

extern "C" void func_001CA770(igVec4f* out, const igVec4f* a, const igVec4f* b, float t);
extern "C" float* func_001CA7D0(UnkMorphVertex* vertex);
extern "C" float* func_001CA7E0(UnkMorphVertex* vertex);
extern "C" unsigned int ig_vec4f_pack_color(const igVec4f* color, int arg);

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   and its 0x24 colour plus its 0x34 colour times t packed by ig_vec4f_pack_color, through sink
   (slots 0x88 and 0x90, holding a reference to target meanwhile), or target's 0x6C and 0x9C. */
extern "C" void func_001CA510(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    igVec3f value;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
        }
    }
}

/* Weighted add of four floats, out = a + b * t (as func_001C9F40). */
extern "C" void func_001CA770(igVec4f* out, const igVec4f* a, const igVec4f* b, float t) {
    out->set(a->x + b->x * t, a->y + b->y * t, a->z + b->z * t, a->w + b->w * t);
}

/* Returns a pointer to the vertex record's 0x34 field (the colour's term multiplied by t). */
extern "C" float* func_001CA7D0(UnkMorphVertex* vertex) {
    return vertex->_34;
}

/* Returns a pointer to the vertex record's 0x24 field (the colour). */
extern "C" float* func_001CA7E0(UnkMorphVertex* vertex) {
    return vertex->_24;
}

extern "C" void func_001CAB00(float* out, const float* a, const float* b, float t);
extern "C" void func_001CAB20(igVec4f* out, const igVec4f* a, const igVec4f* b, const igVec4f* c,
                              float t, float u);
extern "C" float* func_001CABA0(UnkMorphVertex* vertex);

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), and
   its 0x54 value plus 0x5C times t, through sink (slots 0x88, 0x90 and func_001A6F80, holding a reference to
   target meanwhile), or target's slots 0x6C, 0x9C and 0xCC. */
extern "C" void func_001CA7F0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Weighted add of one float, out = a + b * t (the float size of the morph loops). */
extern "C" void func_001CAB00(float* out, const float* a, const float* b, float t) {
    out[0] = a[0] + b[0] * t;
}

#ifdef NON_MATCHING
/* the original fuses only x into adda/madd (row in hard-functions.md) */
/* Two-weight add of four floats, out = a + b * t + c * u. */
extern "C" void func_001CAB20(igVec4f* out, const igVec4f* a, const igVec4f* b, const igVec4f* c,
                              float t, float u) {
    out->set(a->x + b->x * t + c->x * u, a->y + b->y * t + c->y * u, a->z + b->z * t + c->z * u,
             a->w + b->w * t + c->w * u);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CAB20);
#endif

/* Returns a pointer to the vertex record's 0x44 field (the colour's term multiplied by t * t). */
extern "C" float* func_001CABA0(UnkMorphVertex* vertex) {
    return vertex->_44;
}

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), and
   its 0x54 pair plus 0x5C times t, through sink (slots 0x88, 0x90 and func_001A6FA0, holding a reference to
   target meanwhile), or target's slots 0x6C, 0x9C and 0xD4. */
extern "C" void func_001CABB0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, pair);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   its 0x24 colour plus its 0x34 colour times t (packed by ig_vec4f_pack_color), and
   its 0x54 value plus 0x5C times t plus 0x64 times t * t, through sink (slots 0x88, 0x90 and func_001A6F80, holding a reference to
   target meanwhile), or target's slots 0x6C, 0x9C and 0xCC. */
extern "C" void func_001CAEE0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   its 0x24 colour plus its 0x34 colour times t (packed by ig_vec4f_pack_color), and its 0x54 pair plus
   0x5C times t plus 0x64 times t * t, through sink (slots 0x88, 0x90 and func_001A6FA0, holding
   a reference to target meanwhile), or target's slots 0x6C, 0x9C and 0xD4. */
extern "C" void func_001CB1E0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, pair);
        }
    }
}

extern "C" void func_001CAB20(igVec4f* out, const igVec4f* a, const igVec4f* b, const igVec4f* c,
                              float t, float u);

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   and its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), through
   sink (slots 0x88 and 0x90, holding a reference to target meanwhile), or target's 0x6C and 0x9C. */
extern "C" void func_001CB500(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), and
   its 0x54 value plus 0x5C times t, through sink (slots 0x88, 0x90 and func_001A6F80, holding a reference to
   target meanwhile), or target's slots 0x6C, 0x9C and 0xCC. */
extern "C" void func_001CB790(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), and
   its 0x54 pair plus 0x5C times t, through sink (slots 0x88, 0x90 and func_001A6FA0, holding a reference to
   target meanwhile), or target's slots 0x6C, 0x9C and 0xD4. */
extern "C" void func_001CBAA0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, pair);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), and
   its 0x54 value plus 0x5C times t plus 0x64 times t * t, through sink (slots 0x88, 0x90 and func_001A6F80, holding a reference to
   target meanwhile), or target's slots 0x6C, 0x9C and 0xCC. */
extern "C" void func_001CBDD0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus its 0x0C vector times t,
   its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), and
   its 0x54 pair plus 0x5C times t plus 0x64 times t * t, through sink (slots 0x88, 0x90 and func_001A6FA0, holding a reference to
   target meanwhile), or target's slots 0x6C, 0x9C and 0xD4. */
extern "C" void func_001CC100(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001C9F40(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex), t);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, pair);
        }
    }
}

extern "C" void func_001CC640(igVec3f* out, const igVec3f* a, const igVec3f* b, const igVec3f* c,
                              float t, float u);
extern "C" float* func_001CC6A0(UnkMorphVertex* vertex);

/* Writes count vertices from first on: each is a + b * t + c * t * t of the record's 0x00, 0x0C
   and 0x18 vectors, through slot 0x88 of sink (holding a reference to target meanwhile), or
   slot 0x6C of target with no sink. */
extern "C" void func_001CC450(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            sink->setPosition(i, &value);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            target->setPosition(i, &value);
        }
    }
}

#ifdef NON_MATCHING
/* the original fuses only x into adda/madd (row in hard-functions.md) */
/* Two-weight add of three floats, out = a + b * t + c * u. */
extern "C" void func_001CC640(igVec3f* out, const igVec3f* a, const igVec3f* b, const igVec3f* c,
                              float t, float u) {
    out->set(a->x + b->x * t + c->x * u, a->y + b->y * t + c->y * u, a->z + b->z * t + c->z * u);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CC640);
#endif

/* Returns a pointer to the vertex record's 0x18 field (the position's term multiplied by t * t). */
extern "C" float* func_001CC6A0(UnkMorphVertex* vertex) {
    return vertex->_18;
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x54 value plus 0x5C times t; through sink (0x88, func_001A6F80, holding a reference to
   target meanwhile), or target's 0x6C, 0xCC with no sink. */
extern "C" void func_001CC6B0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x54 pair plus 0x5C times t; through sink (0x88, func_001A6FA0, holding a reference to
   target meanwhile), or target's 0x6C, 0xD4 with no sink. */
extern "C" void func_001CC920(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setPointSpriteSize(i, pair);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x54 value plus 0x5C times t plus 0x64 times t * t; through sink (0x88, func_001A6F80, holding a reference to
   target meanwhile), or target's 0x6C, 0xCC with no sink. */
extern "C" void func_001CCBB0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            sink->setPosition(i, &value);
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            target->setPosition(i, &value);
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x54 pair plus 0x5C times t plus 0x64 times t * t; through sink (0x88, func_001A6FA0, holding a reference to
   target meanwhile), or target's 0x6C, 0xD4 with no sink. */
extern "C" void func_001CCE50(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            sink->setPosition(i, &value);
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            target->setPosition(i, &value);
            target->setPointSpriteSize(i, pair);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus its 0x34 colour times t (packed by ig_vec4f_pack_color); through sink (0x88, 0x90, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C with no sink. */
extern "C" void func_001CD110(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), its 0x54 value plus 0x5C times t; through sink (0x88, 0x90, func_001A6F80, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C, 0xCC with no sink. */
extern "C" void func_001CD3A0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), its 0x54 pair plus 0x5C times t; through sink (0x88, 0x90, func_001A6FA0, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C, 0xD4 with no sink. */
extern "C" void func_001CD6D0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, pair);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus its 0x34 colour times t (packed by ig_vec4f_pack_color), its 0x54 value plus 0x5C times t plus 0x64 times t * t; through sink (0x88, 0x90, func_001A6F80, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C, 0xCC with no sink. */
extern "C" void func_001CDA20(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus its 0x34 colour times t (packed by ig_vec4f_pack_color), its 0x54 pair plus 0x5C times t plus 0x64 times t * t; through sink (0x88, 0x90, func_001A6FA0, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C, 0xD4 with no sink. */
extern "C" void func_001CDD50(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CA770(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex), t);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, pair);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color); through sink (0x88, 0x90, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C with no sink. */
extern "C" void func_001CE0A0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), its 0x54 value plus 0x5C times t; through sink (0x88, 0x90, func_001A6F80, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C, 0xCC with no sink. */
extern "C" void func_001CE360(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CAB00(&size, func_001C9F30(vertex), func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), its 0x54 pair plus 0x5C times t; through sink (0x88, 0x90, func_001A6FA0, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C, 0xD4 with no sink. */
extern "C" void func_001CE690(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001C9EF0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex), t);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, pair);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), its 0x54 value plus 0x5C times t plus 0x64 times t * t; through sink (0x88, 0x90, func_001A6F80, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C, 0xCC with no sink. */
extern "C" void func_001CE9E0(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    float size;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6F80(sink, i, size);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CA210(&size, func_001C9F30(vertex), func_001C9F20(vertex), func_001CA230(vertex),
                          t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, size);
        }
    }
}

/* Writes count vertices from first on: the record's 0x00 vector plus 0x0C times t plus 0x18 times t * t, its 0x24 colour plus 0x34 times t plus 0x44 times t * t (packed by ig_vec4f_pack_color), its 0x54 pair plus 0x5C times t plus 0x64 times t * t; through sink (0x88, 0x90, func_001A6FA0, holding a reference to
   target meanwhile), or target's 0x6C, 0x9C, 0xD4 with no sink. */
extern "C" void func_001CED40(unsigned int count, unsigned int first, char* base, int stride,
                              igVertexArray* target, igPointSpriteExt* sink, float t) {
    float t2 = t * t;
    igVec3f value;
    igVec2f pair;
    igVec4f color;
    unsigned int i;
    if (sink) {
        sink->_vertexArray = target;
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            sink->setPosition(i, &value);
            sink->setColor(i, ig_vec4f_pack_color(&color, 1));
            func_001A6FA0(sink, i, pair);
        }
        sink->_vertexArray = NULL;
    } else {
        for (i = first; i < first + count; i++) {
            UnkMorphVertex* vertex = (UnkMorphVertex*)(base + i * stride);
            func_001CC640(&value, (igVec3f*)func_001C9F90(vertex), (igVec3f*)func_001C9F80(vertex),
                          (igVec3f*)func_001CC6A0(vertex), t, t2);
            func_001CAB20(&color, (igVec4f*)func_001CA7E0(vertex), (igVec4f*)func_001CA7D0(vertex),
                          (igVec4f*)func_001CABA0(vertex), t, t2);
            func_001CA4D0(&pair, (igVec2f*)func_001C9F30(vertex), (igVec2f*)func_001C9F20(vertex),
                          (igVec2f*)func_001CA230(vertex), t, t2);
            target->setPosition(i, &value);
            target->setColor(i, ig_vec4f_pack_color(&color, 1));
            target->setPointSpriteSize(i, pair);
        }
    }
}

static igMetaEnum* sSpatialRegionMetaEnum;

/* getMetaEnum of IG_MATH_SPATIAL_REGION (igPlane's field). */
extern "C" igMetaEnum* func_001CF0C0() {
    static const char* names[] = {
        "IG_MATH_SPATIAL_REGION_XP_YP_ZP", "IG_MATH_SPATIAL_REGION_XP_YP_ZN",
        "IG_MATH_SPATIAL_REGION_XP_YN_ZP", "IG_MATH_SPATIAL_REGION_XP_YN_ZN",
        "IG_MATH_SPATIAL_REGION_XN_YP_ZP", "IG_MATH_SPATIAL_REGION_XN_YP_ZN",
        "IG_MATH_SPATIAL_REGION_XN_YN_ZP", "IG_MATH_SPATIAL_REGION_XN_YN_ZN",
    };
    static int values[] = {
        IG_MATH_SPATIAL_REGION_XP_YP_ZP, IG_MATH_SPATIAL_REGION_XP_YP_ZN,
        IG_MATH_SPATIAL_REGION_XP_YN_ZP, IG_MATH_SPATIAL_REGION_XP_YN_ZN,
        IG_MATH_SPATIAL_REGION_XN_YP_ZP, IG_MATH_SPATIAL_REGION_XN_YP_ZN,
        IG_MATH_SPATIAL_REGION_XN_YN_ZP, IG_MATH_SPATIAL_REGION_XN_YN_ZN,
    };
    if (!sSpatialRegionMetaEnum) {
        sSpatialRegionMetaEnum = ig_meta_enum_create("IG_MATH_SPATIAL_REGION", names, values, 8);
    }
    return sSpatialRegionMetaEnum;
}

/* The file's module-init flag (0x46EA60). */
static bool sModuleInitialised;

/* The file's module init, which every arkRegister in the file runs first: once, it registers
   igVectorMorphing and igVectorBlending and calls the empty func_001D9A10. */
extern "C" void func_001CF120() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
        igVectorMorphing::registerClass();
        igVectorBlending::registerClass();
        func_001D9A10();
    }
}

/* Registers igVolume by handing its arkRegister to the meta system (0x15E780). */
void igVolume::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVolume's meta object (base igObject,
   instance size 0x8, abstract). */
igObjectRef igVolume::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igVolume", 0x8, NULL, NULL, arkRegisterFields, func_001CF2B0,
                                     NULL);
    return list;
}

/* Returns igVolume's meta object, registering the class first when it is not registered yet. */
igMetaObject* igVolume::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* igVolume has no fields of its own: it hands func_001CF2E0 (which releases the volume function
   tables) to the ark core's function list (0x15E080). */
void igVolume::arkRegisterFields() {
    func_0015E080(func_001CF2E0);
}

/* igVolume's setup function, run once the class is registered: creates the twelve volume function
   tables (func_001D8400) and has func_001D8510 run for every meta object (0x15E090), which fills
   each class's entries with the defaults. */
extern "C" void func_001CF2B0() {
    func_001D8400();
    func_0015E090(func_001D8510);
}

/* Releases the twelve volume function tables (func_001D8C00). */
extern "C" void func_001CF2E0() {
    func_001D8C00();
}

/* Registers igVolumeList when needed and returns a new instance made in the given memory pool. */
igVolumeList* igVolumeList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVolumeList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVolumeList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVolumeList::instantiateVtable() {
    igVolumeList* object = new (0) igVolumeList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVolumeList by handing its arkRegister to the meta system (0x15E780). */
void igVolumeList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVolumeList's meta object (base
   igObjectList, instance size 0x14; depends on igVolume). */
igObjectRef igVolumeList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVolume::registerClass, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igVolumeList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igVolumeList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igVolumeList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igVectorMorphing (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVectorMorphing::instantiateVtable() {
    igVectorMorphing* object = new (0) igVectorMorphing;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVectorMorphing by handing its arkRegister to the meta system (0x15E780). */
void igVectorMorphing::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVectorMorphing's meta object (base
   igObject, instance size 0x8). */
igObjectRef igVectorMorphing::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igVectorMorphing", 0x8, instantiateVtable, NULL, NULL,
                                     func_001CF6C0, NULL);
    return list;
}

/* Returns igVectorMorphing's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVectorMorphing::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* igVectorMorphing's setup function: installs the vec3 morph routines (func_001D83D0). */
extern "C" void func_001CF6C0() {
    func_001D83D0();
}

/* Builds a throwaway igVectorBlending (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVectorBlending::instantiateVtable() {
    igVectorBlending* object = new (0) igVectorBlending;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVectorBlending by handing its arkRegister to the meta system (0x15E780). */
void igVectorBlending::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVectorBlending's meta object (base
   igObject, instance size 0x8). */
igObjectRef igVectorBlending::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igVectorBlending", 0x8, instantiateVtable, NULL, NULL,
                                     func_001CF880, NULL);
    return list;
}

/* Returns igVectorBlending's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVectorBlending::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* igVectorBlending's setup function: installs the blended point-transform routines
   (func_001D8170). */
extern "C" void func_001CF880() {
    func_001D8170();
}

/* Builds a throwaway igVec4ucMetaField (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVec4ucMetaField::instantiateVtable() {
    igVec4ucMetaField* object = new (0) igVec4ucMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec4ucMetaField by handing its arkRegister to the meta system (0x15E780). */
void igVec4ucMetaField::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec4ucMetaField's meta object (base
   igMetaField, instance size 0x34). */
igObjectRef igVec4ucMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001CFA90, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igVec4ucMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igVec4ucMetaField's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVec4ucMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* D_00472590;

/* Creates the file's igVec4ucMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001CFA90() {
    if (!D_00472590) {
        D_00472590 = (igMetaField*)func_0015D620(igVec4ucMetaField::_Meta, func_001523F0());
        if (D_00472590) {
            func_0014CFB0(D_00470AE8, D_00472590);
            D_00472590->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_00472590);
        }
    }
}

/* Registers igVec4fMetaField when needed and returns a new instance made in the given memory
   pool. */
igVec4fMetaField* igVec4fMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec4fMetaField*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVec4fMetaField (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVec4fMetaField::instantiateVtable() {
    igVec4fMetaField* object = new (0) igVec4fMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec4fMetaField by handing its arkRegister to the meta system (0x15E780). */
void igVec4fMetaField::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec4fMetaField's meta object (base
   igMetaField, instance size 0x34). */
igObjectRef igVec4fMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001CFD60, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igVec4fMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igVec4fMetaField's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVec4fMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* D_004725A0;

/* Creates the file's igVec4fMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001CFD60() {
    if (!D_004725A0) {
        D_004725A0 = (igMetaField*)func_0015D620(igVec4fMetaField::_Meta, func_001523F0());
        if (D_004725A0) {
            func_0014CFB0(D_00470AE8, D_004725A0);
            D_004725A0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004725A0);
        }
    }
}

/* Builds a throwaway igVec4fArrayMetaField (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVec4fArrayMetaField::instantiateVtable() {
    igVec4fArrayMetaField* object = new (0) igVec4fArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec4fArrayMetaField by handing its arkRegister to the meta system (0x15E780). */
void igVec4fArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec4fArrayMetaField's meta object (base
   igVec4fMetaField, instance size 0x38). */
igObjectRef igVec4fArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001D00B0, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igVec4fMetaField::arkRegister,
                                     igVec4fMetaField::getStaticMeta, getClassMeta,
                                     "igVec4fArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igVec4fArrayMetaField's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igVec4fArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igVec4fMetaField's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igVec4fMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igVec4fArrayMetaField_k_num;

/* Adds igVec4fArrayMetaField's own meta-fields after the inherited ones, in order: `_num` (int). */
void igVec4fArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igVec4fArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igMetaField* D_004725B0;

/* Creates the file's igVec4fArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001D00B0() {
    if (!D_004725B0) {
        D_004725B0 = (igMetaField*)func_0015D620(igVec4fArrayMetaField::_Meta, func_001523F0());
        if (D_004725B0) {
            func_0014CFB0(D_00470AE8, D_004725B0);
            D_004725B0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004725B0);
        }
    }
}

/* Registers igVec3fMetaField when needed and returns a new instance made in the given memory
   pool. */
igVec3fMetaField* igVec3fMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec3fMetaField*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVec3fMetaField (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVec3fMetaField::instantiateVtable() {
    igVec3fMetaField* object = new (0) igVec3fMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec3fMetaField by handing its arkRegister to the meta system (0x15E780). */
void igVec3fMetaField::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec3fMetaField's meta object (base
   igMetaField, instance size 0x34). */
igObjectRef igVec3fMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001D0380, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igVec3fMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igVec3fMetaField's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVec3fMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* D_004725C8;

/* Creates the file's igVec3fMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001D0380() {
    if (!D_004725C8) {
        D_004725C8 = (igMetaField*)func_0015D620(igVec3fMetaField::_Meta, func_001523F0());
        if (D_004725C8) {
            func_0014CFB0(D_00470AE8, D_004725C8);
            D_004725C8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004725C8);
        }
    }
}

/* Builds a throwaway igVec2fMetaField (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVec2fMetaField::instantiateVtable() {
    igVec2fMetaField* object = new (0) igVec2fMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec2fMetaField by handing its arkRegister to the meta system (0x15E780). */
void igVec2fMetaField::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec2fMetaField's meta object (base
   igMetaField, instance size 0x34). */
igObjectRef igVec2fMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001D0610, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igVec2fMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igVec2fMetaField's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVec2fMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* D_004725D8;

/* Creates the file's igVec2fMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001D0610() {
    if (!D_004725D8) {
        D_004725D8 = (igMetaField*)func_0015D620(igVec2fMetaField::_Meta, func_001523F0());
        if (D_004725D8) {
            func_0014CFB0(D_00470AE8, D_004725D8);
            D_004725D8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004725D8);
        }
    }
}

/* Builds a throwaway igSphere (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igSphere::instantiateVtable() {
    igSphere* object = new (0) igSphere;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSphere by handing its arkRegister to the meta system (0x15E780). */
void igSphere::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSphere's meta object (base igVolume,
   instance size 0x18). */
igObjectRef igSphere::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igVolume::arkRegister, igVolume::getStaticMeta,
                                     getClassMeta, "igSphere", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, func_001D0930, NULL);
    return list;
}

/* Returns igSphere's meta object, registering the class first when it is not registered yet. */
igMetaObject* igSphere::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igVolume's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igVolume::getStaticMeta() {
    return _Meta;
}

igMetaField* igSphere_k_center;
igMetaField* igSphere_k_radius;

/* Adds igSphere's own meta-fields after the inherited ones, in order: `_center` (igVec3f),
   `_radius` (float). */
void igSphere::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_center", "_radius"};
    static igMetaField** slots[] = {&igSphere_k_center, &igSphere_k_radius};
    static int offsets[] = {0x8, 0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = ig_meta_object_get_meta_field(meta, first);
    igVec3f center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    func_001D7C70(field, &center);
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 1), -1.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* igSphere's setup function: sets the sphere's entries in the volume function tables
   (func_001D6C10). */
extern "C" void func_001D0930() {
    func_001D6C10();
}

/* Builds a throwaway igRayList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igRayList::instantiateVtable() {
    igRayList* object = new (0) igRayList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igRayList by handing its arkRegister to the meta system (0x15E780). */
void igRayList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igRayList's meta object (base
   igObjectList, instance size 0x14; depends on igRay). */
igObjectRef igRayList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRay::registerClass, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igRayList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igRayList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igRayList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igRay when needed and returns a new instance made in the given memory pool. */
igRay* igRay::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRay*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igRay (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igRay::instantiateVtable() {
    igRay* object = new (0) igRay;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igRay by handing its arkRegister to the meta system (0x15E780). */
void igRay::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igRay's meta object (base igObject,
   instance size 0x24). */
igObjectRef igRay::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igRay", 0x24, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}

/* Returns igRay's meta object, registering the class first when it is not registered yet. */
igMetaObject* igRay::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igRay_k_pos;
igMetaField* igRay_k_dir;
igMetaField* igRay_k_len;

/* Adds igRay's own meta-fields after the inherited ones, in order: `_pos` (igVec3f), `_dir`
   (igVec3f), `_len` (float). */
void igRay::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool,
        (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_pos", "_dir", "_len"};
    static igMetaField** slots[] = {&igRay_k_pos, &igRay_k_dir, &igRay_k_len};
    static int offsets[] = {0x8, 0x14, 0x20};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    field = ig_meta_object_get_meta_field(meta, first);
    igVec3f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    func_001D7C70(field, &pos);
    field = ig_meta_object_get_meta_field(meta, first + 1);
    igVec3f dir;
    dir.x = 0.0f;
    dir.y = 1.0f;
    dir.z = 0.0f;
    func_001D7C70(field, &dir);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igPlane (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igPlane::instantiateVtable() {
    igPlane* object = new (0) igPlane;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPlane by handing its arkRegister to the meta system (0x15E780). */
void igPlane::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPlane's meta object (base igVolume,
   instance size 0x1C). */
igObjectRef igPlane::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igVolume::arkRegister, igVolume::getStaticMeta,
                                     getClassMeta, "igPlane", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, func_001D1020, NULL);
    return list;
}

/* Returns igPlane's meta object, registering the class first when it is not registered yet. */
igMetaObject* igPlane::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igPlane_k_norm;
igMetaField* igPlane_k_offset;
igMetaField* igPlane_k_octant;

/* Adds igPlane's own meta-fields after the inherited ones, in order: `_norm` (igVec3f), `_offset`
   (float), `_octant` (enum). */
void igPlane::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, ig_float_meta_field_instantiate_from_pool, func_00128E30};
    static const char* names[] = {"_norm", "_offset", "_octant"};
    static igMetaField** slots[] = {&igPlane_k_norm, &igPlane_k_offset, &igPlane_k_octant};
    static int offsets[] = {0x8, 0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    field->_getMetaEnumFunction = func_001CF0C0;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* igPlane's setup function: sets the plane's entries in the volume function tables
   (func_001D5D90). */
extern "C" void func_001D1020() {
    func_001D5D90();
}

/* Registers igMatrix44fMetaField when needed and returns a new instance made in the given memory
   pool. */
igMatrix44fMetaField* igMatrix44fMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMatrix44fMetaField*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igMatrix44fMetaField (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMatrix44fMetaField::instantiateVtable() {
    igMatrix44fMetaField* object = new (0) igMatrix44fMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMatrix44fMetaField by handing its arkRegister to the meta system (0x15E780). */
void igMatrix44fMetaField::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMatrix44fMetaField's meta object (base
   igMetaField, instance size 0x34). */
igObjectRef igMatrix44fMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001D1270, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igMatrix44fMetaField", 0x34, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igMatrix44fMetaField's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igMatrix44fMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* D_00472648;

/* Creates the file's igMatrix44fMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001D1270() {
    if (!D_00472648) {
        D_00472648 = (igMetaField*)func_0015D620(igMatrix44fMetaField::_Meta, func_001523F0());
        if (D_00472648) {
            func_0014CFB0(D_00470AE8, D_00472648);
            D_00472648->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_00472648);
        }
    }
}

/* Registers igGetCenterFunctionList when needed and returns a new instance made in the given
   memory pool. */
igGetCenterFunctionList* igGetCenterFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGetCenterFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igGetCenterFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igGetCenterFunctionList::instantiateVtable() {
    igGetCenterFunctionList* object = new (0) igGetCenterFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGetCenterFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igGetCenterFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGetCenterFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igGetCenterFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igGetCenterFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igGetCenterFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igGetCenterFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igIsEmptyFunctionList when needed and returns a new instance made in the given memory
   pool. */
igIsEmptyFunctionList* igIsEmptyFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIsEmptyFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igIsEmptyFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igIsEmptyFunctionList::instantiateVtable() {
    igIsEmptyFunctionList* object = new (0) igIsEmptyFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igIsEmptyFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igIsEmptyFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igIsEmptyFunctionList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igIsEmptyFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igIsEmptyFunctionList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}

/* Returns igIsEmptyFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igIsEmptyFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igEmptyFunctionList when needed and returns a new instance made in the given memory
   pool. */
igEmptyFunctionList* igEmptyFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igEmptyFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igEmptyFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igEmptyFunctionList::instantiateVtable() {
    igEmptyFunctionList* object = new (0) igEmptyFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igEmptyFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igEmptyFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igEmptyFunctionList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igEmptyFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igEmptyFunctionList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}

/* Returns igEmptyFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igEmptyFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igTransformFunctionList when needed and returns a new instance made in the given
   memory pool. */
igTransformFunctionList* igTransformFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTransformFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTransformFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTransformFunctionList::instantiateVtable() {
    igTransformFunctionList* object = new (0) igTransformFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTransformFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igTransformFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTransformFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igTransformFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igTransformFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igTransformFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTransformFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igContainsVecFunctionList when needed and returns a new instance made in the given
   memory pool. */
igContainsVecFunctionList* igContainsVecFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContainsVecFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igContainsVecFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igContainsVecFunctionList::instantiateVtable() {
    igContainsVecFunctionList* object = new (0) igContainsVecFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igContainsVecFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igContainsVecFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igContainsVecFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igContainsVecFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igContainsVecFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igContainsVecFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igContainsVecFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igExtendByVecFunctionList when needed and returns a new instance made in the given
   memory pool. */
igExtendByVecFunctionList* igExtendByVecFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igExtendByVecFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igExtendByVecFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igExtendByVecFunctionList::instantiateVtable() {
    igExtendByVecFunctionList* object = new (0) igExtendByVecFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igExtendByVecFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igExtendByVecFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igExtendByVecFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igExtendByVecFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igExtendByVecFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igExtendByVecFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igExtendByVecFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igContainsRayFunctionList when needed and returns a new instance made in the given
   memory pool. */
igContainsRayFunctionList* igContainsRayFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContainsRayFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igContainsRayFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igContainsRayFunctionList::instantiateVtable() {
    igContainsRayFunctionList* object = new (0) igContainsRayFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igContainsRayFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igContainsRayFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igContainsRayFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igContainsRayFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igContainsRayFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igContainsRayFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igContainsRayFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igExtendByRayFunctionList when needed and returns a new instance made in the given
   memory pool. */
igExtendByRayFunctionList* igExtendByRayFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igExtendByRayFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igExtendByRayFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igExtendByRayFunctionList::instantiateVtable() {
    igExtendByRayFunctionList* object = new (0) igExtendByRayFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igExtendByRayFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igExtendByRayFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igExtendByRayFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igExtendByRayFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igExtendByRayFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igExtendByRayFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igExtendByRayFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igRayIntersectionFunctionList when needed and returns a new instance made in the
   given memory pool. */
igRayIntersectionFunctionList* igRayIntersectionFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRayIntersectionFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igRayIntersectionFunctionList (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igRayIntersectionFunctionList::instantiateVtable() {
    igRayIntersectionFunctionList* object = new (0) igRayIntersectionFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igRayIntersectionFunctionList by handing its arkRegister to the meta system
   (0x15E780). */
void igRayIntersectionFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igRayIntersectionFunctionList's meta
   object (base igDataList, instance size 0x14). */
igObjectRef igRayIntersectionFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igRayIntersectionFunctionList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igRayIntersectionFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igRayIntersectionFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igContainsFunctionList when needed and returns a new instance made in the given
   memory pool. */
igContainsFunctionList* igContainsFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContainsFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igContainsFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igContainsFunctionList::instantiateVtable() {
    igContainsFunctionList* object = new (0) igContainsFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igContainsFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igContainsFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igContainsFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igContainsFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igContainsFunctionList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}

/* Returns igContainsFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igContainsFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igExtendByFunctionList when needed and returns a new instance made in the given
   memory pool. */
igExtendByFunctionList* igExtendByFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igExtendByFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igExtendByFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igExtendByFunctionList::instantiateVtable() {
    igExtendByFunctionList* object = new (0) igExtendByFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igExtendByFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igExtendByFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igExtendByFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igExtendByFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igExtendByFunctionList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}

/* Returns igExtendByFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igExtendByFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igIntersectionFunctionList when needed and returns a new instance made in the given
   memory pool. */
igIntersectionFunctionList* igIntersectionFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntersectionFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igIntersectionFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igIntersectionFunctionList::instantiateVtable() {
    igIntersectionFunctionList* object = new (0) igIntersectionFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igIntersectionFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igIntersectionFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igIntersectionFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igIntersectionFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igIntersectionFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igIntersectionFunctionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igIntersectionFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igMatrix44fList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMatrix44fList::instantiateVtable() {
    igMatrix44fList* object = new (0) igMatrix44fList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMatrix44fList by handing its arkRegister to the meta system (0x15E780). */
void igMatrix44fList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMatrix44fList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igMatrix44fList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igMatrix44fList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igMatrix44fList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igMatrix44fList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMatrix44fList_k_data;

/* Replaces the inherited `_data` memory-ref field with a copy whose element type (`_memType`) is
   the igMatrix44f meta-field instance, so the list's data is read and written as igMatrix44f
   values; igMatrix44fList_k_data keeps the copy. */
void igMatrix44fList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    int index;
    igMemoryRefMetaField* field;

    field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    field->_memType = D_00472648;
    field->_memSize = 0;
    field->_externalEnumStorage = &igMatrix44fList_k_data;
    func_0015DAA0(meta, index, field);
}

/* Registers igQuaternionfList when needed and returns a new instance made in the given memory
   pool. */
igQuaternionfList* igQuaternionfList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igQuaternionfList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igQuaternionfList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igQuaternionfList::instantiateVtable() {
    igQuaternionfList* object = new (0) igQuaternionfList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igQuaternionfList by handing its arkRegister to the meta system (0x15E780). */
void igQuaternionfList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igQuaternionfList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igQuaternionfList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igQuaternionfList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igQuaternionfList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igQuaternionfList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igQuaternionfList_k_data;

/* Replaces the inherited `_data` memory-ref field with a copy whose element type (`_memType`) is
   the igVec4f meta-field instance, so the list's data is read and written as igVec4f values;
   igQuaternionfList_k_data keeps the copy. */
void igQuaternionfList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    int index;
    igMemoryRefMetaField* field;

    field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_004725A0) {
        igVec4fMetaField::registerClass();
    }
    field->_memType = D_004725A0;
    field->_memSize = 0;
    field->_externalEnumStorage = &igQuaternionfList_k_data;
    func_0015DAA0(meta, index, field);
}

/* Registers igVec4ucList when needed and returns a new instance made in the given memory pool. */
igVec4ucList* igVec4ucList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec4ucList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVec4ucList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVec4ucList::instantiateVtable() {
    igVec4ucList* object = new (0) igVec4ucList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec4ucList by handing its arkRegister to the meta system (0x15E780). */
void igVec4ucList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec4ucList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igVec4ucList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igVec4ucList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igVec4ucList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igVec4ucList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVec4ucList_k_data;

/* Replaces the inherited `_data` memory-ref field with a copy whose element type (`_memType`) is
   the igVec4uc meta-field instance, so the list's data is read and written as igVec4uc values;
   igVec4ucList_k_data keeps the copy. */
void igVec4ucList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    int index;
    igMemoryRefMetaField* field;

    field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_00472590) {
        igVec4ucMetaField::registerClass();
    }
    field->_memType = D_00472590;
    field->_memSize = 0;
    field->_externalEnumStorage = &igVec4ucList_k_data;
    func_0015DAA0(meta, index, field);
}

/* Builds a throwaway igVec4fList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igVec4fList::instantiateVtable() {
    igVec4fList* object = new (0) igVec4fList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec4fList by handing its arkRegister to the meta system (0x15E780). */
void igVec4fList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec4fList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igVec4fList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igVec4fList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igVec4fList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igVec4fList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVec4fList_k_data;

/* Replaces the inherited `_data` memory-ref field with a copy whose element type (`_memType`) is
   the igVec4f meta-field instance, so the list's data is read and written as igVec4f values;
   igVec4fList_k_data keeps the copy. */
void igVec4fList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    int index;
    igMemoryRefMetaField* field;

    field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_004725A0) {
        igVec4fMetaField::registerClass();
    }
    field->_memType = D_004725A0;
    field->_memSize = 0;
    field->_externalEnumStorage = &igVec4fList_k_data;
    func_0015DAA0(meta, index, field);
}

/* Builds a throwaway igVec3fListList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVec3fListList::instantiateVtable() {
    igVec3fListList* object = new (0) igVec3fListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec3fListList by handing its arkRegister to the meta system (0x15E780). */
void igVec3fListList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec3fListList's meta object (base
   igObjectList, instance size 0x14; depends on igVec3fList). */
igObjectRef igVec3fListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec3fList::registerClass, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igVec3fListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igVec3fListList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVec3fListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igVec3fList when needed and returns a new instance made in the given memory pool. */
igVec3fList* igVec3fList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec3fList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVec3fList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igVec3fList::instantiateVtable() {
    igVec3fList* object = new (0) igVec3fList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec3fList by handing its arkRegister to the meta system (0x15E780). */
void igVec3fList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec3fList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igVec3fList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igVec3fList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igVec3fList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igVec3fList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVec3fList_k_data;

/* Replaces the inherited `_data` memory-ref field with a copy whose element type (`_memType`) is
   the igVec3f meta-field instance, so the list's data is read and written as igVec3f values;
   igVec3fList_k_data keeps the copy. */
void igVec3fList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    int index;
    igMemoryRefMetaField* field;

    field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_004725C8) {
        igVec3fMetaField::registerClass();
    }
    field->_memType = D_004725C8;
    field->_memSize = 0;
    field->_externalEnumStorage = &igVec3fList_k_data;
    func_0015DAA0(meta, index, field);
}

/* Registers igVec2fList when needed and returns a new instance made in the given memory pool. */
igVec2fList* igVec2fList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec2fList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVec2fList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igVec2fList::instantiateVtable() {
    igVec2fList* object = new (0) igVec2fList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVec2fList by handing its arkRegister to the meta system (0x15E780). */
void igVec2fList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVec2fList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igVec2fList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igVec2fList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igVec2fList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igVec2fList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVec2fList_k_data;

/* Replaces the inherited `_data` memory-ref field with a copy whose element type (`_memType`) is
   the igVec2f meta-field instance, so the list's data is read and written as igVec2f values;
   igVec2fList_k_data keeps the copy. */
void igVec2fList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    int index;
    igMemoryRefMetaField* field;

    field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_004725D8) {
        igVec2fMetaField::registerClass();
    }
    field->_memType = D_004725D8;
    field->_memSize = 0;
    field->_externalEnumStorage = &igVec2fList_k_data;
    func_0015DAA0(meta, index, field);
}

/* Registers igAABox when needed and returns a new instance made in the given memory pool. */
igAABox* igAABox::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAABox*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAABox (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igAABox::instantiateVtable() {
    igAABox* object = new (0) igAABox;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAABox by handing its arkRegister to the meta system (0x15E780). */
void igAABox::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAABox's meta object (base igVolume,
   instance size 0x20). */
igObjectRef igAABox::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igVolume::arkRegister, igVolume::getStaticMeta,
                                     getClassMeta, "igAABox", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, func_001D3FA0, NULL);
    return list;
}

/* Returns igAABox's meta object, registering the class first when it is not registered yet. */
igMetaObject* igAABox::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAABox_k_min;
igMetaField* igAABox_k_max;

/* Adds igAABox's own meta-fields after the inherited ones, in order: `_min` (igVec3f), `_max`
   (igVec3f). */
void igAABox::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool,
        (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool};
    static const char* names[] = {"_min", "_max"};
    static igMetaField** slots[] = {&igAABox_k_min, &igAABox_k_max};
    static int offsets[] = {0x8, 0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = ig_meta_object_get_meta_field(meta, first);
    igVec3f min;
    min.x = 3.4028235e+38f;
    min.y = 3.4028235e+38f;
    min.z = 3.4028235e+38f;
    func_001D7C70(field, &min);
    field = ig_meta_object_get_meta_field(meta, first + 1);
    igVec3f max;
    max.x = -3.4028235e+38f;
    max.y = -3.4028235e+38f;
    max.z = -3.4028235e+38f;
    func_001D7C70(field, &max);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* igAABox's setup function: sets the box's entries in the volume function tables (func_001D3FB0). */
extern "C" void func_001D3FA0() {
    func_001D3FB0();
}

extern "C" void func_001D9320(igMetaObject* a, igMetaObject* b, igIntersectionFunction function);
extern "C" bool func_001D4770(igAABox* a, igAABox* b);
extern "C" bool func_001D4830(igAABox* box, igPlane* plane);
extern "C" bool func_001D46C0(igVolume* a, igVolume* b);
extern "C" void func_001D9400(igMetaObject* a, igMetaObject* b, igContainsFunction function);
extern "C" igVolumeContainment func_001D4A70(igVolume* a, igVolume* b);
extern "C" igVolumeContainment func_001D4A20(igVolume* a, igVolume* b);
extern "C" igVolumeContainment func_001D4B70(igVolume* a, igVolume* b);
extern "C" void func_001D9390(igMetaObject* a, igMetaObject* b, igExtendByFunction function);
extern "C" void func_001D4E50(igAABox* box, igAABox* other);
extern "C" void func_001D4EF0(igAABox* box, igSphere* sphere);
extern "C" void func_001D9470(igMetaObject* meta, igRayIntersectionFunction function);
extern "C" bool func_001D4890(igVolume* volume, igRay* ray);
extern "C" void func_001D94F0(igMetaObject* meta, igContainsRayFunction function);
extern "C" int func_001D4C60(igVolume* volume, igRay* ray);
extern "C" void func_001D94B0(igMetaObject* meta, igExtendByRayFunction function);
extern "C" void func_001D4DD0(igVolume* volume, igRay* ray);
extern "C" void func_001D9570(igMetaObject* meta, igContainsVecFunction function);
extern "C" int func_001D4D50(igAABox* box, const igVec3f* point);
extern "C" void func_001D9530(igMetaObject* meta, igExtendByVecFunction function);
extern "C" void func_001D95B0(igMetaObject* meta, igTransformFunction function);
extern "C" void func_001D5050(igAABox* box, const igMatrix44f* matrix);
extern "C" void func_001D95F0(igMetaObject* meta, igEmptyFunction function);
extern "C" void func_001D5060(igVolume* volume);
extern "C" void func_001D9630(igMetaObject* meta, igIsEmptyFunction function);
extern "C" bool func_001D5090(igAABox* box);
extern "C" void func_001D9670(igMetaObject* meta, igGetCenterFunction function);
extern "C" void func_001D50B0(igAABox* box, igVec3f* center);

/* Fills igAABox's entries of the volume function tables (pairs with igAABox, igPlane and
   igSphere first, registering a class whose meta is not registered yet). */
extern "C" void func_001D3FB0() {
    igMetaObject* meta;
    func_001D9320(igAABox::_Meta, igAABox::_Meta, (igIntersectionFunction)func_001D4770);
    meta = igAABox::_Meta;
    if (!igPlane::_Meta || !igPlane::_Meta->isRegistered()) {
        igPlane::registerClass();
    }
    func_001D9320(meta, igPlane::_Meta, (igIntersectionFunction)func_001D4830);
    meta = igAABox::_Meta;
    if (!igSphere::_Meta || !igSphere::_Meta->isRegistered()) {
        igSphere::registerClass();
    }
    func_001D9320(meta, igSphere::_Meta, (igIntersectionFunction)func_001D46C0);
    func_001D9400(igAABox::_Meta, igAABox::_Meta, func_001D4A70);
    func_001D9400(igAABox::_Meta, igPlane::_Meta, func_001D4A20);
    func_001D9400(igAABox::_Meta, igSphere::_Meta, func_001D4B70);
    func_001D9390(igAABox::_Meta, igAABox::_Meta, (igExtendByFunction)func_001D4E50);
    func_001D9390(igAABox::_Meta, igSphere::_Meta, (igExtendByFunction)func_001D4EF0);
    func_001D9470(igAABox::_Meta, func_001D4890);
    func_001D94F0(igAABox::_Meta, func_001D4C60);
    func_001D94B0(igAABox::_Meta, func_001D4DD0);
    func_001D9570(igAABox::_Meta, (igContainsVecFunction)func_001D4D50);
    func_001D9530(igAABox::_Meta, (igExtendByVecFunction)func_001D4FB0);
    func_001D95B0(igAABox::_Meta, (igTransformFunction)func_001D5050);
    func_001D95F0(igAABox::_Meta, func_001D5060);
    func_001D9630(igAABox::_Meta, (igIsEmptyFunction)func_001D5090);
    func_001D9670(igAABox::_Meta, (igGetCenterFunction)func_001D50B0);
}

#ifdef NON_MATCHING
/* FP registers of the middle corners swapped (f1/f2) (row in hard-functions.md) */
/* The box's eight corners, min first and max last. */
extern "C" void func_001D41C0(igAABox* box, igVec3f* corners) {
    corners[0] = box->_min;
    corners[1].set(box->_min.x, box->_min.y, box->_max.z);
    corners[2].set(box->_min.x, box->_max.y, box->_min.z);
    corners[3].set(box->_min.x, box->_max.y, box->_max.z);
    corners[4].set(box->_max.x, box->_min.y, box->_min.z);
    corners[5].set(box->_max.x, box->_min.y, box->_max.z);
    corners[6].set(box->_max.x, box->_max.y, box->_min.z);
    corners[7] = box->_max;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D41C0);
#endif

/* Writes the corner of the box in octant `region` (IG_MATH_SPATIAL_REGION bits: x 4, y 2, z 1)
   through a jump table; a set bit (that axis negative) takes the `_min` component, a clear bit
   the `_max` one, and a region above 7 writes nothing. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4290);

#ifdef NON_MATCHING
/* Component-wise sum (the corner sums keep pointers to the summed corner's y and z). */
static inline void addVec(igVec3f& r, const igVec3f& a, const igVec3f& b) {
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
}
/* Extends the box by a point, as func_001D4FB0. */
static inline void extendBox(igAABox* box, const igVec3f& point) {
    if (box->_min.x > point.x) {
        box->_min.x = point.x;
    }
    if (box->_min.y > point.y) {
        box->_min.y = point.y;
    }
    if (box->_min.z > point.z) {
        box->_min.z = point.z;
    }
    if (box->_max.x < point.x) {
        box->_max.x = point.x;
    }
    if (box->_max.y < point.y) {
        box->_max.y = point.y;
    }
    if (box->_max.z < point.z) {
        box->_max.z = point.z;
    }
}
/* NonMatching: the target keeps the box in s0 and &box->_min.y and .z in s1/s2 for the empty
   box; the reference locals give pointers to _min and _max instead (row in hard-functions.md). */
/* Transforms the box by a matrix: the minimum corner goes through the matrix, the edges become
   the matrix's scaled axes, and the box is rebuilt around the eight transformed corners. */
extern "C" void func_001D43A0(igAABox* box, const igMatrix44f* matrix) {
    igVec3f& min = box->_min;
    igVec3f& max = box->_max;
    if (!(min.x > max.x)) {
        igVec3f xAxis;
        igVec3f yAxis;
        igVec3f zAxis;
        float dx = max.x - min.x;
        float dy = max.y - min.y;
        float dz = max.z - min.z;
        xAxis.set(dx, dx, dx);
        yAxis.set(dy, dy, dy);
        zAxis.set(dz, dz, dz);
        xAxis.x *= matrix->m[0][0];
        xAxis.y *= matrix->m[0][1];
        xAxis.z *= matrix->m[0][2];
        yAxis.x *= matrix->m[1][0];
        yAxis.y *= matrix->m[1][1];
        yAxis.z *= matrix->m[1][2];
        zAxis.x *= matrix->m[2][0];
        zAxis.y *= matrix->m[2][1];
        zAxis.z *= matrix->m[2][2];
        igVec3f corners[8];
        corners[0] = min;
        ig_vec3f_transform_point(&corners[0], &corners[0], matrix);
        addVec(corners[1], corners[0], zAxis);
        addVec(corners[2], corners[0], yAxis);
        addVec(corners[3], corners[0], xAxis);
        addVec(corners[4], corners[2], zAxis);
        addVec(corners[5], corners[3], yAxis);
        addVec(corners[6], corners[3], zAxis);
        addVec(corners[7], corners[5], zAxis);
        min.x = min.y = min.z = 3.4028235e+38f;
        max.x = max.y = max.z = -3.4028235e+38f;
        for (int i = 0; i < 8; i++) {
            extendBox(box, corners[i]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D43A0);
#endif

/* Box against sphere: the squared distance from the centre to the box within the radius. */
extern "C" bool func_001D46C0(igVolume* a, igVolume* b) {
    igAABox* box = (igAABox*)a;
    igSphere* sphere = (igSphere*)b;
    if (box->_min.x > box->_max.x || sphere->_radius < 0.0f) {
        return false;
    }
    float distance = 0.0f;
    for (int i = 0; i < 3; i++) {
        if (sphere->_center[i] < box->_min[i]) {
            distance += (sphere->_center[i] - box->_min[i]) * (sphere->_center[i] - box->_min[i]);
        } else if (box->_max[i] < sphere->_center[i]) {
            distance += (sphere->_center[i] - box->_max[i]) * (sphere->_center[i] - box->_max[i]);
        }
    }
    return distance <= sphere->_radius * sphere->_radius;
}

/* Box against box: true when they overlap on every axis. */
extern "C" bool func_001D4770(igAABox* a, igAABox* b) {
    return b->_min.x <= a->_max.x && a->_min.x <= b->_max.x && b->_min.y <= a->_max.y &&
           a->_min.y <= b->_max.y && b->_min.z <= a->_max.z && a->_min.z <= b->_max.z;
}

/* Box against plane: the corner opposite the plane's octant, classified by the plane. */
extern "C" bool func_001D4830(igAABox* box, igPlane* plane) {
    if (box->_min.x > box->_max.x) {
        return false;
    }
    igVec3f corner;
    func_001D4290(box, ~plane->_octant & 7, &corner);
    return func_001D67F0(plane, &corner) == 2;
}

extern "C" int func_001D4D50(igAABox* box, const igVec3f* point);

/* Box against ray (slab test): true when the ray starts in the box or enters it within its length. */
extern "C" bool func_001D4890(igVolume* volume, igRay* ray) {
    igAABox* box = (igAABox*)volume;
    if (func_001D4D50(box, &ray->_pos) == 2) {
        return true;
    }
    float tnear = -3.4028235e+38f;
    float tfar = 3.4028235e+38f;
    for (int i = 0; i < 3; i++) {
        if (igFabs(ray->_dir[i]) < 5e-07f) {
            if (box->_max[i] < ray->_pos[i] || ray->_pos[i] < box->_min[i]) {
                return false;
            }
        } else {
            float t1 = (box->_min[i] - ray->_pos[i]) / ray->_dir[i];
            float t2 = (box->_max[i] - ray->_pos[i]) / ray->_dir[i];
            if (t1 > t2) {
                float t = t1;
                t1 = t2;
                t2 = t;
            }
            if (t1 > tnear) {
                tnear = t1;
            }
            if (t2 < tfar) {
                tfar = t2;
            }
            if (tnear > tfar || tfar < 0.0f) {
                return false;
            }
        }
    }
    return igFabs(tnear) <= ray->_len;
}

/* Box contains plane: 1 when the plane cuts the box, 0 otherwise (an empty box is outside). */
extern "C" igVolumeContainment func_001D4A20(igVolume* a, igVolume* b) {
    igAABox* box = (igAABox*)a;
    if (box->_min.x > box->_max.x) {
        return IG_VOLUME_OUTSIDE;
    }
    bool cuts = func_001D60B0((igPlane*)b, box);
    return cuts ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
}

/* Box contains box: 0 outside, 1 overlapping, 2 inside. */
extern "C" igVolumeContainment func_001D4A70(igVolume* a, igVolume* b) {
    igAABox* box = (igAABox*)a;
    igAABox* other = (igAABox*)b;
    if (box->_min.x > box->_max.x || other->_min.x > other->_max.x) {
        return IG_VOLUME_OUTSIDE;
    }
    if (func_001D9710(a, b)) {
        if (box->_min.x <= other->_min.x && box->_max.x >= other->_max.x &&
            box->_min.y <= other->_min.y && box->_max.y >= other->_max.y &&
            box->_min.z <= other->_min.z && box->_max.z >= other->_max.z) {
            return IG_VOLUME_INSIDE;
        }
        return IG_VOLUME_OVERLAP;
    }
    return IG_VOLUME_OUTSIDE;
}

#ifdef NON_MATCHING
/* the original squares every distance before the first compare (row in hard-functions.md) */
/* Box contains sphere: 0 outside, 1 overlapping, 2 inside (every face at least a radius away). */
extern "C" igVolumeContainment func_001D4B70(igVolume* a, igVolume* b) {
    igAABox* box = (igAABox*)a;
    igSphere* sphere = (igSphere*)b;
    if (!func_001D46C0(a, b)) {
        return IG_VOLUME_OUTSIDE;
    }
    float dxMin = sphere->_center.x - box->_min.x;
    float dxMax = sphere->_center.x - box->_max.x;
    float dyMin = sphere->_center.y - box->_min.y;
    float dyMax = sphere->_center.y - box->_max.y;
    float dzMin = sphere->_center.z - box->_min.z;
    float dzMax = sphere->_center.z - box->_max.z;
    float radius2 = sphere->_radius * sphere->_radius;
    if (radius2 <= dxMin * dxMin && radius2 <= dyMin * dyMin && radius2 <= dzMin * dzMin &&
        radius2 <= dxMax * dxMax && radius2 <= dyMax * dyMax && radius2 <= dzMax * dzMax) {
        return IG_VOLUME_INSIDE;
    }
    return IG_VOLUME_OVERLAP;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4B70);
#endif

/* Box contains ray: 0 for an empty box; 2 when both ends (`_pos` and `_pos + _dir * _len`) are
   inside, 1 when one is or the ray meets the box (func_001D4890), else 0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4C60);

/* Box contains point: 2 inside, 0 outside. */
extern "C" int func_001D4D50(igAABox* box, const igVec3f* point) {
    if (box->_min.x <= point->x && point->x <= box->_max.x && box->_min.y <= point->y &&
        point->y <= box->_max.y && box->_min.z <= point->z && point->z <= box->_max.z) {
        return 2;
    }
    return 0;
}

/* Extends the box by a ray: its origin and its end point. */
extern "C" void func_001D4DD0(igVolume* volume, igRay* ray) {
    igAABox* box = (igAABox*)volume;
    func_001D4FB0(box, &ray->_pos);
    float len = ray->_len;
    igVec3f end;
    end.x = ray->_pos.x + len * ray->_dir.x;
    end.y = ray->_pos.y + len * ray->_dir.y;
    end.z = ray->_pos.z + len * ray->_dir.z;
    func_001D4FB0(box, &end);
}

/* Extends the box by another box. */
extern "C" void func_001D4E50(igAABox* box, igAABox* other) {
    if (box->_min.x > other->_min.x) {
        box->_min.x = other->_min.x;
    }
    if (box->_min.y > other->_min.y) {
        box->_min.y = other->_min.y;
    }
    if (box->_min.z > other->_min.z) {
        box->_min.z = other->_min.z;
    }
    if (box->_max.x < other->_max.x) {
        box->_max.x = other->_max.x;
    }
    if (box->_max.y < other->_max.y) {
        box->_max.y = other->_max.y;
    }
    if (box->_max.z < other->_max.z) {
        box->_max.z = other->_max.z;
    }
}

/* Extends the box by a sphere (none when the radius is negative). */
extern "C" void func_001D4EF0(igAABox* box, igSphere* sphere) {
    float radius = sphere->_radius;
    if (radius < 0.0f) {
        return;
    }
    igVec3f lo;
    igVec3f hi;
    lo.x = sphere->_center.x - radius;
    lo.y = sphere->_center.y - radius;
    lo.z = sphere->_center.z - radius;
    hi.x = sphere->_center.x + radius;
    hi.y = sphere->_center.y + radius;
    hi.z = sphere->_center.z + radius;
    if (box->_min.x > lo.x) {
        box->_min.x = lo.x;
    }
    if (box->_min.y > lo.y) {
        box->_min.y = lo.y;
    }
    if (box->_min.z > lo.z) {
        box->_min.z = lo.z;
    }
    if (box->_max.x < hi.x) {
        box->_max.x = hi.x;
    }
    if (box->_max.y < hi.y) {
        box->_max.y = hi.y;
    }
    if (box->_max.z < hi.z) {
        box->_max.z = hi.z;
    }
}

/* Extends the box by a point. */
extern "C" void func_001D4FB0(igAABox* box, const igVec3f* point) {
    if (box->_min.x > point->x) {
        box->_min.x = point->x;
    }
    if (box->_min.y > point->y) {
        box->_min.y = point->y;
    }
    if (box->_min.z > point->z) {
        box->_min.z = point->z;
    }
    if (box->_max.x < point->x) {
        box->_max.x = point->x;
    }
    if (box->_max.y < point->y) {
        box->_max.y = point->y;
    }
    if (box->_max.z < point->z) {
        box->_max.z = point->z;
    }
}

/* Transforms the box by a matrix (func_001D43A0). */
extern "C" void func_001D5050(igAABox* box, const igMatrix44f* matrix) {
    func_001D43A0(box, matrix);
}

/* Makes the box empty: the minimum at FLT_MAX and the maximum at -FLT_MAX. */
extern "C" void func_001D5060(igVolume* volume) {
    igAABox* box = (igAABox*)volume;
    box->_min.x = box->_min.y = box->_min.z = 3.4028235e+38f;
    box->_max.x = box->_max.y = box->_max.z = -3.4028235e+38f;
}

/* Box is empty. */
extern "C" bool func_001D5090(igAABox* box) {
    return box->_min.x > box->_max.x;
}

/* Box centre. */
extern "C" void func_001D50B0(igAABox* box, igVec3f* center) {
    center->x = 0.5f * box->_min.x + 0.5f * box->_max.x;
    center->y = 0.5f * box->_min.y + 0.5f * box->_max.y;
    center->z = 0.5f * box->_min.z + 0.5f * box->_max.z;
}

#ifdef NON_MATCHING
extern "C" void ig_vec3f_cross(igVec3f* out, const igVec3f* a, const igVec3f* b);

/* True when the float's sign bit is set (read through igFloatBits, so -0.0f counts). */
static inline bool isNegative(float x) {
    igFloatBits u;
    u.f = x;
    return u.bits.sign;
}

/* True when the float's sign bit is clear. */
static inline bool isPositive(float x) {
    return !isNegative(x);
}

/* True for a float within 5e-7 of zero. */
static inline bool isNearZero(float x) {
    return x >= -5e-7f && x <= 5e-7f;
}

/* Ray against the triangle v0 v1 v2: writes the unit normal and the hit point and returns the
   distance along the ray; -2 when the triangle faces the culled way (cull 0: front faces
   kept, 1: back faces kept, 2: both) or lies along the ray, -3 when the plane is behind the
   ray or past its length, -4 when the hit is outside the triangle. */
extern "C" float func_001D5100(igRay* ray, igVec3f* v0, igVec3f* v1, igVec3f* v2, igVec3f* hit, igVec3f* normal, int cull) {
    igVec3f edge1;
    igVec3f edge2;
    edge1.x = v1->x - v0->x;
    edge1.y = v1->y - v0->y;
    edge1.z = v1->z - v0->z;
    edge2.x = v2->x - v0->x;
    edge2.y = v2->y - v0->y;
    edge2.z = v2->z - v0->z;
    ig_vec3f_cross(normal, &edge1, &edge2);
    float inv = 1.0f / sqrtf(normal->dot(*normal));
    normal->x = normal->x * inv;
    normal->y = normal->y * inv;
    normal->z = normal->z * inv;
    float denom = normal->dot(ray->_dir);
    if (cull != 2) {
        if ((isPositive(denom) && cull == 0) || (isNegative(denom) && cull == 1) || isNearZero(denom) || !(denom == denom)) {
            return -2.0f;
        }
    }
    float t = -(normal->x * (ray->_pos.x - v0->x) + normal->y * (ray->_pos.y - v0->y) + normal->z * (ray->_pos.z - v0->z)) / denom;
    if (isNegative(t) || !(t <= ray->_len)) {
        return -3.0f;
    }
    hit->x = ray->_pos.x + t * ray->_dir.x;
    hit->y = ray->_pos.y + t * ray->_dir.y;
    hit->z = ray->_pos.z + t * ray->_dir.z;
    igVec3f a;
    igVec3f b;
    igVec3f c;
    a.x = v0->x - hit->x;
    a.y = v0->y - hit->y;
    a.z = v0->z - hit->z;
    b.x = v1->x - hit->x;
    b.y = v1->y - hit->y;
    b.z = v1->z - hit->z;
    c.x = v2->x - hit->x;
    c.y = v2->y - hit->y;
    c.z = v2->z - hit->z;
    igVec3f ab;
    igVec3f bc;
    igVec3f ca;
    ig_vec3f_cross(&ab, &a, &b);
    ig_vec3f_cross(&bc, &b, &c);
    ig_vec3f_cross(&ca, &c, &a);
    float d0 = ab.dot(*normal);
    float d1 = bc.dot(*normal);
    float d2 = ca.dot(*normal);
    if (isNegative(d0) & isNegative(d1) & isNegative(d2)) {
        return t;
    }
    if (!isNegative(d0) & !isNegative(d1) & !isNegative(d2)) {
        return t;
    }
    return -4.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5100);
#endif

/* Parses count numbers of elementSize bytes, floats or integers, from a string for the math
   meta-fields' slot 0xD8 (handbook 2.6); returns the characters read, 0 on an error. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D55A0);

/* Each element is _size / 4 floats, handed to igFloatMetaField's instance. */
void igMatrix44fMetaField::endianSwap(void* data, int count) {
    unsigned int floats = _size / sizeof(float);
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    D_0046FF28->endianSwap(data, count * floats);
}

/* Reads the value from a string (0x1D55A0 parses the components). */
int igMatrix44fMetaField::valueFromString(void* value, const char* string, int arg) {
    return func_001D55A0(string, value, 0x10, 4, true);
}

/* Slot 0xDC: prints the matrix's sixteen floats with sprintf and returns the text as a pooled
   string. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", valueToString__20igMatrix44fMetaFieldFPvi);

/* Slot 0x5C: the value size, 0x40 bytes. */
unsigned short igMatrix44fMetaField::getTypeSize() {
    return 0x40;
}

/* Sets an igMatrix44fMetaField's default value (slot 0x84 copies it). */
extern "C" void func_001D5D70(igMetaField* field, const igMatrix44f& value) {
    field->setDefaultValue(&value);
}

/* Slot 0x64: the value alignment, 16 bytes. */
int igMatrix44fMetaField::getTypeAlignment() {
    return 0x10;
}

extern "C" void func_001D9320(igMetaObject* a, igMetaObject* b, igIntersectionFunction function);
extern "C" bool func_001D6190(igPlane* a, igPlane* b);
extern "C" bool func_001D6120(igPlane* plane, igSphere* sphere);
extern "C" void func_001D9400(igMetaObject* a, igMetaObject* b, igContainsFunction function);
extern "C" igVolumeContainment func_001D63A0(igVolume* a, igVolume* b);
extern "C" int func_001D62A0(igPlane* plane, igSphere* sphere);
extern "C" int func_001D66B0(igVolume* a, igVolume* b);
extern "C" void func_001D9390(igMetaObject* a, igMetaObject* b, igExtendByFunction function);
extern "C" void func_001D6890();
extern "C" void func_001D68A0(igPlane* plane, igAABox* box);
extern "C" void func_001D68F0(igPlane* plane, igSphere* sphere);
extern "C" void func_001D9470(igMetaObject* meta, igRayIntersectionFunction function);
extern "C" bool func_001D6210(igPlane* plane, igRay* ray);
extern "C" void func_001D94F0(igMetaObject* meta, igContainsRayFunction function);
extern "C" int func_001D6740(igPlane* plane, igRay* ray);
extern "C" void func_001D94B0(igMetaObject* meta, igExtendByRayFunction function);
extern "C" void func_001D6960(igPlane* plane, igRay* ray);
extern "C" void func_001D9570(igMetaObject* meta, igContainsVecFunction function);
extern "C" void func_001D9530(igMetaObject* meta, igExtendByVecFunction function);
extern "C" void func_001D95B0(igMetaObject* meta, igTransformFunction function);
extern "C" void func_001D69E0(igPlane* plane, const igMatrix44f* matrix);
extern "C" void func_001D95F0(igMetaObject* meta, igEmptyFunction function);
extern "C" void func_001D69F0();
extern "C" void func_001D9630(igMetaObject* meta, igIsEmptyFunction function);
extern "C" bool func_001D6A00();
extern "C" void func_001D9670(igMetaObject* meta, igGetCenterFunction function);
extern "C" void func_001D6A10(igPlane* plane, igVec3f* center);

/* Fills igPlane's entries of the volume function tables (func_001D3FB0's twin). */
extern "C" void func_001D5D90() {
    igMetaObject* meta;
    meta = igPlane::_Meta;
    if (!igAABox::_Meta || !igAABox::_Meta->isRegistered()) {
        igAABox::registerClass();
    }
    func_001D9320(meta, igAABox::_Meta, (igIntersectionFunction)func_001D60B0);
    func_001D9320(igPlane::_Meta, igPlane::_Meta, (igIntersectionFunction)func_001D6190);
    meta = igPlane::_Meta;
    if (!igSphere::_Meta || !igSphere::_Meta->isRegistered()) {
        igSphere::registerClass();
    }
    func_001D9320(meta, igSphere::_Meta, (igIntersectionFunction)func_001D6120);
    func_001D9400(igPlane::_Meta, igAABox::_Meta, func_001D63A0);
    func_001D9400(igPlane::_Meta, igPlane::_Meta, (igContainsFunction)func_001D62A0);
    func_001D9400(igPlane::_Meta, igSphere::_Meta, (igContainsFunction)func_001D66B0);
    func_001D9390(igPlane::_Meta, igPlane::_Meta, (igExtendByFunction)func_001D6890);
    func_001D9390(igPlane::_Meta, igAABox::_Meta, (igExtendByFunction)func_001D68A0);
    func_001D9390(igPlane::_Meta, igSphere::_Meta, (igExtendByFunction)func_001D68F0);
    func_001D9470(igPlane::_Meta, (igRayIntersectionFunction)func_001D6210);
    func_001D94F0(igPlane::_Meta, (igContainsRayFunction)func_001D6740);
    func_001D94B0(igPlane::_Meta, (igExtendByRayFunction)func_001D6960);
    func_001D9570(igPlane::_Meta, (igContainsVecFunction)func_001D67F0);
    func_001D9530(igPlane::_Meta, (igExtendByVecFunction)func_001D6840);
    func_001D95B0(igPlane::_Meta, (igTransformFunction)func_001D69E0);
    func_001D95F0(igPlane::_Meta, (igEmptyFunction)func_001D69F0);
    func_001D9630(igPlane::_Meta, (igIsEmptyFunction)func_001D6A00);
    func_001D9670(igPlane::_Meta, (igGetCenterFunction)func_001D6A10);
}

/* Transform a plane by a matrix: the normal as a direction, a point on the plane as a point. */
extern "C" void func_001D5FB0(igPlane* plane, const igMatrix44f* matrix) {
    igVec3f point;
    float offset = plane->_offset;
    point.x = offset * plane->_norm.x;
    point.y = offset * plane->_norm.y;
    point.z = offset * plane->_norm.z;
    ig_vec3f_transform_vector(&plane->_norm, &plane->_norm, matrix);
    ig_vec3f_transform_point(&point, &point, matrix);
    float inv = 1.0f / sqrtf(plane->_norm.dot(plane->_norm));
    plane->_norm.x *= inv;
    plane->_norm.y *= inv;
    plane->_norm.z *= inv;
    plane->_offset = plane->_norm.dot(point);
    plane->_octant = func_001DC520(&plane->_norm);
}

/* Plane against box: the box corner opposite the plane's octant, classified by the plane. */
extern "C" bool func_001D60B0(igPlane* plane, igAABox* box) {
    if (box->_min.x > box->_max.x) {
        return false;
    }
    igVec3f corner;
    func_001D4290(box, ~plane->_octant & 7, &corner);
    return func_001D67F0(plane, &corner) == 2;
}

/* Plane against sphere: the centre's signed distance within the radius. */
extern "C" bool func_001D6120(igPlane* plane, igSphere* sphere) {
    float radius = sphere->_radius;
    if (radius < 0.0f) {
        return false;
    }
    return plane->_norm.x * sphere->_center.x + plane->_norm.y * sphere->_center.y +
               plane->_norm.z * sphere->_center.z - plane->_offset <=
           radius;
}

/* Plane against plane: they meet unless the normals are opposite and the planes apart. */
extern "C" bool func_001D6190(igPlane* a, igPlane* b) {
    float x = a->_norm.x + b->_norm.x;
    float y = a->_norm.y + b->_norm.y;
    float z = a->_norm.z + b->_norm.z;
    if (x * x + y * y + z * z < 5e-07f) {
        return 0.0f <= a->_offset + b->_offset;
    }
    return true;
}

/* Plane against ray: the start or the end point on the inner side. */
extern "C" bool func_001D6210(igPlane* plane, igRay* ray) {
    float distance = plane->_norm.x * ray->_pos.x + plane->_norm.y * ray->_pos.y +
                     plane->_norm.z * ray->_pos.z - plane->_offset;
    if (distance <= 0.0f) {
        return true;
    }
    return distance + ray->_len * (plane->_norm.x * ray->_dir.x + plane->_norm.y * ray->_dir.y +
                                   plane->_norm.z * ray->_dir.z) <=
           0.0f;
}

/* Plane against sphere: 0 outside, 1 not parallel to the plane through the centre direction,
   2 inside (the sphere's centre direction parallel or antiparallel to the normal). */
extern "C" int func_001D62A0(igPlane* plane, igSphere* sphere) {
    float d = plane->_norm.dot(sphere->_center);
    if (igFabs(d - 1.0f) < 5e-07f) {
        return sphere->_radius > plane->_offset ? 2 : 0;
    }
    if (igFabs(d + 1.0f) < 5e-07f) {
        float r = sphere->_radius;
        igVec3f p;
        p.x = r * sphere->_center.x;
        p.y = r * sphere->_center.y;
        p.z = r * sphere->_center.z;
        return func_001D67F0(plane, &p) ? 2 : 0;
    }
    return 1;
}

#ifdef NON_MATCHING
/* Plane against box: the corner on the plane's octant side decides inside (2); else the
   opposite corner decides overlap (1) or outside (0). */
extern "C" igVolumeContainment func_001D63A0(igVolume* a, igVolume* b) {
    igPlane* plane = (igPlane*)a;
    igAABox* box = (igAABox*)b;
    if (box->_min.x > box->_max.x) {
        return IG_VOLUME_OUTSIDE;
    }
    switch (plane->_octant) {
    case IG_MATH_SPATIAL_REGION_XN_YN_ZN: {
        if (func_001D67F0(plane, &box->_min)) {
            return IG_VOLUME_INSIDE;
        }
        return func_001D67F0(plane, &box->_max) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
    }
    case IG_MATH_SPATIAL_REGION_XN_YN_ZP: {
        igVec3f inner;
        inner.set(box->_min.x, box->_min.y, box->_max.z);
        if (func_001D67F0(plane, &inner)) {
            return IG_VOLUME_INSIDE;
        }
        igVec3f outer;
        outer.set(box->_max.x, box->_max.y, box->_min.z);
        return func_001D67F0(plane, &outer) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
    }
    case IG_MATH_SPATIAL_REGION_XN_YP_ZN: {
        igVec3f inner;
        inner.set(box->_min.x, box->_max.y, box->_min.z);
        if (func_001D67F0(plane, &inner)) {
            return IG_VOLUME_INSIDE;
        }
        igVec3f outer;
        outer.set(box->_max.x, box->_min.y, box->_max.z);
        return func_001D67F0(plane, &outer) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
    }
    case IG_MATH_SPATIAL_REGION_XN_YP_ZP: {
        igVec3f inner;
        inner.set(box->_min.x, box->_max.y, box->_max.z);
        if (func_001D67F0(plane, &inner)) {
            return IG_VOLUME_INSIDE;
        }
        igVec3f outer;
        outer.set(box->_max.x, box->_min.y, box->_min.z);
        return func_001D67F0(plane, &outer) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
    }
    case IG_MATH_SPATIAL_REGION_XP_YN_ZN: {
        igVec3f inner;
        inner.set(box->_max.x, box->_min.y, box->_min.z);
        if (func_001D67F0(plane, &inner)) {
            return IG_VOLUME_INSIDE;
        }
        igVec3f outer;
        outer.set(box->_min.x, box->_max.y, box->_max.z);
        return func_001D67F0(plane, &outer) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
    }
    case IG_MATH_SPATIAL_REGION_XP_YN_ZP: {
        igVec3f inner;
        inner.set(box->_max.x, box->_min.y, box->_max.z);
        if (func_001D67F0(plane, &inner)) {
            return IG_VOLUME_INSIDE;
        }
        igVec3f outer;
        outer.set(box->_min.x, box->_max.y, box->_min.z);
        return func_001D67F0(plane, &outer) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
    }
    case IG_MATH_SPATIAL_REGION_XP_YP_ZN: {
        igVec3f inner;
        inner.set(box->_max.x, box->_max.y, box->_min.z);
        if (func_001D67F0(plane, &inner)) {
            return IG_VOLUME_INSIDE;
        }
        igVec3f outer;
        outer.set(box->_min.x, box->_min.y, box->_max.z);
        return func_001D67F0(plane, &outer) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
    }
    case IG_MATH_SPATIAL_REGION_XP_YP_ZP: {
        if (func_001D67F0(plane, &box->_max)) {
            return IG_VOLUME_INSIDE;
        }
        return func_001D67F0(plane, &box->_min) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
    }
    }
    return IG_VOLUME_OUTSIDE;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D63A0);
#endif

/* Plane contains sphere: 2 wholly inside, 1 crossing, 0 outside. */
extern "C" int func_001D66B0(igVolume* a, igVolume* b) {
    igPlane* plane = (igPlane*)a;
    igSphere* sphere = (igSphere*)b;
    float radius = sphere->_radius;
    if (radius < 0.0f) {
        return 0;
    }
    float distance = plane->_norm.x * sphere->_center.x + plane->_norm.y * sphere->_center.y +
                     plane->_norm.z * sphere->_center.z - plane->_offset;
    int result;
    if (distance <= -radius) {
        result = 2;
    } else if (distance <= radius) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* Plane against a segment from the ray's start to start + dir: 2 both inside, 1 one, 0 none. */
extern "C" int func_001D6740(igPlane* plane, igRay* ray) {
    igVec3f end;
    end.x = ray->_pos.x + ray->_dir.x;
    end.y = ray->_pos.y + ray->_dir.y;
    end.z = ray->_pos.z + ray->_dir.z;
    bool start = func_001D67F0(plane, &ray->_pos) == 2;
    bool finish = func_001D67F0(plane, &end) == 2;
    if (start && finish) {
        return 2;
    }
    if (start || finish) {
        return 1;
    }
    return 0;
}

/* Plane contains point: 2 on the inner side, 0 outside. */
extern "C" int func_001D67F0(igPlane* plane, const igVec3f* point) {
    if (plane->_norm.x * point->x + plane->_norm.y * point->y + plane->_norm.z * point->z -
            plane->_offset <=
        0.0f) {
        return 2;
    }
    return 0;
}

/* Extends the plane by a point: moves the offset out to it. */
extern "C" void func_001D6840(igPlane* plane, const igVec3f* point) {
    float distance = point->x * plane->_norm.x + point->y * plane->_norm.y + point->z * plane->_norm.z;
    if (plane->_offset < distance) {
        plane->_offset = distance;
    }
}

/* Plane extend-by-plane: does nothing. */
extern "C" void func_001D6890() {
}

/* Extends the plane by a box's eight corners. */
extern "C" void func_001D68A0(igPlane* plane, igAABox* box) {
    if (box->_min.x <= box->_max.x) {
        igVec3f corners[8];
        func_001D41C0(box, corners);
        func_001D9890(plane, corners, 8);
    }
}

/* Extends the plane by a sphere: its furthest point along the normal. */
extern "C" void func_001D68F0(igPlane* plane, igSphere* sphere) {
    float radius = sphere->_radius;
    if (radius < 0.0f) {
        return;
    }
    igVec3f point;
    point.x = sphere->_center.x + radius * plane->_norm.x;
    point.y = sphere->_center.y + radius * plane->_norm.y;
    point.z = sphere->_center.z + radius * plane->_norm.z;
    func_001D6840(plane, &point);
}

/* Extends the plane by a ray's start and end points. */
extern "C" void func_001D6960(igPlane* plane, igRay* ray) {
    igVec3f end;
    float len = ray->_len;
    end.x = ray->_pos.x + len * ray->_dir.x;
    end.y = ray->_pos.y + len * ray->_dir.y;
    end.z = ray->_pos.z + len * ray->_dir.z;
    func_001D6840(plane, &ray->_pos);
    func_001D6840(plane, &end);
}

/* Plane transform (the entry the transform table holds). */
extern "C" void func_001D69E0(igPlane* plane, const igMatrix44f* matrix) {
    func_001D5FB0(plane, matrix);
}

/* Plane make-empty: does nothing (a plane has no empty state). */
extern "C" void func_001D69F0() {
}

/* Plane is-empty: always false. */
extern "C" bool func_001D6A00() {
    return false;
}

/* Plane centre: the normal scaled by the offset. */
extern "C" void func_001D6A10(igPlane* plane, igVec3f* center) {
    float offset = plane->_offset;
    center->x = offset * plane->_norm.x;
    center->y = offset * plane->_norm.y;
    center->z = offset * plane->_norm.z;
}

/* Ray from one point to another: the direction is normalised unless the length is tiny. */
extern "C" void func_001D6A40(igRay* ray, const igVec3f* from, const igVec3f* to) {
    ray->_pos.x = from->x;
    ray->_pos.y = from->y;
    ray->_pos.z = from->z;
    ray->_dir.x = to->x - from->x;
    ray->_dir.y = to->y - from->y;
    ray->_dir.z = to->z - from->z;
    ray->_len = sqrtf(ray->_dir.x * ray->_dir.x + ray->_dir.y * ray->_dir.y + ray->_dir.z * ray->_dir.z);
    if (5e-07f < ray->_len) {
        float inv = 1.0f / ray->_len;
        ray->_dir.x *= inv;
        ray->_dir.y *= inv;
        ray->_dir.z *= inv;
    }
}

/* Transforms a ray by a matrix: both ends go through ig_vec3f_transform_point, then `_dir` is the unit
   vector between them and `_len` their distance. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6AF0);

extern "C" void func_001D9320(igMetaObject* a, igMetaObject* b, igIntersectionFunction function);
extern "C" bool func_001D6EF0(igVolume* a, igVolume* b);
extern "C" bool func_001D6FA0(igSphere* sphere, igPlane* plane);
extern "C" bool func_001D7010(igVolume* a, igVolume* b);
extern "C" void func_001D9400(igMetaObject* a, igMetaObject* b, igContainsFunction function);
extern "C" igVolumeContainment func_001D71F0(igVolume* a, igVolume* b);
extern "C" igVolumeContainment func_001D71A0(igVolume* a, igVolume* b);
extern "C" igVolumeContainment func_001D7310(igVolume* a, igVolume* b);
extern "C" void func_001D9390(igMetaObject* a, igMetaObject* b, igExtendByFunction function);
extern "C" void func_001D7510(igSphere* sphere, igAABox* box);
extern "C" void func_001D7600(igVolume* a, igVolume* b);
extern "C" void func_001D9470(igMetaObject* meta, igRayIntersectionFunction function);
extern "C" int func_001D70A0(igSphere* sphere, igRay* ray);
extern "C" void func_001D94F0(igMetaObject* meta, igContainsRayFunction function);
extern "C" int func_001D73B0(igVolume* volume, igRay* ray);
extern "C" void func_001D94B0(igMetaObject* meta, igExtendByRayFunction function);
extern "C" void func_001D77B0(igVolume* volume, igRay* ray);
extern "C" void func_001D9570(igMetaObject* meta, igContainsVecFunction function);
extern "C" int func_001D74A0(igVolume* volume, const igVec3f* point);
extern "C" void func_001D9530(igMetaObject* meta, igExtendByVecFunction function);
extern "C" void func_001D7830(igVolume* volume, const igVec3f* point);
extern "C" void func_001D95B0(igMetaObject* meta, igTransformFunction function);
extern "C" void func_001D7930(igSphere* sphere, const igMatrix44f* matrix);
extern "C" void func_001D95F0(igMetaObject* meta, igEmptyFunction function);
extern "C" void func_001D7940(igSphere* sphere);
extern "C" void func_001D9630(igMetaObject* meta, igIsEmptyFunction function);
extern "C" bool func_001D7950(igSphere* sphere);
extern "C" void func_001D9670(igMetaObject* meta, igGetCenterFunction function);
extern "C" void func_001D7980(igSphere* sphere, igVec3f* center);

/* Fills igSphere's entries of the volume function tables (func_001D3FB0's twin). */
extern "C" void func_001D6C10() {
    igMetaObject* meta;
    meta = igSphere::_Meta;
    if (!igAABox::_Meta || !igAABox::_Meta->isRegistered()) {
        igAABox::registerClass();
    }
    func_001D9320(meta, igAABox::_Meta, (igIntersectionFunction)func_001D6EF0);
    meta = igSphere::_Meta;
    if (!igPlane::_Meta || !igPlane::_Meta->isRegistered()) {
        igPlane::registerClass();
    }
    func_001D9320(meta, igPlane::_Meta, (igIntersectionFunction)func_001D6FA0);
    func_001D9320(igSphere::_Meta, igSphere::_Meta, (igIntersectionFunction)func_001D7010);
    func_001D9400(igSphere::_Meta, igAABox::_Meta, func_001D71F0);
    func_001D9400(igSphere::_Meta, igPlane::_Meta, func_001D71A0);
    func_001D9400(igSphere::_Meta, igSphere::_Meta, func_001D7310);
    func_001D9390(igSphere::_Meta, igAABox::_Meta, (igExtendByFunction)func_001D7510);
    func_001D9390(igSphere::_Meta, igSphere::_Meta, func_001D7600);
    func_001D9470(igSphere::_Meta, (igRayIntersectionFunction)func_001D70A0);
    func_001D94F0(igSphere::_Meta, func_001D73B0);
    func_001D94B0(igSphere::_Meta, func_001D77B0);
    func_001D9570(igSphere::_Meta, func_001D74A0);
    func_001D9530(igSphere::_Meta, func_001D7830);
    func_001D95B0(igSphere::_Meta, (igTransformFunction)func_001D7930);
    func_001D95F0(igSphere::_Meta, (igEmptyFunction)func_001D7940);
    func_001D9630(igSphere::_Meta, (igIsEmptyFunction)func_001D7950);
    func_001D9670(igSphere::_Meta, (igGetCenterFunction)func_001D7980);
}

/* Transforms a sphere: the radius scales by the longest of the matrix's three row lengths
   (rows 0-2 of the upper 3x3), the centre goes through the point transform. */
extern "C" void func_001D6E20(igSphere* sphere, const igMatrix44f* matrix) {
    if (!sphere->isEmpty()) {
        float s0 = igLengthSquared(matrix->m[0][0], matrix->m[0][1], matrix->m[0][2]);
        float s1 = igLengthSquared(matrix->m[1][0], matrix->m[1][1], matrix->m[1][2]);
        float s2 = igLengthSquared(matrix->m[2][0], matrix->m[2][1], matrix->m[2][2]);
        float max;
        if (s0 > s1 && s0 > s2) {
            max = s0;
        } else if (s1 > s2) {
            max = s1;
        } else {
            max = s2;
        }
        sphere->_radius *= sqrtf(max);
        ig_vec3f_transform_point(&sphere->_center, &sphere->_center, matrix);
    }
}

/* Sphere against box: the squared distance from the centre to the box within the radius. */
extern "C" bool func_001D6EF0(igVolume* a, igVolume* b) {
    igSphere* sphere = (igSphere*)a;
    igAABox* box = (igAABox*)b;
    if (box->_min.x > box->_max.x || sphere->_radius < 0.0f) {
        return false;
    }
    float distance = 0.0f;
    for (int i = 0; i < 3; i++) {
        if (sphere->_center[i] < box->_min[i]) {
            distance += (sphere->_center[i] - box->_min[i]) * (sphere->_center[i] - box->_min[i]);
        } else if (sphere->_center[i] > box->_max[i]) {
            distance += (sphere->_center[i] - box->_max[i]) * (sphere->_center[i] - box->_max[i]);
        }
    }
    return distance <= sphere->_radius * sphere->_radius;
}

/* Sphere against plane. */
extern "C" bool func_001D6FA0(igSphere* sphere, igPlane* plane) {
    float radius = sphere->_radius;
    if (radius < 0.0f) {
        return false;
    }
    return 0.0f <= radius + plane->_offset -
                       (sphere->_center.x * plane->_norm.x + sphere->_center.y * plane->_norm.y +
                        sphere->_center.z * plane->_norm.z);
}

/* Sphere against sphere: the centres closer than the sum of the radii. */
extern "C" bool func_001D7010(igVolume* a, igVolume* b) {
    igSphere* sphere = (igSphere*)a;
    igSphere* other = (igSphere*)b;
    if (sphere->_radius < 0.0f || other->_radius < 0.0f) {
        return false;
    }
    float sum = sphere->_radius + other->_radius;
    float dy = sphere->_center.y - other->_center.y;
    float dx = sphere->_center.x - other->_center.x;
    float dz = sphere->_center.z - other->_center.z;
    return dx * dx + dy * dy + dz * dz <= sum * sum;
}

/* Sphere against ray: 1 when the ray meets the sphere's surface within its length. */
extern "C" int func_001D70A0(igSphere* sphere, igRay* ray) {
    float r = sphere->_radius;
    if (r < 0.0f) {
        return 0;
    }
    igVec3f d;
    d.x = sphere->_center.x - ray->_pos.x;
    d.y = sphere->_center.y - ray->_pos.y;
    d.z = sphere->_center.z - ray->_pos.z;
    float b = d.dot(ray->_dir);
    float disc = r * r + b * b - d.x * d.x - d.y * d.y - d.z * d.z;
    if (disc < 0.0f) {
        return 0;
    }
    disc = sqrtf(disc);
    float t = b - disc;
    if (0.0f <= t && t <= ray->_len) {
        return 1;
    }
    t = b + disc;
    if (0.0f <= t && t <= ray->_len) {
        return 1;
    }
    return 0;
}

/* Sphere contains plane: never inside; overlapping when the plane crosses the sphere. */
extern "C" igVolumeContainment func_001D71A0(igVolume* a, igVolume* b) {
    igSphere* sphere = (igSphere*)a;
    if (sphere->_radius < 0.0f) {
        return IG_VOLUME_OUTSIDE;
    }
    return func_001D9710(b, a) ? IG_VOLUME_OVERLAP : IG_VOLUME_OUTSIDE;
}

/* Sphere contains box: 0 for an empty sphere; 2 when the sum over the axes of the larger squared
   distance from the centre to the box's two faces is within the radius squared, 0 when the sum of
   the smaller ones is beyond it, else 1. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D71F0);

/* Sphere contains sphere: 2 inside, 1 overlapping, 0 outside. */
extern "C" igVolumeContainment func_001D7310(igVolume* a, igVolume* b) {
    igSphere* sphere = (igSphere*)a;
    igSphere* other = (igSphere*)b;
    if (sphere->_radius < 0.0f) {
        return IG_VOLUME_OUTSIDE;
    }
    float dy = sphere->_center.y - other->_center.y;
    float dx = sphere->_center.x - other->_center.x;
    float dz = sphere->_center.z - other->_center.z;
    float distance = dx * dx + dy * dy + dz * dz;
    if (other->_radius <= sphere->_radius &&
        distance <= (sphere->_radius - other->_radius) * (sphere->_radius - other->_radius)) {
        return IG_VOLUME_INSIDE;
    }
    if (distance <= (sphere->_radius + other->_radius) * (sphere->_radius + other->_radius)) {
        return IG_VOLUME_OVERLAP;
    }
    return IG_VOLUME_OUTSIDE;
}

/* Sphere contains ray: 0 for an empty sphere; 2 when both ends of the ray are inside
   (func_001D96C0), 1 when the ray meets the sphere (func_001D9780), else 0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D73B0);

/* Sphere contains point: 2 inside, 0 outside. */
extern "C" int func_001D74A0(igVolume* volume, const igVec3f* point) {
    igSphere* sphere = (igSphere*)volume;
    if (sphere->_radius < 0.0f) {
        return 0;
    }
    float dy = sphere->_center.y - point->y;
    float dx = sphere->_center.x - point->x;
    float dz = sphere->_center.z - point->z;
    if (dx * dx + dy * dy + dz * dz <= sphere->_radius * sphere->_radius) {
        return 2;
    }
    return 0;
}

/* Extends the sphere by a box: an empty sphere becomes the box's bounding sphere, otherwise
   the sphere is extended by the box's eight corners. */
extern "C" void func_001D7510(igSphere* sphere, igAABox* box) {
    if (box->_min.x <= box->_max.x) {
        if (sphere->_radius < 0.0f) {
            sphere->_center.x = 0.5f * box->_min.x + 0.5f * box->_max.x;
            sphere->_center.y = 0.5f * box->_min.y + 0.5f * box->_max.y;
            sphere->_center.z = 0.5f * box->_min.z + 0.5f * box->_max.z;
            float dy = sphere->_center.y - box->_max.y;
            float dx = sphere->_center.x - box->_max.x;
            float dz = sphere->_center.z - box->_max.z;
            sphere->_radius = sqrtf(dx * dx + dy * dy + dz * dz);
        } else {
            igVec3f corners[8];
            func_001D41C0(box, corners);
            func_001D9890(sphere, corners, 8);
        }
    }
}

#ifdef NON_MATCHING
/* Extends the sphere by a sphere: an empty sphere takes the other; concentric spheres keep the
   larger radius; a sphere inside the other becomes it; otherwise the sphere spanning both.
   NonMatching: the target re-reads sphere->_radius in each branch where this CSEs it (one
   register more, f-registers shifted); see docs/hard-functions.md. */
extern "C" void func_001D7600(igVolume* a, igVolume* b) {
    igSphere* sphere = (igSphere*)a;
    igSphere* other = (igSphere*)b;
    float otherRadius = other->_radius;
    if (otherRadius < 0.0f) {
        return;
    }
    if (sphere->_radius < 0.0f) {
        sphere->_center.x = other->_center.x;
        sphere->_center.y = other->_center.y;
        sphere->_center.z = other->_center.z;
        sphere->_radius = other->_radius;
        return;
    }
    float ox = other->_center.x;
    float sx = sphere->_center.x;
    float sy = sphere->_center.y;
    float oy = other->_center.y;
    float sz = sphere->_center.z;
    float oz = other->_center.z;
    float dx = sx - ox;
    float dy = sy - oy;
    float dz = sz - oz;
    float dist2 = dx * dx + dy * dy + dz * dz;
    if (dist2 <= 5e-07f) {
        sphere->_radius = sphere->_radius <= otherRadius ? otherRadius : sphere->_radius;
        return;
    }
    float radius = sphere->_radius;
    if (dist2 < (radius - otherRadius) * (radius - otherRadius)) {
        if (otherRadius <= radius) {
            return;
        }
        sphere->_center.x = ox;
        sphere->_center.y = other->_center.y;
        sphere->_center.z = other->_center.z;
        sphere->_radius = other->_radius;
        return;
    }
    float dist = sqrtf(dist2);
    float inv = 1.0f / dist;
    dx *= inv;
    dy *= inv;
    dz *= inv;
    float x1 = sx + radius * dx;
    float x2 = ox + -otherRadius * dx;
    float y1 = sy + radius * dy;
    float y2 = oy + -otherRadius * dy;
    float z1 = sz + radius * dz;
    float z2 = oz + -otherRadius * dz;
    sphere->_center.x = 0.5f * x1 + 0.5f * x2;
    sphere->_center.y = 0.5f * y1 + 0.5f * y2;
    sphere->_center.z = 0.5f * z1 + 0.5f * z2;
    sphere->_radius = 0.5f * (dist + sphere->_radius + other->_radius);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7600);
#endif

/* Extends the sphere by a ray: its origin and its end point. */
extern "C" void func_001D77B0(igVolume* volume, igRay* ray) {
    igSphere* sphere = (igSphere*)volume;
    func_001D9840(sphere, &ray->_pos);
    float len = ray->_len;
    igVec3f end;
    end.x = ray->_pos.x + len * ray->_dir.x;
    end.y = ray->_pos.y + len * ray->_dir.y;
    end.z = ray->_pos.z + len * ray->_dir.z;
    func_001D9840(sphere, &end);
}

/* Sphere extend-by-point (handbook 2.6): an empty sphere becomes the point with radius 0; a point
   outside moves the centre and grows the radius to just reach it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7830);

/* Sphere transform. */
extern "C" void func_001D7930(igSphere* sphere, const igMatrix44f* matrix) {
    func_001D6E20(sphere, matrix);
}

/* Sphere make empty: a negative radius. */
extern "C" void func_001D7940(igSphere* sphere) {
    sphere->_radius = -1.0f;
}

/* Sphere is empty. */
extern "C" bool func_001D7950(igSphere* sphere) {
    return sphere->_radius < 0.0f;
}

/* Sphere centre. */
extern "C" void func_001D7980(igSphere* sphere, igVec3f* center) {
    center->x = sphere->_center.x;
    center->y = sphere->_center.y;
    center->z = sphere->_center.z;
}

/* Each element is _size / 4 floats, handed to igFloatMetaField's instance. */
void igVec2fMetaField::endianSwap(void* data, int count) {
    unsigned int floats = _size / sizeof(float);
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    D_0046FF28->endianSwap(data, count * floats);
}

/* Reads the value from a string (0x1D55A0 parses the components). */
int igVec2fMetaField::valueFromString(void* value, const char* string, int arg) {
    return func_001D55A0(string, value, 2, 4, true);
}

/* Slot 0xDC: prints the two floats with sprintf and returns the text as a pooled string. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", valueToString__16igVec2fMetaFieldFPvi);

/* Slot 0x5C: the value size, 8 bytes. */
unsigned short igVec2fMetaField::getTypeSize() {
    return 0x8;
}

/* Slot 0x64: the value alignment, 16 bytes. */
int igVec2fMetaField::getTypeAlignment() {
    return 0x10;
}

/* Each element is _size / 4 floats, handed to igFloatMetaField's instance. */
void igVec3fMetaField::endianSwap(void* data, int count) {
    unsigned int floats = _size / sizeof(float);
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    D_0046FF28->endianSwap(data, count * floats);
}

/* Reads the value from a string (0x1D55A0 parses the components). */
int igVec3fMetaField::valueFromString(void* value, const char* string, int arg) {
    return func_001D55A0(string, value, 3, 4, true);
}

/* Slot 0xDC: prints the three floats with sprintf and returns the text as a pooled string. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", valueToString__16igVec3fMetaFieldFPvi);

/* Slot 0x5C: the value size, 12 bytes. */
unsigned short igVec3fMetaField::getTypeSize() {
    return 0xC;
}

/* Sets an igVec3fMetaField's default value. */
extern "C" void func_001D7C70(igMetaField* field, const igVec3f* value) {
    field->setDefaultValue(value);
}

/* Slot 0x64: the value alignment, 16 bytes. */
int igVec3fMetaField::getTypeAlignment() {
    return 0x10;
}

/* Slot 0xC8: passes `count` arrays on to the igVec4f meta-field instance's slot 0xC8 as `count *
   _num` vectors. */
void igVec4fArrayMetaField::endianSwap(void* data, int count) {
    int num = _num;
    if (!D_004725A0) {
        igVec4fMetaField::registerClass();
    }
    D_004725A0->endianSwap(data, count * num);
}

/* Slot 0x5C: the value size, `_num` igVec4fs. */
unsigned short igVec4fArrayMetaField::getTypeSize() {
    return _num * sizeof(igVec4f);
}

/* Each element is _size / 4 floats, handed to igFloatMetaField's instance. */
void igVec4fMetaField::endianSwap(void* data, int count) {
    unsigned int floats = _size / sizeof(float);
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    D_0046FF28->endianSwap(data, count * floats);
}

/* Reads the value from a string (0x1D55A0 parses the components). */
int igVec4fMetaField::valueFromString(void* value, const char* string, int arg) {
    return func_001D55A0(string, value, 4, 4, true);
}

/* Slot 0xDC: prints the four floats with sprintf and returns the text as a pooled string. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", valueToString__16igVec4fMetaFieldFPvi);

/* Slot 0x5C: the value size, 16 bytes. */
unsigned short igVec4fMetaField::getTypeSize() {
    return 0x10;
}

/* Sets an igVec4fMetaField's default value. */
extern "C" void func_001D7E90(igMetaField* field, const igVec4f* value) {
    field->setDefaultValue(value);
}

/* Slot 0x64: the value alignment, 16 bytes. */
int igVec4fMetaField::getTypeAlignment() {
    return 0x10;
}

/* Reads the value from a string (0x1D55A0 parses the components). */
int igVec4ucMetaField::valueFromString(void* value, const char* string, int arg) {
    return func_001D55A0(string, value, 4, 1, false);
}

/* Slot 0xDC: prints the four bytes with sprintf and returns the text as a pooled string. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", valueToString__17igVec4ucMetaFieldFPvi);

/* Slot 0x5C: the value size, 4 bytes. */
unsigned short igVec4ucMetaField::getTypeSize() {
    return 0x4;
}

/* Slot 0x64: the value alignment, 1 byte. */
int igVec4ucMetaField::getTypeAlignment() {
    return 0x1;
}

#ifdef NON_MATCHING
/* FP fusion order: the original fuses x first (row in hard-functions.md) */
/* Blended point transform: each point (stride 16) summed over its influences, by the
   matrix each index byte names, scaled by the weight; weights at or below 1e-4 skipped. */
void func_001D7F90(float* src, unsigned int count, float* weights, unsigned char* indices, unsigned int influences, igMatrix44f* matrices, char* dst, int dstStride) {
    unsigned int i;
    for (i = 0; i < count; i++) {
        float* out = (float*)dst;
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        unsigned int j;
        for (j = 0; j < influences; j++) {
            float w = *weights++;
            unsigned char index = *indices++;
            if (w > 1e-04f) {
                igMatrix44f* m = &matrices[index];
                float x = src[0];
                float y = src[1];
                float z = src[2];
                float rx = (m->m[3][0] + (x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0])) * w;
                float ry = (m->m[3][1] + (x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1])) * w;
                float rz = (m->m[3][2] + (x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2])) * w;
                out[0] += rx;
                out[1] += ry;
                out[2] += rz;
            }
        }
        dst += dstStride;
        src += 4;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7F90);
#endif

/* One-matrix point transform: each point (stride 16) by the matrix its index byte names;
   the weights argument of the blended twin (0x1D7F90) is not read. */
void func_001D80B0(float* src, unsigned int count, float* weights, unsigned char* indices, int indexStride, igMatrix44f* matrices, char* dst, int dstStride) {
    unsigned int i;
    for (i = 0; i < count; i++) {
        igMatrix44f* m = &matrices[*indices];
        float x = src[0];
        float y = src[1];
        float z = src[2];
        indices += indexStride;
        src += 4;
        float rx = m->m[3][0] + (x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0]);
        float ry = m->m[3][1] + (x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1]);
        float rz = m->m[3][2] + (x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2]);
        ((float*)dst)[0] = rx;
        ((float*)dst)[1] = ry;
        ((float*)dst)[2] = rz;
        dst += dstStride;
    }
}

/* Installs the two point-transform routines (0x1D7F90, 0x1D80B0) in their pointers. */
extern "C" void func_001D8170() {
    D_00472738 = func_001D7F90;
    D_00472740 = func_001D80B0;
}

/* Morph of vec3 arrays: each output is the base plus the weighted targets, outputs a byte
   stride apart. */
extern "C" void func_001D81A0(float* base, float** targets, float* weights, unsigned int count,
                              unsigned int targetCount, float* dst, int dstStride) {
    for (unsigned int i = 0; i < count; i++) {
        dst[0] = base[i * 3 + 0];
        dst[1] = base[i * 3 + 1];
        dst[2] = base[i * 3 + 2];
        for (unsigned int j = 0; j < targetCount; j++) {
            float w = weights[j];
            float* target = targets[j] + i * 3;
            float x = w * target[0];
            float y = w * target[1];
            float z = w * target[2];
            dst[0] += x;
            dst[1] += y;
            dst[2] += z;
        }
        dst = (float*)((char*)dst + dstStride);
    }
}

/* The VU0 form of func_001D81A0 (morphs vec3 arrays: base plus the weighted targets), the other
   routine func_001D83D0 installs. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8250);

/* Installs the two blend routines (0x1D81A0, 0x1D8250) in their pointers. */
extern "C" void func_001D83D0() {
    D_00472748 = func_001D81A0;
    D_00472750 = func_001D8250;
}

/* Creates the volume function tables. */
extern "C" void func_001D8400() {
    D_00472770 = igRayIntersectionFunctionList::instantiateFromPool(func_001523F0());
    D_00472778 = igExtendByRayFunctionList::instantiateFromPool(func_001523F0());
    D_00472780 = igContainsRayFunctionList::instantiateFromPool(func_001523F0());
    D_00472788 = igExtendByVecFunctionList::instantiateFromPool(func_001523F0());
    D_00472790 = igContainsVecFunctionList::instantiateFromPool(func_001523F0());
    D_004727A0 = igEmptyFunctionList::instantiateFromPool(func_001523F0());
    D_004727A8 = igIsEmptyFunctionList::instantiateFromPool(func_001523F0());
    D_00472798 = igTransformFunctionList::instantiateFromPool(func_001523F0());
    D_004727B0 = igGetCenterFunctionList::instantiateFromPool(func_001523F0());
    D_00472758 = igIntersectionFunctionList::instantiateFromPool(func_001523F0());
    D_00472760 = igExtendByFunctionList::instantiateFromPool(func_001523F0());
    D_00472768 = igContainsFunctionList::instantiateFromPool(func_001523F0());
}

/* Run for every meta object: for a volume class it fills the class's entries of the twelve
   function tables with the defaults below (nothing hit or contained, empty, no-op). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8510);

/* The tables' default entries (func_001D8510): nothing contained, intersected or extended. */
extern "C" int func_001D8B40(igVolume* a, igVolume* b) {
    return 0;
}

/* Default pair extend-by: does nothing. */
extern "C" void func_001D8B50(igVolume* a, igVolume* b) {
}

/* Default pair test (intersection or contains): false. */
extern "C" bool func_001D8B60(igVolume* a, igVolume* b) {
    return false;
}

/* Default get-centre: leaves the centre unwritten. */
extern "C" void func_001D8B70(igVolume* volume, igVec3f* center) {
}

/* Default is-empty: true, so a volume class without its own counts as empty. */
extern "C" bool func_001D8B80(igVolume* volume) {
    return true;
}

/* Default make-empty: does nothing. */
extern "C" void func_001D8B90(igVolume* volume) {
}

/* Default transform: does nothing. */
extern "C" void func_001D8BA0(igVolume* volume, const igMatrix44f* matrix) {
}

/* Default contains-point: 0 (outside). */
extern "C" int func_001D8BB0(igVolume* volume, const igVec3f* point) {
    return 0;
}

/* Default extend-by-point: does nothing. */
extern "C" void func_001D8BC0(igVolume* volume, const igVec3f* point) {
}

/* Default contains-ray: 0 (outside). */
extern "C" int func_001D8BD0(igVolume* volume, igRay* ray) {
    return 0;
}

/* Default extend-by-ray: does nothing. */
extern "C" void func_001D8BE0(igVolume* volume, igRay* ray) {
}

/* Default ray intersection: false. */
extern "C" bool func_001D8BF0(igVolume* volume, igRay* ray) {
    return false;
}

/* Releases the twelve volume function tables (the shutdown hook igVolume::arkRegisterFields passes to func_0015E080). */
extern "C" void func_001D8C00() {
    if (D_00472758) {
        igObjectRef::release(D_00472758);
    }
    if (D_00472760) {
        igObjectRef::release(D_00472760);
    }
    if (D_00472768) {
        igObjectRef::release(D_00472768);
    }
    if (D_00472770) {
        igObjectRef::release(D_00472770);
    }
    if (D_00472778) {
        igObjectRef::release(D_00472778);
    }
    if (D_00472780) {
        igObjectRef::release(D_00472780);
    }
    if (D_00472788) {
        igObjectRef::release(D_00472788);
    }
    if (D_00472790) {
        igObjectRef::release(D_00472790);
    }
    if (D_00472798) {
        igObjectRef::release(D_00472798);
    }
    if (D_004727A0) {
        igObjectRef::release(D_004727A0);
    }
    if (D_004727A8) {
        igObjectRef::release(D_004727A8);
    }
    if (D_004727B0) {
        igObjectRef::release(D_004727B0);
    }
}

extern "C" int func_0015DEB0(igMetaObject* meta);
extern "C" igMetaObject* func_0015DEE0(igMetaObject* meta, int index);

/* A list holding one new instance of every registered volume class. */
extern "C" igRef<igVolumeList> func_001D8EC0(igMemoryPool* pool) {
    igMetaObject* meta = igVolume::_Meta;
    unsigned int count = func_0015DEB0(meta);
    igRef<igVolumeList> list(igVolumeList::instantiateFromPool(pool), igTakeOver);
    func_00161BB0(list, count);
    for (unsigned int i = 0; i < count; i++) {
        igRef<igVolume> volume = (igVolume*)func_0015D390(func_0015DEE0(meta, i), pool)._ptr;
        list->setObject(i, volume);
    }
    return list;
}



/* The Intersection function of a pair of volume classes. */
extern "C" igIntersectionFunction func_001D91E0(igMetaObject* a, igMetaObject* b) {
    unsigned int i = a->_id;
    unsigned int j = b->_id;
    int index;
    if (i < j) {
        index = j * (j + 2) - i;
    } else {
        index = i * i + j;
    }
    return ((igIntersectionFunction*)D_00472758->_data)[index];
}

/* The ExtendBy function of a pair of volume classes. */
extern "C" igExtendByFunction func_001D9230(igMetaObject* a, igMetaObject* b) {
    unsigned int i = a->_id;
    unsigned int j = b->_id;
    int index;
    if (i < j) {
        index = j * (j + 2) - i;
    } else {
        index = i * i + j;
    }
    return ((igExtendByFunction*)D_00472760->_data)[index];
}

/* The RayIntersection function of a volume class. */
extern "C" igRayIntersectionFunction func_001D9280(igMetaObject* meta) {
    return ((igRayIntersectionFunction*)D_00472770->_data)[meta->_id];
}

/* The ContainsVec function of a volume class. */
extern "C" igContainsVecFunction func_001D92A0(igMetaObject* meta) {
    return ((igContainsVecFunction*)D_00472790->_data)[meta->_id];
}

/* The ExtendByVec function of a volume class. */
extern "C" igExtendByVecFunction func_001D92C0(igMetaObject* meta) {
    return ((igExtendByVecFunction*)D_00472788->_data)[meta->_id];
}

/* The Transform function of a volume class. */
extern "C" igTransformFunction func_001D92E0(igMetaObject* meta) {
    return ((igTransformFunction*)D_00472798->_data)[meta->_id];
}

/* The GetCenter function of a volume class. */
extern "C" igGetCenterFunction func_001D9300(igMetaObject* meta) {
    return ((igGetCenterFunction*)D_004727B0->_data)[meta->_id];
}

/* Sets the Intersection function of a pair of volume classes. */
extern "C" void func_001D9320(igMetaObject* a, igMetaObject* b, igIntersectionFunction function) {
    unsigned int i = a->_id;
    unsigned int j = b->_id;
    int index;
    if (i < j) {
        index = j * (j + 2) - i;
    } else {
        index = i * i + j;
    }
    igIntersectionFunctionList* list = D_00472758;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igIntersectionFunction*)list->_data)[index] = function;
    }
}

/* Sets the ExtendBy function of a pair of volume classes. */
extern "C" void func_001D9390(igMetaObject* a, igMetaObject* b, igExtendByFunction function) {
    unsigned int i = a->_id;
    unsigned int j = b->_id;
    int index;
    if (i < j) {
        index = j * (j + 2) - i;
    } else {
        index = i * i + j;
    }
    igExtendByFunctionList* list = D_00472760;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igExtendByFunction*)list->_data)[index] = function;
    }
}

/* Sets the Contains function of a pair of volume classes. */
extern "C" void func_001D9400(igMetaObject* a, igMetaObject* b, igContainsFunction function) {
    unsigned int i = a->_id;
    unsigned int j = b->_id;
    int index;
    if (i < j) {
        index = j * (j + 2) - i;
    } else {
        index = i * i + j;
    }
    igContainsFunctionList* list = D_00472768;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igContainsFunction*)list->_data)[index] = function;
    }
}

/* Sets the RayIntersection function of a volume class. */
extern "C" void func_001D9470(igMetaObject* meta, igRayIntersectionFunction function) {
    igRayIntersectionFunctionList* list = D_00472770;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igRayIntersectionFunction*)list->_data)[index] = function;
    }
}

/* Sets the ExtendByRay function of a volume class. */
extern "C" void func_001D94B0(igMetaObject* meta, igExtendByRayFunction function) {
    igExtendByRayFunctionList* list = D_00472778;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igExtendByRayFunction*)list->_data)[index] = function;
    }
}

/* Sets the ContainsRay function of a volume class. */
extern "C" void func_001D94F0(igMetaObject* meta, igContainsRayFunction function) {
    igContainsRayFunctionList* list = D_00472780;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igContainsRayFunction*)list->_data)[index] = function;
    }
}

/* Sets the ExtendByVec function of a volume class. */
extern "C" void func_001D9530(igMetaObject* meta, igExtendByVecFunction function) {
    igExtendByVecFunctionList* list = D_00472788;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igExtendByVecFunction*)list->_data)[index] = function;
    }
}

/* Sets the ContainsVec function of a volume class. */
extern "C" void func_001D9570(igMetaObject* meta, igContainsVecFunction function) {
    igContainsVecFunctionList* list = D_00472790;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igContainsVecFunction*)list->_data)[index] = function;
    }
}

/* Sets the Transform function of a volume class. */
extern "C" void func_001D95B0(igMetaObject* meta, igTransformFunction function) {
    igTransformFunctionList* list = D_00472798;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igTransformFunction*)list->_data)[index] = function;
    }
}

/* Sets the Empty function of a volume class. */
extern "C" void func_001D95F0(igMetaObject* meta, igEmptyFunction function) {
    igEmptyFunctionList* list = D_004727A0;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igEmptyFunction*)list->_data)[index] = function;
    }
}

/* Sets the IsEmpty function of a volume class. */
extern "C" void func_001D9630(igMetaObject* meta, igIsEmptyFunction function) {
    igIsEmptyFunctionList* list = D_004727A8;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igIsEmptyFunction*)list->_data)[index] = function;
    }
}

/* Sets the GetCenter function of a volume class. */
extern "C" void func_001D9670(igMetaObject* meta, igGetCenterFunction function) {
    igGetCenterFunctionList* list = D_004727B0;
    int index = meta->_id;
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((igGetCenterFunction*)list->_data)[index] = function;
    }
}

/* Slot 0x50: returns igVolume's meta object. */
igMetaObject* igVolume::getMeta() {
    return _Meta;
}

/* ContainsVec through the volume class's table entry. */
extern "C" int func_001D96C0(igVolume* volume, const igVec3f* point) {
    return func_001D92A0(volume->getMeta())(volume, point);
}

/* Intersection through the volume class's table entry. */
extern "C" int func_001D9710(igVolume* a, igVolume* b) {
    return func_001D91E0(a->getMeta(), b->getMeta())(a, b);
}

/* RayIntersection through the volume class's table entry. */
extern "C" bool func_001D9780(igVolume* volume, igRay* ray) {
    return func_001D9280(volume->getMeta())(volume, ray);
}

/* ExtendBy through the volume class's table entry. */
extern "C" void func_001D97D0(igVolume* a, igVolume* b) {
    func_001D9230(a->getMeta(), b->getMeta())(a, b);
}

/* ExtendByVec through the volume class's table entry. */
extern "C" void func_001D9840(igVolume* volume, const igVec3f* point) {
    func_001D92C0(volume->getMeta())(volume, point);
}

/* Extends the volume by count points. */
extern "C" void func_001D9890(igVolume* volume, const igVec3f* points, int count) {
    igExtendByVecFunction extend = func_001D92C0(volume->getMeta());
    for (int i = 0; i < count; i++) {
        extend(volume, &points[i]);
    }
}

/* Transform through the volume class's table entry. */
extern "C" void func_001D9920(igVolume* volume, const igMatrix44f* matrix) {
    func_001D92E0(volume->getMeta())(volume, matrix);
}

/* GetCenter through the volume class's table entry. */
extern "C" void func_001D9970(igVolume* volume, igVec3f* center) {
    func_001D9300(volume->getMeta())(volume, center);
}

/* Identity of a 4x4 double matrix (no class in the metadata). */
extern "C" void func_001D99C0(double* m) {
    m[0] = 1.0;
    m[1] = 0.0;
    m[2] = 0.0;
    m[3] = 0.0;
    m[4] = 0.0;
    m[5] = 1.0;
    m[6] = 0.0;
    m[7] = 0.0;
    m[8] = 0.0;
    m[9] = 0.0;
    m[10] = 1.0;
    m[11] = 0.0;
    m[12] = 0.0;
    m[13] = 0.0;
    m[14] = 0.0;
    m[15] = 1.0;
}

/* Called last by the module init; empty. */
extern "C" void func_001D9A10() {
}

/* igMatrix44f identity (its default constructor). */
extern "C" void ig_matrix44f_make_identity(igMatrix44f* matrix) {
    matrix->m[0][0] = 1.0f;
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = 0.0f;
    matrix->m[0][3] = 0.0f;
    matrix->m[1][0] = 0.0f;
    matrix->m[1][1] = 1.0f;
    matrix->m[1][2] = 0.0f;
    matrix->m[1][3] = 0.0f;
    matrix->m[2][0] = 0.0f;
    matrix->m[2][1] = 0.0f;
    matrix->m[2][2] = 1.0f;
    matrix->m[2][3] = 0.0f;
    matrix->m[3][0] = 0.0f;
    matrix->m[3][1] = 0.0f;
    matrix->m[3][2] = 0.0f;
    matrix->m[3][3] = 1.0f;
}

/* Transposes the matrix in place, through a raw stack copy. */
extern "C" void ig_matrix44f_transpose(igMatrix44f* matrix) {
    float t[4][4];
    t[0][0] = matrix->m[0][0];
    t[0][1] = matrix->m[1][0];
    t[0][2] = matrix->m[2][0];
    t[0][3] = matrix->m[3][0];
    t[1][0] = matrix->m[0][1];
    t[1][1] = matrix->m[1][1];
    t[1][2] = matrix->m[2][1];
    t[1][3] = matrix->m[3][1];
    t[2][0] = matrix->m[0][2];
    t[2][1] = matrix->m[1][2];
    t[2][2] = matrix->m[2][2];
    t[2][3] = matrix->m[3][2];
    t[3][0] = matrix->m[0][3];
    t[3][1] = matrix->m[1][3];
    t[3][2] = matrix->m[2][3];
    t[3][3] = matrix->m[3][3];
    ig_matrix44f_copy(matrix, (igMatrix44f*)t);
}

/* Hand-written VU0 4x4 matrix product: dst = a * b, rows of a times b (macro mode). */
extern "C" asm void ig_matrix44f_multiply_aligned(void* dst, const void* a, const void* b)
{
    .set noreorder
    lqc2 vf1, 0x0(a1)
    lqc2 vf2, 0x10(a1)
    lqc2 vf3, 0x20(a1)
    lqc2 vf4, 0x30(a1)
    lqc2 vf5, 0x0(a2)
    lqc2 vf6, 0x10(a2)
    lqc2 vf7, 0x20(a2)
    lqc2 vf8, 0x30(a2)
    vmulax.xyzw ACC, vf5, vf1x
    vmadday.xyzw ACC, vf6, vf1y
    vmaddaz.xyzw ACC, vf7, vf1z
    vmaddw.xyzw vf9, vf8, vf1w
    vmulax.xyzw ACC, vf5, vf2x
    vmadday.xyzw ACC, vf6, vf2y
    vmaddaz.xyzw ACC, vf7, vf2z
    vmaddw.xyzw vf10, vf8, vf2w
    vmulax.xyzw ACC, vf5, vf3x
    vmadday.xyzw ACC, vf6, vf3y
    vmaddaz.xyzw ACC, vf7, vf3z
    vmaddw.xyzw vf11, vf8, vf3w
    vmulax.xyzw ACC, vf5, vf4x
    vmadday.xyzw ACC, vf6, vf4y
    vmaddaz.xyzw ACC, vf7, vf4z
    vmaddw.xyzw vf12, vf8, vf4w
    sqc2 vf9, 0x0(a0)
    sqc2 vf10, 0x10(a0)
    sqc2 vf11, 0x20(a0)
    jr ra
    sqc2 vf12, 0x30(a0)
}

/* Hand-written VU0 4x4 matrix product with any alignment: out = a * b as ig_matrix44f_multiply_aligned when
   all three pointers are 16-byte aligned, else the operands are read through mtsab/qfsrv and
   an unaligned result is stored word by word (MMI code no compiler emits). */
extern "C" asm void ig_matrix44f_multiply(igMatrix44f* out, const igMatrix44f* a, const igMatrix44f* b)
{
    .set noreorder
    or v1, a1, a2
    or v1, a0, v1
    andi v1, v1, 0xF
    bnez v1, unaligned
    daddu v1, a2, zero
    lqc2 vf1, 0x0(a1)
    lqc2 vf2, 0x10(a1)
    lqc2 vf3, 0x20(a1)
    lqc2 vf4, 0x30(a1)
    lqc2 vf5, 0x0(a2)
    lqc2 vf6, 0x10(a2)
    lqc2 vf7, 0x20(a2)
    lqc2 vf8, 0x30(a2)
    vmulax.xyzw ACC, vf5, vf1x
    vmadday.xyzw ACC, vf6, vf1y
    vmaddaz.xyzw ACC, vf7, vf1z
    vmaddw.xyzw vf9, vf8, vf1w
    vmulax.xyzw ACC, vf5, vf2x
    vmadday.xyzw ACC, vf6, vf2y
    vmaddaz.xyzw ACC, vf7, vf2z
    vmaddw.xyzw vf10, vf8, vf2w
    vmulax.xyzw ACC, vf5, vf3x
    vmadday.xyzw ACC, vf6, vf3y
    vmaddaz.xyzw ACC, vf7, vf3z
    vmaddw.xyzw vf11, vf8, vf3w
    vmulax.xyzw ACC, vf5, vf4x
    vmadday.xyzw ACC, vf6, vf4y
    vmaddaz.xyzw ACC, vf7, vf4z
    vmaddw.xyzw vf12, vf8, vf4w
    sqc2 vf9, 0x0(a0)
    sqc2 vf10, 0x10(a0)
    sqc2 vf11, 0x20(a0)
    b done
    sqc2 vf12, 0x30(a0)
unaligned:
    mtsab a1, 0x0
    lq a2, 0x0(a1)
    lq a3, 0x10(a1)
    qfsrv a2, a3, a2
    qmtc2.ni a2, vf1
    lq a2, 0x20(a1)
    qfsrv a3, a2, a3
    qmtc2.ni a3, vf2
    lq a3, 0x30(a1)
    qfsrv a2, a3, a2
    qmtc2.ni a2, vf3
    lq a2, 0x40(a1)
    qfsrv a3, a2, a3
    qmtc2.ni a3, vf4
    mtsab v1, 0x0
    lq a2, 0x0(v1)
    lq a3, 0x10(v1)
    qfsrv a2, a3, a2
    qmtc2.ni a2, vf5
    lq a2, 0x20(v1)
    qfsrv a3, a2, a3
    qmtc2.ni a3, vf6
    lq a3, 0x30(v1)
    qfsrv a2, a3, a2
    qmtc2.ni a2, vf7
    lq a2, 0x40(v1)
    qfsrv a3, a2, a3
    qmtc2.ni a3, vf8
    vmulax.xyzw ACC, vf5, vf1x
    vmadday.xyzw ACC, vf6, vf1y
    vmaddaz.xyzw ACC, vf7, vf1z
    vmaddw.xyzw vf9, vf8, vf1w
    vmulax.xyzw ACC, vf5, vf2x
    vmadday.xyzw ACC, vf6, vf2y
    vmaddaz.xyzw ACC, vf7, vf2z
    vmaddw.xyzw vf10, vf8, vf2w
    vmulax.xyzw ACC, vf5, vf3x
    vmadday.xyzw ACC, vf6, vf3y
    vmaddaz.xyzw ACC, vf7, vf3z
    vmaddw.xyzw vf11, vf8, vf3w
    vmulax.xyzw ACC, vf5, vf4x
    vmadday.xyzw ACC, vf6, vf4y
    vmaddaz.xyzw ACC, vf7, vf4z
    vmaddw.xyzw vf12, vf8, vf4w
    andi a2, a0, 0xF
    bnez a2, store
    nop
    sqc2 vf9, 0x0(a0)
    sqc2 vf10, 0x10(a0)
    sqc2 vf11, 0x20(a0)
    b done
    sqc2 vf12, 0x30(a0)
store:
    qmfc2.ni a2, vf9
    sw a2, 0x0(a0)
    prot3w a3, a2
    sw a3, 0x4(a0)
    pcpyud a2, a2, a2
    sw a2, 0x8(a0)
    prot3w a2, a2
    sw a2, 0xC(a0)
    qmfc2.ni a2, vf10
    sw a2, 0x10(a0)
    prot3w a3, a2
    sw a3, 0x14(a0)
    pcpyud a2, a2, a2
    sw a2, 0x18(a0)
    prot3w a2, a2
    sw a2, 0x1C(a0)
    qmfc2.ni a2, vf11
    sw a2, 0x20(a0)
    prot3w a3, a2
    sw a3, 0x24(a0)
    pcpyud a2, a2, a2
    sw a2, 0x28(a0)
    prot3w a2, a2
    sw a2, 0x2C(a0)
    qmfc2.ni a2, vf12
    sw a2, 0x30(a0)
    prot3w a3, a2
    sw a3, 0x34(a0)
    pcpyud a2, a2, a2
    sw a2, 0x38(a0)
    prot3w a2, a2
    sw a2, 0x3C(a0)
done:
    jr ra
    nop
}

/* Hand-written VU0 4x4 matrix product in place: m = other * m, with mtsab/qfsrv loads and word stores for operands that are not 16-byte aligned (MMI code no compiler emits). */
extern "C" asm void ig_matrix44f_pre_multiply(igMatrix44f* m, const igMatrix44f* other)
{
    .set noreorder
    or v1, a1, a0
    andi v1, v1, 0xF
    bnez v1, L001D9DF4
    nop
    lqc2 vf1, 0x0(a1)
    lqc2 vf2, 0x10(a1)
    lqc2 vf3, 0x20(a1)
    lqc2 vf4, 0x30(a1)
    lqc2 vf5, 0x0(a0)
    lqc2 vf6, 0x10(a0)
    lqc2 vf7, 0x20(a0)
    lqc2 vf8, 0x30(a0)
    vmulax.xyzw ACC, vf5, vf1x
    vmadday.xyzw ACC, vf6, vf1y
    vmaddaz.xyzw ACC, vf7, vf1z
    vmaddw.xyzw vf9, vf8, vf1w
    vmulax.xyzw ACC, vf5, vf2x
    vmadday.xyzw ACC, vf6, vf2y
    vmaddaz.xyzw ACC, vf7, vf2z
    vmaddw.xyzw vf10, vf8, vf2w
    vmulax.xyzw ACC, vf5, vf3x
    vmadday.xyzw ACC, vf6, vf3y
    vmaddaz.xyzw ACC, vf7, vf3z
    vmaddw.xyzw vf11, vf8, vf3w
    vmulax.xyzw ACC, vf5, vf4x
    vmadday.xyzw ACC, vf6, vf4y
    vmaddaz.xyzw ACC, vf7, vf4z
    vmaddw.xyzw vf12, vf8, vf4w
    sqc2 vf9, 0x0(a0)
    sqc2 vf10, 0x10(a0)
    sqc2 vf11, 0x20(a0)
    b L001D9F7C
    sqc2 vf12, 0x30(a0)
L001D9DF4:
    andi a2, a1, 0xF
    beqz a2, L001D9E38
    mtsab a1, 0x0
    lq a2, 0x0(a1)
    lq a3, 0x10(a1)
    qfsrv a2, a3, a2
    qmtc2.ni a2, vf1
    lq a2, 0x20(a1)
    qfsrv a3, a2, a3
    qmtc2.ni a3, vf2
    lq a3, 0x30(a1)
    qfsrv a2, a3, a2
    qmtc2.ni a2, vf3
    lq a2, 0x40(a1)
    qfsrv a3, a2, a3
    b L001D9E48
    qmtc2.ni a3, vf4
L001D9E38:
    lqc2 vf1, 0x0(a1)
    lqc2 vf2, 0x10(a1)
    lqc2 vf3, 0x20(a1)
    lqc2 vf4, 0x30(a1)
L001D9E48:
    andi a2, a0, 0xF
    beqz a2, L001D9E8C
    mtsab a0, 0x0
    lq a2, 0x0(a0)
    lq a3, 0x10(a0)
    qfsrv a2, a3, a2
    qmtc2.ni a2, vf5
    lq a2, 0x20(a0)
    qfsrv a3, a2, a3
    qmtc2.ni a3, vf6
    lq a3, 0x30(a0)
    qfsrv a2, a3, a2
    qmtc2.ni a2, vf7
    lq a2, 0x40(a0)
    qfsrv a3, a2, a3
    b L001D9E9C
    qmtc2.ni a3, vf8
L001D9E8C:
    lqc2 vf5, 0x0(a0)
    lqc2 vf6, 0x10(a0)
    lqc2 vf7, 0x20(a0)
    lqc2 vf8, 0x30(a0)
L001D9E9C:
    vmulax.xyzw ACC, vf5, vf1x
    vmadday.xyzw ACC, vf6, vf1y
    vmaddaz.xyzw ACC, vf7, vf1z
    vmaddw.xyzw vf9, vf8, vf1w
    vmulax.xyzw ACC, vf5, vf2x
    vmadday.xyzw ACC, vf6, vf2y
    vmaddaz.xyzw ACC, vf7, vf2z
    vmaddw.xyzw vf10, vf8, vf2w
    vmulax.xyzw ACC, vf5, vf3x
    vmadday.xyzw ACC, vf6, vf3y
    vmaddaz.xyzw ACC, vf7, vf3z
    vmaddw.xyzw vf11, vf8, vf3w
    vmulax.xyzw ACC, vf5, vf4x
    vmadday.xyzw ACC, vf6, vf4y
    vmaddaz.xyzw ACC, vf7, vf4z
    vmaddw.xyzw vf12, vf8, vf4w
    andi a2, a0, 0xF
    bnez a2, L001D9EFC
    nop
    sqc2 vf9, 0x0(a0)
    sqc2 vf10, 0x10(a0)
    sqc2 vf11, 0x20(a0)
    b L001D9F7C
    sqc2 vf12, 0x30(a0)
L001D9EFC:
    qmfc2.ni a2, vf9
    sw a2, 0x0(a0)
    prot3w a3, a2
    sw a3, 0x4(a0)
    pcpyud a2, a2, a2
    sw a2, 0x8(a0)
    prot3w a2, a2
    sw a2, 0xC(a0)
    qmfc2.ni a2, vf10
    sw a2, 0x10(a0)
    prot3w a3, a2
    sw a3, 0x14(a0)
    pcpyud a2, a2, a2
    sw a2, 0x18(a0)
    prot3w a2, a2
    sw a2, 0x1C(a0)
    qmfc2.ni a2, vf11
    sw a2, 0x20(a0)
    prot3w a3, a2
    sw a3, 0x24(a0)
    pcpyud a2, a2, a2
    sw a2, 0x28(a0)
    prot3w a2, a2
    sw a2, 0x2C(a0)
    qmfc2.ni a2, vf12
    sw a2, 0x30(a0)
    prot3w a3, a2
    sw a3, 0x34(a0)
    pcpyud a2, a2, a2
    sw a2, 0x38(a0)
    prot3w a2, a2
    sw a2, 0x3C(a0)
L001D9F7C:
    jr ra
    nop
}

/* Hand-written 4x4 matrix copy: four quadwords when both pointers are 16-byte aligned, else
   sixteen single floats through f0 (the a2-t1 quadword registers and the unfilled delay slot
   are not compiler output). */
extern "C" asm void ig_matrix44f_copy(igMatrix44f* matrix, const igMatrix44f* other)
{
    .set noreorder
    or v1, a0, a1
    andi v1, v1, 0xF
    bnez v1, unaligned
    nop
    lq a2, 0x0(a1)
    lq a3, 0x10(a1)
    lq t0, 0x20(a1)
    lq t1, 0x30(a1)
    sq a2, 0x0(a0)
    sq a3, 0x10(a0)
    sq t0, 0x20(a0)
    b done
    sq t1, 0x30(a0)
unaligned:
    lwc1 f0, 0x0(a1)
    swc1 f0, 0x0(a0)
    lwc1 f0, 0x4(a1)
    swc1 f0, 0x4(a0)
    lwc1 f0, 0x8(a1)
    swc1 f0, 0x8(a0)
    lwc1 f0, 0xC(a1)
    swc1 f0, 0xC(a0)
    lwc1 f0, 0x10(a1)
    swc1 f0, 0x10(a0)
    lwc1 f0, 0x14(a1)
    swc1 f0, 0x14(a0)
    lwc1 f0, 0x18(a1)
    swc1 f0, 0x18(a0)
    lwc1 f0, 0x1C(a1)
    swc1 f0, 0x1C(a0)
    lwc1 f0, 0x20(a1)
    swc1 f0, 0x20(a0)
    lwc1 f0, 0x24(a1)
    swc1 f0, 0x24(a0)
    lwc1 f0, 0x28(a1)
    swc1 f0, 0x28(a0)
    lwc1 f0, 0x2C(a1)
    swc1 f0, 0x2C(a0)
    lwc1 f0, 0x30(a1)
    swc1 f0, 0x30(a0)
    lwc1 f0, 0x34(a1)
    swc1 f0, 0x34(a0)
    lwc1 f0, 0x38(a1)
    swc1 f0, 0x38(a0)
    lwc1 f0, 0x3C(a1)
    swc1 f0, 0x3C(a0)
done:
    jr ra
    nop
}

/* Translation matrix. */
extern "C" void ig_matrix44f_make_translation(igMatrix44f* matrix, const igVec3f* translation) {
    matrix->m[0][0] = 1.0f;
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = 0.0f;
    matrix->m[0][3] = 0.0f;
    matrix->m[1][0] = 0.0f;
    matrix->m[1][1] = 1.0f;
    matrix->m[1][2] = 0.0f;
    matrix->m[1][3] = 0.0f;
    matrix->m[2][0] = 0.0f;
    matrix->m[2][1] = 0.0f;
    matrix->m[2][2] = 1.0f;
    matrix->m[2][3] = 0.0f;
    matrix->m[3][0] = translation->x;
    matrix->m[3][1] = translation->y;
    matrix->m[3][2] = translation->z;
    matrix->m[3][3] = 1.0f;
}

/* Sets the translation row. */
extern "C" void ig_matrix44f_set_translation(igMatrix44f* matrix, const igVec3f* translation) {
    matrix->m[3][0] = translation->x;
    matrix->m[3][1] = translation->y;
    matrix->m[3][2] = translation->z;
}

/* Gets the translation row. */
extern "C" void ig_matrix44f_get_translation(const igMatrix44f* matrix, igVec3f* translation) {
    translation->x = matrix->m[3][0];
    translation->y = matrix->m[3][1];
    translation->z = matrix->m[3][2];
}

#ifdef NON_MATCHING
/* Adds the vector scaled by each row's w to the row's xyz. */
extern "C" void func_001DA0F0(igMatrix44f* matrix, const igVec3f* v) {
    matrix->m[0][0] += v->x * matrix->m[0][3];
    matrix->m[0][1] += v->y * matrix->m[0][3];
    matrix->m[0][2] += v->z * matrix->m[0][3];
    matrix->m[1][0] += v->x * matrix->m[1][3];
    matrix->m[1][1] += v->y * matrix->m[1][3];
    matrix->m[1][2] += v->z * matrix->m[1][3];
    matrix->m[2][0] += v->x * matrix->m[2][3];
    matrix->m[2][1] += v->y * matrix->m[2][3];
    matrix->m[2][2] += v->z * matrix->m[2][3];
    matrix->m[3][0] += v->x * matrix->m[3][3];
    matrix->m[3][1] += v->y * matrix->m[3][3];
    matrix->m[3][2] += v->z * matrix->m[3][3];
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA0F0);
#endif

/* Scale matrix. */
extern "C" void ig_matrix44f_make_scale(igMatrix44f* matrix, const igVec3f* scale) {
    ig_matrix44f_make_identity(matrix);
    matrix->m[0][0] = scale->x;
    matrix->m[1][1] = scale->y;
    matrix->m[2][2] = scale->z;
}

/* Sets the diagonal scale. */
extern "C" void ig_matrix44f_set_scale(igMatrix44f* matrix, const igVec3f* scale) {
    matrix->m[0][0] = scale->x;
    matrix->m[1][1] = scale->y;
    matrix->m[2][2] = scale->z;
}

/* Scales the first three rows. */
extern "C" void ig_matrix44f_pre_scale(igMatrix44f* matrix, const igVec3f* scale) {
    matrix->m[0][0] *= scale->x;
    matrix->m[0][1] *= scale->x;
    matrix->m[0][2] *= scale->x;
    matrix->m[0][3] *= scale->x;
    matrix->m[1][0] *= scale->y;
    matrix->m[1][1] *= scale->y;
    matrix->m[1][2] *= scale->y;
    matrix->m[1][3] *= scale->y;
    matrix->m[2][0] *= scale->z;
    matrix->m[2][1] *= scale->z;
    matrix->m[2][2] *= scale->z;
    matrix->m[2][3] *= scale->z;
}

/* Scales the first three columns. */
extern "C" void func_001DA360(igMatrix44f* matrix, const igVec3f* scale) {
    matrix->m[0][0] *= scale->x;
    matrix->m[0][1] *= scale->y;
    matrix->m[0][2] *= scale->z;
    matrix->m[1][0] *= scale->x;
    matrix->m[1][1] *= scale->y;
    matrix->m[1][2] *= scale->z;
    matrix->m[2][0] *= scale->x;
    matrix->m[2][1] *= scale->y;
    matrix->m[2][2] *= scale->z;
    matrix->m[3][0] *= scale->x;
    matrix->m[3][1] *= scale->y;
    matrix->m[3][2] *= scale->z;
}

/* Rotation by an angle about an axis: the 3x3 part from 0x1DA530, then the constant last row and column. */
extern "C" void ig_matrix44f_make_rotation(igMatrix44f* matrix, const igVec3f* axis, float angle) {
    ig_matrix44f_set_rotation(matrix, axis, angle);
    matrix->m[3][0] = D_00437430[0];
    matrix->m[3][1] = D_00437430[1];
    matrix->m[3][2] = D_00437430[2];
    matrix->m[3][3] = D_00437430[3];
    matrix->m[0][3] = D_004372C8[0];
    matrix->m[1][3] = D_004372C8[1];
    matrix->m[2][3] = D_004372C8[2];
}

/* Rotation from three angles: the 3x3 part from 0x1DA6A0, then the constant last row and column. */
extern "C" void ig_matrix44f_make_rotation_angles(igMatrix44f* matrix, float x, float y, float z) {
    ig_matrix44f_set_rotation_angles(matrix, x, y, z);
    matrix->m[3][0] = D_00437430[0];
    matrix->m[3][1] = D_00437430[1];
    matrix->m[3][2] = D_00437430[2];
    matrix->m[3][3] = D_00437430[3];
    matrix->m[0][3] = D_004372C8[0];
    matrix->m[1][3] = D_004372C8[1];
    matrix->m[2][3] = D_004372C8[2];
}

#ifdef NON_MATCHING
/* 3x3 rotation by an angle about a unit axis (the identity for a tiny angle). */
extern "C" void ig_matrix44f_set_rotation(igMatrix44f* matrix, const igVec3f* axis, float angle) {
    if (igFabs(angle) < 5e-07f) {
        matrix->m[0][0] = matrix->m[1][1] = matrix->m[2][2] = 1.0f;
        matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = matrix->m[1][2] = matrix->m[2][0] =
            matrix->m[2][1] = 0.0f;
        return;
    }
    float s = sinf(angle);
    float c = cosf(angle);
    float t = 1.0f - c;
    float tx = t * axis->x;
    float sx = s * axis->x;
    float sy = s * axis->y;
    float sz = s * axis->z;
    matrix->m[0][0] = c + tx * axis->x;
    matrix->m[0][1] = tx * axis->y + sz;
    matrix->m[0][2] = tx * axis->z - sy;
    float ty = t * axis->y;
    matrix->m[1][0] = ty * axis->x - sz;
    matrix->m[1][1] = c + ty * axis->y;
    matrix->m[1][2] = ty * axis->z + sx;
    float tz = t * axis->z;
    matrix->m[2][0] = tz * axis->x + sy;
    matrix->m[2][1] = tz * axis->y - sx;
    matrix->m[2][2] = c + tz * axis->z;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", ig_matrix44f_set_rotation);
#endif

/* 3x3 rotation from three angles (an angle of zero skips its sinf and cosf). */
extern "C" void ig_matrix44f_set_rotation_angles(igMatrix44f* matrix, float x, float y, float z) {
    float sx, sy, sz, cx, cy, cz, sxsy, cxsz, cxcz;
    if (x != 0.0f) {
        sx = sinf(x);
        cx = cosf(x);
    } else {
        sx = 0.0f;
        cx = 1.0f;
    }
    if (y != 0.0f) {
        sy = sinf(y);
        cy = cosf(y);
        sxsy = sx * sy;
    } else {
        sy = 0.0f;
        cy = 1.0f;
        sxsy = 0.0f;
    }
    if (z != 0.0f) {
        sz = sinf(z);
        cz = cosf(z);
        cxsz = cx * sz;
    } else {
        sz = 0.0f;
        cz = 1.0f;
        cxsz = 0.0f;
    }
    matrix->m[0][0] = cy * cz;
    matrix->m[0][1] = cy * sz;
    matrix->m[0][2] = -sy;
    matrix->m[1][0] = sxsy * cz - cxsz;
    matrix->m[1][1] = sxsy * sz + cx * cz;
    matrix->m[1][2] = sx * cy;
    cxcz = cx * cz;
    matrix->m[2][0] = cxcz * sy + sx * sz;
    matrix->m[2][1] = cxsz * sy - sx * cz;
    matrix->m[2][2] = cx * cy;
}

/* Multiplies by a rotation about an axis (0x1D9D70 order). */
extern "C" void ig_matrix44f_pre_rotate(igMatrix44f* matrix, const igVec3f* axis, float angle) {
    float rotation[4][4];
    ig_matrix44f_make_rotation((igMatrix44f*)rotation, axis, angle);
    ig_matrix44f_pre_multiply(matrix, (igMatrix44f*)rotation);
}

/* Multiplies by a rotation about an axis (0x1D9B90 order). */
extern "C" void ig_matrix44f_post_rotate(igMatrix44f* matrix, const igVec3f* axis, float angle) {
    float rotation[4][4];
    ig_matrix44f_make_rotation((igMatrix44f*)rotation, axis, angle);
    ig_matrix44f_multiply(matrix, matrix, (igMatrix44f*)rotation);
}

/* Rotation from a quaternion: the 3x3 part from 0x1DA910, then the constant last row and column. */
extern "C" void ig_matrix44f_make_rotation_quaternion(igMatrix44f* matrix, const igQuaternionf* quat) {
    ig_matrix44f_set_rotation_quaternion(matrix, quat);
    matrix->m[3][0] = D_00437430[0];
    matrix->m[3][1] = D_00437430[1];
    matrix->m[3][2] = D_00437430[2];
    matrix->m[3][3] = D_00437430[3];
    matrix->m[0][3] = D_004372C8[0];
    matrix->m[1][3] = D_004372C8[1];
    matrix->m[2][3] = D_004372C8[2];
}

/* Rotation part of a matrix from a quaternion, normalised first. */
extern "C" void ig_matrix44f_set_rotation_quaternion(igMatrix44f* m, const igQuaternionf* q) {
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float inv = 1.0f / sqrtf(x * x + y * y + z * z + w * w);
    x *= inv;
    y *= inv;
    z *= inv;
    w *= inv;
    m->m[0][0] = 1.0f - 2.0f * (y * y + z * z);
    m->m[0][1] = 2.0f * (x * y - z * w);
    m->m[0][2] = 2.0f * (z * x + y * w);
    m->m[1][0] = 2.0f * (x * y + z * w);
    m->m[1][1] = 1.0f - 2.0f * (z * z + x * x);
    m->m[1][2] = 2.0f * (y * z - x * w);
    m->m[2][0] = 2.0f * (z * x - y * w);
    m->m[2][1] = 2.0f * (y * z + x * w);
    m->m[2][2] = 1.0f - 2.0f * (y * y + x * x);
}

/* Orthographic projection matrix. */
extern "C" void ig_matrix44f_make_orthographic(igMatrix44f* matrix, float left, float right, float bottom, float top,
                              float nearZ, float farZ) {
    float x = 1.0f / (right - left);
    matrix->m[0][0] = 2.0f * x;
    matrix->m[1][0] = 0.0f;
    matrix->m[2][0] = 0.0f;
    matrix->m[3][0] = x * -(right + left);
    float y = 1.0f / (top - bottom);
    matrix->m[0][1] = 0.0f;
    matrix->m[1][1] = 2.0f * y;
    matrix->m[2][1] = 0.0f;
    matrix->m[3][1] = y * -(top + bottom);
    float z = 1.0f / (farZ - nearZ);
    matrix->m[0][2] = 0.0f;
    matrix->m[1][2] = 0.0f;
    matrix->m[2][2] = -2.0f * z;
    matrix->m[3][2] = z * -(farZ + nearZ);
    matrix->m[0][3] = 0.0f;
    matrix->m[1][3] = 0.0f;
    matrix->m[2][3] = 0.0f;
    matrix->m[3][3] = 1.0f;
}

/* Perspective projection matrix from a frustum. */
extern "C" void ig_matrix44f_make_frustum(igMatrix44f* matrix, float left, float right, float bottom, float top,
                              float nearZ, float farZ) {
    float x = 1.0f / (right - left);
    float twoNear = 2.0f * nearZ;
    matrix->m[0][0] = twoNear * x;
    matrix->m[1][0] = 0.0f;
    matrix->m[2][0] = x * (right + left);
    matrix->m[3][0] = 0.0f;
    float y = 1.0f / (top - bottom);
    matrix->m[0][1] = 0.0f;
    matrix->m[1][1] = twoNear * y;
    matrix->m[2][1] = y * (top + bottom);
    matrix->m[3][1] = 0.0f;
    float z = 1.0f / (farZ - nearZ);
    matrix->m[0][2] = 0.0f;
    matrix->m[1][2] = 0.0f;
    matrix->m[2][2] = z * -(farZ + nearZ);
    matrix->m[3][2] = z * (-2.0f * farZ * nearZ);
    matrix->m[0][3] = 0.0f;
    matrix->m[1][3] = 0.0f;
    matrix->m[2][3] = -1.0f;
    matrix->m[3][3] = 0.0f;
}

/* Perspective projection from fields of view (a negative x one is derived from y and the aspect). */
extern "C" void ig_matrix44f_make_perspective(igMatrix44f* matrix, float fovX, float fovY, float aspect, float nearZ,
                              float farZ) {
    if (fovX < 0.0f) {
        fovX = 2.0f * atanf(aspect * (nearZ * tanf(0.5f * fovY)) / nearZ);
    } else {
        fovY = 2.0f * atanf(nearZ * tanf(0.5f * fovX) / aspect / nearZ);
    }
    float left = nearZ * -tanf(0.5f * fovX);
    float bottom = nearZ * -tanf(0.5f * fovY);
    ig_matrix44f_make_frustum(matrix, left, -left, bottom, -bottom, nearZ, farZ);
}

#ifdef NON_MATCHING
extern "C" void ig_vec3f_cross(igVec3f* out, const igVec3f* a, const igVec3f* b);

/* 4 extra instructions: the side vector s caches &s.y/&s.z in s0/s1 and keeps y across the
   normalization (row in hard-functions.md) */
/* Look-at view matrix: forward is eye minus center, side is up cross forward, both normalized
   when longer than the smallest normal float; the last row moves eye to the origin. */
extern "C" void ig_matrix44f_make_look_at(igMatrix44f* m, const igVec3f* eye, const igVec3f* center,
                              const igVec3f* up) {
    igVec3f f;
    igVec3f u;
    igVec3f s;
    igVec3f v;
    f.x = eye->x - center->x;
    f.y = eye->y - center->y;
    f.z = eye->z - center->z;
    float len = f.x * f.x + f.y * f.y + f.z * f.z;
    if (1.17549435e-38f < len) {
        float inv = 1.0f / sqrtf(len);
        f.x = f.x * inv;
        f.y = f.y * inv;
        f.z = f.z * inv;
    }
    u.x = up->x;
    u.y = up->y;
    u.z = up->z;
    len = u.x * u.x + u.y * u.y + u.z * u.z;
    if (1.17549435e-38f < len) {
        float inv = 1.0f / sqrtf(len);
        u.x = u.x * inv;
        u.y = u.y * inv;
        u.z = u.z * inv;
    }
    ig_vec3f_cross(&s, &u, &f);
    len = s.x * s.x + s.y * s.y + s.z * s.z;
    if (1.17549435e-38f < len) {
        float inv = 1.0f / sqrtf(len);
        s.set(s.x * inv, s.y * inv, s.z * inv);
    }
    ig_vec3f_cross(&v, &f, &s);
    m->m[0][0] = s.x;
    m->m[0][1] = v.x;
    m->m[0][2] = f.x;
    m->m[0][3] = 0.0f;
    m->m[1][0] = s.y;
    m->m[1][1] = v.y;
    m->m[1][2] = f.y;
    m->m[1][3] = 0.0f;
    m->m[2][0] = s.z;
    m->m[2][1] = v.z;
    m->m[2][2] = f.z;
    m->m[2][3] = 0.0f;
    m->m[3][0] = -(m->m[0][0] * eye->x + m->m[1][0] * eye->y + m->m[2][0] * eye->z);
    m->m[3][1] = -(m->m[0][1] * eye->x + m->m[1][1] * eye->y + m->m[2][1] * eye->z);
    m->m[3][2] = -(m->m[0][2] * eye->x + m->m[1][2] * eye->y + m->m[2][2] * eye->z);
    m->m[3][3] = 1.0f - (m->m[0][3] * eye->x + m->m[1][3] * eye->y + m->m[2][3] * eye->z);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", ig_matrix44f_make_look_at);
#endif

/* Look-at view matrix from an eye and a view direction (the camera's form of ig_matrix44f_make_look_at, which
   takes a centre): forward is the negated direction, side is up cross forward, both normalised
   when longer than the smallest normal float. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", ig_matrix44f_make_look_at_direction);

/* Matrix inverse: the adjoint scaled by one over the determinant; failure for a determinant
   below the smallest normal float. */
extern "C" igResult ig_matrix44f_invert(igMatrix44f* dst, const igMatrix44f* src) {
    float adj[4][4];
    ig_matrix44f_get_adjoint(dst, src, adj);
    float det = ig_matrix44f_get_determinant(src);
    if (igFabs(det) < 1.17549435e-38f) {
        return D_0042B278;
    }
    float inv = 1.0f / det;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            dst->m[i][j] = inv * adj[i][j];
        }
    }
    return D_0042B270;
}

/* Adjoint of a 4x4 matrix (the transposed cofactors) into adjoint; self is not read. */
extern "C" void ig_matrix44f_get_adjoint(igMatrix44f* self, const igMatrix44f* src, float adjoint[4][4]) {
    float a1, a2, a3, a4, b1, b2, b3, b4, c1, c2, c3, c4, d1, d2, d3, d4;
    a1 = src->m[0][0];
    b1 = src->m[0][1];
    c1 = src->m[0][2];
    d1 = src->m[0][3];
    a2 = src->m[1][0];
    b2 = src->m[1][1];
    c2 = src->m[1][2];
    d2 = src->m[1][3];
    a3 = src->m[2][0];
    b3 = src->m[2][1];
    c3 = src->m[2][2];
    d3 = src->m[2][3];
    a4 = src->m[3][0];
    b4 = src->m[3][1];
    c4 = src->m[3][2];
    d4 = src->m[3][3];
    adjoint[0][0] = igDet3x3(b2, b3, b4, c2, c3, c4, d2, d3, d4);
    adjoint[1][0] = -igDet3x3(a2, a3, a4, c2, c3, c4, d2, d3, d4);
    adjoint[2][0] = igDet3x3(a2, a3, a4, b2, b3, b4, d2, d3, d4);
    adjoint[3][0] = -igDet3x3(a2, a3, a4, b2, b3, b4, c2, c3, c4);
    adjoint[0][1] = -igDet3x3(b1, b3, b4, c1, c3, c4, d1, d3, d4);
    adjoint[1][1] = igDet3x3(a1, a3, a4, c1, c3, c4, d1, d3, d4);
    adjoint[2][1] = -igDet3x3(a1, a3, a4, b1, b3, b4, d1, d3, d4);
    adjoint[3][1] = igDet3x3(a1, a3, a4, b1, b3, b4, c1, c3, c4);
    adjoint[0][2] = igDet3x3(b1, b2, b4, c1, c2, c4, d1, d2, d4);
    adjoint[1][2] = -igDet3x3(a1, a2, a4, c1, c2, c4, d1, d2, d4);
    adjoint[2][2] = igDet3x3(a1, a2, a4, b1, b2, b4, d1, d2, d4);
    adjoint[3][2] = -igDet3x3(a1, a2, a4, b1, b2, b4, c1, c2, c4);
    adjoint[0][3] = -igDet3x3(b1, b2, b3, c1, c2, c3, d1, d2, d3);
    adjoint[1][3] = igDet3x3(a1, a2, a3, c1, c2, c3, d1, d2, d3);
    adjoint[2][3] = -igDet3x3(a1, a2, a3, b1, b2, b3, d1, d2, d3);
    adjoint[3][3] = igDet3x3(a1, a2, a3, b1, b2, b3, c1, c2, c3);
}

/* The determinant of a 4x4 matrix (Graphics Gems I det4x4: cofactors of row 0). */
extern "C" float ig_matrix44f_get_determinant(const igMatrix44f* m) {
    float a1, a2, a3, a4, b1, b2, b3, b4, c1, c2, c3, c4, d1, d2, d3, d4;
    a1 = m->m[0][0];
    b1 = m->m[0][1];
    c1 = m->m[0][2];
    d1 = m->m[0][3];
    a2 = m->m[1][0];
    b2 = m->m[1][1];
    c2 = m->m[1][2];
    d2 = m->m[1][3];
    a3 = m->m[2][0];
    b3 = m->m[2][1];
    c3 = m->m[2][2];
    d3 = m->m[2][3];
    a4 = m->m[3][0];
    b4 = m->m[3][1];
    c4 = m->m[3][2];
    d4 = m->m[3][3];
    return a1 * igDet3x3(b2, b3, b4, c2, c3, c4, d2, d3, d4)
         - b1 * igDet3x3(a2, a3, a4, c2, c3, c4, d2, d3, d4)
         + c1 * igDet3x3(a2, a3, a4, b2, b3, b4, d2, d3, d4)
         - d1 * igDet3x3(a2, a3, a4, b2, b3, b4, c2, c3, c4);
}

/* VU0: transforms count directions (igVec3f, no translation) from src to dst by the matrix,
   `(matrix, src, dst, count)`; a misaligned matrix is loaded through qfsrv. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", ig_vec3f_transform_vector_array);

/* VU0: transforms count points (igVec3f, w = 1) from src to dst by the matrix and divides by the
   resulting w, `(matrix, src, dst, count)`. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", ig_vec3f_transform_point_array);

/* VU0: transforms count igVec4fs from src to dst by the whole matrix, `(matrix, src, dst,
   count)`, with a faster path when both arrays are 16-byte aligned. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", ig_vec4f_transform_array);

/* Frustum planes (left, right, bottom, top, near, far) of a perspective projection matrix. */
extern "C" void func_001DB9E0(const igMatrix44f* m, float* left, float* right, float* bottom, float* top,
                              float* nearPlane, float* farPlane) {
    float half = m->m[3][2] / 2.0f;
    float a = 1.0f + m->m[2][2];
    float b = 1.0f - m->m[2][2];
    if (b == 0.0f || a == 0.0f || m->m[0][0] == 0.0f) {
        return;
    }
    *nearPlane = -half * (1.0f + a / b);
    *farPlane = half * (1.0f + b / a);
    float width = *nearPlane / m->m[0][0];
    *left = -(width * (1.0f - m->m[2][0]));
    *right = 2.0f * width + *left;
    *bottom = -(width * (1.0f - m->m[2][1]));
    *top = 2.0f * width + *bottom;
}

/* Quaternion from a rotation matrix (the trace method; m[3][3] stands in for the 1). */
extern "C" void ig_quaternionf_set_matrix(igQuaternionf* q, const igMatrix44f* m) {
    float s;
    float trace = m->m[0][0] + m->m[1][1] + m->m[2][2];
    if (trace >= 0.0f) {
        s = sqrtf(trace + 1.0f);
        q->w = 0.5f * s;
        s = 0.5f / s;
        q->x = s * (m->m[2][1] - m->m[1][2]);
        q->y = s * (m->m[0][2] - m->m[2][0]);
        q->z = s * (m->m[1][0] - m->m[0][1]);
    } else {
        int i = 0;
        if (m->m[1][1] > m->m[0][0]) {
            i = 1;
        }
        if (m->m[2][2] > m->m[i][i]) {
            i = 2;
        }
        switch (i) {
        case 0:
            s = sqrtf(m->m[0][0] - (m->m[1][1] + m->m[2][2]) + m->m[3][3]);
            q->x = 0.5f * s;
            s = 0.5f / s;
            q->y = s * (m->m[0][1] + m->m[1][0]);
            q->z = s * (m->m[2][0] + m->m[0][2]);
            q->w = s * (m->m[2][1] - m->m[1][2]);
            break;
        case 1:
            s = sqrtf(m->m[1][1] - (m->m[2][2] + m->m[0][0]) + m->m[3][3]);
            q->y = 0.5f * s;
            s = 0.5f / s;
            q->z = s * (m->m[1][2] + m->m[2][1]);
            q->x = s * (m->m[0][1] + m->m[1][0]);
            q->w = s * (m->m[0][2] - m->m[2][0]);
            break;
        case 2:
            s = sqrtf(m->m[2][2] - (m->m[0][0] + m->m[1][1]) + m->m[3][3]);
            q->z = 0.5f * s;
            s = 0.5f / s;
            q->x = s * (m->m[2][0] + m->m[0][2]);
            q->y = s * (m->m[1][2] + m->m[2][1]);
            q->w = s * (m->m[1][0] - m->m[0][1]);
            break;
        }
    }
}

/* Quaternion from rotation angles about x, y and z. */
extern "C" void ig_quaternionf_set_rotation_angles(igQuaternionf* q, float x, float y, float z) {
    float hx = 0.5f * -x;
    float cx = cosf(hx);
    float hy = 0.5f * -y;
    float cy = cosf(hy);
    float hz = 0.5f * -z;
    float cz = cosf(hz);
    float sx = sinf(hx);
    float sy = sinf(hy);
    float sz = sinf(hz);
    float cxcz = cx * cz;
    float sxsz = sx * sz;
    float szcx = sz * cx;
    float czsx = cz * sx;
    q->x = sx * cy * cz + cx * sy * sz;
    q->y = sy * cxcz - cy * sxsz;
    q->z = cy * szcx + sy * czsx;
    q->w = cy * cxcz - sy * sxsz;
}

#ifdef NON_MATCHING
/* FP registers and multiply order differ (row in hard-functions.md) */
/* Rotation matrix of a unit quaternion (row-major, no translation). */
extern "C" void ig_quaternionf_get_matrix(const igQuaternionf* q, igMatrix44f* m) {
    float x2 = 2.0f * q->x;
    float y2 = 2.0f * q->y;
    float z2 = 2.0f * q->z;
    float wx = x2 * q->w;
    float xx = x2 * q->x;
    float wy = y2 * q->w;
    float wz = z2 * q->w;
    float xy = y2 * q->x;
    float xz = z2 * q->x;
    float zz = z2 * q->z;
    float yy = y2 * q->y;
    float yz = z2 * q->y;
    m->m[0][0] = 1.0f - (yy + zz);
    m->m[0][1] = xy - wz;
    m->m[0][2] = xz + wy;
    m->m[1][0] = xy + wz;
    m->m[1][1] = 1.0f - (xx + zz);
    m->m[1][2] = yz - wx;
    m->m[2][0] = xz - wy;
    m->m[2][1] = yz + wx;
    m->m[2][2] = 1.0f - (xx + yy);
    m->m[0][3] = 0.0f;
    m->m[1][3] = 0.0f;
    m->m[2][3] = 0.0f;
    m->m[3][0] = 0.0f;
    m->m[3][1] = 0.0f;
    m->m[3][2] = 0.0f;
    m->m[3][3] = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", ig_quaternionf_get_matrix);
#endif

/* Writes the 3x3 rotation part of a matrix from a unit quaternion, `(q, m)`; the last row and
   column are left as they are (ig_quaternionf_get_matrix is the whole-matrix form). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DBED0);

/* Euler angles of a quaternion through its rotation matrix. */
extern "C" void func_001DBF80(const igQuaternionf* quat, float* x, float* y, float* z) {
    igMatrix44f m;
    ig_matrix44f_make_rotation_quaternion(&m, quat);
    float s = -m.m[0][2];
    s = (s > -1.0f ? s : -1.0f) < 1.0f ? (s > -1.0f ? s : -1.0f) : 1.0f;
    *y = asinf(s);
    if (cosf(*y) != 0.0f) {
        *x = atan2f(m.m[1][2], m.m[2][2]);
        *z = atan2f(m.m[0][1], m.m[0][0]);
    } else {
        *y = atan2f(m.m[1][0], m.m[1][1]);
        *z = 0.0f;
    }
}

/* Approximate quaternion slerp `(out, a, b, t)`, rotation method 3 (func_001DC2B0 is the
   normalised lerp): b is negated when c = dot(a, b) is below 0; when 1 - c is within
   D_0046E6E0 it is a plain lerp, otherwise on VU0 the weights of a and b are cubic polynomials
   in t and c, with the coefficients in the 4x4 tables at 0x3F3B40 and 0x3F3B80. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC0A0);

/* Normalised linear interpolation of two quaternions along the shorter arc. */
extern "C" void func_001DC2B0(igQuaternionf* out, const igQuaternionf* a, const igQuaternionf* b, float t) {
    float bx, by, bz, bw;
    if (a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w < 0.0f) {
        bx = -1.0f * b->x;
        by = -1.0f * b->y;
        bz = -1.0f * b->z;
        bw = -1.0f * b->w;
    } else {
        bx = b->x;
        by = b->y;
        bz = b->z;
        bw = b->w;
    }
    float s = 1.0f - t;
    out->x = s * a->x + t * bx;
    out->y = s * a->y + t * by;
    out->z = s * a->z + t * bz;
    out->w = s * a->w + t * bw;
    float inv = 1.0f / out->length();
    out->x *= inv;
    out->y *= inv;
    out->z *= inv;
    out->w *= inv;
}

/* Quaternion product out = a * b with eight multiplies (the Graphics Gems form). */
extern "C" void ig_quaternionf_multiply(igQuaternionf* out, const igQuaternionf* a, const igQuaternionf* b) {
    float A = (a->w + a->x) * (b->w + b->x);
    float B = (a->z - a->y) * (b->y - b->z);
    float C = (a->w - a->x) * (b->y + b->z);
    float D = (a->y + a->z) * (b->w - b->x);
    float E = (a->x + a->z) * (b->x + b->y);
    float F = (a->x - a->z) * (b->x - b->y);
    float G = (a->w + a->y) * (b->w - b->z);
    float H = (a->w - a->y) * (b->w + b->z);
    out->x = A - 0.5f * (E + F + G + H);
    out->y = C + 0.5f * (E - F + G - H);
    out->z = D + 0.5f * (E - F - G + H);
    out->w = B + 0.5f * (-E - F + G + H);
}

/* igVec2f interpolation: a + t * (b - a). */
extern "C" void ig_vec2f_lerp(igVec2f* out, float t, const igVec2f* a, const igVec2f* b) {
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
}

/* igVec3f cross product. */
extern "C" void ig_vec3f_cross(igVec3f* out, const igVec3f* a, const igVec3f* b) {
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* The octant a vector points into. */
extern "C" IG_MATH_SPATIAL_REGION func_001DC520(const igVec3f* v) {
    if (v->x < 0.0f) {
        if (v->y < 0.0f) {
            return v->z < 0.0f ? IG_MATH_SPATIAL_REGION_XN_YN_ZN : IG_MATH_SPATIAL_REGION_XN_YN_ZP;
        }
        return v->z < 0.0f ? IG_MATH_SPATIAL_REGION_XN_YP_ZN : IG_MATH_SPATIAL_REGION_XN_YP_ZP;
    }
    if (v->y < 0.0f) {
        return v->z < 0.0f ? IG_MATH_SPATIAL_REGION_XP_YN_ZN : IG_MATH_SPATIAL_REGION_XP_YN_ZP;
    }
    return v->z < 0.0f ? IG_MATH_SPATIAL_REGION_XP_YP_ZN : IG_MATH_SPATIAL_REGION_XP_YP_ZP;
}

/* igVec3f interpolation: a + t * (b - a). */
extern "C" void ig_vec3f_lerp(igVec3f* out, float t, const igVec3f* a, const igVec3f* b) {
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

/* igVec3f times the matrix's upper 3x3 (a direction). */
extern "C" void ig_vec3f_transform_vector(igVec3f* out, const igVec3f* v, const igMatrix44f* matrix) {
    float x = v->x, y = v->y, z = v->z;
    out->x = x * matrix->m[0][0] + y * matrix->m[1][0] + z * matrix->m[2][0];
    out->y = x * matrix->m[0][1] + y * matrix->m[1][1] + z * matrix->m[2][1];
    out->z = x * matrix->m[0][2] + y * matrix->m[1][2] + z * matrix->m[2][2];
}

/* Transforms a point by a matrix, `(dst, src, matrix)` with row vectors and the translation in
   row 3; when the resulting w is not 1 the point is divided by |w| (at least 5e-7). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", ig_vec3f_transform_point);

/* Point of a cubic Bezier curve at t, by repeated interpolation (de Casteljau). */
extern "C" void func_001DC7C0(igVec3f* out, float t, const igVec3f* p0, const igVec3f* p1,
                              const igVec3f* p2, const igVec3f* p3) {
    igVec3f a;
    igVec3f b;
    igVec3f c;
    igVec3f ab;
    igVec3f bc;
    ig_vec3f_lerp(&a, t, p0, p1);
    ig_vec3f_lerp(&b, t, p1, p2);
    ig_vec3f_lerp(&c, t, p2, p3);
    ig_vec3f_lerp(&ab, t, &a, &b);
    ig_vec3f_lerp(&bc, t, &b, &c);
    ig_vec3f_lerp(out, t, &ab, &bc);
}

/* Cross product into an igVec4f with w = 1. */
extern "C" void func_001DC880(igVec4f* out, const igVec3f* a, const igVec3f* b) {
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
}

extern "C" const float D_004373E0[4];
extern "C" const float D_004373F0[4];
/* A 0..1 colour channel as a byte, rounded. */
static inline unsigned int colorByte(float f) {
    return (int)(255.0f * f + 0.5f);
}

/* Packs a float colour into a 32-bit word: each channel clamped (D_004373E0..D_004373F0), scaled
   to a byte and placed by `format`, in channel order from the low byte: 0 ABGR, 1 RGBA, 2 ARGB, 3
   BGR, 4 RGB, 6 BGRA; 5 gives 0. */
extern "C" unsigned int ig_vec4f_pack_color(const igVec4f* color, int format) {
    unsigned int packed = 0;
    float r = color->x;
    float g = color->y;
    float b = color->z;
    float a = color->w;
    if (r > D_004373F0[0]) r = D_004373F0[0];
    if (g > D_004373F0[1]) g = D_004373F0[1];
    if (b > D_004373F0[2]) b = D_004373F0[2];
    if (a > D_004373F0[3]) a = D_004373F0[3];
    if (r < D_004373E0[0]) r = D_004373E0[0];
    if (g < D_004373E0[1]) g = D_004373E0[1];
    if (b < D_004373E0[2]) b = D_004373E0[2];
    if (a < D_004373E0[3]) a = D_004373E0[3];
    switch (format) {
    case 4:
        packed |= colorByte(r);
        packed |= colorByte(g) << 8;
        packed |= colorByte(b) << 16;
        break;
    case 3:
        packed |= colorByte(b);
        packed |= colorByte(g) << 8;
        packed |= colorByte(r) << 16;
        break;
    case 2:
        packed |= colorByte(a);
        packed |= colorByte(r) << 8;
        packed |= colorByte(g) << 16;
        packed |= colorByte(b) << 24;
        break;
    case 0:
        packed |= colorByte(a);
        packed |= colorByte(b) << 8;
        packed |= colorByte(g) << 16;
        packed |= colorByte(r) << 24;
        break;
    case 1:
        packed |= colorByte(a) << 24;
        packed |= colorByte(b) << 16;
        packed |= colorByte(g) << 8;
        packed |= colorByte(r);
        break;
    case 5:
        break;
    case 6:
        packed |= colorByte(a) << 24;
        packed |= colorByte(r) << 16;
        packed |= colorByte(g) << 8;
        packed |= colorByte(b);
        break;
    }
    return packed;
}

/* One packed colour channel as a float in 0..1. */
static inline float colorFloat(unsigned int byte) {
    return byte / 255.0f;
}

/* Unpacks a 32-bit colour in one of ig_vec4f_pack_color's channel orders into a float colour. */
extern "C" void func_001DCC60(igVec4f* color, int format, unsigned int packed) {
    switch (format) {
    case 2:
        color->z = colorFloat((packed & 0xFF000000) >> 24);
        color->y = colorFloat((packed & 0xFF0000) >> 16);
        color->x = colorFloat((packed & 0xFF00) >> 8);
        color->w = colorFloat(packed & 0xFF);
        break;
    case 0:
        color->x = colorFloat((packed & 0xFF000000) >> 24);
        color->y = colorFloat((packed & 0xFF0000) >> 16);
        color->z = colorFloat((packed & 0xFF00) >> 8);
        color->w = colorFloat(packed & 0xFF);
        break;
    case 3:
        color->w = 0.0f;
        color->x = colorFloat((packed & 0xFF0000) >> 16);
        color->y = colorFloat((packed & 0xFF00) >> 8);
        color->z = colorFloat(packed & 0xFF);
        break;
    case 4:
        color->w = 0.0f;
        color->z = colorFloat((packed & 0xFF0000) >> 16);
        color->y = colorFloat((packed & 0xFF00) >> 8);
        color->x = colorFloat(packed & 0xFF);
        break;
    case 1:
        color->w = colorFloat((packed & 0xFF000000) >> 24);
        color->z = colorFloat((packed & 0xFF0000) >> 16);
        color->y = colorFloat((packed & 0xFF00) >> 8);
        color->x = colorFloat(packed & 0xFF);
        break;
    case 5:
        break;
    case 6:
        color->w = colorFloat((packed & 0xFF000000) >> 24);
        color->x = colorFloat((packed & 0xFF0000) >> 16);
        color->y = colorFloat((packed & 0xFF00) >> 8);
        color->z = colorFloat(packed & 0xFF);
        break;
    }
}

/* igVec4f's xyz times the upper 3x3, w copied. */
extern "C" void ig_vec4f_transform_vector(igVec4f* out, const igVec4f* v, const igMatrix44f* matrix) {
    float x = v->x, y = v->y, z = v->z;
    out->x = x * matrix->m[0][0] + y * matrix->m[1][0] + z * matrix->m[2][0];
    out->y = x * matrix->m[0][1] + y * matrix->m[1][1] + z * matrix->m[2][1];
    out->z = x * matrix->m[0][2] + y * matrix->m[1][2] + z * matrix->m[2][2];
    out->w = v->w;
}

/* igVec4f times the matrix. */
extern "C" void ig_vec4f_transform(igVec4f* out, const igVec4f* v, const igMatrix44f* matrix) {
    float x = v->x, y = v->y, z = v->z, w = v->w;
    out->x = x * matrix->m[0][0] + y * matrix->m[1][0] + z * matrix->m[2][0] + w * matrix->m[3][0];
    out->y = x * matrix->m[0][1] + y * matrix->m[1][1] + z * matrix->m[2][1] + w * matrix->m[3][1];
    out->z = x * matrix->m[0][2] + y * matrix->m[1][2] + z * matrix->m[2][2] + w * matrix->m[3][2];
    out->w = x * matrix->m[0][3] + y * matrix->m[1][3] + z * matrix->m[2][3] + w * matrix->m[3][3];
}

/* A point (w = 1) times the matrix, into an igVec4f. */
extern "C" void func_001DD4B0(igVec4f* out, const igVec3f* v, const igMatrix44f* matrix) {
    float x = v->x, y = v->y, z = v->z;
    out->x = matrix->m[3][0] + (x * matrix->m[0][0] + y * matrix->m[1][0] + z * matrix->m[2][0]);
    out->y = matrix->m[3][1] + (x * matrix->m[0][1] + y * matrix->m[1][1] + z * matrix->m[2][1]);
    out->z = matrix->m[3][2] + (x * matrix->m[0][2] + y * matrix->m[1][2] + z * matrix->m[2][2]);
    out->w = matrix->m[3][3] + (x * matrix->m[0][3] + y * matrix->m[1][3] + z * matrix->m[2][3]);
}

/* Slot 0x50: returns igVec4ucMetaField's meta object. */
igMetaObject* igVec4ucMetaField::getMeta() {
    return _Meta;
}

/* Slot 0x54: returns the type's one instance (D_00472590). */
igMetaField* igVec4ucMetaField::getTypeField() {
    return D_00472590;
}

/* Slot 0x50: returns igVec4fMetaField's meta object. */
igMetaObject* igVec4fMetaField::getMeta() {
    return _Meta;
}

/* Slot 0x54: returns the type's one instance (D_004725A0). */
igMetaField* igVec4fMetaField::getTypeField() {
    return D_004725A0;
}

/* Slot 0x50: returns igVec4fArrayMetaField's meta object. */
igMetaObject* igVec4fArrayMetaField::getMeta() {
    return _Meta;
}

/* Slot 0x54: returns the type's one instance (D_004725B0). */
igMetaField* igVec4fArrayMetaField::getTypeField() {
    return D_004725B0;
}

/* Slot 0x50: returns igVec3fMetaField's meta object. */
igMetaObject* igVec3fMetaField::getMeta() {
    return _Meta;
}

/* Slot 0x54: returns the type's one instance (D_004725C8). */
igMetaField* igVec3fMetaField::getTypeField() {
    return D_004725C8;
}

/* Slot 0x50: returns igVec2fMetaField's meta object. */
igMetaObject* igVec2fMetaField::getMeta() {
    return _Meta;
}

/* Slot 0x54: returns the type's one instance (D_004725D8). */
igMetaField* igVec2fMetaField::getTypeField() {
    return D_004725D8;
}

/* Slot 0x50: returns igMatrix44fMetaField's meta object. */
igMetaObject* igMatrix44fMetaField::getMeta() {
    return _Meta;
}

/* Slot 0x54: returns the type's one instance (D_00472648). */
igMetaField* igMatrix44fMetaField::getTypeField() {
    return D_00472648;
}

/* Slot 0x50: returns igAABox's meta object. */
igMetaObject* igAABox::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVec2fList's meta object. */
igMetaObject* igVec2fList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVec3fListList's meta object. */
igMetaObject* igVec3fListList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVec4fList's meta object. */
igMetaObject* igVec4fList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVec4ucList's meta object. */
igMetaObject* igVec4ucList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igQuaternionfList's meta object. */
igMetaObject* igQuaternionfList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMatrix44fList's meta object. */
igMetaObject* igMatrix44fList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igIntersectionFunctionList's meta object. */
igMetaObject* igIntersectionFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igExtendByFunctionList's meta object. */
igMetaObject* igExtendByFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igContainsFunctionList's meta object. */
igMetaObject* igContainsFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igRayIntersectionFunctionList's meta object. */
igMetaObject* igRayIntersectionFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igExtendByRayFunctionList's meta object. */
igMetaObject* igExtendByRayFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igContainsRayFunctionList's meta object. */
igMetaObject* igContainsRayFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igExtendByVecFunctionList's meta object. */
igMetaObject* igExtendByVecFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igContainsVecFunctionList's meta object. */
igMetaObject* igContainsVecFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTransformFunctionList's meta object. */
igMetaObject* igTransformFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igEmptyFunctionList's meta object. */
igMetaObject* igEmptyFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igIsEmptyFunctionList's meta object. */
igMetaObject* igIsEmptyFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGetCenterFunctionList's meta object. */
igMetaObject* igGetCenterFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPlane's meta object. */
igMetaObject* igPlane::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igRay's meta object. */
igMetaObject* igRay::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igRayList's meta object. */
igMetaObject* igRayList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igSphere's meta object. */
igMetaObject* igSphere::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVectorBlending's meta object. */
igMetaObject* igVectorBlending::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVectorMorphing's meta object. */
igMetaObject* igVectorMorphing::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVolumeList's meta object. */
igMetaObject* igVolumeList::getMeta() {
    return _Meta;
}
