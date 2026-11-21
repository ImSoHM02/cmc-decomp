#include "common.h"
#include "string.h"
#include "game/cardman.h"
#include "game/battle.h"
#include "alchemy/igMemoryPool.h"

/* The memory card manager (0x3D3290-0x3D4F40, docs/units.md): a queue of up to 32 card commands
 * (card_queue), run one step per call by card_update. Each command handler is a small
 * state machine over g_card_manager.step: issue the libmc call, then poll mcSync (card_poll_sync), and
 * return 2 when done, 1 to wait, -1 or -2 on an error. The save image at g_save_image (0x908
 * bytes) and the 0x7940-byte buffer at g_card_buffer carry a 16-bit checksum header. */

extern "C" {

s32 mcInit(void);
s32 mcChangeThreadPriority(s32 level);
s32 mcOpen(s32 port, s32 slot, const char *name, s32 mode);
s32 mcClose(s32 fd);
s32 mcRead(s32 fd, void *buffer, s32 size);
s32 mcWrite(s32 fd, const void *buffer, s32 size);
s32 mcSync(s32 mode, s32 *cmd, s32 *result);
s32 mcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format);
s32 mcFormat(s32 port, s32 slot);
s32 mcMkDir(s32 port, s32 slot, const char *name);
s32 mcDelete(s32 port, s32 slot, const char *name);
s32 mcUnformat(s32 port, s32 slot);
int sprintf(char *buf, const char *fmt, ...);

void *func_0014F4C0(u32 size, s32 arg1, s32 align);
void iop_load_module(const char *path, const char *args);
u8 *file_load_take(s32 index);

void card_init(void);
void card_buffer_alloc(void);
void card_buffer_free(void);
s32 card_poll_sync(void);
void card_update(void);
s32 card_cmd_select_port(void);
s32 card_cmd_clear_port(void);
s32 card_cmd_get_info(void);
s32 card_cmd_format(void);
s32 card_cmd_unformat(void);
s32 card_cmd_write_save(void);
s32 card_cmd_read_save(void);
s32 card_cmd_create(void);
s32 card_cmd_read_file(void);
s32 card_cmd_write_file(void);
s32 card_cmd_read_named(void);
s32 card_cmd_write_named(void);
s32 card_cmd_delete_file(void);
void card_save_reset(void);
s64 card_save_time(void);
void card_sum_write(SaveChecksum *sum, u16 *data, s32 size);
void card_play_time_reset(void);
void card_play_time_start(void);
void card_play_time_stop(void);
s32 card_queue(s32 cmd, s32 arg);
s32 card_is_idle(void);
void card_reset(void);
s32 card_sum_check(SaveChecksum *sum, u16 *data, s32 size);
void card_queue_clear(void);

extern s64 D_00493380;
extern u16 D_00509932;
extern s32 (*g_card_commands[])(void);
extern s32 g_card_icon_bg_colors[16];
extern char *g_card_icon_names[3];
extern char g_card_icon_sys[];
extern u16 D_0050A486;
extern s32 D_0050A48C;
extern s32 D_0050A490[16];
extern f32 D_0050A4D0[12];
extern f32 D_0050A500[12];
extern f32 D_0050A530[4];
extern char D_0050A540[];
extern char D_0050A584[];
extern char D_0050A5C4[];
extern char D_0050A604[];
extern f32 g_card_icon_light_dirs[12];
extern f32 g_card_icon_light_colors[12];
extern f32 g_card_icon_ambient[4];
extern s32 g_card_icon_index;
extern u8 *g_card_icon_pack;

}

/* Loads the card modules (iop_load_module retries SifLoadModule), starts libmc and resets the
 * manager. */
void card_init(void) {
    iop_load_module("cdrom0:\\IRX\\MCMAN.IRX;1", NULL);
    iop_load_module("cdrom0:\\IRX\\MCSERV.IRX;1", NULL);
    mcInit();
    mcChangeThreadPriority(100);
    mcSync(0, NULL, &g_card_manager.lastResult);
    g_card_buffer = NULL;
    g_card_manager.fd = -1;
    g_card_manager.port = -1;
    g_card_manager.state = 0;
    g_card_manager.saveSlot = 0;
    g_card_manager.error = 0;
    g_card_manager.unk020 = 0;
    g_card_manager.retry0 = 0;
    g_card_manager.retry1 = 0;
    card_queue_clear();
    card_play_time_reset();
}

/* Allocates the 0x7940-byte card buffer once. */
void card_buffer_alloc(void) {
    if (g_card_buffer == NULL) {
        g_card_buffer = (CardFile *)func_0014F4C0(sizeof(CardFile), 1, 0x10);
    }
}

/* Frees the 0x7940-byte buffer at g_card_buffer (card_buffer_alloc's) and clears the pointer. */
void card_buffer_free(void) {
    if (g_card_buffer != NULL) {
        if (g_card_buffer != NULL) {
            func_0014F610(g_card_buffer);
        }
        g_card_buffer = NULL;
    }
}

#ifdef NON_MATCHING
/* Polls the running libmc call: 0 while it runs, 1 when none was started; when it has
 * finished, turns its result into an error code in g_card_manager.error (or keeps the opened file in
 * g_card_manager.fd) and returns -1 on an error, 1 otherwise. */
s32 card_poll_sync(void) {
    s32 done = mcSync(1, &g_card_manager.lastCmd, &g_card_manager.lastResult);

    if (done == 0) {
        return 0;
    }
    if (done == -1) {
        return 1;
    }
    switch (g_card_manager.lastCmd) {
    case 1:
        if (g_card_manager.type[g_card_manager.port] == 0 || g_card_manager.lastResult < -10) {
            g_card_manager.error = 10;
        } else if (g_card_manager.type[g_card_manager.port] != 2) {
            g_card_manager.error = 9;
        } else if (g_card_manager.lastResult == -1) {
            g_card_manager.error = 1;
        } else if (g_card_manager.format[g_card_manager.port] == 0 || g_card_manager.lastResult == -2) {
            g_card_manager.error = 7;
        }
        break;
    case 16:
    case 17:
        if (g_card_manager.lastResult != 0) {
            g_card_manager.error = 12;
        }
        break;
    case 13:
        if (g_card_manager.lastResult < -10) {
            g_card_manager.error = 10;
        } else if (g_card_manager.lastResult == -4 || g_card_manager.lastResult == 0) {
            g_card_manager.error = 6;
        } else if (g_card_manager.lastResult == -2) {
            g_card_manager.error = 7;
        }
        break;
    case 11:
        if (g_card_manager.lastResult < -10) {
            g_card_manager.error = 10;
        } else if (g_card_manager.lastResult == -3) {
            g_card_manager.error = 8;
        } else if (g_card_manager.lastResult == -2) {
            g_card_manager.error = 7;
        }
        break;
    case 2:
        if (g_card_manager.lastResult >= 0) {
            g_card_manager.fd = g_card_manager.lastResult;
        } else if (g_card_manager.lastResult < -10) {
            g_card_manager.error = 10;
        } else if (g_card_manager.lastResult == -4) {
            g_card_manager.error = 6;
        } else if (g_card_manager.lastResult == -3) {
            g_card_manager.error = 8;
        } else if (g_card_manager.lastResult == -2) {
            g_card_manager.error = 7;
        }
        break;
    case 3:
        if (g_card_manager.lastResult == 0) {
            g_card_manager.fd = -1;
        } else if (g_card_manager.lastResult < -10) {
            g_card_manager.error = 10;
        } else if (g_card_manager.lastResult == -4) {
            g_card_manager.error = 6;
        } else if (g_card_manager.lastResult == -2) {
            g_card_manager.error = 7;
        }
        break;
    case 6:
        if (g_card_manager.lastResult < -10) {
            g_card_manager.error = 10;
        } else if (g_card_manager.lastResult == -8) {
            g_card_manager.error = 3;
        } else if (g_card_manager.lastResult == -4) {
            g_card_manager.error = 6;
        } else if (g_card_manager.lastResult == -3) {
            g_card_manager.error = 8;
        } else if (g_card_manager.lastResult == -2) {
            g_card_manager.error = 7;
        }
        break;
    case 5:
        if (g_card_manager.lastResult < -10) {
            g_card_manager.error = 10;
        } else if (g_card_manager.lastResult == -4) {
            g_card_manager.error = 6;
        } else if (g_card_manager.lastResult == -3) {
            g_card_manager.error = 5;
        } else if (g_card_manager.lastResult == -2) {
            g_card_manager.error = 7;
        }
        break;
    case 15:
        if (g_card_manager.lastResult < -10) {
            g_card_manager.error = 10;
        } else if (g_card_manager.lastResult == -4) {
            g_card_manager.error = 6;
        } else if (g_card_manager.lastResult == -5) {
            g_card_manager.error = 6;
        } else if (g_card_manager.lastResult == -2) {
            g_card_manager.error = 7;
        }
        break;
    case 0:
    case 4:
    case 7:
    case 8:
    case 20:
        break;
    }
    return g_card_manager.error == 0 ? 1 : -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_poll_sync);
#endif

/* Runs one step of the command at the head of the queue (g_card_commands holds the handlers):
 * 2 pops it, 1 advances its step, -2 retries up to 60 times (then error 11), -1 stops the
 * manager (error 10 retries up to 7 times) and closes an open file. With the queue empty it
 * queues a card check (command 2) while a port is selected. */
void card_update(void) {
    s32 result;

    switch (g_card_manager.state) {
    case 0:
        if (g_card_manager.count == 0) {
            if (g_card_manager.port >= 0) {
                card_queue(2, 0);
            }
            break;
        }
        if (g_card_manager.step == 0) {
            result = mcSync(1, &g_card_manager.lastCmd, &g_card_manager.lastResult);
            if (result == 0) {
                break;
            }
        }
        switch (g_card_commands[g_card_manager.cmds[g_card_manager.head]]()) {
        case 2:
            g_card_manager.count--;
            g_card_manager.head++;
            if (g_card_manager.head >= 32) {
                g_card_manager.head = 0;
            }
            g_card_manager.step = 0;
            break;
        case 1:
            g_card_manager.step++;
            break;
        case 0:
            break;
        case -2:
            if (g_card_manager.retry0 < 60) {
                g_card_manager.retry0++;
                g_card_manager.step = 0;
                break;
            }
            g_card_manager.error = 11;
            /* fall through */
        case -1:
            if (g_card_manager.error == 10 && g_card_manager.retry1 < 7) {
                g_card_manager.retry1++;
                g_card_manager.step = 0;
                g_card_manager.error = 0;
                break;
            }
            card_queue_clear();
            g_card_manager.state++;
            if (g_card_manager.fd >= 0) {
                mcClose(g_card_manager.fd);
                mcSync(0, NULL, &result);
            }
            break;
        }
        break;
    case 1:
        if (g_card_manager.error == 0) {
            g_card_manager.state--;
        }
        break;
    }
}

/* Command 0: select the port given as the command's argument. */
s32 card_cmd_select_port(void) {
    g_card_manager.port = g_card_manager.args[g_card_manager.head];
    g_card_manager.slot = 0;
    return 2;
}

/* Command 1: no port. */
s32 card_cmd_clear_port(void) {
    g_card_manager.port = -1;
    g_card_manager.slot = 0;
    return 2;
}

/* Command 2: read the card's type, free space and format. */
#ifdef NON_MATCHING
s32 card_cmd_get_info(void) {
    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        return mcGetInfo(g_card_manager.port, g_card_manager.slot, &g_card_manager.type[g_card_manager.port],
                         &g_card_manager.free[g_card_manager.port], &g_card_manager.format[g_card_manager.port]) != 0
                   ? -2
                   : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_get_info);
#endif

/* Formats the card in the selected port and slot (mcFormat), then waits for it through
 * card_poll_sync. Returns 2 at once when no port is selected, -2 when mcFormat fails. */
#ifdef NON_MATCHING
s32 card_cmd_format(void) {
    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        return mcFormat(g_card_manager.port, g_card_manager.slot) != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_format);
#endif

/* Unformats the card, waiting for the result. */
#ifdef NON_MATCHING
s32 card_cmd_unformat(void) {
    s32 result;

    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        result = mcUnformat(g_card_manager.port, g_card_manager.slot);
        mcSync(0, NULL, &result);
        return result != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_unformat);
#endif

#ifdef NON_MATCHING
/* Command 5: writes the save image to /BASLUS-20940/BASLUS-20940. */
s32 card_cmd_write_save(void) {
    char path[64] = {0};
    s32 len;

    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        len = strlen("/BASLUS-20940");
        strcpy(path, "/BASLUS-20940/");
        strcpy(path + len + 1, "BASLUS-20940");
        return mcOpen(g_card_manager.port, g_card_manager.slot, path, 0x203) != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return mcWrite(g_card_manager.fd, &g_save_image, sizeof(SaveImage)) != 0 ? -2 : 1;
    case 3:
        return card_poll_sync();
    case 4:
        return mcClose(g_card_manager.fd) != 0 ? -2 : 1;
    case 5:
        return card_poll_sync();
    case 6:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_write_save);
#endif

#ifdef NON_MATCHING
/* Command 6: reads the save image back and checks its sum (error 2 when it is wrong). */
s32 card_cmd_read_save(void) {
    char path[64] = {0};
    s32 len;

    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        len = strlen("/BASLUS-20940");
        strcpy(path, "/BASLUS-20940/");
        strcpy(path + len + 1, "BASLUS-20940");
        return mcOpen(g_card_manager.port, g_card_manager.slot, path, 3) != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        g_save_image.sum.sum = 0x9999;
        D_00509932 = 0x9999;
        return mcRead(g_card_manager.fd, &g_save_image, sizeof(SaveImage)) != 0 ? -2 : 1;
    case 3:
        return card_poll_sync();
    case 4:
        return mcClose(g_card_manager.fd) != 0 ? -2 : 1;
    case 5:
        return card_poll_sync();
    case 6:
        if (!card_sum_check(&g_save_image.sum, (u16 *)&g_save_image, sizeof(SaveImage))) {
            g_card_manager.error = 2;
            return -1;
        }
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_read_save);
#endif

#ifdef NON_MATCHING
/* Command 7: creates /BASLUS-20940, writes icon.sys (the sceMcIconSys at g_card_icon_sys, title
 * "ＹｕＧｉＯｈ！ＣＡＰＳＵＬＥＭＯＮＳＴＥＲ　ＣＯＬＩＳＥＵＭ" in Shift-JIS), then the three icon files
 * named at g_card_icon_names from the pack file_load_take returns: each pack entry holds a word
 * offset to its data and the next entry's offset ends it. */
s32 card_cmd_create(void) {
    char path[64] = {0};
    s32 len;
    u8 *p;
    u32 start;

    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        g_card_icon_index = 0;
        g_card_icon_pack = file_load_take(g_card_manager.args[g_card_manager.head]);
        return mcMkDir(g_card_manager.port, g_card_manager.slot, "/BASLUS-20940") != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        strcpy(path, "/BASLUS-20940/icon.sys");
        return mcOpen(g_card_manager.port, g_card_manager.slot, path, 0x203) != 0 ? -2 : 1;
    case 3:
        return card_poll_sync();
    case 4:
        memset(g_card_icon_sys, 0, 0x3C4);
        strcpy(g_card_icon_sys, "PS2D");
        strcpy(D_0050A540, "\x82\x78\x82\x95\x82\x66\x82\x89\x82\x6E\x82\x88\x81\x49\x82\x62\x82\x60"
                           "\x82\x6F\x82\x72\x82\x74\x82\x6B\x82\x64\x82\x6C\x82\x6E\x82\x6D\x82\x72"
                           "\x82\x73\x82\x64\x82\x71\x81\x40\x82\x62\x82\x6E\x82\x6B\x82\x68\x82\x72"
                           "\x82\x64\x82\x74\x82\x6C");
        D_0050A486 = 0x1C;
        D_0050A48C = 0x60;
        memcpy(D_0050A490, g_card_icon_bg_colors, sizeof(D_0050A490));
        memcpy(D_0050A4D0, g_card_icon_light_dirs, sizeof(D_0050A4D0));
        memcpy(D_0050A500, g_card_icon_light_colors, sizeof(D_0050A500));
        memcpy(D_0050A530, g_card_icon_ambient, sizeof(D_0050A530));
        strcpy(D_0050A584, g_card_icon_names[0]);
        strcpy(D_0050A5C4, g_card_icon_names[1]);
        strcpy(D_0050A604, g_card_icon_names[2]);
        return mcWrite(g_card_manager.fd, g_card_icon_sys, 0x3C4) != 0 ? -2 : 1;
    case 5:
        return card_poll_sync();
    case 6:
        return mcClose(g_card_manager.fd) != 0 ? -2 : 1;
    case 7:
        return card_poll_sync();
    case 8:
        len = strlen("/BASLUS-20940");
        strcpy(path, "/BASLUS-20940/");
        strcpy(path + len + 1, g_card_icon_names[g_card_icon_index]);
        return mcOpen(g_card_manager.port, g_card_manager.slot, path, 0x203) != 0 ? -2 : 1;
    case 9:
        return card_poll_sync();
    case 10:
        p = g_card_icon_pack;
        start = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
        return mcWrite(g_card_manager.fd, p + start,
                       (p[4] | (p[5] << 8) | (p[6] << 16) | (p[7] << 24)) - start + 4) != 0
                   ? -2
                   : 1;
    case 11:
        return card_poll_sync();
    case 12:
        return mcClose(g_card_manager.fd) != 0 ? -2 : 1;
    case 13:
        return card_poll_sync();
    case 14:
        if (++g_card_icon_index < 3) {
            g_card_manager.step -= 6;
            g_card_icon_pack += 4;
            return 0;
        }
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_create);
#endif

#ifdef NON_MATCHING
/* Command 8: reads card file <arg / 3> into g_card_buffer and checks its sum (error 2). */
s32 card_cmd_read_file(void) {
    char path[64] = {0};

    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        sprintf(path, "%s/file%d", "/BASLUS-20940", g_card_manager.args[g_card_manager.head] / 3);
        g_card_buffer->sum.sum = 0x9999;
        g_card_buffer->sum.check = 0x9999;
        g_card_buffer->records[0].vars.round = 0xFF;
        g_card_buffer->records[1].vars.round = 0xFF;
        g_card_buffer->records[2].vars.round = 0xFF;
        return mcOpen(g_card_manager.port, g_card_manager.slot, path, 3) != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return mcRead(g_card_manager.fd, g_card_buffer, sizeof(CardFile)) != 0 ? -2 : 1;
    case 3:
        return card_poll_sync();
    case 4:
        return mcClose(g_card_manager.fd) != 0 ? -2 : 1;
    case 5:
        return card_poll_sync();
    case 6:
        if (!card_sum_check(&g_card_buffer->sum, (u16 *)g_card_buffer, sizeof(CardFile))) {
            g_card_manager.error = 2;
            return -1;
        }
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_read_file);
#endif

#ifdef NON_MATCHING
/* Command 9: writes g_card_buffer to card file <arg / 3>. */
s32 card_cmd_write_file(void) {
    char path[64] = {0};

    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        sprintf(path, "%s/file%d", "/BASLUS-20940", g_card_manager.args[g_card_manager.head] / 3);
        return mcOpen(g_card_manager.port, g_card_manager.slot, path, 0x203) != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return mcWrite(g_card_manager.fd, g_card_buffer, sizeof(CardFile)) != 0 ? -2 : 1;
    case 3:
        return card_poll_sync();
    case 4:
        return mcClose(g_card_manager.fd) != 0 ? -2 : 1;
    case 5:
        return card_poll_sync();
    case 6:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_write_file);
#endif

#ifdef NON_MATCHING
/* Command 10: reads g_card_manager.size bytes of the file named at g_card_manager.fileName into g_card_manager.data. */
s32 card_cmd_read_named(void) {
    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        return mcOpen(g_card_manager.port, g_card_manager.slot, g_card_manager.fileName, 3) != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return mcRead(g_card_manager.fd, g_card_manager.data, g_card_manager.size) != 0 ? -2 : 1;
    case 3:
        return card_poll_sync();
    case 4:
        return mcClose(g_card_manager.fd) != 0 ? -2 : 1;
    case 5:
        return card_poll_sync();
    case 6:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_read_named);
#endif

#ifdef NON_MATCHING
/* Command 11: writes g_card_manager.size bytes at g_card_manager.data to the file named at g_card_manager.fileName. */
s32 card_cmd_write_named(void) {
    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        return mcOpen(g_card_manager.port, g_card_manager.slot, g_card_manager.fileName, 0x203) != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return mcWrite(g_card_manager.fd, g_card_manager.data, g_card_manager.size) != 0 ? -2 : 1;
    case 3:
        return card_poll_sync();
    case 4:
        return mcClose(g_card_manager.fd) != 0 ? -2 : 1;
    case 5:
        return card_poll_sync();
    case 6:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_write_named);
#endif

#ifdef NON_MATCHING
/* Command 12: deletes card file <arg / 3>. */
s32 card_cmd_delete_file(void) {
    char path[64] = {0};

    switch (g_card_manager.step) {
    case 0:
        if (g_card_manager.port < 0) {
            return 2;
        }
        sprintf(path, "%s/file%d", "/BASLUS-20940", g_card_manager.args[g_card_manager.head] / 3);
        return mcDelete(g_card_manager.port, g_card_manager.slot, path) != 0 ? -2 : 1;
    case 1:
        return card_poll_sync();
    case 2:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_cmd_delete_file);
#endif

/* Resets the 27 save entries and the save image's checksum. */
void card_save_reset(void) {
    s32 i;

    for (i = 0; i < 27; i++) {
        SaveEntry *entry = &g_save_image.entries[i];

        entry->status = 0;
        entry->unk00 = 0;
        entry->unk04 = 1;
        entry->round = 0xFF;
        entry->unk09 = 1;
        entry->unk0A = 1;
        entry->unk0B[0] = 0;
        entry->unk0B[1] = 0;
        entry->unk0B[2] = 0;
        entry->unk0B[3] = 0;
        entry->unk0B[4] = 0;
        entry->unk0B[5] = 0;
        entry->unk0B[6] = 0;
        entry->unk0B[7] = 0;
        entry->unk0B[8] = 0;
        entry->unk0B[9] = 0;
        entry->unk0B[10] = 0;
        entry->unk0B[11] = 0;
        entry->unk0B[12] = 0;
        entry->unk18 = 0x1F;
        entry->unk40 = 0;
        entry->unk41 = 0;
        entry->unk48 = 0;
    }
    card_sum_write((SaveChecksum *)&g_save_image, (u16 *)&g_save_image, sizeof(SaveImage));
}

/* Returns the game clock D_00493380; script_op_card_save_battle stores it in the battle state's 0x158 word
 * (vars.unk158) as the save's time stamp. */
s64 card_save_time(void) {
    return D_00493380;
}

/* Writes the 16-bit sum of `size` bytes at `data`, and its complement. */
#ifdef NON_MATCHING
void card_sum_write(SaveChecksum *sum, u16 *data, s32 size) {
    u16 total;
    s32 i;

    sum->sum = 0;
    sum->check = 0xFFFF;
    total = 0;
    for (i = 0; i < size / 2; i++) {
        total += *data++;
    }
    sum->sum = total;
    sum->check = (s16)total ^ 0xFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_sum_write);
#endif

/* The play-time clock lives in the battle state: 0x182 is its state (0 stopped, 1 running, 2 full
 * at 99:59:59), 0x183-0x185 the hours, minutes and seconds, which game_frame advances every 30
 * frames while the state is 1 and script_op_card_save_battle copies to the save entry's bytes 0x0B-0x0D.
 * This one sets the clock to zero and stops it. */
void card_play_time_reset(void) {
    g_battle_state.vars.playTimeState = 0;
    g_battle_state.vars.playHours = 0;
    g_battle_state.vars.playMinutes = 0;
    g_battle_state.vars.playSeconds = 0;
}

/* Starts the play-time clock unless it is already full. */
void card_play_time_start(void) {
    if (g_battle_state.vars.playTimeState < 2) {
        g_battle_state.vars.playTimeState = 1;
    }
}

/* Stops the play-time clock unless it is already full. */
void card_play_time_stop(void) {
    if (g_battle_state.vars.playTimeState < 2) {
        g_battle_state.vars.playTimeState = 0;
    }
}

/* The status script_op_card_save_battle and script_op_card_scan_files store in a save entry's byte 0x06 for a card record;
 * this build always returns 1 (perhaps a stubbed validity check). */
s32 card_record_status(BattleState *record) {
    return 1;
}

/* Queues card command `cmd` with its argument; 0 when the queue is full. */
s32 card_queue(s32 cmd, s32 arg) {
    if (g_card_manager.count >= 32) {
        return 0;
    }
    g_card_manager.cmds[g_card_manager.tail] = cmd;
    g_card_manager.args[g_card_manager.tail] = arg;
    g_card_manager.count++;
    g_card_manager.tail++;
    if (g_card_manager.tail >= 32) {
        g_card_manager.tail = 0;
    }
    return 1;
}

/* 1 when the queue is empty or the manager has stopped. */
s32 card_is_idle(void) {
    if (g_card_manager.count == 0 || g_card_manager.state == 1) {
        return 1;
    }
    return 0;
}

/* Empties the command queue and clears the error and both retry counters, before the card opcodes
 * queue a new sequence. */
void card_reset(void) {
    card_queue_clear();
    g_card_manager.error = 0;
    g_card_manager.retry0 = 0;
    g_card_manager.retry1 = 0;
}

/* 1 when the sum header matches the `size` bytes at `data`. */
#ifdef NON_MATCHING
s32 card_sum_check(SaveChecksum *sum, u16 *data, s32 size) {
    u16 total;
    s32 i;

    total = 0;
    for (i = 0; i < size / 2; i++) {
        total += *data++;
    }
    return sum->sum == total && sum->check == (total ^ 0xFFFF);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D3290", card_sum_check);
#endif

/* Empties the command queue (count, step, tail and head to 0). */
void card_queue_clear(void) {
    g_card_manager.count = 0;
    g_card_manager.step = 0;
    g_card_manager.tail = 0;
    g_card_manager.head = 0;
}
