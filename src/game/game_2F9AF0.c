#include "common.h"
#include "game/scene.h"
#include "game/script.h"
#include "game/battle.h"
#include "string.h"
#include "game/options.h"
#include "game/pad.h"
#include "alchemy/igVisualContext.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"
#include "game/clock.h"

/* Event-script opcode handlers for the battle screen, in sub-opcode groups each with its
 * dispatcher (g_script_subop): the message panels (load and free message pages, show text and
 * numbers, waits), the side displays, the script timer g_script_timer, the manager slots' text
 * buffers, the option bits g_script_options and the scene (light fades and colour, rebuilding
 * the scene objects). See docs/game-engine.md, "Event scripts". Compiled as C++, so the
 * func_XXXXXXXX names are declared extern "C" below. */


extern "C" {
/* Views of game/message.h functions: game_30A050 defines msg_group_load with
 * (MsgTable *, s32, void *, u32, MsgGroupInfo) and msg_get with an s32 `n`. This unit was compiled
 * against a u16 `n`: with s32 the guarded script_op_msg_show scores lower. */
bool msg_group_load(MsgTable *msgs, u8 page, void *data, s32 size, MsgGroupInfo key);
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);
/* View: game_30A050 defines it with an s32 value. */
void msg_buf_put_u16(MsgBuf *buf, u16 value);

/* Handlers of the multi-step opcodes, one per step (g_script_subop). */
extern s32 (*jtbl_00416200[])(void);
extern s32 (*jtbl_00416280[])(void);
extern s32 (*jtbl_004162C0[])(void);
extern s32 (*jtbl_004162D0[])(void);

extern s32 g_msg_load_handle;
/* A ring of 64 queued commands (g_snd_queue to g_snd_queue_current): count and read pointer. */
extern u8 g_snd_queue_count;
extern u32 *g_snd_queue_read;
extern u32 g_snd_queue[];
extern u32 g_snd_queue_current[];
/* The script's variables. */
extern s32 *g_script_vars;
extern f32 g_msg_page_wait;
extern u16 D_00486672;
extern u16 D_00486676;
extern u16 D_00486678;
extern u16 D_004867CA;
extern u16 D_004867CE;
extern u16 D_004867D0;
s32 script_op_nop_416100_63(void); s32 script_op_msg(void); s32 script_op_msg_load_group(void); s32 script_op_msg_show(void);
s32 script_op_msg_clear(void); s32 script_op_msg_put_number(void); s32 script_op_msg_wait(void); s32 script_op_msg_set_flags(void);
s32 script_op_msg_move(void); s32 script_op_msg_reset(void); s32 script_op_msg_free_group(void); s32 script_op_nop_416200_9(void);
s32 script_op_nop_416200_10(void); s32 script_op_nop_416200_11(void); s32 script_op_nop_416200_12(void); s32 script_op_nop_416200_13(void);
s32 script_op_msg_wait_page_end(void); s32 script_op_nop_416200_15(void); s32 script_op_side(void); s32 script_op_side_setup(void);
s32 script_op_side_set_color(void); s32 script_op_side_list_input(void); s32 script_op_side_jump_table(void); s32 script_op_side_clear(void);
s32 script_op_side_set_channels(void); s32 script_op_side_var_copy(void); s32 script_op_416240_7(void); s32 script_op_timer(void);
s32 script_op_choice(void); s32 script_op_timer_set(void); s32 script_op_timer_wait(void); s32 script_op_timer_jump_if_nonneg(void);
s32 script_op_timer_jump_if_below(void); s32 script_op_timer_set_random(void); s32 func_002FB5F0(void); s32 script_op_textbuf_clear(void);
s32 script_op_obj_reload_msg(void); s32 script_op_obj_reload_msg_alt(void); s32 script_op_obj_rebuild(void); s32 script_op_nop_416280_4(void);
s32 script_op_nop_416280_5(void); s32 script_op_nop_416280_6(void); s32 script_op_nop_416280_7(void); s32 script_op_textbuf_put_byte(void);
s32 script_op_textbuf_put_u16(void); s32 script_op_textbuf_put_u32(void); s32 script_op_nop_416280_11(void); s32 script_op_nop_416280_12(void);
s32 script_op_nop_416280_13(void); s32 script_op_nop_416280_14(void); s32 script_op_nop_416280_15(void); s32 script_op_options(void);
s32 script_op_4162C0_0(void); s32 script_op_4162C0_1(void); s32 script_op_4162C0_2(void); s32 script_op_scene(void);
s32 script_op_scene_light_fade(void); s32 script_op_scene_fade_wait(void); s32 script_op_scene_light_color(void); s32 script_op_nop_4162D0_3(void);
s32 script_op_nop_4162D0_4(void); s32 script_op_nop_4162D0_5(void); s32 script_op_4162D0_6(void); s32 script_op_scene_objects_reload(void);

s32 file_entry_size(s32 group, s32 file);
s32 file_load_start(s32 dest, s32 table, s32 index);
void *file_load_take(s32 handle);
s32 file_load_done(s32 handle);
s32 snd_voice_is_playing(void);
s32 snd_voice_stop(void);
void window_menu_setup(u8 side, u8 a, u8 b, u8 c, u16 d, u16 e, u16 f, u16 g, s32 h);
void battle_side_set_color(u8 side, u16 x, u16 y, ColorRGBA *color);
void battle_side_set_sound(u8 side, s32 channel, u16 value);
void battle_side_clear(u8 side);
s32 rand_n(s32 range);
void *operator_new(u32 size);
void battle_obj_load_msg(BattleObj *obj);
void scene_light_fade(u8 bit, u16 time);
s32 func_002A9B80(void);
s32 scene_objects_delete(void);
void scene_objects_create(void);
void script_op_nop_415F70_0(void);
void light_set_color(s32 index, ColorRGBA *color, s32 time, s32 packed);
void image2d_bank_create(void);
void image2d_bank_delete(void);
void anim2d_mgr_create(void);
void anim2d_mgr_destroy(void);

}

/* Side i's text buffer, created on first use (`new` written out). */
inline MsgBuf *UnkBattleMgr_text(s32 i) {
    MsgBuf *text = g_battle_mgr->texts[i];

    if (text != NULL) {
        return text;
    }
    text = (MsgBuf *)operator_new(0x1210);
    if (text != NULL) {
        text = msg_buf_init(text);
    }
    g_battle_mgr->texts[i] = text;
    return text;
}

s32 script_op_nop_416100_63(void) {
    return 1;
}

s32 script_op_msg(void) {
    return jtbl_00416200[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
/* Two-step opcode (step D_0048FD90): loads message file op[3..2] of group op[1] and gives it to
 * the message table as page op[0] & 0x7F. A file number with bit 15 set is relative to
 * g_script_file_id. Skipped when bit 5 of D_00493371 is set. */
s32 script_op_msg_load_group(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 page = op[0] & 0x7F;
    u8 flag = op[0] & 0x80;
    u8 group = op[1];
    u16 file = (op[3] << 8) | op[2];
    void *data;
    s32 size;
    MsgGroupInfo key;

    if (file & 0x8000) {
        file = (file & 0x7FFF) + g_battle_state.vars.unk144;
    }
    switch (g_script_data.step) {
    case 0:
        if (g_script_options.skipText) {
            g_script_data.pos += 4;
            return 1;
        }
        g_msg_load_handle = file_load_start(0, group, file);
        if ((u8)page >= 0x10 && (u8)page < 0x1A) {
            g_battle_state.vars.unk16E[(u8)page - 0x10] = file;
        }
        g_script_data.step++;
        break;
    case 1:
        if (file_load_done(g_msg_load_handle) == 0) {
            break;
        }
        size = file_entry_size(group, file);
        data = file_load_take(g_msg_load_handle);
        key.value = (flag << 24) | (group << 16) | file;
        msg_group_load(g_battle_mgr->msgs, page, data, size, key);
        if (data != NULL) {
            func_0014F610(data);
        }
        g_script_data.pos += 4;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_msg_load_group);
#endif

#ifdef NON_MATCHING
/* Shows message op[2..1] >> 6 of group op[1] & 0x3F in panel op[0] at (x, y). */
s32 script_op_msg_show(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 x = (s16)(op[3] | (op[4] << 8));
    s32 y = (s16)(op[5] | (op[6] << 8));
    s32 group = op[1] & 0x3F;
    u16 n = (u16)((op[2] << 8) | op[1]) >> 6;
    s32 speed = op[7];
    s32 flags = (u16)(op[8] | (op[9] << 8));
    s32 idx = op[0];
    MsgWindow *panel;

    if (g_script_options.skipText) {
        g_script_data.pos += 10;
        return 1;
    }
    panel = g_battle_mgr->msgs->windows[idx];
    panel->x = x;
    panel->y = y;
    if (!(panel->flags & 0x800000)) {
        panel->speed = speed;
    }
    panel->flags |= flags;
    msg_window_set_text(panel, msg_get(g_battle_mgr->msgs, group, n, NULL));
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_msg_show);
#endif

/* Clears message panel op[0]'s text buffer. Returns 1. */
s32 script_op_msg_clear(void) {
    msg_buf_clear(&g_battle_mgr->msgs->windows[g_script_data.code[g_script_data.pos]]->buf);
    g_script_data.pos += 1;
    return 1;
}

/* Adds to panel op[0]'s text: a byte (op[1] 0), a 16-bit value (1) or a 32-bit value (2). */
s32 script_op_msg_put_number(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    MsgWindow *panel = g_battle_mgr->msgs->windows[op[0]];

    switch (op[1]) {
    case 0:
        panel->buf.data[panel->buf.writePos++] = op[2];
        g_script_data.pos += 3;
        break;
    case 1:
        msg_buf_put_u16(&panel->buf, (op[3] << 8) | op[2]);
        g_script_data.pos += 4;
        break;
    case 2:
        msg_buf_put_u32(&panel->buf, (u32)((op[5] << 24) | (op[4] << 16) | (op[3] << 8) | op[2]));
        g_script_data.pos += 6;
        break;
    }
    return 1;
}

#ifdef NON_MATCHING
/* Two-step opcode (step D_0048FD90): waits for panel op[0] to finish its text. Step 0 also
 * turns the queued 0x0C commands after the first into 0x0F ones once the panel's text is out,
 * and sets bit 0 of the panel's byte 0x1A54 when flag 0x48C is set, snd_voice_is_playing returns 0 and
 * the panel's 0x1A3C is above 190. Step 1 waits until no 0x0C command is queued. Returns 0x81
 * when done. */
s32 script_op_msg_wait(void) {
    MsgWindow *panel = g_battle_mgr->msgs->windows[g_script_data.code[g_script_data.pos]];
    u32 *p;
    s32 i;
    u8 n;

    switch (g_script_data.step) {
    case 0:
        if (g_script_options.skipText) {
            g_script_data.pos++;
            return 1;
        }
        if (msg_is_end(panel->line.data)) {
            g_script_data.pos++;
            return 0x81;
        }
        if (msg_window_wait_page(panel, 0)) {
            D_0049D6A8.unk00 = 0;
            D_0049D6A8.unk04 = 1;
            if (g_snd_queue_count != 0) {
                p = g_snd_queue_read + 1;
                if (p == g_snd_queue_current) {
                    p = g_snd_queue;
                }
                for (i = 0; i < g_snd_queue_count - 1; i++) {
                    if ((*p & 0xFF000000) == 0x0C000000) {
                        *p = 0x0F000000;
                    }
                    p++;
                    if (p == g_snd_queue_current) {
                        p = g_snd_queue;
                    }
                }
            }
            snd_voice_stop();
            g_script_data.step++;
        }
        if (flag_test(0x48C) && !snd_voice_is_playing() && !(panel->timer <= 190.0f)) {
            panel->b54_0 = 1;
        }
        break;
    case 1:
        if (g_snd_queue_count == 0) {
            g_script_data.pos++;
            return 0x81;
        }
        p = g_snd_queue_read;
        n = g_snd_queue_count;
        for (i = 0; i < n; i++) {
            if ((*p & 0xFF000000) == 0x0C000000) {
                break;
            }
            p++;
            if (p == g_snd_queue_current) {
                p = g_snd_queue;
            }
        }
        if (i == n) {
            g_script_data.pos++;
            return 0x81;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_msg_wait);
#endif

/* Sets (op[1] != 0) or masks (op[1] == 0) panel op[0]'s flags with the 32-bit op[2..5]. */
s32 script_op_msg_set_flags(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    MsgWindow *panel = g_battle_mgr->msgs->windows[op[0]];
    u32 mask = op[2] | ((op[3] << 8) | ((op[5] << 24) | (op[4] << 16)));

    if (op[1] != 0) {
        mask |= panel->flags;
    } else {
        mask &= panel->flags;
    }
    panel->flags = mask;
    g_script_data.pos += 6;
    return 1;
}

/* Moves panel op[0] to (op[2..1], op[4..3]). */
s32 script_op_msg_move(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    MsgWindow *panel = g_battle_mgr->msgs->windows[op[0]];
    s16 x = (op[2] << 8) | op[1];
    s16 y = (op[4] << 8) | op[3];

    panel->x = x;
    panel->y = y;
    g_script_data.pos += 5;
    return 1;
}

/* Resets message panel op[0] (msg_window_reset). Returns 1. */
s32 script_op_msg_reset(void) {
    msg_window_reset(g_battle_mgr->msgs->windows[g_script_data.code[g_script_data.pos]]);
    g_script_data.pos += 1;
    return 1;
}

/* Frees message page op[0] of the battle message table, the one script_op_msg_load_group loads. Returns 1. */
s32 script_op_msg_free_group(void) {
    msg_group_free(g_battle_mgr->msgs, g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_nop_416200_9(void) {
    return 1;
}

s32 script_op_nop_416200_10(void) {
    return 1;
}

s32 script_op_nop_416200_11(void) {
    return 1;
}

s32 script_op_nop_416200_12(void) {
    return 1;
}

s32 script_op_nop_416200_13(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Multi-step opcode (step D_0048FD90): waits until panel op[0]'s current character is 0x1E or
 * 0x1F, then counts down op[2..1] (g_msg_page_wait, by g_frame_time per frame), then hides the panel's
 * cursor and sets bit 2 of object op[0]'s flags. Skipped when bit 2 of g_script_options is set. */
s32 script_op_msg_wait_page_end(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    MsgWindow *panel = g_battle_mgr->msgs->windows[op[0]];
    BattleObj *obj = g_battle_mgr->objs[op[0]];
    s32 c;

    switch (g_script_data.step) {
    case 0:
        if (g_script_options.skipWait) {
            g_script_data.pos += 3;
            return 1;
        }
        c = panel->line2.data[panel->line2.start];
        if (c == 0x1F || c == 0x1E) {
            g_msg_page_wait = (s16)((op[2] << 8) | op[1]);
            flag_clear(0x4B4);
            g_script_data.step++;
        }
        break;
    case 1:
        if (g_script_options.skipWait) {
            g_script_data.pos += 3;
            return 1;
        }
        if (g_msg_page_wait < 0.0f) {
            panel->bit7 = 0;
            obj->flags |= 4;
            g_script_data.step++;
        }
        g_msg_page_wait -= g_frame_time;
        break;
    case 2:
        g_script_data.step++;
        break;
    case 3:
        g_script_data.pos += 3;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_msg_wait_page_end);
#endif

/* Steps over one operand byte and does nothing else. Returns 1. */
s32 script_op_nop_416200_15(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Calls the handler for the current sub-opcode (g_script_subop); the table is a local copy of
 * D_00416240, which is in the data the image keeps as assembly. */
s32 script_op_side(void) {
    s32 (*handlers[8])(void) = {
        script_op_side_setup, script_op_side_set_color, script_op_side_list_input, script_op_side_jump_table,
        script_op_side_clear, script_op_side_set_channels, script_op_side_var_copy, script_op_416240_7,
    };

    return handlers[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
/* Sets up side op[0]'s display from op[1..11] and resets its five channels. */
s32 script_op_side_setup(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 side = op[0];

    window_menu_setup(side, op[1], op[2], op[3], (op[5] << 8) | op[4], (op[7] << 8) | op[6],
                  (op[9] << 8) | op[8], (op[11] << 8) | op[10], 1);
    D_00486672 = 0xF0;
    D_00486676 = 0x1E;
    D_00486678 = 4;
    D_004867CA = 0xF0;
    D_004867CE = 0x1E;
    D_004867D0 = 4;
    battle_side_set_sound(side, 0, 0xFFFF);
    battle_side_set_sound(side, 1, 0xFFFF);
    battle_side_set_sound(side, 2, 0);
    battle_side_set_sound(side, 3, 0xFFFF);
    battle_side_set_sound(side, 4, 0xFFFF);
    g_script_data.pos += 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_side_setup);
#endif

/* Calls battle_side_set_color for side op[0] with the 16-bit op[1..2], op[3..4] and the colour
 * op[5..8]. Returns 1. */
s32 script_op_side_set_color(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    ColorRGBA color;
    u8 side = op[0];
    u16 x = (op[2] << 8) | op[1];
    u16 y = (op[4] << 8) | op[3];

    color.r = op[5];
    color.g = op[6];
    color.b = op[7];
    color.a = op[8];
    battle_side_set_color(side, x, y, &color);
    g_script_data.pos += 9;
    return 1;
}

#ifdef NON_MATCHING
extern "C" Pads g_pads;
extern "C" Pad *g_pad;
extern "C" void pad_select(Pads *obj, s32 value);
extern "C" void battle_side_play_sound(s32 side, s32 i);
extern "C" void battle_side_move_cursor(u8 side);
extern "C" void battle_side_move_cursor_wrap(u8 side);
extern "C" void battle_side_move_cursor_paged(u8 side);
/* Multi-step opcode, the pad step of a side record's list (menus[op[0]]): marks object op[0]
 * (bit 2 of its flags) on the first step, selects the pads by the low five bits of the mask
 * op[2..1] and returns 0x80 each frame until a button it counts is pressed.
 * - The d-pad moves the cursor (mask 0x20: battle_side_move_cursor_wrap, else 0x800:
 *   battle_side_move_cursor_paged, else battle_side_move_cursor); a move returns 1 past the seven
 *   operand bytes with 0x20, or with 0x8000 set.
 * - 0x4000 jumps by op[4..3] with side sound 0 and 0x2000 by op[6..5] with sound 1 (when the jump
 *   goes anywhere), both returning 0x81. Under g_script_options.skipWait it sets the position to
 *   op[6..5] + 5 at once and returns 1: the game assigns there (sw) where the 0x2000 path adds.
 * - Mask bits 0x40 / 0x80 return 1 on pressed bit 8 / 1, and 0x100 / 0x200 / 0x400 on the held
 *   buttons 0xC00 / 0x300 / 0x9000. */
s32 script_op_side_list_input(void) {
    WindowMenu *rec;
    u8 *code;
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 side = op[0];
    BattleObj *obj;
    u16 value;
    u16 mask;
    s32 pressed;

    obj = g_battle_mgr->objs[side];
    rec = g_battle_mgr->menus[side];
    value = rec->cursor;
    code = g_script_data.code;
    mask = op[2] << 8 | op[1];

    if (g_script_data.step == 0) {
        obj->flags |= 4;
        g_script_data.step++;
    }
    pad_select(&g_pads, mask & 0x1F);
    if (g_script_options.skipWait) {
        g_script_data.pos = (s16)(op[6] << 8 | op[5]);
        g_script_data.pos += 5;
        return 1;
    }
    pressed = g_pad->pressed;
    if (pressed & 0xF0) {
        if (mask & 0x20) {
            battle_side_move_cursor_wrap(side);
            if (value != rec->cursor) {
                g_script_data.pos += 7;
                return 1;
            }
        } else {
            if (mask & 0x800) {
                battle_side_move_cursor_paged(side);
            } else {
                battle_side_move_cursor(side);
            }
            if ((mask & 0x8000) && value != rec->cursor) {
                g_script_data.pos += 7;
                return 1;
            }
        }
    } else if (pressed & 0x4000) {
        g_script_data.pos += (s16)(op[4] << 8 | op[3]);
        g_script_data.pos += 3;
        battle_side_play_sound(side, 0);
        return 0x81;
    } else if (pressed & 0x2000) {
        g_script_data.pos += (s16)(op[6] << 8 | op[5]);
        g_script_data.pos += 5;
        if (code != &g_script_data.code[g_script_data.pos]) {
            battle_side_play_sound(side, 1);
        }
        return 0x81;
    } else if ((mask & 0x40) && (pressed & 8)) {
        g_script_data.pos += 7;
        return 1;
    } else if ((mask & 0x80) && (pressed & 1)) {
        g_script_data.pos += 7;
        return 1;
    }
    if ((mask & 0x100) && (g_pad->held & 0xC00)) {
        g_script_data.pos += 7;
        return 1;
    }
    if ((mask & 0x200) && (g_pad->held & 0x300)) {
        g_script_data.pos += 7;
        return 1;
    }
    if ((mask & 0x400) && (g_pad->held & 0x9000)) {
        g_script_data.pos += 7;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_side_list_input);
#endif

/* Moves the script pointer (not the offset) to the entry of a table of 16-bit offsets picked by
 * the low byte of side op[0]'s u16 at 0x0C (the game loads it with lbu; game_341B00 reads the
 * whole halfword), then jumps to that offset. */
s32 script_op_side_jump_table(void) {
    g_script_data.code += (u8)g_battle_mgr->menus[g_script_data.code[g_script_data.pos]]->chosen * 2 + 3;
    g_script_data.pos = (s16)((g_script_data.code[1] << 8) | g_script_data.code[0]);
    return 1;
}

/* Clears side op[0]'s display (battle_side_clear). Returns 1. */
s32 script_op_side_clear(void) {
    battle_side_clear(g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 1;
}

/* Sets side op[0]'s channels whose bit is set in op[1], each from the next three bytes. */
s32 script_op_side_set_channels(void) {
    s32 i = 0;
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 side = op[0];
    s32 mask = op[1];

    g_script_data.pos += 2;
    do {
        if (mask & (1 << i)) {
            op = &g_script_data.code[g_script_data.pos];
            battle_side_set_sound(side, i, op[0] | (op[1] << 8) | (op[2] << 16));
            g_script_data.pos += 3;
        }
        i++;
    } while (i < 5);
    return 1;
}

#ifdef NON_MATCHING
/* Copies a 16-bit field of side op[1] & 0x7F (picked by op[2]) to the script variable op[0],
 * or back to the side when bit 7 of op[1] is set (then redraws the side for fields 2 and 3). */
s32 script_op_side_var_copy(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 *var = &g_script_vars[op[0]];
    s32 store = (op[1] & 0x80) ? 1 : 0;
    s32 side = op[1] & 0x7F;
    u8 which = op[2];
    WindowMenu *rec = g_battle_mgr->menus[side];
    s32 size = 0;
    void *field = NULL;

    switch (which) {
    case 0:
        size = 2;
        field = &rec->cursor;
        break;
    case 1:
        size = 2;
        field = &rec->chosen;
        break;
    case 2:
        size = 2;
        field = &rec->count;
        break;
    case 3:
        field = &rec->unk04;
        size = 2;
        break;
    }
    if (size != 0) {
        if (store) {
            if (field != NULL) {
                memcpy(field, var, size);
            }
        } else {
            *var = 0;
            if (field != NULL) {
                memcpy(var, field, size);
            }
        }
    } else {
        *var = 0;
    }
    if (store && (which == 3 || which == 2)) {
        window_menu_setup(side, rec->count, rec->unk00, rec->columns, rec->unk18, rec->unk1A, rec->unk08,
                      rec->unk09, 0);
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_side_var_copy);
#endif

/* Stores the three 16-bit operands in D_00486672, D_00486676 and D_00486678 (order op[4..5],
 * op[0..1], op[2..3]). Returns 1. */
s32 script_op_416240_7(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u16 a = (op[5] << 8) | op[4];
    u16 b = (op[1] << 8) | op[0];
    u16 c = (op[3] << 8) | op[2];

    D_00486672 = a;
    D_00486676 = b;
    D_00486678 = c;
    g_script_data.pos += 6;
    return 1;
}

/* Calls the handler for the current sub-opcode (g_script_subop); the table is a local copy of
 * D_00416260, which is in the data the image keeps as assembly. */
s32 script_op_timer(void) {
    s32 (*handlers[6])(void) = {
        script_op_choice, script_op_timer_set, script_op_timer_wait, script_op_timer_jump_if_nonneg, script_op_timer_jump_if_below, script_op_timer_set_random,
    };

    return handlers[g_script_data.args[0]]();
}

/* Choice opcode: after a signed 16-bit skip (op[2..3]) a list of entries, each a signed 16-bit
 * length (-1 ends the list), a pad mask, a flag byte and, by flag bits 1 and 2, a game flag and a
 * sound id. Step 0 clears the pad display at D_00486818. The first entry whose mask is pressed
 * (bit 0x40: or held; bit 0x20: inverted) and whose game flag is set wins: its sound plays and
 * the script goes on after the entry (skip 0) or pushes that place and jumps past the skip.
 * Returns 0x80 while nothing is chosen, else 1 (bit 0x80) or 0x81. Asm only (hard-functions row). */
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_choice);

/* Starts the script's timer g_script_timer at the signed 16-bit operand. */
s32 script_op_timer_set(void) {
    g_script_data.timer = (s16)((g_script_data.code[3] << 8) | g_script_data.code[2]);
    g_script_data.pos = 4;
    return 1;
}

/* Waits while the timer is below the operand. */
s32 script_op_timer_wait(void) {
    if (g_script_data.timer < (s16)((g_script_data.code[3] << 8) | g_script_data.code[2])) {
        return 0x80;
    }
    g_script_data.pos = 4;
    return 1;
}

/* Jumps through the offset after the opcode when g_script_timer is 0 or more, otherwise steps
 * over it (sets the offset to 4). */
s32 script_op_timer_jump_if_nonneg(void) {
    if (!(g_script_data.timer < 0.0f)) {
        return script_jump_table(0, 2);
    }
    g_script_data.pos = 4;
    return 1;
}

/* Jumps through the offset after the 16-bit operand while g_script_timer is below that operand,
 * otherwise steps over both. */
s32 script_op_timer_jump_if_below(void) {
    if (g_script_data.timer < (s16)((g_script_data.code[3] << 8) | g_script_data.code[2])) {
        return script_jump_table(0, 4);
    }
    g_script_data.pos += 4;
    return 1;
}

#ifdef NON_MATCHING
/* Sets the timer to a random value between the two signed 16-bit operands. */
s32 script_op_timer_set_random(void) {
    s16 lo = (g_script_data.code[3] << 8) | g_script_data.code[2];
    s16 hi = g_script_data.code[4] | (g_script_data.code[5] << 8);

    if (hi < lo) {
        lo ^= hi;
        hi ^= lo;
        lo ^= hi;
    }
    g_script_data.timer = lo + rand_n(hi - lo + 1);
    g_script_data.pos = 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_timer_set_random);
#endif

/* Calls the handler for the current sub-opcode (g_script_subop) from jtbl_00416280: text buffers
 * of the manager slots and object text reloads. */
s32 func_002FB5F0(void) {
    return jtbl_00416280[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
/* Clears side op[0]'s two text buffers, creating them when missing. */
s32 script_op_textbuf_clear(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i = op[0];
    MsgBuf *text;

    if (g_battle_mgr->texts[i] == NULL) {
        text = (MsgBuf *)operator_new(0x1210);
        if (text != NULL) {
            text = msg_buf_init(text);
        }
        g_battle_mgr->texts[i] = text;
    } else {
        msg_buf_clear(g_battle_mgr->texts[i]);
    }
    if (g_battle_mgr->texts2[i] == NULL) {
        text = (MsgBuf *)operator_new(0x1210);
        if (text != NULL) {
            text = msg_buf_init(text);
        }
        g_battle_mgr->texts2[i] = text;
    } else {
        msg_buf_clear(g_battle_mgr->texts2[i]);
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_textbuf_clear);
#endif

/* Reloads object op[0]'s message (group 0xF, its msgNum) into its text and marks it for a
 * refresh (battle_obj_load_msg sets flag 4). Returns 1. */
s32 script_op_obj_reload_msg(void) {
    battle_obj_load_msg(g_battle_mgr->objs[g_script_data.code[g_script_data.pos]]);
    g_script_data.pos += 1;
    return 1;
}

/* Same body as script_op_obj_reload_msg: reloads object op[0]'s message text. Returns 1. */
s32 script_op_obj_reload_msg_alt(void) {
    battle_obj_load_msg(g_battle_mgr->objs[g_script_data.code[g_script_data.pos]]);
    g_script_data.pos += 1;
    return 1;
}

/* Sets flag 2 of object op[0]: on its next battle_obj_update the object is placed again and
 * battle_obj_run_msg frees its old units and builds them anew. Returns 1. */
s32 script_op_obj_rebuild(void) {
    g_battle_mgr->objs[g_script_data.code[g_script_data.pos]]->flags |= 2;
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_nop_416280_4(void) {
    return 1;
}

s32 script_op_nop_416280_5(void) {
    return 1;
}

s32 script_op_nop_416280_6(void) {
    return 1;
}

s32 script_op_nop_416280_7(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Adds the byte op[1] to side op[0]'s text. */
s32 script_op_textbuf_put_byte(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    MsgBuf *text = UnkBattleMgr_text(op[0]);

    text->data[text->writePos++] = op[1];
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_textbuf_put_byte);
#endif

#ifdef NON_MATCHING
s32 script_op_textbuf_put_u16(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    MsgBuf *text = UnkBattleMgr_text(op[0]);

    msg_buf_put_u16(text, (op[2] << 8) | op[1]);
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_textbuf_put_u16);
#endif

#ifdef NON_MATCHING
s32 script_op_textbuf_put_u32(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    MsgBuf *text = UnkBattleMgr_text(op[0]);

    msg_buf_put_u32(text, (op[4] << 24) | (op[3] << 16) | (op[2] << 8) | op[1]);
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_textbuf_put_u32);
#endif

s32 script_op_nop_416280_11(void) {
    return 1;
}

s32 script_op_nop_416280_12(void) {
    return 1;
}

s32 script_op_nop_416280_13(void) {
    return 1;
}

s32 script_op_nop_416280_14(void) {
    return 1;
}

s32 script_op_nop_416280_15(void) {
    return 1;
}

s32 script_op_options(void) {
    return jtbl_004162C0[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
s32 script_op_4162C0_0(void) {
    g_script_options.unk1_3 = 1;
    g_script_options.unk1_4 = 0;
    g_script_options.skipText = 0;
    g_script_options.unk1_6 = 0;
    g_script_options.unk1_7 = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_4162C0_0);
#endif

/* Clears option byte 1 bits 3-5 of g_script_options (bit 5 is skipText). Returns 1. */
s32 script_op_4162C0_1(void) {
    g_script_options.unk1_3 = 0;
    g_script_options.unk1_4 = 0;
    g_script_options.skipText = 0;
    return 1;
}

/* When option byte 1 bit 6 is set, starts scene_light_fade(1, 60) and returns 0x80 until
 * func_002A9B80() reports it done; otherwise returns 1 at once. */
s32 script_op_4162C0_2(void) {
    if (!g_script_options.unk1_6) {
        return 1;
    }
    switch (g_script_data.step) {
    case 0:
        scene_light_fade(1, 0x3C);
        g_script_data.step++;
        break;
    case 1:
        if (func_002A9B80()) {
            return 1;
        }
        break;
    }
    return 0x80;
}

s32 script_op_scene(void) {
    return jtbl_004162D0[g_script_data.args[0]]();
}

/* Starts scene_light_fade(op[0], op[1..2]). Returns 1. */
s32 script_op_scene_light_fade(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    scene_light_fade(op[0], (op[2] << 8) | op[1]);
    g_script_data.pos += 3;
    return 1;
}

/* Waits for the scene fade: returns 0x80 until func_002A9B80() reports it done, then 1. */
s32 script_op_scene_fade_wait(void) {
    return func_002A9B80() != 0 ? 1 : 0x80;
}

/* Sets the scene's light 7 colour to op[1..4] over op[5..6] frames; op[0] picks the mode byte
 * 0x18474 (0x80, with an immediate colour when the time is non-zero, or 0x40). Returns 1. */
#ifdef NON_MATCHING
s32 script_op_scene_light_color(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 time = (u16)((op[6] << 8) | op[5]);
    ColorRGBA color;

    if (op[0] != 0) {
        g_scene->fadeFlags = 0x80;
        if (time != 0) {
            color.r = op[1];
            color.g = op[2];
            color.b = op[3];
            color.a = 0x80;
            light_set_color(7, &color, 0, 0);
        }
    } else {
        g_scene->fadeFlags = 0x40;
    }
    color.r = op[1];
    color.g = op[2];
    color.b = op[3];
    color.a = op[4];
    light_set_color(7, &color, time, 1);
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F9AF0", script_op_scene_light_color);
#endif

s32 script_op_nop_4162D0_3(void) {
    return 1;
}

/* Steps over nine operand bytes and does nothing else. Returns 1. */
s32 script_op_nop_4162D0_4(void) {
    g_script_data.pos += 9;
    return 1;
}

/* Steps over seven operand bytes and does nothing else. Returns 1. */
s32 script_op_nop_4162D0_5(void) {
    g_script_data.pos += 7;
    return 1;
}

/* op[0] == 0 calls anim2d_mgr_destroy and image2d_bank_delete, otherwise image2d_bank_create and
 * anim2d_mgr_create: a pair of on/off switches whose subject is not known yet. Returns 1. */
s32 script_op_4162D0_6(void) {
    if (g_script_data.code[g_script_data.pos] == 0) {
        anim2d_mgr_destroy();
        image2d_bank_delete();
    } else {
        image2d_bank_create();
        anim2d_mgr_create();
    }
    g_script_data.pos += 1;
    return 1;
}

/* Multi-step: deletes the scene objects (scene_objects_delete until it returns 0), counts steps
 * 1-4, then at step 5 runs script_op_nop_415F70_0, recreates them (scene_objects_create) and calls three
 * virtuals of g_scene->context 16 times. Returns 0x80 while working and 0x81 when done. */
s32 script_op_scene_objects_reload(void) {
    u16 step = g_script_data.step;
    s32 i;

    switch (step) {
    case 0:
        if (scene_objects_delete() == 0) {
            g_script_data.step++;
        }
        break;
    case 5:
        g_script_data.step = 5;
        script_op_nop_415F70_0();
        g_script_data.step = step;
        scene_objects_create();
        for (i = 0; i < 16; i++) {
            g_scene->context->vfunc2A8();
            g_scene->context->vfunc2B0();
            g_scene->context->vfunc2AC();
        }
        return 0x81;
    default:
        g_script_data.step = step + 1;
        break;
    }
    return 0x80;
}
