#ifndef GAME_STAGE_H
#define GAME_STAGE_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igTransform.h"
#include "alchemy/igAnimationModifier.h"
#include "alchemy/igAttrSet.h"
#include "game/actor.h"
#include "game/track.h"

/* The stage (g_stage, 0x7634 bytes; game_objects_create creates it, game_2AB7A0): 320 clips,
 * 256 stage entries and 256 links, and the scene objects it draws with; the camera nodes
 * (g_camera_nodes, g_camera) and the memory files (g_memory_files). docs/game-structs.md.
 * C++ only, like the game code that includes it. */

/* A transform and the matrix built from it (xform_build_matrix): the start of every stage entry,
 * camera node and battle actor (UnkActor_copyPose). */
typedef struct Pose {
    /* 0x00 */ Transform t;
    /* 0x34 */ igMatrix44f m;
} Pose;

/* A camera node (0x2D0 bytes; game_2B2C00 animates them, game_36DCC0 runs the camera
 * states on g_camera). */
typedef struct CamNode CamNode;

/* A camera state handler: called with the camera, returns 5 (0 for camera_state_copy_node). */
typedef s32 (*UnkCamHandler)(CamNode *cam);

/* A camera's pose, look-at point and distance from it (0x88 bytes): CamNode's current one at 0x000
 * and its saved copy at 0x234. cam_pose_copy and cam_state_copy copy one whole: the pose,
 * then the target's four floats, then the distance. */
typedef struct CamPose {
    /* 0x00 */ Pose pose;
    /* 0x74 */ igVec4f target; /* the look-at point, a 4-vector (cam_move_target_vec4 animates all four) */
    /* 0x84 */ f32 distance; /* from the look-at point (cam_set_distance) */
} CamPose;

struct CamNode {
    /* 0x000 */ CamPose cur;
    /* 0x088 */ igMatrix44f projection; /* camera_node_get_projection */
    /* 0x0C8 */ igMatrix44f matrix; /* game_32B1C0 */
    /* 0x108 */ igMatrix44f view; /* camera_node_update: matrix turned half a circle about D_004372F8 */
    /* 0x148 */ s32 mode;
    /* 0x14C */ u32 flags;
    /* 0x150 */ f32 fov; /* the projection camera_node_get_projection builds: ig_matrix44f_make_perspective(m, fov, -1, aspect, nearZ, farZ) */
    /* 0x154 */ f32 nearZ;
    /* 0x158 */ f32 farZ;
    /* 0x15C */ f32 aspect;
    /* 0x160 */ f32 screenOffset[2]; /* x, y: camera_node_apply_screen_offset, camera_node_move_offset */
    /* 0x168 */ f32 pointsOffset[2]; /* x, y: the line strip's screen offset (camera_node_draw_points) */
    /* 0x170 */ UnkCamHandler handler;
    /* 0x174 */ igRef<igVertexArray> vertices; /* the line strip's vertex array camera_node_update draws (flag 0x20) */
    /* 0x178 */ igRef<igVertexArray> unk178; /* a second, four-vertex array made with it (camera_node_set_points); camera_node_delete releases both */
    /* 0x17C */ igVec2f *points;
    /* 0x180 */ s32 count;
    /* 0x184 */ u8 color[4];
    /* 0x188 */ s32 borderColor; /* the border's colour (four bytes), animated as type 2 (camera_node_set_border_color); camera_node_draw_border draws each edge in it */
    /* 0x18C */ s32 borderWidth;
    /* 0x190 */ igVec3f shakeFrom; /* camera_node_get_shake: the offset swings between these two */
    /* 0x19C */ igVec3f shakeTo;
    /* 0x1A8 */ f32 shakeTimer; /* stepped down by 2 a frame */
    /* 0x1AC */ char pad1AC[0x88];
    /* 0x234 */ CamPose saved; /* script_op_cam_save and cam_pose_copy save the current pose here */
    /* 0x2BC */ char pad2BC[4];
    /* 0x2C0 */ union {
        u8 index;
        u8 indices[2];
        f32 value;
    } unk2C0;
    /* 0x2C4 */ char pad2C4[0xC];
};

/* The camera nodes at g_camera_nodes (0x1C bytes; camera_nodes_init constructs them, empty and with
 * no current node): six nodes, the current one's number at 0x18 (also the row of
 * g_cam_anims game_36DCC0 reads). camera_nodes_get returns a node by number, camera_nodes_create
 * replaces one, camera_nodes_find finds one. */
typedef struct CamNodes {
    /* 0x00 */ CamNode *nodes[6];
    /* 0x18 */ u16 current;
    /* 0x1A */ u8 flag : 1;
} CamNodes;

/* A ring of up to 8 fading copies of a stage entry (fader_update). */
typedef struct FadeSlot {
    /* 0x00 */ s32 entry;
    /* 0x04 */ f32 alpha;
} FadeSlot;

typedef struct Fader {
    /* 0x00 */ FadeSlot slots[8];
    /* 0x40 */ s32 target;
    /* 0x44 */ char pad44[4];
    /* 0x48 */ s64 interval;
    /* 0x50 */ s64 duration;
    /* 0x58 */ s64 timer;
    /* 0x60 */ u8 on : 1;
    /* 0x64 */ s32 count;
    /* 0x68 */ s32 head;
    /* 0x6C */ s32 tail;
} Fader;

/* The track at a stage entry's 0xCC (game_32E630's Track; game_35A5E0 declares the
 * part it uses) and the int list at 0x170 (game_341B00). */
class Track;
typedef struct IntList IntList;
class igOverrideAttrSet;
class igMaterialAttr;

/* The object at a stage entry's 0x11C (0x20 bytes from operator_new, actor_make_lists): two
 * IntLists built by int_list_pair_init and destroyed by int_list_pair_delete; stage_update
 * passes it to the empty func_003250B0. The rest is not read. */
typedef struct IntListPair {
    /* 0x00 */ IntList first;
    /* 0x08 */ IntList second;
    /* 0x10 */ igVec4f color; /* entry_chain_set_rgb passes its alpha on with the new red, green and blue */
} IntListPair;

/* A stage entry (a scene object, 0x188 bytes; stage_entry_init constructs its base): flags at
 * 0xF0, id at 0xF4, its slot at 0xF6, clip number at 0xF8. The twelve references from 0xA8 to
 * 0xE8 are the ones game_32E630's entry destructor (stage_entry_delete) releases one by one; the
 * other units read 0xB0, 0xB4 and 0xC0 through `operator T *`. game_32E630 uses this type;
 * game_337FF0 uses it too. */
typedef struct StageEntry StageEntry;
struct StageEntry {
    /* 0x000 */ Pose pose;
    /* 0x074 */ char pad074[0x34];
    /* 0x0A8 */ igRef<igObject> refA8;
    /* 0x0AC */ char pad0AC[4];
    /* 0x0B0 */ igRef<igTransform> sceneTransform; /* scene_build makes it (identity) between attrs and the model */
    /* 0x0B4 */ igRef<igActor> model; /* the entry's model (scene_build makes it): its _modifierList takes the entry's animation modifier */
    /* 0x0B8 */ igRef<igObject> refB8;
    /* 0x0BC */ igRef<igObject> refBC;
    /* 0x0C0 */ igRef<igNode> root; /* the entry's scene node (scene_build sets it from its clip's ref04) */
    /* 0x0C4 */ igRef<igAttrSet> refC4; /* made by scene_build; holds the model at 0xB4 or the node at 0xC0 */
    /* 0x0C8 */ igRef<igGroup> heldObject; /* a group the node at 0xC0 goes under while a flag-4 request is in (actor_request_anim) */
    /* 0x0CC */ Track *track;
    /* 0x0D0 */ igRef<igObject> refD0;
    /* 0x0D4 */ igNode **unkD4; /* 11 attribute sets, one per clip slot (actor_split_model_groups) */
    /* 0x0D8 */ igNode **unkD8; /* the 11 children taken under them (actor_switch_clip releases both) */
    /* 0x0DC */ igRef<igOverrideAttrSet> attrs; /* made by actor_set_blend; holds the blend function and material */
    /* 0x0E0 */ igRef<igMaterialAttr> material; /* actor_set_blend */
    /* 0x0E4 */ igRef<igObject> refE4;
    /* 0x0E8 */ igRef<igObject> refE8;
    /* 0x0EC */ char pad0EC[4];
    /* 0x0F0 */ u32 flags;
    /* 0x0F4 */ u16 id;
    /* 0x0F6 */ u16 slot;
    /* 0x0F8 */ u16 clip;
    /* 0x0FA */ s16 clipSlot; /* the attr set slot of its scene node (game_337FF0: scene_attrset_remove_node; read signed) */
    /* 0x0FC */ char pad0FC[2];
    /* 0x0FE */ u16 unkFE; /* a mask of part bits (1 << index, game_337FF0) */
    /* 0x100 */ u16 *remap; /* maps an index to a matrix index (actor_build_remap, actor_bone_select_add) */
    /* 0x104 */ u16 remapCount;
    /* 0x106 */ u8 ownColor[4]; /* red, green, blue, alpha: scale the colour entry_chain_set_color gives the track (255 and 128 are 1) */
    /* 0x10A */ char pad10A[2];
    /* 0x10C */ struct EntryLightSet *lights; /* game/light.h; lightset_clear_anims (game_2AB7A0), game_32E630 and game_337FF0 */
    /* 0x110 */ char pad110[8];
    /* 0x118 */ s32 (*follow)(Pose *pose, StageEntry *leader);
    /* 0x11C */ IntListPair *lists; /* made by actor_make_lists (game_337FF0) */
    /* 0x120 */ char unk120[4]; /* entry_link_next takes its address */
    /* 0x124 */ StageEntry *prev;
    /* 0x128 */ StageEntry *next;
    /* 0x12C */ union {
        StageEntry *leader; /* a following entry's leader (stage_entry_create_list) */
        s32 actor;             /* a battle actor's number (actor_spawn); provisional */
    };
    /* 0x130 */ char pad130[4];
    /* 0x134 */ StageJob job; /* the loader job scene_queue_build posts to the renderer (vfunc60): 0, build the scene */
    /* 0x13C */ igRef<igAnimationModifier> node; /* its bone index from actor_remap_index, driving `object` */
    /* 0x140 */ igRef<igTransform> object;
    /* 0x144 */ Fader *fader;
    /* 0x148 */ u8 unk148;
    /* 0x14C */ u32 box[8];
    /* 0x16C */ IntList *linkedSlots; /* the entry slots of the other entries in its group (script_op_board_slots_link) */
    /* 0x170 */ IntList *unk170;
    /* 0x174 */ char pad174[8];
    /* 0x17C */ u8 actor17C; /* the board actor a marker entry belongs to (actor_cell_marker_update) */
    /* 0x17D */ char pad17D[1];
    /* 0x17E */ u8 actor17E; /* the board actor an effect-mark entry (flag 0x800000) belongs to (actor_effect_mark_update, board_actors_frame_update) */
    /* 0x17F */ char pad17F[5];
    /* 0x184 */ s32 unk184;
    /* 0x188 */ char end[1];
    StageEntry();
};

/* A stage slot's link (0x18 bytes; stage_entry_remove makes one with operator_new and
 * entryref_init): the entry, its slot and clip, its loader job (1, tear the entry down;
 * func_0033BD10 posts it to the renderer's slot 0x60) and flags (0x400 removed; 0x800 owns the
 * entry, which request_destroy_owned deletes). */
typedef struct StageLink {
    /* 0x00 */ StageEntry *entry;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 clip;
    /* 0x0C */ StageJob job;
    /* 0x14 */ u32 flags;
} StageLink;

class igTextureMatrixAttr;
class igTextureMatrixStateAttr;
class igLightingStateAttr;
class igTextureStateAttr;

/* The stage's renderer (made by ig_queue_instantiate_from_pool). */
class StageRenderer : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual igResult vfunc60(void *request, s32 arg); /* func_0033BD10 */
    virtual void vfunc64();
    virtual void vfunc68();
    virtual void vfunc6C();
    virtual igResult vfunc70(s32 arg);
    virtual void vfunc74();
    virtual igResult vfunc78(s32 arg);
};

typedef struct Stage {
    /* 0x0000 */ Clip clips[320];
    /* 0x6E00 */ StageEntry *entries[256];
    /* 0x7200 */ StageLink *links[256];
    /* 0x7600 */ s32 load;
    /* 0x7604 */ u16 pending[4];
    /* 0x760C */ u16 pendingCount;
    /* 0x760E */ u16 loadStep;
    /* 0x7610 */ igRef<StageRenderer> renderer;
    /* 0x7614 */ s32 unk7614;
    /* 0x7618 */ u8 unk7618;
    /* 0x7619 */ u8 paused : 1;
    /* 0x761C */ igTextureMatrixAttr *obj761C;
    /* 0x7620 */ igTextureMatrixStateAttr *obj7620;
    /* 0x7624 */ igRef<igObject> ref7624;
    /* 0x7628 */ igObject *obj7628;
    /* 0x762C */ igRef<igLightingStateAttr> ref762C;
    /* 0x7630 */ igRef<igTextureStateAttr> ref7630;
    Stage();
    ~Stage();
    static void *operator new(size_t size) { return operator_new(size); } /* hand */
    static void operator delete(void *object) { ig_free(object); } /* hand */
    /* Entry slot `i` (the call loops of stage_entries_apply_tint, stage_entries_apply_colors and stage_entries_request_anim index
     * with an unsigned slot: the game recomputes `i * 4` each pass). */
    StageEntry *entryAt(u32 i) { return entries[i]; }
} Stage;

/* A memory file slot of g_memory_files (32 of them). */
typedef struct MemFile {
    /* 0x00 */ char name[0x20];
    /* 0x20 */ void *data;
    /* 0x24 */ void *file;
    /* 0x28 */ igMetaObject *(*proxy)(); /* igFile's saved abstract proxy */ /* hand */
    /* 0x2C */ u8 loaded : 1;
} MemFile;

/* The member at 0x120 of a stage entry (game_35A5E0): flags and a linked object. */
typedef struct EntryLink {
    /* 0x0 */ s32 flags;
    /* 0x4 */ char pad4[4];
    /* 0x8 */ StageEntry *target; /* the next entry (the member at 0x128) */
} EntryLink;

/* A one-entry list of bone names for actor_build_remap, copied whole from one of the game's
 * constant lists (D_00415170, D_004158B8, D_00417628, D_00417630: each the address of the
 * bone name "sc_off"). */
typedef struct BoneNameList {
    const char *names[1];
} BoneNameList;

extern "C" {

extern Stage *g_stage;
/* Builds the entry's remap table from `count` bone names (game_337FF0); returns how many were found. */
s32 actor_build_remap(StageEntry *entry, const char **names, s32 count);
extern MemFile g_memory_files[32];
extern CamNodes *g_camera_nodes;
extern CamNode *g_camera;
s32 stage_entry_stop(Stage *stage, s32 slot);
s32 stage_entry_create_data(Stage *stage, s32 slot, s32 owner, u32 flags, void *data, s32 size);
s32 entry_copy_node_position(StageEntry *entry, s32 pair);
s32 entry_copy_node_position_heading(StageEntry *entry, s32 pair);
s32 entry_face_camera(StageEntry *entry);
u16 entry_find_free_id(void);
s32 entry_place_at_camera(StageEntry *entry, s32 packed);
s32 entry_place_between(StageEntry *entry, s32 pair);
s32 entry_place_in_frame(StageEntry *entry, s32 slot);
s32 entry_take_camera_heading(StageEntry *entry);
u32 func_002AC750(Stage *stage, s32 value);
igMetaObject *memfile_get_meta(void);
void special_id_set(u16 id, u16 slot);
s32 stage_entry_create_list(Stage *stage, s32 slot, s32 owner, u32 flags, igActor *list);
s32 stage_entry_create_part(Stage *stage, s32 slot, s32 id, u32 flags, u8 *data, s32 unused, s32 *index);
u32 stage_find_clip(Stage *stage, s32 owner);
s32 stage_find_entry(Stage *stage, StageEntry *entry);
s32 stage_start_clip_data(Stage *stage, s32 owner, u32 flags, void *data, s32 size);
void entry_set_object_matrix(StageEntry *entry, void *index, igMatrix44f *matrix);
s32 entry_set_depth_off(StageEntry *entry, s32 data);
u16 special_id_get(u16 id);
s32 stage_clips_loading(Stage *stage);
s32 stage_entry_create_short(Stage *stage, s32 slot, s32 owner, u32 flags);
s32 pose_follow(Pose *pose, StageEntry *src);
void cam_stop_anims(CamNode *node);
void camera_node_copy_slot(CamNode *node, s32 index);
void camera_node_free_points(CamNode *strip);
void camera_node_set_border_width(CamNode *node, s32 target, s32 frames, s32 mode);
void camera_node_set_far(CamNode *node, f32 value);
void camera_node_set_near(CamNode *node, f32 value);
s32 camera_nodes_find(CamNodes *slots, CamNode *node);
CamNodes *camera_nodes_init(CamNodes *mem);
void camera_nodes_select(CamNodes *slots, s32 index);
CamPose *cam_pose_copy(CamPose *dst, CamPose *src);
igMatrix44f *camera_node_get_projection(CamNode *cam);
CamNode *camera_node_delete(CamNode *strip, s32 flags);
u32 camera_node_set_flags(CamNode *obj, u32 bits, s32 mode);
void camera_node_enable(CamNode *node, s32 on);
void clip_poll_load(Clip *clip);
s32 clip_unlock(Clip *clip);
s32 clip_update(Clip *clip);
s32 clip_tick(Clip *clip, s32);
void entry_chain_resume(StageEntry *entry);
void entry_chain_pause(StageEntry *entry);
StageLink *entryref_init(StageLink *link, s32 slot);
s32 func_0033AFB0(StageEntry *entry);
void func_0033BB80(StageEntry *entry);
void func_0033BD10(StageLink *link);
s32 request_destroy_owned(StageLink *link);
s32 camera_state_anim(CamNode *cam);

}

#endif
