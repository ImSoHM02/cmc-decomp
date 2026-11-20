/* game_300F70: the handlers of the queued sound commands (waits, song and voice-set volume, song
 * start/pause/stop) and positional sound helpers; the script texts attached to 2D layer units
 * (g_layer2d_texts); and the battle manager g_battle_mgr with its 0x1470-byte screen objects (create,
 * delete, show, move, fade, scale, layer, message text, edges). */
#include "common.h"
#include <string.h>
#include "game/layer2d.h"
#include "game/message.h"
extern "C" void anim_stop_in_range(void *value, void *anim);
extern "C" void anim_start(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);
typedef struct UnkVec3f300 {
    f32 x, y, z;
} UnkVec3f300;
typedef struct UnkVec4f300 {
    f32 x, y, z, w;
} UnkVec4f300;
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

/* A list node of unit keys (battle_obj_set_layer, battle_obj_free_units). */
typedef struct UnkKeyNode {
    /* 0x0 */ s32 key; /* a slot of g_layer2d */
    /* 0x4 */ char pad4[4];
    /* 0x8 */ struct UnkKeyNode *next;
} UnkKeyNode;

/* An object's 0xC8-byte list of unit keys (destroyed by __dt__7IntListFv). */
typedef struct UnkKeyList {
    /* 0x00 */ UnkKeyNode *head;
    /* 0x04 */ char pad04[0xC4];
} UnkKeyList;

/* This unit's view of game/battle.h's BattleObj (an object the manager keeps): its position and
 * flags (0x10000/0x20000: x/y centred). */
typedef struct BattleObj {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ char pad08[0x30];
    /* 0x38 */ s32 flags;
    /* 0x3C */ char pad3C[3];
    /* 0x3F */ u8 layer; /* the units' layer base (battle_obj_set_layer) */
    /* 0x40 */ char pad40[0x154];
    /* 0x194 */ MsgBuf list; /* destroyed by battle_obj_delete */
    /* 0x13A4 */ char pad13A4[4];
    /* 0x13A8 */ UnkKeyList keys; /* destroyed by __dt__7IntListFv */
    /* 0x1470 */ char anim[4]; /* the tracked value's animation (anim_stop_in_range) */
} BattleObj;

/* A side's 0x78-byte record (game/battle.h's UnkBattleSide). */
typedef struct UnkSide300 {
    /* 0x00 */ char pad00[0x78];
    ~UnkSide300() {}
} UnkSide300;

/* The 0x3A88-byte manager at g_battle_mgr, built by battle_mgr_init: this unit's view of
 * game/battle.h's BattleMgr. Kept because this unit deletes and recreates all 64 side records as
 * one array, while battle.h names records 3, 4, 7 and 13 (cursor, side160, cursor2, side184) for
 * their users; an anonymous struct in a union does not compile under 2.3 (fold3, fold5). */
typedef struct BattleMgr {
    /* 0x0000 */ BattleObj *objs[84]; /* the n-th has the message table's window n */
    /* 0x0150 */ UnkSide300 *sides[64];
    /* 0x0250 */ MsgBuf lists[3]; /* built by msg_buf_init, destroyed by msg_buf_delete */
    /* 0x3880 */ u8 flags; /* bit 0: battle_mgr_update does nothing */
    /* 0x3881 */ char pad3881[3];
    /* 0x3884 */ MsgTable *msgs; /* the message table (game/message.h) */
    /* 0x3888 */ MsgBuf *texts[64]; /* battle_obj_clear_texts */
    /* 0x3988 */ MsgBuf *texts2[64];
} BattleMgr;

/* Another view of game/battle.h's BattleObj, for the redraw, message and fade fields. */
typedef struct UnkObj306310 {
    /* 0x000 */ char pad000[0x30];
    /* 0x030 */ u32 changed; /* redraw bits, set by battle_obj_on_anim_end */
    /* 0x034 */ char pad034[4];
    /* 0x038 */ s32 flags;
    /* 0x03C */ u16 msgNum; /* message number in group 0xF (battle_obj_set_msg) */
    /* 0x03E */ char pad03E[0x3A];
    /* 0x078 */ char scale[0x20]; /* animated scale, set by xform_scale_to */
    /* 0x098 */ char anim098[0x25];
    /* 0x0BD */ u8 alpha; /* faded by battle_obj_fade_to */
    /* 0x0BE */ char animBE[0xE6];
    /* 0x1A4 */ u8 data[1];
} UnkObj306310;

/* A sound volume (game_2FC0B0's SndSong): its status at 0x0E. */
typedef struct UnkVolume300 {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ s16 cur;
    /* 0x06 */ char pad06[8];
    /* 0x0E */ u16 status;
    /* 0x10 */ char pad10[7];
    /* 0x17 */ u8 voiceL;
    /* 0x18 */ u8 voiceR;
    /* 0x19 */ u8 core;
    /* 0x1A */ char pad1A[0x32];
} UnkVolume300;

/* The sound driver's current song header at g_snd_driver_song (game_2FC0B0's UnkSoundCur). */
typedef struct UnkSoundCur300 {
    /* 0x00 */ char pad00[0xE];
    /* 0x0E */ u16 status;
    /* 0x10 */ char pad10[8];
} UnkSoundCur300;

/* The sound driver's state at g_snd (view; game_2FC0B0's SndState). */
typedef struct UnkSoundBank300 {
    /* 0x000 */ char pad000[0x207];
    /* 0x207 */ u8 count;              /* g_snd_queue_count: queued commands */
    /* 0x208 */ s32 *wr;               /* g_snd_queue_write */
    /* 0x20C */ s32 *rd;               /* g_snd_queue_read */
    /* 0x210 */ s32 ring[0x40];        /* g_snd_queue */
    /* 0x310 */ s32 head[2];           /* g_snd_queue_current */
    /* 0x318 */ char pad318[4];
    /* 0x31C */ UnkVolume300 volumes[2];
    /* 0x3B4 */ UnkVolume300 *volume;  /* g_snd_voice_song */
    /* 0x3B8 */ UnkSoundCur300 cur;    /* g_snd_driver_song */
} UnkSoundBank300;

extern "C" {

extern u8 D_0049D6BA;
extern Layer2DText g_layer2d_texts[64];
extern BattleMgr *g_battle_mgr;

void xform_scale_to(void *item, UnkVec4f300 *scale, s32 time, s32 mode);
void anim_set_callback(void *value, void (*callback)(void *, void *), void *arg);
s32 snd_cmd_wait_song_ramp(void);
s32 snd_cmd_wait_voice_set_ramp(void);
void layer2d_text_attach(s32 id, u8 *text);
void layer2d_text_remove(s32 id);
Layer2DText *layer2d_text_alloc(void);
Layer2DText *layer2d_text_find(s32 id);
void layer2d_text_set_active(s32 id, s32 show);
void battle_mgr_create(void);
void battle_mgr_destroy(void);
BattleMgr *battle_mgr_init(BattleMgr *mgr);
BattleMgr *battle_mgr_delete(BattleMgr *mgr, s16 flags);
void func_0014F780(void *p);
void battle_obj_remove(BattleMgr *mgr, s32 n);
BattleObj *battle_obj_init(BattleObj *obj, s32 msgNum);
BattleObj *battle_obj_delete(BattleObj *obj, s16 flags);
void battle_obj_set_layer(BattleObj *owner, s32 layer);
void battle_obj_free_units(BattleObj *obj);
void __dt__7IntListFv(void *p, s32 flags);
void battle_obj_show(BattleObj *obj, u8 a);
void battle_obj_set_text(UnkObj306310 *obj, const void *src, u32 size);
void battle_obj_update(BattleObj *obj);
void battle_mgr_update_turn(void);
void func_0039FF70(void *arg);
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);
void battle_obj_on_anim_end(void *value, void *obj);

}

/* Known difference 1 (docs/compiler-id.md): the game compares the u8 with slti, as 2.3.3
   promotes it; 2.3 gives sltiu. An s32 local would copy the difference into the source
   (refused, game19b; orchestrator at the game36 merge). */
extern "C" void snd_cmd_wait_ramp(void) {
    if (D_0049D6BA < 0x80) {
        snd_cmd_wait_voice_set_ramp();
    } else {
        snd_cmd_wait_song_ramp();
    }
}

/* A queued sound command (asm, 1920 bytes; a switch through jtbl_00441690): loads sound data
 * from the archive (file_load_start) for the IOP buffer g_snd_buffer. Its exact command is still open. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00300FB0);

/* The twin of func_00300FB0 on the second buffer set (D_004FDAA8..D_004FDAC8, jtbl_004416B0). */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00301730);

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

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00301DB0);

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

extern "C" s32 func_00302FC0(void);
extern "C" s32 snd_channel_free(s32 arg0);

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

/* Runs the queued song command in byte 1 of the command word g_snd_queue_current: 0 and 1 hand it to
 * func_00302FC0; 2 toggles the song state g_snd_driver_song_status between 0x81 and 0x84 (driver commands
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
        return func_00302FC0();
    case 1:
        return func_00302FC0();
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

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00302900);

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

/* The song record g_snd_voice_song points to (view; game_2F5850's UnkSong reads 0x0E). */
typedef struct UnkSong300 {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ s16 volume;
    /* 0x06 */ char pad06[0x11];
    /* 0x17 */ u8 voiceL;
    /* 0x18 */ u8 voiceR;
    /* 0x19 */ u8 core;
} UnkSong300;

extern "C" {
s32 sceSdRemote(s32 arg, s32 command, ...);
}
#ifdef NON_MATCHING
/* Queue command: sets the song's volume to g_snd_queue_current (at most 0x7F) on its two voices, both
 * sides each at full scale when bit 0 of g_settings is set (left voice left only, right voice
 * right only), else half on all four, then drops the command at the ring's read pointer. */
extern "C" s32 snd_cmd_voice_set_volume(void) {
    extern UnkSong300 *g_snd_voice_song;
    extern u8 g_settings;
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];
    extern u8 g_snd_queue_current;
    UnkSong300 *song;

    g_snd_voice_song->volume = g_snd_queue_current;
    if (g_snd_voice_song->volume > 0x7F) {
        g_snd_voice_song->volume = 0x7F;
    }
    sceSdRemote(1, 0x8010, g_snd_voice_song->core | (g_snd_voice_song->voiceL << 1) | 0x200, 0xEB3);
    sceSdRemote(1, 0x8010, g_snd_voice_song->core | (g_snd_voice_song->voiceR << 1) | 0x200, 0xEB3);
    song = g_snd_voice_song;
    if (g_settings & 1) {
        sceSdRemote(1, 0x8010, song->core | (song->voiceL << 1), song->volume * 0x3FFF / 127);
        sceSdRemote(1, 0x8010, song->core | (song->voiceL << 1) | 0x100, 0);
        sceSdRemote(1, 0x8010, song->core | (song->voiceR << 1), 0);
        sceSdRemote(1, 0x8010, song->core | (song->voiceR << 1) | 0x100, song->volume * 0x3FFF / 127);
    } else {
        sceSdRemote(1, 0x8010, song->core | (song->voiceL << 1), song->volume * 0x3FFF / 127 >> 1);
        sceSdRemote(1, 0x8010, song->core | (song->voiceL << 1) | 0x100, song->volume * 0x3FFF / 127 >> 1);
        sceSdRemote(1, 0x8010, song->core | (song->voiceR << 1), song->volume * 0x3FFF / 127 >> 1);
        sceSdRemote(1, 0x8010, song->core | (song->voiceR << 1) | 0x100, song->volume * 0x3FFF / 127 >> 1);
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

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00302FC0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00303620);

#ifdef NON_MATCHING
/* snd_cmd_wait_song_ramp for the current volume (g_snd_voice_song): drops the queued command unless its
 * status is 0x83 or 0x82. */
extern "C" s32 snd_cmd_wait_voice_set_ramp(void) {
    extern UnkVolume300 *g_snd_voice_song;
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
    extern UnkSoundBank300 g_snd;
    extern UnkVolume300 *g_snd_voice_song;
    extern s32 D_0049BE94;
    extern u8 g_snd_queue_count;
    extern s32 *g_snd_queue_read;
    extern s32 g_snd_queue[];
    extern u8 g_snd_queue_current;
    u32 i = g_snd_queue_current;

    if (i < 2) {
        g_snd_voice_song = &g_snd.volumes[i];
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

/* Adds a positional sound emitter for script_op_416070_19: takes the first free slot (id -1) of the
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
extern "C" f32 vec3_dot(UnkVec3f300 *a, UnkVec3f300 *b) {
    return b->x * a->x + b->y * a->y + b->z * a->z;
}

/* Stores a - b (all four components) in out and returns out. */
extern "C" UnkVec4f300 *vec4_sub(UnkVec4f300 *out, UnkVec4f300 *a, UnkVec4f300 *b) {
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

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00303F90);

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
            func_0014F780(mgr);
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
        delete mgr->sides[n];
        mgr->sides[n] = new UnkSide300;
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
    delete mgr->sides[n];
    mgr->sides[n] = NULL;
}

/* The manager's per-frame update (game_systems_update): unless flags bit 0 is set, calls
 * func_0039FF70(g_side_sub_script) when D_00505386 is set, updates the 64 objects, the message windows
 * and battle_mgr_update_turn. */
extern "C" void battle_mgr_update(BattleMgr *mgr) {
    extern u8 g_side_sub_script[];
    extern u8 D_00505386;
    s32 i;

    if (!(mgr->flags & 1)) {
        if (D_00505386 != 0) {
            func_0039FF70(g_side_sub_script);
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
        anim_stop_in_range(obj, obj->anim);
        msg_window_remove(g_battle_mgr->msgs, i);
        battle_obj_free_units(obj);
        __dt__7IntListFv(&obj->keys, -1);
        msg_buf_delete(&obj->list, -1);
        if (flags > 0) {
            func_0014F780(obj);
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

extern "C" void *xform_move_to(void *obj, UnkVec4f300 *target, s32 time, s32 mode);
extern "C" void anim_node_set_callback(void *value, void (*callback)(void *, void *), void *arg);

/* Moves obj to (x, y) at depth 318 over time (xform_move_to); battle_obj_on_anim_end runs on the
 * result. */
extern "C" void battle_obj_move_to(void *obj, s16 x, s16 y, s32 time, s32 mode) {
    UnkVec4f300 target;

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
void battle_obj_set_text(UnkObj306310 *obj, const void *src, u32 size) {
    memcpy(obj->data, src, size);
    obj->flags |= 4;
}

/* Loads the object's message (group 0xF, number msgNum) into its data and sets flag 4. */
extern "C" void battle_obj_load_msg(UnkObj306310 *obj) {
    s32 size;
    u8 *msg = msg_get(g_battle_mgr->msgs, 0xF, obj->msgNum, &size);
    battle_obj_set_text(obj, msg, size);
    obj->flags |= 4;
}

/* Sets the object's message number, loads it and sets flag 2. */
extern "C" void battle_obj_set_msg(UnkObj306310 *obj, u16 n) {
    s32 size;
    u8 *msg;
    obj->msgNum = n;
    msg = msg_get(g_battle_mgr->msgs, 0xF, obj->msgNum, &size);
    battle_obj_set_text(obj, msg, size);
    obj->flags |= 2;
}

/* Frees every 2D unit in the object's key list (layer2d_unit_free) and then the list's nodes,
 * leaving the list empty. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_free_units);

#ifdef NON_MATCHING
/* A message object as battle_obj_update sees it (view of BattleObj): its message number, data, the
 * actor it follows and the screen offset from that actor. */
typedef struct UnkObj306490 {
    /* 0x0000 */ char pad0000[0x38];
    /* 0x0038 */ s32 flags;
    /* 0x003C */ u16 msg; /* message number in group 0xF */
    /* 0x003E */ char pad003E[0x166];
    /* 0x01A4 */ u8 data[0x120C];
    /* 0x13B0 */ u8 actor; /* index into g_board_actors */
    /* 0x13B1 */ char pad13B1[3];
    /* 0x13B4 */ f32 dx;
    /* 0x13B8 */ f32 dy;
} UnkObj306490;

/* An actor record of g_board_actors (0x240 bytes): its position first. */
typedef struct UnkActor300 {
    /* 0x000 */ UnkVec4f300 pos;
    /* 0x010 */ char pad010[0x230];
} UnkActor300;

/* The camera at g_camera: its view matrix at 0x108 (a view of stage.h's CamNode; stage.h is not
 * included because its actor.h declares g_board_actors as UnkActor[32], which this unit's guarded
 * code reads as UnkActor300: fold the two together). */
typedef struct UnkCam300 {
    /* 0x000 */ char pad000[0x108];
    /* 0x108 */ char view[0x40];
} UnkCam300;

extern "C" {
extern UnkActor300 g_board_actors[];
extern UnkCam300 *g_camera;
void func_001DD3F0(UnkVec4f300 *out, UnkVec4f300 *in, void *matrix);
void *camera_node_get_projection(UnkCam300 *cam);
void func_003066B0(BattleObj *obj);
void func_00306850(BattleObj *obj);
}

/* Per-frame update of a message object: flag 8 reloads its message (flags 4 and 2 set), flag 16
 * moves it to the screen position of its actor (projected with the camera, plus its offset),
 * then flag 1 or 2 runs func_003066B0 and, with flag 4 or 2 after it, func_00306850. */
extern "C" void battle_obj_update(BattleObj *obj) {
    UnkObj306490 *o = (UnkObj306490 *)obj;

    if (o->flags & 8) {
        s32 size;
        u8 *msg = msg_get(g_battle_mgr->msgs, 0xF, o->msg, &size);

        memcpy(o->data, msg, size);
        o->flags |= 4;
        o->flags |= 2;
    }
    if (o->flags & 0x10) {
        UnkVec4f300 *src = &g_board_actors[o->actor].pos;
        UnkVec4f300 pos;
        UnkVec4f300 target;

        pos.x = src->x;
        pos.y = src->y;
        pos.z = src->z;
        pos.w = src->w;
        pos.w = 1.0f;
        func_001DD3F0(&pos, &pos, g_camera->view);
        func_001DD3F0(&pos, &pos, camera_node_get_projection(g_camera));
        pos.x = 640.0f * (1.0f + 1.2f * pos.x / pos.z) / 2.0f + o->dx;
        pos.y = 448.0f * (1.0f + 1.1f * pos.y / pos.z) / 2.0f + o->dy;
        target.x = pos.x;
        target.y = pos.y;
        target.z = 318.0f;
        target.w = 1.0f;
        xform_move_to(obj, &target, 0, 0);
    }
    if (o->flags & 1 || o->flags & 2) {
        func_003066B0(obj);
        if (o->flags & 4 || o->flags & 2) {
            func_00306850(obj);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", battle_obj_update);
#endif

/* Part of the object update (asm; battle_obj_update and script_op_416100_10): reads the manager and
 * animates through xform_move_x_to/xform_move_y_to. Open. */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_003066B0);

/* The object's message processor (asm, 12944 bytes): walks its message codes into its window and
 * 2D units; code 0x10 calls g_msg_field_handlers (handbook 3.10). */
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00306850);

/* Stores r, g, b, a in the four bytes at rgba. */
extern "C" void rgba_set(u8 *rgba, u8 r, u8 g, u8 b, u8 a) {
    rgba[0] = r;
    rgba[1] = g;
    rgba[2] = b;
    rgba[3] = a;
}

/* Animates item's scale to (x, y, z) over time: builds the vector (x, y, z, 1.0) for xform_scale_to. */
extern "C" void xform_scale_to_xyz(void *item, s32 time, s32 mode, f32 x, f32 y, f32 z) {
    UnkVec4f300 scale;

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
extern "C" void battle_obj_scale_to(UnkObj306310 *obj, s32 time, s32 mode, f32 x, f32 y) {
    UnkVec4f300 scale;

    scale.x = x;
    scale.y = y;
    scale.z = 1.0f;
    scale.w = 1.0f;
    xform_scale_to(obj->scale, &scale, time, mode);
    anim_set_callback(obj->anim098, battle_obj_on_anim_end, obj);
}

/* Changes the object's flags: mode < 0 assigns bits, mode > 0 sets them, 0 clears them. */
extern "C" void battle_obj_set_flags(UnkObj306310 *obj, s32 bits, s32 mode) {
    if (mode < 0) {
        obj->flags = bits;
    } else if (mode) {
        obj->flags |= bits;
    } else {
        obj->flags &= ~bits;
    }
}

/* Fades obj's alpha (0xBD) to value over time (immediately when time is 0). */
extern "C" void battle_obj_fade_to(UnkObj306310 *obj, u8 value, s32 time, u32 flags) {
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
    UnkObj306310 *obj = (UnkObj306310 *)arg;
    obj->flags |= 4;
    obj->changed |= 3;
}
