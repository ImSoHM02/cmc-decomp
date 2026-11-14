#include "common.h"
#include <string.h>
#include "game/anim.h"
#include "game/stage.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igObjectList.h"
#include "alchemy/igLongTimer.h"
#include "game/options.h"
typedef struct UnkVtxColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} UnkVtxColor;

typedef struct UnkVtxUv {
    /* 0x00 */ f32 u;
    /* 0x04 */ f32 v;
} UnkVtxUv;

/* A line strip drawn by func_002B3840: points at 0x17C, count at 0x180, colour at 0x184. */
typedef struct UnkStrip2B3 {
    /* 0x000 */ char pad000[0x14C];
    /* 0x14C */ u32 flags;
    /* 0x150 */ char pad150[0x24];
    /* 0x174 */ igRef<igObject> device;
    /* 0x178 */ igRef<igObject> unk178;
    /* 0x17C */ UnkVtxUv *points;
    /* 0x180 */ s32 count;
    /* 0x184 */ UnkVtxColor color;
} UnkStrip2B3;

extern "C" void func_001DA0B0(igMatrix44f *m, igVec3f *in);
extern "C" void func_001DA0D0(igMatrix44f *m, igVec3f *out);

/* The game's renderer (D_00486518); only its visual context is known (as game_317E20's). */
typedef struct UnkRenderer {
    /* 0x00 */ char pad00[0x94];
    /* 0x94 */ igVisualContext *context;
} UnkRenderer;

extern "C" {
extern UnkRenderer *D_00486518;
s32 func_00160B00(igObject *object, igMetaObject *meta);
void func_001B5B10(igPsx2VisualContext *context, s16 x, s16 y);
}

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A camera node (game/stage.h) with more data after the 0x2D0-byte base. */
typedef struct UnkNodeEx {
    /* 0x000 */ UnkCamNode base;
    /* 0x2D0 */ char unk2D0[0x10];
} UnkNodeEx;

typedef struct UnkPair {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} UnkPair;

typedef struct UnkVec2f {
    f32 x, y;
} UnkVec2f;

extern "C" {

f32 sqrtf(f32 x);
extern char D_00487810[0x8000];
/* A tracked value (func_002B6360 sets its callback): the value's address at 0x04. */
typedef struct UnkTrackNode {
    /* 0x00 */ s16 type; /* indexes D_00440CD8 */
    /* 0x02 */ char pad02[2];
    /* 0x04 */ void *value;
    /* 0x08 */ char pad08[0x10];
    /* 0x18 */ f32 unk18; /* set by func_002B6520 */
} UnkTrackNode;

/* An entry of the table D_0048F810 points to (8 bytes each; D_0048F82C is the last index). */
typedef struct UnkTrackSlot {
    /* 0x00 */ UnkTrackNode *node;
    /* 0x04 */ char pad04[4];
} UnkTrackSlot;

/* The track heap (block heap of func_002B78D0, set up by func_002B4C50). */
typedef struct UnkTrackHeap {
    /* 0x00 */ UnkTrackSlot *slots;
    /* 0x04 */ char pad04[0x18];
    /* 0x1C */ s32 last;
    /* 0x20 */ char pad20[0x10];
} UnkTrackHeap;

extern UnkTrackHeap D_0048F810;
UnkTrackNode *func_002B5E80(void *value);
/* The 0x200-bit allocation map at D_0048F840 + 0xC (also D_0048F84C, 32 halfwords) with its
 * search cursor at + 8 (D_0048F848). */
typedef struct UnkBitMap {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 cursor;
    /* 0x0C */ u16 bits[32];
} UnkBitMap;

extern UnkBitMap D_0048F840;
extern s32 D_0048F844;

void func_002B78D0(void *heap, void *start, void *end, s32 arg3, void *base, s32 arg5, s32 arg6);

void *func_0014F420(u32 size);
void func_0014F610(void *p);
void func_001DAB70(igMatrix44f *m, f32 a, f32 b, f32 c, f32 d, f32 e);
void func_002AFD20(UnkCamNode *node);
UnkCamNode *func_002B28F0(UnkCamNode *node);
void func_002B2A60(UnkCamNode *node, s32 flags);
void func_002B30C0(UnkCamNode *node, s32 index);
void func_002B4920(UnkNodeEx *node);
UnkCamNode *func_002B4AE0(UnkCamNode **slots, s32 index);
void func_002B6000(void *obj, void *arg1);
void func_002B7480(igObject *object);
void func_002B2C70(UnkCamNode *node, f32 value);
void func_002B2C90(UnkCamNode *node, f32 value);
void func_002B2D90(UnkCamNode *node, s32 arg1, s32 arg2, f32 target);
UnkCamSlots *func_002B4960(UnkCamSlots *slots);
UnkCamNode *func_002B4AB0(UnkCamSlots *slots, s32 index);
s32 func_002B4B50(UnkCamSlots *slots, UnkCamNode *node);
void func_002B4C10(UnkCamNode *node, const void *target, s32 arg2, s32 arg3);
void func_002B4C20(UnkCamNode *node, s32 target, s32 arg2, s32 arg3);
void func_002B6340(UnkPair *pair, s32 a, s32 b);
s32 func_002B76A0(s32 n);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B2C00);

void func_002B2C70(UnkCamNode *node, f32 value) {
    node->unk154 = value;
    node->flags |= 8;
}

void func_002B2C90(UnkCamNode *node, f32 value) {
    node->unk158 = value;
    node->flags |= 8;
}

extern "C" void func_002B4E30(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);

/* An object with an animated 2D position at 0x160 (view). */
typedef struct UnkPos2B2 {
    /* 0x000 */ char pad000[0x160];
    /* 0x160 */ f32 pos[2];
    /* 0x168 */ char anim[4];
} UnkPos2B2;

/* Sets the position at once (time 0) or moves it to `pos` over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8 (y with 0x8000); stops the running move first unless the mode has
 * 0x1028. */
extern "C" void func_002B2CB0(UnkPos2B2 *obj, f32 *pos, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    s32 mode = (u16)(flags >> 8);

    if (!(mode & 0x1028)) {
        func_002B6000(obj->pos, obj->anim);
    }
    if (time == 0) {
        obj->pos[0] = pos[0];
        obj->pos[1] = pos[1];
    } else {
        u16 count = steps;

        func_002B4E30((u32)&obj->pos[0], 0, (u32)&obj->pos[0], (u32)&pos[0], 7, count, (u16)mode, time);
        func_002B4E30((u32)&obj->pos[1], 0, (u32)&obj->pos[1], (u32)&pos[1], 7, count, mode | 0x8000, time);
    }
}

void func_002B2D90(UnkCamNode *node, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&node->unk160, &target, arg1, 7, arg2);
}

extern "C" void func_002B2DC0(UnkCamNode *node, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&node->unk164, &target, arg1, 7, arg2);
}

extern "C" {
igVec3f func_002B4710(UnkCamNode *cam);
}

extern "C" void func_002B2DF0(UnkCamNode *cam) {
    UnkVec2f offset = *(UnkVec2f *)&cam->unk160;
    igPsx2VisualContext *cast;
    igVisualContext *current;

    if (cam->flags & 0x200) {
        igVec3f shifted = func_002B4710(cam);

        offset.x = shifted.x;
        offset.y = shifted.y;
    }
    current = D_00486518->context;
    if (current != NULL && func_00160B00(current, igPsx2VisualContext::_Meta)) {
        cast = (igPsx2VisualContext *)current;
    } else {
        cast = NULL;
    }
    igRef<igPsx2VisualContext> context = cast;
    func_001B5B10(context, 0x6C00 - (s16)(16.0f * offset.x), 0x7200 - (s16)(16.0f * offset.y));
}

extern "C" {
void func_002B2F40(void);
}

extern "C" void func_002B2F40(void) {
    igPsx2VisualContext *cast;
    igVisualContext *current;

    current = D_00486518->context;
    if (current != NULL && func_00160B00(current, igPsx2VisualContext::_Meta)) {
        cast = (igPsx2VisualContext *)current;
    } else {
        cast = NULL;
    }
    igRef<igPsx2VisualContext> context = cast;
    func_001B5B10(context, 0x6C00, 0x7200);
}

extern "C" {
void func_002B3100(UnkCamNode *node, UnkCamNode *other);
}

extern "C" void func_002B3000(UnkCamNode *node, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&node->unk168, &target, arg1, 7, arg2);
}

extern "C" void func_002B3030(UnkCamNode *node, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&node->unk16C, &target, arg1, 7, arg2);
}

extern "C" igMatrix44f *func_002B3060(UnkCamNode *node) {
    if (node->flags & 8) {
        func_001DAB70(&node->projection, node->unk150, -1.0f, node->unk15C, node->unk154,
                      node->unk158);
        node->flags &= ~8;
    }
    return &node->projection;
}

void func_002B30C0(UnkCamNode *node, s32 index) {
    func_002B3100(node, func_002B4AB0(D_004877F0, index));
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3100);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B31D0);

/* Misses on one mode mask (docs/hard-functions.md). */
#ifdef NON_MATCHING
extern "C" void func_002B4E30(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);

/* Sets point `index`'s u at once (time 0) or moves it there over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8; stops the running move first unless the mode has 0x1028. Marks the
 * strip changed (flag 0x20). */
extern "C" void func_002B3540(UnkStrip2B3 *strip, s32 index, s32 time, s32 flags, f32 u) {
    s32 steps = (u16)((u8)flags + 1);
    u16 mode = flags >> 8;

    if (index < 0 || (u32)index >= (u32)strip->count) {
        return;
    }
    if (!(mode & 0x1028)) {
        func_002B6000(&strip->points[index].u, &strip->points[index].v);
    }
    if (time == 0) {
        strip->points[index].u = u;
        strip->flags |= 0x20;
    } else {
        func_002B4E30((u32)&strip->points[index].u, 0, (u32)&strip->points[index].u, (u32)&u, 7, steps, mode | 0x8000, time);
        strip->flags |= 0x20;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3540);
#endif

/* Misses on one mode mask (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Sets point `index`'s v at once (time 0) or moves it there over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8; stops the running move first unless the mode has 0x1028. Marks the
 * strip changed (flag 0x20). */
extern "C" void func_002B3650(UnkStrip2B3 *strip, s32 index, s32 time, s32 flags, f32 v) {
    s32 steps = (u16)((u8)flags + 1);
    u16 mode = flags >> 8;

    if (index < 0 || (u32)index >= (u32)strip->count) {
        return;
    }
    if (!(mode & 0x1028)) {
        func_002B6000(&strip->points[index].v, &strip->points[index].v + 1);
    }
    if (time == 0) {
        strip->points[index].v = v;
        strip->flags |= 0x20;
    } else {
        func_002B4E30((u32)&strip->points[index].v, 0, (u32)&strip->points[index].v, (u32)&v, 7, steps, mode | 0x8000, time);
        strip->flags |= 0x20;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3650);
#endif

/* Frees the strip's points (stopping their move first) and drops its two references; clears
 * flag bits 2 and 5. */
extern "C" void func_002B3760(UnkStrip2B3 *strip) {
    if (strip->points) {
        func_002B6000(strip->points, &strip->points[strip->count]);
        if (strip->points) {
            func_0014F610(strip->points);
        }
        strip->points = NULL;
        strip->count = 0;
        strip->device = NULL;
        strip->unk178 = NULL;
    }
    strip->flags &= ~0x24;
}

extern "C" {
void func_00316710(void *device, s32 start, UnkVtxUv *points, UnkVtxColor *colors, u32 count,
                   s32 step, f32 z);
}

#ifdef NON_MATCHING
extern "C" {
void func_001D9F90(igMatrix44f *dst, const igMatrix44f *src);
void func_001DA850(igMatrix44f *m, const igVec3f *axis, f32 angle);
igResult func_001DB2E0(igMatrix44f *dst, igMatrix44f *src);
void func_002B3AD0(UnkCamNode *cam);
void func_002B3B80(UnkCamNode *cam);
void func_002B4890(UnkCamNode *cam);
}
extern igVec3f D_004372F8;
/* Closes the strip (the point after the last is the first) and draws it, in its colour when
 * flag 0x40000 is set, else black. */
extern "C" void func_002B3840(UnkStrip2B3 *strip) {
    UnkVtxColor color;
    UnkVtxUv *points;
    UnkVtxUv *end;

    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    points = strip->points;
    end = &points[strip->count];
    end->u = points[0].u;
    end->v = points[0].v;
    if (strip->flags & 0x40000) {
        color.r = strip->color.r;
        color.g = strip->color.g;
        color.b = strip->color.b;
        color.a = strip->color.a;
    }
    func_00316710(strip->device, 0, strip->points, &color, strip->count + 1, 0, 0.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3840);
#endif

#ifdef NON_MATCHING
/* Closes the camera node's line strip and draws it, as func_002B3840. */
static inline void drawStrip2B3(UnkCamNode *cam) {
    UnkVtxColor color;
    UnkVtxUv *points;
    UnkVtxUv *end;

    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    points = cam->points;
    end = &points[cam->count];
    end->u = points[0].u;
    end->v = points[0].v;
    if (cam->flags & 0x40000) {
        color.r = cam->color[0];
        color.g = cam->color[1];
        color.b = cam->color[2];
        color.a = cam->color[3];
    }
    func_00316710(cam->device, 0, cam->points, &color, cam->count + 1, 0, 0.0f);
}

/* The camera node's frame: draws its line strip (flag 0x20) until the strip's move ends,
 * clears flag 2 when its own move ends, runs its state handler, then aims (state 3) or moves
 * (state 5) it and builds its matrices. */
extern "C" void func_002B38F0(UnkCamNode *cam) {
    if (cam->flags & 0x20) {
        if (cam->count != 0) {
            drawStrip2B3(cam);
        }
        if (!func_002B5EE0((u32)cam->points, (u32)cam->points + (cam->count << 6))) {
            cam->flags &= ~0x20;
        }
    }
    if ((cam->flags & 2) && !func_002B5EE0((u32)cam, (u32)(cam + 1))) {
        cam->flags &= ~2;
    }
    if (cam->handler) {
        cam->mode = cam->handler(cam);
    }
    switch (cam->mode) {
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        func_002B3AD0(cam);
        break;
    case 5:
        func_002B3B80(cam);
        break;
    }
    func_001D9F90(&cam->view, &cam->matrix);
    func_001DA850(&cam->view, &D_004372F8, 3.141592f);
    func_001DB2E0(&cam->pose.m, &cam->view);
    if (cam->flags & 0x100) {
        func_002B4890(cam);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B38F0);
#endif

extern "C" void func_001DC620(igVec3f *out, const igVec3f *v, const igMatrix44f *matrix);
extern "C" void func_001DAFD0(igMatrix44f *m, igVec3f *eye, igVec3f *dir, igVec3f *up);
extern "C" void func_001DBE00(const igQuaternionf *q, igMatrix44f *m);
extern igVec3f D_00487800;
extern igVec3f D_004372F8;

/* Aims the camera node's view matrix from its position along its rotated forward axis. */
extern "C" void func_002B3AD0(UnkCamNode *cam) {
    igMatrix44f m;
    igVec3f dir;
    igVec3f eye;
    func_001DBE00((igQuaternionf *)&cam->pose.t.rot, &m);
    D_00487800.x = 0.0f;
    D_00487800.y = 0.0f;
    D_00487800.z = 1.0f;
    func_001DC620(&dir, &D_00487800, &m);
    eye.x = cam->pose.t.pos.x;
    eye.y = cam->pose.t.pos.y;
    eye.z = cam->pose.t.pos.z;
    func_001DAFD0(&cam->matrix, &eye, &dir, &D_004372F8);
    cam->flags &= ~0x10;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3B80);

extern "C" void func_002B4E30(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);

/* An object with an animated colour at 0x184 (view). */
typedef struct UnkTint2B3 {
    /* 0x000 */ char pad000[0x14C];
    /* 0x14C */ u32 flags; /* bit 5: colour set */
    /* 0x150 */ char pad150[0x34];
    /* 0x184 */ u8 color[4];
    /* 0x188 */ char anim[4];
} UnkTint2B3;

/* Sets the colour at once (time 0) or fades it to `color` over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8; stops the running fade first unless the mode has 0x1028. */
extern "C" void func_002B3E70(UnkTint2B3 *obj, u8 *color, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    u16 mode = flags >> 8;

    if (!(mode & 0x1028)) {
        func_002B6000(obj->color, obj->anim);
    }
    if (time == 0) {
        obj->color[0] = color[0];
        obj->color[1] = color[1];
        obj->color[2] = color[2];
        obj->color[3] = color[3];
        obj->flags |= 0x20;
    } else {
        func_002B4E30((u32)obj->color, 0, (u32)obj->color, (u32)color, 2, steps, mode, time);
        obj->flags |= 0x20;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B3F50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B41A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4710);

/* Moves the node's matrix by its shift (func_002B4710). */
extern "C" void func_002B4890(UnkCamNode *cam) {
    igVec3f shifted = func_002B4710(cam);
    igVec3f pos;

    func_001DA0D0(&cam->matrix, &pos);
    pos.x += shifted.x;
    pos.y += shifted.y;
    pos.z += shifted.z;
    func_001DA0B0(&cam->matrix, &pos);
}

void func_002B4920(UnkNodeEx *node) {
    func_002B6000(node, node->unk2D0);
    node->base.flags &= ~0x102;
}

UnkCamSlots *func_002B4960(UnkCamSlots *slots) {
    slots->current = 0xFFFF;
    slots->nodes[0] = NULL;
    slots->nodes[1] = NULL;
    slots->nodes[2] = NULL;
    slots->nodes[3] = NULL;
    slots->nodes[4] = NULL;
    slots->nodes[5] = NULL;
    slots->flag = 0;
    return slots;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B49A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4A40);

UnkCamNode *func_002B4AB0(UnkCamSlots *slots, s32 index) {
    if (index < 6) {
        return slots->nodes[index];
    }
    return NULL;
}

/* Replaces the node in slot `index` with a new one (`delete slots[i]; slots[i] = new Node;`
 * written out with the calls the compiler makes) and returns it. */
UnkCamNode *func_002B4AE0(UnkCamNode **slots, s32 index) {
    UnkCamNode **slot = &slots[index];
    UnkCamNode *node;

    if (*slot != NULL) {
        func_002B2A60(*slot, 1);
    }
    node = (UnkCamNode *)func_0014F420(sizeof(UnkCamNode));
    if (node != NULL) {
        node = func_002B28F0(node);
    }
    *slot = node;
    func_002AFD20(*slot);
    return *slot;
}

/* Misses on the loop induction variable (docs/hard-functions.md). */
s32 func_002B4B50(UnkCamSlots *slots, UnkCamNode *node) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (slots->nodes[i] == node) {
            return i;
        }
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4B90);

void func_002B4C10(UnkCamNode *node, const void *target, s32 arg2, s32 arg3) {
    func_002B61D0(&node->unk188, target, arg2, 2, arg3);
}

void func_002B4C20(UnkCamNode *node, s32 target, s32 arg2, s32 arg3) {
    func_002B61D0(&node->unk18C, &target, arg2, 5, arg3);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4C50);

#ifdef NON_MATCHING
extern "C" {
extern s32 D_0048F848;
extern u16 D_0048F84C[];
s32 func_002B4CC0(void);
}

/* Finds the next free bit from the cursor on, wrapping at 0x200 and skipping full halfwords,
 * marks it used and returns it; -1 when every bit is taken. */
s32 func_002B4CC0(void) {
    s32 n = D_0048F848;
    s32 count = 0x200;
    s32 bit;
    s32 mask;

    while (count-- != 0) {
        if (n >= 0x200) {
            n -= 0x200;
        }
        bit = n & 0xF;
        if (bit == 0 && D_0048F840.bits[n >> 4] == 0xFFFF) {
            n += 0x10;
            continue;
        }
        mask = 1 << bit;
        if (D_0048F840.bits[n >> 4] & mask) {
            n++;
            continue;
        }
        D_0048F84C[n >> 4] |= (u16)mask;
        D_0048F848 = n + 1;
        return n;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4CC0);
#endif

/* Matches, but its jump table is in the data the image keeps as assembly
 * (jtbl_00440CF0); it links from C once this unit's .rodata is split. */
/* Reads a value of type `type` into a 32-bit slot; types without a case are copied whole,
 * with their size from D_00440CD8. */
void func_002B4DA0(s32 *dst, void *src, s32 type) {
    switch (type) {
    case 0:
        *dst = *(s8 *)src;
        break;
    case 1:
        *dst = *(u8 *)src;
        break;
    case 3:
        *dst = *(s16 *)src;
        break;
    case 4:
        *dst = *(u16 *)src;
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
        *dst = *(s32 *)src;
        break;
    default:
        memcpy(dst, src, D_00440CD8[type]);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B4E30);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B52D0);

/* The tracked node of a value's address, or NULL. */
UnkTrackNode *func_002B5E80(void *value) {
    UnkTrackSlot *slot = D_0048F810.slots;
    s32 i;
    for (i = 0; i <= D_0048F810.last; i++, slot++) {
        if (slot->node != NULL && slot->node->value == value) {
            return slot->node;
        }
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B5EE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B5F50);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6000);

#ifdef NON_MATCHING
extern "C" void func_002B52D0(UnkTrackNode *node, s32 arg1, f32 time);

/* Calls func_002B52D0 for every tracked node whose value address lies in [start, end) and
 * returns how many there were. */
extern "C" s32 func_002B6100(void *start, void *end, s32 arg2, f32 time) {
    UnkTrackSlot *slot = D_0048F810.slots;
    s32 i;
    s32 count = 0;
    for (i = 0; i <= D_0048F810.last; i++, slot++) {
        if (slot->node != NULL && slot->node->value != NULL && slot->node->value >= start && slot->node->value < end) {
            func_002B52D0(slot->node, arg2, time);
            count++;
        }
    }
    return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6100);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B61D0);

#ifdef NON_MATCHING
/* Whether another tracked node's value address lies inside this node's value
 * (hard-functions.md: the game's loop-padding nop, and slot/start colouring). */
extern "C" s32 func_002B62B0(UnkTrackNode *node) {
    s32 i;
    UnkTrackSlot *slot = D_0048F810.slots;
    char *end = (char *)node->value + D_00440CD8[node->type];
    for (i = 0; i <= D_0048F810.last; i++, slot++) {
        if (slot->node == NULL) {
            continue;
        }
        if (slot->node != node && slot->node->value != NULL && slot->node->value >= node->value && slot->node->value < end) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B62B0);
#endif

void func_002B6340(UnkPair *pair, s32 a, s32 b) {
    if (pair != NULL) {
        pair->unk1C = a;
        pair->unk20 = b;
    }
}

/* Sets the callback pair (0x1C/0x20) of every tracked node of a value's address. */
extern "C" void func_002B6360(void *value, s32 callback, s32 arg) {
    UnkTrackSlot *slot = D_0048F810.slots;
    s32 i;
    for (i = 0; i <= D_0048F810.last; i++, slot++) {
        if (slot->node != NULL && slot->node->value == value) {
            func_002B6340((UnkPair *)slot->node, callback, arg);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B63C0);

#ifdef NON_MATCHING
/* Angles (view): a start and a target triple in radians. */
typedef struct UnkAngles {
    /* 0x00 */ char pad00[0x30];
    /* 0x30 */ f32 from[4];
    /* 0x40 */ f32 to[3];
} UnkAngles;

/* Brings each target angle within half a turn of its start angle (hard-functions.md: the
 * game reloads the constants on every pass). */
extern "C" void func_002B6480(UnkAngles *a) {
    s32 i;
    for (i = 0; i < 3; i++) {
        f32 to = a->to[i];
        f32 d = to - a->from[i];
        if (d > 3.141592f) {
            to -= 6.283184f;
        } else if (d < -3.141592f) {
            to += 6.283184f;
        }
        a->to[i] = to;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6480);
#endif

/* Sets unk18 of every tracked node whose value address lies in [start, end). */
extern "C" void func_002B6520(void *start, void *end, s32 value) {
    UnkTrackSlot *slot = D_0048F810.slots;
    f32 f = value;
    s32 i;
    for (i = 0; i <= D_0048F810.last; i++, slot++) {
        if (slot->node != NULL && slot->node->value >= start && slot->node->value < end) {
            slot->node->unk18 = f;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6590);

extern "C" void func_003D3290(void);
extern "C" void func_002AA850(void *obj, void *object);
extern "C" void func_002B4C50(void);
extern "C" void func_002A96B0(void);
extern "C" s32 func_002FDDB0(void);
extern "C" void func_002DDF90(s32 which);
extern "C" void func_002DE600(s32 mode);
extern "C" void func_00326DF0(void);
extern "C" void func_0032D1A0(void);
extern "C" void func_0035A5E0(void);
extern "C" void func_003B84C0(void);
extern "C" void *func_0014F420(u32 size);
extern "C" void *func_003B02E0(void *self);
extern char D_00486550[];
extern void *D_004864E8;
extern void *D_00505628;
extern igLongTimer *D_0048FC50;
extern s64 D_00493380;
extern s32 D_004933A0;
extern s64 D_004933A8;
extern s32 D_0049339C;

/* Sets up the game's systems, its clock and the option bits. */
extern "C" void func_002B6B30(void) {
    void *p;
    igLongTimer *timer;
    func_003D3290();
    func_002AA850(D_00486550, D_004864E8);
    func_002B4C50();
    func_002A96B0();
    func_002FDDB0();
    func_002DDF90(0);
    func_002DE600(0);
    func_00326DF0();
    func_0032D1A0();
    func_0035A5E0();
    func_003B84C0();
    p = func_0014F420(0xB0);
    if (p != NULL) {
        p = func_003B02E0(p);
    }
    D_00505628 = p;
    timer = igLongTimer::instantiateFromPool(NULL);
    D_0048FC50 = timer;
    timer->vfunc6C();
    D_00493380 = 0;
    D_004933A0 = 0;
    D_004933A8 = 0;
    D_0049339C = 0;
    D_00493370.unk0_5 = 0;
    D_00493370.unk0_6 = 0;
    D_00493370.unk0_7 = 0;
    D_00493370.unk28 = 0.0f;
    D_00493370.unk18 = 0x100;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B6C80);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", main);

/* Drops a reference to an Alchemy object. */
void func_002B7480(igObject *object) {
    object->_refCount--;
    if ((object->_refCount & 0x7FFFFF) == 0) {
        func_0015F5D0(object);
    }
}

/* Stores object at index in list, counting it and releasing the old element. */
extern "C" void func_002B74C0(igObjectList *list, int index, igObject *object) {
    list->setObject(index, object);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B7580);

INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B75F0);

/* Misses on the loop layout (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* The smallest power of two not below n. */
s32 func_002B76A0(s32 n) {
    s32 p = 1;

    while (p < n) {
        p <<= 1;
    }
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B76A0);
#endif

#ifdef NON_MATCHING
/* The largest power of two not above n (0 for n < 1). */
extern "C" s32 func_002B76D0(s32 n) {
    s32 p = 1;

    for (;;) {
        if (n < p) {
            p >>= 1;
            break;
        }
        p <<= 1;
    }
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", func_002B76D0);
#endif

/* Divides v by the length of dir. */
extern "C" void func_002B7700(UnkVec2f *v, UnkVec2f *dir) {
    f32 len = sqrtf(dir->x * dir->x + dir->y * dir->y);

    v->x /= len;
    v->y /= len;
}
