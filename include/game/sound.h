#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include "common.h"

/* The EE side of the sound system: its state g_snd (game_2FC0B0 runs the queue, songs, sound
 * effects and channels; game_300F70 the queue commands and the positional sounds; game_2F5850
 * reads the channels and the current voice song). docs/game-engine.md has the details. */

/* A song record (0x4C bytes): its group and song, the volume ramp (level cur in 16.16 with frac,
 * frames left, target, status 0x80 stopped, 0x81 playing, 0x82/0x83 ramping up/down, 0x84,
 * 0x85 ended) and, for the two voice songs at g_snd_voice_songs, the SPU2 voices and IOP heap
 * blocks it uses. */
typedef struct SndSong {
    /* 0x00 */ u8 song;
    /* 0x01 */ u8 group;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ s16 cur; /* the volume level, 0-0x7F (snd_cmd_voice_set_volume) */
    /* 0x06 */ u16 frac;
    /* 0x08 */ s16 time;
    /* 0x0A */ s16 target;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u16 status;
    /* 0x10 */ char pad10[2];
    /* 0x12 */ s8 buffer; /* which half of the stream buffer (0x8000 bytes each) */
    /* 0x13 */ char pad13[4];
    /* 0x17 */ u8 voiceL;
    /* 0x18 */ u8 voiceR;
    /* 0x19 */ u8 core;
    /* 0x1A */ char pad1A[2];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ void *heap[4];
    /* 0x38 */ u8 *stream; /* SPU2 stream buffer base */
    /* 0x3C */ __int128 *src; /* next 32 source bytes (left and right 16-byte ADPCM blocks) */
    /* 0x40 */ s32 left; /* source bytes left */
    /* 0x44 */ char pad44[8];
} SndSong;

/* The driver song g_snd_driver_song (0x18 bytes; the same layout as SndSong's first fields). */
typedef struct SndDriverSong {
    /* 0x00 */ u8 song;
    /* 0x01 */ u8 group;
    /* 0x02 */ char pad02[0xC];
    /* 0x0E */ u16 status; /* g_snd_driver_song_status */
    /* 0x10 */ char pad10[8];
} SndDriverSong;

/* A queued load (0x40 bytes, eight at g_snd). */
typedef struct SndLoad {
    /* 0x00 */ union {
        s32 unk00;
        u16 state; /* snd_load_queue_update's step; the high halfword is a driver command */
    };
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char pad18[8];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ char pad24[0x1C];
} SndLoad;

/* A positional sound (0x20 bytes; g_snd_positional, at most 5, snd_positional_add). */
typedef struct SndPositional {
    /* 0x00 */ char data[0x20];
} SndPositional;

/* A positional sound emitter slot (0x20 bytes; snd_emitter_add): a position with w 1.0, the
 * sound id (-1 when free), two bytes and two floats (the script's near and far range). */
typedef struct SndEmitter {
    /* 0x00 */ char data[0x20];
} SndEmitter;

/* The sound system's state at g_snd (0x1AAC bytes): the queued loads at 0x000, the sound command
 * queue at 0x207, the songs at 0x31C, at 0x3DC the eight started sound effects (the bank, a byte,
 * 0xFF when free; the sound id, 0xFF when free; a level that snd_sound_play stores as a byte), the
 * positional sounds at 0x408, the five channels at 0x4AA and the 128 emitter slots at 0xA9C with
 * a bit each at 0x1A9C. Matched code still names the members that have their own split labels
 * (in the comments) by those labels. */
typedef struct SndState {
    /* 0x000 */ SndLoad loads[8];
    /* 0x200 */ char pad200[7];
    /* 0x207 */ u8 count;           /* g_snd_queue_count: queued commands */
    /* 0x208 */ s32 *wr;            /* g_snd_queue_write: ring write pointer */
    /* 0x20C */ s32 *rd;            /* g_snd_queue_read: ring read pointer */
    /* 0x210 */ s32 ring[0x40];     /* g_snd_queue: command ring */
    /* 0x310 */ s32 head[2];        /* g_snd_queue_current: the command being run (ring end) */
    /* 0x318 */ char pad318[4];
    /* 0x31C */ SndSong voiceSongs[2]; /* g_snd_voice_songs */
    /* 0x3B4 */ SndSong *voiceSong; /* g_snd_voice_song: the current one */
    /* 0x3B8 */ SndDriverSong driverSong; /* g_snd_driver_song */
    /* 0x3D0 */ s32 songBlocks[3]; /* D_0049BF50: IOP heap blocks of the driver song, by song */
    /* 0x3DC */ u8 soundBanks[8];
    /* 0x3E4 */ u16 soundIds[8];
    /* 0x3F4 */ u16 soundLevels[8];
    /* 0x404 */ char pad404[4];
    /* 0x408 */ SndPositional positional[5]; /* g_snd_positional */
    /* 0x4A8 */ u16 positionalCount; /* g_snd_positional_count */
    /* 0x4AA */ u16 channelSounds[5]; /* g_sound_channels: 0xFFFF when none, bit 15 a streamed one */
    /* 0x4B4 */ char pad4B4[0x5E8];
    /* 0xA9C */ SndEmitter emitters[128];
    /* 0x1A9C */ u8 emitterBits[16]; /* a bit per emitter slot */
} SndState;

extern "C" {
extern SndState g_snd;
extern SndSong g_snd_voice_songs[2];
extern SndSong *g_snd_voice_song;
s32 snd_voice_is_playing(void);
s32 snd_voice_stop(void);
void snd_game_set_master_volume(s32 value);
void snd_channel_stop_all(void);
void snd_effect_off(void);
s32 snd_init(void);
s32 snd_queue_free(void);
s32 snd_sound_stop_all(void);
void snd_voice_cancel_queued(void);
/* Called each frame by game_frame (game_2FC0B0). */
s32 snd_update(void);
}

#endif /* GAME_SOUND_H */
