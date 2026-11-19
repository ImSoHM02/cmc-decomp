#include "common.h"
#include <string.h>
#include "game/keymgr.h"
#include "game/stage.h"
#include "game/layer2d.h"
#include "game/script.h"
#include "game/options.h"
#include "game/battle.h"
#include "alchemy/igPsx2VisualContext.h"

/* A queue of file requests (func_003B8680-func_003B9350), then the callbacks of the event
 * track players (arguments: owner, value, mask, time left, a float time) and the audio buffers.
 * Compiled as C++ (configure.py), so functions keep their names through extern "C". */

/* A 0x20-byte file request. */
typedef struct UnkFileReq {
    /* 0x00 */ u32 flags; /* bit 0: load through mem_alloc_zeroed */
    /* 0x04 */ u16 state;
    /* 0x06 */ u16 priority;
    /* 0x08 */ u16 table;
    /* 0x0A */ u16 index;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 size;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} UnkFileReq;

typedef struct UnkFileQueue {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ u32 count8;
    /* 0x0C */ u32 countC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ UnkFileReq *items;
    /* 0x18 */ u32 capacity;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ void *unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
} UnkFileQueue;

/* The movie player's buffers (func_003BABE0 allocates them, movie_buffers_destroy is the destructor). */
typedef struct UnkAudioBufs {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ char pad02[0xA];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ void *unk18;
    /* 0x1C */ s32 unk18Size;
    /* 0x20 */ void *unk20;
    /* 0x24 */ void *unk24;
    /* 0x28 */ s32 unk24Size;
    /* 0x2C */ void *unk2C;
    /* 0x30 */ s32 unk2CSize;
    /* 0x34 */ void *audio; /* IOP heap: "audio buffer" */
    /* 0x38 */ s32 audioSize;
    /* 0x3C */ void *unk3C;
    /* 0x40 */ void *zero; /* IOP heap: "zero buffer" */
    /* 0x44 */ void *unk44;
} UnkAudioBufs;

/* A demultiplexed packet: its data and size at 0x08, 0x0C. */
typedef struct UnkAudioPacket {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ u8 *data;
    /* 0x0C */ u32 size;
} UnkAudioPacket;

/* The game's renderer (g_scene); only its visual context is known (as game_2B2C00's). */
typedef struct UnkRenderer3B8 {
    /* 0x00 */ char pad00[0x94];
    /* 0x94 */ igVisualContext *context;
} UnkRenderer3B8;

extern "C" {
extern UnkRenderer3B8 *g_scene;
s32 ig_object_is_of_type(igObject *object, igMetaObject *meta);
void func_001DAB70(igMatrix44f *m, f32 fovX, f32 fovY, f32 aspect, f32 nearZ, f32 farZ);

extern void *g_pool_set;
extern char D_00459BC0[];
extern char D_00459BD0[];

void *operator_new(u32 size);
void func_0014F610(void *p);
s32 func_002B1720(u16 table, u16 index);
s32 func_002B2500(void *p, s32 arg1);
void *mem_alloc_zeroed(void *owner, s32 arg1, u32 size, s32 align);
void func_00373B40(void *item, s32 value, s32 arg);
void *SifAllocIopHeap(s32 size);
extern u8 D_00505700[];
extern s32 (*D_00505760)(u8 *buf, s32 size);
extern u32 D_00505768;
extern u8 D_00505780[];
extern s32 D_00509780;
extern u32 D_00509788;
extern s32 D_00509790;
extern u32 D_00509798;
extern u32 D_005097A0;
extern u32 D_005097A8;
void func_0014F780(void *p);
s32 func_00280270(void *owner, u8 *data, s32 size);
s32 func_00289DA8(void *p);
void func_002B2D90(void *node, s32 arg1, s32 arg2, f32 target);
void func_002B2DC0(void *node, s32 arg1, s32 arg2, f32 target);
void func_002B3000(void *node, s32 arg1, s32 arg2, f32 target);
void func_002B3030(void *node, s32 arg1, s32 arg2, f32 target);
void *camera_nodes_get(void *slots, s32 index);
void snd_stream_get_space(void *stream, u8 **p1, s32 *n1, u8 **p2, s32 *n2);
void snd_stream_commit(void *stream, s32 size);
void func_003B9430(void);
void func_003B9440(void);
UnkAudioBufs *movie_buffers_destroy(UnkAudioBufs *self, s32 flags);
s32 func_003BAE40(UnkAudioBufs *self);
s32 func_003BB830(void *owner, UnkAudioPacket *pkt);
s32 func_003BB970(void *owner, UnkAudioPacket *pkt);
s32 func_003BBBD0(void *owner);
s32 movie_read_pump(void *owner, s32 wait);
s32 func_003BA450(s32 owner, u32 value, s32 time, f32 t);
s32 func_003BA4C0(s32 owner, u32 value, s32 time, f32 t);
s32 func_003BA530(s32 owner, u32 value, s32 time, f32 t);
s32 func_003BA5A0(s32 owner, u32 value, s32 time, f32 t);
s32 func_003B8680(UnkFileQueue *q);
s32 func_003B8EC0(UnkFileQueue *q);
s32 file_queue_grow(UnkFileQueue *q);
s32 func_002B16C0(u16 table, u16 index);
s32 file_queue_remove(UnkFileQueue *q, u32 i);
s32 func_003B9350(UnkFileReq *req, s32 *offset, s32 arg2);
s32 func_003B9EB0(void *owner, u32 value, s32 mask, s32 time);
void *iop_alloc_or_hang(s32 size, const char *name);
void func_003BBC40(void);

 s32 func_003B8750(void); s32 func_003B8AF0(UnkFileQueue *q, UnkFileReq *req); s32 func_003B8C70(UnkFileQueue *q, UnkFileReq *req, s32 remove);
s32 func_003B8D80(UnkFileQueue *q, UnkFileReq *out, s32 n); s32 func_003B8E30(UnkFileQueue *q, UnkFileReq *req, s32 pending); s32 func_003B8F60(void);
   
 s32 func_003B9450(UnkKeyItem *owner, s32 msg, u32 value, s32 time, f32 t); s32 func_003B9880(UnkKeyItem *owner, s32 msg, u32 value, s32 time, f32 t); s32 func_003B99D0(UnkKeyItem *owner, s32 msg, u32 value, s32 time, f32 t);
 s32 func_003B9F20(UnkKeyItem *owner, u32 value, u32 arg, s32 time, f32 t); s32 func_003B9FA0(s32 msg, u32 value, s32 time, f32 t); s32 func_003BA0B0(UnkKeyItem *owner, u32 value, u32 rgba, s32 time, f32 t);
s32 func_003BA1B0(s32 msg, u32 value, s32 time, f32 t); s32 func_003BA2D0(s32 msg, u32 value, s32 time, f32 t);  
  s32 func_003BA610(s32 msg, u32 value, s32 time, f32 t); s32 func_003BA8C0(s32 code, u32 msg, s32 value, f32 t);
s32 func_003BAAB0(s32 code, u32 msg, s32 value); UnkAudioBufs *func_003BABE0(UnkAudioBufs *self);  
 void func_003BAEC0(igPsx2VideoMode *out); s32 func_003BB040(void); 
 s32 func_003BBA50(void *owner);
 s32 func_003BBD10(void); s32 func_003BC060(void); s32 func_003BC390(void);
char *func_003BC7C0(char *p, char *out); char *func_003BC850(char *p);

}

s32 func_003B8680(UnkFileQueue *q) {
    if (q->flags & 1) {
        return -1;
    }
    if (q->unk20 == NULL) {
        return -1;
    }
    if (q->state == 2 && func_003B8EC0(q) != 0) {
        return 0;
    }
    if (q->items != NULL) {
        func_0014F610(q->items);
    }
    if (q->unk20 != NULL) {
        func_0014F610(q->unk20);
    }
    q->state = 0;
    q->count8 = 0;
    q->countC = 0;
    q->unk10 = 0;
    q->items = NULL;
    q->unk1C = 0;
    q->unk20 = NULL;
    q->capacity = 0;
    q->unk24 = 0;
    q->unk28 = -1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B8750);

/* Queues a copy of `req` (state 0, its size rounded up to 0x40) after the pending requests and
 * before the first waiting one of lower priority, growing the queue as needed; marks the queue
 * busy (1) unless it is in state 2. Returns the slot, or -1 when the queue is not set up. */
s32 func_003B8AF0(UnkFileQueue *q, UnkFileReq *req) {
    u32 i;
    UnkFileReq *item;

    if (q->unk1C == 0) {
        return -1;
    }
    while (q->countC >= q->capacity) {
        file_queue_grow(q);
    }
    for (i = q->count8; i < q->countC; i++) {
        if (q->items[i].state <= 0 && req->priority < q->items[i].priority) {
            break;
        }
    }
    item = &q->items[i];
    memmove(item + 1, item, (q->capacity - i - 1) << 5);
    item = &q->items[i];
    item->flags = req->flags;
    item->state = req->state;
    item->priority = req->priority;
    item->table = req->table;
    item->index = req->index;
    item->unk0C = req->unk0C;
    item->size = req->size;
    item->unk14 = req->unk14;
    item->unk18 = req->unk18;
    item->unk1C = req->unk1C;
    item->state = 0;
    item->size = func_002B16C0(item->table, item->index);
    item->size = (item->size + 0x3F) & ~0x3F;
    q->countC++;
    if (q->state != 2) {
        q->state = 1;
    }
    return i;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B8C70);

/* Copies the n-th loaded request (state 2, unk1C set) among the first count8 to out; returns
 * its slot, or -1. */
s32 func_003B8D80(UnkFileQueue *q, UnkFileReq *out, s32 n) {
    s32 found = 0;
    UnkFileReq *req = q->items;
    u32 i;

    for (i = 0; i < q->count8; i++, req++) {
        if (req->state == 2 && req->unk1C != 0) {
            if (found == n) {
                out->flags = req->flags;
                out->state = req->state;
                out->priority = req->priority;
                out->table = req->table;
                out->index = req->index;
                out->unk0C = req->unk0C;
                out->size = req->size;
                out->unk14 = req->unk14;
                out->unk18 = req->unk18;
                out->unk1C = req->unk1C;
                return i;
            }
            found++;
        }
    }
    return -1;
}

/* Finds the request for (table, index, unk18) among the first count8 (pending) or countC
 * requests; -1 if there is none. */
s32 func_003B8E30(UnkFileQueue *q, UnkFileReq *req, s32 pending) {
    u32 count;
    u32 i;

    if (pending) {
        count = q->count8;
    } else {
        count = q->countC;
    }
    for (i = 0; i < count; i++) {
        if (req->table == q->items[i].table && req->index == q->items[i].index &&
            req->unk18 == q->items[i].unk18) {
            return i;
        }
    }
    return -1;
}

#ifdef NON_MATCHING
/* Marks the waiting requests (state 1) done (3) and removes the others; returns how many are
 * left. */
s32 func_003B8EC0(UnkFileQueue *q) {
    u32 i = 0;

    while (i < q->countC) {
        u16 *state = &q->items[i].state;
        s32 now = *state;

        if (now == 1 || now == 3) {
            *state = 3;
            i++;
        } else {
            file_queue_remove(q, i);
        }
    }
    return q->countC;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B8EC0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B8F60);

s32 file_queue_grow(UnkFileQueue *q) {
    UnkFileReq *items = (UnkFileReq *)operator_new((q->capacity + 0x40) << 5);
    if (q->capacity != 0) {
        memcpy(items, q->items, q->capacity << 5);
    }
    memset(items + q->capacity, 0, 0x800);
    if (q->items != NULL) {
        func_0014F610(q->items);
    }
    q->items = items;
    q->capacity += 0x40;
    return q->capacity;
}

s32 file_queue_remove(UnkFileQueue *q, u32 i) {
    UnkFileReq *item;
    if (q->unk1C == 0) {
        return -1;
    }
    item = &q->items[i];
    memmove(item, item + 1, (q->capacity - i - 1) << 5);
    if (i < q->count8) {
        q->count8--;
    }
    if (i < q->countC) {
        q->countC--;
    }
    return i;
}

#ifdef NON_MATCHING
s32 func_003B9350(UnkFileReq *req, s32 *offset, s32 arg2) {
    s32 size = func_002B1720(req->table, req->index);
    u32 total;
    if (size == 0) {
        return 0;
    }
    if (!(req->flags & 1)) {
        return 0;
    }
    if (arg2 < -2) {
        arg2 = -2;
    }
    total = size + 0x200;
    arg2 = (s32)mem_alloc_zeroed(g_pool_set, arg2, total, 0x10);
    if (arg2 == 0) {
        arg2 = (s32)mem_alloc_zeroed(g_pool_set, -2, total, 0x10);
    }
    *offset = func_002B2500((void *)arg2, req->unk0C) - arg2;
    return arg2;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B9350);
#endif

extern "C" {
extern u8 D_0049BD87;
void scene_light_fade(u8 arg0, u16 arg1);
}
void func_003B9430(void) {
}

void func_003B9440(void) {
}

s32 func_003B9450(UnkKeyItem *owner, s32 msg, u32 value, s32 time, f32 t) {
    switch (msg) {
    case 0:
        return func_003B9880(owner, msg, value, time, t);
    case 1:
        if (time == 0) {
            func_00373B40(owner, 0x20000, 1);
        }
        break;
    case 2:
        return func_003B99D0(owner, msg, value, time, t);
    case 3:
        break;
    case 4:
        func_00373B40(owner, 0x80000, 0);
        func_00373B40(owner, 0x20000, 1);
        break;
    case 5:
        return func_003B9EB0(owner, msg, value, time);
    case 6:
        break;
    case 7:
        return func_003B9F20(owner, msg, value, time, t);
    case 8:
        if (time == 0) {
            scene_light_fade(value, (s32)t);
        }
        break;
    case 9:
        return func_003B9FA0(msg, value, time, t);
    case 10:
        break;
    case 11:
        return func_003BA0B0(owner, msg, value, time, t);
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
        return func_003BA1B0(msg, value, time, t);
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
        return func_003BA2D0(msg, value, time, t);
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB3:
    case 0xB4:
    case 0xB5:
        return func_003BA450(msg, value, time, t);
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
        return func_003BA4C0(msg, value, time, t);
    case 0xC0:
    case 0xC1:
    case 0xC2:
    case 0xC3:
    case 0xC4:
    case 0xC5:
        return func_003BA530(msg, value, time, t);
    case 0xC8:
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCC:
    case 0xCD:
        return func_003BA5A0(msg, value, time, t);
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
        return func_003BA610(msg, value, time, t);
    case 0x1D:
    case 0x1E:
        return func_003BA8C0(msg, value, time, t);
    case 0x1F:
        return func_003BAAB0(msg, value, time);
    case 0x20:
        if (D_0049BD87) {
            func_00373B40(owner, 0x20000, 1);
        } else {
            func_00373B40(owner, 0x20000, 0);
        }
        break;
    }
    return 1;
}

/* Message handler: sets the bits 0x800000/0x200000 (value bit 0, taking the speed t when 0x800000
 * was clear), 0x400000 (bit 1), 4 (bit 2) and 8 (bit 3) of the battle's message window (2 when
 * the battle has object 2, else 3), unless the owner has flag 0x200000. */
s32 func_003B9880(UnkKeyItem *owner, s32 msg, u32 value, s32 time, f32 t) {
    MsgWindow *win;

    if (time > 0) {
        return 1;
    }
    if (owner->flags & 0x200000) {
        return 1;
    }
    if (g_battle_mgr->objs[2]) {
        win = g_battle_mgr->msgs->windows[2];
    } else {
        win = g_battle_mgr->msgs->windows[3];
    }
    if (value & 1) {
        win->flags &= ~0x800000;
        if (!(win->flags & 0x800000)) {
            win->speed = (s32)t;
        }
        win->flags |= 0xA00000;
    } else {
        win->flags &= ~0xA00000;
    }
    if (value & 2) {
        win->flags |= 0x400000;
    } else {
        win->flags &= ~0x400000;
    }
    if (value & 4) {
        win->flags |= 4;
    } else {
        win->flags &= ~4;
    }
    if (value & 8) {
        win->flags |= 8;
    } else {
        win->flags &= ~8;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B99D0);

s32 func_003B9EB0(void *owner, u32 value, s32 mask, s32 time) {
    s32 now = time <= 0;
    if (mask != D_00503A40->data[6]) {
        if (now != 0) {
            func_00373B40(owner, 0x200000, 1);
        } else {
            func_00373B40(owner, 0x200000, 0);
            D_00503A40->data[0] = -1;
            D_00503A40->data[2] = -1;
        }
    }
    return 1;
}

#ifdef NON_MATCHING
s32 func_003B9F20(UnkKeyItem *owner, u32 value, u32 arg, s32 time, f32 t) {
    s32 now = time <= 0;
    if (arg & 1) {
        if (now) {
            owner->unkD8 = ((u16)(owner->unkD8 >> 16) << 16) | 0x4000;
            owner->unkD8 = (0x800 << 16) | (u16)owner->unkD8;
        } else {
            owner->unkD8 = (u16)(owner->unkD8 >> 16) << 16;
            owner->unkD8 = (u16)owner->unkD8;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B9F20);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B9FA0);

#ifdef NON_MATCHING
s32 func_003BA0B0(UnkKeyItem *owner, u32 value, u32 rgba, s32 time, f32 t) {
    UnkRGBA color;
    s32 hi = (u16)(rgba >> 16);
    s32 lo = (u16)rgba;
    u8 r = (hi & 0xFF) * 205 / 255;
    u8 g = (lo >> 8 & 0xFF) * 205 / 255;
    u8 b = (lo & 0xFF) * 205 / 255;
    u8 a = (hi >> 8 & 0xFF) * 128 / 255;

    if (time <= 0) {
        color.r = r;
        color.g = g;
        color.b = b;
        color.a = a;
        colornode_set_color((ColorChannel *)owner->channelA4, &color, (s32)t, 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BA0B0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BA1B0);

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BA2D0);

s32 func_003BA450(s32 owner, u32 value, s32 time, f32 t) {
    s16 target = value & 0xFFFF;
    s32 index = owner - 0xB0;
    if (time <= 0) {
        void *node = camera_nodes_get(g_camera_nodes, index);
        f32 goal = target;
        func_002B2D90(node, (s32)t, 0, goal);
    }
    return 1;
}

s32 func_003BA4C0(s32 owner, u32 value, s32 time, f32 t) {
    s16 target = value & 0xFFFF;
    s32 index = owner - 0xB8;
    if (time <= 0) {
        void *node = camera_nodes_get(g_camera_nodes, index);
        f32 goal = target;
        func_002B2DC0(node, (s32)t, 0, goal);
    }
    return 1;
}

s32 func_003BA530(s32 owner, u32 value, s32 time, f32 t) {
    s16 target = value & 0xFFFF;
    s32 index = owner - 0xC0;
    if (time <= 0) {
        void *node = camera_nodes_get(g_camera_nodes, index);
        f32 goal = target;
        func_002B3000(node, (s32)t, 0, goal);
    }
    return 1;
}

s32 func_003BA5A0(s32 owner, u32 value, s32 time, f32 t) {
    s16 target = value & 0xFFFF;
    s32 index = owner - 0xC8;
    if (time <= 0) {
        void *node = camera_nodes_get(g_camera_nodes, index);
        f32 goal = target;
        func_002B3030(node, (s32)t, 0, goal);
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BA610);

#ifdef NON_MATCHING
extern "C" {
void sound_queue_command(u32 command);
s32 func_002FDD20(u8 group, u8 song);
void flag_set(u16 flag);
}
/* A sound-effect message handler: the high byte of msg's upper half picks the action. 0 and 1
 * play note (msg bits 8-15) at velocity (bits 0-7) and volume (bits 16-23, 0xFF: 0x3F below
 * note 0x80, else 0x46) when value is 0, as sound_queue_command commands; with value > 0 they stop
 * it. 0x10 sets the pitch from t (0xF..0xEF1) when value <= 0. Type 1 returns 0 while
 * D_0049BD87 is set. */
extern "C" s32 func_003BA8C0(s32 code, u32 msg, s32 value, f32 t) {
    s32 on = value <= 0;
    s32 first = value == 0;
    u16 kind = (msg >> 16) & 0xFFFF;
    s32 type = (u8)(kind >> 8);

    switch (type) {
    case 0:
    case 1: {
        u8 note = (u16)msg >> 8;
        u8 volume = kind;
        u8 velocity = msg;

        if (volume == 0xFF) {
            volume = 0x46;
            if (note < 0x80) {
                volume = 0x3F;
            }
        }
        if (on) {
            if (first) {
                u8 key = note;

                flag_set((key & 0x7F) + 0x980);
                if (func_002FDD20(note, velocity) == 0) {
                    sound_queue_command(0x06003C00);
                    if (key < 0x80) {
                        sound_queue_command((key << 8) + 0x02000000 + velocity);
                        sound_queue_command((key << 8) + 0x03000000 + velocity);
                    } else {
                        sound_queue_command((key << 8) + velocity);
                        sound_queue_command(velocity + 0x01000000);
                    }
                    sound_queue_command(volume + 0x04000000);
                }
            }
            if ((type & 1) && D_0049BD87 != 0) {
                return 0;
            }
        } else {
            sound_queue_command(0x06003C00);
        }
        break;
    }
    case 0x10: {
        s8 velocity = (u16)msg;

        if (on) {
            u16 pitch = (s32)t;

            if (pitch > 0xEF1) {
                pitch = 0xEF1;
            }
            if (pitch < 0xF) {
                pitch = 0xF;
            }
            sound_queue_command((pitch << 8) + 0x06000000 + (u8)velocity);
        }
        break;
    }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BA8C0);
#endif

extern "C" {
void sound_queue_command(u32 command);
void func_002FFA10(void);
s32 func_002FF960(void);
void func_002FFAC0(void);
}

#ifdef NON_MATCHING
/* A voice message handler: the high byte of msg's upper half picks the action (0 and 0x10 play
 * voice id, the low half, as the voice opcodes do; 0x20 stops it), only when value <= 0 and
 * the voice switch (g_settings bit 1) is on (hard-functions.md: the 0xFFFF register). */
extern "C" s32 func_003BAAB0(s32 code, u32 msg, s32 value) {
    s32 on = value <= 0;
    u16 kind = (msg >> 16) & 0xFFFF;
    u16 id = msg;

    switch ((u8)(kind >> 8)) {
    case 0:
        if (on && id != 0xFFFF && g_settings.bit1 == 1) {
            sound_queue_command(id + 0x0C000000);
            D_0049D6A8.unk00 = 1;
            D_0049D6A8.unk04 = 0;
        }
        break;
    case 0x10:
        if (on && id != 0xFFFF && g_settings.bit1 == 1) {
            sound_queue_command(id + 0x0C000000);
            D_0049D6A8.unk00 = 0;
            D_0049D6A8.unk04 = 0;
        }
        break;
    case 0x20:
        if (on && (u16)msg != 0xFFFF && g_settings.bit1 == 1) {
            func_002FFA10();
            if (func_002FF960()) {
                func_002FFAC0();
            }
        }
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BAAB0);
#endif

UnkAudioBufs *func_003BABE0(UnkAudioBufs *self) {
    s32 size;
    self->unk14 = 0;
    self->unk0 = 0;
    self->unk1 = 0;
    self->unkC = 0;
    self->unk10 = 0;
    size = 0x152F6C;
    self->unk18 = mem_alloc_zeroed(g_pool_set, -2, size, 0x40);
    self->unk18Size = size;
    self->unk20 = mem_alloc_zeroed(g_pool_set, -2, 0x12C000, 0x40);
    self->unk44 = mem_alloc_zeroed(g_pool_set, -2, 0x38600, 0x40);
    self->unk24 = mem_alloc_zeroed(g_pool_set, -2, 0x30000, 0x40);
    self->unk24Size = 0x30000;
    size = 0xC000;
    self->unk2C = mem_alloc_zeroed(g_pool_set, -2, size, 0x40);
    self->unk2CSize = size;
    self->audio = iop_alloc_or_hang(0x6000, D_00459BC0);
    self->audioSize = 0x6000;
    self->unk3C = mem_alloc_zeroed(g_pool_set, -2, 0x800, 0x40);
    self->zero = iop_alloc_or_hang(0x800, D_00459BD0);
    return self;
}

UnkAudioBufs *movie_buffers_destroy(UnkAudioBufs *self, s32 flags) {
    if (self != NULL) {
        if (self->unk18 != NULL) {
            func_0014F610(self->unk18);
        }
        self->unk18 = NULL;
        if (self->unk20 != NULL) {
            func_0014F610(self->unk20);
        }
        self->unk20 = NULL;
        if (self->unk44 != NULL) {
            func_0014F610(self->unk44);
        }
        self->unk44 = NULL;
        if (self->unk24 != NULL) {
            func_0014F610(self->unk24);
        }
        self->unk24 = NULL;
        if (self->unk2C != NULL) {
            func_0014F610(self->unk2C);
        }
        self->unk2C = NULL;
        func_00289DA8(self->audio);
        self->audio = NULL;
        if (self->unk3C != NULL) {
            func_0014F610(self->unk3C);
        }
        self->unk3C = NULL;
        func_00289DA8(self->zero);
        self->zero = NULL;
        if ((s16)flags > 0) {
            func_0014F780(self);
        }
    }
    return self;
}

void *iop_alloc_or_hang(s32 size, const char *name) {
    void *p = SifAllocIopHeap(size);
    if (p == NULL) {
        while (1) {
        }
    }
    return p;
}

s32 func_003BAE40(UnkAudioBufs *self) {
    if (self->unk18 != NULL && self->unk20 != NULL && self->unk44 != NULL && self->unk24 != NULL && self->unk2C != NULL &&
        self->audio != NULL && self->unk3C != NULL && self->zero != NULL) {
        return 1;
    }
    return 0;
}

void func_003BAEC0(igPsx2VideoMode *out) {
    igPsx2VisualContext *cast;
    igVisualContext *current;

    current = g_scene->context;
    if (current != NULL && ig_object_is_of_type(current, igPsx2VisualContext::_Meta)) {
        cast = (igPsx2VisualContext *)current;
    } else {
        cast = NULL;
    }
    igRef<igPsx2VisualContext> context = cast;
    context->vfunc3EC(out);
    igPsx2VideoMode mode;
    mode._00 = 1;
    mode._01 = 1;
    mode._04 = 2;
    mode._08 = 1;
    mode._10 = 0;
    mode._0C = 59.94f;
    context->vfunc3E8(&mode);
    igMatrix44f projection;
    f32 fovX = 0.7853982f;
    f32 fovY = -0.017453292f;
    f32 nearZ = 1.0f;
    func_001DAB70(&projection, fovX, fovY, 1.25f, nearZ, 100.0f);
    context->vfunc320(0, &projection);
    *(volatile s64 *)0x12000000 = 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BB040);

#ifdef NON_MATCHING
s32 func_003BB830(void *owner, UnkAudioPacket *pkt) {
    u32 write = D_005097A0;
    u32 read = D_00509798;
    s32 avail = write - read;
    s32 over;
    if (avail < 0) {
        avail += D_00509790;
    }
    if (avail == 0 && write == D_005097A8) {
        avail = D_00509790;
    }
    if ((u32)avail < pkt->size) {
        return 0;
    }
    over = pkt->size + (read - D_00509788) - D_00509790;
    if (over > 0) {
        memcpy((void *)((read & 0x0FFFFFFF) | 0x20000000), pkt->data, pkt->size - over);
        memcpy((void *)((D_00509788 & 0x0FFFFFFF) | 0x20000000), pkt->data + (pkt->size - over), over);
        D_00509798 = D_00509788 + over;
    } else {
        memcpy((void *)((read & 0x0FFFFFFF) | 0x20000000), pkt->data, pkt->size);
        D_00509798 += pkt->size;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BB830);
#endif

s32 func_003BB970(void *owner, UnkAudioPacket *pkt) {
    u8 *p1;
    u8 *p2;
    s32 n1;
    s32 n2;
    s32 over;
    snd_stream_get_space(&D_00505700, &p1, &n1, &p2, &n2);
    pkt->size -= 4;
    pkt->data += 4;
    if ((u32)(n1 + n2) < pkt->size) {
        return 0;
    }
    over = pkt->size - n1;
    if (over > 0) {
        memcpy(p1, pkt->data, pkt->size - over);
        memcpy(p2, pkt->data + (pkt->size - over), over);
    } else {
        memcpy(p1, pkt->data, pkt->size);
    }
    snd_stream_commit(&D_00505700, pkt->size);
    return 1;
}

#ifdef NON_MATCHING
/* Sends the next part of the ring buffer to the IPU (DMA channel toIPU): waits through
 * movie_read_pump for 0x1000 bytes, then at most 0x1000 bytes from D_005097A8, wrapped. */
s32 func_003BBA50(void *owner) {
    s32 avail;
    s32 size;
    u32 start;

    start = D_005097A8;
    D_005097A0 = start;
    avail = D_00509798 - start;
    if (avail < 0) {
        avail += D_00509790;
    }
    while (avail < 0x1000) {
        if (movie_read_pump(owner, 1) == 0) {
            avail += 0xF;
            break;
        }
        avail = D_00509798 - D_005097A8;
        if (avail < 0) {
            avail += D_00509790;
        }
    }
    size = avail & ~0xF;
    if (size > 0x1000) {
        size = 0x1000;
    }

    start = D_005097A0;
    if (start + size > D_00509788 + D_00509790) {
        size = D_00509788 + D_00509790 - start;
    }
    *(volatile s32 *)0x1000B420 = size / 16;
    *(volatile u32 *)0x1000B410 = D_005097A0;
    *(volatile s32 *)0x1000B400 = 0x101;
    D_005097A8 = D_005097A0 + size;
    if (D_005097A8 >= D_00509788 + D_00509790) {
        D_005097A8 -= D_00509790;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BBA50);
#endif

s32 func_003BBBD0(void *owner) {
    u32 end = *(volatile u32 *)0x10000000 + D_00505768;
    while (*(volatile u32 *)0x10000000 < end) {
        movie_read_pump(owner, 0);
    }
    return 1;
}

void func_003BBC40(void) {
    while (1) {
    }
}

s32 movie_read_pump(void *owner, s32 wait) {
    u8 *data;
    s32 written;
    if (D_00509780 != 0) {
        data = (u8 *)&D_00509780 - D_00509780;
    } else {
        do {
            D_00509780 = D_00505760(D_00505780, 0x4000);
            if (D_00509780 == 0 && wait == 0) {
                return 0;
            }
        } while (D_00509780 == 0);
        data = D_00505780;
    }
    written = func_00280270(owner, data, D_00509780);
    D_00509780 -= written;
    return written;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BBD10);

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BC060);

INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003BC390);

/* Copies the next comma- or newline-separated field of p (leading spaces skipped) to out;
 * returns the text after the separator, or NULL at the end. */
char *func_003BC7C0(char *p, char *out) {
    while (*p == ' ') {
        p++;
        if (*p == '\0' || *p == ',' || *p == '\n') {
            break;
        }
    }
    while (*p != '\0' && *p != ',' && *p != '\n') {
        *out++ = *p++;
    }
    *out = '\0';
    if (*p == '\0') {
        return NULL;
    }
    return p + 1;
}

/* Returns the start of the next line. */
char *func_003BC850(char *p) {
    while (*p != '\n') {
        p++;
    }
    return p + 1;
}
