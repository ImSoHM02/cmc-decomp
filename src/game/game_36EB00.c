#include "common.h"
#include <string.h>

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The 0xC4-byte object at D_00503A40, created by func_0036EB00. */
typedef struct UnkKeyMgr {
    /* 0x00 */ struct UnkKeyItem *items[32];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 data[8];
    /* 0xA4 */ f32 values[8];
} UnkKeyMgr;

/* A sound object: an item of D_00503A40 (bank kind 2), and the target keys are applied to
 * (func_0036F660, func_00372060, func_003722A0, func_00372D30). */
typedef struct UnkKeyItem {
    /* 0x000 */ char pad00[0x38];
    /* 0x038 */ u32 flags;
    /* 0x03C */ char pad3C[0x10];
    /* 0x04C */ f32 volume;
    /* 0x050 */ char pad50[0x10];
    /* 0x060 */ char anim60[0x40];
    /* 0x0A0 */ f32 unkA0;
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
    /* 0x100 */ struct UnkSound *sounds;
    /* 0x104 */ s32 subCount;
    /* 0x108 */ struct UnkSound *subs;
    /* 0x10C */ char pad10C[4];
    /* 0x110 */ struct UnkSoundGroup *groups;
} UnkKeyItem;

typedef UnkKeyItem UnkKeyTarget;

/* A member of a sound group: the index of a sound in the item's array, and a byte the first
 * member passes to the bank entry at 0xBE. */
typedef struct UnkSoundGroupMember {
    /* 0x00 */ u8 index;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ char pad02[6];
} UnkSoundGroupMember;

/* A group of the item's sounds that one voice plays together (func_00372750). */
typedef struct UnkSoundGroup {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 count;
    /* 0x08 */ UnkSoundGroupMember *members;
} UnkSoundGroup;

/* A key's header byte: its value type (0-3) and the byte count of its data. */
typedef struct UnkKeyHeader {
    u8 type : 5;
    u8 size : 3;
} UnkKeyHeader;

/* What func_0036ECD0 and func_0036EE80 read in front of a key's value. */
typedef struct UnkKeyInfo {
    /* 0x00 */ u8 index;
    /* 0x01 */ u8 pad01;
    /* 0x02 */ u16 value16;
    /* 0x04 */ u32 value32;
} UnkKeyInfo;

/* What func_0036EFB0 and func_0036F370 read in front of a key's value, by key type. */
typedef union UnkKeyArg {
    UnkKeyInfo info;
    u16 h;
    u8 b[5];
    s32 w;
} UnkKeyArg;

/* A key read from a script stream (func_00371F40): format 0-7 picks the reader. */
typedef struct UnkKey {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u8 format;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 type;
    /* 0x07 */ s8 state;
    /* 0x08 */ f32 value;
    /* 0x0C */ UnkKeyArg arg;
} UnkKey;

/* A sound handle (0x10 bytes): a sound id, the bank kind that plays it (0, 1, 2; 0xFF none) and
 * the playing handle (0xFFFF in the low half when idle). */
typedef union UnkSoundHandle {
    s32 all;
    u16 index;
} UnkSoundHandle;

typedef struct UnkSound {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u16 id;
    /* 0x06 */ u8 kind;
    /* 0x07 */ u8 flags;
    /* 0x08 */ UnkSoundHandle handle;
    /* 0x0C */ s32 count;
} UnkSound;

/* A 0xC-byte object that owns an allocation at 0x08 (func_00370EC0 to func_00370F60). */
typedef struct UnkBuffer {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ void *data;
} UnkBuffer;

/* The request func_00370720 and func_00370D30 pass to the sound driver. */
typedef struct UnkSoundReq {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u16 volume;
    /* 0x08 */ u16 bank;
    /* 0x0A */ u16 index;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u32 size;
    /* 0x14 */ char pad14[4];
    /* 0x18 */ UnkSound *owner;
    /* 0x1C */ s32 (*callback)(struct UnkSoundReq *req);
} UnkSoundReq;

/* What func_003B8D80 reports about the sound driver. */
typedef struct UnkDriverInfo {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u16 free;
    /* 0x08 */ char pad08[0x24];
} UnkDriverInfo;

typedef struct UnkBankRecord {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ u32 unk04;
    /* 0x08 */ char pad08[0x38];
    /* 0x40 */ u16 unk40;
    /* 0x42 */ char pad42[4];
    /* 0x46 */ u16 unk46;
    /* 0x48 */ char pad48[6];
    /* 0x4E */ u16 unk4E;
} UnkBankRecord;

typedef struct UnkBankEntry {
    /* 0x00 */ char pad00[0x30];
    /* 0x30 */ u32 flags;
    /* 0x34 */ char pad34[4];
    /* 0x38 */ char unk38[0x5C];
    /* 0x94 */ s32 unk94;
    /* 0x98 */ char pad98[8];
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ char padA4[8];
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ char padB0[8];
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ u16 record;
    /* 0xBE */ u16 unkBE;
    /* 0xC0 */ char padC0[4];
    /* 0xC4 */ f32 unkC4;
    /* 0xC8 */ f32 unkC8;
} UnkBankEntry;

typedef struct UnkVec4f {
    f32 x, y, z, w;
} UnkVec4f;

/* A voice started from a playing sound (func_00371350, func_00371580). */
typedef struct UnkVoice {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u8 kind;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u16 handle;
    /* 0x0C */ s32 count;
} UnkVoice;

/* The object at D_004FE0D0 (bank kind 0). */
typedef struct UnkBank0 {
    /* 0x0000 */ UnkBankEntry *entries[0x500];
    /* 0x1400 */ UnkBankRecord *records[1];
} UnkBank0;
/* An entry of the D_005032D0 array (bank kind 1). */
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
    /* 0x78 */ char unk78[0x10];
    /* 0x88 */ u32 unk88;
    /* 0x8C */ char pad8C[0x10];
} UnkBank1Chan;

/* An entry of the D_005032D0 array (bank kind 1). */
typedef struct UnkBank1Entry {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ UnkBank1Chan chan;
} UnkBank1Entry;

extern "C" {

extern UnkKeyMgr *D_00503A40;
extern UnkBank0 *D_004FE0D0;
extern UnkBank1Entry *D_005032D0;
extern void *D_005056F0;
extern u8 D_00503A50[256];
extern s16 D_00503B50[256];
extern u8 D_00503D50[256];
extern s16 D_00503E50[256];

void func_0014F780(void *p);
void func_0031D990(UnkBank0 *bank, u16 handle);
s32 func_0033E930(void *arg);
void func_00340150(UnkBank1Entry *bank, u16 handle);
s32 func_003764C0(void *item, s32 arg1);
void func_003774C0(UnkKeyMgr *mgr, u16 handle);
s32 func_003B8C70(void *driver, UnkSoundReq *req, s32 arg2);
void func_003B9430(u8 *banks, s16 *bases);
void func_003B9440(u8 *banks, s16 *bases);

UnkSound *func_00370690(UnkSound *sound);
UnkSound *func_003706C0(UnkSound *sound, s32 flags);
s32 func_00370720(UnkSound *sound, s32 arg1);
s32 func_00370970(UnkSound *sound, s32 arg1);
void func_00370A60(UnkSound *sound);
void func_00370A90(UnkSound *sound);
s32 func_00370B50(UnkSound *sound, u32 *id, s32 arg2);
s32 func_00370C90(UnkSound *sound, u32 *id, s32 arg2);
void func_00370D30(UnkSound *sound, f32 volume);
UnkBuffer *func_00370EC0(UnkBuffer *buf);
UnkBuffer *func_00370EF0(UnkBuffer *buf, s32 flags);
void func_00370F50(UnkBuffer *buf);
void func_00370F60(UnkBuffer *buf);
void func_0014F610(void *p);
s32 func_0031EAB0(UnkBank0 *bank);
s32 func_0031D7E0(UnkBank0 *bank, s32 handle, u32 *id, s32 arg3, u32 flags);
s32 func_003401E0(UnkBank1Entry *bank);
void func_00340090(UnkBank1Entry *bank, s32 handle, u32 *id, s32 arg3, u32 flags);
s32 func_00377530(UnkKeyMgr *mgr);
void func_00377390(UnkKeyMgr *mgr, s32 handle, u32 *id, s32 arg3);
void func_003B8AF0(void *driver, UnkSoundReq *req);
s32 func_00373130(UnkSoundReq *req);
s32 func_003731F0(UnkSoundReq *req);
void func_003B8D80(void *driver, UnkDriverInfo *info, s32 arg2);
u32 func_00377310(UnkKeyMgr *mgr);
s32 func_003732D0(UnkSoundReq *req);
void func_00370FA0(UnkVoice *voice, s32 *out, s32 arg2);
void func_00371100(UnkVoice *voice, s32 arg1);
void func_003711D0(UnkVoice *voice, s32 value);
s32 func_00371350(UnkVoice *voice, UnkSound *sound);
s32 func_00371580(UnkVoice *voice, UnkSound *sound);
void func_0031C4C0(UnkBankEntry *entry, u32 mask, s32 on);
void func_0031CBC0(UnkBankEntry *entry, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7);
void func_0031D1F0(UnkBankEntry *entry, f32 *out);
void func_0031D2A0(UnkBankEntry *entry, f32 *out);
void func_0031D490(UnkBankEntry *entry, s32 on);
void func_0031FDB0(void *arg, s32 arg1);
void func_0033E6D0(void *arg, f32 *out);
void func_0033E9C0(void *arg, s32 on);
void func_0033EA00(void *arg, u32 mask, s32 on);
void func_00373860(UnkKeyItem *item, s32 on);
void func_003738B0(UnkKeyItem *item, s32 arg1);
void func_00373B40(UnkKeyItem *item, u32 mask, s32 on);
void func_003768F0(UnkKeyItem *item, u32 mask);
void func_003716B0(UnkVoice *voice, UnkKeyItem *obj, u8 type, UnkKeyArg *arg, f32 value);
void func_0036F750(UnkKeyItem *obj, UnkVoice *voice, UnkBankEntry *entry, u8 type, UnkKeyArg *arg,
                   f32 value);
void func_0036FD50(UnkKeyItem *obj, UnkVoice *voice, UnkBank1Chan *chan, u8 type, UnkKeyArg *arg,
                   f32 value);
void func_003701D0(UnkKeyItem *owner, UnkVoice *voice, UnkKeyItem *item, u8 type, UnkKeyArg *arg,
                   f32 value);
s32 func_00371E20(const void *pa, const void *pb);
s32 func_00371EB0(const void *pa, const void *pb);
void *bsearch(const void *key, const void *base, u32 n, u32 size,
              s32 (*compare)(const void *, const void *));
UnkVoice *func_00371B20(UnkVoice **voices, u32 count, u8 priority);
UnkVoice *func_00371CA0(UnkVoice **voices, u32 count, u8 order);
u8 *func_00371F40(UnkKey *key, u8 *src, u8 *def);
s32 func_00373660(UnkKey **pa, UnkKey **pb);
u8 func_00372060(UnkKey *key, UnkKeyTarget *target);
u32 func_00371840(UnkVoice ***voices, u32 *count, u32 newCount);
u32 func_00371980(UnkVoice ***voices, u32 *count);
u32 func_00373530(UnkKey ***keys, u32 *count, u32 newCount);
s32 func_00373750(UnkKeyItem *item);
UnkVoice *func_003722A0(UnkKey *key, void *target, UnkVoice *voice);
UnkVoice *func_00372750(UnkKey *key, void *target, UnkVoice *voice);
UnkVoice *func_00372D30(UnkKey *key, void *target, UnkVoice *voice);
s32 func_00376EA0(UnkKeyItem *item, u8 index);
void func_0031CEE0(UnkBankEntry *entry, s32 arg1);
void func_002B04E0(void *obj, s32 time, s32 mode, f32 target);
void func_002B0540(void *obj, s32 time, s32 mode, f32 target);
void func_002B0160(void *obj, s32 time, s32 mode, f32 target);
void func_002B0210(void *obj, s32 time, s32 mode, f32 target);
void func_002B0DA0(void *obj, UnkVec4f *target, s32 time, s32 mode);
void func_003747E0(UnkKeyItem *owner);
void func_0033EB40(void *chan, s32 index, u8 *rgba, s32 time, s32 mode);
void func_0031CF30(UnkBankEntry *entry, s32 time, s32 mode, f32 value);
void func_0031CFF0(UnkBankEntry *entry, s32 time, s32 mode, f32 value);
void func_0031CE10(UnkBankEntry *entry, s32 index, u8 alpha, s32 time, s32 mode);
void func_0031CDB0(UnkBankEntry *entry, s32 index, u8 *rgba, s32 time, s32 mode);
void func_0031BF50(UnkBankRecord *record, s32 arg1);
extern f32 D_0049339C;

void *func_0014F420(u32 size);
UnkKeyMgr *func_003771E0(UnkKeyMgr *mgr);
void func_00377260(UnkKeyMgr *mgr, s32 flags);
void func_00370540(UnkKeyMgr *mgr);

void func_0036EB00(void);
void func_0036EB50(void);
u8 *func_0036EB90(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg);
u8 *func_0036ECD0(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info);
u8 *func_0036EE80(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info);
u8 *func_0036EFB0(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg);
u8 *func_0036F370(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg);
s32 func_0036F660(UnkKeyTarget *target, u8 type, UnkKeyArg *arg, f32 value);
s32 func_003B9450(UnkKeyTarget *target, u32 type, s32 data, f32 value);

}

/* Inline members of the key and voice classes. The game repeats each body where it constructs,
 * resets or deletes one (func_00371840, func_00371980, func_00371B20, func_00372060,
 * func_00373530, ...); they are written once here and used only in NON_MATCHING code. */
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

static inline void UnkVoice_Clear(UnkVoice *voice) {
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
static inline void UnkVoice_Destroy(UnkVoice *voice) {
    if (voice->mode & 1) {
        if (voice->handle != 0xFFFF) {
            switch (voice->kind) {
            case 0:
                func_0031D990(D_004FE0D0, voice->handle);
                break;
            case 1:
                func_00340150(D_005032D0, voice->handle);
                break;
            case 2:
                func_003774C0(D_00503A40, voice->handle);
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
 * repeats this block in func_003722A0 and func_00372750, with the argument loaded first. */
static inline void UnkVoice_SetUnkBE(UnkVoice *voice, u16 value) {
    u32 handle;

    if ((voice->mode & 1) && (handle = voice->handle) != 0xFFFF) {
        switch (voice->kind) {
        case 0: {
            UnkBankEntry *entry = D_004FE0D0->entries[handle];

            entry->unkBE = value;
            entry->flags |= 3;
            func_0031CEE0(D_004FE0D0->entries[voice->handle], -1);
            break;
        }
        case 1:
        case 2:
            break;
        }
    }
}

void func_0036EB00(void) {
    UnkKeyMgr *mgr;

    if (D_00503A40 == NULL) {
        mgr = (UnkKeyMgr *)func_0014F420(sizeof(UnkKeyMgr));
        if (mgr != NULL) {
            mgr = func_003771E0(mgr);
        }
        D_00503A40 = mgr;
        func_00370540(mgr);
    }
}

void func_0036EB50(void) {
    if (D_00503A40 != NULL) {
        func_00377260(D_00503A40, 1);
    }
    D_00503A40 = NULL;
}

u8 *func_0036EB90(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg) {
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

u8 *func_0036ECD0(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info) {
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

u8 *func_0036EE80(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info) {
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
u8 *func_0036EFB0(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_0036EFB0);
#endif

#ifdef NON_MATCHING
u8 *func_0036F370(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_0036F370);
#endif

/* Stores a key's data in slot `index` (0-7): in the target's own table when flag 0x20000000
 * is set, else in D_00503A40 with its value. Other slots, and negative values, go to
 * func_003B9450. */
s32 func_0036F660(UnkKeyTarget *target, u8 type, UnkKeyArg *arg, f32 value) {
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
        D_00503A40->data[index] = data;
        D_00503A40->values[index] = value;
    }
    return func_003B9450(target, index, data, value);
}

#ifdef NON_MATCHING
/* func_0036FD50 for a kind 0 bank entry: 1 resets it, 2-6 animate its values, 7 and 11 set its
 * mode bits and fade (func_0031CE10, func_0031CDB0), 8 sets bits 0x10000 and 0x20000, 12 and 13
 * animate the values at 0xC4 and 0xC8 by arg.w divided by the record's 0x46 or 0x4E. */
void func_0036F750(UnkKeyItem *owner, UnkVoice *voice, UnkBankEntry *entry, u8 type,
                   UnkKeyArg *arg, f32 time) {
    UnkVec4f target;
    u8 colour[4];
    s32 index;

    switch (type) {
    case 1:
        func_0031D490(entry, 1);
        func_0031C4C0(entry, 0x20000000, 1);
        func_0031CF30(entry, 0, 0, 0.0f);
        func_0031CFF0(entry, 0, 0, 0.0f);
        return;
    case 2:
        func_002B04E0(entry, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 3:
        func_002B0540(entry, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 4:
        func_002B0160(entry, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 5:
        func_002B0210(entry, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 6:
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 3.141592f * (s16)arg->h / 180.0f;
        target.w = 1.0f;
        func_002B0DA0(entry, &target, (s32)time, 0x200400);
        break;
    case 7:
        func_0031C4C0(entry, 0x60000000, 0);
        switch (arg->b[1]) {
        case 0:
        case 1:
            func_0031C4C0(entry, 0x20000000, 1);
            break;
        case 2:
        case 4:
            func_0031C4C0(entry, 0x40000000, 1);
            break;
        case 3:
            func_0031C4C0(entry, 0x60000000, 1);
            break;
        }
        func_0031CE10(entry, -1, (arg->b[0] << 7) / 16, (s32)time, 0x200400);
        break;
    case 8:
        if (arg->b[0]) {
            func_0031C4C0(entry, 0x10000, 1);
        } else {
            func_0031C4C0(entry, 0x10000, 0);
        }
        if (arg->b[1]) {
            func_0031C4C0(entry, 0x20000, 1);
        } else {
            func_0031C4C0(entry, 0x20000, 0);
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
        func_0031CDB0(entry, arg->b[0], colour, (s32)time, 0x200400);
        break;
    case 12:
        func_0031BF50(D_004FE0D0->records[entry->record], 1);
        func_0031CF30(entry, (s32)time, 0x200400,
                      entry->unkC4 + (f32)arg->w / D_004FE0D0->records[entry->record]->unk46);
        break;
    case 13:
        func_0031BF50(D_004FE0D0->records[entry->record], 1);
        func_0031CFF0(entry, (s32)time, 0x200400,
                      entry->unkC8 + (f32)arg->w / D_004FE0D0->records[entry->record]->unk4E);
        break;
    case 14:
        voice->mode |= 2;
        voice->unk07 = arg->b[0];
        func_003747E0(owner);
        break;
    case 15:
        index = arg->b[0];
        if (index >= 0 && index < owner->enableCount && owner->enabled[index]) {
            func_0031FDB0(entry->unk38, index);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_0036F750);
#endif

#ifdef NON_MATCHING
/* func_003701D0 for a kind 1 voice channel: 2-6 animate its values, 7 picks one of three mode
 * bits (0x20000000, 0x40000000, 0x60000000) by arg.b[1] and fades to grey 0xCD with alpha
 * arg.b[0] * 8, 8 sets bits 0x10000 and 0x20000, 10 sets the voice's byte 0x06, 11 fades to the
 * colour arg.b[1..3] * 205 / 255 with alpha arg.b[4] * 128 / 255, 14 marks the voice, 15 calls
 * func_0031FDB0 on the channel when the owner's enable byte allows it. */
void func_0036FD50(UnkKeyItem *owner, UnkVoice *voice, UnkBank1Chan *chan, u8 type,
                   UnkKeyArg *arg, f32 time) {
    UnkVec4f target;
    u8 colour[4];
    u8 grey[4];
    s32 index;

    switch (type) {
    case 2:
        func_002B04E0(chan, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 3:
        func_002B0540(chan, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 4:
        func_002B0160(chan, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 5:
        func_002B0210(chan, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 6:
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 3.141592f * (s16)arg->h / 180.0f;
        target.w = 1.0f;
        func_002B0DA0(chan, &target, (s32)time, 0x200400);
        break;
    case 7:
        func_0033EA00(chan, 0x60000000, 0);
        switch (arg->b[1]) {
        case 0:
        case 1:
            func_0033EA00(chan, 0x20000000, 1);
            break;
        case 2:
        case 4:
            func_0033EA00(chan, 0x40000000, 1);
            break;
        case 3:
            func_0033EA00(chan, 0x60000000, 1);
            break;
        }
        grey[0] = 0xCD;
        grey[1] = 0xCD;
        grey[2] = 0xCD;
        grey[3] = (arg->b[0] << 7) / 16;
        func_0033EB40(chan, -1, grey, (s32)time, 0x200400);
        break;
    case 8:
        if (arg->b[0]) {
            func_0033EA00(chan, 0x10000, 1);
        } else {
            func_0033EA00(chan, 0x10000, 0);
        }
        if (arg->b[1]) {
            func_0033EA00(chan, 0x20000, 1);
        } else {
            func_0033EA00(chan, 0x20000, 0);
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
        func_0033EB40(chan, arg->b[0], colour, (s32)time, 0x200400);
        break;
    case 14:
        voice->mode |= 2;
        voice->unk07 = arg->b[0];
        func_003747E0(owner);
        break;
    case 15:
        index = arg->b[0];
        if (index >= 0 && index < owner->enableCount && owner->enabled[index]) {
            func_0031FDB0(chan->unk78, index);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_0036FD50);
#endif

#ifdef NON_MATCHING
/* Applies a key of type `type` to a kind 2 sound item: 2-6 animate its values towards the
 * argument over `time` frames (6 as an angle in degrees), 8 sets item flags 0x1000000 and
 * 0x2000000, 10 sets the voice's byte 0x06, 14 marks the voice and calls func_003747E0,
 * 15 calls func_003738B0 when the owner's enable byte allows it, 30 and 31 animate the value
 * at 0x60 to minus the argument. */
void func_003701D0(UnkKeyItem *owner, UnkVoice *voice, UnkKeyItem *item, u8 type,
                   UnkKeyArg *arg, f32 time) {
    UnkVec4f target;
    s32 index;

    switch (type) {
    case 2:
        func_002B04E0(item, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 3:
        func_002B0540(item, (s32)time, 0x200400, (s16)arg->h);
        break;
    case 4:
        func_002B0160(item, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 5:
        func_002B0210(item, (s32)time, 0x200400, arg->h / 100.0f);
        break;
    case 6:
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 3.141592f * (s16)arg->h / 180.0f;
        target.w = 1.0f;
        func_002B0DA0(item, &target, (s32)time, 0x200400);
        break;
    case 8:
        if (arg->b[0]) {
            func_00373B40(item, 0x1000000, 1);
        } else {
            func_00373B40(item, 0x1000000, 0);
        }
        if (arg->b[1]) {
            func_00373B40(item, 0x2000000, 1);
        } else {
            func_00373B40(item, 0x2000000, 0);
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
        func_003747E0(owner);
        break;
    case 15:
        index = arg->b[0];
        if (index >= 0 && index < owner->enableCount && owner->enabled[index]) {
            func_003738B0(item, index);
        }
        break;
    case 30:
        func_002B04E0(item->anim60, 0, 0, -(f32)(s16)arg->h);
        break;
    case 31:
        func_002B0540(item->anim60, 0, 0, -(f32)(s16)arg->h);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003701D0);
#endif

/* Fills the two sound id tables: bank 3 and base id << 8 for each high byte of an id. */
#ifdef NON_MATCHING
void func_00370540(UnkKeyMgr *mgr) {
    s32 i;

    for (i = 0; i < 256; i++) {
        D_00503A50[i] = 3;
        D_00503B50[i] = i << 8;
        D_00503D50[i] = 3;
        D_00503E50[i] = i << 8;
    }
    func_003B9430(D_00503A50, D_00503B50);
    func_003B9440(D_00503D50, D_00503E50);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370540);
#endif

UnkSound *func_00370690(UnkSound *sound) {
    func_00370A60(sound);
    return sound;
}

UnkSound *func_003706C0(UnkSound *sound, s32 flags) {
    if (sound != NULL) {
        func_00370A90(sound);
        if ((s16)flags > 0) {
            func_0014F780(sound);
        }
    }
    return sound;
}

/* Starts the sound: kinds 0 and 1 look the id up in D_00503A50/D_00503B50, kind 2 in
 * D_00503D50/D_00503E50. */
#ifdef NON_MATCHING
s32 func_00370720(UnkSound *sound, s32 arg1) {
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
            req.bank = D_00503A50[(id >> 8) & 0xFF];
            req.index = (id & 0xFF) + D_00503B50[(id >> 8) & 0xFF];
            req.owner = sound;
            if (func_003B8C70(D_005056F0, &req, !arg1) < 0) {
                return 0;
            }
            if (arg1) {
                return 1;
            }
            id0 = (req.bank << 16) | req.index;
            func_00370B50(sound, &id0, req.unk0C);
            break;
        case 2:
            memset(&req, 0, sizeof(req));
            req.bank = D_00503D50[(id >> 8) & 0xFF];
            req.index = (id & 0xFF) + D_00503E50[(id >> 8) & 0xFF];
            req.owner = sound;
            if (func_003B8C70(D_005056F0, &req, !arg1) < 0) {
                return 0;
            }
            if (arg1) {
                return 1;
            }
            id1 = (req.bank << 16) | req.index;
            func_00370C90(sound, &id1, req.unk0C);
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
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370720);
#endif

s32 func_00370970(UnkSound *sound, s32 arg1) {
    u32 handle = sound->handle.index;
    UnkBankRecord *rec;

    if (handle == 0xFFFF) {
        return 0;
    }
    switch (sound->kind) {
    case 0:
        rec = D_004FE0D0->records[D_004FE0D0->entries[handle]->record];
        return rec->unk46 * rec->unk4E * rec->unk40 >> 3;
    case 1:
        return func_0033E930(&D_005032D0[handle].chan);
    case 2:
        if (arg1 == 0) {
            return func_003764C0(D_00503A40->items[handle], 0);
        }
        break;
    }
    return 0;
}

void func_00370A60(UnkSound *sound) {
    sound->mode = 0;
    sound->id = 0;
    sound->kind = 0xFF;
    sound->flags = 0;
    sound->handle.all = -1;
    sound->count = 0;
}

#ifdef NON_MATCHING
inline void func_00370A90(UnkSound *sound) {
    u16 handle = sound->handle.index;

    if (handle != 0xFFFF && !(sound->flags & 2)) {
        switch (sound->kind) {
        default:
            return;
        case 0:
            func_0031D990(D_004FE0D0, handle);
            break;
        case 1:
            func_00340150(D_005032D0, handle);
            break;
        case 2:
            func_003774C0(D_00503A40, handle);
            break;
        }
    }
    sound->flags &= ~1;
    sound->handle.all = -1;
    sound->count = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370A90);
#endif

/* Plays sound `id` in bank kind 1 (mode bit 1 set) or kind 0; mode bits 0 and 16 become play
 * flags 2 and 4. */
s32 func_00370B50(UnkSound *sound, u32 *id, s32 arg2) {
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
        handle = func_003401E0(D_005032D0);
        if (handle < 0) {
            return 0;
        }
        func_00340090(D_005032D0, handle, id, arg2, flags);
        sound->kind = 1;
        sound->handle.index = handle;
    } else {
        if (sound->mode & 1) {
            flags |= 2;
        }
        if (sound->mode & 0x10000) {
            flags |= 4;
        }
        handle = func_0031EAB0(D_004FE0D0);
        if (handle < 0) {
            return 0;
        }
        if (func_0031D7E0(D_004FE0D0, handle, id, arg2, flags)) {
            return 0;
        }
        sound->kind = 0;
        sound->handle.index = handle;
    }
    return 1;
}

/* Plays sound `id` in bank kind 2 (D_00503A40). */
inline s32 func_00370C90(UnkSound *sound, u32 *id, s32 arg2) {
    s32 handle;

    if (sound->handle.index != 0xFFFF) {
        return 0;
    }
    handle = func_00377530(D_00503A40);
    if (handle < 0) {
        return 0;
    }
    func_00377390(D_00503A40, handle, id, arg2);
    sound->kind = 2;
    sound->handle.index = handle;
    return 1;
}

/* Asks the sound driver to load the sound at `volume`; func_00373130 or func_003732D0 runs
 * when it is ready. */
#ifdef NON_MATCHING
void func_00370D30(UnkSound *sound, f32 volume) {
    UnkSoundReq req;

    if (sound->count == 0 && sound->handle.index == 0xFFFF && sound->id != 0xFFFF) {
        switch (sound->kind) {
        case 0:
        case 1:
            memset(&req, 0, sizeof(req));
            req.volume = (s32)volume;
            req.bank = D_00503A50[(sound->id >> 8) & 0xFF];
            req.index = (sound->id & 0xFF) + D_00503B50[(sound->id >> 8) & 0xFF];
            req.owner = sound;
            req.callback = func_00373130;
            func_003B8AF0(D_005056F0, &req);
            break;
        case 2:
            memset(&req, 0, sizeof(req));
            req.volume = (s32)volume;
            req.bank = D_00503D50[(sound->id >> 8) & 0xFF];
            req.index = (sound->id & 0xFF) + D_00503E50[(sound->id >> 8) & 0xFF];
            req.owner = sound;
            req.callback = func_003732D0;
            func_003B8AF0(D_005056F0, &req);
            break;
        }
    }
    sound->count++;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370D30);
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
void func_00370FA0(UnkVoice *voice, s32 *out, s32 arg2) {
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
            func_0031D2A0(D_004FE0D0->entries[handle], values);
        } else {
            func_0031D1F0(D_004FE0D0->entries[handle], values);
        }
        break;
    case 1:
        func_0033E6D0(&D_005032D0[handle].chan, values);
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
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370FA0);
#endif

#ifdef NON_MATCHING
void func_00371100(UnkVoice *voice, s32 arg1) {
    u32 handle;

    if ((voice->mode & 1) && (handle = voice->handle) != 0xFFFF) {
        switch (voice->kind) {
        case 0:
            func_0031FDB0(D_004FE0D0->entries[handle]->unk38, arg1);
            break;
        case 1:
            func_0031FDB0(D_005032D0[handle].chan.unk78, arg1);
            break;
        case 2:
            func_003738B0(D_00503A40->items[handle], arg1);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371100);
#endif

#ifdef NON_MATCHING
void func_003711D0(UnkVoice *voice, s32 value) {
    u32 handle;

    if ((voice->mode & 1) && (handle = voice->handle) != 0xFFFF) {
        switch (voice->kind) {
        case 0:
            D_004FE0D0->entries[handle]->unk94 = value;
            D_004FE0D0->entries[voice->handle]->unkA0 = value;
            D_004FE0D0->entries[voice->handle]->unkAC = value;
            D_004FE0D0->entries[voice->handle]->unkB8 = value;
            break;
        case 1:
            D_005032D0[handle].chan.unk4C = value;
            D_005032D0[voice->handle].chan.unk58 = value;
            D_005032D0[voice->handle].chan.unk64 = value;
            D_005032D0[voice->handle].chan.unk70 = value;
            break;
        case 2:
            D_00503A40->items[handle]->unkAC = value;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003711D0);
#endif

/* Starts a voice on a copy of a playing kind 0 or kind 1 sound. */
#ifdef NON_MATCHING
s32 func_00371350(UnkVoice *voice, UnkSound *sound) {
    u32 data;
    s32 handle;

    if (voice->mode & 1) {
        return 1;
    }
    switch (sound->kind) {
    case 0:
        data = D_004FE0D0->records[D_004FE0D0->entries[sound->handle.index]->record]->unk04;
        handle = func_0031EAB0(D_004FE0D0);
        if (handle < 0) {
            return 0;
        }
        if (func_0031D7E0(D_004FE0D0, handle, &data, 0, 0)) {
            return 0;
        }
        if (D_004FE0D0->entries[handle] != NULL) {
            func_0031CBC0(D_004FE0D0->entries[handle], 0, 0, 0, 0, 0x100, 0x100, 0);
        }
        func_0031C4C0(D_004FE0D0->entries[handle], 0x28000000, 1);
        func_0031D490(D_004FE0D0->entries[handle], 1);
        break;
    case 1:
        data = D_005032D0[sound->handle.index].chan.unk88;
        handle = func_003401E0(D_005032D0);
        if (handle < 0) {
            return 0;
        }
        func_00340090(D_005032D0, handle, &data, 0, 0);
        func_0033EA00(&D_005032D0[handle].chan, 0x24080000, 1);
        func_0033E9C0(&D_005032D0[handle].chan, 1);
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
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371350);
#endif

/* Starts a voice on a copy of a playing kind 2 sound. */
#ifdef NON_MATCHING
s32 func_00371580(UnkVoice *voice, UnkSound *sound) {
    u32 data;
    s32 handle;

    if (voice->mode & 1) {
        return 1;
    }
    switch (sound->kind) {
    case 2:
        data = D_00503A40->items[sound->handle.index]->unkDC;
        handle = func_00377530(D_00503A40);
        if (handle < 0) {
            return 0;
        }
        func_00377390(D_00503A40, handle, &data, 0);
        func_00373B40(D_00503A40->items[handle], 0x80800000, 1);
        func_00373860(D_00503A40->items[handle], 1);
        func_003768F0(D_00503A40->items[handle], 0x10000);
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
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371580);
#endif

/* Applies a key to the voice's sound; mode bits 0x4000 and 0x8000 lock some key types out. */
#ifdef NON_MATCHING
void func_003716B0(UnkVoice *voice, UnkKeyItem *obj, u8 type, UnkKeyArg *arg, f32 value) {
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
        func_0036F750(obj, voice, D_004FE0D0->entries[voice->handle], type, arg, value);
        break;
    case 1:
        func_0036FD50(obj, voice, &D_005032D0[voice->handle].chan, type, arg, value);
        break;
    case 2:
        func_003701D0(obj, voice, D_00503A40->items[voice->handle], type, arg, value);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003716B0);
#endif

#ifdef NON_MATCHING
/* Grows a voice array to `count` entries, constructing the new voices; returns the count. */
u32 func_00371840(UnkVoice ***voices, u32 *count, u32 newCount) {
    UnkVoice **array;
    UnkVoice *voice;
    u32 added;
    u32 i;

    if (*count >= newCount) {
        return *count;
    }
    array = (UnkVoice **)func_0014F420(newCount * sizeof(UnkVoice *));
    if (*voices != NULL) {
        memcpy(array, *voices, *count * sizeof(UnkVoice *));
        if (*voices != NULL) {
            func_0014F610(*voices);
        }
    }
    added = newCount - *count;
    for (i = 0; i < added; i++) {
        voice = (UnkVoice *)func_0014F420(sizeof(UnkVoice));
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
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371840);
#endif

#ifdef NON_MATCHING
/* Deletes every voice of the array and the array; returns 0 (the old count if there was no
 * array). */
u32 func_00371980(UnkVoice ***voices, u32 *count) {
    UnkVoice *voice;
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
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371980);
#endif

#ifdef NON_MATCHING
/* Finds the active voice with byte 0x05 equal to `priority` in an array sorted by
 * func_00371E20; the key is a local voice. */
UnkVoice *func_00371B20(UnkVoice **voices, u32 count, u8 priority) {
    UnkVoice key;
    UnkVoice *pkey;
    UnkVoice **found;
    UnkVoice *result;

    key.mode = 0;
    UnkVoice_Clear(&key);
    key.mode |= 1;
    key.unk05 = priority;
    pkey = &key;
    found = (UnkVoice **)bsearch(&pkey, voices, count, sizeof(UnkVoice *), func_00371E20);
    result = NULL;
    if (found != NULL) {
        result = *found;
    }
    UnkVoice_Destroy(&key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371B20);
#endif

#ifdef NON_MATCHING
/* As func_00371B20 on byte 0x06, in an array sorted by func_00371EB0. */
UnkVoice *func_00371CA0(UnkVoice **voices, u32 count, u8 order) {
    UnkVoice key;
    UnkVoice *pkey;
    UnkVoice **found;
    UnkVoice *result;

    key.mode = 0;
    UnkVoice_Clear(&key);
    key.mode |= 1;
    key.unk06 = order;
    pkey = &key;
    found = (UnkVoice **)bsearch(&pkey, voices, count, sizeof(UnkVoice *), func_00371EB0);
    result = NULL;
    if (found != NULL) {
        result = *found;
    }
    UnkVoice_Destroy(&key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371CA0);
#endif

/* Sort order: active voices (mode bit 0) first, then by the byte at 0x05, ascending. */
#ifdef NON_MATCHING
s32 func_00371E20(const void *pa, const void *pb) {
    UnkVoice *a = *(UnkVoice **)pa;
    UnkVoice *b = *(UnkVoice **)pb;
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
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371E20);
#endif

/* Sort order: active voices (mode bit 0) first, then by the byte at 0x06, descending. */
#ifdef NON_MATCHING
s32 func_00371EB0(const void *pa, const void *pb) {
    UnkVoice *a = *(UnkVoice **)pa;
    UnkVoice *b = *(UnkVoice **)pb;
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
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371EB0);
#endif

#ifdef NON_MATCHING
/* Reads a key from `src` (its format and the byte at 0x05 come from `def`) once; returns the
 * position after it. */
u8 *func_00371F40(UnkKey *key, u8 *src, u8 *def) {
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
        src = func_0036EB90(src, &header, &key->value, &key->arg);
        break;
    case 1:
    case 2:
    case 5:
        break;
    case 3:
        src = func_0036ECD0(src, &header, &key->value, &key->arg.info);
        break;
    case 4:
        src = func_0036EFB0(src, &header, &key->value, &key->arg);
        break;
    case 6:
        src = func_0036F370(src, &header, &key->value, &key->arg);
        break;
    case 7:
        src = func_0036EE80(src, &header, &key->value, &key->arg.info);
        break;
    }
    key->type = header.type;
    return src;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371F40);
#endif

/* Applies a read key to `target` once (state 1 when applied, -1 when refused), then counts its
 * value down by the frame time; resets the key when it runs out. */
#ifdef NON_MATCHING
u8 func_00372060(UnkKey *key, UnkKeyTarget *target) {
    f32 value;
    u8 ok;

    if (!(key->mode & 1)) {
        return 1;
    }
    value = key->value;
    if (target->flags & 0x8000) {
        UnkKey_Stop(key);
        UnkKey_Clear(key);
        return 1;
    }
    ok = 1;
    if (key->state <= 0) {
        if (value != 0.0f) {
            value = (1.0f + value) * (60.0f / target->rate * target->unkA0);
        }
        ok = func_0036F660(target, key->type, &key->arg, value);
        if (ok) {
            key->state = 1;
        } else {
            key->state = -1;
        }
    } else if (value <= 0.0f) {
        ok = func_0036F660(target, key->type, &key->arg, 0.0f);
    }
    if (ok) {
        if (key->value <= 0.0f) {
            UnkKey_Stop(key);
            UnkKey_Clear(key);
        } else {
            key->value -= target->unkA0 * (D_0049339C / (60.0f / target->rate));
        }
    }
    return ok;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00372060);
#endif

#ifdef NON_MATCHING
/* Runs a key on a voice of the item's own sounds: type 0 stops the voice and its sound, type 1
 * starts sound arg.b[0] on it, every type except 0 then goes to func_003716B0. Voices with mode
 * bit 2, and type 1 with sound 0xFF, go to func_00372750. Returns the voice, 0, or -1 when the
 * sound can't start. The game inlines func_00370A90 here. The item comes in untyped: the game
 * copies it to its saved register only after the first test, as a cast into a local does (a
 * typed parameter is copied at entry); the same in func_00372750 and func_00372D30. */
UnkVoice *func_003722A0(UnkKey *key, void *target, UnkVoice *voice) {
    UnkVoice *result;
    UnkKeyItem *item;
    UnkSound *sound;

    if (!(key->mode & 1)) {
        return NULL;
    }
    if (voice->mode & 4) {
        return func_00372750(key, target, voice);
    }
    result = NULL;
    item = (UnkKeyItem *)target;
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
            func_00370A90(sound);
        }
        UnkVoice_Destroy(voice);
        item->flags |= 0x800;
        break;
    case 1:
        if (key->arg.b[0] == 0xFF) {
            return func_00372750(key, item, voice);
        }
        if (!(item->flags & 0x20000000) || !func_00376EA0(item, key->unk05)) {
            sound = &item->sounds[key->arg.b[0]];
            if (!(item->flags & 0x8000)) {
                if (!func_00370720(sound, 0)) {
                    return (UnkVoice *)-1;
                }
                if (item->flags & 0x10000) {
                    sound->flags |= 1;
                }
                if (!func_00371350(voice, sound)) {
                    return (UnkVoice *)-1;
                }
            } else {
                func_00370D30(sound, item->volume);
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
            key->value = D_0049339C + key->value * (60.0f / item->rate * item->unkA0);
        }
        func_003716B0(voice, item, key->type, &key->arg, key->value);
        break;
    }
    UnkKey_Stop(key);
    UnkKey_Clear(key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003722A0);
#endif

#ifdef NON_MATCHING
/* func_003722A0 for sound groups: type 0 releases every sound of the voice's group, type 1
 * checks that the whole group arg.b[1] can start, starts it last member first and puts the
 * voice on the first member (mode bit 2); every type except 0 then goes to func_003716B0. */
UnkVoice *func_00372750(UnkKey *key, void *target, UnkVoice *voice) {
    UnkVoice *result;
    UnkKeyItem *item;
    UnkSoundGroup *group;
    UnkSound *sound;
    s32 i;
    u8 ok;

    if (!(key->mode & 1)) {
        return NULL;
    }
    item = (UnkKeyItem *)target;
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
                func_00370A90(sound);
            }
        }
        UnkVoice_Destroy(voice);
        item->flags |= 0x800;
        break;
    case 1:
        if (!(item->flags & 0x20000000) || !func_00376EA0(item, key->unk05)) {
            group = &item->groups[key->arg.b[1]];
            if (!(item->flags & 0x8000)) {
                for (i = 0; i < group->count; i++) {
                    sound = &item->sounds[group->members[i].index];
                    if (!func_00370720(sound, 1)) {
                        return (UnkVoice *)-1;
                    }
                }
                for (i = group->count - 1; i >= 0; i--) {
                    sound = &item->sounds[group->members[i].index];
                    func_00370720(sound, 0);
                    if (item->flags & 0x10000) {
                        sound->flags |= 1;
                    }
                }
                ok = 1;
                if (!(voice->mode & 1)) {
                    if (sound->kind != 0) {
                        ok = 1;
                    } else if (!func_00371350(voice, sound)) {
                        ok = 0;
                    } else {
                        voice->mode |= 4;
                        ok = 1;
                    }
                }
                if (!ok) {
                    return (UnkVoice *)-1;
                }
            } else {
                for (i = 0; i < group->count; i++) {
                    func_00370D30(&item->sounds[group->members[i].index], item->volume);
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
            key->value = D_0049339C + key->value * (60.0f / item->rate * item->unkA0);
        }
        func_003716B0(voice, item, key->type, &key->arg, key->value);
        break;
    }
    UnkKey_Stop(key);
    UnkKey_Clear(key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00372750);
#endif

#ifdef NON_MATCHING
/* func_003722A0 for the item's sub-items (kind 2 sounds at 0x108): type 0 stops the voice and
 * its sound, type 1 starts sub-item arg.b[0], other types go to func_003716B0. */
UnkVoice *func_00372D30(UnkKey *key, void *target, UnkVoice *voice) {
    UnkVoice *result;
    UnkKeyItem *item;
    UnkSound *sound;

    if (!(key->mode & 1)) {
        return NULL;
    }
    item = (UnkKeyItem *)target;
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
            func_00370A90(sound);
        }
        UnkVoice_Destroy(voice);
        item->flags |= 0x800;
        break;
    case 1:
        if ((item->flags & 0x20000000) && func_00376EA0(item, key->unk05)) {
            break;
        }
        sound = &item->subs[key->arg.b[0]];
        if (!(item->flags & 0x8000)) {
            if (!func_00370720(sound, 0)) {
                return (UnkVoice *)-1;
            }
            if (!func_00373750(D_00503A40->items[sound->handle.index])) {
                return (UnkVoice *)-1;
            }
            if (item->flags & 0x10000) {
                sound->flags |= 1;
            }
            if (!func_00371580(voice, sound)) {
                return (UnkVoice *)-1;
            }
        } else {
            func_00370D30(sound, item->volume);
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
            key->value = D_0049339C + key->value * (60.0f / item->rate * item->unkA0);
        }
        func_003716B0(voice, item, key->type, &key->arg, key->value);
        break;
    }
    UnkKey_Stop(key);
    UnkKey_Clear(key);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00372D30);
#endif

/* Driver callback for kind 0/1 sounds: starts the sound once the driver has room for it.
 * Returns 1 when started, -1 when not. */
#ifdef NON_MATCHING
s32 func_00373130(UnkSoundReq *req) {
    UnkSound *sound = req->owner;
    u32 id = (req->bank << 16) | req->index;
    UnkDriverInfo info;

    func_003B8D80(D_005056F0, &info, 0);
    if (info.free < req->volume) {
        return -1;
    }
    if (req->size + func_00377310(D_00503A40) >= 0x200000) {
        return -1;
    }
    return func_00370B50(sound, &id, req->unk0C) ? 1 : -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00373130);
#endif

/* As func_00373130, and marks the sound (flags bit 0) once started. */
#ifdef NON_MATCHING
s32 func_003731F0(UnkSoundReq *req) {
    UnkSound *sound = req->owner;
    u32 id = (req->bank << 16) | req->index;
    UnkDriverInfo info;
    s32 result;

    func_003B8D80(D_005056F0, &info, 0);
    if (info.free < req->volume) {
        result = -1;
    } else if (req->size + func_00377310(D_00503A40) >= 0x200000) {
        result = -1;
    } else {
        if (func_00370B50(sound, &id, req->unk0C)) {
            result = 1;
        } else {
            result = -1;
        }
    }
    if (result > 0) {
        req->owner->flags |= 1;
        return 1;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003731F0);
#endif

#ifdef NON_MATCHING
/* Driver callback for kind 2 sounds: starts the sound (the game inlines func_00370C90 here),
 * then requests every sound and sub-sound of its item, with these callbacks when it started. */
s32 func_003732D0(UnkSoundReq *req) {
    u32 id = (req->bank << 16) | req->index;
    UnkSound *sound = req->owner;
    UnkSoundReq sub;
    UnkKeyItem *item;
    s32 started;
    s32 i;
    s32 sid;

    started = func_00370C90(sound, &id, req->unk0C);
    item = D_00503A40->items[sound->handle.index];
    for (i = 0; i < item->soundCount; i++) {
        if (item->sounds[i].id == 0xFFFF) {
            continue;
        }
        memset(&sub, 0, sizeof(sub));
        sub.volume = req->volume;
        sid = item->sounds[i].id;
        sub.bank = D_00503A50[(sid >> 8) & 0xFF];
        sub.index = (sid & 0xFF) + D_00503B50[(sid >> 8) & 0xFF];
        if (started) {
            sub.owner = &item->sounds[i];
            sub.callback = func_003731F0;
        }
        func_003B8AF0(D_005056F0, &sub);
    }
    for (i = 0; i < item->subCount; i++) {
        if (item->subs[i].id == 0xFFFF) {
            continue;
        }
        memset(&sub, 0, sizeof(sub));
        sub.volume = req->volume;
        sid = item->subs[i].id;
        sub.bank = D_00503D50[(sid >> 8) & 0xFF];
        sub.index = (sid & 0xFF) + D_00503E50[(sid >> 8) & 0xFF];
        if (started) {
            sub.owner = &item->subs[i];
            sub.callback = func_003732D0;
        }
        func_003B8AF0(D_005056F0, &sub);
    }
    return started;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003732D0);
#endif

#ifdef NON_MATCHING
/* Grows a key array to `count` entries, constructing the new keys (func_00371840's twin). */
u32 func_00373530(UnkKey ***keys, u32 *count, u32 newCount) {
    UnkKey **array;
    UnkKey *key;
    u32 added;
    u32 i;

    if (*count >= newCount) {
        return *count;
    }
    array = (UnkKey **)func_0014F420(newCount * sizeof(UnkKey *));
    if (*keys != NULL) {
        memcpy(array, *keys, *count * sizeof(UnkKey *));
        if (*keys != NULL) {
            func_0014F610(*keys);
        }
    }
    added = newCount - *count;
    for (i = 0; i < added; i++) {
        key = (UnkKey *)func_0014F420(sizeof(UnkKey));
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
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00373530);
#endif

/* Sort order for keys: active keys (mode bit 0) first, then by (type != 0, format, byte 0x05,
 * type) as one unsigned number. */
#ifdef NON_MATCHING
s32 func_00373660(UnkKey **pa, UnkKey **pb) {
    UnkKey *a = *pa;
    UnkKey *b = *pb;
    u32 on = a->mode & 1;
    u32 ka;
    u32 kb;
    u8 ha;
    u8 hb;

    if (on && !(b->mode & 1)) {
        return -1;
    }
    if (!on && !(b->mode & 1)) {
        return 0;
    }
    if (!on && (b->mode & 1)) {
        return 1;
    }
    ha = a->type ? 1 : 0;
    hb = b->type ? 1 : 0;
    ka = (ha << 24) | (a->type | (a->unk05 << 8) | (a->format << 16));
    kb = (hb << 24) | (b->type | (b->unk05 << 8) | (b->format << 16));
    if (ka < kb) {
        return -1;
    }
    return kb < ka;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00373660);
#endif

#ifdef NON_MATCHING
/* Checks that every sound of the item, and every sub-item's sounds, can start (dry run of
 * func_00370720); returns 0 at the first that can't. */
s32 func_00373750(UnkKeyItem *item) {
    s32 i;

    for (i = 0; i < item->soundCount; i++) {
        if (item->sounds[i].id == 0xFFFF) {
            continue;
        }
        if (!func_00370720(&item->sounds[i], 1)) {
            return 0;
        }
    }
    for (i = 0; i < item->subCount; i++) {
        if (item->subs[i].id == 0xFFFF) {
            continue;
        }
        if (!func_00370720(&item->subs[i], 1)) {
            return 0;
        }
        if (!func_00373750(D_00503A40->items[item->subs[i].handle.index])) {
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00373750);
#endif
