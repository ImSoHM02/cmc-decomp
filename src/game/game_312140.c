#include "common.h"
#include "alchemy/igBlendStateAttr.h"
#include "alchemy/igDepthWriteStateAttr.h"
#include "alchemy/igDepthStateAttr.h"
#include "alchemy/igCullFaceAttr.h"
#include "alchemy/igMaterialModeAttr.h"
#include "alchemy/igTextureAttr.h"
#include "alchemy/igTextureBindAttr.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A device class called through its vtable. MWCC's vtables start with 8 bytes (RTTI and
 * offset), so the first virtual function is at 0x08; only unk68 is known. */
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
    virtual void unk64();
    virtual void unk68(void *part, s32 arg);
};

typedef struct UnkHolder {
    /* 0x00 */ UnkDevice *device;
    /* 0x04 */ s32 enabled4;
    /* 0x08 */ s32 enabled8;
    /* 0x0C */ s32 enabledC;
    /* 0x10 */ char pad10[0xC];
    /* 0x1C */ char part1C[0x1C];
    /* 0x38 */ char part38[0x1C];
    /* 0x54 */ char part54[0x1C];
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
    virtual void unk7C(void *arg);

    /* 0x04 */ s32 refCount;
};

/* The attributes func_00315BC0 and func_00315FF0 set a field of (views). */
class UnkTextureAttr : public UnkRefObject {
public:
    /* 0x08 */ char pad08[0x1C];
    /* 0x24 */ s32 image;
};

/* igCullFaceAttr's slot 0x7C takes a value where igTextureBindAttr's takes the texture. */
class UnkFaceAttr {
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
    virtual void setFace(s32 face);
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

typedef struct UnkListOwner {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ UnkList *list1C;
    /* 0x20 */ UnkList *list20;
} UnkListOwner;

extern "C" {

extern void *D_00473128;

UnkRefObject *func_00103FF0(s32 arg);
s32 func_00160B00(UnkRefObject *object, void *meta);
UnkRefObject *func_00316510(UnkListOwner *owner, s32 index);
UnkRefObject *func_003173F0(UnkListOwner *owner, s32 index);
s32 func_00317410(UnkListOwner *owner);
UnkRefObject *func_00317430(UnkRefObject *object);
UnkRefObject *func_00317480(UnkList *list, s32 index);
void func_00161B00(void *arg0, UnkRefObject *object);
void func_00315520(UnkHolder *holder);
void func_00315B30(UnkOwner *owner, s32 arg);
UnkRefObject *func_00108CB0(void *pool);
void func_00312140(void);
UnkRef func_00315A60(UnkOwner *owner, s32 mode);
UnkRef func_00315BC0(UnkOwner *owner, s32 image);
void func_00315D10(UnkOwner *owner, s32 value);
UnkRef func_00315DB0(UnkOwner *owner, s32 enabled);
void func_00315E80(UnkOwner *owner, s32 enabled);
UnkRef func_00315F20(UnkOwner *owner);
void func_00315FF0(UnkOwner *owner, s32 mode);
s32 func_00316530(void *a, void *b);
void *func_003174A0(void **p);
void *func_003174B0(void **p);
void *func_00317880(void **p);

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

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003153E0);

void func_00315520(UnkHolder *holder) {
    if (holder->enabled8 != 0) {
        holder->device->unk68(holder->part38, 0);
    }
    if (holder->enabledC != 0) {
        holder->device->unk68(holder->part54, 0);
    }
    if (holder->enabled4 != 0) {
        holder->device->unk68(holder->part1C, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003155B0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00315820);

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

    ((UnkFaceAttr *)attr.object)->setFace(1);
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

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316080);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316140);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003161F0);

UnkRefObject *func_00316510(UnkListOwner *owner, s32 index) {
    return ((UnkRefObject **)owner->list20->data)[index];
}

s32 func_00316530(void *a, void *b) {
    return b == a;
}

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316540);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316710);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_003168A0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316A20);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316CA0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00316EE0);

INCLUDE_ASM("asm/nonmatchings/game/game_312140", func_00317000);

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
