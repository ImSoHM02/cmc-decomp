#include "common.h"
#include "alchemy/igMath.h"
#include "sdk/sdk.h"
#include "game/fileload.h"
#include "game/sound.h"
#include "game/scene.h"
#include <string.h>
#include "game/keymgr.h"
#include "game/stage.h"
#include "game/layer2d.h"
#include "game/script.h"
#include "game/options.h"
#include "game/battle.h"
#include "alchemy/igPsx2VisualContext.h"
#include "game/filequeue.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"
#include "game/board.h"

/* Three parts of the game: the file request queue g_file_queue that loads the 2D animations'
 * files into one shared buffer (file_queue_free-file_req_unpack); the key messages of the 2D
 * animations (anim2d_key_message and its handlers: owner, value, time left, a float time); and the
 * movie player's buffers, IPU feed and sound stream (movie_buffers_init-movie_read_pump). Two text
 * field readers close it. Compiled as C++ (configure.py), so functions keep their names
 * through extern "C". */

/* The movie player's buffers (movie_buffers_init allocates them, movie_buffers_destroy is the destructor). */
typedef struct MovieBuffers {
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
} MovieBuffers;

/* A demultiplexed packet: its data and size at 0x08, 0x0C. */
typedef struct MoviePacket {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ u8 *data;
    /* 0x0C */ u32 size;
} MoviePacket;

extern "C" {
s32 ig_object_is_of_type(igObject *object, igMetaObject *meta);

extern void *g_pool_set;
extern char D_00459BC0[];
extern char D_00459BD0[];

s32 file_decompress(void *p, s32 src);
void *mem_alloc_zeroed(void *owner, s32, u32 size, s32 align);
void *ig_realloc(void *block, u32 size);
void anim2d_set_flags(void *item, s32 value, s32 arg);
extern u8 g_movie_sound_stream[];
extern s32 (*g_movie_read_fn)(u8 *buf, s32 size);
extern u32 g_movie_pump_ticks;
extern u8 g_movie_read_buf[];
extern s32 g_movie_read_left;
extern u32 g_movie_ring;
extern s32 g_movie_ring_size;
extern u32 g_movie_ring_write;
extern u32 g_movie_ring_dma;
extern u32 g_movie_ring_send;
s32 func_00280270(void *owner, u8 *data, s32 size);
s32 func_00289DA8(void *p);
void camera_node_set_offset_x(void *node, s32 frames, s32 mode, f32 target);
void camera_node_set_offset_y(void *node, s32 frames, s32 mode, f32 target);
void camera_node_set_points_offset_x(void *node, s32 frames, s32 mode, f32 target);
void camera_node_set_points_offset_y(void *node, s32 frames, s32 mode, f32 target);
void *camera_nodes_get(void *slots, s32 index);
void snd_stream_get_space(void *stream, u8 **p1, s32 *n1, u8 **p2, s32 *n2);
void snd_stream_commit(void *stream, s32 size);
void func_003B9430(void);
void func_003B9440(void);
/* Frees every buffer of movie_buffers_init and, when flags > 0, self. */
MovieBuffers *movie_buffers_destroy(MovieBuffers *self, s32 flags);
s32 movie_buffers_allocated(MovieBuffers *self);
s32 movie_video_write(void *owner, MoviePacket *pkt);
/* Copies an audio packet, after its 4-byte header, into the sound stream g_movie_sound_stream (in two parts
 * when its free space wraps); returns 0 when it does not fit, else 1. */
s32 movie_audio_write(void *owner, MoviePacket *pkt);
s32 movie_read_for(void *owner);
s32 movie_read_pump(void *owner, s32 wait);
/* Messages 0xB0-0xB5, 0xB8-0xBD, 0xC0-0xC5, 0xC8-0xCD (this and the next three): pass value
 * and t to camera node owner - base of g_camera_nodes when time <= 0. */
s32 anim2d_key_msg_camera_offset_x(s32 owner, u32 value, s32 time, f32 t);
s32 anim2d_key_msg_camera_offset_y(s32 owner, u32 value, s32 time, f32 t);
s32 anim2d_key_msg_camera_points_offset_x(s32 owner, u32 value, s32 time, f32 t);
s32 anim2d_key_msg_camera_points_offset_y(s32 owner, u32 value, s32 time, f32 t);
s32 file_queue_free(FileQueue *q);
s32 file_queue_drop_all(FileQueue *q);
s32 file_queue_grow(FileQueue *q);
s32 file_entry_size(u16 table, u16 index);
s32 file_queue_remove(FileQueue *q, u32 i);
s32 file_req_unpack(FileReq *req, s32 *offset, s32 pool);
/* Message 5: when `mask` differs from g_anim2d's data word 6, sets the item's flag 0x200000 when
 * time <= 0, else clears it and resets data words 0 and 2 to -1. */
s32 func_003B9EB0(void *owner, u32 value, s32 mask, s32 time);
/* Allocates `size` bytes of IOP heap; hangs when that fails (name is unused). */
void *iop_alloc_or_hang(s32 size, const char *name);
void movie_hang(void);

 void file_queue_update(FileQueue *q); s32 file_queue_add(FileQueue *q, FileReq *req); s32 file_queue_take_loaded(FileQueue *q, FileReq *req, s32 remove);
s32 file_queue_get_waiting(FileQueue *q, FileReq *out, s32 n); s32 file_queue_find(FileQueue *q, FileReq *req, s32 loadedOnly); s32 file_queue_compact(FileQueue *q, s32 maxMoves);
   
/* Runs message `msg` of a 2D animation key for item `owner` (key_store_slot sends what it does
 * not store): the handlers below, or a flag change of the item; returns the handler's result or
 * 1. */
 s32 anim2d_key_message(Anim2D *owner, s32 msg, u32 value, s32 time, f32 t); s32 anim2d_key_msg_window_flags(Anim2D *owner, s32 msg, u32 value, s32 time, f32 t); s32 anim2d_key_msg_battle_objs_move(Anim2D *owner, s32 msg, u32 value, s32 time, f32 t);
 s32 func_003B9F20(Anim2D *owner, u32 value, u32 arg, s32 time, f32 t); s32 anim2d_key_msg_fade_color(s32 msg, u32 value, s32 time, f32 t); s32 anim2d_key_msg_color(Anim2D *owner, u32 value, u32 rgba, s32 time, f32 t);
s32 anim2d_key_msg_camera_color(s32 msg, u32 value, s32 time, f32 t); s32 anim2d_key_msg_screen_rect(s32 msg, u32 value, s32 time, f32 t);  
  s32 anim2d_key_msg_sound(s32 msg, u32 value, s32 time, f32 t); s32 anim2d_key_msg_music(s32 code, u32 msg, s32 value, f32 t);
s32 anim2d_key_msg_voice(s32 code, u32 msg, s32 value); MovieBuffers *movie_buffers_init(MovieBuffers *self);  
 void movie_video_mode_set(igPsx2VideoMode *out); s32 movie_play(void); 
 s32 movie_ipu_feed(void *owner);
 igVec3f *board_mesh_add_wall(igVec3f *out, s32 x, s32 z, s32 top, s32 bottom, s32 side); igVec3f *board_mesh_add_top(igVec3f *out, s32 x, s32 z, s32 height); igVec3f *board_grid_build_mesh(BoardGrid *grid, s32 *triangles);
char *text_read_field(char *p, char *out); char *text_next_line(char *p);
void light_set_list(s32 index, u32 value, s32 frames, s32 count);

}

/* Frees the queue's request array and buffer and clears it. Returns 1 when done, 0 while a read
 * is still running (file_queue_drop_all left requests), -1 when flags bit 0 is set or there is no
 * buffer. */
s32 file_queue_free(FileQueue *q) {
    if (q->flags & 1) {
        return -1;
    }
    if (q->bufBlock == NULL) {
        return -1;
    }
    if (q->state == 2 && file_queue_drop_all(q) != 0) {
        return 0;
    }
    if (q->items != NULL) {
        ig_free_block(q->items);
    }
    if (q->bufBlock != NULL) {
        ig_free_block(q->bufBlock);
    }
    q->state = 0;
    q->loadedCount = 0;
    q->count = 0;
    q->bufUsed = 0;
    q->items = NULL;
    q->buf = 0;
    q->bufBlock = NULL;
    q->capacity = 0;
    q->bufSize = 0;
    q->pool = -1;
    return 1;
}

/* The queue's frame step (file_queue_frame calls it on g_file_queue): runs the callback of one loaded
 * request, starts the next read into the buffer when there is room (file_load_start, after
 * file_queue_compact packs the buffer), and on a finished read marks the request loaded (or removes
 * it if it was dropped) and moves to the next. */
#ifdef NON_MATCHING
/* The queue runs at most this many loaded requests' callbacks a frame. */
#define FILE_CALLBACKS_PER_FRAME 1
extern "C" {
s32 file_load_start(s32 dest, u16 table, u16 index);
extern f32 g_frame_time;
}
extern "C" void file_queue_update(FileQueue *q) {
    FileReq *req = q->items;
    FileReq *next;
    s32 done;
    u32 i;
    s32 result;

    if (req != NULL && q->buf != 0) {
        done = 0;
        if (q->delay <= 0.0f) {
            for (i = 0; i < q->loadedCount; i++, req++) {
                if (req->state == 2 && req->callback != NULL) {
                    result = req->callback(req);
                    if (result >= 0) {
                        req->callback = NULL;
                    }
                    if (result > 0) {
                        file_queue_remove(q, i);
                        q->delay += (f32)(u32)req->size / 32768.0f;
                    }
                    if (++done >= FILE_CALLBACKS_PER_FRAME) {
                        break;
                    }
                }
            }
        }
        next = &q->items[q->loadedCount];
        switch (q->state) {
        case 0:
            return;
        case 1:
            file_queue_compact(q, 1);
            if (!(next->flags & 2)) {
                if ((u32)(q->bufSize - q->bufUsed) < (u32)next->size) {
                    return;
                }
                next->data = q->buf + q->bufUsed;
                if (next->flags & 1) {
                    next->handle = file_load_start(next->data, next->table | 0x8000, next->index);
                } else {
                    next->handle = file_load_start(next->data, next->table, next->index);
                }
                if (next->handle < 0) {
                    return;
                }
            }
            next->state = 1;
            q->state = 2;
            break;
        case 2: {
            s32 removed;

            file_queue_compact(q, 1);
            if (!(next->flags & 2) && file_load_done(next->handle) == 0) {
                return;
            }
            removed = next->state == 3;
            next->state = 2;
            if (!removed && next->callback != NULL) {
                result = next->callback(next);
                if (result >= 0) {
                    next->callback = NULL;
                }
                if (result > 0) {
                    removed = 1;
                    q->delay += (f32)(u32)next->size / 32768.0f;
                }
            }
            if (removed) {
                file_queue_remove(q, q->loadedCount);
            } else {
                q->loadedCount++;
            }
            if (q->loadedCount < q->count) {
                q->state = 1;
            } else {
                q->state = 3;
            }
            break;
        }
        case 3:
            file_queue_compact(q, 1);
            if (q->loadedCount == 0 && q->count == 0) {
                q->state = 0;
            }
            break;
        }
        if (!(q->delay <= 0.0f)) {
            q->delay -= g_frame_time;
        }
        if (q->delay < 0.0f) {
            q->delay = 0.0f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", file_queue_update);
#endif

/* Queues a copy of `req` (state 0, its size rounded up to 0x40) after the loaded requests and
 * before the first waiting one of lower priority, growing the queue as needed; marks the queue
 * busy (1) unless it is in state 2. Returns the slot, or -1 when the queue is not set up. */
s32 file_queue_add(FileQueue *q, FileReq *req) {
    u32 i;
    FileReq *item;

    if (q->buf == 0) {
        return -1;
    }
    while (q->count >= q->capacity) {
        file_queue_grow(q);
    }
    for (i = q->loadedCount; i < q->count; i++) {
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
    item->data = req->data;
    item->size = req->size;
    item->handle = req->handle;
    item->owner = req->owner;
    item->callback = req->callback;
    item->state = 0;
    item->size = file_entry_size(item->table, item->index);
    item->size = (item->size + 0x3F) & ~0x3F;
    q->count++;
    if (q->state != 2) {
        q->state = 1;
    }
    return i;
}

/* Finds the loaded request (state 2) for req's table and index, copies it into req and, when
 * `remove` is set, removes it from the queue; returns its slot, or -1. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", file_queue_take_loaded);

/* Copies the n-th loaded request whose callback has not finished (state 2, callback set) to
 * out; returns its slot, or -1. */
s32 file_queue_get_waiting(FileQueue *q, FileReq *out, s32 n) {
    s32 found = 0;
    FileReq *req = q->items;
    u32 i;

    for (i = 0; i < q->loadedCount; i++, req++) {
        if (req->state == 2 && req->callback != 0) {
            if (found == n) {
                out->flags = req->flags;
                out->state = req->state;
                out->priority = req->priority;
                out->table = req->table;
                out->index = req->index;
                out->data = req->data;
                out->size = req->size;
                out->handle = req->handle;
                out->owner = req->owner;
                out->callback = req->callback;
                return i;
            }
            found++;
        }
    }
    return -1;
}

/* Finds the request for (table, index, owner) among the loaded ones (`loadedOnly` set) or all of
 * them; returns its slot, or -1. */
s32 file_queue_find(FileQueue *q, FileReq *req, s32 loadedOnly) {
    u32 count;
    u32 i;

    if (loadedOnly) {
        count = q->loadedCount;
    } else {
        count = q->count;
    }
    for (i = 0; i < count; i++) {
        if (req->table == q->items[i].table && req->index == q->items[i].index &&
            req->owner == q->items[i].owner) {
            return i;
        }
    }
    return -1;
}

/* Drops every request: one being read (state 1) is marked 3, so file_queue_update removes it when
 * the read ends, and the others are removed now. Returns how many are left. */
#ifdef NON_MATCHING
s32 file_queue_drop_all(FileQueue *q) {
    u32 i = 0;

    while (i < q->count) {
        u16 *state = &q->items[i].state;
        s32 now = *state;

        if (now == 1 || now == 3) {
            *state = 3;
            i++;
        } else {
            file_queue_remove(q, i);
        }
    }
    return q->count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", file_queue_drop_all);
#endif

/* Packs the loaded files in the buffer: moves each block of loaded requests down over the gap
 * before it (func_0029BAB8) and updates their data addresses and bufUsed. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", file_queue_compact);

/* Makes room for 0x40 more requests (a new zeroed array, the old one copied and freed); returns
 * the new capacity. */
s32 file_queue_grow(FileQueue *q) {
    FileReq *items = (FileReq *)operator_new((q->capacity + 0x40) << 5);
    if (q->capacity != 0) {
        memcpy(items, q->items, q->capacity << 5);
    }
    memset(items + q->capacity, 0, 0x800);
    if (q->items != NULL) {
        ig_free_block(q->items);
    }
    q->items = items;
    q->capacity += 0x40;
    return q->capacity;
}

/* Removes request i, moving the later ones down; returns i, or -1 when the queue is not set up. */
s32 file_queue_remove(FileQueue *q, u32 i) {
    FileReq *item;
    if (q->buf == 0) {
        return -1;
    }
    item = &q->items[i];
    memmove(item, item + 1, (q->capacity - i - 1) << 5);
    if (i < q->loadedCount) {
        q->loadedCount--;
    }
    if (i < q->count) {
        q->count--;
    }
    return i;
}

/* For a packed request (flags bit 0) allocates its unpacked size (file_unpacked_size) plus 0x200
 * bytes from pool `pool` (or -2 when that fails) and unpacks the file there with file_decompress (a
 * bit-stream decoder); returns the block and the data's offset in it in *offset, or 0. */
#ifdef NON_MATCHING
s32 file_req_unpack(FileReq *req, s32 *offset, s32 pool) {
    s32 size = file_unpacked_size(req->table, req->index);
    u32 total;
    if (size == 0) {
        return 0;
    }
    if (!(req->flags & 1)) {
        return 0;
    }
    if (pool < -2) {
        pool = -2;
    }
    total = size + 0x200;
    pool = (s32)mem_alloc_zeroed(g_pool_set, pool, total, 0x10);
    if (pool == 0) {
        pool = (s32)mem_alloc_zeroed(g_pool_set, -2, total, 0x10);
    }
    *offset = file_decompress((void *)pool, req->data) - pool;
    return pool;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", file_req_unpack);
#endif

extern "C" {
extern u8 g_snd_queue_count;
}
/* Hand the 2D animations' file tables to the queue (anim2d_file_tables_init calls them); both
 * are empty in this build. */
void func_003B9430(void) {
}

void func_003B9440(void) {
}

s32 anim2d_key_message(Anim2D *owner, s32 msg, u32 value, s32 time, f32 t) {
    switch (msg) {
    case 0:
        return anim2d_key_msg_window_flags(owner, msg, value, time, t);
    case 1:
        if (time == 0) {
            anim2d_set_flags(owner, 0x20000, 1);
        }
        break;
    case 2:
        return anim2d_key_msg_battle_objs_move(owner, msg, value, time, t);
    case 3:
        break;
    case 4:
        anim2d_set_flags(owner, 0x80000, 0);
        anim2d_set_flags(owner, 0x20000, 1);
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
        return anim2d_key_msg_fade_color(msg, value, time, t);
    case 10:
        break;
    case 11:
        return anim2d_key_msg_color(owner, msg, value, time, t);
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
        return anim2d_key_msg_camera_color(msg, value, time, t);
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
        return anim2d_key_msg_screen_rect(msg, value, time, t);
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB3:
    case 0xB4:
    case 0xB5:
        return anim2d_key_msg_camera_offset_x(msg, value, time, t);
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
        return anim2d_key_msg_camera_offset_y(msg, value, time, t);
    case 0xC0:
    case 0xC1:
    case 0xC2:
    case 0xC3:
    case 0xC4:
    case 0xC5:
        return anim2d_key_msg_camera_points_offset_x(msg, value, time, t);
    case 0xC8:
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCC:
    case 0xCD:
        return anim2d_key_msg_camera_points_offset_y(msg, value, time, t);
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
        return anim2d_key_msg_sound(msg, value, time, t);
    case 0x1D:
    case 0x1E:
        return anim2d_key_msg_music(msg, value, time, t);
    case 0x1F:
        return anim2d_key_msg_voice(msg, value, time);
    case 0x20:
        if (g_snd_queue_count) {
            anim2d_set_flags(owner, 0x20000, 1);
        } else {
            anim2d_set_flags(owner, 0x20000, 0);
        }
        break;
    }
    return 1;
}

/* Message handler: sets the bits 0x800000/0x200000 (value bit 0, taking the speed t when 0x800000
 * was clear), 0x400000 (bit 1), 4 (bit 2) and 8 (bit 3) of the battle's message window (2 when
 * the battle has object 2, else 3), unless the owner has flag 0x200000. */
s32 anim2d_key_msg_window_flags(Anim2D *owner, s32 msg, u32 value, s32 time, f32 t) {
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

extern "C" {
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);
void battle_obj_show(BattleObj *obj, u8 on);
void battle_obj_move_to(BattleObj *obj, s16 x, s16 y, s32 time, s32 mode);
void battle_obj_scale_to(BattleObj *obj, s32 time, s32 mode, f32 x, f32 y);
void *xform_move_to(Layer2DUnit *unit, igVec4f *pos, s32 time, s32 mode);
}

/* Message 2: moves the battle manager's object 2 (or 3 when there is none) in or out over t with
 * value bit 1 (battle_obj_move_to keys from or to x 0x280 or -0x280, side by value bit 3, with
 * battle_obj_scale_to from or to a quarter), and with bit 2 slides object 4 in and shows message
 * g_anim2d->data[3] of group 1 in message window 4 (msg_get, msg_window_set_text). Moving out
 * (value bit 0 clear) also resets the object's message window and moves 2D layer units 42 and 43
 * to (76, 856, 318). The moves take 6/10 and 4/10 of t. Nothing when time > 0 or while the item
 * has flag 0x200000. */
#ifdef NON_MATCHING
s32 anim2d_key_msg_battle_objs_move(Anim2D *owner, s32 msg, u32 value, s32 time, f32 t) {
    MsgTable *msgs = g_battle_mgr->msgs;
    s32 slow = 6.0f * t / 10.0f;
    s32 fast = 4.0f * t / 10.0f;
    BattleObj *panel = g_battle_mgr->objs[4];
    MsgWindow *text = msgs->windows[4];
    BattleObj *obj;
    MsgWindow *win;
    Layer2DUnit *unit;

    if (time > 0) {
        return 1;
    }
    if (owner->flags & 0x200000) {
        return 1;
    }
    obj = g_battle_mgr->objs[2];
    if (obj != NULL) {
        win = msgs->windows[2];
    } else {
        obj = g_battle_mgr->objs[3];
        win = msgs->windows[3];
    }
    if (value & 1) {
        if (value & 2) {
            battle_obj_show(obj, 1);
            if (value & 8) {
                battle_obj_move_to(obj, 0x280, 300, 0, 0);
                battle_obj_move_to(obj, 0x1E0, 300, fast, 0x8000);
                battle_obj_move_to(obj, 0, 300, slow, 0x2000);
                battle_obj_scale_to(obj, 0, 0, 0.25f, 0.25f);
                battle_obj_scale_to(obj, fast, 0x8000, 0.25f, 0.25f);
                battle_obj_scale_to(obj, slow, 0x2000, 1.0f, 1.0f);
            } else {
                battle_obj_show(obj, 1);
                battle_obj_move_to(obj, -0x280, 300, 0, 0);
                battle_obj_move_to(obj, 0, 300, fast, 0x8000);
                battle_obj_move_to(obj, 0, 300, slow, 0x2000);
                battle_obj_scale_to(obj, 0, 0, 0.25f, 0.25f);
                battle_obj_scale_to(obj, fast, 0x8000, 0.25f, 0.25f);
                battle_obj_scale_to(obj, slow, 0x2000, 1.0f, 1.0f);
            }
        }
        if (value & 4) {
            if (!(text->flags & 0x800000)) {
                text->speed = 0.0f;
            }
            text->x = 16;
            text->y = 7;
            text->flags |= 6;
            msg_window_set_text(text, msg_get(g_battle_mgr->msgs, 1, g_anim2d->data[3], NULL));
            battle_obj_show(panel, 1);
            if (value & 8) {
                battle_obj_move_to(panel, 0x288, 0x114, 0, 0);
                battle_obj_move_to(panel, 0x1A4, 0x114, fast, 0);
            } else {
                battle_obj_move_to(panel, -0xDC, 0x114, 0, 0);
                battle_obj_move_to(panel, 8, 0x114, fast, 0);
            }
        }
    } else {
        if (value & 2) {
            msg_window_reset(win);
            if (value & 8) {
                battle_obj_move_to(obj, 0x1E0, 300, slow, 0x8000);
                battle_obj_move_to(obj, 0x288, 300, fast, 0x2000);
                battle_obj_scale_to(obj, slow, 0, 0.25f, 0.25f);
            } else {
                battle_obj_move_to(obj, 0, 300, slow, 0x8000);
                battle_obj_move_to(obj, -0x280, 300, fast, 0x2000);
                battle_obj_scale_to(obj, slow, 0, 0.25f, 0.25f);
            }
        }
        unit = g_layer2d->units[42];
        if (unit != NULL ? 1 : 0) {
            igVec4f pos(76.0f, 856.0f, 318.0f, 1.0f);

            xform_move_to(unit, &pos, 6, 0);
        }
        unit = g_layer2d->units[43];
        if (unit != NULL ? 1 : 0) {
            igVec4f pos(76.0f, 856.0f, 318.0f, 1.0f);

            xform_move_to(unit, &pos, 6, 0);
        }
        if (value & 4) {
            if (value & 8) {
                battle_obj_move_to(panel, 0x288, 0x114, fast, 0);
            } else {
                battle_obj_move_to(panel, -0xDC, 0x114, fast, 0);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", anim2d_key_msg_battle_objs_move);
#endif

s32 func_003B9EB0(void *owner, u32 value, s32 mask, s32 time) {
    s32 now = time <= 0;
    if (mask != g_anim2d->data[6]) {
        if (now != 0) {
            anim2d_set_flags(owner, 0x200000, 1);
        } else {
            anim2d_set_flags(owner, 0x200000, 0);
            g_anim2d->data[0] = -1;
            g_anim2d->data[2] = -1;
        }
    }
    return 1;
}

/* Message 7: with arg bit 0, sets the halves of the item's word 0xD8 to 0x800 and 0x4000 when
 * time <= 0, else clears them; their role is not known. */
#ifdef NON_MATCHING
s32 func_003B9F20(Anim2D *owner, u32 value, u32 arg, s32 time, f32 t) {
    s32 now = time <= 0;
    if (arg & 1) {
        if (now) {
            owner->skipButtons = ((u16)(owner->skipButtons >> 16) << 16) | 0x4000;
            owner->skipButtons = (0x800 << 16) | (u16)owner->skipButtons;
        } else {
            owner->skipButtons = (u16)(owner->skipButtons >> 16) << 16;
            owner->skipButtons = (u16)owner->skipButtons;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", func_003B9F20);
#endif

/* Message 9: when time <= 0, sets the screen fade colour (packed in value: red bits 16-23,
 * green 8-15, blue 0-7, alpha 24-31 scaled by 128/255) over (s32)t frames. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", anim2d_key_msg_fade_color);

/* Message 11: when time <= 0, sets the colour of the item's channel at 0xA4 (colornode_set_color) to
 * the packed rgba, RGB scaled by 205/255 and alpha by 128/255, over (s32)t frames. */
#ifdef NON_MATCHING
s32 anim2d_key_msg_color(Anim2D *owner, u32 value, u32 rgba, s32 time, f32 t) {
    ColorRGBA color;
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
        colornode_set_color(&owner->channel, &color, (s32)t, 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", anim2d_key_msg_color);
#endif

/* Messages 0x80-0x85: when time <= 0, fades camera node msg - 0x80 of g_camera_nodes to the
 * packed RGBA in value over t frames (camera_node_set_color), with the colour bytes scaled by
 * 205/255 and the alpha by 128/255 as anim2d_key_msg_color does; returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", anim2d_key_msg_camera_color);

/* Messages 0x88-0x8D: when time <= 0, a full-screen 640x448 rectangle in layer msg - 0x88 with
 * the colour packed in value. */
#ifdef NON_MATCHING
s32 anim2d_key_msg_screen_rect(s32 msg, u32 value, s32 time, f32 t) {
    ColorRGBA color;
    s32 rect[4];
    s32 layer = msg - 0x88;
    s32 hi = (u16)(value >> 16);
    s32 lo = (u16)value;
    u8 r = (hi & 0xFF) * 255 / 255;
    u8 g = (lo >> 8 & 0xFF) * 255 / 255;
    u8 b = (lo & 0xFF) * 255 / 255;
    u8 a = (hi >> 8 & 0xFF) * 255 / 255;

    if (time <= 0) {
        color.r = r;
        color.g = g;
        color.b = b;
        color.a = a;
        rect[3] = 0;
        rect[1] = 0;
        rect[2] = 0x280;
        rect[0] = 0x1C0;
        light_set_rect(layer, rect, 0, 0);
        light_set_list(layer, 0x3F, 0, 0);
        light_set_blend(layer, 0x20000000);
        light_set_pass(layer, layer);
        light_set_color(layer, &color, (s32)t, 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", anim2d_key_msg_screen_rect);
#endif

/* Messages 0xB0-0xB5: when time <= 0, moves the screen x offset of camera node msg - 0xB0
 * (camera_node_set_offset_x) to the signed low half of value over t frames; returns 1. */
s32 anim2d_key_msg_camera_offset_x(s32 owner, u32 value, s32 time, f32 t) {
    s16 target = value & 0xFFFF;
    s32 index = owner - 0xB0;
    if (time <= 0) {
        void *node = camera_nodes_get(g_camera_nodes, index);
        f32 goal = target;
        camera_node_set_offset_x(node, (s32)t, 0, goal);
    }
    return 1;
}

/* Messages 0xB8-0xBD: the same for the y offset (camera_node_set_offset_y); returns 1. */
s32 anim2d_key_msg_camera_offset_y(s32 owner, u32 value, s32 time, f32 t) {
    s16 target = value & 0xFFFF;
    s32 index = owner - 0xB8;
    if (time <= 0) {
        void *node = camera_nodes_get(g_camera_nodes, index);
        f32 goal = target;
        camera_node_set_offset_y(node, (s32)t, 0, goal);
    }
    return 1;
}

/* Messages 0xC0-0xC5: the same for the x offset the node's points are drawn at
 * (camera_node_set_points_offset_x); returns 1. */
s32 anim2d_key_msg_camera_points_offset_x(s32 owner, u32 value, s32 time, f32 t) {
    s16 target = value & 0xFFFF;
    s32 index = owner - 0xC0;
    if (time <= 0) {
        void *node = camera_nodes_get(g_camera_nodes, index);
        f32 goal = target;
        camera_node_set_points_offset_x(node, (s32)t, 0, goal);
    }
    return 1;
}

/* Messages 0xC8-0xCD: the same for the points' y offset (camera_node_set_points_offset_y);
 * returns 1. */
s32 anim2d_key_msg_camera_points_offset_y(s32 owner, u32 value, s32 time, f32 t) {
    s16 target = value & 0xFFFF;
    s32 index = owner - 0xC8;
    if (time <= 0) {
        void *node = camera_nodes_get(g_camera_nodes, index);
        f32 goal = target;
        camera_node_set_points_offset_y(node, (s32)t, 0, goal);
    }
    return 1;
}

extern "C" {
extern u16 g_sound_channels[5];
s32 snd_queue_command(u32 command);
void snd_sound_play(u32 sound, s32 volume);
s32 snd_sound_stop(u32 sound);
s32 snd_channel_play_scaled(u32 sound, f32 volume, u8 pan, u16 delay);
void snd_channel_stop(u32 sound, u16 time);
}

/* Messages 0x10-0x1C, channel msg - 0x10, the action in the high byte of value's upper half: 0 and 1
 * play (time 0 or less) or stop the channel's sound g_sound_channels[channel] with velocity value bits 0-7,
 * pan bits 8-15 and volume bits 16-23 (0xFF: 120); ids from 0x8000 go through snd_channel_play_scaled
 * (volume / 127) and snd_channel_stop, the rest through snd_sound_play and snd_sound_stop. 0x10 and 0x11
 * queue command 0x08 (volume byte below 0x80) or 0x09 when time is 0; 0x20 stops the sound. Type 1 and
 * 0x11 return 0 while g_snd_queue_count is set. */
#ifdef NON_MATCHING
s32 anim2d_key_msg_sound(s32 msg, u32 value, s32 time, f32 t) {
    u8 channel = msg - 0x10;
    u16 kind = (value >> 16) & 0xFFFF;
    s32 type = (u8)(kind >> 8);
    s32 on = time <= 0;
    s32 first = time == 0;

    switch (type) {
    case 0:
    case 1: {
        u16 sound = g_sound_channels[channel];
        u8 velocity = value;
        u8 pan = (u16)value >> 8;
        u32 volume = (u8)kind;

        if (volume == 0xFF) {
            volume = 120;
        }
        if (on) {
            if ((type & 1) && g_snd_queue_count != 0) {
                return 0;
            }
            if (sound < 0x8000) {
                snd_sound_play((sound << 8) | velocity, volume);
            } else {
                snd_channel_play_scaled(((sound & 0x7FFF) << 8) | velocity, volume / 127.0f, pan, 0);
            }
        } else if (sound < 0x8000) {
            snd_sound_stop((sound << 8) | velocity);
        } else {
            snd_channel_stop((sound << 8) | velocity, 0xFFFF);
        }
        break;
    }
    case 0x10:
    case 0x11: {
        u16 command = value;

        if (on) {
            if (first) {
                if ((u8)kind < 0x80) {
                    snd_queue_command((channel << 16) + 0x08000000 + command);
                } else {
                    snd_queue_command((channel << 16) + 0x09000000 + command);
                }
            }
            if ((type & 1) && g_snd_queue_count != 0) {
                return 0;
            }
        }
        break;
    }
    case 0x20: {
        s8 velocity = (u16)value;
        u16 sound = g_sound_channels[channel];

        if (on) {
            if (sound < 0x8000) {
                snd_sound_stop((sound << 8) | (u8)velocity);
            } else {
                snd_channel_stop((sound << 8) | (u8)velocity, 0xFFFF);
            }
        }
        break;
    }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", anim2d_key_msg_sound);
#endif

#ifdef NON_MATCHING
extern "C" {
s32 snd_queue_command(u32 command);
s32 snd_song_is_playing(u8 group, u8 song);
}
/* A sound-effect message handler: the high byte of msg's upper half picks the action. 0 and 1
 * play note (msg bits 8-15) at velocity (bits 0-7) and volume (bits 16-23, 0xFF: 0x3F below
 * note 0x80, else 0x46) when value is 0, as snd_queue_command commands; with value > 0 they stop
 * it. 0x10 sets the pitch from t (0xF..0xEF1) when value <= 0. Type 1 returns 0 while
 * g_snd_queue_count is set. */
extern "C" s32 anim2d_key_msg_music(s32 code, u32 msg, s32 value, f32 t) {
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
                if (snd_song_is_playing(note, velocity) == 0) {
                    snd_queue_command(0x06003C00);
                    if (key < 0x80) {
                        snd_queue_command((key << 8) + 0x02000000 + velocity);
                        snd_queue_command((key << 8) + 0x03000000 + velocity);
                    } else {
                        snd_queue_command((key << 8) + velocity);
                        snd_queue_command(velocity + 0x01000000);
                    }
                    snd_queue_command(volume + 0x04000000);
                }
            }
            if ((type & 1) && g_snd_queue_count != 0) {
                return 0;
            }
        } else {
            snd_queue_command(0x06003C00);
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
            snd_queue_command((pitch << 8) + 0x06000000 + (u8)velocity);
        }
        break;
    }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", anim2d_key_msg_music);
#endif

extern "C" {
s32 snd_queue_command(u32 command);
}

#ifdef NON_MATCHING
/* A voice message handler: the high byte of msg's upper half picks the action (0 and 0x10 play
 * voice id, the low half, as the voice opcodes do; 0x20 stops it), only when value <= 0 and
 * the voice switch (g_settings bit 1) is on (hard-functions.md: the 0xFFFF register). */
extern "C" s32 anim2d_key_msg_voice(s32 code, u32 msg, s32 value) {
    s32 on = value <= 0;
    u16 kind = (msg >> 16) & 0xFFFF;
    u16 id = msg;

    switch ((u8)(kind >> 8)) {
    case 0:
        if (on && id != 0xFFFF && g_settings.bit1 == 1) {
            snd_queue_command(id + 0x0C000000);
            D_0049D6A8.unk00 = 1;
            D_0049D6A8.unk04 = 0;
        }
        break;
    case 0x10:
        if (on && id != 0xFFFF && g_settings.bit1 == 1) {
            snd_queue_command(id + 0x0C000000);
            D_0049D6A8.unk00 = 0;
            D_0049D6A8.unk04 = 0;
        }
        break;
    case 0x20:
        if (on && (u16)msg != 0xFFFF && g_settings.bit1 == 1) {
            snd_voice_cancel_queued();
            if (snd_voice_is_playing()) {
                snd_voice_stop();
            }
        }
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", anim2d_key_msg_voice);
#endif

/* Sets up the movie player's buffers: five EE blocks from g_pool_set and the IOP "audio buffer"
 * and "zero buffer". Returns self. */
MovieBuffers *movie_buffers_init(MovieBuffers *self) {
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

MovieBuffers *movie_buffers_destroy(MovieBuffers *self, s32 flags) {
    if (self != NULL) {
        if (self->unk18 != NULL) {
            ig_free_block(self->unk18);
        }
        self->unk18 = NULL;
        if (self->unk20 != NULL) {
            ig_free_block(self->unk20);
        }
        self->unk20 = NULL;
        if (self->unk44 != NULL) {
            ig_free_block(self->unk44);
        }
        self->unk44 = NULL;
        if (self->unk24 != NULL) {
            ig_free_block(self->unk24);
        }
        self->unk24 = NULL;
        if (self->unk2C != NULL) {
            ig_free_block(self->unk2C);
        }
        self->unk2C = NULL;
        func_00289DA8(self->audio);
        self->audio = NULL;
        if (self->unk3C != NULL) {
            ig_free_block(self->unk3C);
        }
        self->unk3C = NULL;
        func_00289DA8(self->zero);
        self->zero = NULL;
        if ((s16)flags > 0) {
            ig_free(self);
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

/* Returns 1 when every buffer of movie_buffers_init was allocated, else 0. */
s32 movie_buffers_allocated(MovieBuffers *self) {
    if (self->unk18 != NULL && self->unk20 != NULL && self->unk44 != NULL && self->unk24 != NULL && self->unk2C != NULL &&
        self->audio != NULL && self->unk3C != NULL && self->zero != NULL) {
        return 1;
    }
    return 0;
}

/* Saves the current video mode to out, sets the movie's mode (59.94 Hz, mode 2) and a projection
 * of pi/4 with aspect 1.25 and depth 1-100, and writes 1 to GS PMODE. */
void movie_video_mode_set(igPsx2VideoMode *out) {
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
    ig_matrix44f_make_perspective(&projection, fovX, fovY, 1.25f, nearZ, 100.0f);
    context->setMatrix(0, &projection);
    *(volatile s64 *)0x12000000 = 1;
}

/* The movie loop of script_op_movie_play: reads the stream through g_movie_read_fn and hands video packets to
 * movie_video_write, audio packets to movie_audio_write and the ring to the IPU (movie_ipu_feed), with the
 * sound stream g_movie_sound_stream started and stopped here. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", movie_play);

/* Copies a video packet into the IPU ring at g_movie_ring_write through the uncached mirror, wrapping at
 * the end; returns 0 when the free part (up to g_movie_ring_dma) is too small, else 1. */
#ifdef NON_MATCHING
s32 movie_video_write(void *owner, MoviePacket *pkt) {
    u32 write = g_movie_ring_dma;
    u32 read = g_movie_ring_write;
    s32 avail = write - read;
    s32 over;
    if (avail < 0) {
        avail += g_movie_ring_size;
    }
    if (avail == 0 && write == g_movie_ring_send) {
        avail = g_movie_ring_size;
    }
    if ((u32)avail < pkt->size) {
        return 0;
    }
    over = pkt->size + (read - g_movie_ring) - g_movie_ring_size;
    if (over > 0) {
        memcpy((void *)((read & 0x0FFFFFFF) | 0x20000000), pkt->data, pkt->size - over);
        memcpy((void *)((g_movie_ring & 0x0FFFFFFF) | 0x20000000), pkt->data + (pkt->size - over), over);
        g_movie_ring_write = g_movie_ring + over;
    } else {
        memcpy((void *)((read & 0x0FFFFFFF) | 0x20000000), pkt->data, pkt->size);
        g_movie_ring_write += pkt->size;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", movie_video_write);
#endif

s32 movie_audio_write(void *owner, MoviePacket *pkt) {
    u8 *p1;
    u8 *p2;
    s32 n1;
    s32 n2;
    s32 over;
    snd_stream_get_space(&g_movie_sound_stream, &p1, &n1, &p2, &n2);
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
    snd_stream_commit(&g_movie_sound_stream, pkt->size);
    return 1;
}

#ifdef NON_MATCHING
/* Sends the next part of the ring buffer to the IPU (DMA channel toIPU): waits through
 * movie_read_pump for 0x1000 bytes, then at most 0x1000 bytes from g_movie_ring_send, wrapped. */
s32 movie_ipu_feed(void *owner) {
    s32 avail;
    s32 size;
    u32 start;

    start = g_movie_ring_send;
    g_movie_ring_dma = start;
    avail = g_movie_ring_write - start;
    if (avail < 0) {
        avail += g_movie_ring_size;
    }
    while (avail < 0x1000) {
        if (movie_read_pump(owner, 1) == 0) {
            avail += 0xF;
            break;
        }
        avail = g_movie_ring_write - g_movie_ring_send;
        if (avail < 0) {
            avail += g_movie_ring_size;
        }
    }
    size = avail & ~0xF;
    if (size > 0x1000) {
        size = 0x1000;
    }

    start = g_movie_ring_dma;
    if (start + size > g_movie_ring + g_movie_ring_size) {
        size = g_movie_ring + g_movie_ring_size - start;
    }
    *(volatile s32 *)0x1000B420 = size / 16;
    *(volatile u32 *)0x1000B410 = g_movie_ring_dma;
    *(volatile s32 *)0x1000B400 = 0x101;
    g_movie_ring_send = g_movie_ring_dma + size;
    if (g_movie_ring_send >= g_movie_ring + g_movie_ring_size) {
        g_movie_ring_send -= g_movie_ring_size;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", movie_ipu_feed);
#endif

/* Keeps reading (movie_read_pump without waiting) until timer 0 has run g_movie_pump_ticks ticks;
 * returns 1. */
s32 movie_read_for(void *owner) {
    u32 end = *(volatile u32 *)0x10000000 + g_movie_pump_ticks;
    while (*(volatile u32 *)0x10000000 < end) {
        movie_read_pump(owner, 0);
    }
    return 1;
}

/* A decoder callback that hangs (movie_play hands it to func_00280FF8 with movie_ipu_feed and
 * movie_read_for). */
void movie_hang(void) {
    while (1) {
    }
}

/* Refills the 0x4000-byte buffer g_movie_read_buf through g_movie_read_fn when it is empty (g_movie_read_left
 * bytes left) and hands what is left to func_00280270 (owner, data, count), which returns how
 * much it took; returns that, or 0 with `wait` 0 when nothing could be read. */
s32 movie_read_pump(void *owner, s32 wait) {
    u8 *data;
    s32 written;
    if (g_movie_read_left != 0) {
        data = (u8 *)&g_movie_read_left - g_movie_read_left;
    } else {
        do {
            g_movie_read_left = g_movie_read_fn(g_movie_read_buf, 0x4000);
            if (g_movie_read_left == 0 && wait == 0) {
                return 0;
            }
        } while (g_movie_read_left == 0);
        data = g_movie_read_buf;
    }
    written = func_00280270(owner, data, g_movie_read_left);
    g_movie_read_left -= written;
    return written;
}

/* Writes the wall of cell (x, z) from height `top` down to the neighbour's height `bottom` on
 * side 0-3 (0 toward z + 1, 1 toward x + 1, 2 and 3 the other two), as board_grid_build_mesh asks;
 * returns the advanced write pointer. The vertex layout (with the u16 values D_00424BB0-D_00424BB4) is not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", board_mesh_add_wall);

/* Writes the top face of cell (x, z) at `height` as two triangles (six vertices) into out:
 * corners 16-19 of a 20-corner unit table (the other 16 are the four walls' corners), scaled by
 * the cell size D_00424BB0 x D_00424BB4 x D_00424BB2; returns the advanced write pointer. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", board_mesh_add_top);

/* Builds the geometry of a board grid for board_grid_make_model (game_35A5E0, called with
 * g_board->grids[0]): allocates 0x20F580 bytes and, for every cell of the width x depth grid
 * (16-byte cells, height byte at 0xC scaled by 1.25), a top face (board_mesh_add_top) and a wall
 * (board_mesh_add_wall) toward each neighbour that is lower (height 0 past the edge; the z - 1
 * wall is skipped at x = 0 instead of z = 0). Shrinks the block to the vertices written
 * (ig_realloc), stores the face count (six vertices each) in *quads when given, and returns the
 * shrunk block. */
#ifdef NON_MATCHING
/* The world height of cell (x, z) of grid: its height steps times 1.25, 0 outside the grid. */
static inline f32 gridCellHeight(BoardGrid *grid, s32 x, s32 z) {
    return (x >= 0 && z >= 0 && x < grid->w && z < grid->h) ? 1.25f * grid->cells[x + z * grid->w].height : 0.0f;
}

igVec3f *board_grid_build_mesh(BoardGrid *grid, s32 *quads) {
    igVec3f *start;
    igVec3f *out;
    s32 x;
    s32 z;
    s32 top;
    s32 bottom;
    s32 count;

    start = (igVec3f *)mem_alloc_zeroed(g_pool_set, -2, 0x20F580, 0x10);
    out = start;
    for (z = 0; z < grid->h; z++) {
        for (x = 0; x < grid->w; x++) {
            top = 1.25f * grid->cells[x + z * grid->w].height;
            out = board_mesh_add_top(out, x, z, top);
            if (z == grid->h - 1) {
                bottom = 0;
            } else {
                bottom = gridCellHeight(grid, x, z + 1);
            }
            if (bottom < top) {
                out = board_mesh_add_wall(out, x, z, top, bottom, 0);
            }
            if (x == grid->w - 1) {
                bottom = 0;
            } else {
                bottom = gridCellHeight(grid, x + 1, z);
            }
            if (bottom < top) {
                out = board_mesh_add_wall(out, x, z, top, bottom, 1);
            }
            /* The game tests x here where the cell below is z - 1; gridCellHeight still returns 0 at z = 0. */
            if (x == 0) {
                bottom = 0;
            } else {
                bottom = gridCellHeight(grid, x, z - 1);
            }
            if (bottom < top) {
                out = board_mesh_add_wall(out, x, z, top, bottom, 2);
            }
            if (x == 0) {
                bottom = 0;
            } else {
                bottom = gridCellHeight(grid, x - 1, z);
            }
            if (bottom < top) {
                out = board_mesh_add_wall(out, x, z, top, bottom, 3);
            }
        }
    }
    count = out - start;
    if (quads != NULL) {
        *quads = count / 6;
    }
    return (igVec3f *)ig_realloc(start, count * sizeof(igVec3f));
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B8680", board_grid_build_mesh);
#endif

/* Copies the next comma- or newline-separated field of p (leading spaces skipped) to out;
 * returns the text after the separator, or NULL at the end. */
char *text_read_field(char *p, char *out) {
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
char *text_next_line(char *p) {
    while (*p != '\n') {
        p++;
    }
    return p + 1;
}
