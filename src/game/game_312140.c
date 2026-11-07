#include "common.h"
#include "alchemy/igBlendStateAttr.h"
#include "alchemy/igDepthWriteStateAttr.h"
#include "alchemy/igDepthStateAttr.h"
#include "alchemy/igCullFaceAttr.h"
#include "alchemy/igMaterialModeAttr.h"
#include "alchemy/igTextureAttr.h"
#include "alchemy/igTextureBindAttr.h"
#include "alchemy/igGeometryAttr.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A device class called through its vtable. MWCC's vtables start with 8 bytes (RTTI and
 * offset), so the first virtual function is at 0x08; only unk68 is known. */
struct UnkLock;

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
    virtual void lock(UnkLock *lock, s32 arg); /* 0x64 */
    virtual void unk68(UnkLock *lock, s32 arg);
};

/* A lock request on one of a vertex array's streams (the device's slot 0x64 locks it and fills
 * in the data pointer and stride, slot 0x68 unlocks it). */
typedef struct UnkLock {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 type; /* 0 positions, 2 colours, 3 texture coordinates */
    /* 0x08 */ s32 first;
    /* 0x0C */ s32 count;
    /* 0x10 */ u8 *data;
    /* 0x14 */ s32 stride;
    /* 0x18 */ s32 unk18;
} UnkLock;

typedef struct UnkVtxPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} UnkVtxPos;

typedef struct UnkVtxColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} UnkVtxColor;

typedef struct UnkVtxUv {
    /* 0x00 */ f32 u;
    /* 0x04 */ f32 v;
} UnkVtxUv;

/* A vertex writer: func_003153E0 locks the streams of `device`, func_003155B0 writes a quad,
 * func_00315520 unlocks them. */
typedef struct UnkHolder {
    /* 0x00 */ UnkDevice *device;
    /* 0x04 */ u8 *uvs;
    /* 0x08 */ u8 *positions;
    /* 0x0C */ u8 *colors;
    /* 0x10 */ s32 uvStride;
    /* 0x14 */ s32 positionStride;
    /* 0x18 */ s32 colorStride;
    /* 0x1C */ UnkLock uvLock;
    /* 0x38 */ UnkLock positionLock;
    /* 0x54 */ UnkLock colorLock;
} UnkHolder;

/* A reference-counted Alchemy object (made by func_00103FF0, freed by func_0015F5D0): the
 * count is the low 23 bits of the word at 0x04. */
class UnkRefObject {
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
    virtual void *getMeta(); /* 0x50 */
    virtual void unk54();
    virtual void unk58();
    virtual s32 unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78(s32 arg);
    virtual void unk7C(void *arg);

    /* 0x04 */ s32 refCount;
};

/* The attributes func_00315BC0 and func_00315FF0 set a field of (views). */
class UnkTextureAttr : public UnkRefObject {
public:
    /* 0x08 */ char pad08[0x1C];
    /* 0x24 */ s32 image;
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

/* The vertex format word igGeometryAttr's slot 0x78 takes (func_00316540): bit 0 positions,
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

/* The scene object D_00486518 (game_31DE60's UnkScene): the visual context at 0x94. */
typedef struct UnkSceneView {
    /* 0x00 */ char pad00[0x94];
    /* 0x94 */ void *context;
} UnkSceneView;

/* The game's ssBlendFunctionAttr (func_00341600 makes one): a byte at 0x28. */
class UnkBlendFunctionAttr : public UnkRefObject {
public:
    /* 0x08 */ char pad08[0x20];
    /* 0x28 */ u8 unk28;
};

class UnkMaterialModeAttr : public UnkRefObject {
public:
    /* 0x08 */ char pad08[4];
    /* 0x0C */ s32 mode;
};

/* A smart pointer holding one reference; its inlined destructor drops it. */
class UnkRef {
public:
    UnkRefObject *object;

    UnkRef(UnkRefObject *o) : object(o) {}
    UnkRef(const UnkRef &other) : object(other.object) {
        if (object != NULL) {
            object->refCount++;
        }
    }
    ~UnkRef() {
        UnkRefObject *o = object;

        if (o != NULL) {
            o->refCount--;
            if ((o->refCount & 0x7FFFFF) == 0) {
                func_0015F5D0((igObject *)o);
            }
        }
    }
};

typedef struct UnkOwner {
    /* 0x00 */ char pad00[0x20];
    /* 0x20 */ void *unk20;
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

typedef struct UnkListOwner {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ UnkList *list1C;
    /* 0x20 */ UnkList *list20;
} UnkListOwner;

extern "C" {

extern void *D_00473128;
extern UnkSceneView *D_00486518;
extern s32 D_004419E0[];
extern s32 D_004419E4[];

UnkRefObject *func_00103FF0(s32 arg);
s32 func_00160B00(UnkRefObject *object, void *meta);
UnkRefObject *func_00316510(UnkListOwner *owner, s32 index);
UnkRefObject *func_003173F0(UnkListOwner *owner, s32 index);
s32 func_00317410(UnkListOwner *owner);
UnkRefObject *func_00317430(UnkRefObject *object);
UnkRefObject *func_00317480(UnkList *list, s32 index);
void func_00161B00(void *arg0, UnkRefObject *object);
void func_003153E0(UnkHolder *holder, UnkDevice *device, u32 flags, s32 first, s32 count);
void func_00315520(UnkHolder *holder);
void func_003155B0(UnkHolder *holder, UnkVtxPos *positions, UnkVtxColor *colors, UnkVtxUv *uvs);
void func_00315B30(UnkOwner *owner, s32 arg);
UnkRefObject *func_00108CB0(void *pool);
UnkRefObject *func_00341600(void *pool);
UnkRef func_00315820(UnkOwner *owner, s32 flags, u32 mode);
igResult func_00161CD0(void *list, UnkRefObject *item, s32 arg);
void func_00214250(void *group, UnkRefObject *child);
void func_00214590(void *group, UnkRefObject *child);
UnkRef func_002143F0(UnkGroupView *group, s32 index);
s32 func_00316080(UnkListOwner *owner, void *meta);
UnkRefObject *func_00316140(UnkListOwner *owner, void *meta);
UnkRefObject *func_00316EE0(UnkRefObject *node, UnkRefObject *target);
UnkGroupView *func_00317000(UnkGroupView *group, UnkGroupView *source);
void func_00312140(void);
UnkRef func_00315A60(UnkOwner *owner, s32 mode);
UnkRef func_00315BC0(UnkOwner *owner, s32 image);
void func_00315D10(UnkOwner *owner, s32 value);
UnkRef func_00315DB0(UnkOwner *owner, s32 enabled);
void func_00315E80(UnkOwner *owner, s32 enabled);
UnkRef func_00315F20(UnkOwner *owner);
void func_00315FF0(UnkOwner *owner, s32 mode);
s32 func_00316530(void *a, void *b);
UnkRef func_00316540(s32 primitive, s32 count, s32 vertexCount, u32 flags);
void *func_003174A0(void **p);
void *func_003174B0(void **p);
void *func_00317880(void **p);

}

/* func_00317430's test as an inline (func_00316EE0 repeats it twice). */
static inline UnkRefObject *UnkGroup_cast(UnkRefObject *object) {
    if (object != NULL && func_00160B00(object, D_00473128)) {
        return object;
    }
    return NULL;
}

void func_00312140(void) {
}

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00312150);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00312240);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00312540);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00312F30);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003130B0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003132A0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003133E0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00313AC0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00313CF0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00314330);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003147C0);

void func_003153E0(UnkHolder *holder, UnkDevice *device, u32 flags, s32 first, s32 count) {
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

void func_00315520(UnkHolder *holder) {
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
void func_003155B0(UnkHolder *holder, UnkVtxPos *positions, UnkVtxColor *colors, UnkVtxUv *uvs) {
    *(UnkVtxPos *)holder->positions = positions[0];
    holder->positions += holder->positionStride;
    *(UnkVtxPos *)holder->positions = positions[1];
    holder->positions += holder->positionStride;
    *(UnkVtxPos *)holder->positions = positions[2];
    holder->positions += holder->positionStride;
    *(UnkVtxPos *)holder->positions = positions[3];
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
INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003155B0);
#endif

#ifdef NON_MATCHING
UnkRef func_00315820(UnkOwner *owner, s32 flags, u32 mode) {
    UnkRef function(func_00341600(NULL));

    if (flags & 0x60000000) {
        s32 index = ((flags & 0x60000000) >> 29) - 1;
        UnkRefObject *old;

        if (mode & 1) {
            UnkRef blend((UnkRefObject *)igBlendStateAttr::instantiateFromPool(NULL));

            blend.object->unk78(1);
            func_00161B00(owner->unk20, blend.object);
        }
        old = function.object;
        if (old != NULL) {
            old->refCount--;
            if ((old->refCount & 0x7FFFFF) == 0) {
                func_0015F5D0((igObject *)old);
            }
        }
        function.object = func_00341600(NULL);
        function.object->unk78(D_004419E0[index * 2]);
        ((UnkValueAttr *)function.object)->unk7C(D_004419E4[index * 2]);
        ((UnkBlendFunctionAttr *)function.object)->unk28 = 0;
        func_00161B00(owner->unk20, function.object);
    } else if (mode & 1) {
        UnkRef blend((UnkRefObject *)igBlendStateAttr::instantiateFromPool(NULL));

        blend.object->unk78(0);
        func_00161B00(owner->unk20, blend.object);
    }
    return function;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00315820);
#endif

UnkRef func_00315A60(UnkOwner *owner, s32 mode) {
    UnkRef attr((UnkRefObject *)igBlendStateAttr::instantiateFromPool(NULL));

    attr.object->unk78(mode);
    if (owner != NULL) {
        func_00161B00(owner->unk20, attr.object);
    }
    return attr;
}

/* The compiler also emits UnkRef's destructor out of line (__dt__6UnkRefFv, which calls
 * operator delete); the original linker dead-stripped it, and tools/cc.py does too. */
void func_00315B30(UnkOwner *owner, s32 arg) {
    UnkRef ref(func_00103FF0(0));

    ref.object->unk78(arg);
    func_00161B00(owner->unk20, ref.object);
}

UnkRef func_00315BC0(UnkOwner *owner, s32 image) {
    UnkRef texture(NULL);

    if (image != -1) {
        UnkRefObject *old = texture.object;

        if (old != NULL) {
            old->refCount--;
            if ((old->refCount & 0x7FFFFF) == 0) {
                func_0015F5D0((igObject *)old);
            }
        }
        texture.object = (UnkRefObject *)igTextureAttr::instantiateFromPool(NULL);
        ((UnkTextureAttr *)texture.object)->image = image;
        {
            UnkRef bind((UnkRefObject *)igTextureBindAttr::instantiateFromPool(NULL));

            bind.object->unk7C(texture.object);
            func_00161B00(owner->unk20, bind.object);
        }
    }
    return texture;
}

void func_00315D10(UnkOwner *owner, s32 value) {
    UnkRef attr(func_00108CB0(NULL));

    attr.object->unk78(value);
    if (owner != NULL) {
        func_00161B00(owner->unk20, attr.object);
    }
}

UnkRef func_00315DB0(UnkOwner *owner, s32 enabled) {
    UnkRef attr((UnkRefObject *)igDepthWriteStateAttr::instantiateFromPool(NULL));

    attr.object->unk78(enabled);
    if (owner != NULL) {
        func_00161B00(owner->unk20, attr.object);
    }
    return attr;
}

void func_00315E80(UnkOwner *owner, s32 enabled) {
    UnkRef attr((UnkRefObject *)igDepthStateAttr::instantiateFromPool(NULL));

    attr.object->unk78(enabled);
    if (owner != NULL) {
        func_00161B00(owner->unk20, attr.object);
    }
}

UnkRef func_00315F20(UnkOwner *owner) {
    UnkRef attr((UnkRefObject *)igCullFaceAttr::instantiateFromPool(NULL));

    ((UnkValueAttr *)attr.object)->unk7C(1);
    attr.object->unk78(0);
    if (owner != NULL) {
        func_00161B00(owner->unk20, attr.object);
    }
    return attr;
}

void func_00315FF0(UnkOwner *owner, s32 mode) {
    UnkRef attr((UnkRefObject *)igMaterialModeAttr::instantiateFromPool(NULL));

    ((UnkMaterialModeAttr *)attr.object)->mode = mode;
    if (owner != NULL) {
        func_00161B00(owner->unk20, attr.object);
    }
}

#ifdef NON_MATCHING
s32 func_00316080(UnkListOwner *owner, void *meta) {
    s32 i;

    for (i = 0; i < owner->list20->count; i++) {
        UnkRefObject *item = ((UnkRefObject **)owner->list20->data)[i];

        if (item->getMeta() == meta) {
            func_00161CD0(owner->list20, item, 0);
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316080);
#endif

#ifdef NON_MATCHING
UnkRefObject *func_00316140(UnkListOwner *owner, void *meta) {
    s32 i;

    for (i = 0; i < owner->list20->count; i++) {
        UnkRefObject *item = ((UnkRefObject **)owner->list20->data)[i];

        if (item->getMeta() == meta) {
            return item;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316140);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003161F0);

UnkRefObject *func_00316510(UnkListOwner *owner, s32 index) {
    return ((UnkRefObject **)owner->list20->data)[index];
}

s32 func_00316530(void *a, void *b) {
    return b == a;
}

UnkRef func_00316540(s32 primitive, s32 count, s32 vertexCount, u32 flags) {
    UnkRef attr((UnkRefObject *)igGeometryAttr::instantiateFromPool(NULL));
    UnkVertexFormat format;

    format.value = 0;
    format.setPositions((flags & 1) ? true : false);
    format.setColors((flags & 2) ? true : false);
    format.setNormals((flags & 4) ? true : false);
    format.setUvSets((flags & 8) ? 1 : 0);
    ((UnkGeometryAttr *)attr.object)->configure(&format, vertexCount, 4, D_00486518->context);
    ((UnkGeometryAttr *)attr.object)->setPrimitives(primitive, count, 0);
    return attr;
}

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316710);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003168A0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316A20);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316CA0);

#ifdef NON_MATCHING
UnkRefObject *func_00316EE0(UnkRefObject *node, UnkRefObject *target) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316EE0);
#endif

#ifdef NON_MATCHING
UnkGroupView *func_00317000(UnkGroupView *group, UnkGroupView *source) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00317000);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003170D0);

UnkRefObject *func_003173F0(UnkListOwner *owner, s32 index) {
    return ((UnkRefObject **)owner->list1C->data)[index];
}

s32 func_00317410(UnkListOwner *owner) {
    return owner->list1C != NULL ? owner->list1C->count : 0;
}

/* Returns `object` if it is of the type described by D_00473128, else NULL. */
UnkRefObject *func_00317430(UnkRefObject *object) {
    if (object != NULL && func_00160B00(object, D_00473128)) {
        return object;
    }
    return NULL;
}

UnkRefObject *func_00317480(UnkList *list, s32 index) {
    return ((UnkRefObject **)list->data)[index];
}

void *func_003174A0(void **p) {
    return *p;
}

void *func_003174B0(void **p) {
    return *p;
}

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003174C0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003175F0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00317860);

void *func_00317880(void **p) {
    return *p;
}

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00317890);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00317B10);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00317CB0);
