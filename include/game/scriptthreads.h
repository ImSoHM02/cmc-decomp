#ifndef GAME_SCRIPTTHREADS_H
#define GAME_SCRIPTTHREADS_H

#include "common.h"

/* A saved interpreter state, its variables and flags. */
typedef struct ScriptThread {
    /* 0x000 */ u8 *code;
    /* 0x004 */ char pad004[0x48];
    /* 0x04C */ u16 depth;
    /* 0x04E */ u16 unk4E;
    /* 0x050 */ char pad050[4];
    /* 0x054 */ f32 timer2;
    /* 0x058 */ char pad058[4];
    /* 0x05C */ s32 pos;
    /* 0x060 */ u8 op;
    /* 0x061 */ char pad061[0xF];
    /* 0x070 */ u8 unk70;
    /* 0x071 */ u8 unk71;
    /* 0x072 */ char pad072[0x22];
    /* 0x094 */ s32 unk94;
    /* 0x098 */ u8 owner;
    /* 0x099 */ char pad099[3];
    /* 0x09C */ u8 *start;
    /* 0x0A0 */ s32 vars[44];
    /* 0x150 */ s32 *curVars;
    /* 0x154 */ char pad154[4];
    /* 0x158 */ u32 flags;
} ScriptThread;

/* The script threads (g_script_threads, 0x40C bytes): the current one at 0x3FC, the last created at
 * 0x404. Window numbers 0xFE and 0xFF stand for those two. */
typedef struct ScriptThreads {
    /* 0x000 */ ScriptThread *items[255];
    /* 0x3FC */ s32 cur;
    /* 0x400 */ char pad400[4];
    /* 0x404 */ s32 last;
} ScriptThreads;

extern "C" {
extern ScriptThreads *g_script_threads;

/* The owner byte of thread `i` (0xFE: the last created, 0xFF: the current one). The window
 * number is a byte (callers mask it with andi 0xFF, the definition again); callers use the
 * result as a word, so it is declared s32 (u8 makes them mask it again). */
s32 script_thread_get_owner(ScriptThreads *threads, u8 i);

/* hand: types8. game_2D9980: puts a new thread for `code` in slot `i` (releasing the old one,
 * copying the variables) and makes it the last created. */
void script_thread_new(ScriptThreads *threads, s32 i, u8 *code);
/* Sets flag 1 of thread `i` (0xFE: the last created, 0xFF: the current one). */
void script_thread_end(ScriptThreads *threads, s32 i);
}

#endif
