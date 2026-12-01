#ifndef GAME_KEYMGR_H
#define GAME_KEYMGR_H

#include "common.h"
#include "game/layer2d.h"

/* The 2D animations at g_anim2d (docs/game-engine.md): the manager's 32 animations, each with its
 * resources (Anim2DRes), resource groups and key data. game_36EB00 plays them, game_373860
 * creates, copies and frees them, and the script opcodes of game_2BB7A0 and game_2B7750 drive
 * them by index. */

struct Anim2D;

#ifdef __cplusplus
extern "C" {
#endif

void anim2d_release(struct Anim2D *item);
void ig_free(void *p);

#ifdef __cplusplus
}
#endif

/* A resource's object slot word, read whole or by its low half. */
typedef union Anim2DResSlot {
    s32 all;
    u16 index;
} Anim2DResSlot;

/* A resource of an animation (0x10 bytes): a file id, the kind of object it was created as (0
 * g_layer2d unit, 1 image object of g_image2d_bank, 2 animation of g_anim2d; 0xFF none), the
 * object's slot (0xFFFF in the low half when none) and a use count. flags bit 0: set by
 * anim2d_res_create_marked; bit 1: the object is borrowed (script_op_anim2d_borrow_object) and
 * is not freed with the resource. */
typedef struct Anim2DRes {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u16 id;
    /* 0x06 */ u8 kind;
    /* 0x07 */ u8 flags;
    /* 0x08 */ Anim2DResSlot handle;
    /* 0x0C */ s32 count;
} Anim2DRes;

/* An instance of a resource on screen, the object keys act on (anim2d_inst_create_2d and
 * anim2d_inst_create_anim create it as a copy of the resource's object): flags bit 0 in use, bit 1
 * linked to the instance parentId, bit 2 plays resource group `group`; its object is `kind` (0: a
 * g_layer2d unit, 1: an image object of g_image2d_bank, 2: an animation of g_anim2d) number
 * `index`, 0xFFFF when none. `id` is what keys find it by, `order` a sort order that key type 10
 * sets. */
typedef struct Anim2DInst {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 kind;
    /* 0x05 */ u8 id;
    /* 0x06 */ u8 order;
    /* 0x07 */ u8 parentId; /* the id of the instance it follows */
    /* 0x08 */ u8 group; /* resource group (Anim2D 0x110) it plays, with flags bit 2 */
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u16 index;
    /* 0x0C */ f32 time; /* play time in its group (anim2d_step_groups) */
} Anim2DInst;

/* A frame of a resource group: the resource shown (Anim2D 0x100), the record its unit gets
 * (Layer2DUnit 0xBE) and how long it shows. */
typedef struct Anim2DGroupFrame {
    /* 0x0 */ u8 res;
    /* 0x1 */ u8 record;
    /* 0x2 */ char pad2[2];
    /* 0x4 */ f32 length;
} Anim2DGroupFrame;

/* A resource group (Anim2D 0x110, 12 bytes): its frames played in a loop of `length`
 * (anim2d_step_groups, anim2d_key_run_group). */
typedef struct Anim2DGroup {
    /* 0x0 */ f32 length;
    /* 0x4 */ s32 count;
    /* 0x8 */ Anim2DGroupFrame *frames;
} Anim2DGroup;

/* A transform at the start of an animation and at 0x60 (view): change bits at 0x30, parent at
 * 0x34. xform_reset resets it and anim2d_init then sets z to 318 and clears the parent. */
typedef struct Anim2DXform {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ f32 z;
    /* 0x0C */ char pad0C[0x24];
    /* 0x30 */ u32 flags;
    /* 0x34 */ void *link; /* a unit, a bank entry or another animation: script_op_anim2d_set_parent */
} Anim2DXform;

/* A 2D animation (0x118 bytes): an item of g_anim2d (resource kind 2), and the target keys are
 * applied to. Deleted with anim2d_release as its destructor and ig_free as its operator
 * delete (anim2d_mgr_free). */
typedef struct Anim2D {
#ifdef __cplusplus
    ~Anim2D() { anim2d_release(this); }
    static void operator delete(void *p) { ig_free(p); }
#endif

    /* 0x000 */ Anim2DXform xform;
    /* 0x038 */ u32 flags; /* 0x20000000: keys write vars, not g_anim2d's */
    /* 0x03C */ void **insts; /* sorted with anim2d_inst_compare_id while flags bit 11 is set */
    /* 0x040 */ u32 **keys; /* bit 0 of each first word */
    /* 0x044 */ u32 instCount;
    /* 0x048 */ u32 keyCount;
    /* 0x04C */ f32 time; /* play position, advanced by speed each update (anim2d_step_keys) */
    /* 0x050 */ f32 keyWait; /* time left before the next key: a key adds its wait, each step takes 2 off
                          * (anim2d_step_keys), keys run while it is at most 0; anim2d_rewind clears it */
    /* 0x054 */ f32 frameTime; /* play time per frame: 1/30 or 2/30 from the data's header (anim2d_load) */
    /* 0x058 */ s32 unk58;
    /* 0x05C */ s32 unk5C;
    /* 0x060 */ Anim2DXform inner; /* the content's transform, parented to the animation (script_op_anim2d_set_origin) */
    /* 0x098 */ s32 layer; /* set by anim2d_set_layer only while flags bit 0 is set */
    /* 0x09C */ s32 sortKey;
    /* 0x0A0 */ f32 speed; /* script_op_anim2d_set_speed sets 100 / rate */
    /* 0x0A4 */ ColorChannel channel; /* 0xCD, 0xCD, 0xCD, 0x80 from anim2d_mgr_alloc */
    /* 0x0B0 */ s32 listNode; /* set with store_s32 */
    /* 0x0B4 */ char padB4[4];
    /* 0x0B8 */ s32 unkB8;
    /* 0x0BC */ struct Anim2D *ownerBC;
    /* 0x0C0 */ f32 loopStart; /* with flags 0x10000, reaching the stop time (0xC4) rewinds and seeks here; -1 unset */
    /* 0x0C4 */ f32 stopTime; /* at or past it anim2d_step_keys sets flags 0x20000; -1 unset */
    /* 0x0C8 */ f32 seekTime; /* anim2d_step_keys plays on in one call while the time is below it; -1 unset */
    /* 0x0CC */ s32 obj; /* an object of g_battle_mgr, -1 when none */
    /* 0x0D0 */ s32 *vars; /* the animation's own variables while flags 0x20000000 is set; freed with ig_free_block */
    /* 0x0D4 */ void (*onRefresh)(struct Anim2D *); /* called by anim2d_update_battle_obj when it refreshes the object */
    /* 0x0D8 */ u32 skipButtons; /* buttons: anim2d_step_keys plays on while one of the low half is just
                          * pressed or one of the high half is held; func_003B9F20 sets 0x4000 and 0x800 */
    /* 0x0DC */ s32 dataId;
    /* 0x0E0 */ s32 handle; /* a load handle (script_op_anim2d_load) */
    /* 0x0E4 */ u8 rate;
    /* 0x0E5 */ u8 camCount; /* camera nodes of g_camera_nodes */
    /* 0x0E6 */ u16 unkE6; /* the data's first two header halfwords (anim2d_load chunk 0); no reader found */
    /* 0x0E8 */ u16 unkE8;
    /* 0x0EA */ char padEA[2];
    /* 0x0EC */ u32 dataSize;
    /* 0x0F0 */ void *data; /* the key data; 0 when none is loaded */
    /* 0x0F4 */ s32 dataPos; /* position of the next key in data, 0 when stopped (anim2d_start, anim2d_rewind) */
    /* 0x0F8 */ u8 *camUsed; /* one byte per camera node of g_camera_nodes */
    /* 0x0FC */ s32 resCount;
    /* 0x100 */ Anim2DRes *res;
    /* 0x104 */ s32 subCount;
    /* 0x108 */ Anim2DRes *subs;
    /* 0x10C */ s32 groupCount;
    /* 0x110 */ Anim2DGroup *groups;
    /* 0x114 */ char unk114[2];
    /* 0x116 */ char pad116[2];
} Anim2D;

/* The 0xC4-byte animation manager at g_anim2d, created by anim2d_mgr_create: 32 animation slots,
 * their count and 8 variables (data, values) that keys write and event scripts test. */
typedef struct Anim2DMgr {
    /* 0x00 */ Anim2D *items[32];
    /* 0x80 */ u16 count;
    /* 0x82 */ char pad82[2];
    /* 0x84 */ u32 data[8]; /* set and compared by the opcodes script_op_anim2d_set_var, script_op_anim2d_test_var_jump */
    /* 0xA4 */ f32 values[8];
} Anim2DMgr;

#ifdef __cplusplus
extern "C" {
#endif

extern Anim2DMgr *g_anim2d;
void anim2d_mgr_create(void);
void anim2d_mgr_destroy(void);
s32 anim2d_inst_compare_id(const void *pa, const void *pb);
void anim2d_link_insts(Anim2D *owner);

#ifdef __cplusplus
}
#endif

#endif
