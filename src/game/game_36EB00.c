#include "common.h"
#include <string.h>

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The 0xC4-byte object at D_00503A40, created by func_0036EB00. */
typedef struct UnkKeyMgr {
    /* 0x00 */ char pad00[0x84];
    /* 0x84 */ s32 data[8];
    /* 0xA4 */ f32 values[8];
} UnkKeyMgr;

/* The object func_0036F660 sets a key on. */
typedef struct UnkKeyTarget {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ u32 flags;
    /* 0x3C */ char pad3C[0x94];
    /* 0xD0 */ s32 *data;
} UnkKeyTarget;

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

extern "C" {

extern UnkKeyMgr *D_00503A40;

void *func_0014F420(u32 size);
UnkKeyMgr *func_003771E0(UnkKeyMgr *mgr);
void func_00377260(UnkKeyMgr *mgr, s32 flags);
void func_00370540(UnkKeyMgr *mgr);

void func_0036EB00(void);
void func_0036EB50(void);
u8 *func_0036EB90(u8 *src, UnkKeyHeader *header, f32 *out);
u8 *func_0036ECD0(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info);
u8 *func_0036EE80(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyInfo *info);
u8 *func_0036EFB0(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg);
u8 *func_0036F370(u8 *src, UnkKeyHeader *header, f32 *out, UnkKeyArg *arg);
s32 func_0036F660(UnkKeyTarget *target, u8 type, UnkKeyArg *arg, f32 value);
s32 func_003B9450(UnkKeyTarget *target, u32 type, s32 data, f32 value);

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

u8 *func_0036EB90(u8 *src, UnkKeyHeader *header, f32 *out) {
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

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_0036F750);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_0036FD50);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003701D0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370540);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370690);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003706C0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370720);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370970);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370A60);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370A90);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370B50);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370C90);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370D30);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370EC0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370EF0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370F50);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370F60);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00370FA0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371100);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003711D0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371350);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371580);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003716B0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371840);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371980);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371B20);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371CA0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371E20);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371EB0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00371F40);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00372060);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003722A0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00372750);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00372D30);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00373130);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003731F0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_003732D0);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00373530);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00373660);

INCLUDE_ASM("asm/nonmatchings/game/game_36EB00", func_00373750);
