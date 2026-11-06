#include "common.h"
#include "alchemy/igObject.h"
#include "game/anim.h"

/* The unit manager D_004FE0D0 (0x1904 bytes: 0x500 unit pointers, 0x140 model pointers,
 * a count at 0x1902) and the units' animated values. Compiled as C++ (configure.py), so
 * functions that keep their func_XXXXXXXX names are declared extern "C". */

/* A model (D_004FE0D0->models): flags at 0x00, bits 13-15 a phase that func_0031DE60
 * advances from 1 or 2 to the next. */
typedef struct UnkModel {
    /* 0x00 */ u32 flags;
} UnkModel;

/* A unit's 0x10-byte value block (func_0031EC00, func_0031EFE0, func_0031F010). */
typedef struct UnkUnitBlock {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 value;
} UnkUnitBlock;

typedef struct UnkRGBA {
    u8 r, g, b, a;
} UnkRGBA;

/* A colour that is scaled by its parent's (func_0031F830): red, green and blue by
 * parent / 205, alpha by parent / 128. */
typedef struct UnkColorNode {
    /* 0x00 */ UnkRGBA color;
    /* 0x04 */ u32 flags;
    /* 0x08 */ struct UnkColorNode *parent;
} UnkColorNode;

typedef struct UnkUnit {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ s32 unk38;
    /* 0x3C */ char pad3C[4];
    /* 0x40 */ s32 unk40;
    /* 0x44 */ struct UnkUnit *self;
    /* 0x48 */ char pad48[0x94];
    /* 0xDC */ UnkUnitBlock *block;
} UnkUnit;

typedef struct UnkUnitMgr {
    /* 0x0000 */ UnkUnit *units[0x500];
    /* 0x1400 */ UnkModel *models[0x140];
    /* 0x1900 */ u16 unk1900;
    /* 0x1902 */ u16 unk1902;
} UnkUnitMgr;

/* A light (0x2C bytes; eight in UnkScene from 0x18478, the last one the ambient light). */
typedef struct UnkLight {
    /* 0x00 */ s32 value[4];
    /* 0x10 */ UnkRGBA colors[4];
    /* 0x20 */ u32 flags;
    /* 0x24 */ u32 unk24;
    /* 0x28 */ s32 unk28;
} UnkLight;

typedef struct UnkLightSet {
    /* 0x000 */ UnkLight lights[8];
    /* 0x160 */ union {
        u32 flags; /* bits 0-7 the lights that are on, 0x10000 animating */
        u8 on;
    };
} UnkLightSet;

/* The renderer object at UnkScene 0x94 (virtual functions by their vtable offset). */
class UnkRenderer : public igObject {
};

/* The scene object D_00486518 (size unknown; offsets above 0x18000). */
typedef struct UnkScene {
    /* 0x00000 */ char pad00000[0x94];
    /* 0x00094 */ UnkRenderer *renderer;
    /* 0x00098 */ char pad00098[0x183DC];
    /* 0x18474 */ s32 unk18474;
    /* 0x18478 */ UnkLightSet lights;
} UnkScene;

extern "C" {

extern UnkScene *D_00486518;
void *memcpy(void *dst, const void *src, u32 n);
void func_002B5F50(void *value);
s32 func_002B5EE0(u32 start, u32 end);
void func_003200A0(s32 index, UnkRGBA *color, s32 frames, s32 packed);

extern UnkUnitMgr *D_004FE0D0;

void *memset(void *dst, int c, u32 n);
void *func_0014F420(u32 size);
void func_0014F780(void *p);
void func_002B6000(u32 start, u32 end);
/* base and target are addresses passed as integers (the game sets a2 and a3 before a1). */
void func_002B4E30(void *value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);
void func_002B6360(void *value, void (*callback)(void *, UnkColorNode *), void *arg);
UnkUnitMgr *func_0031D580(UnkUnitMgr *mgr);
void func_0031D610(UnkUnitMgr *mgr, s32 flags);

void func_0031DE60(UnkUnitMgr *mgr);
s32 func_0031EA60(UnkUnitMgr *mgr, s32 count);
s32 func_0031EAB0(UnkUnitMgr *mgr);
void func_0031EB70(void);
void func_0031EBB0(void);
UnkUnitBlock *func_0031EC00(UnkUnit *unit);
UnkUnitBlock *func_0031EFE0(UnkUnitBlock *block);
UnkUnitBlock *func_0031F010(UnkUnitBlock *block, s32 flags);
void func_0031F070(UnkUnitBlock *block, f32 x, f32 y, s32 arg1, s32 arg2, u32 flags);
void func_0031F0F0(UnkUnitBlock *block, f32 start, f32 target, u32 frames, s32 mode);
void func_0031F700(UnkColorNode *node, UnkRGBA *color, s32 frames, s32 packed);
void func_0031F820(void *value, UnkColorNode *node);
void func_0031F830(UnkColorNode *node, UnkRGBA *out);
UnkRGBA *func_0031FA10(UnkRGBA *color);
void func_0031FD70(void *value, UnkColorNode *nodes);
void func_0031FDB0(void **slot, void *value);
void func_0031FF90(s32 index, s32 *value, s32 frames, s32 packed);
void func_00320430(s32 index, u8 alpha, s32 frames, s32 packed);
void func_003204E0(s32 index, u32 bits);
void func_00320530(s32 index, u32 value, s32 frames, u16 count);
void func_00320610(s32 index, s32 value);
void *func_00322640(UnkScene *scene, u32 arg1, s32 arg2, UnkRGBA *colors, u32 flags, f32 x, f32 y, f32 w, f32 h, f32 z);
void func_00320810(void);
void func_00320930(void);
void func_00320640(void);
/* unit prototypes end */

}

#ifdef NON_MATCHING
void func_0031DE60(UnkUnitMgr *mgr) {
    s32 i;
    for (i = 0; i < 0x140; i++) {
        UnkModel *model = mgr->models[i];
        if (model) {
            u32 phase = model->flags & 0xE000;
            if (phase >= 0x2000 && phase <= 0x4000) {
                model->flags = (model->flags & ~0xE000) | ((model->flags + 0x2000) & 0xE000);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031DE60);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031DED0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031E0E0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031E9E0);

#ifdef NON_MATCHING
s32 func_0031EA60(UnkUnitMgr *mgr, s32 count) {
    s32 i;
    if (count > 0x500) {
        count = 0x4FF;
    }
    for (i = count - 1; i >= 0; i--) {
        if (mgr->units[i] == NULL) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031EA60);
#endif

#ifdef NON_MATCHING
s32 func_0031EAB0(UnkUnitMgr *mgr) {
    s32 i;
    for (i = 0x4FF; i >= 0; i--) {
        if (mgr->units[i] == NULL) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031EAB0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031EAF0);

void func_0031EB70(void) {
    UnkUnitMgr *mgr = (UnkUnitMgr *)func_0014F420(0x1904);
    if (mgr) {
        func_0031D580(mgr);
    }
    D_004FE0D0 = mgr;
}

void func_0031EBB0(void) {
    UnkUnitMgr *mgr = D_004FE0D0;
    if (mgr) {
        func_0031D610(mgr, 0);
        func_0014F780(mgr);
    }
    D_004FE0D0 = NULL;
}

UnkUnitBlock *func_0031EC00(UnkUnit *unit) {
    UnkUnitBlock *mem = (UnkUnitBlock *)func_0014F420(0x10);
    UnkUnitBlock *block = mem;
    if (mem) {
        block = func_0031EFE0(mem);
    }
    unit->block = block;
    unit->unk40 = 1;
    unit->self = unit;
    unit->unk38 = -1;
    return unit->block;
}

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031EC60);

UnkUnitBlock *func_0031EFE0(UnkUnitBlock *block) {
    memset(block, 0, 0x10);
    return block;
}

UnkUnitBlock *func_0031F010(UnkUnitBlock *block, s32 flags) {
    if (block) {
        func_002B6000((u32)block, (u32)(block + 1));
        if ((s16)flags > 0) {
            func_0014F780(block);
        }
    }
    return block;
}

void func_0031F070(UnkUnitBlock *block, f32 x, f32 y, s32 arg1, s32 arg2, u32 flags) {
    block->flags |= flags;
    func_002B61D0(&block->x, &x, arg1, 7, arg2);
    func_002B61D0(&block->y, &y, arg1, 7, arg2);
}

void func_0031F0F0(UnkUnitBlock *block, f32 start, f32 target, u32 frames, s32 mode) {
    func_002B6000((u32)&block->value, (u32)(block + 1));
    if (frames == 0) {
        block->value = target;
    }
    func_002B4E30(&block->value, 0, (u32)&start, (u32)&target, 7, 0, mode, frames);
}

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031F1A0);

#ifdef NON_MATCHING
void func_0031F700(UnkColorNode *node, UnkRGBA *color, s32 frames, s32 packed) {
    UnkRGBA target;
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    target.r = color->r;
    target.g = color->g;
    target.b = color->b;
    target.a = color->a;
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)node, (u32)&node->flags);
    }
    if (frames == 0) {
        node->color = target;
    } else {
        func_002B4E30(node, 0, (u32)node, (u32)&target, 2, count, mode | 0x8000, frames);
        func_002B6360(node, func_0031F820, node);
    }
    node->flags |= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031F700);
#endif

void func_0031F820(void *value, UnkColorNode *node) {
    node->flags |= 1;
}

#ifdef NON_MATCHING
/* The game inlines the recursive call once (its out-of-line constructor call is in the
 * inner copy only); this is that form written out. */
void func_0031F830(UnkColorNode *node, UnkRGBA *out) {
    UnkColorNode *parent;
    out->r = node->color.r;
    out->g = node->color.g;
    out->b = node->color.b;
    out->a = node->color.a;
    parent = node->parent;
    if (parent) {
        u8 r = parent->color.r;
        u8 g = parent->color.g;
        u8 b = parent->color.b;
        u8 a = parent->color.a;
        if (parent->parent) {
            UnkRGBA up;
            func_0031FA10(&up);
            func_0031F830(parent->parent, &up);
            r = r * up.r / 205;
            g = g * up.g / 205;
            b = b * up.b / 205;
            a = a * up.a / 128;
        }
        out->r = out->r * r / 205;
        out->g = out->g * g / 205;
        out->b = out->b * b / 205;
        out->a = out->a * a / 128;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031F830);
#endif

UnkRGBA *func_0031FA10(UnkRGBA *color) {
    return color;
}

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031FA20);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031FC20);

void func_0031FD70(void *value, UnkColorNode *nodes) {
    nodes[0].flags |= 1;
    nodes[1].flags |= 1;
    nodes[2].flags |= 1;
    nodes[3].flags |= 1;
}

void func_0031FDB0(void **slot, void *value) {
    *slot = value;
}

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031FDC0);

#ifdef NON_MATCHING
void func_0031FF90(s32 index, s32 *value, s32 frames, s32 packed) {
    UnkLight *light;
    UnkLightSet *set;
    s32 count;
    s32 mode;
    set = &D_00486518->lights;
    light = &set->lights[index];
    count = (u16)((packed & 0xFF) + 1);
    mode = (u16)(packed >> 8);
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)light, (u32)light->colors);
    }
    if (frames == 0) {
        memcpy(light, value, 0x10);
        set->flags &= ~0x10000;
    } else {
        func_002B4E30(light, 0, (u32)light, (u32)value, 9, count, mode | 0x8000, frames);
        set->flags |= 0x10000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031FF90);
#endif

#ifdef NON_MATCHING
void func_003200A0(s32 index, UnkRGBA *color, s32 frames, s32 packed) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = &set->lights[index];
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)light->colors, (u32)&light->flags);
    }
    if (frames == 0) {
        memcpy(light->colors, color, 4);
        if (color->a == 0) {
            D_00486518->lights.flags &= ~(1 << index);
        } else {
            D_00486518->lights.flags |= 1 << index;
        }
        set->flags &= ~0x10000;
    } else {
        func_002B4E30(light->colors, 0, (u32)light->colors, (u32)color, 2, count, mode | 0x8000, frames);
        set->flags |= 0x10000;
        D_00486518->lights.flags |= 1 << index;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003200A0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320250);

#ifdef NON_MATCHING
void func_00320430(s32 index, u8 alpha, s32 frames, s32 packed) {
    UnkLight *light = &D_00486518->lights.lights[index];
    UnkRGBA color;
    func_002B6000((u32)light->colors, (u32)&light->flags);
    memcpy(&color, light->colors, 4);
    color.a = alpha;
    func_003200A0(index, &color, frames, packed);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320430);
#endif

#ifdef NON_MATCHING
void func_003204E0(s32 index, u32 bits) {
    UnkScene *scene = D_00486518;
    UnkLight *light = &scene->lights.lights[index];
    light->flags = (light->flags & 0x9FFFFFFF) | bits;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003204E0);
#endif

#ifdef NON_MATCHING
void func_00320530(s32 index, u32 value, s32 frames, u16 count) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = &set->lights[index];
    func_002B5F50(&light->unk24);
    if (value >= 0x40) {
        value = 0x3F;
    }
    if (frames == 0) {
        light->unk24 = value;
    } else {
        func_002B4E30(&light->unk24, 0, (u32)&light->unk24, (u32)&value, 6, count, 0, frames);
        set->flags |= 0x10000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320530);
#endif

void func_00320610(s32 index, s32 value) {
    D_00486518->lights.lights[index].unk28 = value;
}

#ifdef NON_MATCHING
void func_00320640(void) {
    s32 rect[4] = { 0x1C0, 0, 0x280, 0 };
    UnkLightSet *set;
    UnkLight *light;
    memset(&D_00486518->lights, 0, sizeof(UnkLightSet));
    D_00486518->unk18474 = 0;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    set = &D_00486518->lights;
    light = &set->lights[7];
    func_002B6000((u32)light, (u32)light->colors);
    memcpy(light, rect, 0x10);
    set->flags &= ~0x10000;
    light = &D_00486518->lights.lights[7];
    func_002B5F50(&light->unk24);
    light->unk24 = 0x3F;
    light = &D_00486518->lights.lights[7];
    light->flags = (light->flags & 0x9FFFFFFF) | 0x20000000;
    D_00486518->lights.lights[7].unk28 = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320640);
#endif

#ifdef NON_MATCHING
void func_00320810(void) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = set->lights;
    s32 mask = set->on;
    while (mask) {
        if (mask & 1) {
            s32 i;
            for (i = 1; i < 4; i++) {
                memcpy(&light->colors[i], &light->colors[0], 4);
            }
            /* The game clears bit i (4 here), not the light's bit. */
            if (light->colors[0].a == 0) {
                D_00486518->lights.flags &= ~(1 << i);
            }
        }
        mask >>= 1;
        light++;
    }
    if (set->flags & 0x10000) {
        if (!func_002B5EE0((u32)set, (u32)(set + 1))) {
            set->flags &= ~0x10000;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320810);
#endif

#ifdef NON_MATCHING
void func_00320930(void) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = set->lights;
    s32 mask = set->on;
    while (mask) {
        if (mask & 1) {
            u32 flags = light->flags & 0x60000000;
            if (flags == 0) {
                flags |= 0x20000000;
            }
            func_00322640(D_00486518, light->unk24, light->unk28, light->colors, flags,
                          (f32)light->value[3], (f32)light->value[1],
                          (f32)(light->value[2] - light->value[3]),
                          (f32)(light->value[0] - light->value[1]), 318.0f);
        }
        mask >>= 1;
        light++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320930);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320A10);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003213D0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321450);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321460);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321470);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321910);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321990);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003219C0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321BA0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321C30);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321C90);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321CF0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321D60);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321DB0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321EC0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321EE0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321F00);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321F60);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322090);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322340);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003224B0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322500);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322590);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322640);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322760);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322940);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003229E0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322A80);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322AF0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322BC0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322DA0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322F80);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322FC0);

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003230F0);
