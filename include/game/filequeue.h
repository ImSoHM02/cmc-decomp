#ifndef GAME_FILEQUEUE_H
#define GAME_FILEQUEUE_H

#include "common.h"

/* The file request queue g_file_queue that loads the 2D animations' files into one shared
 * buffer. game_3B1960 creates and clears it (file_queue_create, file_queue_init); game_3B8680
 * runs it (file_queue_free-file_req_unpack). */

/* A 0x20-byte file request: file `index` of file table `table`, read into the queue's buffer
 * at `data`. The owner's callback runs once the file is in; it returns a negative value to be
 * called again next frame, and a positive one to have the request removed. */
typedef struct FileReq {
    /* 0x00 */ u32 flags; /* bit 0: packed file (read as table | 0x8000, unpacked by
                             file_req_unpack); bit 1: no read */
    /* 0x04 */ u16 state; /* 0 queued, 1 reading, 2 loaded, 3 dropped while reading */
    /* 0x06 */ u16 priority; /* smaller loads first */
    /* 0x08 */ u16 table;
    /* 0x0A */ u16 index;
    /* 0x0C */ s32 data; /* address in the queue's buffer */
    /* 0x10 */ s32 size; /* bytes, rounded up to 0x40 */
    /* 0x14 */ s32 handle; /* read handle of file_load_start, polled with file_load_done */
    /* 0x18 */ struct Anim2DRes *owner; /* the resource the file belongs to */
    /* 0x1C */ s32 (*callback)(struct FileReq *req); /* anim2d_res_on_loaded and the like */
} FileReq;

/* The queue (0x30 bytes). Requests 0..loadedCount-1 are read; the rest wait in priority order.
 * state: 0 idle, 1 start the next read, 2 reading, 3 all read. */
typedef struct FileQueue {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ u32 loadedCount;
    /* 0x0C */ u32 count;
    /* 0x10 */ s32 bufUsed; /* offset of the next read in buf */
    /* 0x14 */ FileReq *items;
    /* 0x18 */ u32 capacity;
    /* 0x1C */ s32 buf; /* 0: not set up */
    /* 0x20 */ void *bufBlock; /* the allocation behind buf */
    /* 0x24 */ s32 bufSize;
    /* 0x28 */ s32 pool; /* the memory pool file_queue_alloc_buffer allocated buf from; -1 after
                          * file_queue_free or a failed allocation */
    /* 0x2C */ f32 delay; /* file_queue_update: grows by size / 32768 for each file whose
                           * callback finishes and drops by g_frame_time; no callback runs
                           * while it is above 0, and at most one a frame */
} FileQueue;

/* Steps g_file_queue each frame once it exists (game_3B1960). */
extern "C" void file_queue_frame(void);
/* Creates g_file_queue when there is none; called once from game_init (game_3B1960). */
extern "C" void file_queue_create(void);

#endif
