#ifndef GAME_LAYER2D_H
#define GAME_LAYER2D_H

#include "common.h"
#include "alchemy/igObject.h"
#include "game/color.h"

/* The 2D layer g_layer2d (docs/game-engine.md 3.14-3.17): 0x500 unit pointers and 0x140 model
 * pointers. game_317E20 constructs it, frees its units and models and runs its frame;
 * game_31DE60 creates it and draws its units; game_30A050 (glyphs) and game_36EB00 (sounds
 * shown as units) make units on it. C++ only (a model holds igRefs). */

class igImage;

/* igVec4f's layout, kept a plain struct: with igVec4f's constructor in Layer2DUnit, the local
 * Layer2DUnit of game_341B00 makes 2.3 emit __ct__7igVec4fFv out of line. */
typedef struct UnkLayerVec4 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
} UnkLayerVec4;

typedef struct UnkLayerVec2 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} UnkLayerVec2;

/* A sprite of a model (0x60, a model's table at 0x24): its four corners (sprite_record_init),
 * texture coordinates and pivot. */
typedef struct SpriteRecord {
    /* 0x00 */ UnkLayerVec4 pos[4];
    /* 0x40 */ f32 u0;
    /* 0x44 */ f32 v0;
    /* 0x48 */ f32 u1;
    /* 0x4C */ f32 v1;
    /* 0x50 */ f32 px;
    /* 0x54 */ f32 py;
    /* 0x58 */ u16 id; /* sprite id, the default of a unit's spriteId (layer2d_unit_set_sprite_id) */
    /* 0x5A */ char pad5A[2];
    /* 0x5C */ s32 index;
} SpriteRecord;

/* A model (0x58): textures and sprite records loaded from one file (layer2d_model_init). */
typedef struct Layer2DModel {
    /* 0x00 */ u32 flags; /* bits 13-15 (0xE000): the release state (layer2d_model_release, layer2d_step_model_phases) */
    /* 0x04 */ s32 key; /* -1: none (layer2d_unit_create looks models up by it) */
    /* 0x08 */ s32 refs;
    /* 0x0C */ igRef<igImage> images[4];
    /* 0x1C */ igObjectRef objectList;
    /* 0x20 */ igObject **objects;
    /* 0x24 */ SpriteRecord *records;
    /* 0x28 */ char pad28[4];
    /* 0x2C */ s32 textureCount;
    /* 0x30 */ s32 textures[4]; /* the textures' handles in the visual context */
    /* 0x40 */ u16 bpp; /* from the first image's format */
    /* 0x42 */ u16 recordCount;
    /* 0x44 */ u16 objectCount; /* CLUTs */
    /* 0x46 */ u16 widths[4];
    /* 0x4E */ u16 heights[4];
} Layer2DModel;

/* One of a unit's four colour channels (formerly UnkColorNode): colornode_set_color sets one,
 * colornode4_set_color all four; bit 0 of `bits` marks it dirty and is copied into bit 1 each frame
 * (layer2d_unit_update); colornode_get_color scales the colour by the parent's (RGB by parent / 205,
 * alpha by parent / 128). */
typedef struct ColorChannel {
    /* 0x00 */ ColorRGBA color;
    /* 0x04 */ u32 bits;
    /* 0x08 */ struct ColorChannel *parent;
} ColorChannel;

/* A unit's 0x10-byte value block (layer2d_unit_new_wave makes it; unit_wave_init, unit_wave_delete). */
typedef struct UnitWave {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 span;
    /* 0x08 */ f32 amplitude;
    /* 0x0C */ f32 phase;
} UnitWave;

/* A 2D unit (0xE0): a pose (game_2AB7A0's functions take it), a sprite of a model, flags. Its
 * first 0xDC bytes are the range anim_find_in_range and anim_stop_in_range take. */
typedef struct Layer2DUnit {
    /* 0x00 */ UnkLayerVec4 pos;
    /* 0x10 */ UnkLayerVec4 rot;
    /* 0x20 */ UnkLayerVec4 scale;
    /* 0x30 */ u32 dirty;
    /* 0x34 */ struct Layer2DUnit *parent; /* its matrix and change bits apply to this unit */
    /* 0x38 */ s32 key; /* sort key, -1 when new; the renderer's list node starts here */
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 hasBlock; /* 0 from the constructors, 1 once layer2d_unit_new_wave makes the block at 0xDC */
    /* 0x44 */ struct Layer2DUnit *self;
    /* 0x48 */ u32 flags; /* 0x8 shown, 0x80 updated, 0xE000 release state, 20-23 alignment,
                             28-30 the batch bits (layer2d_draw_units), 0x1000000 queued */
    /* 0x4C */ UnkLayerVec4 corners[4];
    /* 0x8C */ ColorChannel channels[4];
    /* 0xBC */ u16 model;
    /* 0xBE */ u16 record;
    /* 0xC0 */ u16 layer;
    /* 0xC2 */ u16 spriteId;
    /* 0xC4 */ f32 scrollU;
    /* 0xC8 */ f32 scrollV;
    /* 0xCC */ UnkLayerVec2 offset;
    /* 0xD4 */ s32 texture; /* the record's texture handle (layer2d_unit_setup) */
    /* 0xD8 */ u8 type;
    /* 0xD9 */ char padD9[3];
    /* 0xDC */ UnitWave *block; /* first field after the range */
} Layer2DUnit;

/* The 2D layer (0x1904): layer2d_create allocates it, layer2d_init constructs it. */
typedef struct Layer2D {
    /* 0x0000 */ Layer2DUnit *units[0x500];
    /* 0x1400 */ Layer2DModel *models[0x140];
    /* 0x1900 */ u16 count;
    /* 0x1902 */ u16 vertexBase; /* a vertex base (layer2d_draw_units) */
} Layer2D;

extern "C" {

extern Layer2D *g_layer2d;

/* Units (game_317E20). */
void layer2d_unit_set_flags(Layer2DUnit *unit, u32 bits, s32 mode);
void layer2d_unit_setup(Layer2DUnit *unit, s32 layer, s32 record, s32 x, s32 y, s32 sx, s32 sy, u32 flags);
void layer2d_unit_set_color(Layer2DUnit *unit, s32 channel, ColorRGBA *color, s32 frames, s32 packed);
void layer2d_unit_set_alpha(Layer2DUnit *unit, s32 channel, u8 alpha, s32 frames, s32 packed);
void layer2d_unit_set_sprite_id(Layer2DUnit *unit, s32 value);
void layer2d_unit_scroll_u(Layer2DUnit *unit, s32 frames, s32 mode, f32 target);
void layer2d_unit_scroll_v(Layer2DUnit *unit, s32 frames, s32 mode, f32 target);
void layer2d_unit_get_corners(Layer2DUnit *unit, UnkLayerVec4 *out);
void layer2d_unit_record_corners(Layer2DUnit *unit, UnkLayerVec4 *out);
void layer2d_unit_show(Layer2DUnit *unit, s32 on);

/* The layer (game_317E20, game_31DE60). layer2d_unit_create and layer2d_unit_free stay declared in
 * their units (docs/matching-log.md). */
Layer2D *layer2d_init(Layer2D *set);
Layer2D *layer2d_delete(Layer2D *set, s32 flags);
void layer2d_sort_units(Layer2D *set, Layer2DUnit **units, s32 count);
s32 layer2d_free_slot(Layer2D *set);

/* Value blocks and colour channels (game_31DE60). */
UnitWave *unit_wave_delete(UnitWave *block, s32 flags);
void colornode_set_color(ColorChannel *channel, ColorRGBA *color, s32 frames, s32 packed);
void colornode_get_color(ColorChannel *channel, ColorRGBA *out);
void colornode4_set_color(ColorChannel *channels, ColorRGBA *color, s32 frames, s32 packed);
void colornode4_set_colors(ColorChannel *channels, ColorRGBA *colors, s32 frames, s32 packed);
/* Stores `value` at `slot` (a unit's key, a channel word). */
void store_s32(s32 *slot, s32 value);
void layer2d_destroy(void);
UnitWave *layer2d_unit_new_wave(Layer2DUnit *unit);
void layer2d_create(void);
s32 layer2d_find_slot_by_model_id(Layer2D *set, s32 key);
void layer2d_model_prefix_textures(Layer2DModel *model, s32 wrap);
Layer2DUnit *layer2d_unit_copy(Layer2DUnit *unit, Layer2DUnit *other);
Layer2DUnit *layer2d_unit_delete(Layer2DUnit *unit, s32 flags);
void layer2d_unit_set_model(Layer2DUnit *unit, u16 model);
void layer2d_text_attach(s32 index, u8 *text);
void layer2d_text_remove(s32 index);
void unit_wave_set_phase(UnitWave *block, f32 start, f32 target, u32 frames, s32 mode);
void unit_wave_set_shape(UnitWave *block, f32 x, f32 y, s32 frames, s32 mode, u32 flags);

}

#endif
