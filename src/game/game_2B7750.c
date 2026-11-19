#include "common.h"
#include "game/script.h"
#include "game/layer2d.h"

/* A block heap (func_002B78D0-func_002B8280) and event-script opcode handlers for the 2D layer
 * D_004FE0D0: loading models into its slots, placing, colouring and animating its units
 * (docs/game-engine.md, "Event scripts"). Compiled as C++, so the func_XXXXXXXX names are
 * declared extern "C" below. */

extern "C" {

extern s16 D_0048FD30;
extern s32 D_004935B8;

extern s32 (*jtbl_00415180[])(void);
extern s32 (*jtbl_004151F0[])(void);
extern s32 (*jtbl_00415240[])(void);

void *__nw__FUi(u32 size);
void __dl__FPv(void *p);
void func_0014F610(void *p);
s32 func_002B17D0(s32 arg0, s32 arg1, s32 arg2);
void *func_002B1EA0(s32 handle);
s32 func_002B1F30(s32 handle);
s32 func_0031D7E0(UnkLayer2D *set, s32 index, s32 *key, void *data, u32 flags);
s32 func_0031D990(UnkLayer2D *set, s32 index);
s32 func_0031E9E0(UnkLayer2D *set, s32 key);
s32 func_0031EAF0(UnkLayer2D *set, s32 key);
/* Pose animations (game_2AFC10): a unit's or a bank entry's pose. */
void func_002AFF50(void *pose, UnkLayerVec4 *scale, u16 time, u32 mode);
void func_002B03F0(void *pose, UnkLayerVec4 *pos, u16 time, u32 mode);
void func_002B0870(void *pose, UnkLayerVec4 *rot, u16 time, u32 mode);
void func_0031C3F0(UnkUnit *unit, u16 model);
UnkUnitBlock *func_0031EC00(UnkUnit *unit);
void func_0031F070(UnkUnitBlock *block, f32 x, f32 y, s32 arg1, s32 arg2, u32 flags);
void func_0031F0F0(UnkUnitBlock *block, f32 start, f32 target, u32 frames, s32 mode);
void func_003048C0(s32 index, u8 *text);
void func_00304940(s32 index);
/* Handlers of the next unit (game_2BB7A0) in func_002BB350's table. */
s32 script_op_sound_start(void);
s32 func_002BB860(void);
s32 script_op_sound_enable(void);
s32 func_002BB970(void);
s32 func_002BB980(void);
s32 func_002BB990(void);
s32 func_002BB9A0(void);
s32 func_002BBA20(void);
s32 func_002BBB10(void);
s32 func_002BBC40(void);
s32 func_002BBD10(void);
s32 func_002BBDF0(void);
s32 func_002BBE50(void);
s32 func_002BBEB0(void);
s32 script_op_sound_link(void);
s32 func_002BC200(void);
s32 func_002BC250(void);
s32 func_002BC270(void);
s32 func_002BC8F0(void);
s32 func_002BC9A0(void);
s32 func_002BCAA0(void);
s32 func_002BCB30(void);
s32 script_op_sound_setdata(void);
s32 script_op_sound_testdata_jump(void);
s32 func_002BCD30(void);
s32 func_002BCEA0(void);
s32 func_002BCED0(void);
s32 func_002BCF00(void);
s32 func_002BD020(void);
s32 func_002BD030(void);
s32 func_002BD040(void);
s32 func_002BD0B0(void);
s32 func_002BD240(void);
void func_0031CBC0(UnkUnit *unit, s32 layer, s32 record, s32 x, s32 y, s32 sx, s32 sy, u32 flags);
s32 stage_find_id(void *stage, s32 id, s32 start);
extern void *g_stage;

}

/* One of the 24 entries of the bank D_005032D0 (view; game_36EB00's UnkBank1Entry from 0x0C):
 * a pose the 2D units can hang from, four colour channels and a script position. */
typedef struct UnkBankEntry {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ u32 flags;
    /* 0x3C */ char pad3C[8];
    /* 0x44 */ UnkChannel channels[4];
    /* 0x74 */ char pad74[4];
    /* 0x78 */ s32 key;
    /* 0x7C */ char pad7C[0x20];
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ u8 *script;
} UnkBankEntry;

/* The bank D_005032D0 (view). */
typedef struct UnkBank {
    /* 0x0 */ char pad0[0xA];
    /* 0xA */ u16 unkA;
    /* 0xC */ UnkBankEntry entries[24];
} UnkBank;

/* The 0xC4-byte object at D_00503A40 (view, as game_36EB00's UnkKeyMgr): sound objects. */
typedef struct UnkKeyItem {
    /* 0x00 */ char pad00[0xE0];
    /* 0xE0 */ s32 handle; /* a load handle (func_002BB3C0) */
} UnkKeyItem;

typedef struct UnkKeyMgr {
    /* 0x00 */ UnkKeyItem *items[32];
} UnkKeyMgr;

extern "C" {

extern UnkBank *D_005032D0;
extern UnkKeyMgr *D_00503A40;
void func_003774C0(UnkKeyMgr *mgr, s32 index);

void func_0033E9C0(UnkBankEntry *entry, s32 value);
void func_0033EB10(UnkBankEntry *entry, u16 value);
void func_0033EB40(UnkBankEntry *entry, s32 channel, UnkRGBA *color, u16 frames, u16 packed);
void func_0033EA00(UnkBankEntry *entry, u32 bits, s32 mode);
s32 func_0033E690(UnkBankEntry *entry);
void func_00340150(UnkBank *bank, s32 index);
s32 func_002B8320(void); s32 func_002B8350(void); s32 func_002B85F0(void); s32 func_002B8680(void);
s32 func_002B86E0(void); s32 func_002B8930(void); s32 func_002B89D0(void); s32 func_002B8B50(void);
s32 func_002B8BC0(void); s32 func_002B8CA0(void); s32 func_002B8DE0(void); s32 func_002B8F80(void);
s32 func_002B9100(void); s32 func_002B9210(void); s32 func_002B9280(void); s32 func_002B9300(void);
s32 func_002B9370(void); s32 func_002B94D0(void); s32 func_002B9580(void); s32 func_002B95F0(void);
s32 func_002B9610(void); s32 func_002B9630(void); s32 func_002B9760(void); s32 func_002B9820(void);
s32 func_002B9D90(void); s32 func_002B9EC0(void); s32 func_002B9F50(void); s32 func_002B9F60(void);
s32 func_002BA010(void); s32 func_002BA080(void); s32 func_002BA0B0(void); s32 func_002BA3A0(void);
s32 func_002BA430(void); s32 func_002BA4A0(void); s32 func_002BA510(void); s32 func_002BA590(void);
s32 func_002BA5A0(void); s32 func_002BA5B0(void); s32 func_002BA690(void); s32 func_002BA7C0(void);
s32 func_002BA950(void); s32 func_002BAA50(void); s32 func_002BAAE0(void); s32 func_002BAB00(void);
s32 func_002BAB20(void); s32 func_002BABA0(void); s32 func_002BABB0(void); s32 func_002BAC30(void);
s32 func_002BAC90(void); s32 func_002BACC0(void); s32 func_002BB350(void); s32 func_002BB3C0(void);
s32 func_002BB730(void);
}

/* Misses on the 0.0f register and two load orders (docs/hard-functions.md). */
#ifdef NON_MATCHING
typedef struct UnkVec2f2B7 {
    f32 x, y;
} UnkVec2f2B7;

/* Intersects the line b + s*a with the line d + t*c (directions a and c); 0 when they are
   parallel, else 1 with the crossing point in out. */
extern "C" s32 func_002B7750(UnkVec2f2B7 *out, UnkVec2f2B7 a, UnkVec2f2B7 b, UnkVec2f2B7 c, UnkVec2f2B7 d) {
    f32 det = c.x * a.y - c.y * a.x;
    f32 t;
    f32 ay;
    f32 ax;
    f32 s;

    if (det == 0.0f) {
        return 0;
    }
    t = (a.x * (d.y - b.y) - a.y * (d.x - b.x)) / det;
    ay = a.y < 0.0f ? -a.y : a.y;
    ax = a.x;
    if (ax < 0.0f) {
        ax = -ax;
    }
    if (ax < ay) {
        s = (d.y + t * c.y - b.y) / a.y;
    } else {
        s = (d.x + t * c.x - b.x) / a.x;
    }
    out->x = b.x + a.x * s;
    out->y = b.y + a.y * s;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B7750);
#endif

extern "C" s32 func_002B7880(s32 from, s32 to, s32 t);

/* Blends two packed colours (func_002B7880). */
extern "C" s32 func_002B7870(s32 from, s32 to, s32 t) {
    return func_002B7880(from, to, t);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B7880);

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B78D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", heap_alloc);

/* A block of the heap: its data and size (a multiple of 16; 0 data is free). */
typedef struct UnkHeapSlot {
    /* 0x0 */ u8 *data;
    /* 0x4 */ u32 size;
} UnkHeapSlot;

/* The block heap func_002B78D0 sets up (view). */
typedef struct UnkBlockHeap {
    /* 0x00 */ UnkHeapSlot *slots;
    /* 0x04 */ char pad04[8];
    /* 0x0C */ u8 *base;
    /* 0x10 */ u8 *end;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s32 last; /* the last used slot */
    /* 0x20 */ u8 *top;  /* the end of the last block */
} UnkBlockHeap;

extern "C" s32 func_002B8150(UnkBlockHeap *heap, void *data);

#ifdef NON_MATCHING
/* Packs the used slots of the heap's slot table to its front, in order, and clears the rest;
 * 0 when there was nothing to move, else 1. */
extern "C" s32 func_002B7CB0(UnkBlockHeap *heap) {
    UnkHeapSlot *to;
    UnkHeapSlot *from;
    s32 n;
    s32 i;

    if (heap->last < 0) {
        return 1;
    }
    to = heap->slots;
    while (to->data != NULL) {
        to++;
    }
    n = to - heap->slots;
    from = to + 1;
    if (n >= heap->last) {
        return 0;
    }
    n++;
    while (n <= heap->last) {
        while (from->data == NULL) {
            from++;
        }
        while (from->data != NULL) {
            UnkHeapSlot *dst;
            UnkHeapSlot *src;

            src = from++;
            dst = to++;
            dst->data = src->data;
            dst->size = src->size;
        }
        n = from - heap->slots;
    }
    i = to - heap->slots;
    for (n = i; n <= heap->last; n++) {
        to->data = NULL;
        to++;
    }
    heap->last = i - 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B7CB0);
#endif

/* Frees the block holding `data`; when it was the last used one, the last used slot and the top
 * move down to the used block below it (D_0048FD30 = 5 when that overflows the heap). */
extern "C" void heap_free(UnkBlockHeap *heap, void *data) {
    s32 index = func_002B8150(heap, data);
    s32 i;

    if (index < 0) {
        return;
    }
    heap->slots[index].data = NULL;
    if (index != heap->last) {
        return;
    }
    i = index - 1;
    if (i >= 0) {
        do {
            if (heap->slots[i].data != NULL) {
                break;
            }
            i--;
        } while (i >= 0);
    }
    heap->last = i;
    if (i >= 0) {
        heap->top = heap->slots[i].data + heap->slots[i].size;
        if (heap->top > heap->end) {
            D_0048FD30 = 5;
        }
    } else {
        heap->top = heap->base;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B7ED0);

#ifdef NON_MATCHING
/* Moves the block holding `data` down to the end of the used block below it; returns where it
 * now is, or 0 (D_0048FD30 = 5) when the heap overflows. */
extern "C" u8 *func_002B7FB0(UnkBlockHeap *heap, void *data) {
    s32 index = func_002B8150(heap, data);
    UnkHeapSlot *slots = heap->slots;
    s32 i = index - 1;
    u8 *dst;

    while (i >= 0 && slots[i].data == NULL) {
        i--;
    }
    dst = heap->base;
    if (i >= 0 && slots[i].data != NULL) {
        dst = slots[i].data + slots[i].size;
    } else {
        i = 0;
    }
    UnkHeapSlot *slot = &slots[index];
    if (dst != slot->data) {
        __int128 *from = (__int128 *)slot->data;
        __int128 *to = (__int128 *)dst;
        u32 n;
        s32 next;

        for (n = slot->size >> 4; n != 0; n--) {
            *to++ = *from++;
        }
        if (heap->top == slot->data + slot->size) {
            heap->top = dst + slot->size;
            if (heap->end < heap->top) {
                D_0048FD30 = 5;
                return NULL;
            }
        }
        next = i + 1;
        if (next == index) {
            slot->data = dst;
        } else if (i != index) {
            slots[i + 1].data = dst;
            slots[i + 1].size = slot->size;
            slot->data = NULL;
            if (index == heap->last) {
                heap->last = next;
                heap->top = slots[i + 1].data + slots[i + 1].size;
                if (heap->end < heap->top) {
                    D_0048FD30 = 5;
                    return NULL;
                }
            }
            index = next;
        }
    }
    return slots[index].data;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B7FB0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B8150);

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B8280);

s32 func_002B8320(void) {
    return jtbl_00415180[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
s32 func_002B8350(void) {
    u8 group = g_script_data.code[4];
    s16 index = g_script_data.code[2] | (g_script_data.code[3] << 8);
    u16 id = g_script_data.code[5] | (g_script_data.code[6] << 8);
    u8 bits = g_script_data.code[7];
    u32 flags = bits & 6;
    bool none = (bits & 0x80) ? true : false;
    u16 slot;
    s32 *key;
    void *data;

    if (group == 0xFF) {
        group = g_script_data.regs[0].b;
    }
    if (id == 0xFFFF) {
        id = g_script_data.regs[1].hu;
    }
    slot = index + 0x20;
    if (none) {
        key = (s32 *)__nw__FUi(4);
        if (key != NULL) {
            *key = -1;
        }
    } else {
        key = (s32 *)__nw__FUi(4);
        if (key != NULL) {
            *key = id | (group << 16);
        }
    }
    switch (g_script_data.step) {
    case 0:
        if (D_004FE0D0->units[slot] != NULL ? true : false) {
            if (func_0031D990(D_004FE0D0, slot) == 0) {
                __dl__FPv(key);
                return 0x80;
            }
        }
        D_004935B8 = -1;
        if (func_0031E9E0(D_004FE0D0, *key) == 0) {
            D_004935B8 = func_002B17D0(0, group, id);
            if (D_004935B8 < 0) {
                g_script_data.pos += 6;
                __dl__FPv(key);
                return 1;
            }
        }
        g_script_data.step++;
    case 1:
        if (D_004935B8 >= 0 && func_002B1F30(D_004935B8) == 0) {
            break;
        }
        g_script_data.step++;
    case 2:
        data = func_002B1EA0(D_004935B8);
        func_0031D7E0(D_004FE0D0, slot, key, data, flags);
        if (data != NULL) {
            func_0014F610(data);
        }
        g_script_data.pos += 6;
        __dl__FPv(key);
        return 1;
    }
    __dl__FPv(key);
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B8350);
#endif

s32 func_002B85F0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkUnit *unit = D_004FE0D0->units[(u16)(op[0] + 0x20)];
    u32 bits = unit->flags;
    bits |= (op[2] << 8 | op[1]) << 16;
    func_0031C4C0(unit, bits, (s8)op[3]);
    g_script_data.pos += 4;
    return 1;
}

s32 func_002B8680(void) {
    u8 raw = g_script_data.code[2];
    s16 index = raw;
    u16 slot = index + 0x20;
    if (raw != 0xFF) {
        func_0031D990(D_004FE0D0, slot);
    }
    g_script_data.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B86E0);

#ifdef NON_MATCHING
s32 func_002B8930(void) {
    s32 last = (g_script_data.code[5] << 8) + g_script_data.code[4] + 0x20;
    s32 i;
    for (i = (g_script_data.code[3] << 8) + g_script_data.code[2] + 0x20; i <= last; i++) {
        func_0031D990(D_004FE0D0, i);
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B8930);
#endif

#ifdef NON_MATCHING
s32 func_002B89D0(void) {
    s16 x = g_script_data.code[6] | (g_script_data.code[7] << 8);
    u16 index = g_script_data.code[2] | (g_script_data.code[3] << 8);
    u16 sx = g_script_data.code[10] | (g_script_data.code[11] << 8);
    s16 y = g_script_data.code[8] | (g_script_data.code[9] << 8);
    s32 record = g_script_data.code[4];
    s32 layer = g_script_data.code[5];
    u16 sy = g_script_data.code[12] | (g_script_data.code[13] << 8);
    u32 flags = (u16)(g_script_data.code[14] | (g_script_data.code[15] << 8)) << 16;
    UnkUnit *unit;

    if (layer == 0xFF) {
        unit = D_004FE0D0->units[(u16)(((s16)index & 0x7FFF) + 0x20)];
        if (unit != NULL) {
            func_0031CBC0(unit, unit->layer, record, x, y, sx, sy, flags);
        }
        g_script_data.pos += 14;
    } else {
        unit = D_004FE0D0->units[(u16)((s16)index + 0x20)];
        if (unit != NULL) {
            func_0031CBC0(unit, layer, record, x, y, sx, sy, flags);
        }
        g_script_data.pos += 14;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B89D0);
#endif

#ifdef NON_MATCHING
s32 func_002B8B50(void) {
    u8 *op = &g_script_data.code[2];
    UnkUnit *unit = D_004FE0D0->units[(u16)(op[0] + 0x20)];
    if (unit != NULL ? true : false) {
        func_0031D490(unit, op[1]);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B8B50);
#endif

s32 func_002B8BC0(void) {
    UnkLayerVec4 rot;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 z = (s16)((op[2] << 8) | op[1]) / 1000.0f;
    u16 time = ((op[4] << 8) | op[3]);
    s32 mode = (u16)((op[6] << 8) | op[5]);
    UnkUnit *unit = D_004FE0D0->units[(u16)(op[0] + 0x20)];
    if (unit != NULL ? true : false) {
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = z;
        rot.w = 1.0f;
        func_002B0870(unit, &rot, time, mode);
    }
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002B8CA0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s16 index = op[0] | (op[1] << 8);
    s16 x = op[2] | (op[3] << 8);
    s16 y = op[4] | (op[5] << 8);
    UnkUnit *unit;
    UnkLayerVec4 pos;

    if (x == -0x8000) {
        x = g_script_data.regs[0].h;
    }
    if (y == -0x8000) {
        y = g_script_data.regs[1].h;
    }
    unit = D_004FE0D0->units[(u16)(index + 0x20)];
    if (unit != NULL ? true : false) {
        pos.x = x;
        pos.y = y;
        pos.z = 318.0f;
        pos.w = 1.0f;
        func_002B03F0(unit, &pos, op[6] | (op[7] << 8),
                      (u16)(op[8] | (op[9] << 8)));
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B8CA0);
#endif

#ifdef NON_MATCHING
s32 func_002B8DE0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 sx = op[2] | (op[3] << 8);
    u16 sy = op[4] | (op[5] << 8);
    s16 index = op[0] | (op[1] << 8);
    f32 fx;
    f32 fy;
    UnkUnit *unit;
    UnkLayerVec4 scale;

    if (sx == 0xFFFF) {
        sx = g_script_data.regs[0].hu;
    }
    if (sy == 0xFFFF) {
        sy = g_script_data.regs[1].hu;
    }
    fx = sx;
    fy = sy;
    unit = D_004FE0D0->units[(u16)(index + 0x20)];
    if (unit != NULL ? true : false) {
        scale.x = fx / 256.0f;
        scale.y = fy / 256.0f;
        scale.z = 1.0f;
        scale.w = 1.0f;
        func_002AFF50(unit, &scale, op[6] | (op[7] << 8),
                      (u16)(op[8] | (op[9] << 8)));
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B8DE0);
#endif

#ifdef NON_MATCHING
s32 func_002B8F80(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 alpha = op[4];
    UnkUnit *unit = D_004FE0D0->units[(u16)((s16)(op[0] | (op[1] << 8)) + 0x20)];
    u32 bits = (u16)(op[2] | (op[3] << 8)) << 16;
    u16 frames = op[5] | (op[6] << 8);
    u16 packed = op[7] | (op[8] << 8);
    s32 i;

    if (unit != NULL ? true : false) {
        for (i = 0; i < 4; i++) {
            UnkRGBA color = unit->channels[i].color;
            color.a = alpha;
            func_0031CDB0(unit, i, &color, frames, packed);
        }
        func_0031C4C0(unit, bits & 0x60000000, 1);
    }
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B8F80);
#endif

#ifdef NON_MATCHING
s32 func_002B9100(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkUnit **slot = &D_004FE0D0->units[(u16)(op[0] + 0x20)];
    u8 alpha = op[5];
    UnkRGBA color;

    if (*slot != NULL ? true : false) {
        color.r = op[2] * 205U / 255;
        color.g = op[3] * 205U / 255;
        color.b = op[4] * 205U / 255;
        color.a = alpha;
        func_0031CDB0(*slot, (s8)op[1], &color, (op[7] << 8) | op[6], (op[9] << 8) | op[8]);
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9100);
#endif

#ifdef NON_MATCHING
s32 func_002B9210(void) {
    s32 record = g_script_data.code[3];
    UnkUnit *unit = D_004FE0D0->units[(u16)(g_script_data.code[2] + 0x20)];
    if (unit != NULL ? true : false) {
        unit->record = record;
        unit->dirty |= 3;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9210);
#endif

#ifdef NON_MATCHING
s32 func_002B9280(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkUnit *unit = D_004FE0D0->units[(u16)(op[0] + 0x20)];
    if (unit != NULL ? true : false) {
        func_0031FDB0(&unit->key, (s8)op[1]);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9280);
#endif

#ifdef NON_MATCHING
s32 func_002B9300(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkUnit *unit = D_004FE0D0->units[(u16)(op[0] + 0x20)];
    if (unit != NULL ? true : false) {
        unit->layer = op[1];
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9300);
#endif

#ifdef NON_MATCHING
s32 func_002B9370(void) {
    u16 frames = (g_script_data.code[8] << 8) | g_script_data.code[7];
    UnkUnit *unit = D_004FE0D0->units[(u16)(g_script_data.code[2] + 0x20)];
    u16 x = (g_script_data.code[4] << 8) | g_script_data.code[3];
    u16 y = (g_script_data.code[6] << 8) | g_script_data.code[5];

    if (unit != NULL ? true : false) {
        UnkUnitBlock *block = func_0031EC00(unit);
        func_0031F070(block, x, y, 0, 0, 1);
        func_0031F0F0(block, -3.141592f, 3.141592f, frames, 0x10);
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9370);
#endif

#ifdef NON_MATCHING
s32 func_002B94D0(void) {
    u8 *op = &g_script_data.code[2];
    u16 raw = g_script_data.code[2] | (g_script_data.code[3] << 8);
    u8 *text = op + (s16)(g_script_data.code[4] | (g_script_data.code[5] << 8)) + 2;
    s16 index = raw;
    s32 slot = (u16)(index + 0x20);

    if (D_004FE0D0->units[slot] != NULL ? true : false) {
        func_003048C0(slot, text);
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B94D0);
#endif

#ifdef NON_MATCHING
s32 func_002B9580(void) {
    s32 slot = (u16)(g_script_data.code[2] + 0x20);
    if (D_004FE0D0->units[slot] != NULL ? true : false) {
        func_00304940(slot);
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9580);
#endif

s32 func_002B95F0(void) {
    g_script_data.pos += 2;
    return 1;
}

s32 func_002B9610(void) {
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002B9630(void) {
    s32 record = g_script_data.code[3];
    s32 slot = (u16)(g_script_data.code[2] + 0x20);
    UnkUnit *unit = D_004FE0D0->units[slot];
    u8 index = g_script_data.code[4];
    s32 i;

    if (record < D_004FE0D0->models[unit->model]->recordCount) {
        if (unit != NULL) {
            func_0031CBC0(unit, 0, record, 0, 0, 0x100, 0x100, 0x20000000);
        }
        D_004FE0D0->units[slot]->parent = (UnkUnit *)&D_005032D0->entries[index];
        for (i = 0; i < 4; i++) {
            D_004FE0D0->units[slot]->channels[i].parent = &D_005032D0->entries[index].channels[i];
        }
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9630);
#endif

s32 func_002B9760(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkUnit *from = D_004FE0D0->units[(u16)(op[0] + 0x20)];
    u16 record;
    UnkUnit *to = D_004FE0D0->units[(u16)(op[1] + 0x20)];
    record = from->record;

    func_0031C3F0(to, from->model);
    to->record = record;
    to->dirty |= 3;
    func_0031CEE0(to, -1);
    g_script_data.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9820);

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002B9D90);

s32 func_002B9EC0(void) {
    u8 *op = &g_script_data.code[2];
    s32 slot = (u16)(g_script_data.code[2] | (g_script_data.code[3] << 8)) + 0x20;
    if (D_004FE0D0->units[slot] != NULL ? true : false) {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
    }
    g_script_data.pos += 4;
    return 1;
}

s32 func_002B9F50(void) {
    return 0x80;
}

s32 func_002B9F60(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot = (u16)(op[0] | (op[1] << 8)) + 0x20;
    s8 entry = stage_find_id(g_stage, op[2], 0);
    UnkUnit *unit = D_004FE0D0->units[slot];

    unit->flags &= ~0x70;
    unit->flags |= 0x40;
    unit->type = entry;
    g_script_data.pos += 3;
    return 1;
}

s32 func_002BA010(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot = (u16)(op[0] | (op[1] << 8)) + 0x20;
    UnkUnit *unit = D_004FE0D0->units[slot];
    unit->flags &= ~0x70;
    unit->type = 0;
    g_script_data.pos += 2;
    return 1;
}

s32 func_002BA080(void) {
    return jtbl_004151F0[g_script_data.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BA0B0);

#ifdef NON_MATCHING
s32 func_002BA3A0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    s32 last;

    last = op[1];
    for (i = op[0]; i <= last && i < 24; i++) {
        func_00340150(D_005032D0, i);
    }
    g_script_data.pos += 2;
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BA3A0);
#endif

s32 func_002BA430(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    func_0033E9C0(&D_005032D0->entries[op[0]], op[1]);
    g_script_data.pos += 2;
    return 1;
}

s32 func_002BA4A0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    func_0031FDB0(&D_005032D0->entries[op[0]].key, (s8)op[1]);
    g_script_data.pos += 2;
    return 1;
}

s32 func_002BA510(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 index = op[0];
    func_0033EB10(&D_005032D0->entries[index], (op[2] << 8) | op[1]);
    g_script_data.pos += 3;
    return 1;
}

s32 func_002BA590(void) {
    return 1;
}

s32 func_002BA5A0(void) {
    return 1;
}

s32 func_002BA5B0(void) {
    UnkLayerVec4 rot;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 z = (s16)((op[2] << 8) | op[1]) / 1000.0f;
    s32 time = (u16)((op[4] << 8) | op[3]);
    s32 mode = (u16)((op[6] << 8) | op[5]);
    UnkBankEntry *item = &D_005032D0->entries[op[0]];
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = z;
    rot.w = 1.0f;
    func_002B0870(item, &rot, time, mode);
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002BA690(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s16 x = op[1] | (op[2] << 8);
    s16 y = op[3] | (op[4] << 8);
    u16 time = op[5] | (op[6] << 8);
    u16 mode = op[7] | (op[8] << 8);
    u8 index = op[0];
    UnkLayerVec4 pos;

    /* A sign-extended s16 never equals 0xFFFF, so these overrides never run. */
    if (x == 0xFFFF) {
        x = g_script_data.regs[0].h;
    }
    if (y == 0xFFFF) {
        y = g_script_data.regs[1].h;
    }
    pos.x = x;
    pos.y = y;
    pos.z = 318.0f;
    pos.w = 1.0f;
    func_002B03F0(&D_005032D0->entries[index], &pos, time, mode);
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BA690);
#endif

#ifdef NON_MATCHING
s32 func_002BA7C0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 sy = op[3] | (op[4] << 8);
    s8 index = op[0];
    u16 sx = op[1] | (op[2] << 8);
    UnkLayerVec4 scale;
    f32 f;

    if (sx == 0xFFFF) {
        sx = g_script_data.regs[0].hu;
    }
    if (sy == 0xFFFF) {
        sy = g_script_data.regs[1].hu;
    }
    f = sx;
    scale.x = f / 256.0f;
    f = sy;
    scale.y = f / 256.0f;
    scale.z = 1.0f;
    scale.w = 1.0f;
    func_002AFF50(&D_005032D0->entries[(u8)(index & 0x7F)], &scale, op[5] | (op[6] << 8),
                  (u16)(op[7] | (op[8] << 8)));
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BA7C0);
#endif

#ifdef NON_MATCHING
s32 func_002BA950(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 index = op[0];
    UnkRGBA color;

    color.r = op[2] * 205U / 255;
    color.g = op[3] * 205U / 255;
    color.b = op[4] * 205U / 255;
    color.a = op[5];
    func_0033EB40(&D_005032D0->entries[index], (s8)op[1], &color, (op[7] << 8) | op[6], (op[9] << 8) | op[8]);
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BA950);
#endif

s32 func_002BAA50(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 index = op[0];
    func_0033EA00(&D_005032D0->entries[index], ((op[2] << 8) | op[1]) << 16, op[3]);
    g_script_data.pos += 4;
    return 1;
}

s32 func_002BAAE0(void) {
    g_script_data.pos = 3;
    return 1;
}

s32 func_002BAB00(void) {
    g_script_data.pos = 7;
    return 1;
}

s32 func_002BAB20(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (func_0033E690(&D_005032D0->entries[op[0]]) == 0) {
        return 0x80;
    }
    g_script_data.pos += 1;
    return 1;
}

s32 func_002BABA0(void) {
    return 1;
}

s32 func_002BABB0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 *script = op + (s16)(op[1] | (op[2] << 8)) + 1;
    UnkBankEntry *entry = &D_005032D0->entries[op[0]];
    entry->unk9C = 0;
    entry->unkA0 = 0;
    entry->script = script;
    g_script_data.pos += 3;
    return 1;
}

s32 func_002BAC30(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkBankEntry *entry = &D_005032D0->entries[op[0]];
    entry->unk9C = 0;
    entry->unkA0 = 0;
    entry->script = NULL;
    g_script_data.pos += 1;
    return 1;
}

s32 func_002BAC90(void) {
    return jtbl_00415240[g_script_data.args[0] & 0x7F]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BACC0);

#ifdef NON_MATCHING
/* The 35 sound and model sub-opcodes, from a local copy of the table D_00415250. */
s32 func_002BB350(void) {
    s32 (*steps[35])(void) = {
        func_002BB3C0, func_002BB730, script_op_sound_start, func_002BB860,
        script_op_sound_enable, func_002BB970, func_002BB980, func_002BB990,
        func_002BB9A0, func_002BBA20, func_002BBB10, func_002BBC40,
        func_002BBD10, func_002BBDF0, func_002BBE50, func_002BBEB0,
        script_op_sound_link, func_002BC200, func_002BC250, func_002BC270,
        func_002BC8F0, func_002BC9A0, func_002BCAA0, func_002BCB30,
        script_op_sound_setdata, script_op_sound_testdata_jump, func_002BCD30, func_002BCEA0,
        func_002BCED0, func_002BCF00, func_002BD020, func_002BD030,
        func_002BD040, func_002BD0B0, func_002BD240,
    };
    return steps[g_script_data.args[0]]();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BB350);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BB3C0);

#ifdef NON_MATCHING
s32 func_002BB730(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = op[0];
    if (D_00503A40->items[index] != NULL ? true : false) {
        func_003774C0(D_00503A40, index);
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", func_002BB730);
#endif
