#include "common.h"
#include <string.h>
#include "alchemy/igObject.h"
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
#include "alchemy/igVisualContext.h"

/* The traversal func_00317E90 runs (an igTraversal; its slot 0x5C, func_0022EB50, is a
 * placeholder in the generated header, so this view names it). */
class UnkApplyTraversal : public igObject {
public:
    virtual void unk54();
    virtual void unk58();
    virtual void apply(igNode *root); /* 0x5C */
    /* 0x08 */ bool _nodeSelectProcEnabled;
    /* 0x0C */ void *_nodeSelectProc;
};

/* A scene texture (an igTextureAttr) with its slot 0x58 named; a placeholder in the generated
 * header. */
class UnkTexture : public igObject {
public:
    virtual void unk54();
    virtual void prefix(igVisualContext *context); /* 0x58 */
};

/* The game's renderer (D_00486518); only its visual context is known. */
typedef struct UnkRenderer {
    /* 0x00 */ char pad00[0x94];
    /* 0x94 */ igVisualContext *context;
} UnkRenderer;

/* igDepthStateAttr with its slot 0x78 (func_001105B0) named; a placeholder in the generated
 * header. */
class UnkDepthStateAttr : public igObject {
public:
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void setEnabled(bool enabled); /* 0x78 */
};

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A counted slot of UnkSlotSet: constructed by func_00319570, destroyed by func_00319580. */
typedef struct UnkSlot4 {
    /* 0x00 */ igObject *value;
} UnkSlot4;

/* An allocator called through its vtable (first virtual function at 0x08). */
class UnkAllocator {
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
    virtual void *alloc(u32 size, u16 align);
};

/* Four slots at 0x50 with a default at 0x40. */
typedef struct UnkSlotSet {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ igObject *fallback;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ igObject *slots[4];
} UnkSlotSet;

/* The object at D_00470910 (Alchemy's; it also looks up files, func_001689F0): two counted
 * pool references. */
class UnkPoolHolder {
public:
    void setPool38(igObject *pool) {
        if (pool) {
            igObjectRef::addRef(pool);
        }
        if (_pool38) {
            igObjectRef::release(_pool38);
        }
        _pool38 = pool;
    }
    void setPool3C(igObject *pool) {
        if (pool) {
            igObjectRef::addRef(pool);
        }
        if (_pool3C) {
            igObjectRef::release(_pool3C);
        }
        _pool3C = pool;
    }
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ igObject *_pool38;
    /* 0x3C */ igObject *_pool3C;
};

typedef struct UnkAllocOwner {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ UnkAllocator *allocator;
} UnkAllocOwner;

/* 0x60-byte records of a model's table at 0x24. */
typedef struct UnkModelRecord {
    /* 0x00 */ char pad00[0x58];
    /* 0x58 */ u16 unk58;
    /* 0x5A */ char pad5A[2];
    /* 0x5C */ s32 index;
} UnkModelRecord;

typedef struct UnkModel {
    /* 0x00 */ char pad00[0x24];
    /* 0x24 */ UnkModelRecord *records;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ s32 values[1];
} UnkModel;

typedef struct UnkModelSet {
    /* 0x0000 */ char pad0000[0x1400];
    /* 0x1400 */ UnkModel *models[1];
} UnkModelSet;

typedef struct UnkTypeTable {
    /* 0x00 */ u8 *entries[1];
} UnkTypeTable;

typedef struct UnkUnit {
    /* 0x00 */ char pad00[0x34];
    /* 0x34 */ u8 *typeData;
    /* 0x38 */ char pad38[0x10];
    /* 0x48 */ u32 flags;
    /* 0x4C */ char pad4C[0x70];
    /* 0xBC */ u16 model;
    /* 0xBE */ u16 record;
    /* 0xC0 */ char padC0[2];
    /* 0xC2 */ u16 unkC2;
    /* 0xC4 */ char padC4[0x14];
    /* 0xD8 */ u8 type;
} UnkUnit;

/* The shader buffers func_0033C090 fills (as in game_337FF0). */
typedef struct UnkBuffers {
    /* 0x00 */ void *data0;
    /* 0x04 */ void *data4;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 unkC;
} UnkBuffers;

extern "C" {

/* Bit masks 1 << n for n = 0..7. */
extern u8 D_00441978[8];
/* The game's flags, one bit each (0x9A bytes). */
extern u8 D_0048FDE4[];
extern igObject *D_00470A98;
extern UnkTypeTable *D_004FDFD0;
extern UnkModelSet *D_004FE0D0;
/* The geometry func_00317E90 collects (static initialiser #12). */
extern igRef<igGeometryList> D_004FE0B0;

extern igMetaObject *D_00473740; /* igAttrSet::_Meta */
extern UnkRenderer *D_00486518;
int printf(const char *fmt, ...);
extern void *D_00470AA0;
/* The byte after the game flags; bit 2 picks the pool in func_00319760. */
extern u8 D_0048FE7E[];
extern UnkSlotSet *D_004FE0B8;
extern UnkPoolHolder *D_00470910;
s32 func_00153DC0(void);
void func_00100270(void *array, void *ctor, void *dtor, u32 size, u32 count);
void func_001004F0(void *p);
void func_0014F610(void *p);
void func_00318DD0(void);
UnkSlotSet *func_00319510(UnkSlotSet *set);
UnkSlot4 *func_00319580(UnkSlot4 *slot, s32 flags);
s32 func_003196E0(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align);
void func_00319760(igObject *pool);
s32 func_00319A60(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
s32 func_00319B00(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
s32 func_0031A830(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
void func_003182B0(igSceneInfo *scene);

void func_00161B00(igObjectList *list, igObject *object);
void func_0013AA20(igDataList *list, s32 index);
igObject *func_00318350(igObject *object, s32 disable);
/* igAABox's corners (0x1D41C0) and its growth by a point (0x1D4FB0). */
void func_001D41C0(igAABox *box, igVec3f *corners);
void func_001D4FB0(igAABox *box, igVec3f *point);
igNode *func_003185C0(igNode *node, igMatrix44f *matrix, igAABox *box);
s32 func_00160B00(igObject *object, igMetaObject *meta);
void func_0033C190(UnkBuffers *buffers, igObject *object);
s32 func_00317E20(void *traversal, igObject *object);
void func_00317E90(igNode *root);
igNode *func_00318560(igNode *node);
igNode *func_003186D0(igNode *node);
igObject *func_00318760(igObject *object, UnkBuffers *buffers);

s32 func_00318730(void *arg0, u8 *found);
void *func_00318740(void *arg0, s32 *count);
void func_003187D0(u16 flag);
void func_00318810(u16 flag);
void func_00318850(u16 flag);
s32 func_00318890(u16 flag);
s32 func_00318DA0(u8 *bits, u16 bit);
UnkSlot4 *func_00319570(UnkSlot4 *slot);
void *func_00319600(UnkSlotSet *set, s32 index);
void *func_00319640(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align);
void func_003196A0(UnkSlotSet *set, s32 index);
s32 func_0031C470(UnkUnit *unit);
void func_0031CEE0(UnkUnit *unit, s32 value);
void func_0031D490(UnkUnit *unit, s32 on);
void func_0031D4C0(UnkUnit *unit, u8 type);

}

/* The node-select function of func_00317E90's traversal: adds every igGeometry whose flag 4
 * is set to D_004FE0B0. */
s32 func_00317E20(void *traversal, igObject *object) {
    igMetaObject *meta = igGeometry::_Meta;

    if (object->getMeta() == meta && (((igNode *)object)->_flags & 4)) {
        func_00161B00(D_004FE0B0, object);
    }
    return 2;
}

/* Collects the flagged geometry under `root` into a new list at D_004FE0B0. */
void func_00317E90(igNode *root) {
    D_004FE0B0 = NULL;
    if (D_004FE0B0._ptr) {
        igRef<igGeometryList>::release(D_004FE0B0._ptr);
    }
    D_004FE0B0._ptr = igGeometryList::instantiateFromPool(NULL);
    igRef<UnkApplyTraversal> traversal = (UnkApplyTraversal *)igTraversal::instantiateFromPool(NULL);
    traversal->_nodeSelectProcEnabled = true;
    traversal->_nodeSelectProc = (void *)func_00317E20;
    traversal->apply(root);
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00317FB0);

#ifdef NON_MATCHING
/* Hands every texture of a scene to the renderer's visual context ("prefixTextures"). */
void func_003182B0(igSceneInfo *scene) {
    if (scene != NULL) {
        igTextureList *textures = scene->_textures;
        s32 i;

        if (textures != NULL) {
            for (i = 0; i < textures->_count; i++) {
                ((UnkTexture **)textures->_data)[i]->prefix(D_00486518->context);
            }
        }
    } else {
        printf(">> prefixTextures : warning : igSceneInfo is NULL\n");
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003182B0);
#endif

#ifdef NON_MATCHING
/* A node walker's callback (func_002AE8B0): on an igAttrSet, adds a disabled igDepthStateAttr
 * when `disable` is set, else removes every igDepthStateAttr from its attributes. */
igObject *func_00318350(igObject *object, s32 disable) {
    igAttrSet *cast;

    if (object != NULL && func_00160B00(object, D_00473740)) {
        cast = (igAttrSet *)object;
    } else {
        cast = NULL;
    }
    igRef<igAttrSet> set = cast;
    if (set._ptr) {
        igRef<igAttrSet>::addRef(set._ptr);
    }
    if (set) {
        if (disable) {
            igRef<UnkDepthStateAttr> attr =
                (UnkDepthStateAttr *)igDepthStateAttr::instantiateFromPool(NULL);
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
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318350);
#endif

/* A node walker's callback: drops the node's bound. */
igNode *func_00318560(igNode *node) {
    node->_bound = NULL;
    return node;
}

#ifdef NON_MATCHING
/* A node walker's callback: grows `box` by the node's igAABox bound moved by the translation
 * row of `matrix`. */
igNode *func_003185C0(igNode *node, igMatrix44f *matrix, igAABox *box) {
    igVolume *volume = node->_bound;
    igAABox *bound;
    s32 i;

    if (volume != NULL && func_00160B00(volume, igAABox::_Meta)) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003185C0);
#endif

igNode *func_003186D0(igNode *node) {
    node->_bound = NULL;
    return node;
}

s32 func_00318730(void *arg0, u8 *found) {
    *found = 1;
    return 0;
}

void *func_00318740(void *arg0, s32 *count) {
    (*count)++;
    return arg0;
}

/* A node walker's callback: hands every igSimpleShader to func_0033C190 and counts it. */
igObject *func_00318760(igObject *object, UnkBuffers *buffers) {
    igSimpleShader *shader;

    if (object != NULL && func_00160B00(object, igSimpleShader::_Meta)) {
        shader = (igSimpleShader *)object;
    } else {
        shader = NULL;
    }
    if (shader != NULL) {
        func_0033C190(buffers, shader);
        buffers->unkC++;
    }
    return object;
}

void func_003187D0(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] |= mask;
}

/* Misses: the game loads the mask with lb and inverts it with xori/andi (docs/hard-functions.md). */
#ifdef NON_MATCHING
void func_00318810(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] &= ~mask;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318810);
#endif

void func_00318850(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] ^= mask;
}

s32 func_00318890(u16 flag) {
    return (D_0048FDE4[flag >> 3] & D_00441978[flag & 7]) != 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003188D0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003189D0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318A60);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318C00);

s32 func_00318DA0(u8 *bits, u16 bit) {
    return (D_00441978[bit & 7] & bits[bit >> 3]) != 0;
}

#ifdef NON_MATCHING
/* Prints the current and default memory pools and the allocated size. */
void func_00318DD0(void) {
    printf("currentMemPool = 0x%x\n", D_00470AA0);
    printf("defaultMemPool = 0x%x\n", D_00470A98);
    printf("   alloc size  = %d\n", func_00153DC0());
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318DD0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318E30);

#ifdef NON_MATCHING
/* UnkSlotSet's constructor: clears 0x44-0x4C and constructs the four slots. */
UnkSlotSet *func_00319510(UnkSlotSet *set) {
    set->unk44 = 0;
    set->unk48 = 0;
    set->unk4C = 0;
    func_00100270(set->slots, (void *)func_00319570, (void *)func_00319580, 4, 4);
    return set;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319510);
#endif

UnkSlot4 *func_00319570(UnkSlot4 *slot) {
    slot->value = 0;
    return slot;
}

/* UnkSlot4's deleting destructor: releases the slot's object. */
UnkSlot4 *func_00319580(UnkSlot4 *slot, s32 flags) {
    if (slot) {
        if (slot->value) {
            igObjectRef::release(slot->value);
        }
        if ((s16)flags > 0) {
            func_001004F0(slot);
        }
    }
    return slot;
}

void *func_00319600(UnkSlotSet *set, s32 index) {
    if (index >= 0 && index < 4 && set->slots[index] != NULL) {
        return set->slots[index];
    }
    return set->fallback;
}

/* Allocates `size` bytes through the owner's allocator and clears them. */
void *func_00319640(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align) {
    void *p;
    u32 n = size;

    p = owner->allocator->alloc(size, align);
    memset(p, 0, n);
    return p;
}

void func_003196A0(UnkSlotSet *set, s32 index) {
    if (index >= 0 && set->slots[index] != NULL) {
        D_00470A98 = set->slots[index];
    } else {
        D_00470A98 = set->fallback;
    }
}

/* Checks that `size` bytes can be allocated through the owner's allocator (allocates, clears
 * and frees them). */
s32 func_003196E0(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align) {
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

#ifdef NON_MATCHING
/* Makes `pool` (or slot 2 of D_004FE0B8 while bit 2 of D_0048FE7E is set) the pool of both
 * of D_00470910's references. */
void func_00319760(igObject *pool) {
    if ((D_0048FE7E[0] & D_00441978[2]) ? 1 : 0) {
        if (D_004FE0B8->slots[2] != NULL) {
            D_00470910->setPool38(D_004FE0B8->slots[2]);
            D_00470910->setPool3C(D_004FE0B8->slots[2]);
        }
    } else {
        if (pool == NULL) {
            return;
        }
        D_00470910->setPool38(pool);
        D_00470910->setPool3C(pool);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319760);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319910);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319980);

/* Loads an image by its magic: "q_"/"Q_" through func_00319B00, "BM" through func_0031A830;
 * PNG is recognised but not loaded. */
s32 func_00319A60(void *arg0, void *arg1, void *arg2, u8 *data, s32 size) {
    s32 byte1 = data[1] << 8;
    u16 magic = data[0] | byte1;

    if (magic == 0x5F71 || magic == 0x5F51) {
        return func_00319B00(arg0, arg1, arg2, data, size);
    }
    if (magic == 0x4D42) {
        return func_0031A830(arg0, arg1, arg2, data, size);
    }
    if ((data[3] << 24 | (byte1 | data[2] << 16)) == 0x474E5000) {
        return 0;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319B00);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031A830);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B3A0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B470);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B560);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B730);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BCC0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BF50);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BFF0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C120);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C370);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C3F0);

s32 func_0031C470(UnkUnit *unit) {
    UnkModel *model = D_004FE0D0->models[unit->model];
    UnkModelRecord *record = &model->records[unit->record];

    return model->values[record->index];
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C4C0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C5A0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C6E0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C830);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C840);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C9C0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CBB0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CBC0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CD10);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CDB0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CE10);

/* Sets unkC2 to `value`, or to the record's default when `value` is negative. */
void func_0031CEE0(UnkUnit *unit, s32 value) {
    if (value < 0) {
        value = D_004FE0D0->models[unit->model]->records[unit->record].unk58;
    }
    unit->unkC2 = value;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CF30);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CFF0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D0B0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D190);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D1C0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D1F0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D2A0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D3A0);

void func_0031D490(UnkUnit *unit, s32 on) {
    if (on) {
        unit->flags |= 8;
    } else {
        unit->flags &= ~8;
    }
}

void func_0031D4C0(UnkUnit *unit, u8 type) {
    unit->flags &= ~0x70;
    unit->flags |= 0x20;
    unit->type = type;
    unit->typeData = D_004FDFD0->entries[type] + 0x40;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D510);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D580);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D610);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D6D0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D720);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D7E0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D990);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DAF0);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DC70);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DD80);
