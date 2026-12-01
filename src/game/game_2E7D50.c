/* Script opcode handlers: the game-flag tests, sets and jumps, random jumps, the scene rebuild,
 * placing a card actor on the board, the debug board editors (board size, cell and tile values),
 * saving and restoring a script context, the round number and the memory card commands that
 * load and save battles (through game_3D3290's command queue). Several opcodes are dispatchers
 * that call one handler from a table by their sub-opcode g_script_data.args[0]. */
#include "common.h"
#include "game/clock.h"
#include "game/random.h"
#include "game/message.h"
#include "game/keymgr.h"
#include "game/layer2d.h"
#include "game/image2d.h"
#include "game/fileload.h"
#include "game/actor.h"
#include "game/script.h"
#include "game/cardman.h"
#include "game/battle.h"
#include "alchemy/igMatrixStack.h"
#include "string.h"
#include "game/stage.h"
#include "game/shop.h"
#include "game/options.h"
#include "game/placement.h"
extern "C" void actor_set_card(Actor *actor, s32 id, s32 mode);
extern "C" s32 actor_card_variant_id(Actor *actor, s32 id);
extern "C" s32 actor_element_variant_id(Actor *actor, u16 id);
extern "C" u16 D_00486652;
#include "game/card.h"
#include "game/board.h"
#include "game/scene.h"
#include "alchemy/igMemoryPool.h"
extern "C" void card_sum_write(void *dst, void *src, u32 size);
extern "C" igRef<igActor> board_grid_make_model(void *size);


/* A saved script context at g_script_saved (script_op_context_save): the battle state block, the script's
 * call stack, its current position as a pointer and the stack depth. */
/* The first 0x198 bytes of the battle state block (battle.h's BattleState). */
typedef struct UnkBattleHead {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ char pad004[0xB0];
    /* 0x0B4 */ u8 flags[0x90]; /* game flags 0x580-0x9FF (the live ones are kept on a restore) */
    /* 0x144 */ char pad144[0xB];
    /* 0x14F */ u8 round;
    /* 0x150 */ char pad150[0x33];
    /* 0x183 */ u8 playHours;
    /* 0x184 */ u8 playMinutes;
    /* 0x185 */ u8 playSeconds;
    /* 0x186 */ char pad186[0x12];
} UnkBattleHead;
typedef struct ScriptSave {
    /* 0x000 */ UnkBattleHead battle;
    /* 0x198 */ u8 *stack[16];
    /* 0x1D8 */ u8 *code;
    /* 0x1DC */ u16 depth;
} ScriptSave;
typedef struct UnkFlags122 {
    /* 0x000 */ char padF122[0x122];
    /* 0x122 */ u16 flags;
    /* 0x124 */ u16 unk124;
    /* 0x126 */ u16 unk126;
    /* 0x128 */ u16 unk128;
} UnkFlags122;
extern "C" UnkFlags122 *D_00486818;
extern "C" s32 (*jtbl_00415F10[])(void);
extern "C" s32 (*jtbl_00415F80[])(void);

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Handlers of script_op_actor_create_menu, one per state. */
extern s32 (*jtbl_00415F00[])(void);

s32 flag_test(u16 flag);
/* The flag setters take an int here (signed compares, no truncation at the call). */
void flag_set(s32 flag);
void flag_clear(s32 flag);
void flag_toggle(s32 flag);
void flag_inc_number(s32 first, u8 count);
void flag_dec_number(s32 first, u8 count);
s32 func_002E7D50(void);
s32 script_op_415ED0_0(void);
s32 script_op_nop_415ED0_1(void);
s32 script_op_nop_415ED0_2(void);
s32 script_op_actor_create_menu(void);
s32 script_op_nop_415F70_2(void);
s32 script_op_card_save_reset(void);
s32 script_op_play_time_reset(void);

}

/* Matches, but its handler table template (D_00415ED0) is in the data the image keeps as
 * assembly; it links from C once this unit's .rodata is split. */
/* Script opcode 0xF3 (debug range): calls handler g_script_data.args[0] of a copy of D_00415ED0;
 * 0 sets the position to 5, 1 skips a byte, 2 does nothing. Its purpose is not known. */
s32 func_002E7D50(void) {
    s32 (*handlers[3])(void) = { script_op_415ED0_0, script_op_nop_415ED0_1, script_op_nop_415ED0_2 };

    return handlers[g_script_data.args[0]]();
}

s32 script_op_415ED0_0(void) {
    g_script_data.pos = 5;
    return 1;
}

s32 script_op_nop_415ED0_1(void) {
    g_script_data.pos++;
    return 1;
}

s32 script_op_nop_415ED0_2(void) {
    return 1;
}

extern "C" {
extern u16 D_00486652;
extern u16 g_script_file_id;
/* u16 `n` here: the original's declarations of msg_get disagreed (game_30A050 defines it with s32; game/message.h). */
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);
BattleObj *battle_obj_create(BattleMgr *mgr, u8 side, u16 a, u16 b, u16 c);
void battle_obj_remove(BattleMgr *mgr, u8 side);
void battle_obj_show(BattleObj *obj, u8 a);
void battle_obj_move_to(BattleObj *obj, s16 x, s16 y, u16 c, s32 d);
bool scene_lights_anim_done(void);
s32 file_load_start(s32 dest, s32 table, s32 index);
}
/* Script opcode 0xF5, a debug sound test: pad 0x10/0x40 picks the kind (D_00504076: 0, 1 or 2),
 * 0x80/0x20 (and 0x8000/0x1000) the number in D_00504078/D_00504080/D_00504088 (limits
 * in D_00415EE0), 0x4000 plays it through game_2FC0B0, 0x2000 stops it and pad 8 leaves by the operand offset (0x81). */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_sound_test);

/* Script opcode (step g_script_data.step, state in regs[0..2]): picks a message file and a script
 * from a window (pad 0x10/0x40 the file in 0..op[1], 0x1000/0x8000 the script in 0..op[2]).
 * 0x4000 loads file regs[1] of group 4 into the script's buffer and, with op[0] set, jumps to
 * script regs[2] & 0x7F of it, else stores the choice in variable 8; 0x2000 jumps by op[4..3]
 * (a jump to 0 keeps the window). The window closes at step 9. */
extern "C" s32 script_op_script_select(void) {
    s32 handle = g_script_data.regs[0].w;
    s32 file = g_script_data.regs[1].w;
    s32 script = g_script_data.regs[2].w;
    s32 old1 = -1;
    s32 old2 = -1;
    u8 *op = g_script_data.code + 1;
    u8 jump = op[0];
    u8 files = op[1];
    u8 scripts = op[2];
    s32 size;

    g_script_data.pos = 6;
    switch (g_script_data.step) {
    case 0: {
        BattleObj *obj = battle_obj_create(g_battle_mgr, 0, 0xCC, 0x2C, 0x3FA);

        battle_obj_set_text(obj, msg_get(g_battle_mgr->msgs, 0xF, 0x3FA, &size), size);
        obj->flags |= 2;
        battle_obj_move_to(obj, 0x1A4, 0x10, 0, 0);
        battle_obj_show(obj, 1);
        file = 0;
        script = 0;
        D_00486818->flags |= 0x50;
        D_00486818->unk126 = 10;
        D_00486818->unk128 = 4;
    }
    case 1:
        if (g_script_data.step != 0) {
            old1 = file;
            old2 = script;
        } else {
            g_script_data.step++;
        }
        if (D_00486652 & 0x10) {
            file++;
        }
        if (D_00486652 & 0x40) {
            file--;
        }
        if (file < 0) {
            file = files;
        }
        if (file > files) {
            file = 0;
        }
        if (D_00486652 & 0x1000) {
            script++;
        }
        if (D_00486652 & 0x8000) {
            script--;
        }
        if (script < 0) {
            script = scripts;
        }
        if (script > scripts) {
            script = 0;
        }
        if (D_00486652 & 0x4000) {
            g_script_file_id = file;
            g_battle_state.vars.unk14A = file - 1;
            scene_light_fade(0, 10);
            g_script_data.step++;
            break;
        }
        if (D_00486652 & 0x2000) {
            g_script_data.pos = (s16)((op[4] << 8) | op[3]);
            g_script_data.pos += 4;
            if (g_script_data.pos != 0) {
                g_script_data.step = 9;
                break;
            }
        }
        if (old1 != file || old2 != script) {
            BattleObj *obj = g_battle_mgr->objs[0];
            MsgBuf *text = UnkTextBuf_create();
            MsgWindow *win;

            msg_buf_put_pos(text, 8, 8);
            msg_buf_put_text(text, msg_get(g_battle_mgr->msgs, 4, script + 0xF0, &size));
            msg_buf_put_pos(text, 0xA0, 8);
            msg_buf_put_signed_number(text, 0x502, file);
            msg_buf_put_end(text);
            win = battle_mgr_get_panel(g_battle_mgr, obj);
            win->x = 0;
            win->y = 0;
            win = battle_mgr_get_panel(g_battle_mgr, obj);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            msg_window_set_text(battle_mgr_get_panel(g_battle_mgr, obj), text->data);
            msg_buf_delete(text, 1);
        }
        break;
    case 2:
        if (scene_lights_anim_done()) {
            handle = file_load_start((s32)g_script_data.buf0, 4, (u16)file);
            if (handle != -1) {
                g_script_data.step++;
            }
        }
        break;
    case 3:
        if (file_load_done(handle)) {
            if (jump) {
                if (g_script_data.depth == 16) {
                    script_start(2);
                }
                g_script_data.code = (u8 *)g_script_data.buf0 + (script & 0x7F) * 4;
                g_script_data.code += (g_script_data.code[3] << 24) | (g_script_data.code[2] << 16) |
                                   (g_script_data.code[1] << 8) | g_script_data.code[0];
                g_script_data.pos = 0;
            } else {
                g_script_vars[8] = script;
            }
            g_script_data.step = 9;
        }
        break;
    }
    if (g_script_data.step == 9) {
        battle_obj_remove(g_battle_mgr, 0);
        return 1;
    }
    g_script_data.regs[0].w = handle;
    g_script_data.regs[1].w = file;
    g_script_data.regs[2].w = script;
    return 0x80;
}

/* Script opcode 0xF8, a debug card placing menu: calls handler g_script_data.args[0] of
 * jtbl_00415F00 (0 resets the registers, 1 is the pad input, 2 script_op_actor_create places
 * the card) and returns its result. */
s32 script_op_actor_create_menu(void) {
    return jtbl_00415F00[g_script_data.args[0]]();
}

/* Card placing menu, sub-op 0: keeps the slot (regs[4]) below 32 and the card id (regs[5])
 * below 0x115, sets the level (regs[6]) to 1 and the row (regs[7]) to 0, sets bits 0xA0 of
 * D_00486818->flags; returns 1. */
extern "C" s32 script_op_actor_create_menu_reset(void) {
    if ((u32)g_script_data.regs[4].w >= 0x20) {
        g_script_data.regs[4].w = 0;
    }
    if ((u32)g_script_data.regs[5].w >= 0x115) {
        g_script_data.regs[5].w = 0;
    }
    g_script_data.regs[6].w = 1;
    g_script_data.regs[7].w = 0;
    D_00486818->flags |= 0xA0;
    return 1;
}

/* Card placing menu, sub-op 1: pad 0x10/0x40 picks the row (regs[7]), 0x80/0x20 change the
 * battle slot (regs[4], skipping slots whose actor is live), the card id (regs[5], 0..0x114) or
 * the level (regs[6], 0..9); 0x4000 jumps by op[2..3] (place), 0x2000 or no free slot by op[0..1]. */
extern "C" s32 script_op_actor_create_menu_input(void) {
    s32 tries = 0;
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 slot = g_script_data.regs[4].w;
    s32 card = g_script_data.regs[5].w;
    s32 level = g_script_data.regs[6].w;
    s32 row = g_script_data.regs[7].w;

    do {
        if ((u32)g_script_data.regs[4].w >= 0x20) {
            g_script_data.regs[4].w = 0;
        }
        if (!(g_board_actors[g_script_data.regs[4].w].flags & 1)) {
            break;
        }
        g_script_data.regs[4].w++;
        tries++;
    } while (tries < 0x20);
    if (tries == 0x20) {
        g_script_data.pos = (s16)((op[1] << 8) | op[0]);
        g_script_data.pos += 2;
        return 0x81;
    }
    if (D_00486652 & 0x4000) {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 4;
        return 0x81;
    }
    if (D_00486652 & 0x2000) {
        g_script_data.pos = (s16)((op[1] << 8) | op[0]);
        g_script_data.pos += 2;
        return 0x81;
    }
    if (D_00486652 & 0x10) {
        if (g_script_data.regs[7].w != 0) {
            g_script_data.regs[7].w--;
        } else {
            g_script_data.regs[7].w = 2;
        }
    } else if (D_00486652 & 0x40) {
        if ((u32)g_script_data.regs[7].w < 2) {
            g_script_data.regs[7].w++;
        } else {
            g_script_data.regs[7].w = 0;
        }
    } else {
        switch (g_script_data.regs[7].w) {
        case 0:
            if (D_00486652 & 0x80) {
                if (g_script_data.regs[4].w != 0) {
                    g_script_data.regs[4].w--;
                } else {
                    g_script_data.regs[4].w = 0x1F;
                }
                /* Steps down past live actors with no lower bound: from slot 0 it reads
                 * g_board_actors[-1]. */
                tries = 0;
                do {
                    if (!(g_board_actors[g_script_data.regs[4].w].flags & 1)) {
                        break;
                    }
                    g_script_data.regs[4].w--;
                    tries++;
                } while (tries < 0x20);
            } else if (D_00486652 & 0x20) {
                if ((u32)g_script_data.regs[4].w < 0x1F) {
                    g_script_data.regs[4].w++;
                } else {
                    g_script_data.regs[4].w = 0;
                }
                tries = 0;
                do {
                    if ((u32)g_script_data.regs[4].w >= 0x20) {
                        g_script_data.regs[4].w = 0;
                    }
                    if (!(g_board_actors[g_script_data.regs[4].w].flags & 1)) {
                        break;
                    }
                    g_script_data.regs[4].w++;
                    tries++;
                } while (tries < 0x20);
            }
            break;
        case 1:
            if (D_00486652 & 0x80) {
                if (g_script_data.regs[5].w != 0) {
                    g_script_data.regs[5].w--;
                } else {
                    g_script_data.regs[5].w = 0x114;
                }
            } else if (D_00486652 & 0x20) {
                if ((u32)g_script_data.regs[5].w < 0x114) {
                    g_script_data.regs[5].w++;
                } else {
                    g_script_data.regs[5].w = 0;
                }
            }
            break;
        case 2:
            if (D_00486652 & 0x80) {
                if (g_script_data.regs[6].w != 0) {
                    g_script_data.regs[6].w--;
                } else {
                    g_script_data.regs[6].w = 9;
                }
            } else if (D_00486652 & 0x20) {
                if ((u32)g_script_data.regs[6].w < 9) {
                    g_script_data.regs[6].w++;
                } else {
                    g_script_data.regs[6].w = 1;
                }
            }
            break;
        }
    }
    if (slot != g_script_data.regs[4].w || card != g_script_data.regs[5].w ||
        level != g_script_data.regs[6].w || row != g_script_data.regs[7].w) {
        g_script_data.pos = (s16)((op[5] << 8) | op[4]);
        g_script_data.pos += 6;
        return 0x81;
    }
    return 0x80;
}

/* Puts a new card (id regs[5], level regs[6]) in battle slot regs[4] and makes it the current
 * actor: slots 0 and 16 take the fixed id 0x115. regs[1]: the load result; regs[2]: the side. */
extern "C" s32 script_op_actor_create(void) {
    Actor *actor;
    s32 slot = g_script_data.regs[4].b;
    BattleCard *card = &g_battle_state.cards[slot];

    card->flags = 1;
    card->unk2 = 0;
    card->unk4 = 0;
    card->word.id = g_script_data.regs[5].w;
    card->word.flag4 = 0;
    card->word.unk6_5 = 1;
    card->word.level = g_script_data.regs[6].w;
    card->exp = 0;
    D_004934D0.index = 0;
    g_menu_list.entries[D_004934D0.index] = slot;
    g_script_data.regs[0].w = 1;
    actor = &g_board_actors[slot];
    if (slot == 0 || slot == 16) {
        card->word.id = 0x115;
        g_script_data.regs[1].w = actor_card_variant_id(actor, 0x115);
    } else {
        actor_set_card(actor, g_battle_state.cards[slot].word.id, 1);
        g_script_data.regs[1].w = actor_element_variant_id(actor, actor->info->id);
    }
    g_script_data.regs[2].w = slot / 16;
    g_script_data.regs[3].w = slot;
    g_actor_selection.current = slot;
    return 1;
}

extern "C" s32 script_op_nop_4158F0_249(void) {
    return 1;
}

extern "C" s32 script_op_nop_4158F0_250(void) {
    return 1;
}

/* Script opcode 0xFC (debug range): calls handler g_script_data.args[0] of jtbl_00415F10 (the
 * board editors and the stat-change displays, script_op_415F10_*) and returns its result. */
extern "C" s32 func_002E91D0(void) {
    return jtbl_00415F10[g_script_data.args[0]]();
}

/* Debug editor: pad 0x10/0x40 change a number in 0..99 (by 10 with pad 0x800 held), shown in
 * window 0; 0x4000 stores it in g_board->unk44 (the board number, see script_op_board_load_number)
 * when op[0] is set, clearing the fog first, else in D_0049B938, and jumps by one of three
 * offsets; 0x2000 jumps by the fourth. What D_0049B938 numbers is not known. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_pick_number);

extern "C" s32 script_op_stall_415F10_1(void) {
    return 0x80;
}

extern "C" s32 script_op_stall_415F10_2(void) {
    return 0x80;
}

extern "C" s32 script_op_nop_415F10_3(void) {
    return 1;
}

extern "C" s32 script_op_nop_415F10_4(void) {
    return 1;
}

extern "C" {
extern u16 g_pad_held;
extern s32 D_0049B948;
extern s32 D_0049B950;
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);
}
/* Debug editor: pad 0x10/0x40 step through the board's grids that exist (index in regs[0],
 * 0..7), shown in window 0; 0x4000 makes that grid current (board_set_grid), 0x2000 leaves. */
#ifdef NON_MATCHING
extern "C" s32 script_op_edit_board_grid(void) {
    MsgWindow *win = g_battle_mgr->msgs->windows[0];
    u8 changed = 0;
    MsgBuf *text;

    switch (g_script_data.step) {
    case 0: {
        UnkFlags122 *flags = D_00486818;

        changed = 1;
        flags->flags = 0x50;
        flags->unk126 = 10;
        flags->unk128 = 4;
        g_script_data.regs[0].w = g_board->gridIndex;
        g_script_data.step++;
    }
    case 1:
        if (D_00486652 & 0x10) {
            changed = 1;
            g_script_data.regs[0].w++;
            if (g_board->grids[g_script_data.regs[0].w] == NULL) {
                do {
                    g_script_data.regs[0].w++;
                    g_script_data.regs[0].w &= 7;
                } while (g_board->grids[g_script_data.regs[0].w] == NULL);
            }
        } else if (D_00486652 & 0x40) {
            changed = 1;
            if (g_script_data.regs[0].w == 0) {
                g_script_data.regs[0].w = 7;
            } else {
                g_script_data.regs[0].w--;
            }
            if (g_board->grids[g_script_data.regs[0].w] == NULL) {
                do {
                    if (g_script_data.regs[0].w == 0) {
                        g_script_data.regs[0].w = 7;
                    } else {
                        g_script_data.regs[0].w--;
                    }
                } while (g_board->grids[g_script_data.regs[0].w] == NULL);
            }
        }
        if (D_00486652 & 0x4000) {
            board_set_grid(g_board, g_script_data.regs[0].w);
            g_script_data.step++;
        } else if (D_00486652 & 0x2000) {
            g_script_data.step++;
        } else if (changed) {
            text = UnkTextBuf_create();
            msg_window_reset(win);
            msg_buf_clear(text);
            msg_buf_clear(&win->buf);
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0x20;
            win->buf.data[win->buf.writePos++] = 0x18;
            msg_buf_put_text(text, msg_get(g_battle_mgr->msgs, 4, 0xEA, NULL));
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0xA0;
            win->buf.data[win->buf.writePos++] = 0x18;
            msg_buf_put_signed_number(text, 0x4102, g_script_data.regs[0].w);
            msg_buf_put_end(text);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            msg_window_set_text(win, text->data);
            msg_buf_delete(text, 1);
        }
        break;
    case 2:
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_board_grid);
#endif

#ifdef NON_MATCHING
/* Battle opcode (step g_script_data.step): the board size editor. Step 0 takes the width and height
 * of the board's current size into D_0049B948/D_0049B950; step 1 toggles which one the pad
 * changes (0xA0), changes it by one (0x10 up, 0x40 down; ten with 0x800 held, kept in 1..99)
 * and redraws window 0 with both, sets the size on 0x4000 and leaves on 0x2000. */
extern "C" s32 script_op_edit_board_size(void) {
    BattleObj *obj = g_battle_mgr->objs[0];
    WindowMenu *side = g_battle_mgr->menus[0];
    MsgWindow *win = g_battle_mgr->msgs->windows[0];
    BoardGrid *size = g_board->grids[g_board->gridIndex];
    u8 changed = 0;
    s32 step;
    MsgBuf *text;

    switch (g_script_data.step) {
    case 0: {
        UnkFlags122 *flags = D_00486818;

        changed = 1;
        flags->flags = 0x50;
        flags->unk126 = 10;
        flags->unk128 = 4;
        D_0049B948 = g_board->grids[g_board->gridIndex]->w;
        D_0049B950 = g_board->grids[g_board->gridIndex]->h;
        g_script_data.step++;
    }
    case 1:
        if (D_00486652 & 0x4000) {
            board_grid_resize(size, D_0049B948, D_0049B950);
            board_set_grid(g_board, g_board->gridIndex);
            g_script_data.step++;
            break;
        }
        if (D_00486652 & 0x2000) {
            g_script_data.step++;
            break;
        }
        if (D_00486652 & 0xA0) {
            obj->flags |= 4;
            side->chosen ^= 1;
        }
        step = 0;
        if (D_00486652 & 0x10) {
            step = 1;
        } else if (D_00486652 & 0x40) {
            step = -1;
        }
        if (g_pad_held & 0x800) {
            step *= 10;
        }
        if (step != 0 || changed) {
            if (step != 0) {
                if (side->chosen != 0) {
                    D_0049B950 += step;
                    if (D_0049B950 <= 0) {
                        D_0049B950 = 1;
                    } else if (D_0049B950 >= 100) {
                        D_0049B950 = 99;
                    }
                } else {
                    D_0049B948 += step;
                    if (D_0049B948 <= 0) {
                        D_0049B948 = 1;
                    } else if (D_0049B948 >= 100) {
                        D_0049B948 = 99;
                    }
                }
                obj->flags |= 4;
            }
            text = UnkTextBuf_create();
            msg_window_reset(win);
            msg_buf_clear(text);
            msg_buf_clear(&win->buf);
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0x28;
            win->buf.data[win->buf.writePos++] = 0x18;
            msg_buf_put_text(text, msg_get(g_battle_mgr->msgs, 4, 0xEB, NULL));
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0x40;
            win->buf.data[win->buf.writePos++] = 0x18;
            msg_buf_put_signed_number(text, 0x4102, D_0049B948);
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0xA0;
            win->buf.data[win->buf.writePos++] = 0x18;
            msg_buf_put_text(text, msg_get(g_battle_mgr->msgs, 4, 0xEC, NULL));
            text->data[text->writePos++] = 0x13;
            win->buf.data[win->buf.writePos++] = 0xC0;
            win->buf.data[win->buf.writePos++] = 0x18;
            msg_buf_put_signed_number(text, 0x4102, D_0049B950);
            msg_buf_put_end(text);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            msg_window_set_text(win, text->data);
            msg_buf_delete(text, 1);
        }
        break;
    case 2:
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_board_size);
#endif

/* Debug editor of the current grid's light (g_board->gridIndex): its colour bytes (lightColor,
 * copied to D_0049B968) and direction (lightDir, D_0049B980.., shown times 100), changed by
 * pad and written back to the grid; window 0 shows the values. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_grid_light);

/* Debug editor of the current grid's clear colour (clearColor, copied to D_0049B9B0): pad
 * changes the three bytes, shown in window 0, and writes them back to the grid. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_grid_clear_color);

/* Debug editor of the current grid's fog: the colour (fogColor, shown times 255 from
 * D_0049B9D0..) and the range (fogNear, fogFar in D_0049B9E0, D_0049B9E8), changed by pad. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_grid_fog);

/* Debug cell editor, apparently for heights: marks a rectangle of cells with the cursor and
 * raises them through board_marked_cells_raise; the overlays are rebuilt as it goes. Not
 * read in full. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_cell_heights);

/* Debug cell editor, apparently for tiles: marks cells with the cursor and gives them a cell
 * id through board_marked_cells_set_id. Not read in full. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_cell_ids);

/* Loads board op[0] (0xFF: g_board->unk44, the current one) from file 0x20 + n of group 0xB,
 * keeps the number in the battle state (vars.unk146), sets up its grids, cells and stage entry
 * and the board light; returns 0x80 while it works, then 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_board_load_number);

extern "C" {
extern u16 D_00486652;
extern u8 g_tile_side_value[][8];
s32 board_cell_tile_at(void *board, u16 x, u16 y);
void script_op_cell_side_values(MsgBuf *a, MsgBuf *b, s32 unused);
}

extern "C" {
extern s32 D_0049BAF8;
extern u8 g_tile_side_bonus[][8];
void script_op_tile_side_bonuses(MsgBuf *a, MsgBuf *b, s32 unused);
}
#ifdef NON_MATCHING
/* Battle opcode (step g_script_data.step), a debug editor of g_tile_side_bonus, the twin of
 * script_op_edit_tile_side_value for g_tile_side_value. Step 0 shows tile g_battle_state.vars.unk14E in
 * window 0; step 1 steps the tile (pad 0x800/0x400, wrapping at 64), moves side 0's cursor over
 * the row's columns (0x20/0x80), changes g_tile_side_bonus[tile][column] by one (0x10 up to 100,
 * 0x40 down to 0) and redraws it and the bonus table (script_op_tile_side_bonuses, object 9), and
 * leaves on 0x2000. */
extern "C" s32 script_op_edit_tile_side_bonus(void) {
    s32 i = 0;
    BattleObj *obj = g_battle_mgr->objs[i];
    WindowMenu *side = g_battle_mgr->menus[0];
    MsgWindow *win = g_battle_mgr->msgs->windows[0];
    bool changed = false;
    MsgBuf *text;

    switch (g_script_data.step) {
    case 0:
        D_0049BAF8 = g_battle_state.vars.bonusTile;
        text = UnkTextBuf_create();
        msg_window_reset(win);
        msg_buf_clear(text);
        msg_buf_clear(&win->buf);
        msg_buf_put_signed_number(text, 0x4102, g_battle_state.vars.bonusTile);
        msg_buf_put_end(text);
        if (!(win->flags & 0x800000)) {
            win->speed = 0.0f;
        }
        msg_window_set_text(win, text->data);
        obj->flags |= 4;
        msg_buf_delete(text, 1);
        g_script_data.step++;
        break;
    case 1:
        if (D_00486652 & 0x2000) {
            return 1;
        }
        if (D_00486652 & 0x800) {
            changed = true;
            D_0049BAF8--;
        } else if (D_00486652 & 0x400) {
            changed = true;
            D_0049BAF8++;
        }
        if (D_0049BAF8 < 0) {
            D_0049BAF8 += 64;
        } else if (D_0049BAF8 >= 64) {
            D_0049BAF8 -= 64;
        }
        if (D_00486652 & 0x20) {
            side->chosen++;
            if (side->chosen >= side->columns) {
                side->chosen -= side->columns;
            }
            changed = true;
        } else if (D_00486652 & 0x80) {
            if (side->chosen == 0) {
                side->chosen = side->columns - 1;
            } else {
                side->chosen--;
            }
            changed = true;
        }
        if (D_00486652 & 0x10) {
            g_tile_side_bonus[g_battle_state.vars.bonusTile][side->chosen]++;
            if (g_tile_side_bonus[g_battle_state.vars.bonusTile][side->chosen] > 100) {
                g_tile_side_bonus[g_battle_state.vars.bonusTile][side->chosen] = 100;
            }
            changed = true;
        } else if (D_00486652 & 0x40) {
            if (g_tile_side_bonus[g_battle_state.vars.bonusTile][side->chosen] > 0) {
                g_tile_side_bonus[g_battle_state.vars.bonusTile][side->chosen]--;
            }
            changed = true;
        }
        if (changed) {
            g_battle_state.vars.bonusTile = D_0049BAF8;
            text = UnkTextBuf_create();
            msg_window_reset(win);
            msg_buf_clear(text);
            msg_buf_clear(&win->buf);
            msg_buf_put_signed_number(text, 0x4102, g_battle_state.vars.bonusTile);
            msg_buf_put_end(text);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            msg_window_set_text(win, text->data);
            battle_obj_load_msg(obj);
            obj->flags |= 2;
            msg_buf_delete(text, 1);
            battle_obj_clear_texts(g_battle_mgr->objs[9]);
            script_op_tile_side_bonuses(g_battle_mgr->texts[9], g_battle_mgr->texts2[9], 0);
            battle_obj_load_msg(g_battle_mgr->objs[9]);
            g_battle_mgr->objs[9]->flags |= 2;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_tile_side_bonus);
#endif

/* Battle opcode (step g_script_data.step), a debug editor of g_tile_side_value for the tile of the
 * board marker's cell (board_cell_tile_at). Step 0 shows the value of entry side 0's cursor in
 * window 0; step 1 moves the cursor over the row's columns (pad 0x20/0x80, wrapping at the
 * side's count), changes g_tile_side_value[tile][column] by one (0x10 up to 100, 0x40 down to 0)
 * and redraws it and the value table (script_op_cell_side_values, object 8), and leaves on
 * 0x2000. The object index is a local: the game copies the
 * manager pointer (`addu v0, v1, zero`) before loading objs[0], as a zero index in a register. */
extern "C" s32 script_op_edit_tile_side_value(void) {
    s32 i = 0;
    BattleObj *obj = g_battle_mgr->objs[i];
    WindowMenu *side = g_battle_mgr->menus[0];
    MsgWindow *win = g_battle_mgr->msgs->windows[0];
    u16 x = g_board_marker.cell.x;
    u16 y = g_board_marker.cell.z;
    s32 row = board_cell_tile_at(g_board, x, y);
    bool changed = false;
    MsgBuf *text;

    switch (g_script_data.step) {
    case 0:
        text = UnkTextBuf_create();
        msg_window_reset(win);
        msg_buf_clear(text);
        msg_buf_clear(&win->buf);
        msg_buf_put_signed_number(text, 0x4102, g_battle_state.vars.bonusTile);
        msg_buf_put_end(text);
        if (!(win->flags & 0x800000)) {
            win->speed = 0.0f;
        }
        msg_window_set_text(win, text->data);
        obj->flags |= 4;
        msg_buf_delete(text, 1);
        g_script_data.step++;
        break;
    case 1:
        if (D_00486652 & 0x2000) {
            return 1;
        }
        if (D_00486652 & 0x20) {
            side->chosen++;
            if (side->chosen >= side->columns) {
                side->chosen -= side->columns;
            }
            changed = true;
        } else if (D_00486652 & 0x80) {
            if (side->chosen == 0) {
                side->chosen = side->columns - 1;
            } else {
                side->chosen--;
            }
            changed = true;
        }
        if (D_00486652 & 0x10) {
            g_tile_side_value[row][side->chosen]++;
            if (g_tile_side_value[row][side->chosen] > 100) {
                g_tile_side_value[row][side->chosen] = 100;
            }
            changed = true;
        } else if (D_00486652 & 0x40) {
            if (g_tile_side_value[row][side->chosen] > 0) {
                g_tile_side_value[row][side->chosen]--;
            }
            changed = true;
        }
        if (changed) {
            text = UnkTextBuf_create();
            msg_window_reset(win);
            msg_buf_clear(text);
            msg_buf_clear(&win->buf);
            msg_buf_put_signed_number(text, 0x4102, g_battle_state.vars.bonusTile);
            msg_buf_put_end(text);
            if (!(win->flags & 0x800000)) {
                win->speed = 0.0f;
            }
            msg_window_set_text(win, text->data);
            battle_obj_load_msg(obj);
            obj->flags |= 2;
            msg_buf_delete(text, 1);
            battle_obj_clear_texts(g_battle_mgr->objs[8]);
            script_op_cell_side_values(g_battle_mgr->texts[8], g_battle_mgr->texts2[8], 0);
            battle_obj_load_msg(g_battle_mgr->objs[8]);
            g_battle_mgr->objs[8]->flags |= 2;
        }
        break;
    }
    return 0x80;
}

/* Debug display: copies the attacker and the target, applies the tile bonus (terrain
 * vars.unk14E, actor_add_tile_bonus) and the cell bonus to the copies and shows their stats
 * next to the live ones in window 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_show_attack_bonus_stats);

IntList::IntList(const IntList &o) : head(o.head), count(o.count) {}

UnkPlacementEx::UnkPlacementEx(const UnkPlacementEx &o)
    : place(o.place), unk74(o.unk74), unk76(o.unk76), unk78(o.unk78), unk7C(o.unk7C), f0(o.f0),
      f1(o.f1), v0(o.v0), v1(o.v1), unk108(o.unk108), unk118(o.unk118), unk11C(o.unk11C),
      unk124(o.unk124), unk12C(o.unk12C), unk130(o.unk130), words(o.words), unk170(o.unk170),
      m(o.m), unk1B8(o.unk1B8), unk1BC(o.unk1BC), unk1C0(o.unk1C0) {}

Transform::Transform(const Transform &o) : pos(o.pos), rot(o.rot), scale(o.scale), flags(o.flags) {}

UnkPlacement::UnkPlacement(const UnkPlacement &o) : a(o.a), b(o.b), c(o.c), flags(o.flags), m(o.m) {}

UnkPlaceVec::UnkPlaceVec(const UnkPlaceVec &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

/* Debug display: copies g_current_actor, applies the tile bonus (terrain vars.unk14E) and the
 * cell bonus to the copy and shows its maxHp, 0x142 and 0x144 next to the live ones in
 * window 0; returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_show_actor_bonus_stats);

extern "C" s32 script_op_nop_415F10_17(void) {
    return 1;
}

/* Script opcode: replaces the board's stage entry (slot at 0xD8) with a new one built on
 * board_grid_make_model's list for the board's size record. */
extern "C" s32 script_op_board_stage_rebuild(void) {
    stage_entry_stop(g_stage, g_board->entrySlot);
    g_board->entrySlot = stage_entry_create_list(g_stage, -1, g_board->boardNumber, 0,
                                     board_grid_make_model(g_board->grids[0]));
    actor_set_clip(g_stage->entries[g_board->entrySlot], 0);
    return 1;
}

/* The game flag functions the opcodes below call. */
extern "C" {
void flag_set_number(u16 first, u16 count, u16 value);
u16 flag_get_number(u16 first, u16 count);
}

extern "C" s32 script_op_nop_415F10_19(void) {
    return 1;
}

/* Board editor step (jtbl_00415F10 entry 20): a viewer for the animations of the board's stage
 * entries (the list at g_board 0xE0, count 0xDC). Returns 1 on pad 0x2000 (leaving it), else
 * 0x80 (runs again next frame).
 * - The pad (D_00486652) 0x10 and 0x40 step the entry index g_edit_board_entry_index up and down, by 10 with
 *   0x800 held, wrapping within 0-199.
 * - 0x4000 starts the chosen entry's track and that of its linked entry (entry_link_next with
 *   entry_link_flags bit 1) from the start at speed 1 (entry_chain_track_setup,
 *   entry_chain_set_speed, the track at 0xCC); 0x1000 sets them to speed 0.
 * - After a change, window 0 of g_battle_mgr shows the index and a mark of 0x40 while the entry's
 *   track runs, 8 once it ended or when the index has no entry (track_check_end). */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_board_entry_anim);

#ifdef NON_MATCHING
/* Script opcode: clears the height of every board cell (hard-functions.md: the game copies
 * the loop test above the loop and leaves a nop after it). */
extern "C" s32 script_op_board_clear_heights(void) {
    s32 i;
    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h; i++) {
        g_board->cells[i].height = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_board_clear_heights);
#endif

/* Debug editor of the current grid's colour (BoardGrid.color at 0x50, the one
 * board_set_grid_color sets; copied to D_0049BB20): pad changes the three bytes, shown in
 * window 0, and writes them back. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_edit_grid_color);

extern "C" {

}
extern "C" s32 script_op_nop_415F70_0(void);
extern "C" s32 script_op_nop_415F70_1(void);

/* Script opcode 0xFE (debug range): calls handler g_script_data.args[0] of a copy of D_00415F70,
 * whose handlers do nothing (2 skips a byte); returns 1. */
extern "C" s32 func_002F15C0(void) {
    s32 (*handlers[3])(void) = { script_op_nop_415F70_0, script_op_nop_415F70_1, script_op_nop_415F70_2 };

    return handlers[g_script_data.args[0]]();
}

/* Empty handler 0 of D_00415F70; script_op_scene_objects_reload calls it too, likely a
 * removed debug hook. Returns 1. */
extern "C" s32 script_op_nop_415F70_0(void) {
    return 1;
}

extern "C" s32 script_op_nop_415F70_1(void) {
    return 1;
}

s32 script_op_nop_415F70_2(void) {
    g_script_data.pos++;
    return 1;
}

#ifdef NON_MATCHING
/* Battle opcode (sub-opcode g_script_data.args[0]): sets up the debug duel. 0 sets the duel
 * defaults (two duelists named "MILLENARY SYMBOL", 500 points each) and the settings bits, 1
 * clears the battle state block first, 2 only clears it; then sets flag 0x4DC and clears 0x4A7. */
extern "C" s32 script_op_battle_init(void) {
    extern ScriptSave g_script_saved;
    s32 off = 0;

    s32 step = g_script_data.args[0];

    if (step == 0) {
        g_battle_state.vars.unk186 = 0;
        g_battle_state.vars.unk187 = 0x80;
        g_battle_state.vars.unk0 = 500;
        g_battle_state.vars.unk14C = 1;
        g_battle_state.vars.unk14A = 0;
        g_settings.bit0 = 1;
        g_settings.bit1 = 1;
        g_settings.bit2 = off;
        g_settings.bit3 = off;
        flag_clear(0x403);
        g_settings.bit4 = off;
        g_settings.bit5 = 1;
        g_battle_state.vars.unk144 = 0xFFFF;
        g_script_options.unk1_3 = off;
        g_script_options.unk1_4 = off;
        g_script_options.skipText = off;
        g_script_options.unk1_6 = off;
        g_script_options.unk1_7 = off;
        g_script_options.unk2_5 = off;
        g_battle_state.player0Name[0] = 'M';
        g_battle_state.player0Name[1] = 'I';
        g_battle_state.player0Name[2] = 'L';
        g_battle_state.player0Name[3] = 'L';
        g_battle_state.player0Name[4] = 'E';
        g_battle_state.player0Name[5] = 'N';
        g_battle_state.player0Name[6] = 'A';
        g_battle_state.player0Name[7] = 'R';
        g_battle_state.player0Name[8] = 'Y';
        g_battle_state.player0Name[9] = ' ';
        g_battle_state.player0Name[10] = 'S';
        g_battle_state.player0Name[11] = 'Y';
        g_battle_state.player0Name[12] = 'M';
        g_battle_state.player0Name[13] = 'B';
        g_battle_state.player0Name[14] = 'O';
        g_battle_state.player0Name[15] = 'L';
        g_battle_state.player0Name[16] = 0x1F;
        g_battle_state.players[0].unk2C[0] = 'M';
        g_battle_state.players[0].unk2C[1] = 'I';
        g_battle_state.players[0].unk2C[2] = 'L';
        g_battle_state.players[0].unk2C[3] = 'L';
        g_battle_state.players[0].unk2C[4] = 'E';
        g_battle_state.players[0].unk2C[5] = 'N';
        g_battle_state.players[0].unk2C[6] = 'A';
        g_battle_state.players[0].unk2C[7] = 'R';
        g_battle_state.players[0].unk2C[8] = 'Y';
        g_battle_state.players[0].unk2C[9] = ' ';
        g_battle_state.players[0].unk2C[10] = 'S';
        g_battle_state.players[0].unk2C[11] = 'Y';
        g_battle_state.players[0].unk2C[12] = 'M';
        g_battle_state.players[0].unk2C[13] = 'B';
        g_battle_state.players[0].unk2C[14] = 'O';
        g_battle_state.players[0].unk2C[15] = 'L';
        g_battle_state.players[0].unk2C[16] = 0x1F;
        g_battle_state.players[0].points = 0;
        g_battle_state.players[0].pointsBound = 500;
        g_battle_state.players[0].element = 1;
        g_battle_state.players[0].leaderFileGroup = 2;
        g_battle_state.players[0].leaderFileIndex = 2;
        g_battle_state.players[0].cardLimit = 6;
        g_battle_state.players[0].character = 1;
        g_battle_state.players[0].money = 0;
        g_battle_state.players[0].unk15 = 0;
        g_battle_state.players[0].turnTimer = 0.0f;
        g_battle_state.players[0].bits1C.bit0 = off;
        g_battle_state.players[0].bits1C.bit1 = off;
        g_battle_state.players[0].bits1C.bits2 = off;
        g_battle_state.players[0].unk25_4 = off;
        g_battle_state.players[0].leaderHp = 0xE6;
        g_battle_state.players[0].leaderGain = 0x82;
        g_battle_state.players[0].leaderDefense = 0x1E;
        g_battle_state.players[0].elementPowerBase = 0x14;
        g_battle_state.players[0].elementLevel = off;
        g_battle_state.players[0].gainLevel = off;
        g_battle_state.players[0].hpLevel = off;
        g_battle_state.players[0].elementPower = g_battle_state.players[0].elementPowerBase;
        g_battle_state.players[1].points = 0;
        g_battle_state.players[1].pointsBound = 500;
        g_battle_state.players[1].element = 0;
        g_battle_state.players[1].leaderFileGroup = 0;
        g_battle_state.players[1].leaderFileIndex = 0;
        g_battle_state.players[1].cardLimit = 6;
        g_battle_state.players[1].character = 0x12;
        g_battle_state.players[1].money = 0;
        g_battle_state.players[1].unk15 = 0;
        g_battle_state.players[1].turnTimer = 0.0f;
        g_battle_state.players[1].bits1C.bit0 = off;
        g_battle_state.players[1].bits1C.bit1 = off;
        g_battle_state.players[1].bits1C.bits2 = off;
        g_battle_state.players[1].unk25_4 = off;
        g_battle_state.players[1].leaderHp = 500;
        g_battle_state.players[1].leaderGain = 100;
        g_battle_state.players[1].leaderDefense = 0x1E;
        g_battle_state.players[1].elementPowerBase = 0x32;
        g_battle_state.players[1].elementLevel = off;
        g_battle_state.players[1].gainLevel = off;
        g_battle_state.players[1].hpLevel = off;
        g_battle_state.players[1].elementPower = g_battle_state.players[1].elementPowerBase;
        g_battle_state.vars.stage = 1;
        g_battle_state.vars.bits18A.bit0 = off;
        g_battle_state.vars.bits18A.bit1 = off;
        g_battle_state.vars.unk158 = 0;
    } else if (step == 1) {
        memset(g_battle_state.vars.flags, 0, 0x140);
        memset(g_battle_state.cards, 0, 0x140);
        memset(g_battle_state.items, 0, 0xC8);
        memset(g_battle_state.infos, 0, 0x500);
        memset(g_battle_state.player0Name, 0, 0xA8);
        memset(&g_battle_state.ai.params, 0, 0x5C0);
        memset(g_battle_state.parts, 0, 0xAF0);
        memset(g_cell_bonus, 0, 0xC80);
        memset(g_side_bonus, 0, 8);
        memset(&g_script_saved, 0, 0x1E0);
        g_battle_state.vars.unk186 = 0;
        g_battle_state.vars.unk187 = 0x80;
        g_battle_state.vars.unk0 = 500;
        g_battle_state.vars.unk14C = 1;
        g_battle_state.vars.unk14A = 0;
        g_settings.bit5 = 1;
        g_battle_state.vars.unk144 = 0xFFFF;
        g_battle_state.player0Name[0] = 'M';
        g_battle_state.player0Name[1] = 'I';
        g_battle_state.player0Name[2] = 'L';
        g_battle_state.player0Name[3] = 'L';
        g_battle_state.player0Name[4] = 'E';
        g_battle_state.player0Name[5] = 'N';
        g_battle_state.player0Name[6] = 'A';
        g_battle_state.player0Name[7] = 'R';
        g_battle_state.player0Name[8] = 'Y';
        g_battle_state.player0Name[9] = ' ';
        g_battle_state.player0Name[10] = 'S';
        g_battle_state.player0Name[11] = 'Y';
        g_battle_state.player0Name[12] = 'M';
        g_battle_state.player0Name[13] = 'B';
        g_battle_state.player0Name[14] = 'O';
        g_battle_state.player0Name[15] = 'L';
        g_battle_state.player0Name[16] = 0x1F;
        g_battle_state.players[0].unk2C[0] = 'M';
        g_battle_state.players[0].unk2C[1] = 'I';
        g_battle_state.players[0].unk2C[2] = 'L';
        g_battle_state.players[0].unk2C[3] = 'L';
        g_battle_state.players[0].unk2C[4] = 'E';
        g_battle_state.players[0].unk2C[5] = 'N';
        g_battle_state.players[0].unk2C[6] = 'A';
        g_battle_state.players[0].unk2C[7] = 'R';
        g_battle_state.players[0].unk2C[8] = 'Y';
        g_battle_state.players[0].unk2C[9] = ' ';
        g_battle_state.players[0].unk2C[10] = 'S';
        g_battle_state.players[0].unk2C[11] = 'Y';
        g_battle_state.players[0].unk2C[12] = 'M';
        g_battle_state.players[0].unk2C[13] = 'B';
        g_battle_state.players[0].unk2C[14] = 'O';
        g_battle_state.players[0].unk2C[15] = 'L';
        g_battle_state.players[0].unk2C[16] = 0x1F;
        g_battle_state.players[0].points = 0;
        g_battle_state.players[0].pointsBound = 500;
        g_battle_state.players[0].element = 1;
        g_battle_state.players[0].leaderFileGroup = 2;
        g_battle_state.players[0].leaderFileIndex = 2;
        g_battle_state.players[0].cardLimit = 6;
        g_battle_state.players[0].character = 1;
        g_battle_state.players[0].money = 0;
        g_battle_state.players[0].unk15 = 0;
        g_battle_state.players[0].turnTimer = 0.0f;
        g_battle_state.players[0].bits1C.bit0 = off;
        g_battle_state.players[0].bits1C.bit1 = off;
        g_battle_state.players[0].bits1C.bits2 = off;
        g_battle_state.players[0].unk25_4 = off;
        g_battle_state.players[0].leaderHp = 0xE6;
        g_battle_state.players[0].leaderGain = 0x82;
        g_battle_state.players[0].leaderDefense = 0x1E;
        g_battle_state.players[0].elementPowerBase = 0x14;
        g_battle_state.players[0].elementLevel = off;
        g_battle_state.players[0].gainLevel = off;
        g_battle_state.players[0].hpLevel = off;
        g_battle_state.players[0].elementPower = g_battle_state.players[0].elementPowerBase;
        g_battle_state.players[1].points = 0;
        g_battle_state.players[1].pointsBound = 500;
        g_battle_state.players[1].element = 0;
        g_battle_state.players[1].leaderFileGroup = 0;
        g_battle_state.players[1].leaderFileIndex = 0;
        g_battle_state.players[1].cardLimit = 6;
        g_battle_state.players[1].character = 0x12;
        g_battle_state.players[1].money = 0;
        g_battle_state.players[1].unk15 = 0;
        g_battle_state.players[1].turnTimer = 0.0f;
        g_battle_state.players[1].bits1C.bit0 = off;
        g_battle_state.players[1].bits1C.bit1 = off;
        g_battle_state.players[1].bits1C.bits2 = off;
        g_battle_state.players[1].unk25_4 = off;
        g_battle_state.players[1].leaderHp = 500;
        g_battle_state.players[1].leaderGain = 100;
        g_battle_state.players[1].leaderDefense = 0x1E;
        g_battle_state.players[1].elementPowerBase = 0x32;
        g_battle_state.players[1].elementLevel = off;
        g_battle_state.players[1].gainLevel = off;
        g_battle_state.players[1].hpLevel = off;
        g_battle_state.players[1].elementPower = g_battle_state.players[1].elementPowerBase;
        g_battle_state.vars.stage = 1;
        g_battle_state.vars.bits18A.bit0 = off;
        g_battle_state.vars.bits18A.bit1 = off;
        g_battle_state.vars.unk158 = 0;
    } else if (step == 2) {
        memset(g_battle_state.vars.flags, 0, 0x140);
        memset(g_battle_state.cards, 0, 0x140);
        memset(g_battle_state.items, 0, 0xC8);
        memset(g_battle_state.infos, 0, 0x500);
        memset(g_battle_state.player0Name, 0, 0xA8);
        memset(&g_battle_state.ai.params, 0, 0x5C0);
        memset(g_battle_state.parts, 0, 0xAF0);
        memset(g_cell_bonus, 0, 0xC80);
        memset(g_side_bonus, 0, 8);
        memset(&g_script_saved, 0, 0x1E0);
        g_battle_state.vars.unk158 = 0;
    }
    flag_set(0x4DC);
    flag_clear(0x4A7);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_battle_init);
#endif

/* Script opcode: changes the game flag in the first operand by its top bits: below 0x8000
 * clears it, 0x8000-0xBFFF sets it, 0xC000 and up toggles it. Returns 1. */
extern "C" s32 script_op_flag_change(void) {
    s32 flag = (u16)((g_script_data.args[1] << 8) + g_script_data.args[0]);

    if (flag >= 0xC000) {
        flag_toggle(flag & 0x3FFF);
    } else if (flag >= 0x8000) {
        flag_set(flag & 0x3FFF);
    } else {
        flag_clear(flag);
    }
    return 1;
}

/* Script opcode: stores the operand value in the count-bit game number at the first flag
 * (flag_set_number). Returns 1. */
extern "C" s32 script_op_flag_set_number(void) {
    flag_set_number((u16)((g_script_data.args[2] << 8) + g_script_data.args[1]), g_script_data.args[0],
                  (u16)((g_script_data.args[4] << 8) + g_script_data.args[3]));
    return 1;
}

/* Script opcode: increments the game number at the first flag when the operand has bit 15,
 * else decrements it (flag_inc_number, flag_dec_number). Returns 1. */
extern "C" s32 script_op_flag_inc_dec_number(void) {
    s32 first = (u16)((g_script_data.args[2] << 8) + g_script_data.args[1]);
    s32 count = g_script_data.args[0];

    if (first >= 0x8000) {
        flag_inc_number(first & 0x7FFF, count);
    } else {
        flag_dec_number(first, count);
    }
    return 1;
}

/* Script opcode: jumps to the s16 operand when the game flag in the first operand is clear
 * (bit 15 set: when it is set). */
extern "C" s32 script_op_flag_jump(void) {
    u16 flag = (g_script_data.args[1] << 8) + g_script_data.args[0];

    if (flag >= 0x8000) {
        flag &= 0x7FFF;
        if (!flag_test(flag)) {
            return 1;
        }
    } else {
        if (flag_test(flag)) {
            return 1;
        }
    }
    g_script_data.pos = (s16)(g_script_data.args[3] << 8 | g_script_data.args[2]);
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: compares the game value in the second operand (its low 14 bits) with the
 * third, the top two bits picking the test (bits 14-15: 0 equal, 1 different, 2 above,
 * 3 below; the game value against the third), and jumps to the s16 operand when it holds. */
extern "C" s32 script_op_flag_compare_jump(void) {
    s32 value = (u16)((g_script_data.args[4] << 8) + g_script_data.args[3]);
    s32 id = (u16)((g_script_data.args[2] << 8) + g_script_data.args[1]);
    s32 result = flag_get_number(id & 0x3FFF, g_script_data.args[0]);

    if (id < 0x4000) {
        if ((u16)result != (u16)value) {
            return 1;
        }
    } else if (id < 0x8000) {
        if ((u16)result == (u16)value) {
            return 1;
        }
    } else if (id < 0xC000) {
        if ((u16)result <= (u16)value) {
            return 1;
        }
    } else {
        if ((u16)result >= (u16)value) {
            return 1;
        }
    }
    g_script_data.pos = (s16)(g_script_data.args[6] << 8 | g_script_data.args[5]);
    g_script_data.pos += 6;
    return 1;
}


/* Script opcode: counts the u16 entries after the operand up to the 0xFFFF end, picks one with
 * rand_n and jumps by its s16 offset. */
extern "C" s32 script_op_random_jump(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 count = 0;
    s32 i = 0;
    s32 n;

    while (op[i + 1] != 0xFF || op[i] != 0xFF) {
        i += 2;
        count++;
    }
    n = (u16)rand_n(count) * 2;
    g_script_data.pos += (s16)((op[n + 1] << 8) | op[n]);
    g_script_data.pos += n;
    return 1;
}

extern "C" s32 stage_entry_stop_chain(Stage *stage, s32 slot);
extern "C" void func_002AA810(void *slot);
extern "C" u8 g_pads;

/* Multi-step opcode (g_script_data.step): step 0 calls five subsystem routines and stage_entry_stop_chain
 * on the 256 stage slots, step 1 waits until no clip has flags bit 0, step 7 calls the seven
 * matching routines in reverse order; returns 0x81 at step 8. */
extern "C" s32 script_op_scene_rebuild(void) {
    s32 i;
    u16 step = g_script_data.step;

    switch (step) {
    case 0:
        board_destroy();
        anim2d_mgr_destroy();
        battle_mgr_destroy();
        image2d_bank_delete();
        layer2d_destroy();
        for (i = 0; i < 256; i++) {
            stage_entry_stop_chain(g_stage, i);
        }
        g_script_data.step++;
    case 1:
        for (i = 0; i < 320; i++) {
            Clip *clip = &g_stage->clips[(u32)i];
            if (clip && (clip->flags & 1) == 1) {
                break;
            }
        }
        if (i == 320) {
            scene_release_traversals(g_scene);
            g_script_data.step++;
        }
        break;
    case 2:
        if (scene_objects_delete() == 0) {
            g_script_data.step++;
        }
        break;
    case 3:
    case 4:
    case 5:
        g_script_data.step = step + 1;
        break;
    case 6:
        g_script_data.step = step + 1;
        break;
    case 7:
        D_00493380 = 0;
        func_002AA810(&g_pads);
        scene_objects_create();
        layer2d_create();
        image2d_bank_create();
        battle_mgr_create();
        anim2d_mgr_create();
        board_recreate();
        g_script_data.step++;
        break;
    case 8:
        return 0x81;
    }
    return 0x80;
}

#ifdef NON_MATCHING
/* Script opcode: a weighted random jump. The operands are 4-byte entries (u16 weight first)
 * up to a weight of 0xFFFF; one is picked by rand_n over the total and branched to
 * through script_jump_table (operand size 3). The second loop stops on the running sum reaching
 * 0xFFFF, not on the end marker, as the game does (hard-functions.md: registers only). */
extern "C" s32 script_op_weighted_random_jump(void) {
    u8 *p;
    s32 w;
    s32 total;
    s32 n;
    s32 i;
    s32 r;
    s32 sum;

    total = 0;
    n = 0;
    i = 0;
    p = g_script_data.code + 1;
    for (;;) {
        w = p[i] + (p[i + 1] << 8);
        if (w == 0xFFFF) {
            break;
        }
        total += w;
        i += 4;
        n++;
    }
    r = rand_n(total);
    sum = 0;
    n = 0;
    i = 0;
    for (;;) {
        w = p[i] + (p[i + 1] << 8);
        if (sum == 0xFFFF) {
            break;
        }
        sum += w;
        if (r < sum) {
            return script_jump_table(n * 2, 3);
        }
        i += 4;
        n++;
    }
    g_script_data.pos = n * 4 + 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_weighted_random_jump);
#endif

/* Script opcode: jumps to the s32 operand when the game flag in the first operand is clear
 * (bit 15 set: when it is set). */
extern "C" s32 script_op_flag_jump_far(void) {
    u16 flag = (g_script_data.args[1] << 8) + g_script_data.args[0];

    if (flag >= 0x8000) {
        flag &= 0x7FFF;
        if (!flag_test(flag)) {
            return 1;
        }
    } else {
        if (flag_test(flag)) {
            return 1;
        }
    }
    g_script_data.pos = g_script_data.args[5] << 24 | g_script_data.args[4] << 16 |
                     g_script_data.args[3] << 8 | g_script_data.args[2];
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode 27: calls handler g_script_data.args[0] of jtbl_00415F80 (mostly memory card
 * commands, also the play time, the round and the saved script context) and returns its result. */
extern "C" s32 func_002F2AA0(void) {
    return jtbl_00415F80[g_script_data.args[0]]();
}

/* Battle opcode: steps 0 and 4 run card commands 0 (operand 0), 2 and 6; step 2 the same with
 * operand 1. Each wait step goes back on error 1, turns error 6 into 8 when the card has less
 * than 0x115 free, and ends on errors 0, 2 and 11; step 1 keeps the error in unk020, step 3
 * ends when the error is below it and marks a repeated error 8 with bit 4. */
extern "C" s32 script_op_card_find_save(void) {
    switch (g_script_data.step) {
    case 0:
    case 4:
        card_reset();
        card_queue(0, 0);
        card_queue(2, 0);
        card_queue(6, 0);
        g_script_data.step++;
        break;
    case 1:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            case 0:
            case 2:
            case 11:
                return 1;
            case 1:
                g_script_data.step--;
                break;
            case 6:
                if (g_card_manager.free[g_card_manager.port] < 0x115) {
                    g_card_manager.error = 8;
                }
            default:
                g_card_manager.unk020 = g_card_manager.error;
                g_script_data.step++;
                break;
            }
        }
        break;
    case 2:
        card_reset();
        card_queue(0, 1);
        card_queue(2, 0);
        card_queue(6, 0);
        g_script_data.step++;
        break;
    case 3:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            case 0:
            case 2:
            case 11:
                return 1;
            case 1:
                g_script_data.step--;
                break;
            case 6:
                if (g_card_manager.free[g_card_manager.port] < 0x115) {
                    g_card_manager.error = 8;
                }
            default:
                if (g_card_manager.unk020 > g_card_manager.error) {
                    return 1;
                }
                if (g_card_manager.unk020 == g_card_manager.error && g_card_manager.error == 8) {
                    g_card_manager.error |= 0x10;
                    return 1;
                }
                g_script_data.step++;
                break;
            }
        }
        break;
    case 5:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            case 1:
                g_script_data.step--;
                break;
            case 6:
                if (g_card_manager.free[g_card_manager.port] < 0x115) {
                    g_card_manager.error = 8;
                }
            default:
                return 1;
            }
        }
        break;
    }
    return 0x80;
}

#ifdef NON_MATCHING
/* Script opcode: walks the 3-byte entries (a u16 offset, a key) to the one whose key is the
 * card manager's error or 0xFF, and jumps by its offset (hard-functions.md: block layout and
 * the nop after a call block). */
extern "C" s32 script_op_card_error_jump(void) {
    s32 key = g_card_manager.error;
    for (;;) {
        u8 *op = &g_script_data.code[g_script_data.pos];
        if (key == op[2] || op[2] == 0xFF) {
            g_script_data.pos = (s16)(g_script_data.pos + (g_script_data.code[g_script_data.pos + 1] << 8 | op[0]));
            card_reset();
            break;
        }
        g_script_data.pos += 3;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_card_error_jump);
#endif

/* Battle opcode: step 0 runs command 2 of game_3D3290's queue; step 1 waits for it and goes on
 * by the card manager's error (0 becomes 1; 7 runs command 3 and moves to step 2); step 2 waits. */
extern "C" s32 script_op_card_format_if_needed(void) {
    switch (g_script_data.step) {
    case 0:
        card_reset();
        card_queue(2, 0);
        g_script_data.step++;
        break;
    case 1:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            case 0:
                g_card_manager.error = 1;
            case 1:
            case 10:
            default:
                return 1;
            case 7:
                card_reset();
                card_queue(3, 0);
                g_script_data.step++;
                break;
            }
        }
        break;
    case 2:
        if (card_is_idle()) {
            return 1;
        }
        break;
    }
    return 0x80;
}

/* Battle opcode: step 0 runs command 4 of game_3D3290's queue; step 1 waits for it. */
extern "C" s32 script_op_card_unformat(void) {
    switch (g_script_data.step) {
    case 0:
        card_reset();
        card_queue(4, 0);
        g_script_data.step++;
        break;
    case 1:
        if (card_is_idle()) {
            return 1;
        }
        break;
    }
    return 0x80;
}

#ifdef NON_MATCHING
/* NonMatching: each wait step's "return 1" on a card error is a separate block in the game,
 * reached by a branch with the 1 in its slot; see docs/hard-functions.md */
/* Battle opcode: step 0 runs card command 2, step 1 command 8 for record unk010 once it is done,
 * step 2 copies that record (record unk010 % 3 of the card buffer, past its first word) over
 * the battle state, error 5 when its round byte is 0xFF. Any card error ends the opcode. */
extern "C" s32 script_op_card_load_battle(void) {
    switch (g_script_data.step) {
    case 0:
        if (g_card_manager.error != 0) {
            return 1;
        }
        card_reset();
        card_queue(2, 0);
        g_script_data.step++;
        break;
    case 1:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            default:
                return 1;
            case 0:
                card_reset();
                card_queue(8, g_card_manager.recordIndex);
                g_script_data.step++;
                break;
            }
        }
        break;
    case 2:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            case 0:
                memcpy(&g_battle_state, &g_card_buffer->records[g_card_manager.recordIndex % 3], sizeof(BattleState));
                if (g_battle_state.vars.round == 0xFF) {
                    g_card_manager.error = 5;
                    return 1;
                }
            default:
                return 1;
            }
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_card_load_battle);
#endif

/* Draft kept out of the build (equiv_check WARN on the unrolled stores; the body is in commit ddc97346; hard-functions.md): the card-error returns' blocks (as script_op_card_load_battle), the
 * switch bodies' placement and the game's 8-way unrolled loops. Battle opcode: saves the battle
 * state to card record unk010 (file unk010 / 3): checks the file's records (command 12 for an
 * empty file, else 8), formats it on error 2 or 6, restores the saved state for flag 0x445
 * (2 or 3), writes the record and its save-image entry, then rewrites the save image around
 * command 9 with the file's rounds set aside (steps 5-7). */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_card_save_battle);

extern "C" {
extern s32 D_0049BB38;
s32 file_load_start(s32 dest, s32 table, s32 index);
void *file_load_take(s32 handle);
void card_sum_write(void *dst, void *src, u32 size);
}
#ifdef NON_MATCHING
/* NonMatching (docs/hard-functions.md): step 5's register choice. Battle opcode: loads the
 * card pack, runs card commands 2 and 6, formats an unformatted card file (error 6), then reads
 * the 27 card files three records at a time into the save image's 0x50-byte entries. */
extern "C" s32 script_op_card_scan_files(void) {
    void *pack;
    s32 i;
    s32 off;
    BattleState *rec;

    switch (g_script_data.step) {
    case 0:
        D_0049BB38 = file_load_start(0, 3, 0x1F);
        g_script_data.step++;
        break;
    case 1:
        if (file_load_done(D_0049BB38)) {
            card_reset();
            card_queue(2, 0);
            card_queue(6, 0);
            g_script_data.step++;
        }
        break;
    case 2:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            case 0:
            case 2:
                card_save_reset();
                g_card_manager.recordIndex = 0;
                g_script_data.step += 2;
                break;
            case 6:
                card_reset();
                card_save_reset();
                card_queue(7, D_0049BB38);
                g_card_buffer->sum.sum = 0x9999;
                g_card_buffer->sum.check = 0x9999;
                g_card_buffer->records[0].vars.round = 0xFF;
                g_card_buffer->records[1].vars.round = 0xFF;
                g_card_buffer->records[2].vars.round = 0xFF;
                card_queue(9, 0);
                card_queue(5, 0);
                g_script_data.step++;
                break;
            default:
                pack = file_load_take(D_0049BB38);
                if (pack != NULL) {
                    ig_free_block(pack);
                }
                return 1;
            }
        }
        break;
    case 3:
        if (card_is_idle()) {
            pack = file_load_take(D_0049BB38);
            if (pack != NULL) {
                ig_free_block(pack);
            }
            return 1;
        }
        break;
    case 4:
        if (g_card_manager.recordIndex == 27) {
            card_reset();
            card_sum_write(&g_save_image, &g_save_image, 0x908);
            card_queue(5, 0);
            g_script_data.step = 3;
        } else {
            card_reset();
            card_queue(8, g_card_manager.recordIndex);
            g_script_data.step++;
        }
        break;
    case 5:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            case 0:
                for (i = 0, off = 0; i < 3; i++, off += sizeof(BattleState)) {
                    u8 *round;

                    g_save_image.entries[g_card_manager.recordIndex].status =
                        card_record_status((BattleState *)((u8 *)g_card_buffer + off + 8));
                    round = &g_save_image.entries[g_card_manager.recordIndex].round;
                    rec = (BattleState *)((u8 *)g_card_buffer + off + 8);
                    g_save_image.entries[g_card_manager.recordIndex].round = rec->vars.round;
                    g_save_image.entries[g_card_manager.recordIndex].unk09 = rec->vars.unk14A;
                    g_save_image.entries[g_card_manager.recordIndex].unk0A = rec->vars.unk14B;
                    g_save_image.entries[g_card_manager.recordIndex].unk0B[0] = rec->vars.playHours;
                    g_save_image.entries[g_card_manager.recordIndex].unk0B[1] = rec->vars.playMinutes;
                    g_save_image.entries[g_card_manager.recordIndex].unk0B[2] = rec->vars.playSeconds;
                    if (*round != 0xFE && *round != 0xFD && *round > 99) {
                        *round = 0xFF;
                    }
                    g_card_manager.recordIndex++;
                }
                g_script_data.step--;
                break;
            default:
                g_card_manager.recordIndex += 3;
                g_script_data.step--;
                break;
            }
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_card_scan_files);
#endif

/* Battle opcode: step 0 runs card commands 2 and 6; step 1 waits for them and turns error 6
 * into 8 when the card has less than 0x115 free. */
extern "C" s32 script_op_card_read_save(void) {
    switch (g_script_data.step) {
    case 0:
        card_reset();
        card_queue(2, 0);
        card_queue(6, 0);
        g_script_data.step++;
        break;
    case 1:
        if (card_is_idle()) {
            switch (g_card_manager.error) {
            case 6:
                if (g_card_manager.free[g_card_manager.port] < 0x115) {
                    g_card_manager.error = 8;
                }
                break;
            }
            return 1;
        }
        break;
    }
    return 0x80;
}

/* Script opcode: queues card command 1 (no port) and frees the card file buffer; returns 0x81. */
extern "C" s32 script_op_card_close(void) {
    card_reset();
    card_queue(1, 0);
    card_buffer_free();
    return 0x81;
}

extern "C" s32 script_op_stall_415F80_9(void) {
    return 0x80;
}

/* Script opcode: resets the save image's entries (card_save_reset) and the card manager's save
 * slot; returns 1. */
s32 script_op_card_save_reset(void) {
    card_save_reset();
    g_card_manager.saveSlot = 0;
    return 1;
}

/* Battle opcode: runs command 0 of game_3D3290's queue with the operand byte (bit 7: the low
 * bits name a side whose base is used instead). */
extern "C" s32 script_op_card_select_port(void) {
    u8 code = g_script_data.code[g_script_data.pos];
    s32 value = code & 0x7F;
    s32 indirect = (code & 0x80) ? 1 : 0;

    if (indirect) {
        value = g_battle_mgr->menus[(u8)value]->chosen;
    }
    card_reset();
    card_queue(0, value);
    g_script_data.pos++;
    return 0x81;
}

extern "C" {
extern u16 D_00486652;
extern u16 D_00486672;
extern u16 D_00486676;
extern u16 D_00486678;
extern u16 D_004867AA;
extern u16 D_004867CA;
extern u16 D_004867CE;
extern u16 D_004867D0;
extern s32 D_0050A25C;
s32 snd_channel_play_scaled(u32 sound, u8 a, u8 b, f32 volume);
void battle_obj_set_msg(BattleObj *obj, u16 n);
}
/* Battle opcode: pad input on the card screen. Up/down (0x10/0x40) move the cursor of side
 * op[0] by a row, wrapping when the side's object allows it; left/right (0x80/0x20) step the
 * group D_0050A25C (0-8) and branch by op[5..6]; 0x4000 and 0x2000 branch by op[1..2] and
 * op[3..4]. A card error branches by op[7..8]. */
extern "C" s32 script_op_card_list_input(void) {
    s32 n;
    BattleObj *obj;
    WindowMenu *side;
    u16 pad;

    obj = g_battle_mgr->objs[n = g_script_data.code[g_script_data.pos]];
    side = g_battle_mgr->menus[n];
    if (flag_get_number(0x445, 2) == 3) {
        D_004867CA = 0xF0;
        D_004867CE = 0x1E;
        D_004867D0 = 4;
        pad = D_004867AA;
    } else {
        D_00486672 = 0xF0;
        D_00486676 = 0x1E;
        D_00486678 = 4;
        pad = D_00486652;
    }
    if (g_card_manager.error != 0) {
        g_script_data.pos += (s16)((g_script_data.code[g_script_data.pos + 8] << 8) |
                                g_script_data.code[g_script_data.pos + 7]) + 7;
        return 0x81;
    }
    if (pad & 0x10) {
        if (side->chosen < side->columns) {
            if (obj->unk1466) {
                side->chosen += (u16)(side->pageSize / side->columns - 1);
            }
        } else {
            side->chosen -= side->columns;
        }
        obj = g_battle_mgr->objs[(u8)(n + 2)];
        battle_obj_clear_texts(obj);
        battle_obj_set_msg(obj, obj->msg);
        obj = g_battle_mgr->objs[(u8)(n + 1)];
        battle_obj_clear_texts(obj);
        battle_obj_set_msg(obj, obj->msg);
        obj = g_battle_mgr->objs[n];
        battle_obj_clear_texts(obj);
        battle_obj_set_msg(obj, obj->msg);
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    } else if (pad & 0x40) {
        if (side->pageSize - side->chosen <= side->columns) {
            if (obj->unk1466) {
                side->chosen = side->pageSize % side->columns;
            }
        } else {
            side->chosen += side->columns;
        }
        obj = g_battle_mgr->objs[(u8)(n + 2)];
        battle_obj_clear_texts(obj);
        battle_obj_set_msg(obj, obj->msg);
        obj = g_battle_mgr->objs[(u8)(n + 1)];
        battle_obj_clear_texts(obj);
        battle_obj_set_msg(obj, obj->msg);
        obj = g_battle_mgr->objs[n];
        battle_obj_clear_texts(obj);
        battle_obj_set_msg(obj, obj->msg);
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    } else if (pad & 0x80) {
        if (D_0050A25C != 0) {
            D_0050A25C--;
            g_script_data.pos += (s16)((g_script_data.code[g_script_data.pos + 6] << 8) |
                                    g_script_data.code[g_script_data.pos + 5]) + 5;
            obj = g_battle_mgr->objs[(u8)(n - 1)];
            battle_obj_clear_texts(obj);
            battle_obj_set_msg(obj, obj->msg);
            obj = g_battle_mgr->objs[(u8)(n + 2)];
            battle_obj_clear_texts(obj);
            battle_obj_set_msg(obj, obj->msg);
            obj = g_battle_mgr->objs[(u8)(n + 1)];
            battle_obj_clear_texts(obj);
            battle_obj_set_msg(obj, obj->msg);
            obj = g_battle_mgr->objs[n];
            battle_obj_clear_texts(obj);
            battle_obj_set_msg(obj, obj->msg);
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            return 0x81;
        }
    } else if (pad & 0x20) {
        if (D_0050A25C != 8) {
            D_0050A25C++;
            g_script_data.pos += (s16)((g_script_data.code[g_script_data.pos + 6] << 8) |
                                    g_script_data.code[g_script_data.pos + 5]) + 5;
            obj = g_battle_mgr->objs[(u8)(n - 1)];
            battle_obj_clear_texts(obj);
            battle_obj_set_msg(obj, obj->msg);
            obj = g_battle_mgr->objs[(u8)(n + 2)];
            battle_obj_clear_texts(obj);
            battle_obj_set_msg(obj, obj->msg);
            obj = g_battle_mgr->objs[(u8)(n + 1)];
            battle_obj_clear_texts(obj);
            battle_obj_set_msg(obj, obj->msg);
            obj = g_battle_mgr->objs[n];
            battle_obj_clear_texts(obj);
            battle_obj_set_msg(obj, obj->msg);
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            return 0x81;
        }
    } else if (pad & 0x4000) {
        D_00486672 = 0xF0;
        D_00486676 = 0x1E;
        D_00486678 = 4;
        g_script_data.pos += (s16)((g_script_data.code[g_script_data.pos + 2] << 8) |
                                g_script_data.code[g_script_data.pos + 1]) + 1;
        return 0x81;
    } else if (pad & 0x2000) {
        D_00486672 = 0xF0;
        D_00486676 = 0x1E;
        D_00486678 = 4;
        snd_channel_play_scaled(2, 0x40, 0, 120.0f);
        g_script_data.pos += (s16)((g_script_data.code[g_script_data.pos + 4] << 8) |
                                g_script_data.code[g_script_data.pos + 3]) + 3;
        return 0x81;
    }
    return 0x80;
}

/* A 0x50-byte record of the table at D_005099D0 (view): 0xFF in the first byte marks it empty. */
typedef struct UnkSlot2F4 {
    /* 0x00 */ u8 kind;
    /* 0x01 */ char pad01[0x4F];
} UnkSlot2F4;

extern "C" {
extern UnkSlot2F4 D_005099D0[];
extern s32 D_0050A25C;
extern s32 D_0050A260;
s32 snd_channel_play_scaled(u32 sound, u8 a, u8 b, f32 volume);
}

/* Battle opcode: picks the record of side op[0]'s base in group D_0050A25C (three per group);
 * an empty record (0xFF) plays sound 3 (refused) and branches by the offset at op[5..6], a 0xFE
 * record keeps its index in D_0050A260 and branches by op[3..4], any other by op[1..2]. Unlike
 * script_op_card_pick_record it does not take an empty record; what 0xFE marks is not known. */
extern "C" s32 script_op_card_pick_used_record(void) {
    s32 index = g_battle_mgr->menus[g_script_data.code[g_script_data.pos]]->chosen + D_0050A25C * 3;
    u8 *op = &g_script_data.code[g_script_data.pos];

    switch (D_005099D0[index].kind) {
    case 0xFF:
        g_script_data.pos += (s16)((op[6] << 8) | op[5]) + 5;
        snd_channel_play_scaled(3, 0x40, 0, 120.0f);
        return 0x81;
    case 0xFE:
        D_0050A260 = index;
        g_script_data.pos += (s16)((op[4] << 8) | op[3]) + 3;
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        return 0x81;
    default:
        D_0050A260 = index;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]) + 1;
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        return 0x81;
    }
}

/* Battle opcode: picks the record of side op[0]'s base in group D_0050A25C (three per group)
 * into D_0050A260 and branches by the offset at op[3..4] when the record is empty (0xFF), by
 * the one at op[1..2] otherwise; plays sound 1. */
extern "C" s32 script_op_card_pick_record(void) {
    s32 index = g_battle_mgr->menus[g_script_data.code[g_script_data.pos]]->chosen + D_0050A25C * 3;
    u8 *op = &g_script_data.code[g_script_data.pos];

    switch (D_005099D0[index].kind) {
    case 0xFF:
        D_0050A260 = index;
        g_script_data.pos += (s16)((op[4] << 8) | op[3]) + 3;
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        return 0x81;
    default:
        D_0050A260 = index;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]) + 1;
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        return 0x81;
    }
}

/* Script opcodes 15-17: reset, start and stop the play time count; each returns 0x81. */
s32 script_op_play_time_reset(void) {
    card_play_time_reset();
    return 0x81;
}

extern "C" s32 script_op_play_time_start(void) {
    card_play_time_start();
    return 0x81;
}

extern "C" s32 script_op_play_time_stop(void) {
    card_play_time_stop();
    return 0x81;
}

#ifdef NON_MATCHING
extern "C" s32 file_entry_size(u16 table, u16 index);
extern "C" bool msg_group_load(MsgTable *msgs, s32 page, void *data, s32 size, MsgGroupInfo key);
extern "C" s32 D_0049BB40;
extern "C" s32 D_0049BB48;
extern "C" s8 D_0049BB50;
extern "C" u16 g_script_file_id;

/* Multi-step opcode (g_script_data.step): loads message file g_script_file_id of group 4 from the
 * script's buffer, then file g_script_file_id + 0x10 of group 0xE as message page 0x10, then the files
 * g_battle_state.vars.unk16E[page] of group 0xE (0xFFFF skipped) while the page D_0049BB48 is below 10. */
extern "C" s32 script_op_msg_load_files(void) {
    void *data;
    s32 size;

    if (!D_0049BB50) {
        D_0049BB48 = 0;
        D_0049BB50 = 1;
    }
    switch (g_script_data.step) {
    case 0:
        D_0049BB40 = file_load_start((s32)g_script_data.buf0, 4, g_script_file_id);
        if (D_0049BB40 != -1) {
            g_script_data.step++;
        }
        break;
    case 1:
        if (file_load_done(D_0049BB40)) {
            g_script_data.step++;
        }
        break;
    case 2:
        D_0049BB48 = 0x10;
        D_0049BB40 = file_load_start(0, 0xE, (u16)(g_script_file_id + 0x10));
        g_script_data.step++;
        break;
    case 3:
        if (file_load_done(D_0049BB40)) {
            data = file_load_take(D_0049BB40);
            size = file_entry_size(0xE, g_script_file_id + 0x10);
            MsgGroupInfo key;
            key.value = (0xE << 16) | (g_script_file_id + 0x10);
            msg_group_load(g_battle_mgr->msgs, D_0049BB48, data, size, key);
            g_script_data.step++;
        }
        break;
    case 4:
        if (D_0049BB48 >= 10) {
            return 0x81;
        }
        if (g_battle_state.vars.unk16E[D_0049BB48] != 0xFFFF) {
            D_0049BB40 = file_load_start(0, 0xE, g_battle_state.vars.unk16E[D_0049BB48]);
            g_script_data.step++;
            break;
        }
        D_0049BB48++;
        return 0;
    case 5:
        if (file_load_done(D_0049BB40)) {
            data = file_load_take(D_0049BB40);
            size = file_entry_size(0xE, g_battle_state.vars.unk16E[D_0049BB48]);
            MsgGroupInfo key;
            key.value = (0xE << 16) | g_battle_state.vars.unk16E[D_0049BB48];
            msg_group_load(g_battle_mgr->msgs, D_0049BB48, data, size, key);
            D_0049BB48++;
            g_script_data.step--;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_msg_load_files);
#endif

/* Script opcode: saves the first 0x198 bytes of the battle state, the script's call stack and
 * depth and its current position into g_script_saved (script_op_context_restore restores them); returns 0x81. */
extern "C" s32 script_op_context_save(void) {
    extern ScriptSave g_script_saved;

    memcpy(&g_script_saved.battle, &g_battle_state, 0x198);
    memcpy(g_script_saved.stack, g_script_data.stack, 0x40);
    g_script_saved.depth = g_script_data.depth;
    g_script_saved.code = g_script_data.code + g_script_data.pos;
    return 0x81;
}

#ifdef NON_MATCHING
/* Script opcode: with a nonzero operand, goes back to the script context script_op_context_save saved;
 * otherwise puts the saved battle state back over the live one, keeping the live flags from
 * 0xB4, the first word and bytes 0x183-0x185 (round 0), plays sound 0x403 and goes on.
 * Misses on the byte copies' order (docs/hard-functions.md). */
extern "C" s32 script_op_context_restore(void) {
    extern ScriptSave g_script_saved;

    if (g_script_data.code[g_script_data.pos] != 0) {
        memcpy(g_script_data.stack, g_script_saved.stack, 0x40);
        g_script_data.depth = g_script_saved.depth;
        g_script_data.code = g_script_saved.code;
        g_script_data.pos = 0;
    } else {
        memcpy(&g_script_saved.battle.flags, &g_battle_state.vars.flags[0xB0], 0x90);
        g_script_saved.battle.unk0 = g_battle_state.vars.unk0;
        g_script_saved.battle.round = 0;
        g_script_saved.battle.playHours = g_battle_state.vars.playHours;
        g_script_saved.battle.playMinutes = g_battle_state.vars.playMinutes;
        g_script_saved.battle.playSeconds = g_battle_state.vars.playSeconds;
        memcpy(&g_battle_state, &g_script_saved.battle, 0x198);
        if (g_settings.bit3) {
            flag_set(0x403);
        } else {
            flag_clear(0x403);
        }
        g_script_data.pos++;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_context_restore);
#endif

/* Script opcode: copies the battle state's board number (unk146) to g_board->unk44 and calls
 * script_jump_switch with 0 when the round is 0xFE, else 1 (what round 0xFE means is not known). */
extern "C" void script_op_415F80_21(void) {
    g_board->boardNumber = g_battle_state.vars.boardNumber;
    if (g_battle_state.vars.round == 0xFE) {
        script_jump_switch(0);
    } else {
        script_jump_switch(1);
    }
}

extern "C" void card_sum_write(void *dst, void *src, u32 size);

/* Battle opcode: step 0 runs commands 2 and 5 of game_3D3290's queue around card_sum_write on
 * the slot table g_save_image (0x908 bytes); step 1 waits for them. */
extern "C" s32 script_op_card_write_save(void) {
    switch (g_script_data.step) {
    case 0:
        card_reset();
        card_queue(2, 0);
        card_sum_write(&g_save_image, &g_save_image, 0x908);
        card_queue(5, 0);
        g_script_data.step++;
        break;
    case 1:
        if (card_is_idle()) {
            return 0x81;
        }
        break;
    }
    return 0x80;
}

/* Sets a side's base and cursor from the two operand bytes (side, value). */
extern "C" s32 script_op_side_set_cursor(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    WindowMenu *side = g_battle_mgr->menus[op[0]];

    side->chosen = op[1];
    side->cursor = g_script_data.code[g_script_data.pos + 1];
    g_script_data.pos += 2;
    return 1;
}

/* Battle opcode: step 0 runs command 2 and command 12 (with the card manager's unk010) of
 * game_3D3290's queue; step 1 waits for them. */
extern "C" s32 script_op_card_delete_file(void) {
    switch (g_script_data.step) {
    case 0:
        card_reset();
        card_queue(2, 0);
        card_queue(12, g_card_manager.recordIndex);
        g_script_data.step++;
        break;
    case 1:
        if (card_is_idle()) {
            return 0x81;
        }
        break;
    }
    return 0x80;
}

/* Script opcode: sets the round (g_battle_state.vars.round) from the next script byte; returns 1. */
extern "C" s32 script_op_set_round(void) {
    g_battle_state.vars.round = g_script_data.code[g_script_data.pos];
    g_script_data.pos++;
    return 1;
}

/* Script opcode: allocates the card file buffer (card_buffer_alloc); returns 0x81. */
extern "C" s32 script_op_card_buffer_alloc(void) {
    card_buffer_alloc();
    return 0x81;
}

extern "C" {
extern s32 *g_script_vars;
}

/* Script opcode: copies between script variable op[0] and the system value op[2] picks (the
 * card manager's port, slot, unk010, save slot or error, or the first byte of slot record
 * op[1] & 0x7F): into the value when op[1] bit 7 is set, else into the variable (0 when there
 * is none). */
extern "C" s32 script_op_card_var(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 *var = &g_script_vars[op[0]];
    s32 store = (op[1] & 0x80) ? 1 : 0;
    s32 index = op[1] & 0x7F;
    u32 size = 0;
    void *value = NULL;

    switch (op[2]) {
    case 0:
        value = &g_card_manager.port;
        size = 4;
        break;
    case 1:
        value = &g_card_manager.slot;
        size = 4;
        break;
    case 2:
        value = &g_card_manager.recordIndex;
        size = 4;
        break;
    case 3:
        value = &g_card_manager.saveSlot;
        size = 4;
        break;
    case 4:
        value = &g_card_manager.error;
        size = 4;
        break;
    case 5:
        value = &g_save_image.entries[index].round;
        size = 1;
        break;
    }
    if (size != 0) {
        if (store) {
            if (value != NULL) {
                memcpy(value, var, size);
            }
        } else {
            *var = 0;
            if (value != NULL) {
                memcpy(var, value, size);
            }
        }
    } else {
        *var = 0;
    }
    g_script_vars[9] = 0;
    g_script_data.pos += 3;
    return 1;
}

/* Finds the save image record of the live battle id (g_battle_state.vars.unk158) with the highest level, or
 * the first empty one when the id is 0, into D_0050A260 and its file into D_0050A25C; then
 * script_jump_switch(1), or (0) when none was found (handbook). */
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_card_find_record);

extern "C" s32 D_0050A260;
extern "C" void battle_obj_set_msg(BattleObj *obj, u16 n);

/* Puts the cursor of the card file list (menu 4's base and cursor) on the picked record's
 * row, D_0050A260 % 3 (4 when the operand byte is 0), and redraws battle objects 6, 5 and 4;
 * returns 1. */
extern "C" s32 script_op_card_list_cursor_to_record(void) {
    WindowMenu *side = g_battle_mgr->menus[4];
    BattleObj *obj;

    if (g_script_data.code[g_script_data.pos]) {
        side->chosen = D_0050A260 % 3;
        side->cursor = D_0050A260 % 3;
    } else {
        side->chosen = 4;
        side->cursor = 4;
    }
    obj = g_battle_mgr->objs[6];
    battle_obj_clear_texts(obj);
    battle_obj_set_msg(obj, obj->msg);
    obj = g_battle_mgr->objs[5];
    battle_obj_clear_texts(obj);
    battle_obj_set_msg(obj, obj->msg);
    obj = g_battle_mgr->objs[4];
    battle_obj_clear_texts(obj);
    battle_obj_set_msg(obj, obj->msg);
    g_script_data.pos++;
    return 1;
}

/* Script opcode: when game number 0x445 (2 bits) is 3 and the first saved battle block's
 * unk158 equals the live one, returns script_jump_switch(0); otherwise skips its 2 operand bytes
 * and returns 1. */
extern "C" s32 script_op_415F80_30(void) {
    if (flag_get_number(0x445, 2) == 3 && g_battle_state_copies.saved[0]->vars.unk158 == g_battle_state.vars.unk158) {
        return script_jump_switch(0);
    }
    g_script_data.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", script_op_var);
