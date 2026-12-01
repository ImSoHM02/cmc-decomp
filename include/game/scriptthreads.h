#ifndef GAME_SCRIPTTHREADS_H
#define GAME_SCRIPTTHREADS_H

#include "common.h"
#include "game/script.h"

/* A script thread: a saved interpreter state laid out as g_script_data's first 0x9C bytes, then
 * the script it started with, a copy of the variable blocks and its flags. script_threads_run
 * loads it into g_script_data once a frame (script_thread_run) and saves it back, the stack,
 * instruction bytes and registers as blocks. */
typedef struct ScriptThread {
    /* 0x000 */ u8 *code;
    /* 0x004 */ void *buf0;
    /* 0x008 */ void *buf1;
    /* 0x00C */ ScriptStackCopy stack;
    /* 0x04C */ u16 depth;
    /* 0x04E */ u16 unk4E;
    /* 0x050 */ u16 step;
    /* 0x052 */ char pad052[2];
    /* 0x054 */ f32 timer2;
    /* 0x058 */ f32 timer;
    /* 0x05C */ s32 pos;
    /* 0x060 */ ScriptInstrCopy instr; /* bytes[0] is the opcode (0xFF when new) */
    /* 0x070 */ u8 unk70;
    /* 0x071 */ u8 restartRequested;
    /* 0x072 */ char pad072[2];
    /* 0x074 */ ScriptRegsCopy regs;
    /* 0x094 */ s32 value; /* set by another script (script_thread_set_value) and waited on until
                            * it reaches a number (script_thread_value_reached); what the thread
                            * itself does with it is not known yet */
    /* 0x098 */ u8 owner; /* an actor index (script_op_thread_set_owner stores actor_resolve_code's
                           * result), 0xFF for none */
    /* 0x099 */ char pad099[3];
    /* 0x09C */ u8 *start; /* the code the thread started with (script_thread_find_same) */
    /* 0x0A0 */ s32 vars[44]; /* its own copy of the four variable blocks of 11 words */
    /* 0x150 */ s32 *curVars; /* its current block within vars */
    /* 0x154 */ char pad154[4];
    /* 0x158 */ u32 flags; /* bit 0: ended (script_thread_end; freed after the pass), bit 1:
                           * skipped by script_threads_run */
} ScriptThread;

/* The script threads (g_script_threads, 0x40C bytes): 255 slots, the slot being run at 0x3FC and
 * the last created at 0x404. Thread numbers 0xFE and 0xFF stand for those two. */
typedef struct ScriptThreads {
    /* 0x000 */ ScriptThread *items[255];
    /* 0x3FC */ s32 cur;
    /* 0x400 */ s32 *savedVars; /* g_script_vars as it was before script_threads_run's pass */
    /* 0x404 */ s32 last;
    /* 0x408 */ u32 flags; /* bit 0 set while script_threads_run runs the threads */
} ScriptThreads;

extern "C" {
extern ScriptThreads *g_script_threads;

/* The owner byte of thread `i` (0xFE: the last created, 0xFF: the current one). The thread
 * number is a byte (callers mask it with andi 0xFF, the definition again); callers use the
 * result as a word, so it is declared s32 (u8 makes them mask it again). */
s32 script_thread_get_owner(ScriptThreads *threads, u8 i);

/* hand: game_2D9980: puts a new thread for `code` in slot `i` (releasing the old one,
 * copying the variables) and makes it the last created. */
void script_thread_new(ScriptThreads *threads, s32 i, u8 *code);
/* Ends thread `i` (0xFE: the last created, 0xFF: the current one) by setting bit 0 of its flags. */
void script_thread_end(ScriptThreads *threads, s32 i);
s32 script_thread_find_free(ScriptThreads *threads, s32 i, s32 end);
s32 script_thread_find_owner(ScriptThreads *threads, s32 owner);
s32 script_thread_find_same(ScriptThreads *threads, s32 i);
s32 script_vars_alloc(u8 slot, s32 size);
/* Called each frame by game_frame with g_script_threads (game_2D9980). */
void script_threads_run(ScriptThreads *threads);
}

#endif
