#include "common.h"
#include "game/fileload.h"
#include "game/script.h"
#include "game/layer2d.h"
#include "game/image2d.h"
#include "game/keymgr.h"
#include "game/blockheap.h"
#include "alchemy/igMemoryPool.h"

/* A 2D line intersection, a packed colour blend, a block heap (heap_init-heap_get_stats),
 * and four groups of event-script opcodes: script_op_layer2d on the units of the 2D layer
 * g_layer2d (loading models into slots, placing, colouring and animating units),
 * script_op_image2d on the entries of the image2d bank g_image2d_bank, script_op_movie playing the
 * MOVnnn.PSS movies, and script_op_anim2d on the 2D animations of g_anim2d, whose handlers run
 * on into game_2BB7A0 (docs/game-engine.md, "Event scripts"). Compiled as C++, so the
 * func_XXXXXXXX names are declared extern "C" below. */

extern "C" {

extern s32 g_script_layer2d_load;

extern s32 (*jtbl_00415180[])(void);
extern s32 (*jtbl_004151F0[])(void);
extern s32 (*jtbl_00415240[])(void);

void *__nw__FUi(u32 size);
void __dl__FPv(void *p);
s32 file_load_start(s32 dest, s32 table, s32 index);
void *file_load_take(s32 handle);
s32 layer2d_unit_create(Layer2D *set, s32 index, s32 *key, void *data, u32 flags);
s32 layer2d_unit_free(Layer2D *set, s32 index);
s32 layer2d_find_unit_by_model_id(Layer2D *set, s32 key);
/* Pose animations (game_2AFC10): a unit's or a bank entry's pose. A u16 `time` here: the
 * original's declarations disagreed (the definitions take s32; an s32 one changes these calls). */
void xform_scale_to(void *pose, UnkLayerVec4 *scale, u16 time, u32 mode);
void *xform_move_to(void *pose, UnkLayerVec4 *pos, u16 time, u32 mode);
void xform_turn_to_angles(void *pose, UnkLayerVec4 *rot, u16 time, u32 mode);
/* Handlers of the next unit (game_2BB7A0) in script_op_anim2d's table. */
s32 script_op_anim2d_start(void);
s32 script_op_anim2d_wait_end(void);
s32 script_op_anim2d_enable(void);
s32 script_op_nop_415250_5(void);
s32 script_op_nop_415250_6(void);
s32 script_op_nop_415250_7(void);
s32 script_op_anim2d_set_flags(void);
s32 script_op_anim2d_move(void);
s32 script_op_anim2d_scale(void);
s32 script_op_anim2d_rotate(void);
s32 script_op_anim2d_set_origin(void);
s32 script_op_anim2d_set_sort_key(void);
s32 script_op_anim2d_set_layer(void);
s32 script_op_anim2d_move_to_actor(void);
s32 script_op_anim2d_set_parent(void);
s32 script_op_anim2d_clear_parent(void);
s32 script_op_nop_415250_18(void);
s32 script_op_anim2d_set_play_marks(void);
s32 script_op_anim2d_set_speed(void);
s32 script_op_anim2d_fade_color(void);
s32 script_op_anim2d_refresh_battle_obj(void);
s32 script_op_nop_415250_23(void);
s32 script_op_anim2d_set_var(void);
s32 script_op_anim2d_test_var_jump(void);
s32 script_op_anim2d_wait_var(void);
s32 script_op_wait_file_queue_alloc(void);
s32 script_op_wait_file_queue_free(void);
s32 script_op_anim2d_borrow_object(void);
s32 script_op_nop_415250_30(void);
s32 script_op_nop_415250_31(void);
s32 script_op_anim2d_exists_jump(void);
s32 script_op_anim2d_test_time_jump(void);
s32 script_op_anim2d_wait_time(void);
s32 stage_find_id(void *stage, s32 id, s32 start);
extern void *g_stage;

}


extern "C" {

void anim2d_mgr_free(Anim2DMgr *mgr, s32 index);

void image2d_set_visible(Image2D *entry, s32 value);
void image2d_set_level(Image2D *entry, u16 value);
void image2d_set_color(Image2D *entry, s32 channel, ColorRGBA *color, u16 frames, u16 packed);
void image2d_set_flags(Image2D *entry, u32 bits, s32 mode);
s32 image2d_is_animating(Image2D *entry);
void image2d_bank_release_slot(Image2DBank *bank, s32 index);
s32 script_op_layer2d(void); s32 script_op_layer2d_load(void); s32 script_op_layer2d_set_flags(void); s32 script_op_layer2d_free(void);
s32 script_op_layer2d_load_range(void); s32 script_op_layer2d_free_range(void); s32 script_op_layer2d_setup(void); s32 script_op_layer2d_show(void);
s32 script_op_layer2d_rotate(void); s32 script_op_layer2d_move(void); s32 script_op_layer2d_scale(void); s32 script_op_layer2d_fade_alpha(void);
s32 script_op_layer2d_fade_color(void); s32 script_op_layer2d_set_record(void); s32 script_op_layer2d_set_key(void); s32 script_op_layer2d_set_layer(void);
s32 script_op_layer2d_add_wave(void); s32 script_op_layer2d_set_text(void); s32 script_op_layer2d_clear_text(void); s32 script_op_nop_415180_18(void);
s32 script_op_nop_415180_19(void); s32 script_op_layer2d_attach_image2d(void); s32 script_op_layer2d_copy_model(void); s32 script_op_layer2d_load_series(void);
s32 script_op_layer2d_set_model_id(void); s32 script_op_layer2d_exists_jump(void); s32 script_op_stall_415180_25(void); s32 script_op_layer2d_attach_stage_entry(void);
s32 script_op_layer2d_detach(void); s32 script_op_image2d(void); s32 script_op_image2d_load(void); s32 script_op_image2d_free_range(void);
s32 script_op_image2d_set_visible(void); s32 script_op_image2d_set_key(void); s32 script_op_image2d_set_level(void); s32 script_op_nop_4151F0_5(void);
s32 script_op_nop_4151F0_6(void); s32 script_op_image2d_rotate(void); s32 script_op_image2d_move(void); s32 script_op_image2d_scale(void);
s32 script_op_image2d_fade_color(void); s32 script_op_image2d_set_flags(void); s32 script_op_4151F0_12(void); s32 script_op_4151F0_13(void);
s32 script_op_image2d_wait_animating(void); s32 script_op_nop_4151F0_15(void); s32 script_op_image2d_set_script(void); s32 script_op_image2d_clear_script(void);
s32 script_op_movie(void); s32 script_op_movie_play(void); s32 script_op_anim2d(void); s32 script_op_anim2d_load(void);
s32 script_op_anim2d_free(void);
}

/* Misses on the 0.0f register and two load orders (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* A plain two-float vector passed by value; igVec2f, which has a copy constructor, compiles
 * the calls and the body differently. */
typedef struct UnkVec2f2B7 {
    f32 x, y;
} UnkVec2f2B7;

/* Intersects the line b + s*a with the line d + t*c (directions a and c); 0 when they are
   parallel, else 1 with the crossing point in out. */
extern "C" s32 line2d_intersect(UnkVec2f2B7 *out, UnkVec2f2B7 a, UnkVec2f2B7 b, UnkVec2f2B7 c, UnkVec2f2B7 d) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", line2d_intersect);
#endif

extern "C" s32 color_lerp_mmi(s32 from, s32 to, s32 t);

/* Blends two packed colours (color_lerp_mmi). */
extern "C" s32 color_lerp(s32 from, s32 to, s32 t) {
    return color_lerp_mmi(from, to, t);
}

/* Blends the 8 bytes of two packed colours with MMI instructions: from + ((to - from) * t >> 8)
 * per byte, t from 0 to 256. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", color_lerp_mmi);

/* Sets a heap up (heap, base, end, slot count, slot table or NULL to allocate one, alignment,
 * flag): an empty table, the base rounded up to the alignment, top at the base. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", heap_init);

/* Takes a block of the size rounded up to the heap's alignment: at the top when it fits (packing
 * the slot table first when it is full), else in the first gap between used blocks; returns its
 * address, or 0 with g_heap_error set (1 no room, 2 table full, 5 past the end). */
#ifdef NON_MATCHING
extern "C" u8 *heap_alloc(BlockHeap *heap, u32 size) {
    u32 need = heap->alignMask & (size + heap->alignAdd);
    HeapBlock *slots;
    HeapBlock *slot;
    HeapBlock *block;
    s32 last;
    s32 i;
    s32 j;
    u8 *data;
    HeapStats stats;

    if (need == 0) {
        return NULL;
    }
    last = heap->last;
    if (last < 0) {
        if ((u32)(heap->end - heap->base) >= need) {
            heap->last = 0;
            block = heap->slots;
            block->data = heap->top;
            block->size = need;
            heap->top += need;
            if (heap->top > heap->end) {
                g_heap_error = 5;
                return NULL;
            }
            return block->data;
        }
    } else if (heap->top + need <= heap->end) {
        if (last + 1 >= heap->maxSlot && !heap_compact_slots(heap)) {
            g_heap_error = 2;
            return NULL;
        }
        heap->last++;
        block = &heap->slots[heap->last];
        block->data = heap->top;
        block->size = need;
        heap->top += need;
        if (heap->top > heap->end) {
            g_heap_error = 5;
            return NULL;
        }
        return block->data;
    } else {
        slots = heap->slots;
        for (i = 0; i < last; i++) {
            slot = &slots[i];
            if (slot->data == NULL) {
                continue;
            }
            j = i + 1;
            while (slots[j].data == NULL) {
                j++;
            }
            if (slots[j].data < slot->data + slot->size + need) {
                i = j - 1;
                continue;
            }
            if (i + 1 != j) {
                j = i + 1;
            } else if (!heap_insert_slot(heap, j)) {
                data = slot->data;
                if (!heap_compact_slots(heap)) {
                    g_heap_error = 2;
                    return NULL;
                }
                i = heap_find_slot(heap, data);
                j = i + 1;
                if (!heap_insert_slot(heap, j)) {
                    heap_get_stats(heap, &stats);
                    g_heap_error = 2;
                    return NULL;
                }
            }
            slots[j].data = slots[i].data + slots[i].size;
            slots[j].size = need;
            return slots[j].data;
        }
    }
    g_heap_error = 1;
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", heap_alloc);
#endif

#ifdef NON_MATCHING
/* Packs the used slots of the heap's slot table to its front, in order, and clears the rest;
 * 0 when there was nothing to move, else 1. */
extern "C" s32 heap_compact_slots(BlockHeap *heap) {
    HeapBlock *to;
    HeapBlock *from;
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
            HeapBlock *dst;
            HeapBlock *src;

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
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", heap_compact_slots);
#endif

/* Frees the block holding `data`; when it was the last used one, the last used slot and the top
 * move down to the used block below it (g_heap_error = 5 when that overflows the heap). */
extern "C" void heap_free(BlockHeap *heap, void *data) {
    s32 index = heap_find_slot(heap, data);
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
            g_heap_error = 5;
        }
    } else {
        heap->top = heap->base;
    }
}

/* Makes slot `index` free for a new block by moving the used slots above it up by one; 0 when
 * the table has no free slot left, else 1 (the last used index grows to cover it). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", heap_insert_slot);

#ifdef NON_MATCHING
/* Moves the block holding `data` down to the end of the used block below it; returns where it
 * now is, or 0 (g_heap_error = 5) when the heap overflows. */
extern "C" u8 *heap_move_down(BlockHeap *heap, void *data) {
    s32 index = heap_find_slot(heap, data);
    HeapBlock *slots = heap->slots;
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
    HeapBlock *slot = &slots[index];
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
                g_heap_error = 5;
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
                    g_heap_error = 5;
                    return NULL;
                }
            }
            index = next;
        }
    }
    return slots[index].data;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", heap_move_down);
#endif

/* Index of the slot whose block starts at `data`, searching from the middle of the used slots
 * towards the address; -1 when no block starts there (or data is NULL). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", heap_find_slot);

/* Fills three words: the number of used blocks, the free bytes (the gaps and the space above
 * the top) and the largest of them. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", heap_get_stats);

/* Runs layer opcode g_script_subop through jtbl_00415180. */
s32 script_op_layer2d(void) {
    return jtbl_00415180[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
/* Creates unit op[0..1] + 0x20 of g_layer2d from model (group, id), first loading the model's
 * file over several steps (file_load_start) when no unit has it; bit 7 of the mode gives the unit
 * no model id. Returns 1 when done, 0x80 to run again next frame. */
s32 script_op_layer2d_load(void) {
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
        if (g_layer2d->units[slot] != NULL ? true : false) {
            if (layer2d_unit_free(g_layer2d, slot) == 0) {
                __dl__FPv(key);
                return 0x80;
            }
        }
        g_script_layer2d_load = -1;
        if (layer2d_find_unit_by_model_id(g_layer2d, *key) == 0) {
            g_script_layer2d_load = file_load_start(0, group, id);
            if (g_script_layer2d_load < 0) {
                g_script_data.pos += 6;
                __dl__FPv(key);
                return 1;
            }
        }
        g_script_data.step++;
    case 1:
        if (g_script_layer2d_load >= 0 && file_load_done(g_script_layer2d_load) == 0) {
            break;
        }
        g_script_data.step++;
    case 2:
        data = file_load_take(g_script_layer2d_load);
        layer2d_unit_create(g_layer2d, slot, key, data, flags);
        if (data != NULL) {
            ig_free_block(data);
        }
        g_script_data.pos += 6;
        __dl__FPv(key);
        return 1;
    }
    __dl__FPv(key);
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_load);
#endif

/* Sets the high half of unit op[0]'s flags (layer2d_unit_set_flags, mode op[3]). */
s32 script_op_layer2d_set_flags(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Layer2DUnit *unit = g_layer2d->units[(u16)(op[0] + 0x20)];
    u32 bits = unit->flags;
    bits |= (op[2] << 8 | op[1]) << 16;
    layer2d_unit_set_flags(unit, bits, (s8)op[3]);
    g_script_data.pos += 4;
    return 1;
}

/* Frees unit op[0] + 0x20 unless op[0] is 0xFF. */
s32 script_op_layer2d_free(void) {
    u8 raw = g_script_data.code[2];
    s16 index = raw;
    u16 slot = index + 0x20;
    if (raw != 0xFF) {
        layer2d_unit_free(g_layer2d, slot);
    }
    g_script_data.pos += 1;
    return 1;
}

/* As script_op_layer2d_load for every unit from op[0] to op[1], all from one model file; the load
 * handle waits in script register 0 (D_0048FDB4) between steps (unverified: no matching body yet). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_load_range);

#ifdef NON_MATCHING
/* Frees the units from u16 op[0..1] to u16 op[2..3] (+ 0x20). */
s32 script_op_layer2d_free_range(void) {
    s32 last = (g_script_data.code[5] << 8) + g_script_data.code[4] + 0x20;
    s32 i;
    for (i = (g_script_data.code[3] << 8) + g_script_data.code[2] + 0x20; i <= last; i++) {
        layer2d_unit_free(g_layer2d, i);
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_free_range);
#endif

#ifdef NON_MATCHING
/* Sets a unit up (layer2d_unit_setup) with a record, a layer (0xFF keeps the unit's), x, y, a
 * scale and the high half of its flags. */
s32 script_op_layer2d_setup(void) {
    s16 x = g_script_data.code[6] | (g_script_data.code[7] << 8);
    u16 index = g_script_data.code[2] | (g_script_data.code[3] << 8);
    u16 sx = g_script_data.code[10] | (g_script_data.code[11] << 8);
    s16 y = g_script_data.code[8] | (g_script_data.code[9] << 8);
    s32 record = g_script_data.code[4];
    s32 layer = g_script_data.code[5];
    u16 sy = g_script_data.code[12] | (g_script_data.code[13] << 8);
    u32 flags = (u16)(g_script_data.code[14] | (g_script_data.code[15] << 8)) << 16;
    Layer2DUnit *unit;

    if (layer == 0xFF) {
        unit = g_layer2d->units[(u16)(((s16)index & 0x7FFF) + 0x20)];
        if (unit != NULL) {
            layer2d_unit_setup(unit, unit->layer, record, x, y, sx, sy, flags);
        }
        g_script_data.pos += 14;
    } else {
        unit = g_layer2d->units[(u16)((s16)index + 0x20)];
        if (unit != NULL) {
            layer2d_unit_setup(unit, layer, record, x, y, sx, sy, flags);
        }
        g_script_data.pos += 14;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_setup);
#endif

#ifdef NON_MATCHING
/* Shows or hides unit op[0] (layer2d_unit_show). */
s32 script_op_layer2d_show(void) {
    u8 *op = &g_script_data.code[2];
    Layer2DUnit *unit = g_layer2d->units[(u16)(op[0] + 0x20)];
    if (unit != NULL ? true : false) {
        layer2d_unit_show(unit, op[1]);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_show);
#endif

/* Turns unit op[0] to the angle z / 1000 over a time (xform_turn_to_angles). */
s32 script_op_layer2d_rotate(void) {
    UnkLayerVec4 rot;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 z = (s16)((op[2] << 8) | op[1]) / 1000.0f;
    u16 time = ((op[4] << 8) | op[3]);
    s32 mode = (u16)((op[6] << 8) | op[5]);
    Layer2DUnit *unit = g_layer2d->units[(u16)(op[0] + 0x20)];
    if (unit != NULL ? true : false) {
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = z;
        rot.w = 1.0f;
        xform_turn_to_angles(unit, &rot, time, mode);
    }
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
/* Moves unit op[0..1] to (x, y) at depth 318 over a time (xform_move_to); -0x8000 takes x or y
 * from script registers 0 and 1. */
s32 script_op_layer2d_move(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s16 index = op[0] | (op[1] << 8);
    s16 x = op[2] | (op[3] << 8);
    s16 y = op[4] | (op[5] << 8);
    Layer2DUnit *unit;
    UnkLayerVec4 pos;

    if (x == -0x8000) {
        x = g_script_data.regs[0].h;
    }
    if (y == -0x8000) {
        y = g_script_data.regs[1].h;
    }
    unit = g_layer2d->units[(u16)(index + 0x20)];
    if (unit != NULL ? true : false) {
        pos.x = x;
        pos.y = y;
        pos.z = 318.0f;
        pos.w = 1.0f;
        xform_move_to(unit, &pos, op[6] | (op[7] << 8),
                      (u16)(op[8] | (op[9] << 8)));
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_move);
#endif

#ifdef NON_MATCHING
/* Scales unit op[0..1] to (x / 256, y / 256) over a time (xform_scale_to); 0xFFFF takes x or y
 * from script registers 0 and 1. */
s32 script_op_layer2d_scale(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 sx = op[2] | (op[3] << 8);
    u16 sy = op[4] | (op[5] << 8);
    s16 index = op[0] | (op[1] << 8);
    f32 fx;
    f32 fy;
    Layer2DUnit *unit;
    UnkLayerVec4 scale;

    if (sx == 0xFFFF) {
        sx = g_script_data.regs[0].hu;
    }
    if (sy == 0xFFFF) {
        sy = g_script_data.regs[1].hu;
    }
    fx = sx;
    fy = sy;
    unit = g_layer2d->units[(u16)(index + 0x20)];
    if (unit != NULL ? true : false) {
        scale.x = fx / 256.0f;
        scale.y = fy / 256.0f;
        scale.z = 1.0f;
        scale.w = 1.0f;
        xform_scale_to(unit, &scale, op[6] | (op[7] << 8),
                      (u16)(op[8] | (op[9] << 8)));
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_scale);
#endif

#ifdef NON_MATCHING
/* Fades the alpha of all four colour channels of a unit to op[4] over a time, then sets the
 * unit's flag bits 0x60000000 from the operand. */
s32 script_op_layer2d_fade_alpha(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 alpha = op[4];
    Layer2DUnit *unit = g_layer2d->units[(u16)((s16)(op[0] | (op[1] << 8)) + 0x20)];
    u32 bits = (u16)(op[2] | (op[3] << 8)) << 16;
    u16 frames = op[5] | (op[6] << 8);
    u16 packed = op[7] | (op[8] << 8);
    s32 i;

    if (unit != NULL ? true : false) {
        for (i = 0; i < 4; i++) {
            ColorRGBA color = unit->channels[i].color;
            color.a = alpha;
            layer2d_unit_set_color(unit, i, &color, frames, packed);
        }
        layer2d_unit_set_flags(unit, bits & 0x60000000, 1);
    }
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_fade_alpha);
#endif

#ifdef NON_MATCHING
/* Fades colour channel op[1] of a unit to (r, g, b) scaled by 205 / 255 and an alpha over a
 * time (layer2d_unit_set_color). */
s32 script_op_layer2d_fade_color(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Layer2DUnit **slot = &g_layer2d->units[(u16)(op[0] + 0x20)];
    u8 alpha = op[5];
    ColorRGBA color;

    if (*slot != NULL ? true : false) {
        color.r = op[2] * 205U / 255;
        color.g = op[3] * 205U / 255;
        color.b = op[4] * 205U / 255;
        color.a = alpha;
        layer2d_unit_set_color(*slot, (s8)op[1], &color, (op[7] << 8) | op[6], (op[9] << 8) | op[8]);
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_fade_color);
#endif

#ifdef NON_MATCHING
/* Sets unit op[0]'s record to op[1] and marks it dirty. */
s32 script_op_layer2d_set_record(void) {
    s32 record = g_script_data.code[3];
    Layer2DUnit *unit = g_layer2d->units[(u16)(g_script_data.code[2] + 0x20)];
    if (unit != NULL ? true : false) {
        unit->record = record;
        unit->dirty |= 3;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_set_record);
#endif

#ifdef NON_MATCHING
/* Stores the signed byte op[1] in unit op[0]'s key word (store_s32). */
s32 script_op_layer2d_set_key(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Layer2DUnit *unit = g_layer2d->units[(u16)(op[0] + 0x20)];
    if (unit != NULL ? true : false) {
        store_s32(&unit->key, (s8)op[1]);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_set_key);
#endif

#ifdef NON_MATCHING
/* Moves unit op[0] to layer op[1]. */
s32 script_op_layer2d_set_layer(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Layer2DUnit *unit = g_layer2d->units[(u16)(op[0] + 0x20)];
    if (unit != NULL ? true : false) {
        unit->layer = op[1];
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_set_layer);
#endif

#ifdef NON_MATCHING
/* Gives unit op[0] a wave block (layer2d_unit_new_wave) of size (x, y) whose phase runs from
 * -pi to pi over a number of frames. */
s32 script_op_layer2d_add_wave(void) {
    u16 frames = (g_script_data.code[8] << 8) | g_script_data.code[7];
    Layer2DUnit *unit = g_layer2d->units[(u16)(g_script_data.code[2] + 0x20)];
    u16 x = (g_script_data.code[4] << 8) | g_script_data.code[3];
    u16 y = (g_script_data.code[6] << 8) | g_script_data.code[5];

    if (unit != NULL ? true : false) {
        UnitWave *block = layer2d_unit_new_wave(unit);
        unit_wave_set_shape(block, x, y, 0, 0, 1);
        unit_wave_set_phase(block, -3.141592f, 3.141592f, frames, 0x10);
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_add_wave);
#endif

#ifdef NON_MATCHING
/* Hands the text at a relative offset to layer2d_text_attach with the unit's slot, when the unit
 * exists; layer2d_text_remove (script_op_layer2d_clear_text) clears that text entry again. */
s32 script_op_layer2d_set_text(void) {
    u8 *op = &g_script_data.code[2];
    u16 raw = g_script_data.code[2] | (g_script_data.code[3] << 8);
    u8 *text = op + (s16)(g_script_data.code[4] | (g_script_data.code[5] << 8)) + 2;
    s16 index = raw;
    s32 slot = (u16)(index + 0x20);

    if (g_layer2d->units[slot] != NULL ? true : false) {
        layer2d_text_attach(slot, text);
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_set_text);
#endif

#ifdef NON_MATCHING
/* Clears the slot's entry of the text table g_layer2d_texts (layer2d_text_remove) when the unit exists. */
s32 script_op_layer2d_clear_text(void) {
    s32 slot = (u16)(g_script_data.code[2] + 0x20);
    if (g_layer2d->units[slot] != NULL ? true : false) {
        layer2d_text_remove(slot);
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_clear_text);
#endif

/* Does nothing but skip two operand bytes. */
s32 script_op_nop_415180_18(void) {
    g_script_data.pos += 2;
    return 1;
}

/* Does nothing but skip one operand byte. */
s32 script_op_nop_415180_19(void) {
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Sets unit op[0] up with record op[1] and hangs its pose and its four colour channels from
 * entry op[2] of the image2d bank g_image2d_bank. */
s32 script_op_layer2d_attach_image2d(void) {
    s32 record = g_script_data.code[3];
    s32 slot = (u16)(g_script_data.code[2] + 0x20);
    Layer2DUnit *unit = g_layer2d->units[slot];
    u8 index = g_script_data.code[4];
    s32 i;

    if (record < g_layer2d->models[unit->model]->recordCount) {
        if (unit != NULL) {
            layer2d_unit_setup(unit, 0, record, 0, 0, 0x100, 0x100, 0x20000000);
        }
        g_layer2d->units[slot]->parent = (Layer2DUnit *)&g_image2d_bank->entries[index];
        for (i = 0; i < 4; i++) {
            g_layer2d->units[slot]->channels[i].parent = &g_image2d_bank->entries[index].channels[i];
        }
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_attach_image2d);
#endif

/* Gives unit op[1] unit op[0]'s model and record, with no sprite id. */
s32 script_op_layer2d_copy_model(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Layer2DUnit *from = g_layer2d->units[(u16)(op[0] + 0x20)];
    u16 record;
    Layer2DUnit *to = g_layer2d->units[(u16)(op[1] + 0x20)];
    record = from->record;

    layer2d_unit_set_model(to, from->model);
    to->record = record;
    to->dirty |= 3;
    layer2d_unit_set_sprite_id(to, -1);
    g_script_data.pos += 2;
    return 1;
}

/* Creates the units from op[0..1] to op[2..3] from consecutive model ids of one file (bit 7 of
 * op[6] steps the id's top byte instead), resuming over frames with its state in script
 * registers 0-3 (unverified: no matching body yet). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_load_series);

/* Gives the model of unit op[0..1] the id op[2..5] when no model has that id yet
 * (layer2d_find_slot_by_model_id) (unverified: no matching body yet). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_layer2d_set_model_id);

/* Jumps to the s16 op[2..3] when unit op[0..1] exists. */
s32 script_op_layer2d_exists_jump(void) {
    u8 *op = &g_script_data.code[2];
    s32 slot = (u16)(g_script_data.code[2] | (g_script_data.code[3] << 8)) + 0x20;
    if (g_layer2d->units[slot] != NULL ? true : false) {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
    }
    g_script_data.pos += 4;
    return 1;
}

/* Always returns 0x80: the script stays on this opcode. */
s32 script_op_stall_415180_25(void) {
    return 0x80;
}

/* Attaches a unit to a stage entry: flag bits 4-6 to 4 and the type to the entry index
 * stage_find_id gives for op[2] (layer2d_unit_attach_obj uses 2 for battle objects). */
s32 script_op_layer2d_attach_stage_entry(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot = (u16)(op[0] | (op[1] << 8)) + 0x20;
    s8 entry = stage_find_id(g_stage, op[2], 0);
    Layer2DUnit *unit = g_layer2d->units[slot];

    unit->flags &= ~0x70;
    unit->flags |= 0x40;
    unit->type = entry;
    g_script_data.pos += 3;
    return 1;
}

/* Detaches a unit: clears flag bits 4-6 and the type (see script_op_layer2d_attach_stage_entry). */
s32 script_op_layer2d_detach(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot = (u16)(op[0] | (op[1] << 8)) + 0x20;
    Layer2DUnit *unit = g_layer2d->units[slot];
    unit->flags &= ~0x70;
    unit->type = 0;
    g_script_data.pos += 2;
    return 1;
}

/* Runs image2d opcode g_script_subop through jtbl_004151F0; the handlers work on the entries
 * of the image2d bank g_image2d_bank. */
s32 script_op_image2d(void) {
    return jtbl_004151F0[g_script_data.args[0]]();
}

/* Loads an image2d object into bank entry op[0] from a model file, freeing the entry first;
 * the file comes from the file queue when it is there, else through file_load_start over steps
 * with its handle in g_script_image2d_load (unverified: no matching body yet). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_image2d_load);

#ifdef NON_MATCHING
/* Frees the bank entries op[0] to op[1] (below 24) with image2d_bank_release_slot; returns 0x81. */
s32 script_op_image2d_free_range(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    s32 last;

    last = op[1];
    for (i = op[0]; i <= last && i < 24; i++) {
        image2d_bank_release_slot(g_image2d_bank, i);
    }
    g_script_data.pos += 2;
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_image2d_free_range);
#endif

/* Shows or hides bank entry op[0] (image2d_set_visible). */
s32 script_op_image2d_set_visible(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    image2d_set_visible(&g_image2d_bank->entries[op[0]], op[1]);
    g_script_data.pos += 2;
    return 1;
}

/* Stores the signed byte op[1] in bank entry op[0]'s key word (store_s32). */
s32 script_op_image2d_set_key(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    store_s32(&g_image2d_bank->entries[op[0]].key, (s8)op[1]);
    g_script_data.pos += 2;
    return 1;
}

/* Sets bank entry op[0]'s level (image2d_set_level). */
s32 script_op_image2d_set_level(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 index = op[0];
    image2d_set_level(&g_image2d_bank->entries[index], (op[2] << 8) | op[1]);
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_nop_4151F0_5(void) {
    return 1;
}

s32 script_op_nop_4151F0_6(void) {
    return 1;
}

/* Turns bank entry op[0] to the angle z / 1000 over a time (xform_turn_to_angles). */
s32 script_op_image2d_rotate(void) {
    UnkLayerVec4 rot;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 z = (s16)((op[2] << 8) | op[1]) / 1000.0f;
    s32 time = (u16)((op[4] << 8) | op[3]);
    s32 mode = (u16)((op[6] << 8) | op[5]);
    Image2D *item = &g_image2d_bank->entries[op[0]];
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = z;
    rot.w = 1.0f;
    xform_turn_to_angles(item, &rot, time, mode);
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
/* Moves bank entry op[0] to (x, y) at depth 318 over a time (xform_move_to). */
s32 script_op_image2d_move(void) {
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
    xform_move_to(&g_image2d_bank->entries[index], &pos, time, mode);
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_image2d_move);
#endif

#ifdef NON_MATCHING
/* Scales bank entry op[0] to (x / 256, y / 256) over a time (xform_scale_to); 0xFFFF takes x or
 * y from script registers 0 and 1. */
s32 script_op_image2d_scale(void) {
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
    xform_scale_to(&g_image2d_bank->entries[(u8)(index & 0x7F)], &scale, op[5] | (op[6] << 8),
                  (u16)(op[7] | (op[8] << 8)));
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_image2d_scale);
#endif

#ifdef NON_MATCHING
/* Fades colour channel op[1] of bank entry op[0] to (r, g, b) scaled by 205 / 255 and an alpha
 * over a time (image2d_set_color). */
s32 script_op_image2d_fade_color(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 index = op[0];
    u8 r = op[2] * 205U / 255;
    u8 g = op[3] * 205U / 255;
    u8 b = op[4] * 205U / 255;
    u8 a = op[5];
    u16 frames = (op[7] << 8) | op[6];
    u16 packed = (op[9] << 8) | op[8];
    ColorRGBA color;

    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    image2d_set_color(&g_image2d_bank->entries[index], (s8)op[1], &color, frames, packed);
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_image2d_fade_color);
#endif

/* Sets the high half of bank entry op[0]'s flags (image2d_set_flags, mode op[3]). */
s32 script_op_image2d_set_flags(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 index = op[0];
    image2d_set_flags(&g_image2d_bank->entries[index], ((op[2] << 8) | op[1]) << 16, op[3]);
    g_script_data.pos += 4;
    return 1;
}

/* Sets the script position to 3 (absolute, where its neighbours add to it; the purpose is not
 * known). */
s32 script_op_4151F0_12(void) {
    g_script_data.pos = 3;
    return 1;
}

/* Sets the script position to 7 (absolute, like script_op_4151F0_12). */
s32 script_op_4151F0_13(void) {
    g_script_data.pos = 7;
    return 1;
}

/* Returns 0x80 (run again next frame) while image2d_is_animating gives 0 for bank entry op[0],
 * so the script waits until an animation runs on the entry. */
s32 script_op_image2d_wait_animating(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (image2d_is_animating(&g_image2d_bank->entries[op[0]]) == 0) {
        return 0x80;
    }
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_nop_4151F0_15(void) {
    return 1;
}

/* Points bank entry op[0]'s script (0xA4) at a relative offset and clears 0x9C and 0xA0. */
s32 script_op_image2d_set_script(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 *script = op + (s16)(op[1] | (op[2] << 8)) + 1;
    Image2D *entry = &g_image2d_bank->entries[op[0]];
    entry->unk9C = 0;
    entry->wait = 0;
    entry->script = script;
    g_script_data.pos += 3;
    return 1;
}

/* Clears bank entry op[0]'s script (0xA4) and the words 0x9C and 0xA0. */
s32 script_op_image2d_clear_script(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Image2D *entry = &g_image2d_bank->entries[op[0]];
    entry->unk9C = 0;
    entry->wait = 0;
    entry->script = NULL;
    g_script_data.pos += 1;
    return 1;
}

/* Runs movie opcode g_script_subop & 0x7F through jtbl_00415240, all four entries of which
 * are script_op_movie_play. */
s32 script_op_movie(void) {
    return jtbl_00415240[g_script_data.args[0] & 0x7F]();
}

/* Plays the movie cdrom0:\MOVIE\MOVnnn.PSS that op[0] picks (000-016) over several steps: stops
 * the game's sounds, creates g_movie_buffers (movie_buffers_init), retries the file until it opens,
 * runs movie_play and destroys the buffers, then brings the sounds back (unverified: no matching body yet). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_movie_play);

#ifdef NON_MATCHING
/* Runs 2D animation opcode g_script_subop through a local copy of the 35-handler table
 * D_00415250 (handlers in this unit and game_2BB7A0). */
s32 script_op_anim2d(void) {
    s32 (*steps[35])(void) = {
        script_op_anim2d_load, script_op_anim2d_free, script_op_anim2d_start, script_op_anim2d_wait_end,
        script_op_anim2d_enable, script_op_nop_415250_5, script_op_nop_415250_6, script_op_nop_415250_7,
        script_op_anim2d_set_flags, script_op_anim2d_move, script_op_anim2d_scale, script_op_anim2d_rotate,
        script_op_anim2d_set_origin, script_op_anim2d_set_sort_key, script_op_anim2d_set_layer, script_op_anim2d_move_to_actor,
        script_op_anim2d_set_parent, script_op_anim2d_clear_parent, script_op_nop_415250_18, script_op_anim2d_set_play_marks,
        script_op_anim2d_set_speed, script_op_anim2d_fade_color, script_op_anim2d_refresh_battle_obj, script_op_nop_415250_23,
        script_op_anim2d_set_var, script_op_anim2d_test_var_jump, script_op_anim2d_wait_var, script_op_wait_file_queue_alloc,
        script_op_wait_file_queue_free, script_op_anim2d_borrow_object, script_op_nop_415250_30, script_op_nop_415250_31,
        script_op_anim2d_exists_jump, script_op_anim2d_test_time_jump, script_op_anim2d_wait_time,
    };
    return steps[g_script_data.args[0]]();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_anim2d);
#endif

/* Loads item op[0] of g_anim2d: allocates it (anim2d_mgr_alloc), loads its file over steps with
 * the handle at 0xE0, then builds it and its resources (anim2d_mgr_load,
 * anim2d_res_create_marked); skipped when bit 5 of D_00493371 is set (unverified: no matching body yet). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_anim2d_load);

#ifdef NON_MATCHING
/* Frees item op[0] of g_anim2d (anim2d_mgr_free) when it exists. */
s32 script_op_anim2d_free(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = op[0];
    if (g_anim2d->items[index] != NULL ? true : false) {
        anim2d_mgr_free(g_anim2d, index);
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B7750", script_op_anim2d_free);
#endif
