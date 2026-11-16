#include "common.h"
#include "game/stage.h"
#include "game/actorlists.h"
#include "alchemy/igThreadManager.h"
#include "alchemy/igThread.h"
#include "alchemy/igImage.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igLightStateSet.h"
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
u32 func_002AC750(UnkStage *stage, s32 value);
void func_002001E0(void *group, UnkActorPart *part);
}

/* A rectangle of floats: right, left, bottom, top (view). */
typedef struct UnkRectF {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
} UnkRectF;

/* A texture cut from a source image: a flag word, its size and depth, the image and the visual
 * context's texture handle. */
typedef struct UnkTexSlot {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char pad04[6];
    /* 0x0A */ u16 w;
    /* 0x0C */ u16 h;
    /* 0x0E */ s16 depth;
    /* 0x10 */ igImage *image;
    /* 0x14 */ s32 texture;
} UnkTexSlot;

typedef struct UnkRenderer2 {
    /* 0x00 */ char pad00[0x94];
    /* 0x94 */ igVisualContext *context;
} UnkRenderer2;

extern UnkRenderer2 *D_00486518;
extern void *D_004FE0B8;

extern "C" igThreadManager *D_00470B30;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkEntryRef {
    /* 0x00 */ UnkStageEntry *entry;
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

typedef struct UnkCounter {
    /* 0x00 */ char pad00[0x58];
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
} UnkCounter;

typedef struct UnkActor2 {
    /* 0x000 */ s32 unk000;
    /* 0x004 */ char pad004[0xB0];
    /* 0x0B4 */ struct UnkActorScene *scene;
    /* 0x0B8 */ char pad0B8[8];
    /* 0x0C0 */ void *unkC0;
    /* 0x0C4 */ void *unkC4;
    /* 0x0C8 */ igObject *unkC8;
    /* 0x0CC */ UnkTrack *unkCC;
    /* 0x0D0 */ char pad0D0[4];
    /* 0x0D4 */ igObject **unkD4; /* 11 objects (func_00338C80) */
    /* 0x0D8 */ igObject **unkD8; /* 11 objects (func_003392E0) */
    /* 0x0DC */ igRef<igOverrideAttrSet> attrs; /* func_00339940 */
    /* 0x0E0 */ igRef<igMaterialAttr> material;
    /* 0x0E4 */ char pad0E4[0xC];
    /* 0x0F0 */ u32 flagsF0;
    /* 0x0F4 */ char pad0F4[2];
    /* 0x0F6 */ u16 unkF6;
    /* 0x0F8 */ u16 record;
    /* 0x0FA */ s16 unkFA; /* read signed by func_00338C80 */
    /* 0x0FC */ char pad0FC[2];
    /* 0x0FE */ u16 unkFE;
    /* 0x100 */ u16 *remap;
    /* 0x104 */ u16 remapCount; /* func_0033A790 */
    /* 0x106 */ char pad106[6];
    /* 0x10C */ UnkCounter *counter;
    /* 0x110 */ char pad110[0xC];
    /* 0x11C */ struct UnkLists337 *lists; /* made by func_0033B840 */
    /* 0x120 */ char pad120[8];
    /* 0x128 */ struct UnkActor2 *next;
} UnkActor2;

extern "C" void *func_0014F420(u32 size);
extern "C" void func_0014F780(void *p);

/* One light (game_33D360's UnkLight, 0xA8 bytes); its destructor is func_0033E630. */
struct UnkLight {
    /* 0x00 */ char pad00[0xA8];

    ~UnkLight();
    void operator delete(void *p) { func_0014F780(p); }
};

/* The singleton's light slots: an UnkLight with nothing added. */
struct UnkLightSlot : UnkLight {
};

/* The singleton's base (game_33D360's UnkRec33D, 0xC bytes): func_0033FF40 builds it. */
struct UnkRec33D {
    /* 0x0 */ char pad0[0xC];

    ~UnkRec33D();
    void operator delete(void *p) { func_0014F780(p); }
};

/* The singleton at D_005032D0: 24 light slots and a pointer to each (func_0033C4A0). */
struct UnkSingleton : UnkRec33D {
    /* 0x00C */ UnkLightSlot lights[0x18];
    /* 0xFCC */ UnkLightSlot *slots[0x18];
};

extern "C" {

extern s32 D_00441A30[];
extern void *_Meta__15igLightStateSet;
extern void *_Meta__10igLightSet;
extern UnkSingleton *D_005032D0;

void func_0014F610(void *p);
void func_00330E70(void *arg0);
void func_003174C0(void *arg0, void *arg1, igObject *(*callback)(igObject *, u16), u16 arg3);
s32 func_00318890(u16 flag);
void func_00335150(UnkCounter *counter, s32 flags);
void func_00335580(UnkCounter *counter, s32 arg1);
s32 func_00339460(UnkActor2 *actor, s32 value);
void func_00339590(UnkActor2 *arg0, s32 index);
s32 func_0033A760(UnkActor2 *actor);
s32 func_0033A8F0(UnkActor2 *actor, s32 value);
s32 func_0033AFB0(UnkActor2 *actor);
igObject *func_0033B8E0(igObject *node, u16 arg);
igObject *func_0033B9D0(igObject *node, u16 arg);
void func_0033BB80(UnkActor2 *actor);
UnkEntryRef *func_0033BC90(UnkEntryRef *ref, s32 index);
void func_0033BD10(UnkRequest *request);
void func_0033C130(UnkBuffers *buffers);
void func_0033C380(void);
UnkSingleton *func_0033C4A0(UnkSingleton *singleton);
void *func_0033C5C0(void *obj);

}

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_00337FF0);

extern "C" void func_00338600(UnkActor2 *actor) {
    func_00330E70(actor->unkCC);
}

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_00338610);

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_003387F0);

extern "C" {
s32 func_00214590(void *item, void *list);
s32 func_00321EE0(UnkRenderer2 *scene, s32 index, void *obj);
s32 func_00338C80(UnkActor2 *actor);
}

/* Takes back a pending flag-4 request: the object at unkC8 off the list at unkC0, else the
 * attribute slot unkFA, else each of the 11 objects at unkD4; returns the result or the count. */
s32 func_00338C80(UnkActor2 *actor) {
    s32 count;
    s32 i;

    if (actor->flagsF0 & 4) {
        actor->flagsF0 &= ~4;
        if (actor->unkC8 != NULL) {
            return func_00214590(actor->unkC8, actor->unkC0);
        }
        if (actor->unkFA >= 0) {
            return func_00321EE0(D_00486518, actor->unkFA, actor->unkC0);
        }
        count = -1;
        if (actor->unkD4 != NULL) {
            for (i = 0; i < 11; i++) {
                if (actor->unkD4[i] != NULL && 0 <= func_00321EE0(D_00486518, i, actor->unkD4[i])) {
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
s32 func_00321EC0(UnkRenderer2 *scene, s32 index, void *obj);
s32 func_00338C80(UnkActor2 *actor);
void func_00338D70(UnkActor2 *actor, s32 index);
}

/* NonMatching: two argument loads swap round the unkFA call; see docs/hard-functions.md */
/* Puts in a flag-4 request for animation `index` (any running one when negative) if it runs:
 * the object at unkC8 under the group at unkC0, else attribute slot unkFA, else each of the 11
 * objects at unkD4; otherwise, or when the clip's byte 0x43 is clear, takes it back. */
void func_00338D70(UnkActor2 *actor, s32 index) {
    s32 i;

    if (actor->unkCC->color[3] != 0) {
        if ((index < 0 && actor->unkFE != 0) || (index >= 0 && (actor->unkFE & (1 << index)))) {
            if (!(actor->flagsF0 & 4)) {
                if (actor->unkC8 != NULL) {
                    func_00214250((igGroup *)actor->unkC8, (igNode *)actor->unkC0);
                } else if (actor->unkFA >= 0) {
                    func_00321EC0(D_00486518, actor->unkFA, actor->unkC0);
                } else {
                    for (i = 0; i < 11; i++) {
                        if (actor->unkD4[i] != NULL) {
                            func_00321EC0(D_00486518, i, actor->unkD4[i]);
                        }
                    }
                }
                actor->flagsF0 |= 4;
            }
        } else {
            func_00338C80(actor);
        }
    } else {
        func_00338C80(actor);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_00338D70);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_00338EA0);

extern "C" s32 func_00339010(UnkActor2 *actor) {
    return actor->unk000;
}

extern "C" u16 func_00339020(UnkActor2 *actor) {
    return actor->unkFE;
}

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_00339030);

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_003391A0);

#ifdef NON_MATCHING
extern "C" {
s32 func_003387F0(UnkActor2 *actor);
void func_00338EA0(UnkActor2 *actor, s32 arg1);
s32 func_003392E0(UnkActor2 *actor, s32 value);
}

/* NonMatching: s1/s2 swapped in the release loop; see docs/hard-functions.md */
/* Switches the actor's clip to `value`: -1 asks func_003387F0 to load one (1 when it cannot);
 * any other value releases the 11 objects of each set at unkD4 and unkD8 and frees both
 * tables. A running animation is stopped and restarted round the change. */
s32 func_003392E0(UnkActor2 *actor, s32 value) {
    igObject **slot;
    s32 i;
    igObject *old;

    if (value != actor->unkFA) {
    if (value == -1) {
        if (actor->unkD4 == NULL && func_003387F0(actor) == 0) {
            return 1;
        }
    } else if (actor->unkD4 != NULL) {
        for (i = 0; i < 11; i++) {
            slot = &actor->unkD4[i];
            old = *slot;
            if (old != NULL) {
                old->_refCount--;
                if ((old->_refCount & 0x7FFFFF) == 0) {
                    func_0015F5D0(old);
                }
            }
            *slot = NULL;
            slot = &actor->unkD8[i];
            old = *slot;
            if (old != NULL) {
                old->_refCount--;
                if ((old->_refCount & 0x7FFFFF) == 0) {
                    func_0015F5D0(old);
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
        func_00338EA0(actor, 0);
        actor->unkFA = value;
        func_00338EA0(actor, 1);
    } else {
        actor->unkFA = value;
    }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_003392E0);
#endif

extern "C" {
s32 func_00214590(void *item, void *list);
void func_00338EA0(UnkActor2 *actor, s32 arg1);
s32 func_003392E0(UnkActor2 *actor, s32 value);
void func_0033C090(UnkBuffers *buffers, void *arg1);
}

/* Sets the actor's clip to `value` (func_003392E0) and passes it on down the chain at `next`:
 * the shader buffers are cleared first and refilled after, and an object held at unkC8 is
 * taken off its list and released, a running animation stopped and restarted round it. */
s32 func_00339460(UnkActor2 *actor, s32 value) {
    bool restart;
    igObject *old;
    void *list;
    UnkBuffers *buffers;

    if (actor->unkCC != NULL) {
        func_0033C130(&actor->unkCC->buffers);
    }
    if (actor->unkC8 != NULL) {
        func_00214590(actor->unkC8, actor->unkC0);
        restart = false;
        if (actor->unkFE != 0) {
            func_00338EA0(actor, 0);
            restart = true;
        }
        old = actor->unkC8;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                func_0015F5D0(old);
            }
        }
        actor->unkC8 = NULL;
        actor->unkFA = 0xB;
        func_003392E0(actor, value);
        if (restart) {
            func_00338EA0(actor, 1);
        }
    } else {
        func_003392E0(actor, value);
    }
    if (actor->unkCC != NULL) {
        if (actor->scene != NULL) {
            list = actor->scene;
        } else {
            list = actor->unkC0;
        }
        buffers = &actor->unkCC->buffers;
        func_0033C090(buffers, list);
    }
    if (actor->next != NULL) {
        func_00339460(actor->next, value);
    }
    return 0;
}

void func_00339590(UnkActor2 *arg0, s32 index) {
    if (index < 0) {
        func_00339460(arg0, -1);
    } else {
        func_00339460(arg0, D_00441A30[index]);
    }
}

extern "C" {
s32 func_00214590(void *item, void *list);
void func_00338EA0(UnkActor2 *actor, s32 arg1);
s32 func_003395D0(UnkActor2 *actor, igObject *obj);
}

/* Swaps the object held at unkC8: the old one is taken off the list at unkC0 and released, the
 * new one referenced; a running animation (unkFE) is stopped first and restarted after. */
s32 func_003395D0(UnkActor2 *actor, igObject *obj) {
    bool restart = false;
    igObject *old;

    if (actor->unkC8 != obj) {
        if (actor->unkC8 != NULL) {
            func_00214590(actor->unkC8, actor->unkC0);
            old = actor->unkC8;
            if (old != NULL) {
                old->_refCount--;
                if ((old->_refCount & 0x7FFFFF) == 0) {
                    func_0015F5D0(old);
                }
            }
            actor->unkC8 = NULL;
        }
        if (actor->unkFE != 0) {
            func_00338EA0(actor, 0);
            restart = true;
        }
        if (obj != NULL) {
            obj->_refCount++;
        }
        old = actor->unkC8;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                func_0015F5D0(old);
            }
        }
        actor->unkC8 = obj;
        actor->unkFA = 0xB;
        if (restart) {
            func_00338EA0(actor, 1);
        }
    }
    return 0;
}

extern "C" {
void func_00338610(UnkActor2 *actor, u32 mask, s32 arg2);
void func_00339030(UnkActor2 *actor, s32 part);
void func_003391A0(UnkActor2 *actor, s32 part);
}

#ifdef NON_MATCHING
/* NonMatching: the game copies the else arm's `move a0` into the branch slot and keeps the
 * original (slot filler in copy mode), and loads flagsF0 before saving the actor; see
 * docs/hard-functions.md */
/* Applies the actor's state again: its flags (func_00338610), its clip (func_00339460) and
 * each of its six parts, shown (func_00339030) or hidden (func_003391A0) by unkFE's bits. */
extern "C" void func_003396E0(UnkActor2 *actor) {
    s32 i;

    func_00338610(actor, actor->flagsF0, -1);
    func_00339460(actor, actor->unkFA);
    for (i = 0; i < 6; i++) {
        if (actor->unkFE & (1 << i)) {
            func_00339030(actor, i);
        } else {
            func_003391A0(actor, i);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_003396E0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_00339770);

extern "C" {
s32 func_00160B00(igObject *object, igMetaObject *meta);
void func_00161B00(igAttrList *list, igObject *object);
igResult func_00161CD0(igAttrList *list, igObject *object, s32 arg);
igObject *func_00316140(igAttrSet *set, igMetaObject *meta);
void func_00316EE0(void *node, void *set);
void func_00317000(void *node, igObject *set);
extern igMetaObject *D_00503338;
extern s32 D_004419E0[];
extern s32 D_004419E4[];
void func_00339940(UnkActor2 *actor, s32 flags);
}

/* The game's checked downcast to its blend function (meta D_00503338). */
static inline ssBlendFunctionAttr *UnkBlend_cast(igObject *object) {
    if (object != NULL && func_00160B00(object, D_00503338)) {
        return (ssBlendFunctionAttr *)object;
    }
    return NULL;
}

/* Sets up the actor's attribute set (made on first use): finds or adds its blend function and
 * its material (white diffuse and ambient), then with a blend mode in flags bits 29-30 sets the
 * blend's source and destination from the mode's pair and links the material, else takes the
 * blend function out of the set again (and the set off the node when that empties it). */
void func_00339940(UnkActor2 *actor, s32 flags) {
    if (actor->attrs == NULL) {
        actor->attrs.instantiate(NULL);
        func_00316EE0(actor->unkC4, actor->attrs._ptr);
    }
    igRef<ssBlendFunctionAttr> blend;
    igMetaObject *meta = D_00503338;
    igObject *found = func_00316140(igDynamicCast<igAttrSet>(actor->attrs), meta);
    if (found == NULL) {
        blend.instantiate(NULL);
        func_00161B00(actor->attrs->_attributes, blend);
    } else {
        blend = UnkBlend_cast(found);
    }
    igRef<igMaterialAttr> material;
    igMetaObject *materialMeta = igMaterialAttr::_Meta;
    found = func_00316140(igDynamicCast<igAttrSet>(actor->attrs), materialMeta);
    if (found == NULL) {
        material.instantiate(NULL);
        igVec4f diffuse(1.0f, 1.0f, 1.0f, 1.0f);
        material->vfunc7C(diffuse);
        igVec4f ambient(1.0f, 1.0f, 1.0f, 1.0f);
        material->vfunc84(ambient);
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
                func_0015F5D0(old);
            }
        }
        function->_linkMaterial = link;
    } else {
        func_00161CD0(actor->attrs->_attributes, blend, 0);
        if (actor->attrs->_attributes->_count == 0) {
            func_00317000(actor->unkC4, actor->attrs._ptr);
        }
        func_00214590(actor->unkC4, actor->attrs._ptr);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_00339E10);

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033A190);

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033A450);

s32 func_0033A760(UnkActor2 *actor) {
    UnkClip *clip = &D_004869B0->clips[actor->record];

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
igRef<UnkClipObj337> func_00332D20(UnkClip *clip);
}

/* Makes the actor's remap table: for each of the `count` ids, the index the actor's clip object
 * gives for it (0xFFFF: none). Returns how many ids were found. */
extern "C" s32 func_0033A790(UnkActor2 *actor, s32 *ids, s32 count) {
    s32 found;
    s32 i;

    if (actor->remap != NULL) {
        func_0014F610(actor->remap);
    }
    actor->remap = (u16 *)func_0014F420(count * 2);
    found = 0;
    for (i = 0; i < count; i++) {
        actor->remap[i] = func_00332D20(&D_004869B0->clips[actor->record])->indexOf(ids[i]);
        if (actor->remap[i] != 0xFFFF) {
            found++;
        }
    }
    actor->remapCount = count;
    return found;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033A790);
#endif

s32 func_0033A8F0(UnkActor2 *actor, s32 value) {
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
extern "C" s32 func_0033A910(UnkActor2 *actor, igMatrix44f *out, s32 index) {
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
typedef struct UnkVec4f337 {
    f32 x, y, z, w;
} UnkVec4f337;

extern "C" {
extern UnkCamSlots *D_004877F0;
UnkCamNode *func_002B4AB0(UnkCamSlots *slots, s32 index);
igMatrix44f *func_002B3060(UnkCamNode *cam);
void func_001DD3F0(UnkVec4f337 *out, UnkVec4f337 *in, igMatrix44f *m);
}

/* NonMatching: 1.0f and 2.0f in each other's FPR; see docs/hard-functions.md */
/* Projects the point `pos` + `offset` through camera node `index` (0 when negative) onto the
 * 640x448 screen: out[0] and out[1] are its x and y. */
extern "C" void func_0033AA10(UnkVec4f337 *pos, f32 *out, s32 index, UnkVec4f337 *offset) {
    UnkVec4f337 v;
    UnkCamNode *cam;

    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z;
    v.w = pos->w;
    if (index < 0) {
        index = 0;
    }
    cam = func_002B4AB0(D_004877F0, index);
    v.x += offset->x;
    v.y += offset->y;
    v.z += offset->z;
    v.w += offset->w;
    v.w = 1.0f;
    func_001DD3F0(&v, &v, &cam->matrix);
    func_001DD3F0(&v, &v, func_002B3060(cam));
    out[0] = 640.0f * (1.0f + v.x / v.z) / 2.0f;
    out[1] = 448.0f * (1.0f - v.y / v.z) / 2.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033AA10);
#endif

extern "C" {
void func_0032E9E0(UnkRefArray *array, UnkRefArray *from);
s32 func_0032E8A0(UnkRefArray *array, s32 index, igRef<igObject> value);
}

/* Sets reference `index` of the actor's array, filling the array from its clip's first when it
 * is empty. */
extern "C" s32 func_0033AB80(UnkActor2 *actor, s32 index, igRef<igObject> value) {
    if (actor->unkCC->count == 0) {
        UnkClip *clip = &D_004869B0->clips[actor->record];
        func_0032E9E0(actor->unkCC, clip->refs);
    }
    return func_0032E8A0(actor->unkCC, index, value);
}

extern "C" {
void func_0033E5C0(void *obj);
UnkStageEntry *func_002C4410(void *link);
s32 func_002C4400(void *link);
void func_002C5BD0(UnkStageEntry *entry);
}

/* Copies the current reference of entry `index`'s track into the actor's reference 0, sets the
 * actor's track to that track's time (unk20), runs func_002C5BD0 on the linked entry when its
 * link has flag 2, and pauses the actor's track. */
extern "C" void func_0033AC60(UnkActor2 *actor, s32 index) {
    UnkActor2 *src = (UnkActor2 *)D_004869B0->entries[index];

    func_0033AB80(actor, 0, src->unkCC->data[src->unkCC->unk28]);
    actor->unkCC->unk20(0, src->unkCC->getTime(), 0.0f);
    if (func_002C4410(actor->pad120) && (func_002C4400(func_002C4410(actor->pad120)->unk120) & 2)) {
        func_002C5BD0(func_002C4410(actor->pad120));
    }
    actor->unkCC->pause();
}

extern "C" {
int func_00214250(igGroup *group, igNode *child);
void func_002001D0(void *list, igObject *object);
}

/* Makes a bone select for matrix `index` (mapped through the entry's table when it has one)
 * holding `node`, adds it to the entry's object list and returns it; NULL for a negative
 * index. */
extern "C" igRef<igObject> func_0033ADA0(UnkStageEntry *entry, s32 index, igNode *node, u8 id) {
    s32 matrix = entry->unk100 != NULL ? entry->unk100[index] : index;

    if (matrix >= 0) {
        igRef<igModelViewMatrixBoneSelect> select(igModelViewMatrixBoneSelect::instantiateFromPool(NULL),
                                                  igTakeReference());

        select->_matrixIndex = matrix;
        func_00214250(select, node);
        func_002001D0(entry->unkB4->unk2C, select);
        return (igModelViewMatrixBoneSelect *)select;
    }
    return NULL;
}

extern "C" {
s32 func_0033AEB0(UnkActor2 *actor, UnkActorPart *part);
}

/* Detaches a part: counts down the wait of each clip it keys (flag 0x800 once it reaches 0),
 * then removes it from the scene's group. */
extern "C" s32 func_0033AEB0(UnkActor2 *actor, UnkActorPart *part) {
    s32 i;
    s32 offset;
    u32 index;

    if (part != NULL) {
        for (i = 0, offset = 0; i < part->getKeyCount(); offset += 4, i++) {
            index = func_002AC750(D_004869B0, *(s32 *)(part->keys->getData() + offset));
            if (index < 320) {
                UnkClip *clip = &D_004869B0->clips[index];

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

s32 func_0033AFB0(UnkActor2 *actor) {
    if (actor->counter != NULL) {
        func_00335580(actor->counter, 1);
        if ((actor->counter->unk58 | actor->counter->unk5C) == 0) {
            func_00335150(actor->counter, 1);
            actor->counter = NULL;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033B010);

class UnkAnimTarget337 : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual void vfunc64();
    virtual void vfunc68();
    virtual void vfunc6C();
    virtual void vfunc70();
    virtual void vfunc74();
    virtual void vfunc78();
    virtual void vfunc7C(void *value);
};

typedef struct UnkAnim337 {
    /* 0x00 */ char pad00[0x20];
    /* 0x20 */ f32 value[4];
    /* 0x30 */ UnkAnimTarget337 *target;
} UnkAnim337;

typedef struct UnkVec4f337b {
    f32 x, y, z, w;
} UnkVec4f337b;

extern "C" {
UnkCounter *func_00334EB0(void *mem, void *arg1, igObject **objects);
void func_00335300(UnkCounter *counter, s32 arg1, UnkVec4f337b *a, UnkVec4f337b *b, UnkVec4f337b *c);
void func_002B61D0(void *value, void *target, s32 arg2, s32 kind, s32 arg4);
s32 func_0033B6F0(UnkActor2 *actor, void *target, s32 time, s32 mode);
}

#ifdef NON_MATCHING
/* NonMatching: the red conversion takes f1 where the game converts in f0; see docs/hard-functions.md */
/* func_0033B6F0's colour twin: starts the actor's counter (made on first use) towards the
 * colour `rgba` (red, green and blue over 255, alpha over 128) over `time`. */
extern "C" s32 func_0033B490(UnkActor2 *actor, u8 *rgba, s32 time, s32 mode) {
    UnkAnim337 *anim;
    void *mem;
    UnkVec4f337b color;

    if (actor->counter == NULL) {
        if (actor->unkFA < 0) {
            mem = func_0014F420(0x60);
            if (mem != NULL) {
                mem = func_00334EB0(mem, actor->unkC4, actor->unkD4);
            }
            actor->counter = (UnkCounter *)mem;
        } else {
            mem = func_0014F420(0x60);
            if (mem != NULL) {
                mem = func_00334EB0(mem, actor->unkC4, NULL);
            }
            actor->counter = (UnkCounter *)mem;
        }
    }
    if (actor->counter->unk5C == 0) {
        UnkVec4f337b a;
        UnkVec4f337b c;
        UnkVec4f337b b;

        a.x = 0.0f;
        a.y = 0.0f;
        a.z = -1.0f;
        a.w = 1.0f;
        UnkCounter *counter = actor->counter;
        b.x = 0.0f;
        c.x = 0.0f;
        b.y = 0.0f;
        c.y = 0.0f;
        b.z = 0.0f;
        c.z = 0.0f;
        b.w = 1.0f;
        c.w = 1.0f;
        func_00335300(counter, 1, &a, &b, &c);
    }
    color.x = (u32)rgba[0] / 255.0f;
    color.y = (u32)rgba[1] / 255.0f;
    color.z = (u32)rgba[2] / 255.0f;
    color.w = (u32)rgba[3] / 128.0f;
    anim = (UnkAnim337 *)actor->counter->unk5C;
    func_002B61D0(anim->value, &color, time, 10, mode);
    if (time == 0) {
        anim->target->vfunc7C(anim->value);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033B490);
#endif

/* Starts the actor's counter (made on first use, from unkC4 and, with no clip set, the
 * objects at unkD4) towards `target` over `time`; with no time the target is applied at once. */
s32 func_0033B6F0(UnkActor2 *actor, void *target, s32 time, s32 mode) {
    UnkAnim337 *anim;
    void *mem;

    if (actor->counter == NULL) {
        if (actor->unkFA < 0) {
            mem = func_0014F420(0x60);
            if (mem != NULL) {
                mem = func_00334EB0(mem, actor->unkC4, actor->unkD4);
            }
            actor->counter = (UnkCounter *)mem;
        } else {
            mem = func_0014F420(0x60);
            if (mem != NULL) {
                mem = func_00334EB0(mem, actor->unkC4, NULL);
            }
            actor->counter = (UnkCounter *)mem;
        }
    }
    if (actor->counter->unk5C == 0) {
        UnkVec4f337b a;
        UnkVec4f337b c;
        UnkVec4f337b b;

        a.x = 0.0f;
        a.y = 0.0f;
        a.z = -1.0f;
        a.w = 1.0f;
        UnkCounter *counter = actor->counter;
        b.x = 0.0f;
        c.x = 0.0f;
        b.y = 0.0f;
        c.y = 0.0f;
        b.z = 0.0f;
        c.z = 0.0f;
        b.w = 1.0f;
        c.w = 1.0f;
        func_00335300(counter, 1, &a, &b, &c);
    }
    anim = (UnkAnim337 *)actor->counter->unk5C;
    func_002B61D0(anim->value, target, time, 10, mode);
    if (time == 0) {
        anim->target->vfunc7C(anim->value);
    }
    return 0;
}

#ifdef NON_MATCHING
/* NonMatching: colouring only, the game has `has` in v1 and the count in v0; see docs/hard-functions.md */
/* Two int lists (game_3239B0's func_00324FF0 makes them); unk4 is the first one's count. */
typedef struct UnkLists337 {
    /* 0x0 */ void *unk0;
    /* 0x4 */ s32 unk4;
} UnkLists337;

extern "C" {
UnkLists337 *func_00325020(UnkLists337 *lists, s32 flags);
}

/* Makes the actor's lists from its scene (or unkC0 without one); if they hold anything the
 * actor gets flag 0x40000000 (func_00339940), else they are freed again. */
extern "C" void func_0033B840(UnkActor2 *actor) {
    void *mem = func_0014F420(0x20);
    UnkLists337 *lists = (UnkLists337 *)mem;

    if (mem != NULL) {
        lists = (UnkLists337 *)func_00324FF0(mem, actor->scene ? (void *)actor->scene : actor->unkC0);
    }
    actor->lists = lists;
    bool has = actor->lists->unk4 ? 1 : 0;
    if (has) {
        func_00339940(actor, 0x40000000);
    } else {
        func_00325020(actor->lists, 1);
        actor->lists = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033B840);
#endif

/* A light of the game's light set at D_004869B8 (game_3239B0's UnkLight, view). */
typedef struct UnkLight337 {
    /* 0x00 */ char pad00[0x28];
    /* 0x28 */ u32 flags;
    /* 0x2C */ char pad2C[0x18];
    /* 0x44 */ u16 unk44;
} UnkLight337;

typedef struct UnkLightSet337 {
    /* 0x000 */ UnkLight337 *lights[64];
} UnkLightSet337;

extern "C" {
extern UnkLightSet337 *D_004869B8;
s32 func_00325CF0(UnkLightSet337 *set);
s32 func_003260A0(UnkLightSet337 *set, s32 index, igLightAttr *light, igLightStateAttr *state);
s32 func_00326140(UnkLightSet337 *set, s32 index);
}

/* Misses on the loop entry (docs/hard-functions.md). */
#ifdef NON_MATCHING

/* Scene walk callback: for an igLightStateSet, adds each of its light enables to the game's light
 * set and tags the new light with `arg`. */
igObject *func_0033B8E0(igObject *node, u16 arg) {
    if (node->hasMeta(igLightStateSet::_Meta)) {
        igLightStateSet *set = (igLightStateSet *)node;
        s32 i;
        for (i = 0; i < set->_lightEnables->_count; i++) {
            igLightStateAttr *enable = ((igLightStateAttr **)set->_lightEnables->_data)[i];
            s32 index = func_00325CF0(D_004869B8);
            func_003260A0(D_004869B8, index, enable->_light, enable);
            D_004869B8->lights[index]->unk44 = arg;
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033B8E0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033B9D0);

/* Misses on the order of the argument loads (docs/hard-functions.md). */
#ifdef NON_MATCHING
void func_0033BB80(UnkActor2 *actor) {
    if (!func_00318890(0x443)) {
        func_003174C0(actor->unkC0, _Meta__15igLightStateSet, func_0033B8E0, actor->unkF6);
        func_003174C0(actor->unkC0, _Meta__10igLightSet, func_0033B9D0, actor->unkF6);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033BB80);
#endif

/* Removes from the game's light set every light of kind bit 2 tagged with the actor's unkF6. */
extern "C" void func_0033BBF0(UnkActor2 *actor) {
    s32 i;

    if (!func_00318890(0x443)) {
        for (i = 0; i < 64; i++) {
            UnkLight337 *light = D_004869B8->lights[i];
            if (light != NULL && (light->flags & 4) && light->unk44 == actor->unkF6) {
                func_00326140(D_004869B8, i);
            }
        }
    }
}

UnkEntryRef *func_0033BC90(UnkEntryRef *ref, s32 index) {
    UnkStageEntry *entry = D_004869B0->entries[index];

    ref->entry = entry;
    ref->index = index;
    ref->record = entry->clip;
    ref->unk14 = 0;
    return ref;
}

extern "C" void *func_0033BCC0(void *obj, s32 flags) {
    if (obj) {
        if ((s16)flags > 0) {
            func_0014F780(obj);
        }
    }
    return obj;
}

void func_0033BD10(UnkRequest *request) {
    request->active = 1;
    request->self = request;
    D_004869B0->renderer->vfunc60(&request->active, 1);
}

/* An object a request may own (view): two references, then two parts with their own deleting
 * destructors; its base part is destroyed by func_00335A00. */
typedef struct UnkOwned33B {
    /* 0x000 */ char pad000[0x13C];
    /* 0x13C */ igRef<igObject> ref13C;
    /* 0x140 */ igRef<igObject> ref140;
    /* 0x144 */ void *unk144; /* func_002AF2D0 */
    /* 0x148 */ char pad148[0x24];
    /* 0x16C */ void *unk16C; /* __dt__10UnkIntListFv */
} UnkOwned33B;

/* A request that owns an object (flag 0x800). */
typedef struct UnkOwnerReq {
    /* 0x00 */ UnkOwned33B *obj;
    /* 0x04 */ char pad04[0x10];
    /* 0x14 */ u32 flags;
} UnkOwnerReq;

extern "C" {
void func_002AF2D0(void *p, s32 flags);
void __dt__10UnkIntListFv(void *p, s32 flags);
void *func_00335A00(void *p, s32 flags);
s32 func_0033BD50(UnkOwnerReq *req);
}

/* Destroys the owned object when flag 0x800 is set: its two parts, its references and its base
 * (func_00335A00), then frees it and clears flags 0x400 and 0x800. */
s32 func_0033BD50(UnkOwnerReq *req) {
    UnkOwned33B *obj = req->obj;

    if (req->flags & 0x800) {
        if (obj->unk144 != NULL) {
            func_002AF2D0(obj->unk144, 1);
        }
        if (obj->unk16C != NULL) {
            __dt__10UnkIntListFv(obj->unk16C, 1);
        }
        if (obj != NULL) {
            obj->ref140.~igRef();
            obj->ref13C.~igRef();
            func_00335A00(obj, 0);
            func_0014F780(obj);
        }
        req->flags &= ~0xC00;
        return 1;
    }
    return 0;
}

/* A job the loader thread runs for the stage (func_0033BE70; view). */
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
extern void *D_00486520;
void *func_001689F0(void *core, const char *name);
void func_00324890(void *p, s32 slot);
void func_003339E0(s32 *out, void *data);
void func_00335D50(s32 value);
void func_00336380(UnkStageEntry *entry);
void func_0033C050(void);
void func_0033BE70(igResult *status, UnkStageJob *job);
}

/* The stage's loader-thread job callback (func_002AB7A0 installs it): runs one job with the
 * stage marked busy (unk7618), then sets *status to D_0042B270 (D_0042B278 with no job). */
void func_0033BE70(igResult *status, UnkStageJob *job) {
    if (job == NULL) {
        func_0033C050();
        status->_code = D_0042B278._code;
        return;
    }
    D_004869B0->unk7618 = 1;
    switch (job->type) {
    case 0: {
        UnkStageEntry *entry = (UnkStageEntry *)job->data;

        func_00336380(entry);
        entry->flags |= 2;
        entry->flags |= 0x10;
        break;
    }
    case 1: {
        UnkSlotJob *slot = (UnkSlotJob *)job->data;
        s32 id = slot->unk00;

        D_004869B0->entries[slot->slot] = NULL;
        func_00335D50(id);
        if (D_00486520 != NULL) {
            func_00324890(D_00486520, slot->slot);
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

        func_003339E0(&result, job->data);
        break;
    }
    case 4: {
        UnkFileJob *file = (UnkFileJob *)job->data;
        igObject *old;

        old = file->ref8;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                func_0015F5D0(old);
            }
        }
        file->ref8 = NULL;
        old = file->ref4;
        if (old != NULL) {
            old->_refCount--;
            if ((old->_refCount & 0x7FFFFF) == 0) {
                func_0015F5D0(old);
            }
        }
        file->ref4 = NULL;
        file->flags |= 0x40;
        break;
    }
    }
    D_004869B0->unk7618 = 0;
    func_0033C050();
    status->_code = D_0042B270._code;
}

/* Calls slot 0xDC of the calling thread's igThread. */
extern "C" void func_0033C050(void) {
    D_00470B30->vfunc54()->vfuncDC();
}

#ifdef NON_MATCHING
extern "C" {
extern void *_Meta__14igSimpleShader;
void *func_0014F490(u32 size, s32 arg1);
s32 func_003170D0(void *list, void *meta, void *callback, void *arg);
void *func_00318740(void *arg0, s32 *count);
igObject *func_00318760(igObject *object, UnkBuffers *buffers);
}

/* NonMatching: two argument moves swap at the first call; see docs/hard-functions.md */
/* Fills the shader buffers from the igSimpleShaders under `list`: counts them
 * (func_00318740), then allocates the two tables and collects them (func_00318760). */
void func_0033C090(UnkBuffers *buffers, void *list) {
    buffers->unkC = 0;
    buffers->count = 0;
    buffers->data0 = NULL;
    buffers->data4 = NULL;
    func_003170D0(list, _Meta__14igSimpleShader, (void *)func_00318740, &buffers->count);
    if (buffers->count > 0) {
        buffers->data0 = func_0014F490(buffers->count * 4, 1);
        buffers->data4 = func_0014F490(buffers->count * 4, 1);
        func_003170D0(list, _Meta__14igSimpleShader, (void *)func_00318760, buffers);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033C090);
#endif

void func_0033C130(UnkBuffers *buffers) {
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
void func_0033C190(UnkShaderList337 *buffers, igObject *obj);
}

/* Adds `obj` to the shader buffers at slot unkC, with its _isTransparent byte beside it. */
void func_0033C190(UnkShaderList337 *buffers, igObject *obj) {
    igMetaField *field = func_0015DB50(obj->getMeta(), D_00459180);

    buffers->objects[buffers->used] = obj;
    buffers->transparent[buffers->used] = *(u8 *)((u32)obj + field->_offset);
}

#ifdef NON_MATCHING
/* NonMatching: the loop offset's start and one addu order, as func_0033C2C0; see docs/hard-functions.md */
/* Sets each collected shader's _isTransparent byte to whether `transparent` is set. */
extern "C" void func_0033C210(UnkShaderList337 *buffers, s32 transparent) {
    s32 i;

    for (i = 0; i < buffers->count; i++) {
        igMetaField *field = func_0015DB50(buffers->objects[i]->getMeta(), D_00459180);

        *(u8 *)((u32)buffers->objects[i] + field->_offset) = transparent != 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033C210);
#endif

#ifdef NON_MATCHING
/* NonMatching: the loop offset's start and one addu order; see docs/hard-functions.md */
/* Puts back each collected shader's _isTransparent byte from the saved table. */
extern "C" void func_0033C2C0(UnkShaderList337 *buffers) {
    s32 i;

    for (i = 0; i < buffers->count; i++) {
        igMetaField *field = func_0015DB50(buffers->objects[i]->getMeta(), D_00459180);

        *(u8 *)((u32)buffers->objects[i] + field->_offset) = buffers->transparent[i] != 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033C2C0);
#endif

extern "C" void func_0033C370(void) {
}

/* Deletes the singleton at D_005032D0. */
extern "C" void func_0033C3D0(void) {
    if (D_005032D0 != NULL) {
        delete D_005032D0;
    }
    D_005032D0 = NULL;
}

/* Creates the singleton at D_005032D0 (`new`, written out with its calls) if there is none. */
void func_0033C380(void) {
    UnkSingleton *p;

    if (D_005032D0 == NULL) {
        p = (UnkSingleton *)func_0014F420(sizeof(UnkSingleton));
        if (p != NULL) {
            p = func_0033C4A0(p);
        }
        D_005032D0 = p;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033C4A0);

void *func_0033C5C0(void *obj) {
    func_0033E5C0(obj);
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
extern "C" s32 func_0033C5F0(u8 *pixels, s32 bits, s32 pitch, UnkRectI337 *rect) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033C5F0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033C690);

INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033CB00);

/* UnkTexSlot seen whole (0x28 bytes, view): the image and two more references held as igRef. */
typedef struct UnkTexBinding {
    /* 0x00 */ u32 flags; /* bit 0: kept */
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 rect[4];
    /* 0x10 */ igRef<igObject> image;
    /* 0x14 */ s32 texture;
    /* 0x18 */ igRef<igObject> ref18;
    /* 0x1C */ igRef<igObject> ref1C;
    /* 0x20 */ s32 index20;
    /* 0x24 */ s32 unk24;
} UnkTexBinding;

extern "C" s32 func_0033CFC0(UnkTexBinding *binding);

/* The deleting destructor of a binding written out: counts it down (func_0033CFC0), releases its
 * three references and frees it when flags > 0. */
extern "C" UnkTexBinding *func_0033CB50(UnkTexBinding *binding, s16 flags) {
    if (binding != NULL) {
        func_0033CFC0(binding);
        binding->ref1C.~igRef();
        binding->ref18.~igRef();
        binding->image.~igRef();
        if (flags > 0) {
            func_0014F780(binding);
        }
    }
    return binding;
}

/* Clears a binding unless bit 0 of its flags keeps it, releasing its three references. */
extern "C" void func_0033CC70(UnkTexBinding *binding) {
    if (!(binding->flags & 1)) {
        binding->unk4 = 0;
        binding->rect[0] = 0;
        binding->rect[1] = 0;
        binding->rect[2] = 0;
        binding->rect[3] = 0;
        binding->image = NULL;
        binding->texture = -1;
        binding->ref18 = NULL;
        binding->ref1C = NULL;
        binding->index20 = -1;
        binding->unk24 = 0;
    }
}

extern "C" {
void *func_00319600(void *set, s32 index);
}

extern "C" void func_0033CD70(UnkTexSlot *slot, igImage *source, UnkRectF *rect) {
    void *pool;
    igImage *old;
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
    slot->w = rect->unk8 - rect->unkC;
    slot->h = rect->unk0 - rect->unk4;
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
    pool = func_00319600(D_004FE0B8, -2);
    old = slot->image;
    if (old != NULL) {
        old->_refCount--;
        if ((old->_refCount & 0x7FFFFF) == 0) {
            func_0015F5D0(old);
        }
    }
    slot->image = igImage::instantiateFromPool((igMemoryPool *)pool);
    slot->image->vfunc70(source->_pfmt);
    slot->image->vfunc58(source, (s32)rect->unkC, (s32)rect->unk4, slot->w, slot->h);
    width = slot->image->_px;
    height = slot->image->_py;
    format = slot->image->_pfmt;
    slot->texture = D_00486518->context->createTexture(width, height, format, 0, 0);
    image = slot->image;
    texture = slot->texture;
    D_00486518->context->loadTexture(texture, image);
    context = D_00486518->context;
    context->vfunc21C(slot->texture, 0);
    context->vfunc224(slot->texture, 0);
    context->vfunc214(slot->texture, 0, 0);
}

extern "C" {
void func_0033D360(void);
void func_0033D660(UnkTexBinding *binding);
}

/* Counts down a kept binding; at 0 frees its texture and image, drops the keep bit and clears it
 * (func_0033CC70). 0 while it is still counting, else 1. */
extern "C" s32 func_0033CFC0(UnkTexBinding *binding) {
    if (!(binding->flags & 1)) {
        return 1;
    }
    binding->unk4--;
    if (binding->unk4 > 0) {
        return 0;
    }
    func_0033D360();
    func_0033D660(binding);
    if (binding->texture >= 0) {
        D_00486518->context->freeTexture(binding->texture);
    }
    if (binding->image != NULL) {
        binding->image = NULL;
    }
    binding->flags &= ~1;
    func_0033CC70(binding);
    return 1;
}

extern "C" {
void func_0033D0B0(struct UnkClutSet337 *set, igRef<igObjectList> cluts, u16 count);
}

#ifdef NON_MATCHING
/* A CLUT set (game_33D360's UnkClutSet33D, with the bit depth at 0x0E). */
typedef struct UnkClutSet337 {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ u16 count;
    /* 0x0A */ char pad0A[4];
    /* 0x0E */ u16 bpp;
    /* 0x10 */ char pad10[8];
    /* 0x18 */ igObject *ref18; /* the current CLUT */
    /* 0x1C */ igObjectList *ref1C; /* the CLUTs */
    /* 0x20 */ s32 unk20; /* the current CLUT's handle */
    /* 0x24 */ s32 *handles;
} UnkClutSet337;

extern "C" {
igObject *func_001B3BE0(igPsx2VisualContext *context, s32 size, s32 arg2);
void func_001B3E20(igPsx2VisualContext *context, s32 handle, igClut *clut);
}

/* Sets the CLUT set up from `cluts` when flag bit 0 is set and bits 1-2 are clear: marks it
 * (bit 1), holds the list and takes its first CLUT as current, then makes a context handle for
 * each CLUT (16 or 256 entries by the bit depth) and loads the CLUT into it. */
extern "C" void func_0033D0B0(UnkClutSet337 *set, igRef<igObjectList> cluts, u16 count) {
    u32 flags = set->flags;

    if ((flags & 1) && !(flags & 6)) {
        igObject *object;
        igClut *cast;
        igObject *old;
        igObjectList *list;
        igPsx2VisualContext *psx2;
        igVisualContext *current;
        s32 i;

        set->flags = flags | 2;
        set->count = count;
        list = cluts;
        if (list != NULL) {
            igRef<igObject>::addRef(list);
        }
        old = set->ref1C;
        if (old != NULL) {
            igRef<igObject>::release(old);
        }
        set->ref1C = list;
        object = ((igObject **)set->ref1C->_data)[0];
        if (object != NULL && func_00160B00(object, igClut::_Meta)) {
            cast = (igClut *)object;
        } else {
            cast = NULL;
        }
        if (cast != NULL) {
            igRef<igObject>::addRef(cast);
        }
        old = set->ref18;
        if (old != NULL) {
            igRef<igObject>::release(old);
        }
        set->ref18 = cast;
        set->handles = (s32 *)func_0014F490(set->count * 4, 1);
        current = D_00486518->context;
        if (current != NULL && func_00160B00(current, igPsx2VisualContext::_Meta)) {
            psx2 = (igPsx2VisualContext *)current;
        } else {
            psx2 = NULL;
        }
        igRef<igPsx2VisualContext> context = psx2;
        for (i = 0; i < set->count; i++) {
            igObject *clut;

            if (set->bpp == 4) {
                set->handles[i] = (s32)func_001B3BE0(context, 0x10, 0);
            } else {
                set->handles[i] = (s32)func_001B3BE0(context, 0x100, 1);
            }
            clut = ((igObject **)set->ref1C->_data)[i];
            if (clut == NULL || !func_00160B00(clut, igClut::_Meta)) {
                clut = NULL;
            }
            func_001B3E20(context, set->handles[i], (igClut *)clut);
        }
        set->unk20 = set->handles[0];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_337FF0", func_0033D0B0);
#endif
