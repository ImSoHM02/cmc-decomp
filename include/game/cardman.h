#ifndef GAME_CARDMAN_H
#define GAME_CARDMAN_H

#include "common.h"
#include "game/battle.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The memory card manager's state (docs/game-engine.md, memory card manager), one object in the
 * game: its stores keep source order and a read of `tail` after a store into `cmds` is repeated,
 * which separate globals do not give. */
typedef struct CardManager {
    /* 0x000 */ s32 port;
    /* 0x004 */ s32 slot;
    /* 0x008 */ s32 state;
    /* 0x00C */ s32 saveSlot;
    /* 0x010 */ s32 recordIndex;
    /* 0x014 */ s32 lastCmd;
    /* 0x018 */ s32 lastResult;
    /* 0x01C */ s32 fd;
    /* 0x020 */ s32 unk020;
    /* 0x024 */ s32 error;
    /* 0x028 */ s32 retry0;
    /* 0x02C */ s32 retry1;
    /* 0x030 */ s32 type[2];
    /* 0x038 */ s32 free[2];
    /* 0x040 */ s32 format[2];
    /* The queue. */
    /* 0x048 */ s32 count;
    /* 0x04C */ s32 step;
    /* 0x050 */ s32 tail;
    /* 0x054 */ s32 head;
    /* 0x058 */ s32 cmds[32];
    /* 0x0D8 */ s32 args[32];
    /* 0x158 */ u8 unk158[3]; /* the three records' rounds, kept while a card file is rewritten (script_op_card_save_battle) */
    /* 0x15B */ char pad15B[0x18];
    /* 0x173 */ char fileName[0x41];
    /* 0x1B4 */ void *data;
    /* 0x1B8 */ s32 size;
} CardManager;
extern CardManager g_card_manager;

/* A 16-bit sum of the data after it and its complement (card_sum_write, card_sum_check). */
typedef struct SaveChecksum {
    /* 0x00 */ u16 sum;
    /* 0x02 */ u16 check;
} SaveChecksum;

/* A card file of three records (/BASLUS-20940/file<n>, record n % 3), read into the 0x7940-byte
 * buffer g_card_buffer. */
typedef struct CardFile {
    /* 0x0000 */ SaveChecksum sum;
    /* 0x0004 */ char pad0004[4];
    /* 0x0008 */ BattleState records[3]; /* saved copies of g_battle_state; vars.round 0xFF marks an empty one */
} CardFile;

/* The card file buffer, allocated by card_buffer_alloc, freed by card_buffer_free. */
extern CardFile *g_card_buffer;

/* An entry of the save image's table, one per card record (27 = 9 files of 3): card_save_reset
 * resets them, script_op_card_scan_files fills them from the card files; `round` is the record's round,
 * 0xFF when empty. */
typedef struct SaveEntry {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ u8 status;
    /* 0x07 */ char pad07;
    /* 0x08 */ u8 round;
    /* 0x09 */ u8 unk09; /* the record's vars.unk14A */
    /* 0x0A */ u8 unk0A; /* its vars.unk14B */
    /* 0x0B */ u8 unk0B[13]; /* 0-2: the record's play time (vars.playHours, playMinutes, playSeconds) */
    /* 0x18 */ union {
        u8 unk18;
        u8 bytes18[0x28]; /* copied from the battle state's 0x8A0 (script_op_card_save_battle) */
    };
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ char pad42[6];
    /* 0x48 */ s64 unk48;
} SaveEntry;

/* The save image written to the card's main file (0x908 bytes). */
typedef struct SaveImage {
    /* 0x000 */ SaveChecksum sum;
    /* 0x004 */ char pad004[0x94];
    /* 0x098 */ SaveEntry entries[27];
} SaveImage;

extern SaveImage g_save_image;

/* Returns 1 for every record (the record is unused). */
s32 card_record_status(BattleState *record);
void card_buffer_alloc(void);
void card_buffer_free(void);
void card_init(void);
s32 card_is_idle(void);
void card_play_time_reset(void);
void card_play_time_start(void);
void card_play_time_stop(void);
s32 card_queue(s32 cmd, s32 arg);
void card_reset(void);
void card_save_reset(void);
s64 card_save_time(void);

/* Runs one step of the memory card command queue (game_3D3290); game_frame passes the clock in whole
 * units, which it does not read. */
void card_update(s32 unused);

#ifdef __cplusplus
}
#endif

#endif
