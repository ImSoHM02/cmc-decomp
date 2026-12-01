#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include "common.h"

/* A script register (g_script_data.regs): opcodes read it whole or by its low byte or halfword
 * (script_resolve_ref returns them for the object references 0xF0-0xF7). */
typedef union ScriptReg {
    s32 w;
    s16 h;
    u16 hu;
    u8 b;
} ScriptReg;

/* Three blocks of the interpreter state that move whole: a saved thread (ScriptThread) holds them
 * by value, and script_thread_run copies them in and out of g_script_data through the views
 * declared below it. */
typedef struct ScriptStackCopy {
    u8 *items[16];
} ScriptStackCopy;
typedef struct ScriptInstrCopy {
    u8 bytes[16];
} ScriptInstrCopy;
typedef struct ScriptRegsCopy {
    ScriptReg items[8];
} ScriptRegsCopy;

/* The event script interpreter's state (docs/game-engine.md, "Event scripts") as one object at
 * g_script_data: a load after a store into it is repeated, which separate labels don't give, and
 * script_thread_new lays a saved thread out the same way. Opcode handlers read their operands at
 * code[pos], advance pos past them and return 1. */
typedef struct ScriptState {
    /* 0x00 */ u8 *code; /* the script being run (bytecode) */
    /* 0x04 */ void *buf0;
    /* 0x08 */ void *buf1;
    /* 0x0C */ u8 *stack[16];
    /* 0x4C */ u16 depth;
    /* 0x4E */ u16 unk4E;
    /* 0x50 */ u16 step; /* the step of a multi-step handler, reset to 0 when script_run
                          * decodes an instruction (game_2F8650, game_2F9AF0, game_2CB350);
                          * they return 0x80 to be called again, 0x81 when done after waiting */
    /* 0x52 */ char pad52[2];
    /* 0x54 */ f32 timer2; /* the timed-wait opcodes' timer (script_op_vibrate_start_wait, script_op_wait,
                            * script_op_wait_or_button), counted down by the frame time g_frame_time */
    /* 0x58 */ f32 timer; /* set, tested and randomised by script_op_timer_set-script_op_timer_set_random */
    /* 0x5C */ s32 pos; /* offset of the next byte to read in code */
    /* 0x60 */ u8 op;
    /* 0x61 */ u8 args[0xF]; /* op and args hold the instruction's first bytes (g_script_op_sizes[op] of
                              * them, copied by script_run at decode, which leaves pos past
                              * them); handlers never store here. args[0] (g_script_subop) is the
                              * sub-opcode of the opcodes that call one handler from a table
                              * (script_op_marker, script_op_actor_create_menu, func_0038C100, script_op_board);
                              * some opcodes read the rest at fixed addresses (game_2DF9B0) and
                              * then move pos back by the bytes they did not use */
    /* 0x70 */ u8 unk70; /* cleared by script_start and script_run, saved and restored with each
                         * script thread (script_thread_run, script_threads_run); no reader
                         * found in the C or the assembly */
    /* 0x71 */ u8 restartRequested; /* set by script_op_restart_game; main leaves its frame loop when it is set,
                          * shuts down and reloads the game's executable. script_start and
                          * script_run clear it; script threads keep their own copy */
    /* 0x72 */ char pad72[2];
    /* 0x74 */ ScriptReg regs[8];
    /* 0x94 */ s32 value;
    /* 0x98 */ u8 owner;
} ScriptState;

/* Six angles in degrees, one per step of a turning opcode, copied to the stack whole
 * (g_target_turn_angles for script_op_target_turn, D_004158C0 for
 * script_op_marked_actors_rotate_z). */
typedef struct AngleTable {
    f32 values[6];
} AngleTable;

#ifdef __cplusplus
extern "C" {
#endif

extern ScriptState g_script_data;
/* Views of g_script_data's stack (0x0C), instruction bytes (0x60) and registers (0x74) as blocks,
 * at the splitter's labels. They are members of g_script_data, not separate globals: the matched
 * opcodes reach the same bytes as fields (stack[depth], op, args, regs[n]), and the splitter labels
 * other fields the same way (D_0048FD90 is step). script_thread_run needs the labels because a
 * member access of g_script_data keeps the block's address in a saved register where the game
 * re-materialises it. */
extern ScriptStackCopy D_0048FD4C;
extern ScriptInstrCopy D_0048FDA0;
extern ScriptRegsCopy D_0048FDB4;
/* The script variables: an s32 array (game_2F5850's opcodes set, combine, test and clamp them;
 * a variable can stand for an operand when the opcode's indirect bit is set). */
extern s32 *g_script_vars;
/* One object in the game (its stores keep source order, which separate globals do not). Words 0
 * and 4 are set together by the voice opcodes (script_op_voice_play, script_op_voice_play_skippable, script_op_voice_wait,
 * script_op_msg_wait) and read by snd_cmd_voice_play; the floats are written there and read by
 * layer2d_text_update. The two bytes are the battle's own song, which song 0xFF/0xFF plays. */
typedef struct UnkSceneAudio {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 songGroup;
    /* 0x13 */ u8 song;
} UnkSceneAudio;
extern UnkSceneAudio D_0049D6A8;

/* hand: game_2D9980's script helpers; the definitions' asm compares and uses the
 * arguments as words (no byte mask), so `mode` is s32 where two units had u8. */
/* Branches through the operand table at `base`: entry `n` (two bytes, little-endian) is the
 * offset from that entry. Returns 1. */
s32 script_jump_table(s32 n, s32 base);
/* The script variable blocks of g_script_var_blocks: 0 clears all four, 1 releases and clears them, 2
 * clears the current one, 3 releases and clears it, 4 releases it. */
void script_vars_reset(s32 mode);
/* Moves to the next (n = 1) or previous (n = -1) of the four variable blocks. */
void script_vars_switch(s32 n);
s32 script_jump_switch(s32 n);
void script_start(s32 which);

/* Called each frame by game_frame (game_2D9980). */
s32 script_run(void);
#ifdef __cplusplus
}
#endif

#endif
