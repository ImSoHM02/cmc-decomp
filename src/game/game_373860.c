/* The animation side of g_anim2d, the 2D animations of game_36EB00: creating, copying and
 * freeing its 32 animations, each frame's key stream, the instances keys act on, resource
 * groups, sort keys and drawing. From actor_set_flags on it holds small actor and board helpers
 * (flags, stage entry sync, cell positions, alpha, clip slots). */
#include "common.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/orient.h"
#include "string.h"
#include "game/layer2d.h"
#include "game/board.h"
#include "game/battle.h"
extern "C" {
void anim2d_key_array_grow(u32 ***keys, u32 *count, u32 newCount);
}
/* An instance of an animation (view of game_36EB00's Anim2DInst): flags bit 0 in use, bit 1
 * linked; its object is `kind` (0: a g_layer2d unit, 1: an image2d object of g_image2d_bank,
 * 2: an animation of g_anim2d) number `index`. */
typedef struct Anim2DInst {
    /* 0x0 */ u32 flags;
    /* 0x4 */ u8 kind;
    /* 0x5 */ char pad5[2];
    /* 0x7 */ u8 parentId; /* the id (Anim2DInst 0x05) of the instance it follows */
    /* 0x8 */ u8 group; /* resource group (Anim2D 0x110) it plays, with flags bit 2 */
    /* 0x9 */ char pad9;
    /* 0xA */ u16 index;
    /* 0xC */ f32 time; /* play time in its group (anim2d_step_groups) */
} Anim2DInst;
/* The parent pointer at 0x34 the three kinds of object share (view). */
typedef struct UnkParented {
    /* 0x00 */ char pad00[0x34];
    /* 0x34 */ void *parent;
} UnkParented;
extern "C" u32 anim2d_inst_array_grow(void ***insts, u32 *count, u32 newCount);
typedef struct Anim2DRes {
    /* 0x0 */ char padRec[7];
    /* 0x7 */ u8 flags7;
    /* 0x8 */ u16 unit; /* its g_layer2d unit */
    /* 0xA */ char padRecA[6];
} Anim2DRes;
/* A frame of a resource group: the resource shown (Anim2D 0x100), the record its unit gets
 * (Layer2DUnit 0xBE) and how long it shows. */
typedef struct Anim2DGroupFrame {
    /* 0x0 */ u8 res;
    /* 0x1 */ u8 record;
    /* 0x2 */ char pad2[2];
    /* 0x4 */ f32 length;
} Anim2DGroupFrame;
/* A resource group (Anim2D 0x110, 12 bytes): its frames played in a loop of `length`. */
typedef struct Anim2DGroup {
    /* 0x0 */ f32 length;
    /* 0x4 */ s32 count;
    /* 0x8 */ Anim2DGroupFrame *frames;
} Anim2DGroup;
typedef struct UnkVec4f373 {
    f32 x, y, z, w;
} UnkVec4f373;
typedef struct UnkRefObj {
    /* 0x00 */ char padRef[0x28];
    /* 0x28 */ u16 refs;
} UnkRefObj;
typedef struct UnkRefSlots {
    /* 0x000 */ char padRefSlots[0x74];
    /* 0x074 */ u16 entry; /* the actor's stage entry (UnkActor.entry) */
    /* 0x076 */ char padRefSlots76[0x108 - 0x76];
    /* 0x108 */ UnkRefObj *slots[1];
} UnkRefSlots;
extern "C" void actor_clip_slot_clear(UnkRefSlots *owner, s32 i);
/* An animation of g_anim2d seen through its instance and key arrays, data and camera bytes. */
typedef struct Anim2DLists {
    /* 0x00 */ char padBank[0x38];
    /* 0x38 */ u32 flags; /* 0x20000000: holds a manager object */
    /* 0x3C */ void **insts; /* anim2d_inst_find_id's array */
    /* 0x40 */ u32 **keys; /* bit 0 of each first word */
    /* 0x44 */ u32 instCount;
    /* 0x48 */ u32 keyCount;
    /* 0x4C */ char padBank4C[0x80];
    /* 0xCC */ s32 obj; /* an object of g_battle_mgr, -1 when none */
    /* 0xD0 */ void *unkD0; /* freed with func_0014F610 */
    /* 0xD4 */ char padBankD4[0x11];
    /* 0xE5 */ u8 camCount; /* camera nodes of g_camera_nodes */
    /* 0xE6 */ char padBankE6[0xA];
    /* 0xF0 */ s32 data; /* the animation data (Anim2D.data); 0 when none is loaded */
    /* 0xF4 */ s32 dataPos;
    /* 0xF8 */ u8 *camUsed; /* one byte per camera node */
} Anim2DLists;
extern "C" void *anim2d_inst_find_id(void **insts, u32 count, u8 id);
extern "C" void *anim2d_inst_find_order(void **insts, u32 count, u8 id);
extern "C" void anim2d_update(struct Anim2D *item);
typedef struct Anim2DMgr {
    /* 0x00 */ struct Anim2D *items[32];
    /* 0x80 */ u16 count;
} Anim2DMgr;
extern "C" void func_0014F780(void *p);
extern "C" void store_s32(s32 *slot, s32 value);
extern "C" s32 file_queue_free(s32 handle);
typedef struct UnkKeySlots {
    /* 0x00 */ char padSlots[0x38];
    /* 0x38 */ s32 unitKey;
    /* 0x3C */ char padSlots3C[0x3C];
    /* 0x78 */ s32 imageKey;
} UnkKeySlots;
typedef struct UnkEntryA8 {
    /* 0x00 */ char data[0xA8];
} UnkEntryA8;
typedef struct UnkEntryList {
    /* 0x00 */ char head[0xC];
    /* 0x0C */ UnkEntryA8 entries[1];
} UnkEntryList;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" void anim2d_release(struct Anim2D *item);

/* A transform at the start of an animation and at 0x60 (view): change bits at 0x30, parent at
 * 0x34. xform_reset resets it and anim2d_init then sets z to 318 and clears the parent. */
typedef struct Anim2DXform {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ f32 z;
    /* 0x0C */ char pad0C[0x24];
    /* 0x30 */ u32 flags;
    /* 0x34 */ void *link;
} Anim2DXform;

extern "C" void xform_reset(Anim2DXform *xform);

/* An animation of g_anim2d (view, as game_36EB00's Anim2D): flags at 0x38. Deleted with
 * anim2d_release as its destructor and func_0014F780 as its operator delete. */
typedef struct Anim2D {
    ~Anim2D() { anim2d_release(this); }
    static void operator delete(void *p) { func_0014F780(p); }

    /* 0x00 */ Anim2DXform xform;
    /* 0x38 */ u32 flags;
    /* 0x3C */ void **insts; /* sorted with anim2d_inst_compare_id while flags bit 11 is set */
    /* 0x40 */ void **keys; /* Anim2DLists.keys */
    /* 0x44 */ u32 instCount;
    /* 0x48 */ u32 keyCount;
    /* 0x4C */ s32 time;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ Anim2DXform xform60;
    /* 0x98 */ s32 layer; /* set by anim2d_set_layer only while flags bit 0 is set */
    /* 0x9C */ s32 sortKey;
    /* 0xA0 */ f32 speed;
    /* 0xA4 */ u8 color[4]; /* 0xCD, 0xCD, 0xCD, 0x80 from anim2d_mgr_alloc */
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ s32 listNode; /* set with store_s32 */
    /* 0xB4 */ char padB4[4];
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ struct Anim2D *ownerBC;
    /* 0xC0 */ f32 unkC0;
    /* 0xC4 */ f32 unkC4;
    /* 0xC8 */ f32 unkC8;
    /* 0xCC */ s32 unkCC;
    /* 0xD0 */ s32 unkD0;
    /* 0xD4 */ s32 unkD4;
    /* 0xD8 */ s32 unkD8;
    /* 0xDC */ s32 dataId;
    /* 0xE0 */ char padE0[4];
    /* 0xE4 */ u8 rate;
    /* 0xE5 */ u8 camCount;
    /* 0xE6 */ u16 unkE6;
    /* 0xE8 */ u16 unkE8;
    /* 0xEA */ char padEA[2];
    /* 0xEC */ u32 dataSize;
    /* 0xF0 */ void *data;
    /* 0xF4 */ s32 dataPos;
    /* 0xF8 */ u8 *camUsed; /* one byte per camera node of g_camera_nodes */
    /* 0xFC */ s32 resCount;
    /* 0x100 */ struct Anim2DRes *res;
    /* 0x104 */ s32 subCount;
    /* 0x108 */ void *subs;
    /* 0x10C */ s32 groupCount;
    /* 0x110 */ struct Anim2DGroup *groups;
    /* 0x114 */ char unk114[2];
    /* 0x116 */ char pad116[2];
} Anim2D;

typedef struct UnkShort3 {
    s16 x, y, z;
} UnkShort3;

typedef struct UnkVec3 {
    f32 x, y, z;
} UnkVec3;

extern "C" {

extern s32 g_file_queue;

void qsort(void *base, u32 count, u32 size, s32 (*compare)(const void *, const void *));
UnkShort3 cell_pos_from_world(f32 x, f32 z);
void board_cell_pos(UnkVec3 *out, Board *board, s32 x, s32 y);
UnkVec4f373 *xform_get_angles(UnkTransform *pose);
s32 anim2d_res_create_2d(Anim2DRes *rec, s32 a, s32 b);
s32 anim2d_inst_compare_id(const void *a, const void *b);
void anim2d_link_insts(Anim2D *item);
void anim2d_release(Anim2D *item);
void anim2d_step_keys(Anim2D *item);
void anim2d_step_groups(Anim2D *item);
void func_00375A80(Anim2D *item);
void func_00339E10(void *entry);
void func_0033A190(void *entry, s32 alpha, s32 arg2, s32 arg3);
void func_00373860(Anim2D *item, s32 on);
s32 func_00377660(void);
void actor_set_flags(UnkActor *actor, u32 mask, s32 mode);
void board_cell_from_pos(UnkShort3 *out, UnkVec3 *pos);
void func_001DD370(igVec4f *out, const igVec4f *in, igMatrix44f *m);
void xform_get_rotation_matrix(UnkActor *actor, igMatrix44f *m);
void actor_set_alpha(UnkActor *actor, s32 alpha, s32 arg2, s32 arg3);
void func_00377CB0(UnkActor *actor);
s32 file_queue_alloc_buffer(s32 handle, s32 mask, s32 arg2);

}

/* Sets (on != 0) or clears flag 2 of the animation; script_op_anim2d_enable's body. What
 * flag 2 does is not known yet. */
void func_00373860(Anim2D *item, s32 on) {
    if (on) {
        item->flags |= 2;
    } else {
        item->flags &= ~2;
    }
}

/* Sets the scene list the animation is drawn in (0x98, anim2d_mgr_queue_draw), while it is active. */
extern "C" void anim2d_set_layer(Anim2D *item, s32 value) {
    if (item->flags & 1) {
        item->layer = value;
    }
}

/* Sets the animation's sort key (0x9C) and stores it in the object of each active instance:
 * a g_layer2d unit's key (layer2d_unit_set_key), an image2d object's key (image2d_set_key) or, for a
 * nested animation, through this function again. */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_set_sort_key);

/* Returns item i of an item table (g_anim2d's items). */
extern "C" s32 anim2d_mgr_at(s32 *table, s32 i) {
    return table[i];
}

/* Stores an image2d object's sort key (0x78) through store_s32. */
extern "C" void image2d_set_key(UnkKeySlots *obj, s32 value) {
    store_s32(&obj->imageKey, value);
}

/* Returns entry i of g_image2d_bank's image2d objects. */
extern "C" UnkEntryA8 *image2d_at(UnkEntryList *list, s32 i) {
    return &list->entries[i];
}

/* Stores a g_layer2d unit's sort key (0x38) through store_s32. */
extern "C" void layer2d_unit_set_key(UnkKeySlots *obj, s32 value) {
    store_s32(&obj->unitKey, value);
}

/* Returns unit i of a unit table (g_layer2d's units). */
extern "C" s32 layer2d_unit_at(s32 *table, s32 i) {
    return table[i];
}

/* An animation's flags (view): the high half is set (mode > 0), cleared (mode 0) or replaced
 * (mode < 0) from `bits`; 0x1000000 and 0x2000000 are passed on to xform_mirror_x and
 * xform_mirror_y, and either of them marks 0x30 bits 0-1. */
typedef struct UnkKeyFlags373 {
    /* 0x00 */ char pad00[0x30];
    /* 0x30 */ u32 dirty;
    /* 0x34 */ char pad34[4];
    /* 0x38 */ u32 flags;
} UnkKeyFlags373;

extern "C" void xform_mirror_x(UnkKeyFlags373 *obj, u32 on);
extern "C" void xform_mirror_y(UnkKeyFlags373 *obj, u32 on);

/* Sets (mode > 0), clears (mode 0) or replaces (mode < 0) the high half of an active
 * animation's flags from `bits`, and passes bits 24 and 25 on to its transform. */
extern "C" void anim2d_set_flags(UnkKeyFlags373 *obj, u32 bits, s32 mode) {
    if (!(obj->flags & 1)) {
        return;
    }
    if (mode < 0) {
        obj->flags = (obj->flags & 0xFFFF) | (bits & 0xFFFF0000);
    } else if (mode != 0) {
        obj->flags |= (bits & 0xFFFF0000);
    } else {
        obj->flags &= (~bits | 0xFFFF);
    }
    if (bits & 0x1000000) {
        xform_mirror_x(obj, obj->flags & 0x1000000);
    }
    if (bits & 0x2000000) {
        xform_mirror_y(obj, obj->flags & 0x2000000);
    }
    if (bits & 0x3000000) {
        obj->dirty |= 3;
    }
}

/* Resets a transform (xform_reset) at z 318 with no link. */
static inline void UnkKeyXform_reset(Anim2DXform *xform) {
    xform_reset(xform);
    xform->z = 318.0f;
    xform->link = NULL;
}

/* Sets an animation up unless it is in use (flags bit 0): its fields cleared, the transform at
 * 0x60 parented to the animation, grey colour, the list node at 0xB0 cleared and its own
 * transform reset. */
extern "C" void anim2d_init(Anim2D *item) {
    if (!(item->flags & 1)) {
        item->flags = 0;
        item->insts = NULL;
        item->keys = 0;
        item->instCount = 0;
        item->keyCount = 0;
        item->time = 0;
        item->unk50 = 0;
        item->unk54 = 0.0f;
        item->unk58 = 0;
        item->unk5C = 0;
        UnkKeyXform_reset(&item->xform60);
        item->xform60.link = item;
        item->layer = 0;
        item->sortKey = -1;
        item->speed = 1.0f;
        item->unkC0 = -1.0f;
        item->unkC4 = -1.0f;
        item->unkC8 = -1.0f;
        item->unkCC = -1;
        item->unkD0 = 0;
        item->unkD4 = 0;
        item->unkD8 = 0;
        item->dataId = 0;
        item->rate = 30;
        item->camCount = 0;
        item->unkE6 = 0;
        item->unkE8 = 0;
        item->dataSize = 0;
        item->data = NULL;
        item->dataPos = 0;
        item->camUsed = NULL;
        item->resCount = 0;
        item->res = NULL;
        item->subCount = 0;
        item->subs = 0;
        item->groupCount = 0;
        item->groups = 0;
        item->color[0] = 0xCD;
        item->color[1] = 0xCD;
        item->color[2] = 0xCD;
        item->color[3] = 0x80;
        item->unkA8 = 0;
        item->unkAC = 0;
        item->unkB8 = 5;
        item->ownerBC = item;
        item->listNode = -1;
        store_s32(&item->listNode, -1);
        memset(item->unk114, 0, 2);
        UnkKeyXform_reset(&item->xform);
    }
}

/* Loads animation data id *id into an unused item: allocates and fills its data, its resource,
 * sub-animation and group arrays (anim2d_res_construct, func_00370EC0). Only the outline is
 * read from the assembly. */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_load);

extern "C" void *operator_new(u32 size);

/* Makes item a copy of src: releases what it holds first (flags bit 0), then copies the key,
 * its data block and byte table into fresh allocations, and the fields around them. */
extern "C" void anim2d_copy(Anim2D *item, Anim2D *src) {
    s32 i;

    if (item->flags & 1) {
        anim2d_release(item);
    }
    item->flags = 0x4001;
    item->dataId = src->dataId;
    item->dataSize = src->dataSize;
    item->data = operator_new(item->dataSize);
    memcpy(item->data, src->data, item->dataSize);
    item->unkE6 = src->unkE6;
    item->unkE8 = src->unkE8;
    item->rate = src->rate;
    item->unk54 = src->unk54;
    item->camCount = src->camCount;
    item->camUsed = (u8 *)operator_new(item->camCount);
    for (i = 0; i < item->camCount; i++) {
        item->camUsed[i] = src->camUsed[i];
    }
    item->resCount = src->resCount;
    item->res = src->res;
    item->subCount = src->subCount;
    item->subs = src->subs;
    item->groupCount = src->groupCount;
}

extern "C" {
void anim2d_free_insts(struct Anim2DLists *anim);
s32 anim2d_release_battle_obj(struct Anim2DLists *anim);
void anim_stop_in_range(u32 start, u32 end);
void anim2d_inst_array_free(void ***insts, u32 *count);
void func_0014F610(void *p);
s32 anim2d_pass_res(Anim2D *item);
void *anim2d_res_delete(void *sound, s32 flags);
void *func_00370EF0(void *buf, s32 flags);
void anim2d_groups_dealloc(void *p);
void anim2d_res_dealloc(void *p);
void func_00100110(void *array, void *(*destructor)(void *, s32), void (*dealloc)(void *), s32 sized);
}

/* The animation's destructor body (~Anim2D): when in use, frees its instances and keys
 * (anim2d_free_insts), its g_battle_mgr object (anim2d_release_battle_obj), its resource arrays unless another
 * item of its data id takes them over (anim2d_pass_res), its data and camera bytes; then sets it
 * up again (anim2d_init). The item itself stays allocated. */
extern "C" void anim2d_release(Anim2D *item) {
    u32 i;

    if (item->flags & 1) {
        anim2d_free_insts((Anim2DLists *)item);
        anim2d_release_battle_obj((Anim2DLists *)item);
        anim_stop_in_range((u32)item, (u32)(item + 1));
        if (!(item->flags & 0x4000) && !anim2d_pass_res(item)) {
            if (item->res) {
                func_00100110(item->res, anim2d_res_delete, anim2d_res_dealloc, 0);
            }
            if (item->subs) {
                func_00100110(item->subs, anim2d_res_delete, anim2d_res_dealloc, 0);
            }
            if (item->groups) {
                func_00100110(item->groups, func_00370EF0, anim2d_groups_dealloc, 0);
            }
        }
        anim2d_inst_array_free(&item->insts, &item->instCount);
        if (item->keys) {
            for (i = 0; i < item->keyCount; i++) {
                if (item->keys[i]) {
                    func_0014F780(item->keys[i]);
                }
            }
            if (item->keys) {
                func_0014F610(item->keys);
            }
            item->keys = 0;
            item->keyCount = 0;
        }
        if (item->data) {
            func_0014F610(item->data);
        }
        if (item->camUsed) {
            func_0014F610(item->camUsed);
        }
        item->flags &= ~1;
    }
    anim2d_init(item);
}

/* The deallocator func_00100110 gets for the group array (0x110). */
extern "C" void anim2d_groups_dealloc(void *p) {
    func_0014F780(p);
}

/* The deallocator func_00100110 gets for the resource arrays (0x100 and 0x108). */
extern "C" void anim2d_res_dealloc(void *p) {
    func_0014F780(p);
}

/* Runs anim2d_res_create_2d on record i of an active item and marks the record (bit 0 of byte 7). */
extern "C" s32 anim2d_res_create_marked(Anim2D *item, s32 i, s32 a, s32 b) {
    Anim2DRes *rec;
    if (!(item->flags & 1)) {
        return 0;
    }
    if (anim2d_res_create_2d(&item->res[i], a, b) == 0) {
        return 0;
    }
    rec = &item->res[i];
    rec->flags7 |= 1;
    return 1;
}

extern "C" s32 anim2d_mgr_find_id_flags(Anim2DMgr *mgr, s32 key, u32 mask);
extern "C" Anim2DMgr *g_anim2d;

/* Hands the item's records over to the other item of its key that has flag 0x4000, which
 * loses the flag; the item takes it. 0 when there is none. */
extern "C" s32 anim2d_pass_res(Anim2D *item) {
    s32 i = anim2d_mgr_find_id_flags(g_anim2d, item->dataId, 0x4000);
    if (i < 0) {
        return 0;
    }
    Anim2D *other = g_anim2d->items[i];
    other->flags &= ~0x4000;
    other->res = item->res;
    other->subs = item->subs;
    other->groups = item->groups;
    item->flags |= 0x4000;
    return 1;
}

#ifdef NON_MATCHING
extern "C" UnkEntryList *g_image2d_bank;
extern "C" void *anim2d_find_inst_id(Anim2DLists *anim, s32 id);
static inline void *inst_object(Anim2DInst *inst) {
    if (!(inst->flags & 1)) {
        return NULL;
    }
    s32 index = inst->index;
    if (index == 0xFFFF) {
        return NULL;
    }
    switch (inst->kind) {
    case 0:
        return g_layer2d->units[index];
    case 1:
        return &g_image2d_bank->entries[index];
    case 2:
        return g_anim2d->items[index];
    default:
        return NULL;
    }
}

static inline void inst_set_parent(Anim2DInst *inst, void *parent) {
    if (!(inst->flags & 1)) {
        return;
    }
    s32 index = inst->index;
    if (index == 0xFFFF) {
        return;
    }
    switch (inst->kind) {
    case 0:
        ((UnkParented *)g_layer2d->units[index])->parent = parent;
        break;
    case 1:
        ((UnkParented *)&g_image2d_bank->entries[index])->parent = parent;
        break;
    case 2:
        ((UnkParented *)g_anim2d->items[index])->parent = parent;
        break;
    }
}

/* Links each linked inst of `item` to the object of the inst it follows (anim2d_find_inst_id by
 * id), or to `item` itself when there is none. */
void anim2d_link_insts(Anim2D *item) {
    u32 i;

    for (i = 0; i < item->instCount; i++) {
        Anim2DInst *inst = (Anim2DInst *)item->insts[i];

        if ((inst->flags & 1) && (inst->flags & 2)) {
            Anim2DInst *lead =
                (Anim2DInst *)anim2d_find_inst_id((Anim2DLists *)item, inst->parentId);

            if (lead != NULL) {
                void *object = inst_object(lead);

                inst_set_parent(inst, object);
            } else {
                inst_set_parent(inst, item);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_link_insts);
#endif

/* One frame of the animation's key stream: advances the play time (0x4C) by the speed, reads
 * the keys due (anim2d_key_read) and runs them on the instances (anim2d_key_step,
 * anim2d_key_run_res, anim2d_key_run_sub). */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_step_keys);

/* Re-sorts the instances by id (anim2d_inst_compare_id) and relinks their parents, when
 * flag 0x800 says they changed. */
extern "C" void anim2d_sort_insts(Anim2D *item) {
    if (item->flags & 0x800 ? 1 : 0) {
        qsort(item->insts, item->instCount, 4, anim2d_inst_compare_id);
        anim2d_link_insts(item);
        item->flags &= ~0x800;
    }
}

/* Plays the resource groups: each instance with flag 4 advances its time (0xC) by g_frame_time,
 * wrapping at the group's length, and shows the member that time falls in on its unit. */
extern "C" f32 g_frame_time;

#ifdef NON_MATCHING
extern "C" void anim2d_step_groups(Anim2D *item) {
    u32 i;
    Anim2DInst *inst;
    Layer2DUnit *unit;
    Anim2DGroup *group;
    Anim2DGroupFrame *frames;
    f32 time;
    s32 frame;

    for (i = 0; i < item->instCount; i++) {
        inst = (Anim2DInst *)item->insts[i];
        if ((inst->flags & 1) && (inst->flags & 4)) {
            unit = g_layer2d->units[inst->index];
            group = &item->groups[inst->group];
            time = g_frame_time + inst->time;
            if (time >= group->length) {
                time -= group->length;
            }
            inst->time = time;
            frames = group->frames;
            if (frames == NULL) {
                frame = -1;
            } else if (group->length <= 0.0f) {
                frame = -1;
            } else {
                while (time >= group->length) {
                    time -= group->length;
                }
                for (frame = 0; frame < group->count - 1; frame++) {
                    if (time < group->frames[frame].length) {
                        break;
                    }
                    time -= group->frames[frame].length;
                }
            }
            unit->model = g_layer2d->units[item->res[frames[frame].res].unit]->model;
            unit->record = group->frames[frame].record;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_step_groups);
#endif

/* In slot mode (flag 0x20000000) keeps the animation's g_battle_mgr object (0xCC) in step with
 * the three instances named at 0xD0 (corners, keys 2-5); the rest is not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00375A80);

/* One frame of an active animation: keys, instance order, groups, then func_00375A80. */
extern "C" void anim2d_update(Anim2D *item) {
    u32 f;

    if (item->flags & 1) {
        f = item->xform.flags;
        item->xform.flags = (f & 3) ? f | 8 : f & ~8;
        item->xform.flags &= ~3;
        anim2d_step_keys(item);
        anim2d_sort_insts(item);
        anim2d_step_groups(item);
        func_00375A80(item);
    }
}

/* Draws an animation queued in a scene list (list type 5): its instances' units and image2d
 * objects in the order func_00376870 sorts them. */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_draw);

/* The texture bytes an animation's objects need (image2d_texture_bytes, anim2d_res_texture_bytes). */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_texture_bytes);

#ifdef NON_MATCHING
/* A record anim2d_draw sorts with func_00376870 (view). */
typedef struct UnkSortRec373 {
    /* 0x0 */ u32 flags;
    /* 0x4 */ char pad4[2];
    /* 0x6 */ u8 key;
} UnkSortRec373;

/* qsort comparator for anim2d_draw: records with flags bit 0 set first, then by the byte at
 * 0x06. 7 diffs, colouring only (docs/hard-functions.md). */
extern "C" s32 func_00376870(const void *a, const void *b) {
    UnkSortRec373 *ra = *(UnkSortRec373 **)a;
    UnkSortRec373 *rb = *(UnkSortRec373 **)b;
    u32 fa = ra->flags & 1;
    u32 fb = rb->flags;

    if (fa && !(fb & 1)) {
        return -1;
    }
    if (!fa && !(fb & 1)) {
        return 0;
    }
    if (!fa && (fb & 1)) {
        return 1;
    }
    if (ra->key < rb->key) {
        return -1;
    }
    return rb->key < ra->key;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376870);
#endif

/* Starts a stopped animation (data position 0) from the beginning (anim2d_rewind). With 0x8000
 * in `bits` it first runs it to the end in load-only mode (flag 0x8000); then it sets `bits`
 * in the flags' high half. */
#ifdef NON_MATCHING
extern "C" void anim2d_rewind(Anim2D *item);

extern "C" void anim2d_start(Anim2D *item, u32 bits) {
    if ((item->flags & 1) && item->dataPos == 0) {
        anim2d_rewind(item);
        if ((bits & 0x8000) && !(item->flags & 0x20000000)) {
            item->flags |= 0x8000;
            while (item->dataPos != 0) {
                anim2d_update(item);
            }
            item->flags &= ~0x8000;
            anim2d_start(item, 0);
        }
        anim2d_set_flags((UnkKeyFlags373 *)item, bits, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_start);
#endif

/* Rewinds the animation: time 0, data position back to the data, the instances' objects freed
 * and the instances and keys cleared, the camera nodes it uses reset, flag 0x20000 cleared. */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_rewind);

extern "C" {
void anim2d_inst_array_free(void ***insts, u32 *count);
void func_0014F610(void *p);
CamNode *camera_nodes_get(UnkCamSlots *slots, s32 index);
void camera_node_enable(CamNode *node, s32 on);
void camera_node_set_points(CamNode *cam, f32 *points, s32 count, u16 time, u16 mode);
}

/* Frees the animation's instances (anim2d_inst_array_free), each key and the key array, sets the
 * data position to 0, then switches the camera nodes it marked back on (node 0 with its flag
 * set) unless flag 0x80000000 is set. Does nothing unless the animation is in use. */
extern "C" void anim2d_free_insts(Anim2DLists *anim) {
    u32 i;
    s32 n;

    if (anim->flags & 1) {
        anim2d_inst_array_free(&anim->insts, &anim->instCount);
        if (anim->keys) {
            for (i = 0; i < anim->keyCount; i++) {
                if (anim->keys[i]) {
                    func_0014F780(anim->keys[i]);
                }
            }
            if (anim->keys) {
                func_0014F610(anim->keys);
            }
            anim->keys = 0;
            anim->keyCount = 0;
        }
        anim->dataPos = 0;
        if (!(anim->flags & 0x80000000)) {
            for (n = 0; n < anim->camCount; n++) {
                if (anim->camUsed[n]) {
                    camera_node_enable(camera_nodes_get(g_camera_nodes, n), n == 0);
                    camera_node_set_points(camera_nodes_get(g_camera_nodes, n), 0, 0, 0, 0);
                }
            }
        }
    }
}

/* The active instance with id `id` (anim2d_inst_find_id), or 0 when no data is loaded. */
extern "C" void *anim2d_find_inst_id(Anim2DLists *anim, s32 id) {
    if (!anim->data) {
        return 0;
    }
    if (id < 0 || id >= 0x100) {
        return 0;
    }
    return anim2d_inst_find_id(anim->insts, anim->instCount, id);
}

/* The instance with order byte `id` (anim2d_inst_find_order), or 0 when no data is loaded. */
extern "C" void *anim2d_find_inst_order(Anim2DLists *anim, s32 id) {
    if (!anim->data) {
        return 0;
    }
    if (id < 0 || id >= 0x100) {
        return 0;
    }
    return anim2d_inst_find_order(anim->insts, anim->instCount, id);
}

extern "C" void battle_obj_remove(BattleMgr *mgr, s32 n);
extern "C" void func_0014F610(void *p);
/* Releases the animation's g_battle_mgr object (0xCC, battle_obj_remove) and frees 0xD0: -1 if no
 * data is loaded or slot mode (0x20000000) is off, else 1. */
extern "C" s32 anim2d_release_battle_obj(Anim2DLists *anim) {
    if (!anim->data) {
        return -1;
    }
    if (!(anim->flags & 0x20000000)) {
        return -1;
    }
    if (g_battle_mgr != NULL && anim->obj >= 0 && g_battle_mgr->objs[(u8)anim->obj] != NULL) {
        battle_obj_remove(g_battle_mgr, anim->obj);
    }
    anim->flags &= ~0x20040000;
    anim->obj = -1;
    if (anim->unkD0 != NULL) {
        func_0014F610(anim->unkD0);
    }
    return 1;
}

/* Returns the first free instance (bit 0 clear), growing the array by 0x40 instances while none
 * is free; 0 if no data is loaded. */
extern "C" void *anim2d_alloc_inst(Anim2DLists *anim) {
    u32 i;

    if (!anim->data) {
        return 0;
    }
    i = 0;
    for (;;) {
        for (; i < anim->instCount; i++) {
            void *inst;
            if (!(*(u32 *)(inst = anim->insts[i]) & 1)) {
                return anim->insts[i];
            }
        }
        anim2d_inst_array_grow(&anim->insts, &anim->instCount, anim->instCount + 0x40);
    }
}

/* Returns the first free key (bit 0 clear) from index `start` on, growing the array by 0x100
 * keys while none is free; 0 if no data is loaded. */
extern "C" u32 *anim2d_alloc_key(Anim2DLists *anim, u32 start) {
    u32 i;

    if (!anim->data) {
        return 0;
    }
    i = start;
    for (;;) {
        for (; i < anim->keyCount; i++) {
            u32 *key;
            if (!(*(key = anim->keys[i]) & 1)) {
                return anim->keys[i];
            }
        }
        anim2d_key_array_grow(&anim->keys, &anim->keyCount, anim->keyCount + 0x100);
    }
}

/* The index of the first free key (bit 0 clear), keyCount when all are used; 0 without data. */
extern "C" u32 anim2d_first_free_key(Anim2DLists *anim) {
    u32 i;

    if (!anim->data) {
        return 0;
    }
    for (i = 0; i < anim->keyCount; i++) {
        if (!(*anim->keys[i] & 1)) {
            break;
        }
    }
    return i;
}

/* The manager's constructor: no items, count 0, the 8 script variables (0x84) and 8 floats
 * (0xA4) cleared. Returns the manager. */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_mgr_init);

/* The manager's deleting destructor: deletes every animation, then the manager itself when
 * flags is positive. */
extern "C" Anim2DMgr *anim2d_mgr_delete(Anim2DMgr *mgr, s16 flags) {
    s32 i;
    Anim2D *item;

    if (mgr != NULL) {
        for (i = 0; i < 32; i++) {
            item = mgr->items[i];
            if (item != NULL) {
                delete item;
            }
        }
        if (flags > 0) {
            func_0014F780(mgr);
        }
    }
    return mgr;
}

extern "C" s32 anim2d_texture_bytes(struct Anim2D *item, s32 arg1);
extern "C" void scene_list_push(void *renderer, s32 layer, void *node);
extern "C" void clip_tick(Clip *clip, s32 arg1);
extern "C" void *g_scene;

/* The texture bytes of all 32 animations (anim2d_texture_bytes); anim2d_res_on_loaded keeps it under
 * 0x200000. */
extern "C" s32 anim2d_mgr_texture_bytes(Anim2DMgr *mgr) {
    s32 total = 0;
    s32 i;
    for (i = 0; i < 32; i++) {
        if (mgr->items[i] != NULL) {
            total += anim2d_texture_bytes(mgr->items[i], 1);
        }
    }
    return total;
}

extern "C" void anim2d_copy(Anim2D *item, Anim2D *src);
extern "C" void anim2d_load(Anim2D *item, s32 arg, u32 *id);
extern "C" void anim2d_mgr_alloc(Anim2DMgr *mgr, s32 i);
extern "C" s32 anim2d_mgr_find_id(Anim2DMgr *mgr, u32 id);

/* Creates item `handle` (anim2d_mgr_alloc) for data id *id: a copy of the item that already has
 * it (anim2d_copy), else loaded fresh (anim2d_load). */
extern "C" void anim2d_mgr_load(Anim2DMgr *mgr, s32 handle, u32 *id, s32 arg3) {
    s32 i;

    anim2d_mgr_alloc(mgr, handle);
    anim2d_release(mgr->items[handle]);
    i = anim2d_mgr_find_id(mgr, *id);
    if (i < 0) {
        anim2d_load(mgr->items[handle], arg3, id);
    } else {
        anim2d_copy(mgr->items[handle], mgr->items[i]);
    }
}

extern "C" void *operator_new(u32 size);
extern "C" void anim2d_init(Anim2D *item);

/* Creates item i if it is free (0x118 bytes, grey colour, anim2d_init) and counts it in. */
extern "C" void anim2d_mgr_alloc(Anim2DMgr *mgr, s32 i) {
    if (mgr->items[i] == NULL) {
        Anim2D *item = (Anim2D *)operator_new(sizeof(Anim2D));
        if (item != NULL) {
            item->color[0] = 0xCD;
            item->color[1] = 0xCD;
            item->color[2] = 0xCD;
            item->color[3] = 0x80;
            item->unkA8 = 0;
            item->unkAC = 0;
            item->flags = 0;
            anim2d_init(item);
        }
        mgr->items[i] = item;
        mgr->count++;
    }
}

/* Frees item i and counts it out. */
extern "C" void anim2d_mgr_free(Anim2DMgr *mgr, s32 i) {
    Anim2D *item = mgr->items[i];

    if (item != NULL) {
        delete item;
        mgr->items[i] = NULL;
        mgr->count--;
    }
}

/* The highest empty item slot (31 down to 0), or -1 when all 32 are used. */
extern "C" s32 anim2d_mgr_find_free(Anim2DMgr *mgr) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        if (mgr->items[i] == 0) {
            return i;
        }
    }
    return -1;
}

#ifdef NON_MATCHING
/* The index of the item holding key id, or -1. */
extern "C" s32 anim2d_mgr_find_id(Anim2DMgr *mgr, u32 id) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (mgr->items[i] != NULL && mgr->items[i]->dataId != -1 && mgr->items[i]->dataId == id) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_mgr_find_id);
#endif

#ifdef NON_MATCHING
/* The index of the item with data id `key` and a flag in `mask`, or -1. */
extern "C" s32 anim2d_mgr_find_id_flags(Anim2DMgr *mgr, s32 key, u32 mask) {
    Anim2D *item;
    s32 i;
    for (i = 0; i < 32; i++) {
        item = mgr->items[i];
        if (item == NULL) {
            continue;
        }
        if (item->dataId != -1 && item->dataId == key && (mask & item->flags)) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", anim2d_mgr_find_id_flags);
#endif

/* 1 when file_queue_alloc_buffer(g_file_queue, 0x600000, 0) is non-zero; what that call tests is not
 * known yet. */
s32 func_00377660(void) {
    return file_queue_alloc_buffer(g_file_queue, 0x600000, 0) != 0;
}

/* Shuts g_file_queue down (file_queue_free); 1 when done, 0 while a read still runs. */
extern "C" s32 func_00377690(void) {
    return file_queue_free(g_file_queue) != 0;
}

/* Updates every animation (anim2d_update) once a frame; called from game_systems_update. */
extern "C" void anim2d_mgr_update(Anim2DMgr *mgr) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (mgr->items[i] != 0) {
            anim2d_update(mgr->items[i]);
        }
    }
}

/* Queues each animation not hidden by flag 0x800000 in its scene list (0x98) through its list
 * node at 0xB0, slot 31 first. */
extern "C" void anim2d_mgr_queue_draw(Anim2DMgr *mgr) {
    s32 i;
    for (i = 31; i >= 0; i--) {
        Anim2D *item = mgr->items[i];
        if (item != NULL && !(item->flags & 0x800000)) {
            scene_list_push(g_scene, item->layer, &item->listNode);
        }
    }
}

/* Empty; func_002A9E20 calls it. */
extern "C" void func_003777A0(void) {
}

/* Sets the flags to `mask` (mode < 0), sets the bits of `mask` (mode > 0) or clears them
 * (mode 0). */
void actor_set_flags(UnkActor *actor, u32 mask, s32 mode) {
    if (mode < 0) {
        actor->flags = mask;
    } else if (mode != 0) {
        actor->flags |= mask;
    } else {
        actor->flags &= ~mask;
    }
}

extern "C" {
void xform_build_matrix(UnkActor *actor, igMatrix44f *out);
void xform_move_to(StageEntry *entry, igVec4f *pos, s32 time, s32 flags);
void xform_scale_to(StageEntry *entry, UnkActorVec4 *scale, s32 time, s32 flags);
void xform_turn_to_angles(StageEntry *entry, UnkVec4f373 *angles, s32 time, s32 mode);
}

/* Moves the actor's stage entry to the actor: position (offset by unkF8 turned by the actor's
 * matrix when flags bit 16 is set), scale and angles, at once. */
extern "C" void actor_sync_entry(UnkActor *actor) {
    u32 flags = actor->flags;

    if ((flags & 1) && actor->entry != 0xFFFF) {
        igVec4f pos;
        StageEntry *entry;

        if (flags & 0x10000) {
            igMatrix44f m;

            xform_build_matrix(actor, &m);
            func_001DD370(&pos, &actor->unkF8, &m);
            pos.set(pos.x + actor->cur.pos.x, pos.y + actor->cur.pos.y, pos.z + actor->cur.pos.z,
                    pos.w + actor->cur.pos.w);
        } else {
            pos.x = actor->cur.pos.x;
            pos.y = actor->cur.pos.y;
            pos.z = actor->cur.pos.z;
            pos.w = actor->cur.pos.w;
        }
        entry = g_stage->entries[actor->entry];
        xform_move_to(entry, &pos, 0, 0);
        xform_scale_to(entry, &actor->cur.scale, 0, 0);
        xform_turn_to_angles(entry, xform_get_angles(&actor->cur), 0, 0);
    }
}

/* The point 0.2 above cell (x, y) of the board, w = 1. The game stores the cell's height in z
 * as well (the z read is of pos.y, as compiled). */
extern "C" void board_cell_point(UnkVec4f373 *out, s32 x, s32 y) {
    UnkVec3 pos;
    f32 py;

    board_cell_pos(&pos, g_board, x, y);
    py = pos.y;
    out->x = pos.x;
    out->y = py + 0.2f;
    out->z = py;
    out->w = 1.0f;
}

/* The board point under pos (cell pos / 10 in x and z), w = 1. */
extern "C" UnkVec4f373 *board_point_at(UnkVec4f373 *out, UnkVec3 *pos) {
    UnkVec3 p;
    f32 x;
    f32 y;
    f32 z;

    board_cell_pos(&p, g_board, pos->x / 10.0f, pos->z / 10.0f);
    x = p.x;
    y = p.y;
    z = p.z;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
    return out;
}

#ifdef NON_MATCHING
/* pos snapped to its cell's centre in x and z (cells of 10) and to steps of 1.25 in y, w = 1. */
extern "C" void cell_snap(UnkVec4f373 *out, UnkVec3 *pos) {
    s32 x = pos->x / 10.0f;
    s32 z = pos->z / 10.0f;
    s32 y = pos->y / 1.25f;
    out->x = x * 10 + 5;
    out->y = 1.25f * y;
    out->z = z * 10 + 5;
    out->w = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", cell_snap);
#endif

/* The board cell of a position (cell_pos_from_world on x and z). */
void board_cell_from_pos(UnkShort3 *out, UnkVec3 *pos) {
    *out = cell_pos_from_world(pos->x, pos->z);
}

#ifdef NON_MATCHING
/* The board cell under the actor: x and z in tenths, row-major by the board's width. */
extern "C" s32 actor_cell_index(UnkActor *actor) {
    return (s16)(actor->cur.pos.x / 10.0f)
         + (s16)(actor->cur.pos.z / 10.0f) * g_board->grids[g_board->gridIndex]->w;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", actor_cell_index);
#endif

/* Turns D_00437420 by the actor's matrix into unkE8 and returns it. */
extern "C" f32 *func_00377B90(UnkActor *actor) {
    igMatrix44f m;
    igVec4f v;

    xform_get_rotation_matrix(actor, &m);
    func_001DD370(&v, &D_00437420, &m);
    actor->unkE8.x = v.x;
    actor->unkE8.y = v.y;
    actor->unkE8.z = v.z;
    actor->unkE8.w = v.w;
    return &actor->unkE8.x;
}

/* func_0033A190 on the actor's stage entry: alpha and two more operands
 * (script_op_actor_set_alpha). */
void actor_set_alpha(UnkActor *actor, s32 alpha, s32 arg2, s32 arg3) {
    func_0033A190(g_stage->entries[actor->entry], alpha, arg2, arg3);
}

/* func_0033A190 on the actor's stage entry twice: alpha `first`, then `alpha` with b and c. */
extern "C" void actor_fade_alpha(UnkActor *actor, s32 first, s32 alpha, s32 b, s32 c) {
    func_0033A190(g_stage->entries[actor->entry], first, 0, 0);
    func_0033A190(g_stage->entries[actor->entry], alpha, b, c);
}

/* func_00339E10 on the actor's stage entry. */
void func_00377CB0(UnkActor *actor) {
    func_00339E10(g_stage->entries[actor->entry]);
}

/* The quarter (0-3) the actor faces: its heading turned by pi + pi/4, in quarter turns. */
extern "C" s32 actor_facing_quarter(UnkActor *actor, u8 index) {
    s32 quarter = (0.785398f + (3.141592f + xform_get_angles(&actor->cur)->y)) / 1.570796f;
    if (quarter >= 4) {
        quarter -= 4;
    }
    return quarter;
}

/* Puts clip `obj` in the actor's slot i (0x108), counting a reference (0x28); a different clip
 * already there is cleared first (actor_clip_slot_clear). */
extern "C" void actor_clip_slot_set(UnkRefSlots *owner, s32 i, UnkRefObj *obj) {
    UnkRefObj *cur = owner->slots[i];

    if (cur != 0 && cur != obj) {
        actor_clip_slot_clear(owner, i);
    }
    owner->slots[i] = obj;
    obj->refs++;
}

#ifdef NON_MATCHING
/* Empties the actor's clip slot i, stopping the clip (clip_tick with 0) unless it is the
 * stage entry's own clip. */
extern "C" void actor_clip_slot_clear(UnkRefSlots *owner, s32 i) {
    Clip *cur = (Clip *)owner->slots[i];
    if (cur != NULL) {
        if (cur != &g_stage->clips[g_stage->entries[owner->entry]->clip]) {
            clip_tick(cur, 0);
        }
        owner->slots[i] = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", actor_clip_slot_clear);
#endif

/* Called by script_op_actor_add and script_op_actor_state; works on the actor's stage entry
 * chain (entry_chain_track_setup, entry_link_flags, clip_object, actor_set_ref). Not read in
 * detail yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377E30);
