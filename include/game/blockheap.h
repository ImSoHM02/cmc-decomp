#ifndef GAME_BLOCKHEAP_H
#define GAME_BLOCKHEAP_H

#include "common.h"

/* The block heap of game_2B7750 (heap_init-heap_get_stats): a slot table of blocks carved from a
 * buffer, each a multiple of 16 bytes. Users keep their own records in the blocks and read a
 * slot's data as their own type (g_anim_heap in game_2B2C00 holds AnimNodes). */

/* A block of the heap: its data and size (a multiple of 16; 0 data is free). */
typedef struct HeapBlock {
    /* 0x0 */ u8 *data;
    /* 0x4 */ u32 size;
} HeapBlock;

/* The block heap heap_init sets up (0x2C bytes). */
typedef struct BlockHeap {
    /* 0x00 */ HeapBlock *slots;
    /* 0x04 */ s32 maxSlot;  /* the slot count - 1 */
    /* 0x08 */ u8 *rawBase; /* the base before alignment */
    /* 0x0C */ u8 *base;
    /* 0x10 */ u8 *end;
    /* 0x14 */ u32 alignAdd;  /* the alignment - 1 (0 for none) */
    /* 0x18 */ u32 alignMask; /* ~alignAdd */
    /* 0x1C */ s32 last; /* the last used slot */
    /* 0x20 */ u8 *top;  /* the end of the last block */
    /* 0x24 */ s32 unk24; /* only cleared (heap_init's memset of 0x2C bytes) */
    /* 0x28 */ s32 unk28; /* heap_init sets it to -1 when its last argument is non-zero */
} BlockHeap;

/* What heap_get_stats fills in. */
typedef struct HeapStats {
    /* 0x0 */ s32 used;    /* the number of used blocks */
    /* 0x4 */ u32 freeBytes; /* the gaps and the space above the top */
    /* 0x8 */ u32 largest; /* the largest of them */
} HeapStats;

#ifdef __cplusplus
extern "C" {
#endif

/* 1 no room, 2 table full, 5 past the end (heap_alloc, heap_free, heap_move_down). */
extern s16 g_heap_error;

void heap_init(BlockHeap *heap, void *start, void *end, s32 slotCount, HeapBlock *slots, s32 align, s32 flag);
s32 heap_find_slot(BlockHeap *heap, void *data);
u8 *heap_alloc(BlockHeap *heap, u32 size);
s32 heap_compact_slots(BlockHeap *heap);
s32 heap_insert_slot(BlockHeap *heap, s32 index);
void heap_get_stats(BlockHeap *heap, HeapStats *stats);
void heap_free(BlockHeap *heap, void *data);
u8 *heap_move_down(BlockHeap *heap, void *data);

#ifdef __cplusplus
}
#endif

#endif
