/* game_300F70: the handlers of the queued sound commands (waits, song and voice-set volume, song
 * start/pause/stop) and positional sound helpers; the script texts attached to 2D layer units
 * (g_layer2d_texts); and the battle manager g_battle_mgr with its 0x1470-byte screen objects (create,
 * delete, show, move, fade, scale, layer, message text, edges). */
#include "common.h"
#include "alchemy/igMemoryPool.h"
#include "game/sound.h"
#include <string.h>
#include "game/layer2d.h"
#include "game/message.h"
#include "game/battle.h"
#include "game/stage.h"
extern "C" void anim_stop_in_range(void *value, void *anim);
extern "C" void anim_start(u32 value, s32 offset, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);
typedef struct UnkSlots1400 {
    /* 0x0000 */ char padSlots1400[0x1400];
    /* 0x1400 */ void *slots[1];
} UnkSlots1400;
typedef struct UnkFlags30 {
    /* 0x00 */ char padFlags30[0x30];
    /* 0x30 */ u32 flags;
} UnkFlags30;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* 16-byte entries of the table at 0x4FDBD0 (64 of them). */
typedef struct Layer2DText {
    /* 0x0 */ u16 id;
    /* 0x2 */ u16 flags; /* bit 0: in use; bit 1: set by layer2d_text_set_active when its flag is 0 */
    /* 0x4 */ char pad4[8];
    /* 0xC */ u8 *text; /* set by layer2d_text_attach (a script string, line2d_intersect unit) */
} Layer2DText;

extern "C" {

extern u8 D_0049D6BA;
extern Layer2DText g_layer2d_texts[64];
extern BattleMgr *g_battle_mgr;

void xform_scale_to(void *item, igVec4f *scale, s32 time, s32 mode);
void xform_move_x_to(void *item, s32 time, s32 mode, f32 target);
void xform_move_y_to(void *item, s32 time, s32 mode, f32 target);
void anim_set_callback(void *value, void (*callback)(void *, void *), void *arg);
s32 snd_cmd_wait_song_ramp(void);
s32 snd_cmd_wait_voice_set_ramp(void);
Layer2DText *layer2d_text_alloc(void);
Layer2DText *layer2d_text_find(s32 id);
void layer2d_text_set_active(s32 id, s32 show);
BattleMgr *battle_mgr_init(BattleMgr *mgr);
BattleMgr *battle_mgr_delete(BattleMgr *mgr, s16 flags);
void battle_obj_remove(BattleMgr *mgr, s32 n);
BattleObj *battle_obj_init(BattleObj *obj, s32 msgNum);
BattleObj *battle_obj_delete(BattleObj *obj, s16 flags);
void battle_obj_set_layer(BattleObj *owner, s32 layer);
void battle_obj_free_units(BattleObj *obj);
IntList *__dt__7IntListFv(void *p, s32 flags);
void battle_obj_show(BattleObj *obj, u8 a);
void battle_obj_update(BattleObj *obj);
void battle_mgr_update_turn(void);
void battle_side_script_update(void *arg);
/* u16 `n` here: the original's declarations of msg_get disagreed (game_30A050 defines it with s32; game/message.h). */
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);

}

/* Known difference 1 (docs/compiler-id.md): the game compares the u8 with slti, as 2.3.3
   promotes it; 2.3 gives sltiu. An s32 local would copy the difference into the source
   (refused). */
extern "C" void snd_cmd_wait_ramp(void) {
    if (D_0049D6BA < 0x80) {
        snd_cmd_wait_voice_set_ramp();
    } else {
        snd_cmd_wait_song_ramp();
    }
}

/* Sound command kind 0x08 (entry 8 of g_snd_cmd_handlers, queued by script_op_sound_play for
 * banks below 0x80): loads entry `id` (low halfword of the command word) of archive 0x1E into
 * slot `slot` (byte 2) and uploads it to the IOP, one step per call through the state D_0049BE94
 * (jtbl_00441690); returns 1.
 * - 0: when the slot holds a file (g_sound_channels[slot] not 0xFFFF), stops the sound effects of
 *   g_snd's eight entries that belong to it (RPC 0x01140000, as snd_sound_stop), then
 *   snd_channel_stop and snd_channel_free on the slot; falls into 1.
 * - 1: starts the file load (file_load_start(0, 0x1E, id), handle D_0049BE98).
 * - 2: once loaded (file_load_done, file_load_take into D_004FDA80) turns the file's leading
 *   offset words into pointers up to a zero word, frees the 0x50000-byte g_snd_buffer, and
 *   allocates an IOP block for words 1..2 (at most 0x10000 bytes, SifAllocIopHeap); when that
 *   fails it frees the file, takes g_snd_buffer back and drops the command from the ring,
 *   else it queues the upload 0x04110001 to D_00441470[slot] (snd_load_queue_add).
 * - 3: waits for g_snd_load_count to reach 0 and frees that block.
 * - 4: queues words 0..1 (0x04100001, block kept in D_0049C034[slot]) and the body from word 2
 *   (command 1, block kept in D_0049C05C[D_004414F0[slot]]), and stores each sound's IOP address
 *   in g_snd's table at 0x4DC.
 * - 5: when the uploads are done, records `id` in g_sound_channels[slot], frees the file, takes
 *   g_snd_buffer back and drops the command.
 * Whether the IOP plays anything once the bank is in is not read; nothing here starts a sound. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_bank_load);

/* Sound command kind 0x09 (banks from 0x80): the twin of snd_cmd_bank_load on the second buffer set
 * (D_004FDAA8..D_004FDAC8, jtbl_004416B0), uploading with 0x04170001 and 0x04160001 for driver
 * channel slot + 6 and without the per-sound address table. script_op_sound_play queues it for
 * banks 0x80-0xFF with bank & 0x7F in byte 2; what the second set of banks holds is not read. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_bank_load_high);

/* An empty entry of the sound command table g_snd_cmd_handlers: returns 1 (snd_queue_dispatch ignores it)
 * and leaves the command at the ring's read pointer, so a command of this kind would hold the queue. */
extern "C" s32 snd_cmd_nop_416350_10(void) {
    return 1;
}

/* An empty entry of the sound command table g_snd_cmd_handlers: returns 1 (snd_queue_dispatch ignores it)
 * and leaves the command at the ring's read pointer, so a command of this kind would hold the queue. */
extern "C" s32 snd_cmd_nop_416350_11(void) {
    return 1;
}

/* Sound command kind 0x0C, a voice (speech; id in the low halfword), in steps at D_0049BE94:
 * - 0: waits while the driver says a voice is playing (RPC 0x011B0000, as snd_voice_is_playing);
 *   drops the command when the voices were cancelled (D_0049D6AC) or the id has no file record
 *   (file_record_exists), else allocates a 0x50000-byte buffer (mem_alloc_zeroed, kept in
 *   D_0049D69C) and starts reading the record into it (file_record_load);
 * - 1: once read, queues it for the IOP (snd_load_queue_add with 0x041C0001) and keeps two timers
 *   from its size (D_0049D6B0, D_0049D6B4);
 * - 2: when the upload queue is empty and the driver's reply has bit 1 clear, frees the buffer and
 *   with D_0049D6A8 set sends RPC 0x041A0000 (0x3264, 0xC99), then drops the command.
 * A cancel at step 1 frees the buffer and drops the command. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_voice_play);

/* An empty entry of the sound command table g_snd_cmd_handlers: returns 1 (snd_queue_dispatch ignores it)
 * and leaves the command at the ring's read pointer, so a command of this kind would hold the queue. */
extern "C" s32 snd_cmd_nop_416350_13(void) {
    return 1;
}

/* An empty entry of the sound command table g_snd_cmd_handlers: returns 1 (snd_queue_dispatch ignores it)
 * and leaves the command at the ring's read pointer, so a command of this kind would hold the queue. */
extern "C" s32 snd_cmd_nop_416350_14(void) {
    return 1;
}

extern "C" s32 sceSifCheckStatRpc(void *client);
extern "C" s32 sceSifCallRpc(void *client, u32 cmd, s32 mode, void *send, s32 sendSize, void *recv,
                             s32 recvSize, void *done, void *arg);
/* Counts the queue's delay (D_0049BD84, reloaded from g_snd_queue_current) down and drops the command at
 * the ring's read pointer when it runs out; with no delay set, drops it at once. */
extern "C" s32 snd_cmd_wait(void) {
    extern u16 g_snd_queue_current;
    extern u16 D_0049BD84;
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];

    if (g_snd_queue_current != 0) {
        if (D_0049BD84 == 0) {
            D_0049BD84 = g_snd_queue_current;
        }
        D_0049BD84--;
        if (D_0049BD84 == 0) {
            D_0049BE94 = 0;
            if (g_snd_queue_count != 0) {
                g_snd_queue_read++;
                if (g_snd_queue_read == (s32 *)&g_snd_queue_current) {
                    g_snd_queue_read = g_snd_queue;
                }
                g_snd_queue_count--;
            }
        }
    } else {
        D_0049BE94 = 0;
        if (g_snd_queue_count != 0) {
            g_snd_queue_read++;
            if (g_snd_queue_read == (s32 *)&g_snd_queue_current) {
                g_snd_queue_read = g_snd_queue;
            }
            g_snd_queue_count--;
        }
    }
    return 1;
}

extern "C" s32 snd_cmd_voice_song(void);
extern "C" s32 snd_channel_free(s32 channel);

/* Sets the volume level D_004FDAD4 from g_snd_queue_current (at most 0x7F), sends it and the stereo flag
 * (bit 0 of g_settings) to the sound driver, and drops the queued command. */
extern "C" s32 snd_cmd_song_volume(void) {
    extern u8 g_snd_queue_current;
    extern s16 D_0049BF3C;
    extern s32 D_004FDAD0;
    extern s32 D_004FDAD4;
    extern u8 g_settings;
    extern s32 g_snd_rpc_buffer;
    extern char g_snd_rpc_client[];
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];
    s32 stereo;

    D_0049BF3C = g_snd_queue_current;
    if (D_0049BF3C > 0x7F) {
        D_0049BF3C = 0x7F;
    }
    D_004FDAD4 = D_0049BF3C;
    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
    }
    sceSifCallRpc(g_snd_rpc_client, 0x04080000, 0, (void *)&D_004FDAD0, 0x40, (void *)&g_snd_rpc_buffer, 0x40,
                  NULL, NULL);
    stereo = g_settings & 1;
    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
    }
    g_snd_rpc_buffer = stereo;
    sceSifCallRpc(g_snd_rpc_client, 0x011E0000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer, 0x40,
                  NULL, NULL);
    D_0049BE94 = 0;
    if (g_snd_queue_count != 0) {
        g_snd_queue_read++;
        if (g_snd_queue_read == (s32 *)&g_snd_queue_current) {
            g_snd_queue_read = g_snd_queue;
        }
        g_snd_queue_count--;
    }
    return 1;
}

/* Runs the queued song command in byte 1 of the command word g_snd_queue_current: 0 and 1 (stereo bit
 * off and on) are passed to snd_cmd_voice_song, the kind 0x15 handler, which sets the stereo bit and
 * the voice song's SPU2 volumes and drops the command itself; 2 toggles the song state g_snd_driver_song_status between 0x81 and 0x84 (driver commands
 * 0x0106 and 0x0105); 4 sends 0x0107, calls snd_channel_free(0x80) and sets the state to 0x85. All
 * but 0 and 1 then drop the command. */
extern "C" s32 snd_cmd_song(void) {
    extern u32 g_snd_queue_current;
    extern u16 g_snd_driver_song_status;
    extern s32 g_snd_rpc_buffer;
    extern char g_snd_rpc_client[];
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];

    switch ((u8)(g_snd_queue_current >> 8)) {
    case 0:
        return snd_cmd_voice_song();
    case 1:
        return snd_cmd_voice_song();
    case 2:
        if (g_snd_driver_song_status == 0x81) {
            g_snd_driver_song_status = 0x84;
            while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
            }
            g_snd_rpc_buffer = 0;
            sceSifCallRpc(g_snd_rpc_client, 0x01060000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer,
                          0x40, NULL, NULL);
        } else if (g_snd_driver_song_status == 0x84) {
            g_snd_driver_song_status = 0x81;
            while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
            }
            g_snd_rpc_buffer = 0;
            sceSifCallRpc(g_snd_rpc_client, 0x01050000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer,
                          0x40, NULL, NULL);
        }
        break;
    case 3:
        break;
    case 4:
        while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
        }
        g_snd_rpc_buffer = 0;
        sceSifCallRpc(g_snd_rpc_client, 0x01070000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer,
                      0x40, NULL, NULL);
        snd_channel_free(0x80);
        g_snd_driver_song_status = 0x85;
        break;
    }
    D_0049BE94 = 0;
    if (g_snd_queue_count != 0) {
        g_snd_queue_read++;
        if (g_snd_queue_read == (s32 *)&g_snd_queue_current) {
            g_snd_queue_read = g_snd_queue;
        }
        g_snd_queue_count--;
    }
    return 1;
}

/* Sound command kind 0x12: starts a volume ramp of the driver song g_snd_driver_song from the
 * command word (bits 0-6 the target level, bit 7 kept at 0x0C, bits 8-23 the frames), by status.
 * - 0x81 (playing): sets time, target and 0x0C and the status to 0x82 (up) or 0x83 (down, when the
 *   target is below the level); snd_driver_song_ramp_up/_down run it, and a ramp down to 0 with
 *   bit 7 clear stops the song.
 * - 0x82/0x83 (ramping): keeps the command at the ring's read pointer until the ramp ends.
 * - 0x85 (stopped): sends level 0 (RPC 0x04080000), stops it again (RPC 0x01070000,
 *   snd_channel_free(0x80)) and keeps status 0x85.
 * - 0x80/0x84 or after the cases above: clears the step D_0049BE94 and drops the command. Returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_driver_song_ramp);

#ifdef NON_MATCHING
/* Drops the command at the read pointer of the queue ring (g_snd_queue-g_snd_queue_current) unless the
 * song g_snd_driver_song_status is 0x83 or 0x82. */
extern "C" s32 snd_cmd_wait_song_ramp(void) {
    extern u16 g_snd_driver_song_status;
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];
    extern u8 g_snd_queue_current;

    if (g_snd_driver_song_status != 0x83 && g_snd_driver_song_status != 0x82) {
        D_0049BE94 = 0;
        if (g_snd_queue_count != 0) {
            g_snd_queue_read++;
            if (g_snd_queue_read == (s32 *)&g_snd_queue_current) {
                g_snd_queue_read = g_snd_queue;
            }
            g_snd_queue_count--;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_wait_song_ramp);
#endif

extern "C" {
s32 sceSdRemote(s32 arg, s32 command, ...);
}
#ifdef NON_MATCHING
/* Queue command: sets the song's volume to g_snd_queue_current (at most 0x7F) on its two voices, both
 * sides each at full scale when bit 0 of g_settings is set (left voice left only, right voice
 * right only), else half on all four, then drops the command at the ring's read pointer. */
extern "C" s32 snd_cmd_voice_set_volume(void) {
    extern SndSong *g_snd_voice_song;
    extern u8 g_settings;
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];
    extern u8 g_snd_queue_current;
    SndSong *song;

    g_snd_voice_song->cur = g_snd_queue_current;
    if (g_snd_voice_song->cur > 0x7F) {
        g_snd_voice_song->cur = 0x7F;
    }
    sceSdRemote(1, 0x8010, g_snd_voice_song->core | (g_snd_voice_song->voiceL << 1) | 0x200, 0xEB3);
    sceSdRemote(1, 0x8010, g_snd_voice_song->core | (g_snd_voice_song->voiceR << 1) | 0x200, 0xEB3);
    song = g_snd_voice_song;
    if (g_settings & 1) {
        sceSdRemote(1, 0x8010, song->core | (song->voiceL << 1), song->cur * 0x3FFF / 127);
        sceSdRemote(1, 0x8010, song->core | (song->voiceL << 1) | 0x100, 0);
        sceSdRemote(1, 0x8010, song->core | (song->voiceR << 1), 0);
        sceSdRemote(1, 0x8010, song->core | (song->voiceR << 1) | 0x100, song->cur * 0x3FFF / 127);
    } else {
        sceSdRemote(1, 0x8010, song->core | (song->voiceL << 1), song->cur * 0x3FFF / 127 >> 1);
        sceSdRemote(1, 0x8010, song->core | (song->voiceL << 1) | 0x100, song->cur * 0x3FFF / 127 >> 1);
        sceSdRemote(1, 0x8010, song->core | (song->voiceR << 1), song->cur * 0x3FFF / 127 >> 1);
        sceSdRemote(1, 0x8010, song->core | (song->voiceR << 1) | 0x100, song->cur * 0x3FFF / 127 >> 1);
    }
    D_0049BE94 = 0;
    if (g_snd_queue_count != 0) {
        g_snd_queue_read++;
        if (g_snd_queue_read == (s32 *)&g_snd_queue_current) {
            g_snd_queue_read = g_snd_queue;
        }
        g_snd_queue_count--;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_voice_set_volume);
#endif

/* Sound command kind 0x15: snd_cmd_song's counterpart for the current voice song g_snd_voice_song,
 * by byte 1 of the command word.
 * - 0: stereo bit off (RPC 0x011E0000 with 0) and the four SPU2 voice volumes of its left
 *   and right voices at half its volume (sceSdRemote);
 * - 1: stereo bit on (0x011E0000 with 1), the left voice's left volume and the right voice's right
 *   volume at its volume, the other two at 0;
 * - 2: toggles its status between 0x81 and 0x84 with RPC 0x04200000 (its index in the voice song
 *   records sent in D_004FDB70);
 * - 4: stops it as snd_voice_song_stop does (RPC 0x040F0000, the four IOP blocks at 0x28 freed,
 *   status 0x80) and sets the status to 0x85.
 * Any other value does nothing. In every case it then clears the step D_0049BE94 and drops the
 * command from the ring. snd_cmd_song (the driver song's handler) passes its stereo commands 0 and 1
 * here, and snd_cmd_loaded_song calls it for a voice song group. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_voice_song);

/* Sound command kind 0x16: snd_cmd_driver_song_ramp for the current voice song g_snd_voice_song, by its status.
 * - 0x81: sets time, target and 0x0C from the command word and the status to 0x83 (down) or 0x82
 *   (up; then D_0049D6BA takes the song's group byte), for snd_voice_song_ramp_up/_down.
 * - 0x82/0x83: keeps the command queued until the ramp ends.
 * - 0x85: sends level 0 (RPC 0x04080000) and stops it as snd_voice_song_stop does (RPC 0x040F0000,
 *   the four IOP blocks at 0x28 freed), status 0x85.
 * - 0x80/0x84 or after the cases above: clears the step D_0049BE94 and drops the command. Returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_voice_song_ramp);

#ifdef NON_MATCHING
/* snd_cmd_wait_song_ramp for the current volume (g_snd_voice_song): drops the queued command unless its
 * status is 0x83 or 0x82. */
extern "C" s32 snd_cmd_wait_voice_set_ramp(void) {
    extern SndSong *g_snd_voice_song;
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];
    extern u8 g_snd_queue_current;
    s32 status = g_snd_voice_song->status;

    if (status != 0x83 && status != 0x82) {
        D_0049BE94 = 0;
        if (g_snd_queue_count != 0) {
            g_snd_queue_read++;
            if (g_snd_queue_read == (s32 *)&g_snd_queue_current) {
                g_snd_queue_read = g_snd_queue;
            }
            g_snd_queue_count--;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_cmd_wait_voice_set_ramp);
#endif

/* Makes volume g_snd_queue_current (0 or 1) the current one (g_snd_voice_song) and drops the queued command. */
extern "C" s32 snd_cmd_select_voice_set(void) {
    extern SndState g_snd;
    extern SndSong *g_snd_voice_song;
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];
    extern u8 g_snd_queue_current;
    u32 i = g_snd_queue_current;

    if (i < 2) {
        g_snd_voice_song = &g_snd.voiceSongs[i];
    }
    D_0049BE94 = 0;
    if (g_snd_queue_count != 0) {
        g_snd_queue_read++;
        if (g_snd_queue_read == (s32 *)&g_snd_queue_current) {
            g_snd_queue_read = g_snd_queue;
        }
        g_snd_queue_count--;
    }
    return 1;
}

/* Adds a positional sound emitter for script_op_sound_emitter_add: takes the first free slot (id -1) of the
 * 128 0x20-byte slots at g_snd + 0xA9C and stores the position (w set to 1.0), the sound id, two bytes
 * and two floats (the script's near and far range), then clears the slot's bit at g_snd + 0x1A9C. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_emitter_add);

/* Removes the emitters of snd_emitter_add that hold sound id (all of them when id is -1): stops each
 * one's channel (snd_channel_stop), clears its bit at g_snd + 0x1A9C and frees the slot (id -1). */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_emitter_remove);

/* Puts a sound at a world position (script_op_sound_play_at: id, position, 0, volume) into the list
 * g_snd_positional (0x20-byte entries, g_snd_positional_count used, at most 5). When the id is already listed it returns -1
 * if that entry has flag 0x100, and otherwise overwrites it only when the entry's squared camera
 * distance times its volume is at most the new one's; a new id is appended while fewer than 5 are
 * listed. Returns the index, -1 when the old entry stays, or 5 when the list is full. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_positional_add);

/* Returns the dot product of the 3-vectors a and b. */
extern "C" f32 vec3_dot(igVec3f *a, igVec3f *b) {
    return b->x * a->x + b->y * a->y + b->z * a->z;
}

/* Stores a - b (all four components) in out and returns out. */
extern "C" igVec4f *vec4_sub(igVec4f *out, igVec4f *a, igVec4f *b) {
    f32 w = a->w - b->w;
    f32 z = a->z - b->z;
    f32 y = a->y - b->y;
    f32 x = a->x - b->x;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    return out;
}

/* The stereo pan (0-127, 64 in the middle) of a sound in direction `dir` for a listener facing
 * `facing`; snd_positional_update calls it twice. dir's y is cleared in place and the rest
 * normalised (sqrtf); with d the dot product of facing and dir, p = d to the eighth power (plus
 * d * (d + p) for a negative d; unverified) is 1 straight ahead or behind and 0 to the side; the sign of the cross
 * product's y (func_001DC880) picks the side: 64 * p, or 64 * (1 - p) + 64, clamped to 0-127.
 * A sound behind the listener (d < 0) also scales *volume, when given, by 1 + 0.2 * d. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_positional_pan);

/* Called by snd_update each frame: works on the positional sounds (g_snd_positional, g_snd_positional_count) and the
 * emitter slots of g_snd against g_camera, starting and stopping channels (snd_channel_play,
 * snd_channel_stop). Its distance and pan math is still open. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", snd_positional_update);

extern "C" void layer2d_text_update(Layer2DText *entry);
/* For every entry in use without bit 1: updates it through layer2d_text_update while its unit
 * exists, and drops it once it has no text or no unit. */
extern "C" void layer2d_texts_update(void) {
    s32 i;
    Layer2DText *entry;

    for (i = 0; i < 64; i++) {
        if (((entry = &g_layer2d_texts[i])->flags & 1) && !(entry->flags & 2)) {
            Layer2DUnit *unit = g_layer2d->units[entry->id];
            if (unit != NULL) {
                layer2d_text_update(entry);
            }
            if (entry->text == NULL || unit == NULL) {
                layer2d_text_remove(entry->id);
            }
        }
    }
}

/* Attaches text to unit id: reuses the unit's entry or takes a free one, clears it, stores the id
 * and the text and marks it in use (bit 0). Does nothing when the table is full. */
void layer2d_text_attach(s32 id, u8 *text) {
    Layer2DText *entry = layer2d_text_find(id);

    if (entry == NULL) {
        entry = layer2d_text_alloc();
        if (entry == NULL) {
            return;
        }
    }
    memset(entry, 0, sizeof(Layer2DText));
    entry->id = id;
    entry->text = text;
    entry->flags |= 1;
}

/* Clears the entry of unit id, if it has one (layer2d_unit_free calls this). */
void layer2d_text_remove(s32 id) {
    Layer2DText *entry = layer2d_text_find(id);

    if (entry != NULL) {
        memset(entry, 0, sizeof(Layer2DText));
    }
}

/* Returns the first entry of g_layer2d_texts not in use, or NULL. */
Layer2DText *layer2d_text_alloc(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        Layer2DText *entry = &g_layer2d_texts[i];
        if (!(entry->flags & 1)) {
            return entry;
        }
    }
    return NULL;
}

/* Returns the entry in use for unit id, or NULL. */
Layer2DText *layer2d_text_find(s32 id) {
    s32 i;

    for (i = 0; i < 64; i++) {
        Layer2DText *entry = &g_layer2d_texts[i];
        if ((entry->flags & 1) && entry->id == id) {
            return entry;
        }
    }
    return NULL;
}

/* Updates one text entry while its unit exists (asm, 3984 bytes; uses rand_n, g_frame_time and
 * msg_window_at_line_end; what it draws is still open). */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", layer2d_text_update);

#ifdef NON_MATCHING
/* Clears bit 1 of unit id's entry when show is set, sets it otherwise; layer2d_texts_update skips the
 * entries with bit 1, so this pauses or resumes the text. */
void layer2d_text_set_active(s32 id, s32 show) {
    Layer2DText *entry = layer2d_text_find(id);

    if (entry != NULL) {
        if (show) {
            entry->flags &= ~2;
        } else {
            entry->flags |= 2;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", layer2d_text_set_active);
#endif

/* Recreates the manager: `delete g_battle_mgr; g_battle_mgr = new BattleMgr;` written out with
 * the calls the compiler makes (operator new, the constructor, the deleting destructor). */
void battle_mgr_create(void) {
    BattleMgr *mgr;

    if (g_battle_mgr != NULL) {
        battle_mgr_delete(g_battle_mgr, 1);
        g_battle_mgr = NULL;
    }
    mgr = (BattleMgr *)operator_new(sizeof(BattleMgr));
    if (mgr != NULL) {
        mgr = battle_mgr_init(mgr);
    }
    g_battle_mgr = mgr;
}

/* Deletes the manager g_battle_mgr (deleting destructor battle_mgr_delete) and clears the pointer. */
void battle_mgr_destroy(void) {
    if (g_battle_mgr != NULL) {
        battle_mgr_delete(g_battle_mgr, 1);
        g_battle_mgr = NULL;
    }
}

/* The manager's constructor: builds the three MsgBufs at 0x250, clears the object and makes the
 * message table at 0x3884 (operator_new, msg_table_init). Returns mgr. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_mgr_init);

/* The manager's deleting destructor written out: removes the 64 sides (battle_obj_remove), deletes
 * the message table, destroys the three lists in reverse order, then frees the manager when
 * flags > 0. */
BattleMgr *battle_mgr_delete(BattleMgr *mgr, s16 flags) {
    s32 i;

    if (mgr != NULL) {
        for (i = 0; i < 64; i++) {
            battle_obj_remove(mgr, i);
        }
        if (mgr->msgs != NULL) {
            msg_table_delete(mgr->msgs, 1);
        }
        msg_buf_delete(&mgr->lists[2], -1);
        msg_buf_delete(&mgr->lists[1], -1);
        msg_buf_delete(&mgr->lists[0], -1);
        if (flags > 0) {
            ig_free(mgr);
        }
    }
    return mgr;
}

/* Creates object n: deletes the old one, makes a new one (battle_obj_init), sets its layer, and for
 * n <= 48 also opens its message window and a fresh side record. */
extern "C" BattleObj *battle_obj_create(BattleMgr *mgr, s32 n, s32 x, s32 y, s32 msgNum) {
    BattleObj *obj;

    if (mgr->objs[n] != NULL) {
        battle_obj_delete(mgr->objs[n], 1);
        mgr->objs[n] = NULL;
    }
    obj = (BattleObj *)operator_new(0x1470);
    if (obj != NULL) {
        obj = battle_obj_init(obj, msgNum);
    }
    mgr->objs[n] = obj;
    if (n >= 48) {
        battle_obj_set_layer(mgr->objs[n], 0);
    } else {
        battle_obj_set_layer(mgr->objs[n], n & 0xFF);
    }
    if (n <= 48) {
        msg_window_create(mgr->msgs, n, x, y);
        delete mgr->menus[n];
        mgr->menus[n] = new WindowMenu;
    }
    return mgr->objs[n];
}

/* Removes side n: its object (battle_obj_show, then the deleting destructor), its message
 * window and its record. */
extern "C" void battle_obj_remove(BattleMgr *mgr, s32 n) {
    if (mgr->objs[n] != NULL) {
        battle_obj_show(mgr->objs[n], 0);
        if (mgr->objs[n] != NULL) {
            battle_obj_delete(mgr->objs[n], 1);
        }
        mgr->objs[n] = NULL;
    }
    msg_window_remove(mgr->msgs, n);
    delete mgr->menus[n];
    mgr->menus[n] = NULL;
}

/* The manager's per-frame update (game_systems_update): unless flags bit 0 is set, calls
 * battle_side_script_update(g_side_sub_script) when D_00505386 is set, updates the 64 objects, the message windows
 * and battle_mgr_update_turn. */
extern "C" void battle_mgr_update(BattleMgr *mgr) {
    extern u8 g_side_sub_script[];
    extern u8 D_00505386;
    s32 i;

    if (!(mgr->flags & 1)) {
        if (D_00505386 != 0) {
            battle_side_script_update(g_side_sub_script);
        }
        for (i = 0; i < 64; i++) {
            if (mgr->objs[(u8)i] != NULL) {
                battle_obj_update(mgr->objs[(u8)i]);
            }
        }
        msg_windows_update(mgr->msgs);
        battle_mgr_update_turn();
    }
}

/* Returns obj's slot index in the manager (obj must be there). */
extern "C" s32 battle_mgr_obj_index(BattleMgr *mgr, BattleObj *obj) {
    s32 i = 0;

    while (mgr->objs[i] != obj) {
        i++;
    }
    return i;
}

/* Returns the message window of obj's slot. */
extern "C" MsgWindow *battle_mgr_get_panel(BattleMgr *mgr, BattleObj *obj) {
    s32 i = 0;

    while (mgr->objs[i] != obj) {
        i++;
    }
    return mgr->msgs->windows[i];
}

/* The object's constructor: builds its MsgBuf (0x194) and key list (0x13A8), clears it, stores
 * message number msgNum, depth 318 (0x8), colour 0xFFFFFF with alpha 0x80. Returns obj. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_init);

#ifdef NON_MATCHING
/* The deleting destructor of a manager object written out: drops its tracked animation and its
 * message window (by its index in the manager), then destroys its parts and frees it when
 * flags > 0. */
BattleObj *battle_obj_delete(BattleObj *obj, s16 flags) {
    s32 i;

    if (obj != NULL) {
        i = 0;
        while (g_battle_mgr->objs[i] != obj) {
            i++;
        }
        anim_stop_in_range(obj, obj + 1);
        msg_window_remove(g_battle_mgr->msgs, i);
        battle_obj_free_units(obj);
        __dt__7IntListFv(&obj->keys, -1);
        msg_buf_delete(&obj->text, -1);
        if (flags > 0) {
            ig_free(obj);
        }
    }
    return obj;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_delete);
#endif

#ifdef NON_MATCHING
/* Shows (on) or hides an object: sets or clears its flag bit 0, switches each of its units
 * (layer2d_unit_show) and the glyphs of its message window (the manager's window at its index). */
extern "C" void battle_obj_show(BattleObj *obj, u8 on) {
    UnkKeyNode *node = obj->keys.head;
    s32 i = 0;
    MsgWindow *window;

    while (g_battle_mgr->objs[i] != obj) {
        i++;
    }
    window = g_battle_mgr->msgs->windows[i];
    if (on) {
        obj->flags |= 1;
    } else {
        obj->flags &= ~1;
    }
    for (; node != NULL; node = node->next) {
        Layer2DUnit *unit = g_layer2d->units[node->key];
        if (unit != NULL ? true : false) {
            layer2d_unit_show(unit, on);
        }
    }
    if (window != NULL) {
        msg_glyphs_show(window->glyphs, on);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_show);
#endif

extern "C" void *xform_move_to(void *obj, igVec4f *target, s32 time, s32 mode);
extern "C" void anim_node_set_callback(void *value, void (*callback)(void *, void *), void *arg);

/* Moves obj to (x, y) at depth 318 over time (xform_move_to); battle_obj_on_anim_end runs on the
 * result. */
extern "C" void battle_obj_move_to(void *obj, s16 x, s16 y, s32 time, s32 mode) {
    igVec4f target;

    target.x = x;
    target.y = y;
    target.z = 318.0f;
    target.w = 1.0f;
    anim_node_set_callback(xform_move_to(obj, &target, time, mode), battle_obj_on_anim_end, obj);
}

#ifdef NON_MATCHING
/* Clears obj's two text buffers (by its index in the manager), creating them when missing. */
extern "C" void battle_obj_clear_texts(BattleObj *obj) {
    s32 i = 0;
    u8 n;
    MsgBuf *text;

    while (g_battle_mgr->objs[i] != obj) {
        i++;
    }
    n = i;
    if (g_battle_mgr->texts[n] == NULL) {
        text = (MsgBuf *)operator_new(0x1210);
        if (text != NULL) {
            text = msg_buf_init(text);
        }
        g_battle_mgr->texts[n] = text;
    } else {
        msg_buf_clear(g_battle_mgr->texts[n]);
    }
    if (g_battle_mgr->texts2[n] == NULL) {
        text = (MsgBuf *)operator_new(0x1210);
        if (text != NULL) {
            text = msg_buf_init(text);
        }
        g_battle_mgr->texts2[n] = text;
    } else {
        msg_buf_clear(g_battle_mgr->texts2[n]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_clear_texts);
#endif

/* Copies size bytes of message text into the object's buffer at 0x1A4 and sets flag 4. */
void battle_obj_set_text(BattleObj *obj, const void *src, u32 size) {
    memcpy(obj->text.data, src, size);
    obj->flags |= 4;
}

/* Loads the object's message (group 0xF, number msgNum) into its data and sets flag 4. */
extern "C" void battle_obj_load_msg(BattleObj *obj) {
    s32 size;
    u8 *msg = msg_get(g_battle_mgr->msgs, 0xF, obj->msg, &size);
    battle_obj_set_text(obj, msg, size);
    obj->flags |= 4;
}

/* Sets the object's message number, loads it and sets flag 2. */
extern "C" void battle_obj_set_msg(BattleObj *obj, u16 n) {
    s32 size;
    u8 *msg;
    obj->msg = n;
    msg = msg_get(g_battle_mgr->msgs, 0xF, obj->msg, &size);
    battle_obj_set_text(obj, msg, size);
    obj->flags |= 2;
}

/* Frees every 2D unit in the object's key list (layer2d_unit_free) and then the list's nodes,
 * leaving the list empty. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_free_units);

#ifdef NON_MATCHING
extern "C" {
void func_001DD3F0(igVec4f *out, igVec4f *in, igMatrix44f *m);
void battle_obj_run_msg(BattleObj *obj);
}

/* Per-frame update of a message object: flag 8 reloads its message (flags 4 and 2 set), flag 16
 * moves it to the screen position of its actor (projected with the camera, plus its offset),
 * then flag 1 or 2 runs battle_obj_apply_position and, with flag 4 or 2 after it, battle_obj_run_msg. */
extern "C" void battle_obj_update(BattleObj *obj) {
    if (obj->flags & 8) {
        s32 size;
        u8 *msg = msg_get(g_battle_mgr->msgs, 0xF, obj->msg, &size);

        memcpy(obj->text.data, msg, size);
        obj->flags |= 4;
        obj->flags |= 2;
    }
    if (obj->flags & 0x10) {
        UnkActorVec4 *src = &g_board_actors[obj->actor].cur.pos;
        igVec4f pos;
        igVec4f target;

        pos.x = src->x;
        pos.y = src->y;
        pos.z = src->z;
        pos.w = src->w;
        pos.w = 1.0f;
        func_001DD3F0(&pos, &pos, &g_camera->view);
        func_001DD3F0(&pos, &pos, camera_node_get_projection(g_camera));
        pos.x = 640.0f * (1.0f + 1.2f * pos.x / pos.z) / 2.0f + obj->dx;
        pos.y = 448.0f * (1.0f + 1.1f * pos.y / pos.z) / 2.0f + obj->dy;
        target.x = pos.x;
        target.y = pos.y;
        target.z = 318.0f;
        target.w = 1.0f;
        xform_move_to(obj, &target, 0, 0);
    }
    if (obj->flags & 1 || obj->flags & 2) {
        battle_obj_apply_position(obj);
        if (obj->flags & 4 || obj->flags & 2) {
            battle_obj_run_msg(obj);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_update);
#endif

/* Moves an object to its position halfwords 0xB0/0xB2 (x, y; battle_obj_update and
 * script_op_obj_set_flags call it): the transform at 0x78 to (x, y) and the units' parent at 0x40 to
 * (-x, -y), less half the width or height of the object's window (the manager's window of the
 * same index) when flags 0x10000 or 0x20000 centre it; each axis through xform_move_x_to or
 * xform_move_y_to only when it changed. */
#ifdef NON_MATCHING
extern "C" void battle_obj_apply_position(BattleObj *obj) {
    s32 i = 0;
    while (g_battle_mgr->objs[i] != obj) {
        i++;
    }
    MsgWindow *window = g_battle_mgr->msgs->windows[i];
    f32 x = -(f32)obj->posX;
    f32 y = -(f32)obj->posY;

    if (-x != obj->xformPos.x) {
        xform_move_x_to(obj->scale, 0, 0, -x);
    }
    if (-y != obj->xformPos.y) {
        xform_move_y_to(obj->scale, 0, 0, -y);
    }
    if (obj->flags & 0x10000) {
        x -= window->width / 2;
    }
    if (obj->flags & 0x20000) {
        y -= window->height / 2;
    }
    if (x != obj->unitPos.x) {
        xform_move_x_to(obj->unit, 0, 0, x);
    }
    if (y != obj->unitPos.y) {
        xform_move_y_to(obj->unit, 0, 0, y);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_apply_position);
#endif

/* Runs the codes of an object's message (obj 0x1A4, set by battle_obj_set_msg) when flag 2 or 4
 * is set, building its 2D units and its message window's text, then clears both flags.
 * Setup: flag 2 frees the old units first (battle_obj_free_units); with flag 4 alone most codes
 *   only update what exists, until code 0xF0, after which they run in full. The slot's argument
 *   buffer (manager 0x3888 + 4n, else the spare MsgBuf at 0x1460) supplies operands coded 0xFF;
 *   the text is assembled in the work MsgBuf at manager 0x250.
 * Codes 0-2, 0xE, 0x22: create a 2D unit from a model (layer2d_free_slot, layer2d_unit_create,
 *   layer2d_unit_setup, layer2d_unit_attach_obj), record its id in the key list (intlist_append)
 *   and set its flags, colour and visibility.
 * 3: place the slot's message window, recreating it on a rebuild (msg_window_remove,
 *   msg_window_create).
 * 4, 0x13, 0x17, 0x80: put a message's text (msg_get, msg_buf_put_text, msg_line_length);
 *   0x11/0x15 positions, 0x12 style, 0x14 msg_buf_put_signed_number.
 * 7, 8, 0x24, 0x53: unit colour (scaled by 0xCD/255) and flags; 9 the object's 0xB0/0xB2;
 *   0xA, 0xB, 0xC unit flags and visibility; 0xF, 0x19 attach a layer text.
 * 0x10: a message field from g_msg_field_handlers (handbook "message fields").
 * 0x1A: an id from the key list into the text (intlist_get, msg_buf_put_u16).
 * 0x20 sprite id, 0x21 dirty, 0x23 texture scroll, 0x25 offset, 0x51 scale; 0x44 reads
 *   g_battle_player.
 * End (0xFF): once a window was placed the text is closed and shown (msg_buf_put_end,
 *   msg_window_set_text); the slot's argument and text buffers (0x3888/0x3988 + 4n) are freed
 *   and cleared. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_run_msg);

/* Stores r, g, b, a in the four bytes at rgba. */
extern "C" void rgba_set(u8 *rgba, u8 r, u8 g, u8 b, u8 a) {
    rgba[0] = r;
    rgba[1] = g;
    rgba[2] = b;
    rgba[3] = a;
}

/* Animates item's scale to (x, y, z) over time: builds the vector (x, y, z, 1.0) for xform_scale_to. */
extern "C" void xform_scale_to_xyz(void *item, s32 time, s32 mode, f32 x, f32 y, f32 z) {
    igVec4f scale;

    scale.x = x;
    scale.y = y;
    scale.z = z;
    scale.w = 1.0f;
    xform_scale_to(item, &scale, time, mode);
}

/* Returns model i of a 2D layer (Layer2D's models at 0x1400; the callers pass g_layer2d). */
extern "C" void *layer2d_get_model(UnkSlots1400 *layer, s32 i) {
    return layer->slots[i];
}

/* Sets bits 1 and 2 of a 2D unit's dirty word (Layer2DUnit 0x30). */
extern "C" void layer2d_unit_set_dirty(UnkFlags30 *unit) {
    unit->flags |= 3;
}

#ifdef NON_MATCHING
/* Moves each of the object's units by the change of its layer byte, then stores the new layer. */
void battle_obj_set_layer(BattleObj *owner, s32 layer) {
    Layer2DUnit *unit;
    UnkKeyNode *node;

    if (owner->layer == (u8)layer) {
        return;
    }
    for (node = owner->keys.head; node != NULL; node = node->next) {
        unit = g_layer2d->units[node->key];
        if (unit != NULL ? true : false) {
            unit->layer = (u8)((u8)layer + (unit->layer - owner->layer));
        }
    }
    owner->layer = layer;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_set_layer);
#endif

/* Animates the object's scale to (x, y, 1) over time; battle_obj_on_anim_end runs when it ends. */
extern "C" void battle_obj_scale_to(BattleObj *obj, s32 time, s32 mode, f32 x, f32 y) {
    igVec4f scale;

    scale.x = x;
    scale.y = y;
    scale.z = 1.0f;
    scale.w = 1.0f;
    xform_scale_to(obj->scale, &scale, time, mode);
    anim_set_callback(obj->anim098, battle_obj_on_anim_end, obj);
}

/* Changes the object's flags: mode < 0 assigns bits, mode > 0 sets them, 0 clears them. */
extern "C" void battle_obj_set_flags(BattleObj *obj, s32 bits, s32 mode) {
    if (mode < 0) {
        obj->flags = bits;
    } else if (mode) {
        obj->flags |= bits;
    } else {
        obj->flags &= ~bits;
    }
}

/* Fades obj's alpha (0xBD) to value over time (immediately when time is 0). */
extern "C" void battle_obj_fade_to(BattleObj *obj, u8 value, s32 time, u32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    s32 mode = (u16)(flags >> 8);

    if (!(mode & 0x1028)) {
        anim_stop_in_range(&obj->alpha, obj->animBE);
    }
    if (time == 0) {
        obj->alpha = value;
        obj->flags |= 4;
    } else {
        anim_start((u32)&obj->alpha, 0, (u32)&obj->alpha, (u32)&value, 1, steps, mode | 0x8000, time);
        anim_set_callback(&obj->alpha, battle_obj_on_anim_end, obj);
    }
}

/* The object's left edge: x less half its window's width when it is centred
 * (hard-functions.md: only the game's short-loop padding nop differs). */
extern "C" f32 battle_obj_left(BattleObj *obj) {
    s32 i = 0;
    while (g_battle_mgr->objs[i] != obj) {
        i++;
    }
    f32 width = g_battle_mgr->msgs->windows[i]->width;
    if (obj->flags & 0x10000) {
        return obj->x - width / 2.0f;
    }
    return obj->x;
}

/* The object's top edge: y less half its window's height when it is centred
 * (hard-functions.md: only the game's short-loop padding nop differs). */
extern "C" f32 battle_obj_top(BattleObj *obj) {
    s32 i = 0;
    while (g_battle_mgr->objs[i] != obj) {
        i++;
    }
    f32 height = g_battle_mgr->msgs->windows[i]->height;
    if (obj->flags & 0x20000) {
        return obj->y - height / 2.0f;
    }
    return obj->y;
}

/* The object's right edge: its window's width plus its left edge (battle_obj_left, inlined by
 * the unit's -inline auto; hard-functions.md: only the short-loop padding nop differs). */
extern "C" f32 battle_obj_right(BattleObj *obj) {
    s32 i = 0;
    while (g_battle_mgr->objs[i] != obj) {
        i++;
    }
    f32 width = g_battle_mgr->msgs->windows[i]->width;
    return width + battle_obj_left(obj);
}

/* The object's bottom edge: its window's height plus its top edge (battle_obj_top, inlined by
 * the unit's -inline auto, as battle_obj_right). */
extern "C" f32 battle_obj_bottom(BattleObj *obj) {
    s32 i = 0;
    while (g_battle_mgr->objs[i] != obj) {
        i++;
    }
    f32 height = g_battle_mgr->msgs->windows[i]->height;
    return height + battle_obj_top(obj);
}

/* Animation-end callback (anim_node_set_callback/anim_set_callback): marks the object changed. */
extern "C" void battle_obj_on_anim_end(void *value, void *arg) {
    BattleObj *obj = (BattleObj *)arg;
    obj->flags |= 4;
    obj->changed |= 3;
}
