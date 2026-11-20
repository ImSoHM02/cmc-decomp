#include "common.h"
#include <string.h>
#include "game/layer2d.h"

/* The 2D animation player (read17). An animation (an item of g_anim2d, loaded from a file of
 * table 3) owns a list of resources (Anim2DRes): each is a file that becomes a g_layer2d unit
 * (kind 0), an image object of the bank g_image2d_bank (kind 1) or a nested animation (kind 2).
 * Timed keys read from the animation's data put instances (Anim2DInst) of those resources on
 * screen and move, scale, turn and colour them. The earlier sound, voice and driver names are
 * wrong: nothing here plays audio, and the "driver" g_file_queue is the file request queue of
 * game_3B8680. Audio comes only through key messages (anim2d_key_message's 0x1D-0x1F).
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The 0xC4-byte animation manager at g_anim2d, created by anim2d_mgr_create: 32 animation slots
 * and 8 variables (data, values) that keys write and event scripts test. */
typedef struct Anim2DMgr {
    /* 0x00 */ struct Anim2D *items[32];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 data[8];
    /* 0xA4 */ f32 values[8];
} Anim2DMgr;

/* A 2D animation: an item of g_anim2d (resource kind 2), and the target keys are applied to
 * (key_store_slot, anim2d_key_step, anim2d_key_run_res, anim2d_key_run_sub). */
typedef struct Anim2D {
    /* 0x000 */ char pad00[0x38];
    /* 0x038 */ u32 flags;
    /* 0x03C */ char pad3C[0x10];
    /* 0x04C */ f32 time; /* play position, advanced by speed each update (anim2d_step_keys) */
    /* 0x050 */ char pad50[0x10];
    /* 0x060 */ char anim60[0x40];
    /* 0x0A0 */ f32 speed; /* script_op_anim2d_set_speed sets 100 / rate */
    /* 0x0A4 */ char padA4[8];
    /* 0x0AC */ s32 unkAC;
    /* 0x0B0 */ char padB0[0x20];
    /* 0x0D0 */ s32 *data;
    /* 0x0D4 */ char padD4[8];
    /* 0x0DC */ u32 unkDC;
    /* 0x0E0 */ char padE0[4];
    /* 0x0E4 */ u8 rate;
    /* 0x0E5 */ u8 enableCount;
    /* 0x0E6 */ char padE6[0x12];
    /* 0x0F8 */ u8 *enabled;
    /* 0x0FC */ s32 soundCount;
    /* 0x100 */ struct Anim2DRes *sounds;
    /* 0x104 */ s32 subCount;
    /* 0x108 */ struct Anim2DRes *subs;
    /* 0x10C */ char pad10C[4];
    /* 0x110 */ struct Anim2DResGroup *groups;
} Anim2D;

/* The part of an item a key's target is read as (key_store_slot, anim2d_key_step). */
typedef struct UnkKeyTarget {
    /* 0x000 */ char pad00[0x38];
    /* 0x038 */ u32 flags;
    /* 0x03C */ char pad3C[0x94];
    /* 0x0D0 */ s32 *data;
} UnkKeyTarget;

/* A member of a sound group: the index of a sound in the item's array, and a byte the first
 * member passes to the bank entry at 0xBE. */
typedef struct Anim2DResGroupMember {
    /* 0x00 */ u8 index;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ char pad02[6];
} Anim2DResGroupMember;

/* A group of the item's sounds that one voice plays together (anim2d_key_run_group). */
typedef struct Anim2DResGroup {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 count;
    /* 0x08 */ Anim2DResGroupMember *members;
} Anim2DResGroup;

/* A key's header byte: its value type (0-3) and the byte count of its data. */
typedef struct UnkKeyHeader {
    u8 type : 5;
    u8 size : 3;
} UnkKeyHeader;

/* What anim2d_key_read_format3 and anim2d_key_read_format7 read in front of a key's value. */
typedef struct UnkKeyInfo {
    /* 0x00 */ u8 index;
    /* 0x01 */ u8 pad01;
    /* 0x02 */ u16 value16;
    /* 0x04 */ u32 value32;
} UnkKeyInfo;

/* What anim2d_key_read_format4 and anim2d_key_read_format6 read in front of a key's value, by key type. */
typedef union UnkKeyArg {
    UnkKeyInfo info;
    u16 h;
    u8 b[5];
    s32 w;
} UnkKeyArg;

/* A key read from a script stream (anim2d_key_read): format 0-7 picks the reader. */
typedef struct UnkKey {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u8 format;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 type;
    /* 0x07 */ s8 state;
    /* 0x08 */ f32 value;
    /* 0x0C */ UnkKeyArg arg;
} UnkKey;

/* A resource's object slot word, read whole or by its low half. */
typedef union Anim2DResSlot {
    s32 all;
    u16 index;
} Anim2DResSlot;

/* A resource of an animation (0x10 bytes): a file id, the kind of object it was created as (0
 * g_layer2d unit, 1 image object of g_image2d_bank, 2 animation of g_anim2d; 0xFF none), the
 * object's slot (0xFFFF in the low half when none) and a use count. flags bit 1: the object is
 * borrowed (script_op_anim2d_borrow_object) and is not freed with the resource. */
typedef struct Anim2DRes {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u16 id;
    /* 0x06 */ u8 kind;
    /* 0x07 */ u8 flags;
    /* 0x08 */ Anim2DResSlot handle;
    /* 0x0C */ s32 count;
} Anim2DRes;

/* A 0xC-byte object that owns an allocation at 0x08 (func_00370EC0 to func_00370F60). */
typedef struct UnkBuffer {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ void *data;
} UnkBuffer;

/* The file request (game_3B8680's FileReq) anim2d_res_acquire and anim2d_res_request_load pass to the file
 * queue g_file_queue: file table and index, the loaded data at 0x0C. */
typedef struct UnkSoundReq {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u16 priority;
    /* 0x08 */ u16 table;
    /* 0x0A */ u16 index;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u32 size;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ Anim2DRes *owner;
    /* 0x1C */ s32 (*callback)(struct UnkSoundReq *req);
} UnkSoundReq;

/* The first loaded request of the file queue, as file_queue_get_waiting copies it (only its priority
 * is read). */
typedef struct UnkDriverInfo {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u16 priority;
    /* 0x08 */ char pad08[0x24];
} UnkDriverInfo;

typedef struct UnkVec4f {
    f32 x, y, z, w;
} UnkVec4f;

/* An instance of a resource on screen, the object keys act on (anim2d_inst_create_2d, anim2d_inst_create_anim
 * create it as a copy of the resource's object): kind and slot as Anim2DRes, byte 0x05 the id
 * keys find it by, byte 0x06 a sort order that key type 10 sets. */
typedef struct Anim2DInst {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u8 kind;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u16 handle;
    /* 0x0C */ s32 count;
} Anim2DInst;

/* An entry of the g_image2d_bank array (bank kind 1). */
/* The part of a bank 1 entry from 0x0C that the voice functions use. */
typedef struct UnkBank1Chan {
    /* 0x00 */ char pad00[0x4C];
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ char pad50[8];
    /* 0x58 */ s32 unk58;
    /* 0x5C */ char pad5C[8];
    /* 0x64 */ s32 unk64;
    /* 0x68 */ char pad68[8];
    /* 0x70 */ s32 unk70;
    /* 0x74 */ char pad74[4];
    /* 0x78 */ s32 unk78[4];
    /* 0x88 */ u32 unk88;
    /* 0x8C */ char pad8C[0x10];
} UnkBank1Chan;

/* An entry of the g_image2d_bank array (bank kind 1). */
typedef struct UnkBank1Entry {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ UnkBank1Chan chan;
} UnkBank1Entry;

extern "C" {

extern Anim2DMgr *g_anim2d;
extern UnkBank1Entry *g_image2d_bank;
extern void *g_file_queue;
extern u8 g_anim2d_res_tables[256];
extern s16 g_anim2d_res_bases[256];
extern u8 g_anim2d_sub_tables[256];
extern s16 g_anim2d_sub_bases[256];

void func_0014F780(void *p);
s32 image2d_texture_bytes(void *arg);
void func_00340150(UnkBank1Entry *bank, u16 handle);
void layer2d_unit_free(Layer2D *bank, u16 handle);
s32 layer2d_unit_create(Layer2D *bank, s32 handle, u32 *id, s32 arg3, u32 flags);
s32 anim2d_texture_bytes(void *item, s32 arg1);
void anim2d_mgr_free(Anim2DMgr *mgr, u16 handle);
s32 file_queue_take_loaded(void *driver, UnkSoundReq *req, s32 arg2);
void func_003B9430(u8 *banks, s16 *bases);
void func_003B9440(u8 *banks, s16 *bases);

Anim2DRes *anim2d_res_construct(Anim2DRes *sound);
Anim2DRes *anim2d_res_delete(Anim2DRes *sound, s32 flags);
s32 anim2d_res_acquire(Anim2DRes *sound, s32 arg1);
s32 anim2d_res_texture_bytes(Anim2DRes *sound, s32 arg1);
void anim2d_res_clear(Anim2DRes *sound);
void anim2d_res_release(Anim2DRes *sound);
s32 anim2d_res_create_2d(Anim2DRes *sound, u32 *id, s32 arg2);
s32 anim2d_res_create_anim(Anim2DRes *sound, u32 *id, s32 arg2);
void anim2d_res_request_load(Anim2DRes *sound, f32 priority);
UnkBuffer *func_00370EC0(UnkBuffer *buf);
UnkBuffer *func_00370EF0(UnkBuffer *buf, s32 flags);
void func_00370F50(UnkBuffer *buf);
void func_00370F60(UnkBuffer *buf);
void func_0014F610(void *p);
s32 image2d_bank_find_free(UnkBank1Entry *bank);
void image2d_load_or_copy(UnkBank1Entry *bank, s32 handle, u32 *id, s32 arg3, u32 flags);
s32 anim2d_mgr_find_free(Anim2DMgr *mgr);
void anim2d_mgr_load(Anim2DMgr *mgr, s32 handle, u32 *id, s32 arg3);
void file_queue_add(void *driver, UnkSoundReq *req);
s32 anim2d_res_on_loaded(UnkSoundReq *req);
s32 anim2d_res_on_loaded_mark(UnkSoundReq *req);
void file_queue_get_waiting(void *driver, UnkDriverInfo *info, s32 arg2);
u32 anim2d_mgr_texture_bytes(Anim2DMgr *mgr);
s32 anim2d_res_on_loaded_anim(UnkSoundReq *req);
void anim2d_inst_get_corners(Anim2DInst *voice, s32 *out, s32 arg2);
void func_00371100(Anim2DInst *voice, s32 arg1);
void func_003711D0(Anim2DInst *voice, s32 value);
s32 anim2d_inst_create_2d(Anim2DInst *voice, Anim2DRes *sound);
s32 anim2d_inst_create_anim(Anim2DInst *voice, Anim2DRes *sound);
void image2d_get_corners(void *arg, f32 *out);
void image2d_set_visible(void *arg, s32 on);
void image2d_set_flags(void *arg, u32 mask, s32 on);
void func_00373860(Anim2D *item, s32 on);
void anim2d_set_sort_key(Anim2D *item, s32 arg1);
void anim2d_set_flags(Anim2D *item, u32 mask, s32 on);
void anim2d_start(Anim2D *item, u32 mask);
void anim2d_inst_apply_key(Anim2DInst *voice, Anim2D *obj, u8 type, UnkKeyArg *arg, f32 value);
void anim2d_key_apply_unit(Anim2D *obj, Anim2DInst *voice, Layer2DUnit *entry, u8 type, UnkKeyArg *arg,
                   f32 value);
void anim2d_key_apply_image(Anim2D *obj, Anim2DInst *voice, UnkBank1Chan *chan, u8 type, UnkKeyArg *arg,
                   f32 value);
void anim2d_key_apply_anim(Anim2D *owner, Anim2DInst *voice, Anim2D *item, u8 type, UnkKeyArg *arg,
                   f32 value);
s32 anim2d_inst_compare_id(const void *pa, const void *pb);
s32 anim2d_inst_compare_order(const void *pa, const void *pb);
void *bsearch(const void *key, const void *base, u32 n, u32 size,
              s32 (*compare)(const void *, const void *));
Anim2DInst *anim2d_inst_find_id(Anim2DInst **voices, u32 count, u8 priority);
Anim2DInst *anim2d_inst_find_order(Anim2DInst **voices, u32 count, u8 order);
u8 *anim2d_key_read(UnkKey *key, u8 *src, u8 *def);
s32 anim2d_key_compare(UnkKey **pa, UnkKey **pb);
u8 anim2d_key_step(UnkKey *key, UnkKeyTarget *target);
u32 anim2d_inst_array_grow(Anim2DInst ***voices, u32 *count, u32 newCount);
u32 anim2d_inst_array_free(Anim2DInst ***voices, u32 *count);
u32 anim2d_key_array_grow(UnkKey ***keys, u32 *count, u32 newCount);
s32 anim2d_can_acquire_all(Anim2D *item);
Anim2DInst *anim2d_key_run_res(UnkKey *key, void *target, Anim2DInst *voice);
Anim2DInst *anim2d_key_run_group(UnkKey *key, void *target, Anim2DInst *voice);
Anim2DInst *anim2d_key_run_sub(UnkKey *key, void *target, Anim2DInst *voice);
s32 anim2d_find_inst_id(Anim2D *item, u8 index);
void xform_move_x_to(void *obj, s32 time, s32 mode, f32 target);
void xform_move_y_to(void *obj, s32 time, s32 mode, f32 target);
void xform_scale_x_to(void *obj, s32 time, s32 mode, f32 target);
void xform_scale_y_to(void *obj, s32 time, s32 mode, f32 target);
void xform_turn_to_angles_wrapped(void *obj, UnkVec4f *target, s32 time, s32 mode);
void anim2d_link_insts(Anim2D *owner);
void image2d_set_color(void *chan, s32 index, u8 *rgba, s32 time, s32 mode);
void layer2d_model_prefix_textures(Layer2DModel *record, s32 arg1);
extern f32 g_frame_time;

void *operator_new(u32 size);
Anim2DMgr *anim2d_mgr_init(Anim2DMgr *mgr);
void anim2d_mgr_delete(Anim2DMgr *mgr, s32 flags);
void anim2d_file_tables_init(Anim2DMgr *mgr);

void anim2d_mgr_create(void);
void anim2d_mgr_destroy(void);
u8 *anim2d_key_read_format0(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg);
u8 *anim2d_key_read_format3(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info);
u8 *anim2d_key_read_format7(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info);
u8 *anim2d_key_read_format4(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg);
u8 *anim2d_key_read_format6(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg);
s32 key_store_slot(UnkKeyTarget *target, u8 type, UnkKeyArg *arg, s8 state, f32 value);
s32 anim2d_key_message(UnkKeyTarget *target, u32 type, s32 data, s8 state, f32 value);

}

/* Inline members of the key and voice classes. The game repeats each body where it constructs,
 * resets or deletes one (anim2d_inst_array_grow, anim2d_inst_array_free, anim2d_inst_find_id, anim2d_key_step,
 * anim2d_key_array_grow, ...); they are written once here and used only in NON_MATCHING code. */
static inline void UnkKey_Stop(UnkKey *key) {
    if (key->mode & 1) {
        key->mode &= ~1;
    }
}

static inline void UnkKey_Clear(UnkKey *key) {
    if (!(key->mode & 1)) {
        key->mode &= 0x80000000;
        key->format = 0;
        key->unk05 = 0;
        key->type = 0;
        key->state = 0;
        key->value = 0.0f;
    }
}

static inline void UnkVoice_Clear(Anim2DInst *voice) {
    if (!(voice->mode & 1)) {
        voice->mode &= 0x80000000;
        voice->kind = 0xFF;
        voice->unk05 = 0;
        voice->unk06 = 0;
        voice->unk07 = 0;
        voice->unk08 = 0;
        voice->unk09 = 0;
        voice->handle = 0xFFFF;
        voice->count = 0;
    }
}

/* The voice's destructor body: stops its sound (an unknown kind leaves it as it is), then
 * clears it. */
static inline void UnkVoice_Destroy(Anim2DInst *voice) {
    if (voice->mode & 1) {
        if (voice->handle != 0xFFFF) {
            switch (voice->kind) {
            case 0:
                layer2d_unit_free(g_layer2d, voice->handle);
                break;
            case 1:
                func_00340150(g_image2d_bank, voice->handle);
                break;
            case 2:
                anim2d_mgr_free(g_anim2d, voice->handle);
                break;
            default:
                return;
            }
        }
        voice->mode &= ~1;
    }
    if (!(voice->mode & 1)) {
        voice->mode &= 0x80000000;
        voice->kind = 0xFF;
        voice->unk05 = 0;
        voice->unk06 = 0;
        voice->unk07 = 0;
        voice->unk08 = 0;
        voice->unk09 = 0;
        voice->handle = 0xFFFF;
        voice->count = 0;
    }
}

/* Sets a playing kind 0 voice's bank entry field 0xBE and flags it for an update. The game
 * repeats this block in anim2d_key_run_res and anim2d_key_run_group, with the argument loaded first. */
static inline void UnkVoice_SetUnkBE(Anim2DInst *voice, u16 value) {
    u32 handle;

    if ((voice->mode & 1) && (handle = voice->handle) != 0xFFFF) {
        switch (voice->kind) {
        case 0: {
            Layer2DUnit *entry = g_layer2d->units[handle];

            entry->record = value;
            entry->dirty |= 3;
            layer2d_unit_set_sprite_id(g_layer2d->units[voice->handle], -1);
            break;
        }
        case 1:
        case 2:
            break;
        }
    }
}

/* Creates the animation manager g_anim2d once and fills its file id tables. */
void anim2d_mgr_create(void) {
    Anim2DMgr *mgr;

    if (g_anim2d == NULL) {
        mgr = (Anim2DMgr *)operator_new(sizeof(Anim2DMgr));
        if (mgr != NULL) {
            mgr = anim2d_mgr_init(mgr);
        }
        g_anim2d = mgr;
        anim2d_file_tables_init(mgr);
    }
}

/* Deletes the animation manager g_anim2d. */
void anim2d_mgr_destroy(void) {
    if (g_anim2d != NULL) {
        anim2d_mgr_delete(g_anim2d, 1);
    }
    g_anim2d = NULL;
}

u8 *anim2d_key_read_format0(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg) {
    u16 value = 0;

    header->type = *src & 0x1F;
    header->size = (*src & 0xE0) >> 5;
    src++;
    switch (header->type) {
    case 0:
        src = NULL;
        break;
    case 1:
        memcpy(&value, src, header->size);
        src += header->size;
        break;
    case 2:
        break;
    case 3:
        memcpy(&value, src, header->size);
        src += header->size;
        break;
    }
    *out = value;
    return src;
}

u8 *anim2d_key_read_format3(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info) {
    u16 value = 0;

    header->type = *src & 0x1F;
    header->size = (*src & 0xE0) >> 5;
    src++;
    switch (header->type) {
    case 0:
        break;
    case 1:
        info->index = src[0];
        info->value16 = src[1] | (src[2] << 8);
        src += 3;
        memcpy(&value, src, header->size - 3);
        src += header->size - 3;
        break;
    case 2:
        info->index = src[0];
        info->value32 = src[1] | (src[2] << 8) | (src[3] << 16) | (src[4] << 24);
        src += 5;
        memcpy(&value, src, header->size - 5);
        src += header->size - 5;
        break;
    }
    *out = value;
    return src;
}

u8 *anim2d_key_read_format7(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info) {
    u16 value = 0;

    header->type = *src & 0x1F;
    header->size = (*src & 0xE0) >> 5;
    src++;
    switch (header->type) {
    case 0:
    case 1:
        info->index = src[0];
        info->value16 = src[1] | (src[2] << 8);
        src += 3;
        memcpy(&value, src, header->size - 3);
        src += header->size - 3;
        break;
    }
    *out = value;
    return src;
}

#ifdef NON_MATCHING
u8 *anim2d_key_read_format4(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg) {
    u16 value = 0;

    header->type = *src & 0x1F;
    header->size = (*src & 0xE0) >> 5;
    src++;
    switch (header->type) {
    case 0:
        break;
    case 1:
        arg->info.index = src[0];
        arg->info.value16 = src[1] | (src[2] << 8);
        src += 3;
        break;
    case 2:
    case 3:
        arg->h = src[0] | (src[1] << 8);
        src += 2;
        memcpy(&value, src, header->size - 2);
        src += header->size - 2;
        break;
    case 4:
    case 5:
        arg->h = src[0] | (src[1] << 8);
        src += 2;
        memcpy(&value, src, header->size - 2);
        src += header->size - 2;
        break;
    case 6:
        arg->h = src[0] | (src[1] << 8);
        src += 2;
        memcpy(&value, src, header->size - 2);
        src += header->size - 2;
        break;
    case 7:
        arg->b[0] = src[0] << 3;
        arg->b[0] >>= 3;
        arg->b[1] = src[0];
        arg->b[1] >>= 5;
        src++;
        memcpy(&value, src, header->size - 1);
        src += header->size - 1;
        break;
    case 8:
        arg->b[0] = src[0] << 7;
        arg->b[0] >>= 7;
        arg->b[1] = src[0] << 6;
        arg->b[1] >>= 7;
        arg->b[2] = src[0];
        arg->b[2] >>= 2;
        src++;
        break;
    case 9:
        arg->b[0] = src[0];
        src++;
        break;
    case 10:
        arg->b[0] = src[0];
        src++;
        break;
    case 11:
        arg->b[0] = src[0];
        arg->b[3] = src[1];
        arg->b[2] = src[2];
        arg->b[1] = src[3];
        arg->b[4] = src[4];
        src += 5;
        memcpy(&value, src, header->size - 5);
        src += header->size - 5;
        break;
    case 12:
    case 13:
        arg->w = (s16)(src[0] | (src[1] << 8));
        src += 2;
        memcpy(&value, src, header->size - 2);
        arg->w *= value + 1;
        src += header->size - 2;
        break;
    case 14:
        arg->b[0] = src[0];
        src++;
        break;
    case 15:
        arg->b[0] = src[0];
        src++;
        break;
    }
    *out = value;
    return src;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_read_format4);
#endif

#ifdef NON_MATCHING
u8 *anim2d_key_read_format6(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg) {
    u16 value = 0;

    header->type = *src & 0x1F;
    header->size = (*src & 0xE0) >> 5;
    src++;
    switch (header->type) {
    case 0:
        break;
    case 1:
        arg->h = src[0] | (src[1] << 8);
        src += 2;
        break;
    case 2:
    case 3:
        arg->h = src[0] | (src[1] << 8);
        src += 2;
        memcpy(&value, src, header->size - 2);
        src += header->size - 2;
        break;
    case 4:
    case 5:
        arg->h = src[0] | (src[1] << 8);
        src += 2;
        memcpy(&value, src, header->size - 2);
        src += header->size - 2;
        break;
    case 6:
        arg->h = src[0] | (src[1] << 8);
        src += 2;
        memcpy(&value, src, header->size - 2);
        src += header->size - 2;
        break;
    case 8:
        arg->b[0] = src[0] << 7;
        arg->b[0] >>= 7;
        arg->b[1] = src[0] << 6;
        arg->b[1] >>= 7;
        arg->b[2] = src[0];
        arg->b[2] >>= 2;
        src++;
        break;
    case 9:
        arg->b[0] = src[0];
        src++;
        break;
    case 10:
        arg->b[0] = src[0];
        src++;
        break;
    case 14:
        arg->b[0] = src[0];
        src++;
        break;
    case 15:
        arg->b[0] = src[0];
        src++;
        break;
    case 30:
    case 31:
        arg->h = src[0] | (src[1] << 8);
        src += 2;
        break;
    }
    *out = value;
    return src;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_read_format6);
#endif

/* Stores a key's data in slot `index` (0-7): in the target's own table when flag 0x20000000
 * is set, else in g_anim2d with its value. Other slots, and negative values, go to
 * anim2d_key_message. */
s32 key_store_slot(UnkKeyTarget *target, u8 type, UnkKeyArg *arg, s8 state, f32 value) {
    u32 index;
    s32 data;

    switch (type) {
    case 0:
        break;
    case 1:
        index = arg->info.index;
        data = arg->info.value16;
        break;
    case 2:
        index = arg->info.index;
        data = arg->info.value32;
        break;
    }
    if (target->flags & 0x20000000) {
        if (index < 8 && !(value < 0.0f)) {
            target->data[index] = data;
            return 1;
        }
    } else if (index < 8 && !(value < 0.0f)) {
        g_anim2d->data[index] = data;
        g_anim2d->values[index] = value;
    }
    return anim2d_key_message(target, index, data, state, value);
}

#ifdef NON_MATCHING
/* anim2d_key_apply_image for a kind 0 bank entry: 1 resets it, 2-6 animate its values, 7 and 11 set its
 * mode bits and fade (layer2d_unit_set_alpha, layer2d_unit_set_color), 8 sets bits 0x10000 and 0x20000, 12 and 13
 * animate the values at 0xC4 and 0xC8 by arg.w divided by the record's 0x46 or 0x4E. */
void anim2d_key_apply_unit(Anim2D *owner, Anim2DInst *voice, Layer2DUnit *entry, u8 type,
                   UnkKeyArg *arg, f32 time) {
    UnkVec4f target;
    UnkRGBA colour;
    s32 index;

    switch (type) {
    case 1:
        layer2d_unit_show(entry, 1);
        layer2d_unit_set_flags(entry, 0x20000000, 1);
        layer2d_unit_scroll_u(entry, 0, 0, 0.0f);
        layer2d_unit_scroll_v(entry, 0, 0, 0.0f);
        return;
    case 2:
        xform_move_x_to(entry, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 3:
        xform_move_y_to(entry, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 4:
        xform_scale_x_to(entry, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 5:
        xform_scale_y_to(entry, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 6:
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 3.141592f * (s16)arg->h / 180.0f;
        target.w = 1.0f;
        xform_turn_to_angles_wrapped(entry, &target, (s32)time, 0x200400);
        break;
    case 7:
        layer2d_unit_set_flags(entry, 0x60000000, 0);
        switch (arg->b[1]) {
        case 0:
        case 1:
            layer2d_unit_set_flags(entry, 0x20000000, 1);
            break;
        case 2:
        case 4:
            layer2d_unit_set_flags(entry, 0x40000000, 1);
            break;
        case 3:
            layer2d_unit_set_flags(entry, 0x60000000, 1);
            break;
        }
        layer2d_unit_set_alpha(entry, -1, (arg->b[0] << 7) / 16, (s32)time, 0x200400);
        break;
    case 8:
        if (arg->b[0]) {
            layer2d_unit_set_flags(entry, 0x10000, 1);
        } else {
            layer2d_unit_set_flags(entry, 0x10000, 0);
        }
        if (arg->b[1]) {
            layer2d_unit_set_flags(entry, 0x20000, 1);
        } else {
            layer2d_unit_set_flags(entry, 0x20000, 0);
        }
        break;
    case 10:
        voice->unk06 = arg->b[0];
        break;
    case 11:
        colour.r = arg->b[1] * 0xCD / 255;
        colour.g = arg->b[2] * 0xCD / 255;
        colour.b = arg->b[3] * 0xCD / 255;
        colour.a = (arg->b[4] << 7) / 255;
        layer2d_unit_set_color(entry, arg->b[0], &colour, (s32)time, 0x200400);
        break;
    case 12:
        layer2d_model_prefix_textures(g_layer2d->models[entry->model], 1);
        layer2d_unit_scroll_u(entry, (s32)time, 0x200400,
                      entry->scrollU + (f32)arg->w / g_layer2d->models[entry->model]->widths[0]);
        break;
    case 13:
        layer2d_model_prefix_textures(g_layer2d->models[entry->model], 1);
        layer2d_unit_scroll_v(entry, (s32)time, 0x200400,
                      entry->scrollV + (f32)arg->w / g_layer2d->models[entry->model]->heights[0]);
        break;
    case 14:
        voice->mode |= 2;
        voice->unk07 = arg->b[0];
        anim2d_link_insts(owner);
        break;
    case 15:
        index = arg->b[0];
        if (index >= 0 && index < owner->enableCount && owner->enabled[index]) {
            store_s32(&entry->key, index);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_apply_unit);
#endif

#ifdef NON_MATCHING
/* anim2d_key_apply_anim for a kind 1 voice channel: 2-6 animate its values, 7 picks one of three mode
 * bits (0x20000000, 0x40000000, 0x60000000) by arg.b[1] and fades to grey 0xCD with alpha
 * arg.b[0] * 8, 8 sets bits 0x10000 and 0x20000, 10 sets the voice's byte 0x06, 11 fades to the
 * colour arg.b[1..3] * 205 / 255 with alpha arg.b[4] * 128 / 255, 14 marks the voice, 15 calls
 * store_s32 on the channel when the owner's enable byte allows it. */
void anim2d_key_apply_image(Anim2D *owner, Anim2DInst *voice, UnkBank1Chan *chan, u8 type,
                   UnkKeyArg *arg, f32 time) {
    UnkVec4f target;
    u8 colour[4];
    u8 grey[4];
    s32 index;

    switch (type) {
    case 2:
        xform_move_x_to(chan, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 3:
        xform_move_y_to(chan, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 4:
        xform_scale_x_to(chan, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 5:
        xform_scale_y_to(chan, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 6:
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 3.141592f * (s16)arg->h / 180.0f;
        target.w = 1.0f;
        xform_turn_to_angles_wrapped(chan, &target, (s32)time, 0x200400);
        break;
    case 7:
        image2d_set_flags(chan, 0x60000000, 0);
        switch (arg->b[1]) {
        case 0:
        case 1:
            image2d_set_flags(chan, 0x20000000, 1);
            break;
        case 2:
        case 4:
            image2d_set_flags(chan, 0x40000000, 1);
            break;
        case 3:
            image2d_set_flags(chan, 0x60000000, 1);
            break;
        }
        grey[0] = 0xCD;
        grey[1] = 0xCD;
        grey[2] = 0xCD;
        grey[3] = (arg->b[0] << 7) / 16;
        image2d_set_color(chan, -1, grey, (s32)time, 0x200400);
        break;
    case 8:
        if (arg->b[0]) {
            image2d_set_flags(chan, 0x10000, 1);
        } else {
            image2d_set_flags(chan, 0x10000, 0);
        }
        if (arg->b[1]) {
            image2d_set_flags(chan, 0x20000, 1);
        } else {
            image2d_set_flags(chan, 0x20000, 0);
        }
        break;
    case 10:
        voice->unk06 = arg->b[0];
        break;
    case 11:
        colour[0] = arg->b[1] * 0xCD / 255;
        colour[1] = arg->b[2] * 0xCD / 255;
        colour[2] = arg->b[3] * 0xCD / 255;
        colour[3] = (arg->b[4] << 7) / 255;
        image2d_set_color(chan, arg->b[0], colour, (s32)time, 0x200400);
        break;
    case 14:
        voice->mode |= 2;
        voice->unk07 = arg->b[0];
        anim2d_link_insts(owner);
        break;
    case 15:
        index = arg->b[0];
        if (index >= 0 && index < owner->enableCount && owner->enabled[index]) {
            store_s32(chan->unk78, index);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_apply_image);
#endif

#ifdef NON_MATCHING
/* Applies a key of type `type` to a kind 2 sound item: 2-6 animate its values towards the
 * argument over `time` frames (6 as an angle in degrees), 8 sets item flags 0x1000000 and
 * 0x2000000, 10 sets the voice's byte 0x06, 14 marks the voice and calls anim2d_link_insts,
 * 15 calls anim2d_set_sort_key when the owner's enable byte allows it, 30 and 31 animate the value
 * at 0x60 to minus the argument. */
void anim2d_key_apply_anim(Anim2D *owner, Anim2DInst *voice, Anim2D *item, u8 type,
                   UnkKeyArg *arg, f32 time) {
    UnkVec4f target;
    s32 index;

    switch (type) {
    case 2:
        xform_move_x_to(item, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 3:
        xform_move_y_to(item, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 4:
        xform_scale_x_to(item, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 5:
        xform_scale_y_to(item, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 6:
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 3.141592f * (s16)arg->h / 180.0f;
        target.w = 1.0f;
        xform_turn_to_angles_wrapped(item, &target, (s32)time, 0x200400);
        break;
    case 8:
        if (arg->b[0]) {
            anim2d_set_flags(item, 0x1000000, 1);
        } else {
            anim2d_set_flags(item, 0x1000000, 0);
        }
        if (arg->b[1]) {
            anim2d_set_flags(item, 0x2000000, 1);
        } else {
            anim2d_set_flags(item, 0x2000000, 0);
        }
        break;
    case 9:
        break;
    case 10:
        voice->unk06 = arg->b[0];
        break;
    case 14:
        voice->mode |= 2;
        voice->unk07 = arg->b[0];
        anim2d_link_insts(owner);
        break;
    case 15:
        index = arg->b[0];
        if (index >= 0 && index < owner->enableCount && owner->enabled[index]) {
            anim2d_set_sort_key(item, index);
        }
        break;
    case 30:
        xform_move_x_to(item->anim60, 0, 0, -(f32)(s16)arg->h);
        break;
    case 31:
        xform_move_y_to(item->anim60, 0, 0, -(f32)(s16)arg->h);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_apply_anim);
#endif

/* Fills the two file id tables (resources, nested animations): table 3 and base id << 8 for
 * each high byte of an id, and hands them to the empty stubs func_003B9430/func_003B9440. */
#ifdef NON_MATCHING
void anim2d_file_tables_init(Anim2DMgr *mgr) {
    s32 i;

    for (i = 0; i < 256; i++) {
        g_anim2d_res_tables[i] = 3;
        g_anim2d_res_bases[i] = i << 8;
        g_anim2d_sub_tables[i] = 3;
        g_anim2d_sub_bases[i] = i << 8;
    }
    func_003B9430(g_anim2d_res_tables, g_anim2d_res_bases);
    func_003B9440(g_anim2d_sub_tables, g_anim2d_sub_bases);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_file_tables_init);
#endif

/* Constructor of a resource: cleared by anim2d_res_clear. */
Anim2DRes *anim2d_res_construct(Anim2DRes *sound) {
    anim2d_res_clear(sound);
    return sound;
}

/* Deleting destructor of a resource: frees its object (anim2d_res_release), then the resource itself
 * when flags is positive. */
Anim2DRes *anim2d_res_delete(Anim2DRes *sound, s32 flags) {
    if (sound != NULL) {
        anim2d_res_release(sound);
        if ((s16)flags > 0) {
            func_0014F780(sound);
        }
    }
    return sound;
}

/* Takes a use of the resource: when it has no object yet, finds its loaded file in the queue
 * g_file_queue (kinds 0 and 1 map the id through g_anim2d_res_tables/g_anim2d_res_bases, kind 2 through
 * g_anim2d_sub_tables/g_anim2d_sub_bases) and creates the object from it. Returns 0 while the file is not
 * loaded. With arg1 set it only checks (the request stays queued, the count is not raised). */
#ifdef NON_MATCHING
s32 anim2d_res_acquire(Anim2DRes *sound, s32 arg1) {
    UnkSoundReq req;
    u32 id0;
    u32 id1;
    u16 id;

    if (sound->count == 0 && !(sound->flags & 1) && sound->handle.index == 0xFFFF &&
        (id = sound->id) != 0xFFFF) {
        switch (sound->kind) {
        case 0:
        case 1:
            memset(&req, 0, sizeof(req));
            req.table = g_anim2d_res_tables[(id >> 8) & 0xFF];
            req.index = (id & 0xFF) + g_anim2d_res_bases[(id >> 8) & 0xFF];
            req.owner = sound;
            if (file_queue_take_loaded(g_file_queue, &req, !arg1) < 0) {
                return 0;
            }
            if (arg1) {
                return 1;
            }
            id0 = (req.table << 16) | req.index;
            anim2d_res_create_2d(sound, &id0, req.unk0C);
            break;
        case 2:
            memset(&req, 0, sizeof(req));
            req.table = g_anim2d_sub_tables[(id >> 8) & 0xFF];
            req.index = (id & 0xFF) + g_anim2d_sub_bases[(id >> 8) & 0xFF];
            req.owner = sound;
            if (file_queue_take_loaded(g_file_queue, &req, !arg1) < 0) {
                return 0;
            }
            if (arg1) {
                return 1;
            }
            id1 = (req.table << 16) | req.index;
            anim2d_res_create_anim(sound, &id1, req.unk0C);
            break;
        }
    }
    if (sound->handle.index == 0xFFFF) {
        return 0;
    }
    if (arg1) {
        return 1;
    }
    sound->count++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_res_acquire);
#endif

/* Returns the texture bytes of the resource's object (0 when it has none): a unit's model
 * size, an image object's textures, a nested animation's total unless arg1 is set. */
s32 anim2d_res_texture_bytes(Anim2DRes *sound, s32 arg1) {
    u32 handle = sound->handle.index;
    Layer2DModel *rec;

    if (handle == 0xFFFF) {
        return 0;
    }
    switch (sound->kind) {
    case 0:
        rec = g_layer2d->models[g_layer2d->units[handle]->model];
        return rec->widths[0] * rec->heights[0] * rec->bpp >> 3;
    case 1:
        return image2d_texture_bytes(&g_image2d_bank[handle].chan);
    case 2:
        if (arg1 == 0) {
            return anim2d_texture_bytes(g_anim2d->items[handle], 0);
        }
        break;
    }
    return 0;
}

/* Empties a resource: file id 0, kind 0xFF, no object, count 0. */
void anim2d_res_clear(Anim2DRes *sound) {
    sound->mode = 0;
    sound->id = 0;
    sound->kind = 0xFF;
    sound->flags = 0;
    sound->handle.all = -1;
    sound->count = 0;
}

/* Frees the resource's object (a g_layer2d unit, an image object or an animation) unless it
 * is borrowed (flags bit 1), then clears the slot and the count. */
#ifdef NON_MATCHING
inline void anim2d_res_release(Anim2DRes *sound) {
    u16 handle = sound->handle.index;

    if (handle != 0xFFFF && !(sound->flags & 2)) {
        switch (sound->kind) {
        default:
            return;
        case 0:
            layer2d_unit_free(g_layer2d, handle);
            break;
        case 1:
            func_00340150(g_image2d_bank, handle);
            break;
        case 2:
            anim2d_mgr_free(g_anim2d, handle);
            break;
        }
    }
    sound->flags &= ~1;
    sound->handle.all = -1;
    sound->count = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_res_release);
#endif

/* Creates the resource's object from the loaded file `id` (data `arg2`): an image object of
 * g_image2d_bank (kind 1) when mode bit 1 is set, else a g_layer2d unit (kind 0); mode bits 0 and
 * 16 become create flags 2 and 4. Returns 1, or 0 when there is no free slot. */
s32 anim2d_res_create_2d(Anim2DRes *sound, u32 *id, s32 arg2) {
    u32 flags = 0;
    s32 handle;

    if (sound->handle.index != 0xFFFF) {
        return 0;
    }
    if (sound->mode & 2) {
        if (sound->mode & 1) {
            flags |= 2;
        }
        if (sound->mode & 0x10000) {
            flags |= 4;
        }
        handle = image2d_bank_find_free(g_image2d_bank);
        if (handle < 0) {
            return 0;
        }
        image2d_load_or_copy(g_image2d_bank, handle, id, arg2, flags);
        sound->kind = 1;
        sound->handle.index = handle;
    } else {
        if (sound->mode & 1) {
            flags |= 2;
        }
        if (sound->mode & 0x10000) {
            flags |= 4;
        }
        handle = layer2d_free_slot(g_layer2d);
        if (handle < 0) {
            return 0;
        }
        if (layer2d_unit_create(g_layer2d, handle, id, arg2, flags)) {
            return 0;
        }
        sound->kind = 0;
        sound->handle.index = handle;
    }
    return 1;
}

/* Creates the resource's object as a nested animation (kind 2) in a free slot of g_anim2d. */
inline s32 anim2d_res_create_anim(Anim2DRes *sound, u32 *id, s32 arg2) {
    s32 handle;

    if (sound->handle.index != 0xFFFF) {
        return 0;
    }
    handle = anim2d_mgr_find_free(g_anim2d);
    if (handle < 0) {
        return 0;
    }
    anim2d_mgr_load(g_anim2d, handle, id, arg2);
    sound->kind = 2;
    sound->handle.index = handle;
    return 1;
}

/* Queues the resource's file in g_file_queue at `priority` (the animation's play time);
 * anim2d_res_on_loaded or anim2d_res_on_loaded_anim creates the object once the file is loaded. */
#ifdef NON_MATCHING
void anim2d_res_request_load(Anim2DRes *sound, f32 priority) {
    UnkSoundReq req;

    if (sound->count == 0 && sound->handle.index == 0xFFFF && sound->id != 0xFFFF) {
        switch (sound->kind) {
        case 0:
        case 1:
            memset(&req, 0, sizeof(req));
            req.priority = (s32)priority;
            req.table = g_anim2d_res_tables[(sound->id >> 8) & 0xFF];
            req.index = (sound->id & 0xFF) + g_anim2d_res_bases[(sound->id >> 8) & 0xFF];
            req.owner = sound;
            req.callback = anim2d_res_on_loaded;
            file_queue_add(g_file_queue, &req);
            break;
        case 2:
            memset(&req, 0, sizeof(req));
            req.priority = (s32)priority;
            req.table = g_anim2d_sub_tables[(sound->id >> 8) & 0xFF];
            req.index = (sound->id & 0xFF) + g_anim2d_sub_bases[(sound->id >> 8) & 0xFF];
            req.owner = sound;
            req.callback = anim2d_res_on_loaded_anim;
            file_queue_add(g_file_queue, &req);
            break;
        }
    }
    sound->count++;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_res_request_load);
#endif

UnkBuffer *func_00370EC0(UnkBuffer *buf) {
    func_00370F50(buf);
    return buf;
}

UnkBuffer *func_00370EF0(UnkBuffer *buf, s32 flags) {
    if (buf != NULL) {
        func_00370F60(buf);
        if ((s16)flags > 0) {
            func_0014F780(buf);
        }
    }
    return buf;
}

void func_00370F50(UnkBuffer *buf) {
    buf->unk00 = 0;
    buf->unk04 = 0;
    buf->data = NULL;
}

void func_00370F60(UnkBuffer *buf) {
    if (buf->data != NULL) {
        func_0014F610(buf->data);
    }
    buf->unk00 = 0;
    buf->unk04 = 0;
    buf->data = NULL;
}

#ifdef NON_MATCHING
/* Reads the voice's four channel values (rounded) into out[3], out[1], out[2], out[0]. */
void anim2d_inst_get_corners(Anim2DInst *voice, s32 *out, s32 arg2) {
    f32 values[14];
    u32 handle;

    if (!(voice->mode & 1) || (handle = voice->handle) == 0xFFFF) {
        return;
    }
    switch (voice->kind) {
    case 2:
        return;
    case 0:
        if (arg2) {
            layer2d_unit_record_corners(g_layer2d->units[handle], (UnkLayerVec4 *)values);
        } else {
            layer2d_unit_get_corners(g_layer2d->units[handle], (UnkLayerVec4 *)values);
        }
        break;
    case 1:
        image2d_get_corners(&g_image2d_bank[handle].chan, values);
        break;
    default:
        return;
    }
    out[3] = values[0] + 0.5f;
    out[1] = values[1] + 0.5f;
    out[2] = values[12] + 0.5f;
    out[0] = values[13] + 0.5f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_inst_get_corners);
#endif

#ifdef NON_MATCHING
void func_00371100(Anim2DInst *voice, s32 arg1) {
    u32 handle;

    if ((voice->mode & 1) && (handle = voice->handle) != 0xFFFF) {
        switch (voice->kind) {
        case 0:
            store_s32(&g_layer2d->units[handle]->key, arg1);
            break;
        case 1:
            store_s32(g_image2d_bank[handle].chan.unk78, arg1);
            break;
        case 2:
            anim2d_set_sort_key(g_anim2d->items[handle], arg1);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371100);
#endif

#ifdef NON_MATCHING
void func_003711D0(Anim2DInst *voice, s32 value) {
    u32 handle;

    if ((voice->mode & 1) && (handle = voice->handle) != 0xFFFF) {
        switch (voice->kind) {
        case 0:
            g_layer2d->units[handle]->channels[0].parent = (ColorChannel *)value;
            g_layer2d->units[voice->handle]->channels[1].parent = (ColorChannel *)value;
            g_layer2d->units[voice->handle]->channels[2].parent = (ColorChannel *)value;
            g_layer2d->units[voice->handle]->channels[3].parent = (ColorChannel *)value;
            break;
        case 1:
            g_image2d_bank[handle].chan.unk4C = value;
            g_image2d_bank[voice->handle].chan.unk58 = value;
            g_image2d_bank[voice->handle].chan.unk64 = value;
            g_image2d_bank[voice->handle].chan.unk70 = value;
            break;
        case 2:
            g_anim2d->items[handle]->unkAC = value;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003711D0);
#endif

/* Starts a voice on a copy of a playing kind 0 or kind 1 sound. */
#ifdef NON_MATCHING
s32 anim2d_inst_create_2d(Anim2DInst *voice, Anim2DRes *sound) {
    u32 data;
    s32 handle;

    if (voice->mode & 1) {
        return 1;
    }
    switch (sound->kind) {
    case 0:
        data = g_layer2d->models[g_layer2d->units[sound->handle.index]->model]->key;
        handle = layer2d_free_slot(g_layer2d);
        if (handle < 0) {
            return 0;
        }
        if (layer2d_unit_create(g_layer2d, handle, &data, 0, 0)) {
            return 0;
        }
        if (g_layer2d->units[handle] != NULL) {
            layer2d_unit_setup(g_layer2d->units[handle], 0, 0, 0, 0, 0x100, 0x100, 0);
        }
        layer2d_unit_set_flags(g_layer2d->units[handle], 0x28000000, 1);
        layer2d_unit_show(g_layer2d->units[handle], 1);
        break;
    case 1:
        data = g_image2d_bank[sound->handle.index].chan.unk88;
        handle = image2d_bank_find_free(g_image2d_bank);
        if (handle < 0) {
            return 0;
        }
        image2d_load_or_copy(g_image2d_bank, handle, &data, 0, 0);
        image2d_set_flags(&g_image2d_bank[handle].chan, 0x24080000, 1);
        image2d_set_visible(&g_image2d_bank[handle].chan, 1);
        break;
    default:
        return 1;
    }
    voice->mode |= 1;
    voice->kind = sound->kind;
    voice->handle = handle;
    voice->count = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_inst_create_2d);
#endif

/* Starts a voice on a copy of a playing kind 2 sound. */
#ifdef NON_MATCHING
s32 anim2d_inst_create_anim(Anim2DInst *voice, Anim2DRes *sound) {
    u32 data;
    s32 handle;

    if (voice->mode & 1) {
        return 1;
    }
    switch (sound->kind) {
    case 2:
        data = g_anim2d->items[sound->handle.index]->unkDC;
        handle = anim2d_mgr_find_free(g_anim2d);
        if (handle < 0) {
            return 0;
        }
        anim2d_mgr_load(g_anim2d, handle, &data, 0);
        anim2d_set_flags(g_anim2d->items[handle], 0x80800000, 1);
        func_00373860(g_anim2d->items[handle], 1);
        anim2d_start(g_anim2d->items[handle], 0x10000);
        break;
    default:
        return 1;
    }
    voice->mode |= 1;
    voice->kind = sound->kind;
    voice->handle = handle;
    voice->count = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_inst_create_anim);
#endif

/* Applies a key to the voice's sound; mode bits 0x4000 and 0x8000 lock some key types out. */
#ifdef NON_MATCHING
void anim2d_inst_apply_key(Anim2DInst *voice, Anim2D *obj, u8 type, UnkKeyArg *arg, f32 value) {
    if (!(voice->mode & 1)) {
        return;
    }
    switch (voice->kind) {
    case 0:
    case 1:
        switch (type) {
        case 1:
            if (voice->mode & 0xC000) {
                return;
            }
            break;
        case 7:
        case 11:
            if (voice->mode & 0x4000) {
                return;
            }
            break;
        case 12:
        case 13:
            if (voice->mode & 0x8000) {
                return;
            }
            break;
        }
        break;
    }
    switch (voice->kind) {
    case 0:
        anim2d_key_apply_unit(obj, voice, g_layer2d->units[voice->handle], type, arg, value);
        break;
    case 1:
        anim2d_key_apply_image(obj, voice, &g_image2d_bank[voice->handle].chan, type, arg, value);
        break;
    case 2:
        anim2d_key_apply_anim(obj, voice, g_anim2d->items[voice->handle], type, arg, value);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_inst_apply_key);
#endif

/* Grows a voice array to `count` entries, constructing the new voices; returns the count. */
u32 anim2d_inst_array_grow(Anim2DInst ***voices, u32 *count, u32 newCount) {
    Anim2DInst *voice;
    u32 added;
    u32 i;
    Anim2DInst **array;

    if (*count >= newCount) {
        return *count;
    }
    array = (Anim2DInst **)operator_new(newCount * sizeof(Anim2DInst *));
    if (*voices != NULL) {
        memcpy(array, *voices, *count * sizeof(Anim2DInst *));
        if (*voices != NULL) {
            func_0014F610(*voices);
        }
    }
    added = newCount - *count;
    for (i = 0; i < added; i++) {
        voice = (Anim2DInst *)operator_new(sizeof(Anim2DInst));
        if (voice != NULL) {
            voice->mode = 0;
            UnkVoice_Clear(voice);
        }
        array[*count + i] = voice;
    }
    *voices = array;
    *count = newCount;
    return newCount;
}

#ifdef NON_MATCHING
/* Deletes every voice of the array and the array; returns 0 (the old count if there was no
 * array). */
u32 anim2d_inst_array_free(Anim2DInst ***voices, u32 *count) {
    Anim2DInst *voice;
    u32 i;

    if (*voices == NULL) {
        return *count;
    }
    if (*count == 0) {
        return 0;
    }
    for (i = 0; i < *count; i++) {
        voice = (*voices)[i];
        if (voice != NULL) {
            UnkVoice_Destroy(voice);
            func_0014F780(voice);
        }
    }
    if (*voices != NULL) {
        func_0014F610(*voices);
    }
    *voices = NULL;
    *count = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_inst_array_free);
#endif

#ifdef NON_MATCHING
/* Finds the active voice with byte 0x05 equal to `priority` in an array sorted by
 * anim2d_inst_compare_id; the key is a local voice. */
Anim2DInst *anim2d_inst_find_id(Anim2DInst **voices, u32 count, u8 priority) {
    Anim2DInst key;
    Anim2DInst *pkey;
    Anim2DInst **found;
    Anim2DInst *result;

    key.mode = 0;
    UnkVoice_Clear(&key);
    key.mode |= 1;
    key.unk05 = priority;
    pkey = &key;
    found = (Anim2DInst **)bsearch(&pkey, voices, count, sizeof(Anim2DInst *), anim2d_inst_compare_id);
    result = NULL;
    if (found != NULL) {
        result = *found;
    }
    UnkVoice_Destroy(&key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_inst_find_id);
#endif

#ifdef NON_MATCHING
/* As anim2d_inst_find_id on byte 0x06, in an array sorted by anim2d_inst_compare_order. */
Anim2DInst *anim2d_inst_find_order(Anim2DInst **voices, u32 count, u8 order) {
    Anim2DInst key;
    Anim2DInst *pkey;
    Anim2DInst **found;
    Anim2DInst *result;

    key.mode = 0;
    UnkVoice_Clear(&key);
    key.mode |= 1;
    key.unk06 = order;
    pkey = &key;
    found = (Anim2DInst **)bsearch(&pkey, voices, count, sizeof(Anim2DInst *), anim2d_inst_compare_order);
    result = NULL;
    if (found != NULL) {
        result = *found;
    }
    UnkVoice_Destroy(&key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_inst_find_order);
#endif

/* Sort order: active voices (mode bit 0) first, then by the byte at 0x05, ascending. */
s32 anim2d_inst_compare_id(const void *pa, const void *pb) {
    Anim2DInst *a = *(Anim2DInst **)pa;
    Anim2DInst *b = *(Anim2DInst **)pb;
    u32 on = a->mode & 1;

    if (on && !(b->mode & 1)) {
        return -1;
    }
    if (!on && !(b->mode & 1)) {
        return 0;
    }
    if (!on && (b->mode & 1)) {
        return 1;
    }
    if (a->unk05 < b->unk05) {
        return -1;
    }
    return b->unk05 < a->unk05;
}

/* Sort order: active voices (mode bit 0) first, then by the byte at 0x06, descending. */
s32 anim2d_inst_compare_order(const void *pa, const void *pb) {
    Anim2DInst *a = *(Anim2DInst **)pa;
    Anim2DInst *b = *(Anim2DInst **)pb;
    u32 on = a->mode & 1;

    if (on && !(b->mode & 1)) {
        return -1;
    }
    if (!on && !(b->mode & 1)) {
        return 0;
    }
    if (!on && (b->mode & 1)) {
        return 1;
    }
    if (a->unk06 > b->unk06) {
        return -1;
    }
    return a->unk06 < b->unk06;
}

/* Reads a key from `src` (its format and the byte at 0x05 come from `def`) once; returns the
 * position after it. */
u8 *anim2d_key_read(UnkKey *key, u8 *src, u8 *def) {
    UnkKeyHeader header;

    if (key->mode & 1) {
        return src;
    }
    key->mode |= 1;
    key->format = def[0] & 7;
    key->unk05 = def[1];
    key->state = 0;
    switch (key->format) {
    case 0:
        src = anim2d_key_read_format0(src, &header, &key->value, &key->arg);
        break;
    case 1:
    case 2:
    case 5:
        break;
    case 3:
        src = anim2d_key_read_format3(src, &header, &key->value, &key->arg.info);
        break;
    case 4:
        src = anim2d_key_read_format4(src, &header, &key->value, &key->arg);
        break;
    case 6:
        src = anim2d_key_read_format6(src, &header, &key->value, &key->arg);
        break;
    case 7:
        src = anim2d_key_read_format7(src, &header, &key->value, &key->arg.info);
        break;
    }
    key->type = header.type;
    return src;
}

/* Applies a read key to `target` once (state 1 when applied, -1 when refused), then counts its
 * value down by the frame time; resets the key when it runs out. */
#ifdef NON_MATCHING
u8 anim2d_key_step(UnkKey *key, UnkKeyTarget *target) {
    f32 value;
    Anim2D *item;
    u8 ok;

    if (!(key->mode & 1)) {
        return 1;
    }
    value = key->value;
    item = (Anim2D *)target;
    if (target->flags & 0x8000) {
        UnkKey_Stop(key);
        UnkKey_Clear(key);
        return 1;
    }
    ok = 1;
    if (key->state <= 0) {
        if (value) {
            value = (1.0f + value) * (60.0f / item->rate * item->speed);
        }
        ok = key_store_slot(target, key->type, &key->arg, key->state, value);
        if (ok) {
            key->state = 1;
        } else {
            key->state = -1;
        }
    } else if (value <= 0.0f) {
        ok = key_store_slot(target, key->type, &key->arg, key->state, 0.0f);
    }
    if (ok) {
        if (key->value <= 0.0f) {
            UnkKey_Stop(key);
            UnkKey_Clear(key);
        } else {
            key->value -= item->speed * (g_frame_time / (60.0f / item->rate));
        }
    }
    return ok;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_step);
#endif

#ifdef NON_MATCHING
/* Runs a key on a voice of the item's own sounds: type 0 stops the voice and its sound, type 1
 * starts sound arg.b[0] on it, every type except 0 then goes to anim2d_inst_apply_key. Voices with mode
 * bit 2, and type 1 with sound 0xFF, go to anim2d_key_run_group. Returns the voice, 0, or -1 when the
 * sound can't start. The game inlines anim2d_res_release here. The item comes in untyped: the game
 * copies it to its saved register only after the first test, as a cast into a local does (a
 * typed parameter is copied at entry); the same in anim2d_key_run_group and anim2d_key_run_sub. */
Anim2DInst *anim2d_key_run_res(UnkKey *key, void *target, Anim2DInst *voice) {
    Anim2DInst *result;
    Anim2D *item;
    Anim2DRes *sound;

    if (!(key->mode & 1)) {
        return NULL;
    }
    if (voice->mode & 4) {
        return anim2d_key_run_group(key, target, voice);
    }
    result = NULL;
    item = (Anim2D *)target;
    switch (key->type) {
    case 0:
        if (item->flags & 0x20000000) {
            break;
        }
        sound = &item->sounds[voice->unk08];
        if (sound->count != 0) {
            sound->count--;
        }
        if (sound->count <= 0 && !(sound->flags & 1)) {
            anim2d_res_release(sound);
        }
        UnkVoice_Destroy(voice);
        item->flags |= 0x800;
        break;
    case 1:
        if (key->arg.b[0] == 0xFF) {
            return anim2d_key_run_group(key, item, voice);
        }
        if (!(item->flags & 0x20000000) || !anim2d_find_inst_id(item, key->unk05)) {
            sound = &item->sounds[key->arg.b[0]];
            if (!(item->flags & 0x8000)) {
                if (!anim2d_res_acquire(sound, 0)) {
                    return (Anim2DInst *)-1;
                }
                if (item->flags & 0x10000) {
                    sound->flags |= 1;
                }
                if (!anim2d_inst_create_2d(voice, sound)) {
                    return (Anim2DInst *)-1;
                }
            } else {
                anim2d_res_request_load(sound, item->time);
                voice->mode |= 1;
            }
            voice->unk05 = key->unk05;
            voice->unk08 = key->arg.b[0];
            voice->unk09 = key->arg.b[2];
            UnkVoice_SetUnkBE(voice, key->arg.info.value16);
            result = voice;
        }
        /* fall through */
    default:
        if (item->flags & 0x8000) {
            break;
        }
        if (key->value) {
            key->value = g_frame_time + key->value * (60.0f / item->rate * item->speed);
        }
        anim2d_inst_apply_key(voice, item, key->type, &key->arg, key->value);
        break;
    }
    UnkKey_Stop(key);
    UnkKey_Clear(key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_run_res);
#endif

#ifdef NON_MATCHING
/* anim2d_key_run_res for sound groups: type 0 releases every sound of the voice's group, type 1
 * checks that the whole group arg.b[1] can start, starts it last member first and puts the
 * voice on the first member (mode bit 2); every type except 0 then goes to anim2d_inst_apply_key. */
Anim2DInst *anim2d_key_run_group(UnkKey *key, void *target, Anim2DInst *voice) {
    Anim2DInst *result;
    Anim2D *item;
    Anim2DResGroup *group;
    Anim2DRes *sound;
    s32 i;
    u8 ok;

    if (!(key->mode & 1)) {
        return NULL;
    }
    item = (Anim2D *)target;
    result = NULL;
    switch (key->type) {
    case 0:
        if (item->flags & 0x20000000) {
            break;
        }
        group = &item->groups[voice->unk08];
        for (i = 0; i < group->count; i++) {
            sound = &item->sounds[group->members[i].index];
            if (sound->count != 0) {
                sound->count--;
            }
            if (sound->count <= 0 && !(sound->flags & 1)) {
                anim2d_res_release(sound);
            }
        }
        UnkVoice_Destroy(voice);
        item->flags |= 0x800;
        break;
    case 1:
        if (!(item->flags & 0x20000000) || !anim2d_find_inst_id(item, key->unk05)) {
            group = &item->groups[key->arg.b[1]];
            if (!(item->flags & 0x8000)) {
                for (i = 0; i < group->count; i++) {
                    sound = &item->sounds[group->members[i].index];
                    if (!anim2d_res_acquire(sound, 1)) {
                        return (Anim2DInst *)-1;
                    }
                }
                for (i = group->count - 1; i >= 0; i--) {
                    sound = &item->sounds[group->members[i].index];
                    anim2d_res_acquire(sound, 0);
                    if (item->flags & 0x10000) {
                        sound->flags |= 1;
                    }
                }
                ok = 1;
                if (!(voice->mode & 1)) {
                    if (sound->kind != 0) {
                        ok = 1;
                    } else if (!anim2d_inst_create_2d(voice, sound)) {
                        ok = 0;
                    } else {
                        voice->mode |= 4;
                        ok = 1;
                    }
                }
                if (!ok) {
                    return (Anim2DInst *)-1;
                }
            } else {
                for (i = 0; i < group->count; i++) {
                    anim2d_res_request_load(&item->sounds[group->members[i].index], item->time);
                }
                voice->mode |= 1;
            }
            voice->unk05 = key->unk05;
            voice->unk08 = key->arg.b[1];
            UnkVoice_SetUnkBE(voice, group->members[0].unk01);
            result = voice;
        }
        /* fall through */
    default:
        if (item->flags & 0x8000) {
            break;
        }
        if (key->value) {
            key->value = g_frame_time + key->value * (60.0f / item->rate * item->speed);
        }
        anim2d_inst_apply_key(voice, item, key->type, &key->arg, key->value);
        break;
    }
    UnkKey_Stop(key);
    UnkKey_Clear(key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_run_group);
#endif

#ifdef NON_MATCHING
/* anim2d_key_run_res for the item's sub-items (kind 2 sounds at 0x108): type 0 stops the voice and
 * its sound, type 1 starts sub-item arg.b[0], other types go to anim2d_inst_apply_key. */
Anim2DInst *anim2d_key_run_sub(UnkKey *key, void *target, Anim2DInst *voice) {
    Anim2DInst *result;
    Anim2D *item;
    Anim2DRes *sound;

    if (!(key->mode & 1)) {
        return NULL;
    }
    item = (Anim2D *)target;
    result = NULL;
    switch (key->type) {
    case 0:
        if (item->flags & 0x20000000) {
            break;
        }
        sound = &item->subs[voice->unk08];
        if (sound->count != 0) {
            sound->count--;
        }
        if (sound->count <= 0 && !(sound->flags & 1)) {
            anim2d_res_release(sound);
        }
        UnkVoice_Destroy(voice);
        item->flags |= 0x800;
        break;
    case 1:
        if ((item->flags & 0x20000000) && anim2d_find_inst_id(item, key->unk05)) {
            break;
        }
        sound = &item->subs[key->arg.b[0]];
        if (!(item->flags & 0x8000)) {
            if (!anim2d_res_acquire(sound, 0)) {
                return (Anim2DInst *)-1;
            }
            if (!anim2d_can_acquire_all(g_anim2d->items[sound->handle.index])) {
                return (Anim2DInst *)-1;
            }
            if (item->flags & 0x10000) {
                sound->flags |= 1;
            }
            if (!anim2d_inst_create_anim(voice, sound)) {
                return (Anim2DInst *)-1;
            }
        } else {
            anim2d_res_request_load(sound, item->time);
            voice->mode |= 1;
        }
        voice->unk05 = key->unk05;
        result = voice;
        voice->unk08 = key->arg.b[0];
        break;
    default:
        if (item->flags & 0x8000) {
            break;
        }
        if (key->value) {
            key->value = g_frame_time + key->value * (60.0f / item->rate * item->speed);
        }
        anim2d_inst_apply_key(voice, item, key->type, &key->arg, key->value);
        break;
    }
    UnkKey_Stop(key);
    UnkKey_Clear(key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_key_run_sub);
#endif

/* File queue callback for kind 0/1 resources: creates the object once the first loaded request
 * has no smaller priority value and the animations' texture total stays under 0x200000 bytes.
 * Returns 1 when created, -1 when not yet. */
#ifdef NON_MATCHING
s32 anim2d_res_on_loaded(UnkSoundReq *req) {
    Anim2DRes *sound = req->owner;
    u32 id = req->index | (req->table << 16);
    UnkDriverInfo info;

    file_queue_get_waiting(g_file_queue, &info, 0);
    if (info.priority < req->priority) {
        return -1;
    }
    if (req->size + anim2d_mgr_texture_bytes(g_anim2d) >= 0x200000) {
        return -1;
    }
    return anim2d_res_create_2d(sound, &id, req->unk0C) ? 1 : -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_res_on_loaded);
#endif

/* As anim2d_res_on_loaded, and marks the sound (flags bit 0) once started. */
s32 anim2d_res_on_loaded_mark(UnkSoundReq *req) {
    Anim2DRes *sound = req->owner;
    u32 id = req->index | (req->table << 16);
    UnkDriverInfo info;
    s32 result;

    file_queue_get_waiting(g_file_queue, &info, 0);
    if (info.priority < req->priority) {
        result = -1;
    } else if (req->size + anim2d_mgr_texture_bytes(g_anim2d) >= 0x200000) {
        result = -1;
    } else {
        if (!anim2d_res_create_2d(sound, &id, req->unk0C)) {
            result = -1;
        } else {
            result = 1;
        }
    }
    if (result <= 0) {
        return result;
    }
    req->owner->flags |= 1;
    return 1;
}

#ifdef NON_MATCHING
/* File queue callback for kind 2 resources: creates the nested animation (the game inlines
 * anim2d_res_create_anim here), then queues every resource of it, with these callbacks. */
s32 anim2d_res_on_loaded_anim(UnkSoundReq *req) {
    u32 id = (req->table << 16) | req->index;
    Anim2DRes *sound = req->owner;
    UnkSoundReq sub;
    Anim2D *item;
    s32 started;
    s32 i;
    s32 sid;

    started = anim2d_res_create_anim(sound, &id, req->unk0C);
    item = g_anim2d->items[sound->handle.index];
    for (i = 0; i < item->soundCount; i++) {
        if (item->sounds[i].id == 0xFFFF) {
            continue;
        }
        memset(&sub, 0, sizeof(sub));
        sub.priority = req->priority;
        sid = item->sounds[i].id;
        sub.table = g_anim2d_res_tables[(sid >> 8) & 0xFF];
        sub.index = (sid & 0xFF) + g_anim2d_res_bases[(sid >> 8) & 0xFF];
        if (started) {
            sub.owner = &item->sounds[i];
            sub.callback = anim2d_res_on_loaded_mark;
        }
        file_queue_add(g_file_queue, &sub);
    }
    for (i = 0; i < item->subCount; i++) {
        if (item->subs[i].id == 0xFFFF) {
            continue;
        }
        memset(&sub, 0, sizeof(sub));
        sub.priority = req->priority;
        sid = item->subs[i].id;
        sub.table = g_anim2d_sub_tables[(sid >> 8) & 0xFF];
        sub.index = (sid & 0xFF) + g_anim2d_sub_bases[(sid >> 8) & 0xFF];
        if (started) {
            sub.owner = &item->subs[i];
            sub.callback = anim2d_res_on_loaded_anim;
        }
        file_queue_add(g_file_queue, &sub);
    }
    return started;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", anim2d_res_on_loaded_anim);
#endif

/* Grows a key array to `count` entries, constructing the new keys (anim2d_inst_array_grow's twin). */
u32 anim2d_key_array_grow(UnkKey ***keys, u32 *count, u32 newCount) {
    UnkKey *key;
    u32 added;
    u32 i;
    UnkKey **array;

    if (*count >= newCount) {
        return *count;
    }
    array = (UnkKey **)operator_new(newCount * sizeof(UnkKey *));
    if (*keys != NULL) {
        memcpy(array, *keys, *count * sizeof(UnkKey *));
        if (*keys != NULL) {
            func_0014F610(*keys);
        }
    }
    added = newCount - *count;
    for (i = 0; i < added; i++) {
        key = (UnkKey *)operator_new(sizeof(UnkKey));
        if (key != NULL) {
            key->mode = 0;
            UnkKey_Clear(key);
        }
        array[*count + i] = key;
    }
    *keys = array;
    *count = newCount;
    return newCount;
}

/* Sort order for keys: active keys (mode bit 0) first, then by (type != 0, format, byte 0x05,
 * type) as one unsigned number. */
s32 anim2d_key_compare(UnkKey **pa, UnkKey **pb) {
    UnkKey *a = *pa;
    UnkKey *b = *pb;
    u32 on = a->mode & 1;
    u32 ka;
    u32 kb;

    if (on && !(b->mode & 1)) {
        return -1;
    }
    if (!on && !(b->mode & 1)) {
        return 0;
    }
    if (!on && (b->mode & 1)) {
        return 1;
    }
    ka = (a->type | (a->unk05 << 8) | (a->format << 16)) | ((u8)(a->type ? 1 : 0) << 24);
    kb = (b->type | (b->unk05 << 8) | (b->format << 16)) | ((u8)(b->type ? 1 : 0) << 24);
    if (ka < kb) {
        return -1;
    }
    return kb < ka;
}

/* Checks that every sound of the item, and every sub-item's sounds, can start (dry run of
 * anim2d_res_acquire); returns 0 at the first that can't. */
s32 anim2d_can_acquire_all(Anim2D *item) {
    s32 i;
    s32 j;

    for (i = 0; i < item->soundCount; i++) {
        if (item->sounds[i].id == 0xFFFF) {
            continue;
        }
        if (!anim2d_res_acquire(&item->sounds[i], 1)) {
            return 0;
        }
    }
    for (j = 0; j < item->subCount; j++) {
        if (item->subs[j].id == 0xFFFF) {
            continue;
        }
        if (!anim2d_res_acquire(&item->subs[j], 1)) {
            return 0;
        }
        if (!anim2d_can_acquire_all(g_anim2d->items[item->subs[j].handle.index])) {
            return 0;
        }
    }
    return 1;
}
