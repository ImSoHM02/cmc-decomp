#include "common.h"
#include "alchemy/igTypes.h"
#include "game/script.h"

/* Script opcodes for the screen lights of game_31DE60 (table jtbl_004162D0), then the EE side of
 * the sound system: the IOP sound driver's RPC calls, the sound command queue and its handlers,
 * the songs (the driver song D_0049BF38 and the two voice songs D_0049BE9C with their volume
 * ramps), sound effects, the five sound channels and the speech voice (docs/game-engine.md).
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* A colour with alpha, built on the stack and passed by address. */
typedef struct UnkRgba {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UnkRgba;

/* A song record (0x4C bytes): its group and song, the volume ramp (level cur in 16.16 with frac,
 * frames left, target, status 0x80 stopped, 0x81 playing, 0x82/0x83 ramping up/down, 0x85
 * ended) and, for the two voice songs at D_0049BE9C, the SPU2 voices and IOP heap blocks it uses. */
typedef struct UnkVolume {
    /* 0x00 */ u8 song;
    /* 0x01 */ u8 group;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ s16 cur;
    /* 0x06 */ u16 frac;
    /* 0x08 */ s16 time;
    /* 0x0A */ s16 target;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u16 status;
    /* 0x10 */ char pad10[7];
    /* 0x17 */ u8 voiceL;
    /* 0x18 */ u8 voiceR;
    /* 0x19 */ u8 core;
    /* 0x1A */ char pad1A[2];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ void *heap[4];
    /* 0x38 */ char pad38[0x14];
} UnkVolume;

/* The driver song D_0049BF38 (0x18 bytes; the same layout as UnkVolume's first fields). */
typedef struct UnkSoundCur {
    /* 0x00 */ u8 song;
    /* 0x01 */ u8 group;
    /* 0x02 */ char pad02[0xC];
    /* 0x0E */ u16 status;
    /* 0x10 */ char pad10[8];
} UnkSoundCur;

/* A queued load (0x40 bytes, eight at D_0049BB80). */
typedef struct UnkLoadSlot {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char pad18[8];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ char pad24[0x1C];
} UnkLoadSlot;

/* The sound system's state at D_0049BB80 (view): the queued loads at 0x000, the sound command
 * queue at 0x207, the songs at 0x31C, and at 0x3DC the eight started sound effects: the bank
 * (a byte, 0xFF when free), the sound id (0xFF when free) and a level that
 * func_002FED90 stores as a byte. game_2F5850 has another view of it. */
typedef struct UnkSoundBank {
    /* 0x000 */ UnkLoadSlot loads[8];
    /* 0x200 */ char pad200[7];
    /* 0x207 */ u8 count;           /* D_0049BD87: queued commands */
    /* 0x208 */ s32 *wr;            /* D_0049BD88: ring write pointer */
    /* 0x20C */ s32 *rd;            /* D_0049BD8C: ring read pointer */
    /* 0x210 */ s32 ring[0x40];     /* D_0049BD90: command ring */
    /* 0x310 */ s32 head[2];        /* D_0049BE90: the command being run (ring end) */
    /* 0x318 */ char pad318[4];
    /* 0x31C */ UnkVolume voiceSongs[2]; /* D_0049BE9C */
    /* 0x3B4 */ UnkVolume *voiceSong; /* D_0049BF34: the current one */
    /* 0x3B8 */ UnkSoundCur driverSong; /* D_0049BF38 */
    /* 0x3D0 */ s32 songBlocks[3]; /* D_0049BF50: IOP heap blocks of the driver song, by song */
    /* 0x3DC */ u8 soundBanks[8];
    /* 0x3E4 */ u16 soundIds[8];
    /* 0x3F4 */ u16 soundLevels[8];
    /* 0x404 */ char pad404[0xA6];
    /* 0x4AA */ u16 channelSounds[5]; /* g_sound_channels: 0xFFFF when none, bit 15 a streamed one */
} UnkSoundBank;

/* The renderer object g_scene (view). */
typedef struct UnkSceneView {
    /* 0x00000 */ char pad00000[0x185DC];
    /* 0x185DC */ void *cursor;
} UnkSceneView;

extern "C" {

extern UnkSceneView *g_scene;
extern void *D_00486520;
extern u8 g_settings;
extern f32 D_00493398;
extern UnkVolume *D_0049BF34;
extern UnkVolume D_0049BE9C[2];
extern UnkSoundBank D_0049BB80;
extern u16 D_0049D6B8;
extern s32 D_004FD950[16];
extern s32 D_004FD8D0[16];
extern s32 D_0049C034[];
extern s32 D_00441470[];
extern u32 D_0049BD80;
extern s32 D_004FD850[16];
extern s32 D_004FDA10;
extern s32 D_0049BF50[];
extern UnkVolume D_0049BF38;
extern s32 D_004FD740[4];
extern s32 D_004FD780[4];
extern void *D_0049D6A0;
extern s32 D_0049D6C0;
extern char D_0049D700[];
extern u8 D_0049BD87;
extern s32 *D_0049BD88;
extern s32 *D_0049BD8C;
extern s32 D_0049BD90[];
extern s32 D_0049BE90[];
extern s32 (*D_00416350[])(void);

void light_set_rect(s32 index, s32 *rect, s32 frames, s32 packed);
void light_set_color(s32 index, UnkRgba *color, s32 frames, s32 packed);
void light_set_colors(s32 index, UnkRgba *colors, s32 frames, s32 packed);
void light_set_alpha(s32 index, s32 alpha, s32 frames, s32 packed);
void light_set_blend(s32 index, u32 bits);
void light_set_list(s32 index, u32 value, s32 frames, s32 count);
void light_set_pass(s32 index, s32 value);
void func_002AA630(void *scene, s32 w, s32 h, s32 arg3);
void func_002AA750(void *scene, s32 which);
void func_002AFF50(void *pose, igVec4f *scale, s32 time, s32 mode);
void func_002B0870(void *pose, igVec4f *angles, s32 time, s32 mode);
void func_003247F0(void *list, s32 index);
void func_003041B0(void);
void func_002FCF60(UnkVolume *volume);
void func_00302C70(void);
void func_00302530(void);
void func_00302FC0(void);
void func_003026B0(void);
void func_00303620(void);
void func_00302900(void);
void sprite_animate_corner_color(void *cursor, s32 index, UnkRgba *color, s32 frames, s32 packed);
s32 func_002FE830(s32 arg0);
s32 func_002FF370(s32 sound, u8 time, u8 volume, u8 pan, u16 delay);
s32 sceSifCheckStatRpc(void *client);
s32 sceSifCallRpc(void *client, u32 cmd, s32 mode, void *send, s32 sendSize, void *recv, s32 recvSize,
void *done, void *arg);
s32 sceSdRemote(s32 arg, s32 command, ...);
void *SifAllocIopHeap(s32 size);
s32 func_00289DA8(void *p);

s32 func_002FD1B0(void); s32 func_002FD6E0(void); s32 func_002FD830(void);

s32 func_002FDDB0(void);   

void func_002FEC40(void); s32 func_002FED90(void); 
s32 func_002FF500(void); 
s32 func_002FF750(s32 sound, u8 time, u8 volume, u8 pan, u16 delay, u16 handle);

s32 func_002FFBC0(void); s32 func_002FFC60(void); 
s32 func_00300430(void); s32 func_00300B60(void);  

s32 func_002FCDD0(UnkVolume *volume);
s32 func_002FCE80(UnkVolume *volume);
s32 func_002FDBD0(u32 cmd, void *arg, s32 mode);
void func_002FDCB0(s32 value);
s32 func_002FDD20(s32 arg0, s32 arg1);

s32 sound_queue_command(s32 command);

void func_002FEAB0(void);
s32 func_002FF330(s32 arg0, f32 volume, u8 pan, u16 delay);

void func_002FFB40(void);
void func_002FFB80(void);

s32 func_002FDAF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

void func_002FE6B0(void);
void func_002FE770(void);
void func_002FEB30(UnkVolume *volume);
s32 func_002FF0F0(s32 arg0);

void func_002FF680(void);

void func_002FFA10(void);

void func_00300EB0(void);
void func_00300EF0(void);
void func_00300F30(void);
s32 script_op_4162D0_8(void);
s32 script_op_4162D0_9(void);
s32 script_op_4162D0_10(void);
s32 script_op_4162D0_11(void);
s32 script_op_4162D0_12(void);
s32 script_op_4162D0_13(void);
s32 script_op_4162D0_14(void);
s32 script_op_4162D0_15(void);
s32 script_op_4162D0_16(void);
s32 script_op_4162D0_17(void);
s32 script_op_4162D0_18(void);
s32 script_op_4162D0_19(void);
s32 script_op_4162D0_20(void);
s32 script_op_4162D0_21(void);
s32 script_op_4162D0_22(void);
s32 script_op_4162D0_23(void);
s32 func_002FCA90(void);
s32 func_002FCB60(void);
s32 func_002FCC80(void);
s32 func_002FE4D0(void);
s32 sound_queue_free(void);
s32 func_002FE630(void);
s32 func_002FF220(void);
s32 func_002FF8B0(void);
s32 func_002FF910(void);
s32 func_002FF960(void);
s32 func_002FF9E0(void);
s32 func_002FFAC0(void);
s32 func_00300310(void);
}

/* Screen light opcode: sets light op[2]'s rectangle from x, y, w, h (16-bit operands), animated
 * over a 16-bit frame count (light_set_rect). */
#ifdef NON_MATCHING
s32 script_op_4162D0_8(void) {
    u8 *op = g_script_data.code;
    s32 rect[4];
    s16 x = op[3] | (op[4] << 8);
    s16 y = op[5] | (op[6] << 8);
    s16 w = op[7] | (op[8] << 8);
    s16 h = op[9] | (op[10] << 8);
    u8 index = op[2];
    u16 frames = op[11] | (op[12] << 8);
    u8 packed = op[13];
    g_script_data.pos = 0xE;
    rect[3] = x;
    rect[1] = y;
    rect[2] = x + w;
    rect[0] = y + h;
    light_set_rect(index, rect, frames, packed);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_4162D0_8);
#endif

/* Screen light opcode: sets light op[2]'s colour from the RGBA operands over a frame count
 * (light_set_color). */
#ifdef NON_MATCHING
s32 script_op_4162D0_9(void) {
    u8 *op = g_script_data.code;
    UnkRgba color;
    color.r = op[3];
    color.g = op[4];
    color.b = op[5];
    color.a = op[6];
    g_script_data.pos = 0xA;
    light_set_color(op[2], &color, (u16)(op[7] | (op[8] << 8)), op[9]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_4162D0_9);
#endif

/* Screen light opcode: sets light op[2]'s four corner colours over a frame count
 * (light_set_colors). */
#ifdef NON_MATCHING
s32 script_op_4162D0_10(void) {
    u8 *op = g_script_data.code;
    UnkRgba colors[4];
    colors[0].r = op[6];
    colors[0].g = op[7];
    colors[0].b = op[8];
    colors[0].a = op[9];
    colors[1].r = op[10];
    colors[1].g = op[11];
    colors[1].b = op[12];
    colors[1].a = op[13];
    colors[2].r = op[14];
    colors[2].g = op[15];
    colors[2].b = op[16];
    colors[2].a = op[17];
    colors[3].r = op[18];
    colors[3].g = op[19];
    colors[3].b = op[20];
    colors[3].a = op[21];
    g_script_data.pos = 0x16;
    light_set_colors(op[2], colors, (u16)(op[3] | (op[4] << 8)), op[5]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_4162D0_10);
#endif

/* Screen light opcode: sets light op[2]'s alpha over a frame count (light_set_alpha). */
#ifdef NON_MATCHING
s32 script_op_4162D0_11(void) {
    u8 *op = g_script_data.code;
    light_set_alpha(op[2], op[3], (u16)(op[4] | (op[5] << 8)), (u16)(op[6] | (op[7] << 8)));
    g_script_data.pos = 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_4162D0_11);
#endif

/* Screen light opcode: sets light code[2]'s blend bits to (code[3] + 1) << 29 (light_set_blend). */
s32 script_op_4162D0_12(void) {
    light_set_blend(g_script_data.code[2], (g_script_data.code[3] + 1) << 29);
    g_script_data.pos = 4;
    return 1;
}

/* Skips its one operand byte and does nothing else. */
s32 script_op_4162D0_13(void) {
    g_script_data.pos += 5;
    return 1;
}

/* Screen light opcode: sets up light op[2] at once: rectangle, colour, blend bits and list
 * (light_set_rect, light_set_color, light_set_blend, light_set_list), with no animation. */
#ifdef NON_MATCHING
s32 script_op_4162D0_14(void) {
    u8 *op = g_script_data.code;
    s32 rect[4];
    UnkRgba color;
    s16 x = op[3] | (op[4] << 8);
    s16 y = op[5] | (op[6] << 8);
    u16 w = op[7] | (op[8] << 8);
    u16 h = op[9] | (op[10] << 8);
    u8 index = op[2];
    u32 bits = (op[15] + 1) << 29;
    s32 alpha = 0x3F - (u16)(op[16] | (op[17] << 8));
    color.r = op[11];
    color.g = op[12];
    color.b = op[13];
    color.a = op[14];
    rect[3] = x;
    rect[1] = y;
    rect[2] = x + w;
    rect[0] = y + h;
    light_set_rect(index, rect, 0, 0);
    light_set_color(index, &color, 0, 0);
    light_set_blend(index, bits);
    if (alpha < 0) {
        alpha = 0;
    } else if ((u32)alpha > 0xFFFFFFFF) {
        alpha = -1;
    }
    light_set_list(index, alpha, 0, 0);
    g_script_data.pos += 0x10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_4162D0_14);
#endif

/* Screen light opcode: sets light code[2]'s pass, a signed byte (light_set_pass). */
s32 script_op_4162D0_15(void) {
    light_set_pass(g_script_data.code[2], (s8)g_script_data.code[3]);
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4162D0_16(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        func_002AA630(g_scene, 0x280, 0x1C0, 0);
    } else {
        func_002AA750(g_scene, 0);
    }
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4162D0_17(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 alpha = op[0];
    u16 frames = op[1] | (op[2] << 8);
    u16 packed = op[3] | (op[4] << 8);
    if (g_scene->cursor) {
        s32 i;
        for (i = 0; i < 4; i++) {
            UnkRgba color;
            *(s32 *)&color = *(s32 *)((char *)g_scene->cursor + i * 4 + 0x90);
            color.a = alpha;
            sprite_animate_corner_color(g_scene->cursor, i, &color, frames, packed);
        }
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_4162D0_17);
#endif

s32 script_op_4162D0_18(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4162D0_19(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    void *cursor = g_scene->cursor;
    s16 y = op[2] | (op[3] << 8);
    if (cursor) {
        igVec4f scale;
        scale.x = (s16)(op[0] | (op[1] << 8)) / 256.0f;
        scale.y = y / 256.0f;
        scale.z = 1.0f;
        scale.w = 1.0f;
        func_002AFF50(cursor, &scale, (u16)(op[4] | (op[5] << 8)), (u16)(op[6] | (op[7] << 8)));
    }
    g_script_data.pos += 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_4162D0_19);
#endif

#ifdef NON_MATCHING
s32 script_op_4162D0_20(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    void *cursor = g_scene->cursor;
    if (cursor) {
        igVec4f angles;
        angles.x = 0.0f;
        angles.y = 0.0f;
        angles.z = (s16)(op[0] | (op[1] << 8)) / 1000.0f;
        angles.w = 1.0f;
        func_002B0870(cursor, &angles, (u16)(op[2] | (op[3] << 8)), (u16)(op[4] | (op[5] << 8)));
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_4162D0_20);
#endif

s32 script_op_4162D0_21(void) {
    return 1;
}

/* Calls func_003247F0 on D_00486520 with the signed byte operand. */
s32 script_op_4162D0_22(void) {
    func_003247F0(D_00486520, (s8)g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4162D0_23(void) {
    UnkRgba color;
    s32 rect[4];
    if (g_script_data.code[g_script_data.pos] != 0) {
        color.r = 0x40;
        color.g = color.r;
        color.b = color.r;
        color.a = 0xFF;
        light_set_color(0, &color, 0, 0);
        light_set_list(0, 0x30, 0, 0);
        rect[3] = 0;
        rect[1] = 0;
        rect[2] = 0x280;
        rect[0] = 0x1C0;
        light_set_rect(0, rect, 0, 0);
    } else {
        color.r = 0;
        color.g = color.r;
        color.b = color.r;
        color.a = color.r;
        light_set_color(0, &color, 0, 0);
    }
    g_script_data.pos += 1;
    return 1;
}

/* Runs one frame of the volume ramps: for each of the two voice songs D_0049BE9C and for the
 * driver song D_0049BF38, status 0x82 ramps up and 0x83 ramps down. Returns 1. */
#ifdef NON_MATCHING
s32 func_002FCA90(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        UnkVolume *volume = &D_0049BE9C[i];
        switch ((u16)volume->status) {
        case 0x82:
            func_002FCDD0(volume);
            break;
        case 0x83:
            func_002FCE80(volume);
            break;
        }
    }
    switch ((u16)D_0049BF38.status) {
    case 0x82:
        func_002FCB60();
        break;
    case 0x83:
        func_002FCC80();
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FCA90);
#endif

/* One frame of the driver song's ramp up: moves the level (16.16) towards the target over the
 * frames left, then sends it as the song volume (RPC 0x04080000) with the stereo bit (0x011E0000);
 * at the target, status 0x81. Returns 1. */
#ifdef NON_MATCHING
s32 func_002FCB60(void) {
    if (D_0049BF38.time != 0) {
        D_0049BF38.time -= 1;
    }
    if (D_0049BF38.cur >= D_0049BF38.target || D_0049BF38.time == 0) {
        D_0049BF38.cur = D_0049BF38.target;
        D_0049BF38.status = 0x81;
    } else {
        s32 v = (D_0049BF38.cur << 16) | D_0049BF38.frac;
        v += ((D_0049BF38.target << 16) - v) / D_0049BF38.time;
        D_0049BF38.frac = v & 0xFFFF;
        D_0049BF38.cur = v >> 16;
        if (D_0049BF38.cur >= 0x80) {
            D_0049BF38.cur = 0x7F;
        }
        D_004FD740[1] = D_0049BF38.cur;
        func_002FDBD0(0x04080000, D_004FD740, 0);
        func_002FDBD0(0x011E0000, (void *)(g_settings & 1), 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FCB60);
#endif

/* One frame of the driver song's ramp down, as func_002FCB60; when it ends at level 0 with 0x0C
 * clear, status 0x85 and the song stops (func_002FEAB0). Returns 1. */
#ifdef NON_MATCHING
s32 func_002FCC80(void) {
    if (D_0049BF38.time != 0) {
        D_0049BF38.time -= 1;
    }
    if (D_0049BF38.cur <= D_0049BF38.target || D_0049BF38.time == 0) {
        if (D_0049BF38.cur <= 0 && D_0049BF38.unk0C == 0) {
            D_0049BF38.status = 0x85;
            func_002FEAB0();
        } else {
            D_0049BF38.status = 0x81;
            D_0049BF38.cur = D_0049BF38.target;
        }
    } else {
        s32 v = (D_0049BF38.cur << 16) | D_0049BF38.frac;
        v -= (v - (D_0049BF38.target << 16)) / D_0049BF38.time;
        D_0049BF38.frac = v & 0xFFFF;
        D_0049BF38.cur = v >> 16;
        if (D_0049BF38.cur > 0x7F) {
            D_0049BF38.cur = 0x7F;
        }
        D_004FD780[1] = D_0049BF38.cur;
        func_002FDBD0(0x04080000, D_004FD780, 0);
        func_002FDBD0(0x011E0000, (void *)(g_settings & 1), 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FCC80);
#endif

/* One frame of a voice song's ramp up: moves the level (16.16) towards the target over the frames
 * left and writes it to the voices (func_002FCF60); at the target, status 0x81. Returns 1. */
#ifdef NON_MATCHING
s32 func_002FCDD0(UnkVolume *volume) {
    if (volume->time != 0) {
        volume->time -= 1;
    }
    if (volume->cur >= volume->target || volume->time == 0) {
        volume->cur = volume->target;
        volume->status = 0x81;
    } else {
        s32 v = (volume->cur << 16) | volume->frac;
        v += ((volume->target << 16) - v) / volume->time;
        volume->frac = v & 0xFFFF;
        volume->cur = v >> 16;
        if (volume->cur > 0x7F) {
            volume->cur = 0x7F;
        }
        func_002FCF60(volume);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FCDD0);
#endif

/* One frame of a voice song's ramp down, as func_002FCDD0; when it ends at level 0 with 0x0C
 * clear, status 0x85 and the song stops (func_002FEB30). Returns 1. */
#ifdef NON_MATCHING
s32 func_002FCE80(UnkVolume *volume) {
    if (volume->time != 0) {
        volume->time -= 1;
    }
    if (volume->cur <= volume->target || volume->time == 0) {
        if (volume->cur <= 0 && volume->unk0C == 0) {
            volume->status = 0x85;
            func_002FEB30(volume);
        } else {
            volume->status = 0x81;
            volume->cur = volume->target;
            func_002FCF60(volume);
        }
    } else {
        s32 v = (volume->cur << 16) | volume->frac;
        v -= (v - (volume->target << 16)) / volume->time;
        volume->frac = v & 0xFFFF;
        volume->cur = v >> 16;
        if (volume->cur > 0x7F) {
            volume->cur = 0x7F;
        }
        func_002FCF60(volume);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FCE80);
#endif

#ifdef NON_MATCHING
/* Writes a voice song's level (0-127 scaled to 0x3FFF) to its two SPU2 voices (VOLL/VOLR,
 * sceSdRemote params 0x000/0x100): voiceL fully left and voiceR fully right in stereo (g_settings
 * bit 0), else half on both sides of each voice. */
void func_002FCF60(UnkVolume *volume) {
    if (g_settings & 1) {
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceL << 1), volume->cur * 0x3FFF / 127);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceL << 1) | 0x100, 0);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceR << 1), 0);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceR << 1) | 0x100, volume->cur * 0x3FFF / 127);
    } else {
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceL << 1), (volume->cur * 0x3FFF / 127) >> 1);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceL << 1) | 0x100, (volume->cur * 0x3FFF / 127) >> 1);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceR << 1), (volume->cur * 0x3FFF / 127) >> 1);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceR << 1) | 0x100, (volume->cur * 0x3FFF / 127) >> 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FCF60);
#endif

/* Per-frame work of the sound driver on its queued loads (D_0049BB80 0x000; file reads through
 * func_002B1770, func_002B1F30, func_002B2300). Not yet read in detail. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FD1B0);

/* Copies a voice song's data into its SPU2 stream buffer in 16-byte ADPCM blocks (left half at the
 * offset, right half 0x10000 above, written through the uncached segment 0x20000000) until the
 * 0x8000-byte buffer is full or the data runs out, following the blocks' loop flags (byte 1 bits
 * 0 and 2). Returns the write offset. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FD6E0);

/* Per-frame work on the queued loads counted by D_0049BD80, sending driver commands
 * (func_002FDBD0). Not yet read in detail. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FD830);

/* Adds a load to the first free one of the eight load slots of D_0049BB80 (word 0 non-zero marks a
 * used slot) and counts it in D_0049BD80. Returns 1, or 0 when eight are queued. */
s32 func_002FDAF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (D_0049BD80 < 8) {
        s32 i;
        for (i = 0; i < 8; i++) {
            if (D_0049BB80.loads[i].unk00 == 0) {
                D_0049BB80.loads[i].unk00 = arg0;
                D_0049BB80.loads[i].unk04 = arg4;
                D_0049BB80.loads[i].unk08 = 0;
                D_0049BB80.loads[i].unk0C = arg2;
                D_0049BB80.loads[i].unk10 = arg1;
                D_0049BB80.loads[i].unk14 = arg3;
                D_0049BB80.loads[i].unk20 = arg5;
                D_0049BD80 += 1;
                break;
            }
        }
        return 1;
    }
    return 0;
}

/* Calls the sound driver on the IOP: waits for the RPC client D_0049D700, then sends cmd; a top
 * byte below 2 sends arg itself in D_0049D6C0, otherwise arg is a buffer of top byte * 16 bytes.
 * Returns the first reply word. */
s32 func_002FDBD0(u32 cmd, void *arg, s32 mode) {
    u32 size;
    while (sceSifCheckStatRpc(D_0049D700) != 0) {
    }
    size = cmd >> 24;
    if (size > 1) {
        sceSifCallRpc(D_0049D700, cmd, mode, arg, size * 0x10, (void *)&D_0049D6C0, 0x40, NULL, NULL);
    } else {
        D_0049D6C0 = (s32)arg;
        sceSifCallRpc(D_0049D700, cmd, mode, (void *)&D_0049D6C0, 0x10, (void *)&D_0049D6C0, 0x40, NULL, NULL);
    }
    return D_0049D6C0;
}

/* Sets the master volume (sceSdRemote 0x0980/0x0A80, MVOLL/MVOLR) of both SPU2 cores to the low 16
 * bits of value, as snd_set_master_volume does. */
#ifdef NON_MATCHING
void func_002FDCB0(s32 value) {
    s32 v = value & 0xFFFF;
    sceSdRemote(1, 0x8010, 0x980, v);
    sceSdRemote(1, 0x8010, 0xA80, v);
    sceSdRemote(1, 0x8010, 0x981, v);
    sceSdRemote(1, 0x8010, 0xA81, v);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FDCB0);
#endif

/* Returns 1 when song (group, song) is playing: groups below 0x80 are checked against the current
 * voice song D_0049BF34, groups from 0x80 against the driver song D_0049BF38 (group & 0x7F);
 * status 0x81 means playing. */
s32 func_002FDD20(s32 group, s32 song) {
    s32 id = group & 0xFF;
    if (id < 0x80) {
        if (D_0049BF34->status == 0x81 && D_0049BF34->group == id && D_0049BF34->song == (song & 0xFF)) {
            return 1;
        }
    } else if (D_0049BF38.status == 0x81 && D_0049BF38.group == (id & 0x7F) && D_0049BF38.song == (song & 0xFF)) {
        return 1;
    }
    return 0;
}

/* Starts the sound system: loads the IOP modules LIBSD, SDRDRV, MODMIDI, MODSEIN, MODHSYN and
 * SNDCTLTX from the disc's IRX folder, binds the RPC client D_0049D700 and resets the command queue, the
 * songs and the channels. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FDDB0);

/* The sound system's per-frame update: func_003041B0, the volume ramps (func_002FCA90), the load
 * work (func_002FD1B0, func_002FD830), one queued command (func_002FE630), and counts D_0049D6A8's
 * float timer down by the frame step. Returns 1. */
#ifdef NON_MATCHING
s32 func_002FE4D0(void) {
    f32 step;
    f32 left;
    func_003041B0();
    func_002FCA90();
    func_002FD1B0();
    func_002FD830();
    func_002FE630();
    step = D_00493398;
    if (step > 4.0f) {
        step = 4.0f;
    }
    if (step < 0.0f) {
        step = 2.0f;
    }
    left = D_0049D6A8.unk08 - step;
    if (left > 0.0f) {
        D_0049D6A8.unk08 = left;
    } else {
        D_0049D6A8.unk08 = 0.0f;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FE4D0);
#endif

s32 sound_queue_command(s32 command) {
    s32 *p;
    if (D_0049BD87 == 0x3F) {
        return 0;
    }
    p = D_0049BD88;
    D_0049BD88 = p + 1;
    *p = command;
    if (D_0049BD88 == D_0049BE90) {
        D_0049BD88 = D_0049BD90;
    }
    D_0049BD87 += 1;
    return 1;
}

s32 sound_queue_free(void) {
    return 0x3F - D_0049BD87;
}

/* Runs the command at the read pointer of the sound command queue: copies it to D_0049BE90 and
 * calls entry (top byte) of the 26-entry table D_00416350. Returns the handler's result, or 0 when
 * the queue is empty or the kind is out of range. */
s32 func_002FE630(void) {
    if (D_0049BD87 != 0) {
        u32 kind;
        D_0049BE90[0] = *D_0049BD8C;
        kind = (u32)D_0049BE90[0] >> 24;
        if (kind < 0x1A) {
            return D_00416350[kind]();
        }
    }
    return 0;
}

/* Turns the SPU2 effect (reverb) on for both cores: effect volume EVOLL/EVOLR to 0x1428 (core 0)
 * and 0x2850 (core 1), voices 0-18 sent to the effect (VMIXEL/VMIXER) and voices 19-23 dry
 * (VMIXL/VMIXR). */
#ifdef NON_MATCHING
void func_002FE6B0(void) {
    s32 core;
    for (core = 0; core < 2; core++) {
        sceSdRemote(1, 0x8010, core | 0xB80, core == 0 ? 0x1428 : 0x2850);
        sceSdRemote(1, 0x8010, core | 0xC80, core == 0 ? 0x1428 : 0x2850);
        sceSdRemote(1, 0x8030, core | 0x1900, 0x7FFFF);
        sceSdRemote(1, 0x8030, core | 0x1B00, 0x7FFFF);
        sceSdRemote(1, 0x8030, core | 0x1800, 0xF80000);
        sceSdRemote(1, 0x8030, core | 0x1A00, 0xF80000);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FE6B0);
#endif

/* Turns the SPU2 effect off for both cores: effect volume and effect sends 0, every voice dry. */
#ifdef NON_MATCHING
void func_002FE770(void) {
    s32 core;
    for (core = 0; core < 2; core++) {
        sceSdRemote(1, 0x8010, core | 0xB80, 0);
        sceSdRemote(1, 0x8010, core | 0xC80, 0);
        sceSdRemote(1, 0x8030, core | 0x1900, 0);
        sceSdRemote(1, 0x8030, core | 0x1B00, 0);
        sceSdRemote(1, 0x8030, core | 0x1800, 0xFFFFFF);
        sceSdRemote(1, 0x8030, core | 0x1A00, 0xFFFFFF);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FE770);
#endif

/* Frees the IOP buffers of a sound channel: 0x80 frees the driver song's (D_0049BF48, D_0049BF50);
 * otherwise channel ch's sound id becomes 0xFFFF and its heap block D_0049C034[ch] and shared
 * blocks are freed. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FE830);

/* Stops the driver song (RPC 0x01070000) and frees its IOP buffers (func_002FE830(0x80)). */
void func_002FEAB0(void) {
    while (sceSifCheckStatRpc(D_0049D700) != 0) {
    }
    D_0049D6C0 = 0;
    sceSifCallRpc(D_0049D700, 0x01070000, 0, (void *)&D_0049D6C0, 0x10, (void *)&D_0049D6C0, 0x40, NULL, NULL);
    func_002FE830(0x80);
}

/* Stops a voice song: sends command 0x040F0000 with its index in D_0049BE9C, clears its state,
 * sets status 0x80 and frees its four IOP heap blocks. */
inline void func_002FEB30(UnkVolume *volume) {
    s32 i;
    D_004FD850[8] = volume - D_0049BE9C;
    while (sceSifCheckStatRpc(D_0049D700) != 0) {
    }
    sceSifCallRpc(D_0049D700, 0x040F0000, 0, (void *)D_004FD850, 0x40, (void *)&D_0049D6C0, 0x40, NULL, NULL);
    volume->unk1C = -1;
    volume->unk20 = 0;
    volume->unk24 = 0;
    volume->cur = 0;
    volume->status = 0x80;
    for (i = 0; i < 4; i++) {
        if (volume->heap[i]) {
            func_00289DA8(volume->heap[i]);
            volume->heap[i] = NULL;
        }
    }
}

/* Stops the current voice song D_0049BF34 and the record after it (func_002FEB30 on each). */
#ifdef NON_MATCHING
void func_002FEC40(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_002FEB30(&D_0049BF34[i]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FEC40);
#endif

/* Plays a sound effect, sound = id << 8 | bank: takes a free entry of the eight started sounds at
 * D_0049BB80 0x3DC, sends it to the driver (RPC 0x04120000, then 0x01130000) and records id, bank
 * and level. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FED90);

/* Stops every started sound that matches sound (id << 8 | bank) through RPC 0x01140000 with its
 * entry + 1, and frees the entry. Returns 1. */
#ifdef NON_MATCHING
s32 func_002FF0F0(s32 sound) {
    s32 i;
    u16 id = sound >> 8;
    u8 bank = sound;
    if (id != 0xFF && bank != 0xFF) {
        for (i = 0; i < 8; i++) {
            if (D_0049BB80.soundIds[i] == id && D_0049BB80.soundBanks[i] == bank) {
                while (sceSifCheckStatRpc(D_0049D700) != 0) {
                }
                D_0049D6C0 = i + 1;
                sceSifCallRpc(D_0049D700, 0x01140000, 0, (void *)&D_0049D6C0, 0x10, (void *)&D_0049D6C0, 0x40, NULL, NULL);
                D_0049BB80.soundIds[i] = 0xFF;
                D_0049BB80.soundBanks[i] = 0xFF;
                D_0049BB80.soundLevels[i] = 0;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FF0F0);
#endif

/* Stops every started sound (RPC 0x01140000 per used entry) and frees the entries. Returns 1. */
s32 func_002FF220(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (D_0049BB80.soundIds[i] != 0xFF && D_0049BB80.soundBanks[i] != 0xFF) {
            while (sceSifCheckStatRpc(D_0049D700) != 0) {
            }
            D_0049D6C0 = i + 1;
            sceSifCallRpc(D_0049D700, 0x01140000, 0, (void *)&D_0049D6C0, 0x10, (void *)&D_0049D6C0, 0x40, NULL, NULL);
            D_0049BB80.soundIds[i] = 0xFF;
            D_0049BB80.soundBanks[i] = 0xFF;
            D_0049BB80.soundLevels[i] = 0;
        }
    }
    return 1;
}

/* Plays sound on the channel that holds it at a volume from 0.0 to 1.0, with a 0x3C fade
 * (func_002FF370). Returns 1. */
s32 func_002FF330(s32 sound, f32 volume, u8 pan, u16 delay) {
    func_002FF370(sound, 0x3C, (s32)(127.0f * volume) & 0xFF, pan, delay);
    return 1;
}

/* Plays sound (id << 8 | low byte) on the channel whose id is id | 0x8000: RPC 0x04180000 with
 * word 0 = 0, the channel + 6, volume scaled by D_0049D6B8 (at most 0x7F), pan (0x40 in mono),
 * time and delay. Returns the volume. */
#ifdef NON_MATCHING
s32 func_002FF370(s32 sound, u8 time, u8 volume, u8 pan, u16 delay) {
    u16 id;
    s32 i;
    u8 lo;

    id = sound >> 8;
    lo = sound;

    if (!(g_settings & 1)) {
        pan = 0x40;
    }
    for (i = 0; i < 5; i++) {
        if ((id | 0x8000) == D_0049BB80.channelSounds[i]) {
            volume = (volume * D_0049D6B8) >> 7;
            if (volume > 0x7F) {
                volume = 0x7F;
            }
            D_004FD8D0[0] = 0;
            D_004FD8D0[8] = i + 6;
            D_004FD8D0[2] = delay + 0x11223344;
            D_004FD8D0[1] = lo;
            D_004FD8D0[5] = time;
            D_004FD8D0[4] = volume;
            D_004FD8D0[3] = pan;
            D_004FD8D0[6] = D_0049C034[i];
            D_004FD8D0[7] = D_00441470[i];
            while (sceSifCheckStatRpc(D_0049D700) != 0) {
            }
            sceSifCallRpc(D_0049D700, 0x04180000, 0, (void *)D_004FD8D0, 0x40, (void *)&D_0049D6C0, 0x40, NULL, NULL);
            break;
        }
    }
    return volume;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FF370);
#endif

/* Stops the sound on the channel that holds sound: a time of 0xFFFF stops it at once (RPC
 * 0x04180000 word 0 = 2), any other time fades it out (word 0 = 1). */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FF500);

/* Stops at once the sound of every channel that holds one (RPC 0x04180000, word 0 = 2). */
void func_002FF680(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_0049BB80.channelSounds[i] != 0xFFFF) {
            s32 command[16];
            command[0] = 2;
            command[8] = i + 6;
            command[2] = 0x11223344;
            while (sceSifCheckStatRpc(D_0049D700) != 0) {
            }
            sceSifCallRpc(D_0049D700, 0x04180000, 0, (void *)command, 0x40, (void *)&D_0049D6C0, 0x40, NULL, NULL);
        }
    }
}

/* As func_002FF370 through RPC 0x04190000 with handle in word 0 and without the channel's buffer
 * words; what 0x0419 does differently is not known yet. Returns the volume. */
s32 func_002FF750(s32 sound, u8 time, u8 volume, u8 pan, u16 delay, u16 handle) {
    u16 id;
    s32 i;
    u8 lo;

    id = sound >> 8;
    lo = sound;

    if (!(g_settings & 1)) {
        pan = 0x40;
    }
    for (i = 0; i < 5; i++) {
        if ((id | 0x8000) == D_0049BB80.channelSounds[i]) {
            volume = (volume * D_0049D6B8) >> 7;
            if (volume > 0x7F) {
                volume = 0x7F;
            }
            D_004FD950[0] = handle;
            D_004FD950[8] = i + 6;
            D_004FD950[2] = delay + 0x11223344;
            D_004FD950[1] = lo;
            D_004FD950[5] = time;
            D_004FD950[4] = volume;
            D_004FD950[3] = pan;
            while (sceSifCheckStatRpc(D_0049D700) != 0) {
            }
            sceSifCallRpc(D_0049D700, 0x04190000, 0, (void *)D_004FD950, 0x40, (void *)&D_0049D6C0, 0x40, NULL, NULL);
            break;
        }
    }
    return volume;
}

/* Allocates the 0x50000-byte IOP buffer D_0049D6A0 if there is none and clears D_0049D6A8's two
 * words and two floats. Returns 1. */
s32 func_002FF8B0(void) {
    if (D_0049D6A0 == NULL) {
        D_0049D6A0 = SifAllocIopHeap(0x50000);
    }
    D_0049D6A8.unk00 = 0;
    D_0049D6A8.unk04 = 0;
    D_0049D6A8.unk08 = 0.0f;
    D_0049D6A8.unk0C = 0.0f;
    return 1;
}

/* Frees the IOP buffer D_0049D6A0 if there is one and clears D_0049D6A8's two floats. Returns 1. */
s32 func_002FF910(void) {
    if (D_0049D6A0 != NULL) {
        func_00289DA8(D_0049D6A0);
        D_0049D6A0 = NULL;
    }
    D_0049D6A8.unk08 = 0.0f;
    D_0049D6A8.unk0C = 0.0f;
    return 1;
}

/* Asks the driver whether a voice (speech, queue kind 0x0C) is playing (RPC 0x011B0000); returns 1
 * when the reply is non-zero. */
s32 func_002FF960(void) {
    while (sceSifCheckStatRpc(D_0049D700) != 0) {
    }
    D_0049D6C0 = 0;
    sceSifCallRpc(D_0049D700, 0x011B0000, 0, (void *)&D_0049D6C0, 0x10, (void *)&D_0049D6C0, 0x40, NULL, NULL);
    return D_0049D6C0 != 0;
}

/* Returns 1 while D_0049D6A8's float timer at 0x08 is non-zero. */
#ifdef NON_MATCHING
s32 func_002FF9E0(void) {
    return D_0049D6A8.unk08 != 0.0f ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FF9E0);
#endif

/* Cancels the queued voices: sets D_0049D6A8's words to 0 and 1 and turns every queued 0x0C
 * command after the one at the read pointer into 0x0F. */
#ifdef NON_MATCHING
void func_002FFA10(void) {
    D_0049D6A8.unk00 = 0;
    D_0049D6A8.unk04 = 1;
    if (D_0049BD87 != 0) {
        s32 *p = D_0049BD8C + 1;
        s32 i;
        if (p == D_0049BE90) {
            p = D_0049BD90;
        }
        for (i = 0; i < D_0049BD87 - 1; i++) {
            if ((*p & 0xFF000000) == 0x0C000000) {
                *p = 0x0F000000;
            }
            p++;
            if (p == D_0049BE90) {
                p = D_0049BD90;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FFA10);
#endif

/* Stops the playing voice: clears D_0049D6A8's float timer and sends RPC 0x011D0000. Returns 1. */
s32 func_002FFAC0(void) {
    D_0049D6A8.unk08 = 0.0f;
    while (sceSifCheckStatRpc(D_0049D700) != 0) {
    }
    D_0049D6C0 = 0;
    sceSifCallRpc(D_0049D700, 0x011D0000, 0, (void *)&D_0049D6C0, 0x10, (void *)&D_0049D6C0, 0x40, NULL, NULL);
    return 1;
}

/* Frees the 0x50000-byte IOP buffer D_0049D6A0 if there is one (the movie opcode func_002BACC0
 * does this before playing). */
void func_002FFB40(void) {
    if (D_0049D6A0 != NULL) {
        func_00289DA8(D_0049D6A0);
        D_0049D6A0 = NULL;
    }
}

/* Allocates the 0x50000-byte IOP buffer D_0049D6A0 if there is none. */
void func_002FFB80(void) {
    if (D_0049D6A0 == NULL) {
        D_0049D6A0 = SifAllocIopHeap(0x50000);
    }
}

#ifdef NON_MATCHING
/* Counts the queued commands (the ring D_0049BD90-D_0049BE90 from its read pointer) whose top
 * byte is 0x0C. */
s32 func_002FFBC0(void) {
    u8 count = D_0049BD87;
    s32 n = 0;

    if (count != 0) {
        s32 *p;
        s32 i;

        if ((p = D_0049BD8C) == D_0049BE90) {
            p = D_0049BD90;
        }
        for (i = 0; i < count; i++) {
            if ((*p & 0xFF000000) == 0x0C000000) {
                n++;
            }
            p++;
            if (p == D_0049BE90) {
                p = D_0049BD90;
            }
        }
    }
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FFBC0);
#endif

/* A sound command handler of D_00416350 (switch on the command, jtbl_00441650) for the driver song
 * D_0049BF38: it stops the old one (0x01070000), loads data into IOP heap blocks through file
 * reads and queued loads (func_002FDAF0) and sends 0x01090000. Not yet read in detail. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_002FFC60);

/* Command handler: plays driver song (low byte of the command) from its IOP block D_0049BF50[song]
 * with RPC 0x01050000, sets the driver song's status to 0x81 and drops the command from the queue.
 * Returns 1. */
s32 func_00300310(void) {
    D_0049BB80.driverSong.song = (u8)D_0049BB80.head[0];
    D_004FDA10 = D_0049BB80.songBlocks[D_0049BB80.driverSong.song];
    while (sceSifCheckStatRpc(D_0049D700) != 0) {
    }
    D_0049D6C0 = 0;
    sceSifCallRpc(D_0049D700, 0x01050000, 0, (void *)&D_0049D6C0, 0x10, (void *)&D_0049D6C0, 0x40, NULL, NULL);
    D_0049BB80.driverSong.status = 0x81;
    D_0049BB80.head[1] = 0;
    if (D_0049BB80.count != 0) {
        D_0049BB80.rd += 1;
        if (D_0049BB80.rd == D_0049BB80.head) {
            D_0049BB80.rd = D_0049BB80.ring;
        }
        D_0049BB80.count -= 1;
    }
    return 1;
}

/* A sound command handler of D_00416350 (switch, jtbl_00441670) for the voice songs D_0049BE9C:
 * file reads into IOP heap blocks and the commands 0x040B0000 and 0x040F0000. Not yet read in
 * detail. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_00300430);

#ifdef NON_MATCHING
/* Sound command: sets channel D_0049BF34 to level 0x46 (status 0x81), both voices' 0x200 parameter
 * to 0xEB3, applies the level as func_002FCF60 does, and drops the command at the queue head. */
s32 func_00300B60(void) {
    UnkVolume *volume;

    D_0049BF34->status = 0x81;
    D_0049BF34->cur = 0x46;
    if (D_0049BF34->cur > 0x7F) {
        D_0049BF34->cur = 0x7F;
    }
    sceSdRemote(1, 0x8010, D_0049BF34->core | (D_0049BF34->voiceL << 1) | 0x200, 0xEB3);
    sceSdRemote(1, 0x8010, D_0049BF34->core | (D_0049BF34->voiceR << 1) | 0x200, 0xEB3);
    volume = D_0049BF34;
    if (g_settings & 1) {
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceL << 1), volume->cur * 0x3FFF / 127);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceL << 1) | 0x100, 0);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceR << 1), 0);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceR << 1) | 0x100, volume->cur * 0x3FFF / 127);
    } else {
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceL << 1), (volume->cur * 0x3FFF / 127) >> 1);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceL << 1) | 0x100, (volume->cur * 0x3FFF / 127) >> 1);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceR << 1), (volume->cur * 0x3FFF / 127) >> 1);
        sceSdRemote(1, 0x8010, volume->core | (volume->voiceR << 1) | 0x100, (volume->cur * 0x3FFF / 127) >> 1);
    }
    D_0049BE90[1] = 0;
    if (D_0049BD87 != 0) {
        D_0049BD8C += 1;
        if (D_0049BD8C == D_0049BE90) {
            D_0049BD8C = D_0049BD90;
        }
        D_0049BD87 -= 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", func_00300B60);
#endif

/* Picks by the song group of D_0049D6A8: func_00302C70 for a voice song (group below 0x80),
 * func_00302530 (the driver song volume) otherwise. */
void func_00300EB0(void) {
    if (D_0049D6A8.songGroup < 0x80) {
        func_00302C70();
    } else {
        func_00302530();
    }
}

/* As func_00300EB0 for another command: func_00302FC0 for voice songs, func_003026B0 for the
 * driver song. */
void func_00300EF0(void) {
    if (D_0049D6A8.songGroup < 0x80) {
        func_00302FC0();
    } else {
        func_003026B0();
    }
}

/* As func_00300EB0 for another command: func_00303620 for voice songs, func_00302900 for the
 * driver song. */
void func_00300F30(void) {
    if (D_0049D6A8.songGroup < 0x80) {
        func_00303620();
    } else {
        func_00302900();
    }
}
