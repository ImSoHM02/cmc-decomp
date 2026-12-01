#include "common.h"
#include "game/sound.h"
#include "game/script.h"
#include "game/scriptthreads.h"
#include "game/battle.h"
#include "game/options.h"
#include "game/flags.h"

/* Event-script opcode handlers (docs/game-engine.md, "Event scripts"): the script variables
 * (g_script_vars, D_00416000's sub-opcodes), the opcodes that start, end, wait on and test script
 * threads (g_script_threads, script_op_thread), and the music and sound opcodes (script_op_audio).
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

extern "C" {

extern u16 g_snd_driver_song_status;
extern u16 g_sound_channels[5];
extern u8 g_snd_queue_count;
extern u32 *g_snd_queue_read;
extern u32 g_snd_queue[];
extern u32 g_snd_queue_current[];
extern u16 g_pad_held;

extern s32 (*jtbl_00416070[])(void);
extern s32 (*jtbl_004160F0[])(void);
extern s32 (*jtbl_00416100[])(void);
extern s32 (*jtbl_00441450[])(void);

extern s32 D_00503068;

void script_thread_set_value(ScriptThreads *obj, u8 a, u8 b);
s32 script_thread_value_reached(ScriptThreads *obj, u8 a, u8 b);
void script_thread_set_owner(ScriptThreads *obj, s32 id, s32 b);
s32 script_thread_find_owner(ScriptThreads *obj, s32 id);
s32 script_thread_find_same(ScriptThreads *obj, s32 id);
s32 script_thread_find_free(ScriptThreads *obj, s32 a, s32 b);
s32 rand_n(s32 range);
void mem_print_pools(void);
void snd_game_set_master_volume(s32 value);
s32 snd_song_is_playing(u8 group, u8 song);
s32 snd_queue_command(u32 command);
s32 snd_queue_free(void);
void snd_effect_off(void);
void snd_channel_free(s32 channel);
void snd_sound_play(u32 sound, u8 volume);
s32 snd_sound_stop(u32 sound);
s32 snd_sound_stop_all(void);
s32 snd_channel_play_scaled(u32 sound, u8 a, u8 b, f32 volume);
void snd_channel_stop(s32 sound, u16 time);
void snd_channel_stop_all(void);
s32 func_002FF750(u32 sound, s32 a, u8 b, u8 c, u8 d, u16 e);
void snd_buffer_alloc_reset(void);
void snd_buffer_free_reset(void);
void snd_emitter_add(u32 sound, f32 *pos, u8 a, u8 b, f32 near, f32 far);
void snd_emitter_remove(u32 sound);
void snd_positional_add(u32 sound, f32 *pos, s32 a, f32 volume);
s32 script_op_vars_reset(void); s32 script_op_vars_next(void); s32 script_op_vars_prev(void); s32 script_op_var_set(void);
s32 script_op_var_arith(void); s32 script_op_var_add_range(void); s32 script_op_var_compare(void); s32 script_op_jump_on_var(void);
s32 script_op_var_random(void); s32 script_op_var_count_bits(void); s32 script_op_jump_on_var_mask(void); s32 script_op_var_scroll_to(void);
s32 script_op_var_read_mem(void); s32 script_op_mem_print_pools(void); s32 script_op_thread(void); s32 script_op_thread_start(void);
s32 script_op_thread_end(void); s32 script_op_thread_set_value(void); s32 script_op_thread_wait_value(void); s32 script_op_thread_set_owner(void);
s32 script_op_thread_wait_owner(void); s32 script_op_thread_end_owner(void); s32 script_op_thread_start_5D(void); s32 script_op_thread_start_5E(void);
s32 script_op_jump_on_thread_same(void); s32 script_op_thread_end_same_owner(void); s32 script_op_jump_on_thread(void); s32 script_op_restart_game(void);
s32 script_op_audio(void); s32 script_op_song_start(void); s32 script_op_song_volume_ramp(void); s32 script_op_song_set_volume(void);
s32 script_op_song_pause_stop(void); s32 script_op_sound_play(void); s32 script_op_sound_play_if_loaded(void); s32 script_op_sound_stop(void);
s32 script_op_sound_stop_all(void); s32 script_op_snd_buffer_alloc_reset(void); s32 script_op_snd_buffer_free_reset(void); s32 script_op_voice_play(void);
s32 script_op_voice_play_skippable(void); s32 script_op_voice_wait(void); s32 script_op_voice_cancel(void); s32 script_op_sound_queue_delay(void);
s32 script_op_sound_queue_wait(void); s32 script_op_sound_queue_ramp_wait(void); s32 script_op_416070_17(void); s32 script_op_sound_play_at(void);
s32 script_op_sound_emitter_add(void); s32 script_op_sound_emitter_remove(void); s32 script_op_channel_play(void); s32 script_op_channel_stop(void);
s32 script_op_driver_song_status_wait(void); s32 script_op_voice_song_status_wait(void); s32 script_op_channel_free(void); s32 script_op_voice_song_select(void);
s32 script_op_song_volume_ramp_kind(void); s32 script_op_nop_416070_28(void); s32 script_op_nop_416070_29(void); s32 script_op_voice_song_set_stereo(void);
s32 script_op_song_restart(void); s32 func_002F8440(void); s32 script_op_attack_song_start(void); s32 script_op_battle_obj(void);

}

/* Resets the variable blocks in mode op[0] (script_vars_reset). */
s32 script_op_vars_reset(void) {
    script_vars_reset(g_script_data.args[1]);
    g_script_data.pos = 3;
    return 1;
}

/* Moves to the next variable block (script_vars_switch(1), wrapping, word 8 carried along). */
s32 script_op_vars_next(void) {
    script_vars_switch(1);
    g_script_data.pos = 2;
    return 1;
}

/* Moves to the previous variable block (script_vars_switch(-1)). */
s32 script_op_vars_prev(void) {
    script_vars_switch(-1);
    g_script_data.pos = 2;
    return 1;
}

/* Sets variable DA2 to a 16-bit operand, read as game flags (DA3 bits 3-7 the count) or as a
 * variable number (DA3 bit 2) when asked. */
s32 script_op_var_set(void) {
    s32 *var = &g_script_vars[g_script_data.args[1]];
    s32 count = (u8)((g_script_data.args[2] & 0xF8) >> 3);
    s32 indirect = (u8)((g_script_data.args[2] & 4) >> 2);
    u32 value = (g_script_data.args[4] << 8) | g_script_data.args[3];

    if (count != 0) {
        value = flag_get_number(value, (u8)count);
    }
    if (indirect != 0) {
        value = g_script_vars[value];
    }
    *var = value;
    g_script_data.pos = 6;
    return 1;
}

/* Combines variable DA2 with an operand: DA3 is the operation. */
s32 script_op_var_arith(void) {
    s32 *var = &g_script_vars[g_script_data.args[1]];
    u8 op = g_script_data.args[2];
    s32 count = (u8)((g_script_data.args[3] & 0xF8) >> 3);
    s32 indirect = (u8)((g_script_data.args[3] & 4) >> 2);
    u32 value = (g_script_data.args[5] << 8) | g_script_data.args[4];

    if (count != 0) {
        value = flag_get_number(value, (u8)count);
    }
    if (indirect != 0) {
        value = g_script_vars[value];
    }
    switch (op) {
    case 0x00:
        *var = *var + value;
        break;
    case 0x01:
        *var = *var - value;
        break;
    case 0x02:
        *var = *var * value;
        break;
    case 0x03:
        *var = *var / value;
        break;
    case 0x04:
        *var = *var % value;
        break;
    case 0x80:
        *var = *var | value;
        break;
    case 0x81:
        *var = *var & value;
        break;
    case 0x82:
        *var = *var | value;
        *var = !*var;
        break;
    case 0x83:
        *var = *var & value;
        *var = !*var;
        break;
    case 0x84:
        *var = *var ^ value;
        break;
    case 0x40:
        *var = *var * value / 100;
        break;
    }
    g_script_data.pos = 7;
    return 1;
}

/* Adds a signed operand to variable DA2, then clamps (DA9 bit 0) or wraps (bit 1) it to a range;
 * DA9 bits 5-7 read the operands from variables. */
s32 script_op_var_add_range(void) {
    s32 *var = &g_script_vars[g_script_data.args[1]];
    s32 add = (s16)(g_script_data.args[2] | (g_script_data.args[3] << 8));
    s32 lo = (s16)(g_script_data.args[4] | (g_script_data.args[5] << 8));
    s32 hi = (s16)(g_script_data.args[6] | (g_script_data.args[7] << 8));
    s32 flags = g_script_data.args[8];

    if (flags & 0x20) {
        add = g_script_vars[add];
    }
    if (flags & 0x40) {
        lo = g_script_vars[lo];
    }
    if (flags & 0x80) {
        hi = g_script_vars[hi];
    }
    *var += add;
    if (flags & 1) {
        if (*var < lo) {
            *var = lo;
        }
        if (hi < *var) {
            *var = hi;
        }
    }
    if (flags & 2) {
        if (*var < lo) {
            *var = hi - (lo - *var) + 1;
        }
        if (hi < *var) {
            *var = lo + (*var - hi) - 1;
        }
    }
    g_script_data.pos = 10;
    return 1;
}

#ifdef NON_MATCHING
/* Compares variable DA2 with an operand (DA3 the test) and jumps on a match. */
s32 script_op_var_compare(void) {
    s32 hit = 0;
    u8 op = g_script_data.args[2];
    u32 cur = g_script_vars[g_script_data.args[1]];
    s32 count = (u8)((g_script_data.args[3] & 0xF8) >> 3);
    s32 indirect = (u8)((g_script_data.args[3] & 4) >> 2);
    u32 value = (g_script_data.args[7] << 24) | (g_script_data.args[6] << 16) | (g_script_data.args[4] | (g_script_data.args[5] << 8));

    if (count != 0) {
        value = flag_get_number(value, (u8)count);
    }
    if (indirect != 0) {
        value = g_script_vars[value];
    }
    switch (op) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    case 0x30:
        if (cur | value) {
            hit = 1;
        }
        break;
    case 0x31:
        if (cur & value) {
            hit = 1;
        }
        break;
    case 0x32:
        if (!(cur | value)) {
            hit = 1;
        }
        break;
    case 0x33:
        if (!(cur & value)) {
            hit = 1;
        }
        break;
    case 0x34:
        if (cur ^ value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return script_jump_table(0, 9);
    }
    g_script_data.pos = 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_var_compare);
#endif

/* A jump table on variable DA2 over the range DA3-DA4 to DA5-DA6 (2-byte entries). */
s32 script_op_jump_on_var(void) {
    u32 cur = g_script_vars[g_script_data.args[1]];
    u16 hi = (g_script_data.args[5] << 8) | g_script_data.args[4];
    u32 lo = (u16)((g_script_data.args[3] << 8) | g_script_data.args[2]);

    if (cur >= lo && cur <= hi) {
        return script_jump_table(cur - lo, 7);
    }
    g_script_data.pos = (hi - lo + 1) * 2 + 7;
    return 1;
}

/* Sets variable DA2 to a random number between two signed operands. */
s32 script_op_var_random(void) {
    s32 *var = &g_script_vars[g_script_data.args[1]];
    s32 lo = (s16)(g_script_data.args[2] | (g_script_data.args[3] << 8));
    s32 hi = (s16)(g_script_data.args[4] | (g_script_data.args[5] << 8));

    if (hi < lo) {
        lo ^= hi;
        hi ^= lo;
        lo ^= hi;
    }
    *var = lo + rand_n(hi - lo + 1);
    g_script_data.pos = 7;
    return 1;
}

/* Sets variable DA2 to the number of bits set in an operand. */
s32 script_op_var_count_bits(void) {
    s32 n = 0;
    s32 *var = &g_script_vars[g_script_data.args[1]];
    s32 count = (u8)((g_script_data.args[2] & 0xF8) >> 3);
    s32 indirect = (u8)((g_script_data.args[2] & 4) >> 2);
    u32 value = (g_script_data.args[4] << 8) | g_script_data.args[3];

    if (count != 0) {
        value = flag_get_number(value, (u8)count);
    }
    if (indirect != 0) {
        value = g_script_vars[value];
    }
    while (value != 0) {
        n += value & 1;
        value >>= 1;
    }
    *var = n;
    g_script_data.pos = 6;
    return 1;
}

#ifdef NON_MATCHING
/* A jump table on variable DA2 over a range, counting only the entries whose bit is set in a
 * 32-bit mask (DAB bit 0) or all of them. */
s32 script_op_jump_on_var_mask(void) {
    u32 cur = g_script_vars[g_script_data.args[1]];
    u32 bits = (g_script_data.args[9] << 24) | (g_script_data.args[8] << 16) | (g_script_data.args[6] | (g_script_data.args[7] << 8));
    u16 hi = g_script_data.args[4] | (g_script_data.args[5] << 8);
    u16 lo;
    s32 i, n;

    if (g_script_data.args[10] & 0x80) {
        bits = g_script_vars[bits];
    }
    lo = g_script_data.args[2] | (g_script_data.args[3] << 8);
    if (cur >= lo && cur <= hi) {
        u32 index = cur - lo;

        for (i = 0, n = 0; i <= hi - lo && bits != 0; i++) {
            if (n == index && (bits & 1)) {
                return script_jump_table(i, 12);
            }
            if (!(g_script_data.args[10] & 1) || (bits & 1)) {
                n++;
            }
            bits >>= 1;
        }
    }
    g_script_data.pos = (hi - lo + 1) * 2 + 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_jump_on_var_mask);
#endif

#ifdef NON_MATCHING
/* Moves the window [variable DA2, + DA9) so that it holds a value, within a range. */
s32 script_op_var_scroll_to(void) {
    s32 *var = &g_script_vars[g_script_data.args[1]];
    s32 value = (s16)(g_script_data.args[2] | (g_script_data.args[3] << 8));
    s32 lo = (s16)(g_script_data.args[4] | (g_script_data.args[5] << 8));
    s32 size = g_script_data.args[8];
    s32 hi = (s16)(g_script_data.args[6] | (g_script_data.args[7] << 8));

    if (g_script_data.args[9] & 0x10) {
        value = g_script_vars[value];
    }
    if (g_script_data.args[9] & 0x20) {
        lo = g_script_vars[lo];
    }
    if (g_script_data.args[9] & 0x40) {
        hi = g_script_vars[hi];
    }
    if (g_script_data.args[9] & 0x80) {
        size = g_script_vars[size];
    }
    if (value < lo) {
        *var = lo;
    } else if (hi < value) {
        *var = hi - size + 1;
        if (*var < lo) {
            *var = lo;
        }
    } else if (value < *var) {
        *var = value;
    } else if (value >= *var + size) {
        *var = value - size + 1;
        if (*var < lo) {
            *var = lo;
        }
    }
    g_script_data.pos = 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_var_scroll_to);
#endif

/* Reads a byte, halfword or word (DA5: size, bit 4 signed) at index DA4 of the address in
 * variable DA3 into variable DA2. */
s32 script_op_var_read_mem(void) {
    s32 *var = &g_script_vars[g_script_data.args[1]];
    u32 base = g_script_vars[g_script_data.args[2]];
    u32 index = g_script_data.args[3];
    s32 kind = g_script_data.args[4] & 0x1F;

    if (g_script_data.args[4] & 0x80) {
        index = g_script_vars[index];
    }
    switch (kind) {
    case 1:
        *var = *(u8 *)(index + base);
        break;
    case 0x11:
        *var = *(s8 *)(index + base);
        break;
    case 2:
        *var = ((u16 *)base)[index];
        break;
    case 0x12:
        *var = ((s16 *)base)[index];
        break;
    case 4:
        *var = ((u32 *)base)[index];
        break;
    case 0x14:
        *var = ((s32 *)base)[index];
        break;
    default:
        *var = 0;
        break;
    }
    g_script_data.pos = 6;
    return 1;
}

/* Main-table opcode 0x1F (g_script_ops): prints the memory pools (mem_print_pools), a debug aid. */
s32 script_op_mem_print_pools(void) {
    mem_print_pools();
    return 1;
}

/* Calls the handler for the current sub-opcode (g_script_subop); the table is a local copy of
 * D_00416040, which is in the data the image keeps as assembly. */
s32 script_op_thread(void) {
    s32 (*handlers[12])(void) = {
        script_op_thread_start, script_op_thread_end, script_op_thread_set_value, script_op_thread_wait_value,
        script_op_thread_set_owner, script_op_thread_wait_owner, script_op_thread_end_owner, script_op_thread_start_5D,
        script_op_thread_start_5E, script_op_jump_on_thread_same, script_op_thread_end_same_owner, script_op_jump_on_thread,
    };

    return handlers[g_script_data.args[0]]();
}

/* Starts script thread op[0] (0xFF: the first free one from 0x80) running the code at the signed
 * offset op[1..2] from op + 1. */
s32 script_op_thread_start(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 id = op[0];
    u8 *text = op + (s16)((op[2] << 8) | op[1]) + 1;

    if (id == 0xFF) {
        id = (u8)script_thread_find_free(g_script_threads, 0x80, 0xFE);
    }
    script_thread_new(g_script_threads, (u8)id, text);
    g_script_data.pos += 3;
    return 1;
}

/* Ends thread op[0] (0xFE: the last created, 0xFF: this one) and returns 0x81, so the
 * interpreter moves on and stops for this frame. */
s32 script_op_thread_end(void) {
    script_thread_end(g_script_threads, g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 0x81;
}

/* Sets the value word of thread op[0] to op[1] (script_thread_set_value). */
s32 script_op_thread_set_value(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 b = op[1];
    u8 a = op[0];

    script_thread_set_value(g_script_threads, a, b);
    g_script_data.pos += 2;
    return 1;
}

/* Waits (0x80) until the value word of thread op[0] reaches op[1] or the thread is gone. */
s32 script_op_thread_wait_value(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 b = op[1];
    u8 a = op[0];

    if (script_thread_value_reached(g_script_threads, a, b) != 0) {
        g_script_data.pos += 2;
        return 1;
    }
    return 0x80;
}

/* Makes the actor that code op[1] names (actor_resolve_code) the owner of thread op[0]. */
s32 script_op_thread_set_owner(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    script_thread_set_owner(g_script_threads, op[0], actor_resolve_code(op[1], 0));
    g_script_data.pos += 2;
    return 1;
}

/* Waits (0x80) while another live thread has the same owner as thread op[0]. */
s32 script_op_thread_wait_owner(void) {
    if (script_thread_find_owner(g_script_threads, script_thread_get_owner(g_script_threads, g_script_data.code[g_script_data.pos])) >= 0) {
        return 0x80;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Ends the first live thread (other than this one) owned by the actor that code op[0] names,
 * then returns 0x81 like script_op_thread_end. */
s32 script_op_thread_end_owner(void) {
    s32 thread = script_thread_find_owner(g_script_threads, actor_resolve_code(g_script_data.code[g_script_data.pos], 0));

    if (thread >= 0) {
        script_thread_end(g_script_threads, thread);
    }
    g_script_data.pos += 1;
    return 0x81;
}

/* Starts thread 0x5D on the code at op[1..2], owned by 0x1F, unless it already exists or bit 0 of
 * D_00503068 is set. The actor code op[0] is resolved and the result dropped. */
s32 script_op_thread_start_5D(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 *text;

    actor_resolve_code(op[0], 0);
    text = op + (s16)((op[2] << 8) | op[1]) + 1;
    if (g_script_threads->items[0x5D] == NULL && !(D_00503068 & 1)) {
        script_thread_new(g_script_threads, 0x5D, text);
        script_thread_set_owner(g_script_threads, 0x5D, 0x1F);
    }
    g_script_data.pos += 3;
    return 1;
}

/* As script_op_thread_start_5D for thread 0x5E, without the D_00503068 test. */
s32 script_op_thread_start_5E(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 *text;

    actor_resolve_code(op[0], 0);
    text = op + (s16)((op[2] << 8) | op[1]) + 1;
    if (g_script_threads->items[0x5E] == NULL) {
        script_thread_new(g_script_threads, 0x5E, text);
        script_thread_set_owner(g_script_threads, 0x5E, 0x1F);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Jumps to op[1..2] (absolute, then plus 3) when another thread runs the same code as thread
 * op[0] and script_thread_find_owner on thread op[0]'s owner is not 0 (so -1, none, also
 * jumps; the purpose of that test is open). */
s32 script_op_jump_on_thread_same(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (script_thread_find_same(g_script_threads, *op) >= 0) {
        s32 owner = script_thread_get_owner(g_script_threads, *op);

        if (script_thread_find_owner(g_script_threads, owner) != 0) {
            g_script_data.pos = (s16)((op[2] << 8) | op[1]);
            g_script_data.pos += 3;
            return 1;
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* When no other thread runs the same code as thread op[0], ends the first other live thread with
 * thread op[0]'s owner. */
s32 script_op_thread_end_same_owner(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (script_thread_find_same(g_script_threads, *op) < 0) {
        s32 thread = script_thread_find_owner(g_script_threads, script_thread_get_owner(g_script_threads, *op));

        if (thread >= 0) {
            script_thread_end(g_script_threads, thread);
        }
    }
    g_script_data.pos += 1;
    return 1;
}

/* Moves the code pointer to the signed offset op[2..3] from op + 2 (offset 0 there) when slot
 * op[1] holds a thread (op[0] != 0) or is empty (op[0] == 0). */
s32 script_op_jump_on_thread(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 jump = 0;

    if (g_script_threads->items[op[1]] != NULL) {
        if (op[0] != 0) {
            jump = 1;
        }
    } else if (op[0] == 0) {
        jump = 1;
    }
    if (jump) {
        g_script_data.code = op + (s16)((op[3] << 8) | op[2]) + 2;
        g_script_data.pos = 0;
    } else {
        g_script_data.pos += 4;
    }
    return 1;
}

/* Script opcode 30 (g_script_ops): restarts the game. Step 0 turns the sound effects off and the
 * master volume to 0, steps 1-4 wait a frame each, step 5 sets g_script_data.unk71, and from then
 * on it stalls (0x80): main leaves its loop when that byte is set, shuts down and reloads the
 * game's own executable with LoadExecPS2("cdrom0:\SLUS_209.40;1"). The switch table is data the
 * image keeps as assembly. */
s32 script_op_restart_game(void) {
    switch (g_script_data.step) {
    case 0:
        snd_effect_off();
        snd_game_set_master_volume(0);
    case 1:
    case 2:
    case 3:
    case 4:
        g_script_data.step++;
        break;
    case 5:
        g_script_data.unk71 = 1;
        g_script_data.step++;
        break;
    case 6:
        break;
    }
    return 0x80;
}

/* Calls the music and sound handler for the current sub-opcode from jtbl_00416070. */
s32 script_op_audio(void) {
    return jtbl_00416070[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
/* Starts a song: op[0] the group (0xFF with op[1] 0xFF: the loaded song, D_0049D6A8.songGroup/song), op[1]
 * the song, op[2] the volume; sets its heard flag 0x980 + group. */
s32 script_op_song_start(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 song = op[1];
    u8 volume = op[2];
    u8 group = op[0];

    if (g_script_options.skipText) {
        g_script_data.pos += 4;
        return 1;
    }
    if ((group | 0x80) == 0xFF && song == 0xFF) {
        group = D_0049D6A8.songGroup;
        song = D_0049D6A8.song;
    }
    g_battle_state.vars.unk160 = (group << 8) | song;
    if (group < 0x80) {
        flag_set(group + 0x980);
    } else {
        flag_set((group & 0x7F) + 0x980);
    }
    if (snd_song_is_playing(group, song) == 0) {
        if (snd_queue_free() < 5) {
            return 0x80;
        }
        snd_queue_command(0x06003C00);
        snd_queue_command(0x07000000);
        if (group < 0x80) {
            snd_queue_command((group << 8) + 0x02000000 + song);
            snd_queue_command((group << 8) + 0x03000000 + song);
        } else {
            snd_queue_command((group << 8) + song);
            snd_queue_command(song + 0x01000000);
        }
        snd_queue_command(volume + 0x04000000);
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_song_start);
#endif

/* Queues sound command kind 0x06, a volume ramp of the loaded song: op[0..1] the ramp's length in
 * frames (15 to 0xEF1), op[2] the target level (bits 0-6) and bit 7, which keeps a song ramped down
 * to 0 playing (snd_cmd_driver_song_ramp, snd_cmd_voice_song_ramp). The name's "tempo" is wrong. */
s32 script_op_song_volume_ramp(void) {
    u16 tempo = (g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos];
    u8 b = g_script_data.code[g_script_data.pos + 2];

    if (tempo > 0xEF1) {
        tempo = 0xEF1;
    }
    if (tempo < 0xF) {
        tempo = 0xF;
    }
    snd_queue_command((tempo << 8) + 0x06000000 + b);
    g_script_data.pos += 3;
    return 1;
}

/* Queues sound command kind 0x04 (snd_cmd_loaded_song_volume) with the volume op[0], kept at
 * 0x7E or below: the loaded song's volume, on the voice set or the driver song by its group.
 * Returns 1. */
s32 script_op_song_set_volume(void) {
    u8 volume = g_script_data.code[g_script_data.pos];

    if (volume >= 0x7F) {
        volume = 0x7E;
    }
    snd_queue_command(volume + 0x04000000);
    g_script_data.pos += 1;
    return 1;
}

/* Pauses or stops the loaded song through sound command kind 0x05 (snd_cmd_loaded_song): op[0] 0
 * queues sub-command 2 (pause toggle), or 3 (no action) when the song is already paused (status
 * 0x84 on the voice song or the driver song, by D_0049D6A8's song group); op[0] 1 queues 4 (stop).
 * The sub-command goes in bits 0-7 of the command word, but snd_cmd_song and snd_cmd_voice_song
 * read it from bits 8-15, which are 0 here, so the commands run case 0 (stereo off). */
s32 script_op_song_pause_stop(void) {
    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        if ((D_0049D6A8.songGroup < 0x80 && g_snd_voice_song->status == 0x84) ||
            (!(D_0049D6A8.songGroup < 0x80) && g_snd_driver_song_status == 0x84)) {
            snd_queue_command(0x05000003);
        } else {
            snd_queue_command(0x05000002);
        }
        break;
    case 1:
        snd_queue_command(0x05000004);
        break;
    case 2:
    case 3:
        break;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Plays sound op[1..2] of bank op[0] (0xFF: the script's, 0xFE: the battle's). */
s32 script_op_sound_play(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 bank = op[0];
    u16 sound = (op[2] << 8) | op[1];

    if (bank == 0xFF) {
        bank = g_script_data.regs[0].b;
        sound = g_script_data.regs[1].hu;
    } else if (op[0] == 0xFE) {
        bank = g_battle_sound.bank;
        sound = g_battle_sound.sound;
    }
    if (snd_queue_free() <= 0) {
        return 0x80;
    }
    if (bank < 0x80) {
        snd_queue_command(((bank & 0x7F) << 16) + 0x08000000 + sound);
    } else {
        snd_queue_command(((bank & 0x7F) << 16) + 0x09000000 + sound);
    }
    g_script_data.pos += 3;
    return 1;
}

#ifdef NON_MATCHING
/* Plays sound op[0..1] of bank op[2] (0xFF: the script's, 0xFE: the battle's) at volume op[3],
 * but only when one of the five sound channels holds it (g_snd.channelSounds, filled by the bank
 * loads): a plain channel starts it as a sound effect (snd_sound_play) and stops the search, a
 * streamed one (bit 15) plays it there scaled to op[3] / 127 with op[4] and op[5]
 * (snd_channel_play_scaled). Does nothing while the script skips (skipText); takes 6 bytes. */
s32 script_op_sound_play_if_loaded(void) {
    u8 *op = g_script_data.pos + g_script_data.code;
    u8 bank = op[2];
    u8 volume = op[3];
    u8 a = op[4];
    u8 b = op[5];
    u16 sound = (op[1] << 8) | op[0];
    s32 i;

    if (g_script_options.skipText) {
        g_script_data.pos += 6;
        return 1;
    }
    if (bank == 0xFF) {
        sound = g_script_data.regs[1].hu;
        bank = g_script_data.regs[2].b;
    } else if (bank == 0xFE) {
        sound = g_battle_sound.sound;
        bank = g_battle_sound.variant;
    }
    for (i = 0; i < 5; i++) {
        u16 slot = g_snd.channelSounds[i];

        if (slot < 0x8000) {
            if (sound == slot) {
                snd_sound_play((sound << 8) | bank, volume);
                break;
            }
        } else if (sound == (slot & 0x7FFF)) {
            snd_channel_play_scaled(((sound & 0x7FFF) << 8) | bank, a, b, (u32)volume / 127.0f);
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_sound_play_if_loaded);
#endif

#ifdef NON_MATCHING
/* Stops sound op[0..1] of bank op[2] (op[3]: the fade time, 0 none). */
s32 script_op_sound_stop(void) {
    u8 *op = g_script_data.pos + g_script_data.code;
    u8 bank = op[2];
    u16 sound = (op[1] << 8) | op[0];
    s32 i;

    for (i = 0; i < 5; i++) {
        u16 slot = g_snd.channelSounds[i];

        if (slot < 0x8000) {
            if (sound == slot) {
                snd_sound_stop((sound << 8) | bank);
                break;
            }
        } else if (sound == (slot & 0x7FFF)) {
            s32 time = op[3];

            if (time == 0) {
                time = 0xFFFF;
            }
            snd_channel_stop((sound << 8) | bank, time);
            break;
        }
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_sound_stop);
#endif

/* Stops every sound effect (snd_sound_stop_all) and every sound channel (snd_channel_stop_all). */
s32 script_op_sound_stop_all(void) {
    snd_sound_stop_all();
    snd_channel_stop_all();
    return 1;
}

/* Allocates the IOP buffer and clears the voice state (snd_buffer_alloc_reset); returns 0x81. */
s32 script_op_snd_buffer_alloc_reset(void) {
    snd_buffer_alloc_reset();
    return 0x81;
}

/* Frees the IOP buffer and clears the voice floats (snd_buffer_free_reset); returns 0x81. */
s32 script_op_snd_buffer_free_reset(void) {
    snd_buffer_free_reset();
    return 0x81;
}

/* Queues voice op[0..1] (command 0x0C; 0xFFFF none) when bit 1 of g_settings is set, waiting
 * (0x80) for a free queue slot, and clears the two voice words of D_0049D6A8. */
s32 script_op_voice_play(void) {
    s32 id = (u16)((g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos]);

    if (id != 0xFFFF && g_settings.bit1 == 1) {
        if (snd_queue_free() <= 0) {
            return 0x80;
        }
        snd_queue_command((u16)(((id << 1) & 0xFF00) + (id & 0x7F)) + 0x0C000000);
        D_0049D6A8.unk00 = 0;
        D_0049D6A8.unk04 = 0;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Like script_op_voice_play, but skipped while text skip is on or pad button 0x800 is held, and
 * it sets D_0049D6A8's first voice word to 1 (script_op_voice_play sets 0). The word is read by
 * snd_cmd_voice_play's last step, which sends RPC 0x041A0000 when it is set; what that RPC does
 * on the IOP is not known. */
s32 script_op_voice_play_skippable(void) {
    u16 id = (g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos];
    s32 cmd;

    if (g_script_options.skipText) {
        g_script_data.pos += 2;
        return 1;
    }
    if (g_pad_held & 0x800) {
        g_script_data.pos += 2;
        return 1;
    }
    cmd = id;
    if (cmd != 0xFFFF && g_settings.bit1 == 1) {
        if (snd_queue_free() <= 0) {
            return 0x80;
        }
        snd_queue_command((u16)(((cmd << 1) & 0xFF00) + (cmd & 0x7F)) + 0x0C000000);
        D_0049D6A8.unk00 = 1;
        D_0049D6A8.unk04 = 0;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Sets the two voice words of D_0049D6A8 to 1 and 0, then waits (0x80) while the sound queue holds
 * commands or a voice plays (snd_voice_is_playing). */
s32 script_op_voice_wait(void) {
    D_0049D6A8.unk00 = 1;
    D_0049D6A8.unk04 = 0;
    if (g_snd_queue_count != 0) {
        return 0x80;
    }
    return snd_voice_is_playing() != 0 ? 0x80 : 1;
}

/* Cancels the voices: step 0 sets the two voice words of D_0049D6A8 to 0 and 1, turns every queued
 * voice command (kind 0x0C) after the one at the read position into 0x0F, stops the playing voice
 * (snd_voice_stop when snd_voice_is_playing) and waits a frame (0x80); step 1 waits until no voice
 * command is left in the queue. */
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_voice_cancel);

/* Queues sound command kind 0x0F (snd_cmd_wait) with op[0..1] as its count, a delay that holds
 * the commands queued after it. */
s32 script_op_sound_queue_delay(void) {
    snd_queue_command((u16)(g_script_data.code[g_script_data.pos] + (g_script_data.code[g_script_data.pos + 1] << 8)) + 0x0F000000);
    g_script_data.pos += 2;
    return 1;
}

/* Waits (0x80) until the sound command queue is empty. */
s32 script_op_sound_queue_wait(void) {
    return g_snd_queue_count != 0 ? 0x80 : 1;
}

/* Queues sound command kind 0x07 (snd_cmd_wait_ramp), which holds the commands after it while the
 * loaded song's volume ramp runs. */
s32 script_op_sound_queue_ramp_wait(void) {
    snd_queue_command(0x07000000);
    return 1;
}

s32 script_op_416070_17(void) {
    u16 id = (g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos];
    u32 sound = (id << 8) | g_script_data.code[g_script_data.pos + 2];
    u16 e = (g_script_data.code[g_script_data.pos + 7] << 8) | g_script_data.code[g_script_data.pos + 6];
    u8 d = g_script_data.code[g_script_data.pos + 5];

    func_002FF750(sound, 0x3C, g_script_data.code[g_script_data.pos + 3], g_script_data.code[g_script_data.pos + 4], d, e);
    g_script_data.pos += 8;
    return 1;
}

#ifdef NON_MATCHING
/* Plays sound op[2..3] of bank op[4] at the position op[5..10] (signed), volume op[11]. */
s32 script_op_sound_play_at(void) {
    f32 pos[4];
    u32 sound = g_script_data.code[2] | (g_script_data.code[3] << 8);
    s32 x = (s16)(g_script_data.code[5] | (g_script_data.code[6] << 8));
    s32 y = (s16)(g_script_data.code[7] | (g_script_data.code[8] << 8));
    s32 z = (s16)(g_script_data.code[9] | (g_script_data.code[10] << 8));
    u32 volume = g_script_data.code[11];

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
    g_script_data.pos = 12;
    snd_positional_add((sound << 8) | g_script_data.code[4], pos, 0, volume / 128.0f);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_sound_play_at);
#endif

/* Adds a sound emitter (snd_emitter_add): sound op[2..3] of bank op[4] at the position op[5..10]
 * (signed), with the bytes op[11] and op[12] and the two ranges op[13..14] and op[15..16]. */
#ifdef NON_MATCHING
s32 script_op_sound_emitter_add(void) {
    f32 pos[4];
    u32 sound = g_script_data.code[2] | (g_script_data.code[3] << 8);
    s32 x = (s16)(g_script_data.code[5] | (g_script_data.code[6] << 8));
    s32 y = (s16)(g_script_data.code[7] | (g_script_data.code[8] << 8));
    s32 z = (s16)(g_script_data.code[9] | (g_script_data.code[10] << 8));
    u32 near = g_script_data.code[13] | (g_script_data.code[14] << 8);
    u32 far = g_script_data.code[15] | (g_script_data.code[16] << 8);

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    g_script_data.pos = 17;
    pos[3] = 1.0f;
    snd_emitter_add((sound << 8) | g_script_data.code[4], pos, g_script_data.code[11], g_script_data.code[12], (s32)near,
                  (s32)far);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_sound_emitter_add);
#endif

/* Removes the sound emitters of sound op[2..3] of bank op[4] (snd_emitter_remove). */
s32 script_op_sound_emitter_remove(void) {
    u32 sound = g_script_data.code[3] << 8;
    sound = g_script_data.code[2] | sound;
    sound = (sound << 8) | g_script_data.code[4];

    g_script_data.pos = 5;
    snd_emitter_remove(sound);
    return 1;
}

#ifdef NON_MATCHING
/* Plays the sound on channel op[1] (bank op[0]) at volume op[2]. */
s32 script_op_channel_play(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 bank = op[0];
    u8 volume = op[2];
    u8 b = op[3];
    u8 a = op[4];
    u16 slot = g_sound_channels[op[1]];

    if (slot < 0x8000) {
        snd_sound_play((slot << 8) | bank, volume);
    } else {
        snd_channel_play_scaled(((slot & 0x7FFF) << 8) | bank, b, a, (u32)volume / 127.0f);
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_channel_play);
#endif

/* Stops the sound on channel op[1] (bank op[0]; op[2]: the fade time, 0 none). */
s32 script_op_channel_stop(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 bank = op[0];
    u8 fade = op[2];
    s32 slot = g_sound_channels[op[1]];

    if (slot < 0x8000) {
        snd_sound_stop((slot << 8) | bank);
    } else {
        s32 time = fade == 0 ? 0xFFFF : fade;
        snd_channel_stop(((slot & 0x7FFF) << 8) | bank, time);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Waits until the song g_snd_driver_song_status is one of a 0xFF-terminated list. */
s32 script_op_driver_song_status_wait(void) {
    s32 i;
    s32 wait;
    u8 *op;

    op = &g_script_data.code[g_script_data.pos];
    wait = 1;

    for (i = 0;; i++) {
        if (op[i] == 0xFF) {
            break;
        }
        if (g_snd_driver_song_status == op[i]) {
            wait = 0;
        }
    }
    if (wait) {
        return 0x80;
    }
    g_script_data.pos += i + 1;
    return 1;
}

/* Waits until the song g_snd_voice_song points to is one of a 0xFF-terminated list. */
s32 script_op_voice_song_status_wait(void) {
    s32 i;
    s32 wait;
    u8 *op;

    op = &g_script_data.code[g_script_data.pos];
    wait = 1;

    for (i = 0;; i++) {
        if (op[i] == 0xFF) {
            break;
        }
        if (g_snd_voice_song->status == op[i]) {
            wait = 0;
        }
    }
    if (wait) {
        return 0x80;
    }
    g_script_data.pos += i + 1;
    return 1;
}

/* Stops sound channel op[0] & 0x7F at once (snd_channel_stop with time 0xFFFF, the id taken
 * without its stream bit) and frees its buffers (snd_channel_free); returns 0x81. */
s32 script_op_channel_free(void) {
    s8 code = g_script_data.code[g_script_data.pos];
    s32 channel = code & 0x7F;

    snd_channel_stop(((g_sound_channels[channel] << 8) | 0xFF) & 0x7FFFFF, 0xFFFF);
    snd_channel_free(channel);
    g_script_data.pos += 1;
    return 0x81;
}

/* Makes voice song op[0] & 0x7F the current one: queues sound command kind 0x18
 * (snd_cmd_select_voice_set), then kind 0x15 with the stereo bit of g_settings, which sets the
 * selected song's volumes; with bit 7 of op[0] it waits (0x80) until the queue is empty. */
#ifdef NON_MATCHING
s32 script_op_voice_song_select(void) {
    u8 code = g_script_data.code[g_script_data.pos];
    s32 channel = code & 0x7F;
    s32 wait = code & 0x80;

    switch (g_script_data.step) {
    case 0:
        snd_queue_command((u8)channel + 0x18000000);
        snd_queue_command((g_settings.bit0 << 8) + 0x15000000);
        g_script_data.step++;
    case 1:
        if ((wait ? 1 : 0) && g_snd_queue_count != 0) {
            return 0x80;
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_voice_song_select);
#endif

/* Queues a song volume ramp on the song kind op[3] names instead of the loaded song's group:
 * kind 0x12 (snd_cmd_driver_song_ramp) for 0, kind 0x16 (snd_cmd_voice_song_ramp) otherwise,
 * with op[0..1] the length in frames (15 to 0xEF1) and op[2] the target level and keep bit. */
s32 script_op_song_volume_ramp_kind(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u16 tempo = (op[1] << 8) | op[0];
    u8 b = op[2];
    u8 mode = op[3];

    if (tempo > 0xEF1) {
        tempo = 0xEF1;
    }
    if (tempo < 0xF) {
        tempo = 0xF;
    }
    if (mode == 0) {
        snd_queue_command((tempo << 8) + 0x12000000 + b);
    } else {
        snd_queue_command((tempo << 8) + 0x16000000 + b);
    }
    g_script_data.pos += 4;
    return 1;
}

s32 script_op_nop_416070_28(void) {
    return 1;
}

s32 script_op_nop_416070_29(void) {
    return 1;
}

/* Queues sound command kind 0x15 (snd_cmd_voice_song) with the stereo bit of g_settings in byte 1:
 * sub-command 0 (mono) or 1 (stereo) on the current voice song. Takes no operand; returns 1. */
s32 script_op_voice_song_set_stereo(void) {
    snd_queue_command((g_settings.bit0 << 8) + 0x15000000);
    return 1;
}

#ifdef NON_MATCHING
/* As script_op_song_start without the check that the song already plays, with a shorter fade. */
s32 script_op_song_restart(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 song = op[1];
    u8 volume = op[2];
    u8 group = op[0];

    if (g_script_options.skipText) {
        g_script_data.pos += 4;
        return 1;
    }
    if ((group | 0x80) == 0xFF && song == 0xFF) {
        group = D_0049D6A8.songGroup;
        song = D_0049D6A8.song;
    }
    g_battle_state.vars.unk160 = (group << 8) | song;
    if (group < 0x80) {
        flag_set(group + 0x980);
    } else {
        flag_set((group & 0x7F) + 0x980);
    }
    if (snd_queue_free() < 5) {
        return 0x80;
    }
    snd_queue_command(0x06001E00);
    snd_queue_command(0x07000000);
    if (group < 0x80) {
        snd_queue_command((group << 8) + 0x02000000 + song);
        snd_queue_command((group << 8) + 0x03000000 + song);
    } else {
        snd_queue_command((group << 8) + song);
        snd_queue_command(song + 0x01000000);
    }
    snd_queue_command(volume + 0x04000000);
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", script_op_song_restart);
#endif

/* Calls the handler for the current sub-opcode from jtbl_004160F0 (entry 0 is script_op_attack_song_start,
 * a battle song start). */
s32 func_002F8440(void) {
    return jtbl_004160F0[g_script_data.args[0]]();
}

/* Starts the battle song for the moment: group 0x30/0x31 with game flag 0x481, else 0x2E/0x2F
 * before turn 5 and 0x32/0x33 after, the odd one when the attacker's owner is not 0. The song
 * number is never set (the original's bug, docs/game-engine.md section 7): it is whatever the
 * register held. op[0] picks the start without (0) or with a volume command. */
s32 script_op_attack_song_start(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 song;
    u8 group;

    if (flag_test(0x481)) {
        if (g_attack.attacker->info->owner == 0) {
            group = 0x30;
        } else {
            group = 0x31;
        }
    } else if (g_battle_state.vars.stage < 5) {
        if (g_attack.attacker->info->owner == 0) {
            group = 0x2E;
        } else {
            group = 0x2F;
        }
    } else if (g_attack.attacker->info->owner == 0) {
        group = 0x32;
    } else {
        group = 0x33;
    }
    if (snd_song_is_playing(group, song) == 0) {
        if (snd_queue_free() < 5) {
            return 0x80;
        }
        if (group < 0x80) {
            if (op[0] == 0) {
                snd_queue_command((group << 8) + 0x02000000 + song);
            } else {
                snd_queue_command((group << 8) + 0x03000000 + song);
                snd_queue_command(0x0400003F);
            }
        } else if (op[0] == 0) {
            snd_queue_command((group << 8) + song);
        } else {
            snd_queue_command(song + 0x01000000);
            snd_queue_command(0x0400003F);
        }
    }
    g_script_data.pos += 1;
    return 1;
}

/* Calls the handler for the current sub-opcode from jtbl_00416100: the battle screen's object
 * opcodes of game_2F8650. */
s32 script_op_battle_obj(void) {
    return jtbl_00416100[g_script_data.args[0]]();
}
