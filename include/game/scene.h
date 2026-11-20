#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igTypes.h"
#include "alchemy/igAttrSet.h"
#include "game/layer2d.h"

class igVisualContext;
class igLongTimer;
class igAlphaFunctionAttr;
class igAlphaStateAttr;
class igTextureStateAttr;
class igPrimLengthArray;
class igVertexArray;
struct UnkSprite;

extern "C" void func_0014F780(void *p);

/* A screen light of the scene (0x2C bytes; eight in Scene from 0x18478, the last one the
 * ambient light, the full-screen light the fades of scene_light_fade use). game_31DE60. */
typedef struct SceneLight {
    /* 0x00 */ s32 rect[4]; /* bottom, top, right, left */
    /* 0x10 */ UnkColor colors[4];
    /* 0x20 */ u32 flags;
    /* 0x24 */ u32 list; /* the draw list of its quad, 0-63 */
    /* 0x28 */ s32 pass; /* the light pass its quad is drawn in (draw command 0x00), -1 none */
} SceneLight;

/* The scene's eight screen lights and the bits saying which are on (game_31DE60, game_2A7270). */
typedef struct SceneLightSet {
    /* 0x000 */ SceneLight lights[8];
    /* 0x160 */ union {
        u32 flags; /* bits 0-7 the lights that are on, 0x10000 animating */
        u8 on;
    };
} SceneLightSet;

/* The scene's double-buffered vertex arrays (Scene 0x18448; its destructor destroys the
 * members in reverse order, the two arrays with their element types' destructors). */
typedef struct SceneVertexBuffers {
    /* 0x00 */ igRef<igPrimLengthArray> arrays1[2]; /* the strip lengths (visual context slot 0xF4) */
    /* 0x08 */ igRef<igVertexArray> arrays0[2];
    /* 0x10 */ igRef<igVertexArray> vertices;
} SceneVertexBuffers;

/* A draw command (0x30 bytes; Scene keeps them from 0x43C, scene_add_quad makes one,
 * scene_draw_command draws one). game_31DE60 and game_33D360. */
typedef struct DrawCommand {
    /* 0x00 */ s32 index; /* the light, or -1 */
    /* 0x04 */ struct DrawCommand *next;
    /* 0x08 */ s32 type;
    /* 0x0C */ void *user;
    /* 0x10 */ s32 prim; /* the primitive kind (4 for quads, two triangles of a strip) in the low half, else in the high half */
    /* 0x14 */ u16 firstVertex;
    /* 0x16 */ u16 primCount;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u32 flags;
    /* 0x20 */ s32 texture;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 (*callback)(struct DrawCommand *state);
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ char pad2D[3];
} DrawCommand;

/* The attribute state an UnkAttr points to (0x0C flags, 0x4C mode). */
typedef struct UnkAttrState {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u32 flags;
    /* 0x10 */ char pad10[0x3C];
    /* 0x4C */ s32 mode;
} UnkAttrState;

/* A view of the scene's 11 igFrustCullTraversal objects (Scene 0xC8). */
class UnkAttr : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual void vfunc64();
    virtual void vfunc68(igVisualContext *context);
    /* 0x08 */ char pad08[0x3C];
    /* 0x44 */ UnkAttrState *state;
    /* 0x48 */ char pad48[0x9C];
    /* 0xE4 */ u32 flagsE4;
};

/* The scene object g_scene (0x185E4 bytes, made by game_systems_create): the 2D projection
 * and view matrices, the visual context, the 11 attribute sets and cull traversals (set 9 holds
 * the board's group), the draw commands and their 64 lists, the vertex buffers, the clear colour,
 * the eight screen lights and two screen sprites. Field names from game_31DE60 (which defines
 * the scene functions); game_2A7270, game_2B2C00, game_2CB350, game_2D2310, game_2E7D50,
 * game_2F9AF0, game_2FC0B0, game_312140, game_317E20, game_3239B0, game_337FF0, game_33D360 and
 * game_3B8680 use it too. Its
 * constructor and destructor keep the symbols __ct__5SceneFv and __dt__5SceneFv (asm)
 * until they are renamed with the type. */
typedef struct Scene {
    /* 0x00000 */ igMatrix44f matrix00;
    /* 0x00040 */ igMatrix44f matrix40;
    /* 0x00080 */ f32 clearColor[4]; /* RGBA as 0-1 floats, passed to the visual context (scene_apply_frame_state) */
    /* 0x00090 */ igObjectRef ref90;
    /* 0x00094 */ igRef<igVisualContext> context;
    /* 0x00098 */ igLongTimer *obj98;
    /* 0x0009C */ igRef<igAttrSet> attrSets[11];
    /* 0x000C8 */ igRef<UnkAttr> attrs[11];
    /* 0x000F4 */ s32 unkF4;
    /* 0x000F8 */ s32 unkF8[11];
    /* 0x00124 */ igObjectRef ref124;
    /* 0x00128 */ igObjectRef ref128;
    /* 0x0012C */ igRef<igAlphaFunctionAttr> unk12C;
    /* 0x00130 */ igRef<igAlphaStateAttr> unk130;
    /* 0x00134 */ igRef<igTextureStateAttr> unk134;
    /* 0x00138 */ u8 unk138;
    /* 0x00139 */ char pad00139[3];
    /* 0x0013C */ DrawCommand *others[64];
    /* 0x0023C */ DrawCommand *heads[64];
    /* 0x0033C */ DrawCommand *tails[64];
    /* 0x0043C */ DrawCommand cmds[0x800];
    /* 0x1843C */ u16 cmdCount;
    /* 0x1843E */ char pad1843E[2];
    /* 0x18440 */ igRef<igPrimLengthArray> vertices1;
    /* 0x18444 */ u16 count1;
    /* 0x18446 */ char pad18446[2];
    /* 0x18448 */ SceneVertexBuffers buffers;
    /* 0x1845C */ u16 buffer;
    /* 0x1845E */ u16 vertexCount;
    /* 0x18460 */ igRef<igVertexArray> screenVertices;
    /* 0x18464 */ u16 lightMask;
    /* 0x18466 */ char pad18466[2];
    /* 0x18468 */ u32 flags18468; /* bit 31: the clear colour is animating */
    /* 0x1846C */ UnkColor clear;
    /* 0x18470 */ s32 unk18470;
    /* 0x18474 */ u32 fadeFlags; /* low byte cleared by game_systems_update, bits set by scene_light_fade */
    /* 0x18478 */ SceneLightSet lights;
    /* 0x185DC */ UnkSprite *cursor; /* func_002AA630 makes it, func_002AA750(scene, 0) deletes it */
    /* 0x185E0 */ UnkSprite *sprite185E0; /* func_002AA750(scene, 1) deletes it */
    Scene(); /* 0x320A10 (__ct__5SceneFv), called by game_systems_create and scene_objects_create */
    ~Scene(); /* 0x321470 (__dt__5SceneFv) */
    static void operator delete(void *object) { func_0014F780(object); }
} Scene;

extern "C" {
extern Scene *g_scene;
}

#endif
