#include "common.h"
#include "game/sound.h"
#include "game/scene.h"
#include "alchemy/igTypes.h"
#include "game/script.h"
#include "game/color.h"

/* Script opcodes for the screen lights of game_31DE60 (table jtbl_004162D0), then the EE side of
 * the sound system: the IOP sound driver's RPC calls, the sound command queue and its handlers,
 * the songs (the driver song g_snd_driver_song and the two voice songs g_snd_voice_songs with their volume
 * ramps), sound effects, the five sound channels and the speech voice (docs/game-engine.md).
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

extern "C" {

extern void *g_effect_list;
extern u8 g_settings;
extern f32 D_00493398;
extern u16 D_0049D6B8;
extern s32 D_004FD950[16];
extern s32 D_004FD8D0[16];
/* snd_channel_stop's RPC 0x04180000 command (0x40 bytes, after D_004FD8D0). */
extern s32 D_004FD910[16];
extern s32 D_0049C034[];
extern s32 D_00441470[];
extern u32 g_snd_load_count;
extern s32 D_004FD850[16];
extern s32 D_004FDA10;
extern s32 D_0049BF50[];
extern SndSong g_snd_driver_song;
extern s32 D_004FD740[4];
extern s32 D_004FD780[4];
extern void *g_snd_buffer;
extern s32 g_snd_rpc_buffer;
extern char g_snd_rpc_client[];
extern u8 g_snd_queue_count;
extern s32 *g_snd_queue_write;
extern s32 *g_snd_queue_read;
extern s32 g_snd_queue[];
extern s32 g_snd_queue_current[];
extern s32 (*g_snd_cmd_handlers[])(void);
extern s32 g_snd_load_dma_id; /* the SIF DMA id of the last load chunk */
extern s8 g_snd_load_dma_ready; /* set once g_snd_load_dma_id is cleared */
extern u32 D_00493378;
typedef struct SifDmaData {
    /* 0x00 */ u32 data;
    /* 0x04 */ u32 addr;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 mode;
} SifDmaData;
extern SifDmaData g_snd_load_dma; /* the load chunk being sent */
s32 sceSifSetDma(SifDmaData *data, s32 count);
s32 sceSifDmaStat(s32 id);
void FlushCache(s32 mode);

void light_set_alpha(s32 index, s32 alpha, s32 frames, s32 packed);
void light_set_list(s32 index, u32 value, s32 frames, s32 count);
void scene_sprite_create(void *scene, s32 w, s32 h, s32 index);
void scene_sprite_delete(void *scene, s32 which);
void xform_scale_to(void *pose, igVec4f *scale, s32 time, s32 mode);
void xform_turn_to_angles(void *pose, igVec4f *angles, s32 time, s32 mode);
void effect_list_remove_slot(void *list, s32 index);
void snd_positional_update(void);
void snd_voice_song_apply_volume(SndSong *volume);
void snd_cmd_voice_set_volume(void);
void snd_cmd_song_volume(void);
void snd_cmd_voice_song(void);
void snd_cmd_song(void);
void snd_cmd_voice_song_ramp(void);
void snd_cmd_driver_song_ramp(void);
void sprite_animate_corner_color(void *sprite, s32 index, ColorRGBA *color, s32 frames, s32 packed);
void snd_channel_free(u8 channel);
s32 snd_channel_play(s32 sound, u8 time, u8 volume, u8 pan, u16 delay);
s32 sceSifCheckStatRpc(void *client);
s32 sceSifCallRpc(void *client, u32 cmd, s32 mode, void *send, s32 sendSize, void *recv, s32 recvSize,
void *done, void *arg);
s32 sceSdRemote(s32 arg, s32 command, ...);
void *SifAllocIopHeap(s32 size);
s32 func_00289DA8(void *p);

s32 snd_voice_songs_stream(void); s32 snd_voice_song_fill(SndSong *song); void snd_load_queue_update(void);


void snd_voice_songs_stop(void); s32 snd_sound_play(void); 
void snd_channel_stop(s32 sound, u16 time);
s32 func_002FF750(s32 sound, u8 time, u8 volume, u8 pan, u16 delay, u16 handle);

s32 snd_voice_count_queued(void); s32 snd_cmd_driver_song_load(void); 
s32 snd_cmd_voice_song_load(void); s32 snd_cmd_voice_song_play(void);  

s32 snd_voice_song_ramp_up(SndSong *volume);
s32 snd_voice_song_ramp_down(SndSong *volume);
s32 snd_rpc_call(u32 cmd, void *arg, s32 mode);
s32 snd_song_is_playing(s32 group, s32 song);

s32 snd_queue_command(s32 command);

void snd_driver_song_stop(void);
s32 snd_channel_play_scaled(s32 sound, f32 volume, u8 pan, u16 delay);

void snd_buffer_free(void);
void snd_buffer_alloc(void);

s32 snd_load_queue_add(s32 state, s32 dst, s32 src, s32 word14, s32 size, s32 word20);

void snd_effect_on(void);
void snd_voice_song_stop(SndSong *volume);
s32 snd_sound_stop(s32 sound);



void snd_cmd_loaded_song_volume(void);
void snd_cmd_loaded_song(void);
void snd_cmd_song_ramp(void);
s32 script_op_screen_light_set_rect(void);
s32 script_op_screen_light_set_color(void);
s32 script_op_screen_light_set_colors(void);
s32 script_op_screen_light_set_alpha(void);
s32 script_op_screen_light_set_blend(void);
s32 script_op_nop_4162D0_13(void);
s32 script_op_screen_light_setup(void);
s32 script_op_screen_light_set_pass(void);
s32 script_op_screen_sprite_toggle(void);
s32 script_op_screen_sprite_fade_alpha(void);
s32 script_op_nop_4162D0_18(void);
s32 script_op_screen_sprite_scale(void);
s32 script_op_screen_sprite_turn(void);
s32 script_op_nop_4162D0_21(void);
s32 script_op_effect_remove(void);
s32 script_op_screen_light_grey_toggle(void);
s32 snd_volume_ramps_update(void);
s32 snd_driver_song_ramp_up(void);
s32 snd_driver_song_ramp_down(void);
s32 snd_update(void);
s32 snd_queue_dispatch(void);
s32 snd_buffer_alloc_reset(void);
s32 snd_buffer_free_reset(void);
s32 func_002FF9E0(void);
s32 snd_driver_song_play(void);
}

/* Screen light opcode: sets light op[2]'s rectangle from x, y, w, h (16-bit operands), animated
 * over a 16-bit frame count (light_set_rect). */
#ifdef NON_MATCHING
s32 script_op_screen_light_set_rect(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_screen_light_set_rect);
#endif

/* Screen light opcode: sets light op[2]'s colour from the RGBA operands over a frame count
 * (light_set_color). */
#ifdef NON_MATCHING
s32 script_op_screen_light_set_color(void) {
    u8 *op = g_script_data.code;
    ColorRGBA color;
    color.r = op[3];
    color.g = op[4];
    color.b = op[5];
    color.a = op[6];
    g_script_data.pos = 0xA;
    light_set_color(op[2], &color, (u16)(op[7] | (op[8] << 8)), op[9]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_screen_light_set_color);
#endif

/* Screen light opcode: sets light op[2]'s four corner colours over a frame count
 * (light_set_colors). */
#ifdef NON_MATCHING
s32 script_op_screen_light_set_colors(void) {
    u8 *op = g_script_data.code;
    ColorRGBA colors[4];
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
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_screen_light_set_colors);
#endif

/* Screen light opcode: sets light op[2]'s alpha over a frame count (light_set_alpha). */
#ifdef NON_MATCHING
s32 script_op_screen_light_set_alpha(void) {
    u8 *op = g_script_data.code;
    light_set_alpha(op[2], op[3], (u16)(op[4] | (op[5] << 8)), (u16)(op[6] | (op[7] << 8)));
    g_script_data.pos = 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_screen_light_set_alpha);
#endif

/* Screen light opcode: sets light code[2]'s blend bits to (code[3] + 1) << 29 (light_set_blend). */
s32 script_op_screen_light_set_blend(void) {
    light_set_blend(g_script_data.code[2], (g_script_data.code[3] + 1) << 29);
    g_script_data.pos = 4;
    return 1;
}

/* Skips its one operand byte and does nothing else. */
s32 script_op_nop_4162D0_13(void) {
    g_script_data.pos += 5;
    return 1;
}

/* Screen light opcode: sets up light op[2] at once: rectangle, colour, blend bits and list
 * (light_set_rect, light_set_color, light_set_blend, light_set_list), with no animation. */
#ifdef NON_MATCHING
s32 script_op_screen_light_setup(void) {
    u8 *op = g_script_data.code;
    s32 rect[4];
    ColorRGBA color;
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
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_screen_light_setup);
#endif

/* Screen light opcode: sets light code[2]'s pass, a signed byte (light_set_pass). */
s32 script_op_screen_light_set_pass(void) {
    light_set_pass(g_script_data.code[2], (s8)g_script_data.code[3]);
    g_script_data.pos += 2;
    return 1;
}

/* With op[0] set, makes the scene's first sprite (g_scene 0x185DC, scene_sprite_create slot 0) at
 * 640 x 448, the whole screen; with op[0] clear, deletes it (scene_sprite_delete). Opcodes 17, 19 and
 * 20 of this table fade, scale and turn that sprite. */
s32 script_op_screen_sprite_toggle(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        scene_sprite_create(g_scene, 0x280, 0x1C0, 0);
    } else {
        scene_sprite_delete(g_scene, 0);
    }
    g_script_data.pos += 1;
    return 1;
}

/* Fades the alpha of the screen sprite's four corner colours (g_scene 0x185DC, made by
 * script_op_screen_sprite_toggle) to op[0] over op[1..2] frames with the mode op[3..4], keeping their RGB
 * (sprite_animate_corner_color); nothing without the sprite. */
#ifdef NON_MATCHING
s32 script_op_screen_sprite_fade_alpha(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 alpha = op[0];
    u16 frames = op[1] | (op[2] << 8);
    u16 packed = op[3] | (op[4] << 8);
    if (g_scene->overlay) {
        s32 i;
        for (i = 0; i < 4; i++) {
            ColorRGBA color;
            *(s32 *)&color = *(s32 *)((char *)g_scene->overlay + i * 4 + 0x90);
            color.a = alpha;
            sprite_animate_corner_color(g_scene->overlay, i, &color, frames, packed);
        }
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_screen_sprite_fade_alpha);
#endif

s32 script_op_nop_4162D0_18(void) {
    return 1;
}

/* Scales the screen sprite (g_scene 0x185DC) to x op[0..1] / 256 and y op[2..3] / 256 over the
 * time op[4..5] with the mode op[6..7] (xform_scale_to); nothing without the sprite. */
#ifdef NON_MATCHING
s32 script_op_screen_sprite_scale(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    void *overlay = g_scene->overlay;
    s16 y = op[2] | (op[3] << 8);
    if (overlay) {
        igVec4f scale;
        scale.x = (s16)(op[0] | (op[1] << 8)) / 256.0f;
        scale.y = y / 256.0f;
        scale.z = 1.0f;
        scale.w = 1.0f;
        xform_scale_to(overlay, &scale, (u16)(op[4] | (op[5] << 8)), (u16)(op[6] | (op[7] << 8)));
    }
    g_script_data.pos += 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_screen_sprite_scale);
#endif

/* Turns the screen sprite (g_scene 0x185DC) about z to op[0..1] / 1000 over the time op[2..3]
 * with the mode op[4..5] (xform_turn_to_angles); nothing without the sprite. */
#ifdef NON_MATCHING
s32 script_op_screen_sprite_turn(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    void *overlay = g_scene->overlay;
    if (overlay) {
        igVec4f angles;
        angles.x = 0.0f;
        angles.y = 0.0f;
        angles.z = (s16)(op[0] | (op[1] << 8)) / 1000.0f;
        angles.w = 1.0f;
        xform_turn_to_angles(overlay, &angles, (u16)(op[2] | (op[3] << 8)), (u16)(op[4] | (op[5] << 8)));
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", script_op_screen_sprite_turn);
#endif

s32 script_op_nop_4162D0_21(void) {
    return 1;
}

/* Deletes the effect in slot op[0] of g_effect_list, or every effect when op[0] is negative
 * (effect_list_remove_slot with the signed byte). */
s32 script_op_effect_remove(void) {
    effect_list_remove_slot(g_effect_list, (s8)g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 1;
}

/* With op[0] set, gives screen light 0 the grey 0x40 (alpha 0xFF), the list value 0x30 and the
 * whole 640 x 448 screen as its rectangle; with op[0] clear, makes its colour 0 (all channels).
 * Its look depends on light 0's blend, which this opcode leaves as it is. */
s32 script_op_screen_light_grey_toggle(void) {
    ColorRGBA color;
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

/* Runs one frame of the volume ramps: for each of the two voice songs g_snd_voice_songs and for the
 * driver song g_snd_driver_song, status 0x82 ramps up and 0x83 ramps down. Returns 1. */
#ifdef NON_MATCHING
s32 snd_volume_ramps_update(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        SndSong *volume = &g_snd_voice_songs[i];
        switch ((u16)volume->status) {
        case 0x82:
            snd_voice_song_ramp_up(volume);
            break;
        case 0x83:
            snd_voice_song_ramp_down(volume);
            break;
        }
    }
    switch ((u16)g_snd_driver_song.status) {
    case 0x82:
        snd_driver_song_ramp_up();
        break;
    case 0x83:
        snd_driver_song_ramp_down();
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_volume_ramps_update);
#endif

/* One frame of the driver song's ramp up: moves the level (16.16) towards the target over the
 * frames left, then sends it as the song volume (RPC 0x04080000) with the stereo bit (0x011E0000);
 * at the target, status 0x81. Returns 1. */
#ifdef NON_MATCHING
s32 snd_driver_song_ramp_up(void) {
    if (g_snd_driver_song.time != 0) {
        g_snd_driver_song.time -= 1;
    }
    if (g_snd_driver_song.cur >= g_snd_driver_song.target || g_snd_driver_song.time == 0) {
        g_snd_driver_song.cur = g_snd_driver_song.target;
        g_snd_driver_song.status = 0x81;
    } else {
        s32 v = (g_snd_driver_song.cur << 16) | g_snd_driver_song.frac;
        v += ((g_snd_driver_song.target << 16) - v) / g_snd_driver_song.time;
        g_snd_driver_song.frac = v & 0xFFFF;
        g_snd_driver_song.cur = v >> 16;
        if (g_snd_driver_song.cur >= 0x80) {
            g_snd_driver_song.cur = 0x7F;
        }
        D_004FD740[1] = g_snd_driver_song.cur;
        snd_rpc_call(0x04080000, D_004FD740, 0);
        snd_rpc_call(0x011E0000, (void *)(g_settings & 1), 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_driver_song_ramp_up);
#endif

/* One frame of the driver song's ramp down, as snd_driver_song_ramp_up; when it ends at level 0 with 0x0C
 * clear, status 0x85 and the song stops (snd_driver_song_stop). Returns 1. */
#ifdef NON_MATCHING
s32 snd_driver_song_ramp_down(void) {
    if (g_snd_driver_song.time != 0) {
        g_snd_driver_song.time -= 1;
    }
    if (g_snd_driver_song.cur <= g_snd_driver_song.target || g_snd_driver_song.time == 0) {
        if (g_snd_driver_song.cur <= 0 && g_snd_driver_song.unk0C == 0) {
            g_snd_driver_song.status = 0x85;
            snd_driver_song_stop();
        } else {
            g_snd_driver_song.status = 0x81;
            g_snd_driver_song.cur = g_snd_driver_song.target;
        }
    } else {
        s32 v = (g_snd_driver_song.cur << 16) | g_snd_driver_song.frac;
        v -= (v - (g_snd_driver_song.target << 16)) / g_snd_driver_song.time;
        g_snd_driver_song.frac = v & 0xFFFF;
        g_snd_driver_song.cur = v >> 16;
        if (g_snd_driver_song.cur > 0x7F) {
            g_snd_driver_song.cur = 0x7F;
        }
        D_004FD780[1] = g_snd_driver_song.cur;
        snd_rpc_call(0x04080000, D_004FD780, 0);
        snd_rpc_call(0x011E0000, (void *)(g_settings & 1), 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_driver_song_ramp_down);
#endif

/* One frame of a voice song's ramp up: moves the level (16.16) towards the target over the frames
 * left and writes it to the voices (snd_voice_song_apply_volume); at the target, status 0x81. Returns 1. */
#ifdef NON_MATCHING
s32 snd_voice_song_ramp_up(SndSong *volume) {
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
        snd_voice_song_apply_volume(volume);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_voice_song_ramp_up);
#endif

/* One frame of a voice song's ramp down, as snd_voice_song_ramp_up; when it ends at level 0 with 0x0C
 * clear, status 0x85 and the song stops (snd_voice_song_stop). Returns 1. */
#ifdef NON_MATCHING
s32 snd_voice_song_ramp_down(SndSong *volume) {
    if (volume->time != 0) {
        volume->time -= 1;
    }
    if (volume->cur <= volume->target || volume->time == 0) {
        if (volume->cur <= 0 && volume->unk0C == 0) {
            volume->status = 0x85;
            snd_voice_song_stop(volume);
        } else {
            volume->status = 0x81;
            volume->cur = volume->target;
            snd_voice_song_apply_volume(volume);
        }
    } else {
        s32 v = (volume->cur << 16) | volume->frac;
        v -= (v - (volume->target << 16)) / volume->time;
        volume->frac = v & 0xFFFF;
        volume->cur = v >> 16;
        if (volume->cur > 0x7F) {
            volume->cur = 0x7F;
        }
        snd_voice_song_apply_volume(volume);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_voice_song_ramp_down);
#endif

#ifdef NON_MATCHING
/* Writes a voice song's level (0-127 scaled to 0x3FFF) to its two SPU2 voices (VOLL/VOLR,
 * sceSdRemote params 0x000/0x100): voiceL fully left and voiceR fully right in stereo (g_settings
 * bit 0), else half on both sides of each voice. */
void snd_voice_song_apply_volume(SndSong *volume) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_voice_song_apply_volume);
#endif

/* Streams the two voice songs (g_snd_voice_songs) each frame for snd_update, for each one with a
 * stream buffer (0x38), a group below 0x80 and a status from 0x80 to 0x85:
 * - on its frames (song 0 when the frame count D_00493378 % 3 is 0, song 1 when it is 1; masks
 *   D_00416340), when the half named by 0x13 is filled (bit in 0x11) and the level is not 0, and
 *   the IOP is ready (RPC 0x040D0000), sends 0x8000 bytes at the stream offset 0x44 and 0x8000
 *   bytes 0x10000 past it to the two halves of the IOP block at 0x28 + 4 * byte 0x10
 *   (func_00282EE0, func_00283020, RPC 0x040C0000), then steps
 *   0x10 (0-3), 0x13 and the stream offset 0x44;
 * - otherwise fills the half named by 0x12 from the source (snd_voice_song_fill) once the file
 *   read 0x48 is done (file_load_done), and when the source is used up starts reading the next
 *   0x10000 bytes of entry group & 0x7F of archive 0x1B (file_load_start_at, sector 2 * 0x24, into
 *   D_004DD740 + song * 0x10000); at the end of the file it goes on from 0x1C (the loop point) or,
 *   when that is -1, stops reading. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_voice_songs_stream);

/* Copies a voice song's data into its SPU2 stream buffer in 16-byte ADPCM blocks (left half at the
 * offset, right half 0x10000 above, written through the uncached segment 0x20000000) until the
 * 0x8000-byte buffer is full or the data runs out, following the blocks' loop flags (byte 1 bits
 * 0 and 2). Returns the write offset. */
#ifdef NON_MATCHING
s32 snd_voice_song_fill(SndSong *song) {
    u8 *buf = song->stream + (song->buffer << 15) + 0x20000000;
    s32 offset = song->unk20;
    __int128 *src = song->src;
    u8 *block;
    u8 *right;
    u8 *flag;
    s32 flags;

    while (offset < 0x8000) {
        if (song->left == 0) {
            song->unk20 = offset;
            break;
        }
        block = buf + offset;
        right = block + 0x10000;
        flag = block + 1;
        *(__int128 *)block = src[0];
        *(__int128 *)right = src[1];
        song->left -= 0x20;
        flags = block[1];
        src += 2;
        if (flags & 4) {
            *flag = flags & 2;
            block[0x10001] &= 2;
            song->unk1C = song->unk24;
        } else if ((flags & 1) && offset + 0x10 < 0x8000) {
            if (buf[offset + 1] & 2) {
                buf[offset + 1] &= 2;
                buf[offset + 0x10001] &= 2;
                offset += 0x10;
                song->unk20 = offset;
                song->unk24 = song->unk1C;
                song->left = 0;
            } else {
                song->unk20 = 0;
                song->unk24 = -1;
                offset += 0x10;
                song->left = 0;
            }
            break;
        }
        offset += 0x10;
        song->unk24 += 0x10;
    }
    song->src = src;
    return offset;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_voice_song_fill);
#endif

/* Sends the queued sound loads to the IOP in DMA chunks, one step a call on the frames where the
 * frame count D_00493378 % 3 is 2 (snd_update calls it each frame). It works on the first used
 * slot of g_snd.loads (snd_load_queue_add), whose word 0 holds a state in its low halfword and a
 * driver command in its high one; the other words are the total size (0x04), the bytes sent
 * (0x08), the EE source (0x0C), the IOP destination (0x10) and a word moved with them (0x14).
 * - State 2: once sceSifCheckStatRpc finds g_snd_rpc_client idle, adds the last chunk's size to
 *   0x08, 0x0C and 0x14 and drops to state 1.
 * - State 1: fills the sceSifDmaData at g_snd_load_dma (source, destination, size at most 0x10000,
 *   mode 0), runs FlushCache(0) and sceSifSetDma and waits on sceSifDmaStat; the slot is freed
 *   (g_snd_load_count less one) when 0x14 is -1 or the size is all sent, else it goes to state 2.
 *   A non-zero command is then sent with snd_rpc_call(command, slot, 1).
 * - Any other state frees the slot. */
#ifdef NON_MATCHING
void snd_load_queue_update(void) {
    if (!g_snd_load_dma_ready) {
        g_snd_load_dma_id = 0;
        g_snd_load_dma_ready = 1;
    }
    if (((1 << (D_00493378 % 3)) & 4) && g_snd_load_count != 0) {
        s32 i;
        for (i = 0; i < 8; i++) {
            if (g_snd.loads[i].unk00 != 0) {
                u32 left;
                s32 command;
                switch (g_snd.loads[i].state) {
                case 2:
                    if (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
                        return;
                    }
                    g_snd.loads[i].unk08 += g_snd_load_dma.size;
                    g_snd.loads[i].unk0C += g_snd_load_dma.size;
                    g_snd.loads[i].unk14 += g_snd_load_dma.size;
                    g_snd.loads[i].unk00--;
                case 1:
                    g_snd_load_dma.data = g_snd.loads[i].unk0C;
                    g_snd_load_dma.addr = g_snd.loads[i].unk10;
                    g_snd_load_dma.mode = 0;
                    left = g_snd.loads[i].unk04 - g_snd.loads[i].unk08;
                    if (left > 0x10000) {
                        g_snd_load_dma.size = 0x10000;
                    } else {
                        g_snd_load_dma.size = left;
                    }
                    FlushCache(0);
                    g_snd_load_dma_id = sceSifSetDma(&g_snd_load_dma, 1);
                    command = g_snd.loads[i].unk00 & 0xFFFF0000;
                    while (sceSifDmaStat(g_snd_load_dma_id) >= 0) {
                    }
                    if (g_snd.loads[i].unk14 == -1 || g_snd.loads[i].unk04 == g_snd_load_dma.size + g_snd.loads[i].unk08) {
                        g_snd.loads[i].unk00 = 0;
                        g_snd_load_count--;
                    } else {
                        g_snd.loads[i].unk00++;
                    }
                    if (command != 0) {
                        snd_rpc_call(command, &g_snd.loads[i], 1);
                    }
                    return;
                default:
                    g_snd.loads[i].unk00 = 0;
                    g_snd_load_count--;
                    return;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_load_queue_update);
#endif

/* Adds a load to the first free one of the eight load slots of g_snd (word 0 non-zero marks a
 * used slot) and counts it in g_snd_load_count. Returns 1, or 0 when eight are queued. */
s32 snd_load_queue_add(s32 state, s32 dst, s32 src, s32 word14, s32 size, s32 word20) {
    if (g_snd_load_count < 8) {
        s32 i;
        for (i = 0; i < 8; i++) {
            if (g_snd.loads[i].unk00 == 0) {
                g_snd.loads[i].unk00 = state;
                g_snd.loads[i].unk04 = size;
                g_snd.loads[i].unk08 = 0;
                g_snd.loads[i].unk0C = src;
                g_snd.loads[i].unk10 = dst;
                g_snd.loads[i].unk14 = word14;
                g_snd.loads[i].unk20 = word20;
                g_snd_load_count += 1;
                break;
            }
        }
        return 1;
    }
    return 0;
}

/* Calls the sound driver on the IOP: waits for the RPC client g_snd_rpc_client, then sends cmd; a top
 * byte below 2 sends arg itself in g_snd_rpc_buffer, otherwise arg is a buffer of top byte * 16 bytes.
 * Returns the first reply word. */
s32 snd_rpc_call(u32 cmd, void *arg, s32 mode) {
    u32 size;
    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
    }
    size = cmd >> 24;
    if (size > 1) {
        sceSifCallRpc(g_snd_rpc_client, cmd, mode, arg, size * 0x10, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
    } else {
        g_snd_rpc_buffer = (s32)arg;
        sceSifCallRpc(g_snd_rpc_client, cmd, mode, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
    }
    return g_snd_rpc_buffer;
}

/* Sets the master volume (sceSdRemote 0x0980/0x0A80, MVOLL/MVOLR) of both SPU2 cores to the low 16
 * bits of value: the game sound system's copy of snd_set_master_volume (the movie stream's),
 * unrolled. snd_voice_songs_stream sets 0x3FFF; script_op_restart_game, the restart opcode, sets 0. */
#ifdef NON_MATCHING
void snd_game_set_master_volume(s32 value) {
    s32 v = value & 0xFFFF;
    sceSdRemote(1, 0x8010, 0x980, v);
    sceSdRemote(1, 0x8010, 0xA80, v);
    sceSdRemote(1, 0x8010, 0x981, v);
    sceSdRemote(1, 0x8010, 0xA81, v);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_game_set_master_volume);
#endif

/* Returns 1 when song (group, song) is playing: groups below 0x80 are checked against the current
 * voice song g_snd_voice_song, groups from 0x80 against the driver song g_snd_driver_song (group & 0x7F);
 * status 0x81 means playing. */
s32 snd_song_is_playing(s32 group, s32 song) {
    s32 id = group & 0xFF;
    if (id < 0x80) {
        if (g_snd_voice_song->status == 0x81 && g_snd_voice_song->group == id && g_snd_voice_song->song == (song & 0xFF)) {
            return 1;
        }
    } else if (g_snd_driver_song.status == 0x81 && g_snd_driver_song.group == (id & 0x7F) && g_snd_driver_song.song == (song & 0xFF)) {
        return 1;
    }
    return 0;
}

/* Starts the sound system: loads the IOP modules LIBSD, SDRDRV, MODMIDI, MODSEIN, MODHSYN and
 * SNDCTLTX from the disc's IRX folder, binds the RPC client g_snd_rpc_client and resets the command queue, the
 * songs and the channels. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_init);

/* The sound system's per-frame update: snd_positional_update, the volume ramps (snd_volume_ramps_update), the load
 * work (snd_voice_songs_stream, snd_load_queue_update), one queued command (snd_queue_dispatch), and counts D_0049D6A8's
 * float timer down by the frame step. Returns 1. */
#ifdef NON_MATCHING
s32 snd_update(void) {
    f32 step;
    f32 left;
    snd_positional_update();
    snd_volume_ramps_update();
    snd_voice_songs_stream();
    snd_load_queue_update();
    snd_queue_dispatch();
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
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_update);
#endif

s32 snd_queue_command(s32 command) {
    s32 *p;
    if (g_snd_queue_count == 0x3F) {
        return 0;
    }
    p = g_snd_queue_write;
    g_snd_queue_write = p + 1;
    *p = command;
    if (g_snd_queue_write == g_snd_queue_current) {
        g_snd_queue_write = g_snd_queue;
    }
    g_snd_queue_count += 1;
    return 1;
}

s32 snd_queue_free(void) {
    return 0x3F - g_snd_queue_count;
}

/* Runs the command at the read pointer of the sound command queue: copies it to g_snd_queue_current and
 * calls entry (top byte) of the 26-entry table g_snd_cmd_handlers. Returns the handler's result, or 0 when
 * the queue is empty or the kind is out of range. */
s32 snd_queue_dispatch(void) {
    if (g_snd_queue_count != 0) {
        u32 kind;
        g_snd_queue_current[0] = *g_snd_queue_read;
        kind = (u32)g_snd_queue_current[0] >> 24;
        if (kind < 0x1A) {
            return g_snd_cmd_handlers[kind]();
        }
    }
    return 0;
}

/* Turns the SPU2 effect (reverb) on for both cores: effect volume EVOLL/EVOLR to 0x1428 (core 0)
 * and 0x2850 (core 1), voices 0-18 sent to the effect (VMIXEL/VMIXER) and voices 19-23 dry
 * (VMIXL/VMIXR). */
#ifdef NON_MATCHING
void snd_effect_on(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_effect_on);
#endif

/* Turns the SPU2 effect off for both cores: effect volume and effect sends 0, every voice dry. */
#ifdef NON_MATCHING
void snd_effect_off(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_effect_off);
#endif

/* Frees the IOP buffers of a sound channel: 0x80 frees the driver song's (D_0049BF48, D_0049BF50);
 * otherwise channel ch's sound id becomes 0xFFFF and its heap block D_0049C034[ch] and shared
 * blocks are freed. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_channel_free);

/* Stops the driver song (RPC 0x01070000) and frees its IOP buffers (snd_channel_free(0x80)). */
void snd_driver_song_stop(void) {
    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
    }
    g_snd_rpc_buffer = 0;
    sceSifCallRpc(g_snd_rpc_client, 0x01070000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
    snd_channel_free(0x80);
}

/* Stops a voice song: sends command 0x040F0000 with its index in g_snd_voice_songs, clears its state,
 * sets status 0x80 and frees its four IOP heap blocks. */
inline void snd_voice_song_stop(SndSong *volume) {
    s32 i;
    D_004FD850[8] = volume - g_snd_voice_songs;
    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
    }
    sceSifCallRpc(g_snd_rpc_client, 0x040F0000, 0, (void *)D_004FD850, 0x40, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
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

/* Stops the current voice song g_snd_voice_song and the record after it (snd_voice_song_stop on each). */
#ifdef NON_MATCHING
void snd_voice_songs_stop(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        snd_voice_song_stop(&g_snd_voice_song[i]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_voice_songs_stop);
#endif

/* Plays a sound effect, sound = id << 8 | bank: takes a free entry of the eight started sounds at
 * g_snd 0x3DC, sends it to the driver (RPC 0x04120000, then 0x01130000) and records id, bank
 * and level. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_sound_play);

/* Stops every started sound that matches sound (id << 8 | bank) through RPC 0x01140000 with its
 * entry + 1, and frees the entry. Returns 1. */
#ifdef NON_MATCHING
s32 snd_sound_stop(s32 sound) {
    s32 i;
    u16 id = sound >> 8;
    u8 bank = sound;
    if (id != 0xFF && bank != 0xFF) {
        for (i = 0; i < 8; i++) {
            if (g_snd.soundIds[i] == id && g_snd.soundBanks[i] == bank) {
                while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
                }
                g_snd_rpc_buffer = i + 1;
                sceSifCallRpc(g_snd_rpc_client, 0x01140000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
                g_snd.soundIds[i] = 0xFF;
                g_snd.soundBanks[i] = 0xFF;
                g_snd.soundLevels[i] = 0;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_sound_stop);
#endif

/* Stops every started sound (RPC 0x01140000 per used entry) and frees the entries. Returns 1. */
s32 snd_sound_stop_all(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (g_snd.soundIds[i] != 0xFF && g_snd.soundBanks[i] != 0xFF) {
            while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
            }
            g_snd_rpc_buffer = i + 1;
            sceSifCallRpc(g_snd_rpc_client, 0x01140000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
            g_snd.soundIds[i] = 0xFF;
            g_snd.soundBanks[i] = 0xFF;
            g_snd.soundLevels[i] = 0;
        }
    }
    return 1;
}

/* Plays sound on the channel that holds it at a volume from 0.0 to 1.0, with a 0x3C fade
 * (snd_channel_play). Returns 1. */
s32 snd_channel_play_scaled(s32 sound, f32 volume, u8 pan, u16 delay) {
    snd_channel_play(sound, 0x3C, (s32)(127.0f * volume) & 0xFF, pan, delay);
    return 1;
}

/* Plays sound (id << 8 | low byte) on the channel whose id is id | 0x8000: RPC 0x04180000 with
 * word 0 = 0, the channel + 6, volume scaled by D_0049D6B8 (at most 0x7F), pan (0x40 in mono),
 * time and delay. Returns the volume. */
#ifdef NON_MATCHING
s32 snd_channel_play(s32 sound, u8 time, u8 volume, u8 pan, u16 delay) {
    u16 id;
    s32 i;
    u8 lo;

    id = sound >> 8;
    lo = sound;

    if (!(g_settings & 1)) {
        pan = 0x40;
    }
    for (i = 0; i < 5; i++) {
        if ((id | 0x8000) == g_snd.channelSounds[i]) {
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
            while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
            }
            sceSifCallRpc(g_snd_rpc_client, 0x04180000, 0, (void *)D_004FD8D0, 0x40, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
            break;
        }
    }
    return volume;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_channel_play);
#endif

/* Stops the sound on the channel that holds sound: a time of 0xFFFF stops it at once (RPC
 * 0x04180000 word 0 = 2), any other time fades it out (word 0 = 1). */
#ifdef NON_MATCHING
void snd_channel_stop(s32 sound, u16 time) {
    u16 id;
    s32 i;
    u8 lo;

    id = sound >> 8;
    lo = sound;
    for (i = 0; i < 5; i++) {
        if ((id | 0x8000) == g_snd.channelSounds[i]) {
            if (time == 0xFFFF) {
                D_004FD910[0] = 2;
                D_004FD910[8] = i + 6;
                D_004FD910[2] = 0x11223344;
                while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
                }
                sceSifCallRpc(g_snd_rpc_client, 0x04180000, 0, (void *)D_004FD910, 0x40, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
            } else {
                D_004FD910[0] = 1;
                D_004FD910[8] = i + 6;
                D_004FD910[2] = time + 0x11223344;
                D_004FD910[1] = lo;
                while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
                }
                sceSifCallRpc(g_snd_rpc_client, 0x04180000, 0, (void *)D_004FD910, 0x40, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
            }
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_channel_stop);
#endif

/* Stops at once the sound of every channel that holds one (RPC 0x04180000, word 0 = 2). */
void snd_channel_stop_all(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (g_snd.channelSounds[i] != 0xFFFF) {
            s32 command[16];
            command[0] = 2;
            command[8] = i + 6;
            command[2] = 0x11223344;
            while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
            }
            sceSifCallRpc(g_snd_rpc_client, 0x04180000, 0, (void *)command, 0x40, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
        }
    }
}

/* As snd_channel_play through RPC 0x04190000 with handle in word 0 and without the channel's buffer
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
        if ((id | 0x8000) == g_snd.channelSounds[i]) {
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
            while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
            }
            sceSifCallRpc(g_snd_rpc_client, 0x04190000, 0, (void *)D_004FD950, 0x40, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
            break;
        }
    }
    return volume;
}

/* Allocates the 0x50000-byte IOP buffer g_snd_buffer if there is none and clears D_0049D6A8's two
 * words and two floats. Returns 1. */
s32 snd_buffer_alloc_reset(void) {
    if (g_snd_buffer == NULL) {
        g_snd_buffer = SifAllocIopHeap(0x50000);
    }
    D_0049D6A8.unk00 = 0;
    D_0049D6A8.unk04 = 0;
    D_0049D6A8.unk08 = 0.0f;
    D_0049D6A8.unk0C = 0.0f;
    return 1;
}

/* Frees the IOP buffer g_snd_buffer if there is one and clears D_0049D6A8's two floats. Returns 1. */
s32 snd_buffer_free_reset(void) {
    if (g_snd_buffer != NULL) {
        func_00289DA8(g_snd_buffer);
        g_snd_buffer = NULL;
    }
    D_0049D6A8.unk08 = 0.0f;
    D_0049D6A8.unk0C = 0.0f;
    return 1;
}

/* Asks the driver whether a voice (speech, queue kind 0x0C) is playing (RPC 0x011B0000); returns 1
 * when the reply is non-zero. */
s32 snd_voice_is_playing(void) {
    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
    }
    g_snd_rpc_buffer = 0;
    sceSifCallRpc(g_snd_rpc_client, 0x011B0000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
    return g_snd_rpc_buffer != 0;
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
void snd_voice_cancel_queued(void) {
    D_0049D6A8.unk00 = 0;
    D_0049D6A8.unk04 = 1;
    if (g_snd_queue_count != 0) {
        s32 *p = g_snd_queue_read + 1;
        s32 i;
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
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_voice_cancel_queued);
#endif

/* Stops the playing voice: clears D_0049D6A8's float timer and sends RPC 0x011D0000. Returns 1. */
s32 snd_voice_stop(void) {
    D_0049D6A8.unk08 = 0.0f;
    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
    }
    g_snd_rpc_buffer = 0;
    sceSifCallRpc(g_snd_rpc_client, 0x011D0000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
    return 1;
}

/* Frees the 0x50000-byte IOP buffer g_snd_buffer if there is one (the movie opcode script_op_movie_play
 * does this before playing). */
void snd_buffer_free(void) {
    if (g_snd_buffer != NULL) {
        func_00289DA8(g_snd_buffer);
        g_snd_buffer = NULL;
    }
}

/* Allocates the 0x50000-byte IOP buffer g_snd_buffer if there is none. */
void snd_buffer_alloc(void) {
    if (g_snd_buffer == NULL) {
        g_snd_buffer = SifAllocIopHeap(0x50000);
    }
}

#ifdef NON_MATCHING
/* Counts the queued commands (the ring g_snd_queue-g_snd_queue_current from its read pointer) whose top
 * byte is 0x0C. */
s32 snd_voice_count_queued(void) {
    u8 count = g_snd_queue_count;
    s32 n = 0;

    if (count != 0) {
        s32 *p;
        s32 i;

        if ((p = g_snd_queue_read) == g_snd_queue_current) {
            p = g_snd_queue;
        }
        for (i = 0; i < count; i++) {
            if ((*p & 0xFF000000) == 0x0C000000) {
                n++;
            }
            p++;
            if (p == g_snd_queue_current) {
                p = g_snd_queue;
            }
        }
    }
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_voice_count_queued);
#endif

/* Sound command kind 0x00 (entry 0 of g_snd_cmd_handlers; the song opcodes queue it for groups from
 * 0x80, before kind 0x01, snd_driver_song_play): loads song group `byte 1` of the command word into
 * the driver song g_snd_driver_song in five steps (state D_0049BE94, jtbl_00441650); returns 1.
 * - 0: holds the queue while the song state g_snd_driver_song_status is 0x83; a song in state
 *   0x81-0x85 is stopped (RPC 0x01070000, snd_channel_free(0x80)) and the state set to 0x80; four
 *   SPU2 voice parameters are set (sceSdRemote), the group and song bytes kept (also in
 *   D_0049D6BA/D_0049D6BB) and entry group & 0x7F of archive 0x1D is read (file_load_start).
 * - 1: once read, sends RPC 0x01090000, turns the file's leading offset words into pointers,
 *   frees g_snd_buffer and queues words 1..2 for the IOP (0x04030001 to 0xD5010,
 *   snd_load_queue_add) in a heap block of at most 0x10000 bytes; when no block is free it drops
 *   the command instead.
 * - 2: waits for the loads (g_snd_load_count) and frees that block.
 * - 3: queues words 0..1 (0x04020001, block kept in D_0049BF48) and the body from word 2
 *   (0x04040001, block in D_0049BF50), and stores each song's IOP address in g_snd's table at
 *   0x3D0 from entry 1 on, the table snd_driver_song_play indexes by the song byte.
 * - 4: once loaded, frees the file, takes g_snd_buffer back and drops the command. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_cmd_driver_song_load);

/* Command handler: plays driver song (low byte of the command) from its IOP block D_0049BF50[song]
 * with RPC 0x01050000, sets the driver song's status to 0x81 and drops the command from the queue.
 * Returns 1. */
s32 snd_driver_song_play(void) {
    g_snd.driverSong.song = (u8)g_snd.head[0];
    D_004FDA10 = g_snd.songBlocks[g_snd.driverSong.song];
    while (sceSifCheckStatRpc(g_snd_rpc_client) != 0) {
    }
    g_snd_rpc_buffer = 0;
    sceSifCallRpc(g_snd_rpc_client, 0x01050000, 0, (void *)&g_snd_rpc_buffer, 0x10, (void *)&g_snd_rpc_buffer, 0x40, NULL, NULL);
    g_snd.driverSong.status = 0x81;
    g_snd.head[1] = 0;
    if (g_snd.count != 0) {
        g_snd.rd += 1;
        if (g_snd.rd == g_snd.head) {
            g_snd.rd = g_snd.ring;
        }
        g_snd.count -= 1;
    }
    return 1;
}

/* Sound command kind 0x02 (entry 2 of g_snd_cmd_handlers; the song opcodes queue it for groups
 * below 0x80, before kind 0x03 starts the song): loads song `group << 8 | song` into the current
 * voice song g_snd_voice_song in three steps (state D_0049BE94, jtbl_00441670); returns 1.
 * - 0: a set that is playing or ramping (status 0x81-0x85) is stopped as snd_voice_song_stop does
 *   (RPC 0x040F0000, IOP blocks at 0x28 freed); four SPU2 voice parameters are set through
 *   func_0028F598, and the group and song go to the record's bytes 1/0 and D_0049D6BA/D_0049D6BB.
 * - 1: allocates the four 0x10000-byte IOP blocks at 0x28, fills both 0x8000-byte halves of the
 *   stream buffer at 0x38 with the 16-byte block D_00416330 and sends them to the first block
 *   (func_00282EE0, func_00283020), tells the IOP the buffers (RPC 0x040B0000 with D_004FDA40),
 *   resets the stream fields, and starts reading entry group & 0x7F of archive 0x1B into
 *   D_004DD740 + set index * 0x10000 (file_load_start_at, source pointer 0x3C).
 * - 2: once read, takes the size into 0x40, fills the first half (snd_voice_song_fill), advances
 *   the half counters and drops the command from the ring. */
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_cmd_voice_song_load);

#ifdef NON_MATCHING
/* Sound command: sets channel g_snd_voice_song to level 0x46 (status 0x81), both voices' 0x200 parameter
 * to 0xEB3, applies the level as snd_voice_song_apply_volume does, and drops the command at the queue head. */
s32 snd_cmd_voice_song_play(void) {
    SndSong *volume;

    g_snd_voice_song->status = 0x81;
    g_snd_voice_song->cur = 0x46;
    if (g_snd_voice_song->cur > 0x7F) {
        g_snd_voice_song->cur = 0x7F;
    }
    sceSdRemote(1, 0x8010, g_snd_voice_song->core | (g_snd_voice_song->voiceL << 1) | 0x200, 0xEB3);
    sceSdRemote(1, 0x8010, g_snd_voice_song->core | (g_snd_voice_song->voiceR << 1) | 0x200, 0xEB3);
    volume = g_snd_voice_song;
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
    g_snd_queue_current[1] = 0;
    if (g_snd_queue_count != 0) {
        g_snd_queue_read += 1;
        if (g_snd_queue_read == g_snd_queue_current) {
            g_snd_queue_read = g_snd_queue;
        }
        g_snd_queue_count -= 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2FC0B0", snd_cmd_voice_song_play);
#endif

/* Sound command kind 0x04, the volume of the loaded song: picks by the song group the loaders keep in
 * D_0049D6A8 (byte 0x12): snd_cmd_voice_set_volume (kind 0x14) for a voice song (group below 0x80),
 * snd_cmd_song_volume (kind 0x10, the driver song) otherwise. Kinds 0x04-0x07 all pick this way
 * between kinds 0x10-0x13 and 0x14-0x17. */
void snd_cmd_loaded_song_volume(void) {
    if (D_0049D6A8.songGroup < 0x80) {
        snd_cmd_voice_set_volume();
    } else {
        snd_cmd_song_volume();
    }
}

/* Sound command kind 0x05 (stereo off or on, pause toggle, stop by byte 1) for the loaded song, picked
 * as snd_cmd_loaded_song_volume picks: snd_cmd_voice_song (kind 0x15) for a voice song, snd_cmd_song (kind 0x11)
 * for the driver song. */
void snd_cmd_loaded_song(void) {
    if (D_0049D6A8.songGroup < 0x80) {
        snd_cmd_voice_song();
    } else {
        snd_cmd_song();
    }
}

/* Sound command kind 0x06 (script_op_song_volume_ramp queues it): starts a volume ramp on the loaded
 * song, snd_cmd_voice_song_ramp for a voice song (group below 0x80), snd_cmd_driver_song_ramp for the driver song. */
void snd_cmd_song_ramp(void) {
    if (D_0049D6A8.songGroup < 0x80) {
        snd_cmd_voice_song_ramp();
    } else {
        snd_cmd_driver_song_ramp();
    }
}
