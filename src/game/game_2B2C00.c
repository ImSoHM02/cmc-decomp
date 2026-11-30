/* Animated values and camera nodes. The first part holds the camera nodes (g_camera_nodes): their
 * projection, screen offset and shake, the 2D point strip a node can carry and its per-frame update.
 * The middle holds the tracked-value table g_anim_heap behind anim_value_start: the animated
 * values of the game are nodes there, stepped each frame by anim_update_in_range. The end holds main, the
 * start-up (class registration, game_init), the per-frame loop game_frame and small math
 * and random helpers. */
#include "common.h"
#include "game/scene.h"
#include <string.h>
#include "game/anim.h"
#include "game/stage.h"
#include "game/script.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igObjectList.h"
#include "alchemy/igLongTimer.h"
#include "game/options.h"
#include "game/blockheap.h"
#include "alchemy/igMemoryPool.h"
#include "game/clock.h"
#include "game/pad.h"
typedef struct VtxColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} VtxColor;

extern "C" {
s32 ig_object_is_of_type(igObject *object, igMetaObject *meta);
void func_001B5B10(igPsx2VisualContext *context, s16 x, s16 y);
}

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The callback pair of a tracked node (view of AnimNode for anim_node_set_callback). */
typedef struct UnkPair {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ s32 callback; /* called by anim_node_update with the argument below */
    /* 0x20 */ s32 callbackArg;
} UnkPair;

typedef struct UnkVec2f {
    f32 x, y;
} UnkVec2f;

extern "C" {

f32 sqrtf(f32 x);
extern char g_anim_heap_buffer[0x8000];
/* A tracked value (anim_set_callback sets its callback): the value's address at 0x04. */
typedef struct AnimNode {
    /* 0x00 */ s16 type; /* indexes g_value_type_sizes */
    /* 0x02 */ char pad02[2];
    /* 0x04 */ void *value;
    /* 0x08 */ char pad08[8];
    /* 0x10 */ u16 bit; /* its bit in the allocation map D_0048F840 */
    /* 0x12 */ char pad12[2];
    /* 0x14 */ f32 duration; /* anim_node_update ends the node when elapsed reaches it */
    /* 0x18 */ f32 elapsed; /* time run so far: anim_node_update adds to it, anim_set_elapsed_in_range sets it */
} AnimNode;

/* The track heap (set up by anim_init): its blocks hold AnimNodes. */
extern BlockHeap g_anim_heap;
AnimNode *anim_find_value(void *value);
/* The 0x200-bit allocation map at D_0048F840 + 0xC (also D_0048F84C, 32 halfwords) with its
 * search cursor at + 8 (D_0048F848). */
typedef struct AnimBitMap {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 cursor;
    /* 0x0C */ u16 bits[32];
} AnimBitMap;

extern AnimBitMap D_0048F840;
extern s32 D_0048F844;

void *operator_new(u32 size);
void func_001DAB70(igMatrix44f *m, f32 a, f32 b, f32 c, f32 d, f32 e);
void xform_reset(CamNode *node);
CamNode *camera_node_init(CamNode *node);
CamNode *camera_node_delete(CamNode *node, s32 flags);
void camera_node_copy_slot(CamNode *node, s32 index);
void cam_stop_anims(CamNode *node);
CamNode *camera_nodes_create(CamNode **slots, s32 index);
void anim_stop_in_range(void *obj, void *arg1);
void func_002B7480(igObject *object);
void camera_node_set_near(CamNode *node, f32 value);
void camera_node_set_far(CamNode *node, f32 value);
void camera_node_set_offset_x(CamNode *node, s32 frames, s32 mode, f32 target);
CamNodes *camera_nodes_init(CamNodes *slots);
CamNode *camera_nodes_get(CamNodes *slots, s32 index);
s32 camera_nodes_find(CamNodes *slots, CamNode *node);
void camera_node_set_border_color(CamNode *node, const void *target, s32 frames, s32 mode);
void camera_node_set_border_width(CamNode *node, s32 target, s32 frames, s32 mode);
void anim_node_set_callback(UnkPair *pair, s32 callback, s32 arg);
s32 next_power_of_two(s32 n);

}

/* Sets the field of view (0x150, the first angle of the projection camera_node_get_projection builds) at once or
 * over arg1 frames; marks the projection to rebuild (flag 8), and flag 2 when set at once. */
extern "C" void camera_node_set_fov(CamNode *node, s32 frames, s32 mode, f32 target) {
    anim_value_start(&node->fov, &target, frames, 7, mode);
    if (frames == 0) {
        node->flags |= 2;
    }
    node->flags |= 8;
}

/* Sets the near plane (0x154) of the projection and marks it to rebuild (flag 8). */
void camera_node_set_near(CamNode *node, f32 value) {
    node->nearZ = value;
    node->flags |= 8;
}

/* Sets the far plane (0x158) of the projection and marks it to rebuild (flag 8). */
void camera_node_set_far(CamNode *node, f32 value) {
    node->farZ = value;
    node->flags |= 8;
}

extern "C" void *anim_start(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);

/* Sets the position at once (time 0) or moves it to `pos` over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8 (y with 0x8000); stops the running move first unless the mode has
 * 0x1028. */
extern "C" void camera_node_move_offset(CamNode *obj, f32 *pos, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    s32 mode = (u16)(flags >> 8);

    if (!(mode & 0x1028)) {
        anim_stop_in_range(obj->screenOffset, obj->pointsOffset);
    }
    if (time == 0) {
        obj->screenOffset[0] = pos[0];
        obj->screenOffset[1] = pos[1];
    } else {
        u16 count = steps;

        anim_start((u32)&obj->screenOffset[0], 0, (u32)&obj->screenOffset[0], (u32)&pos[0], 7, count, (u16)mode, time);
        anim_start((u32)&obj->screenOffset[1], 0, (u32)&obj->screenOffset[1], (u32)&pos[1], 7, count, mode | 0x8000, time);
    }
}

/* Animates the screen offset x (0x160) that camera_node_apply_screen_offset applies. */
void camera_node_set_offset_x(CamNode *node, s32 frames, s32 mode, f32 target) {
    anim_value_start(&node->screenOffset[0], &target, frames, 7, mode);
}

/* Animates the screen offset y (0x164) that camera_node_apply_screen_offset applies. */
extern "C" void camera_node_set_offset_y(CamNode *node, s32 frames, s32 mode, f32 target) {
    anim_value_start(&node->screenOffset[1], &target, frames, 7, mode);
}

extern "C" {
igVec3f camera_node_get_shake(CamNode *cam);
}

/* Sets the GS screen offset of the scene's visual context from the node's offset (0x160/0x164),
 * or from the screen shake camera_node_get_shake when flag 0x200 is set. */
extern "C" void camera_node_apply_screen_offset(CamNode *cam) {
    UnkVec2f offset = *(UnkVec2f *)cam->screenOffset;
    igPsx2VisualContext *cast;
    igVisualContext *current;

    if (cam->flags & 0x200) {
        igVec3f shifted = camera_node_get_shake(cam);

        offset.x = shifted.x;
        offset.y = shifted.y;
    }
    current = g_scene->context;
    if (current != NULL && ig_object_is_of_type(current, igPsx2VisualContext::_Meta)) {
        cast = (igPsx2VisualContext *)current;
    } else {
        cast = NULL;
    }
    igRef<igPsx2VisualContext> context = cast;
    func_001B5B10(context, 0x6C00 - (s16)(16.0f * offset.x), 0x7200 - (s16)(16.0f * offset.y));
}

extern "C" {
void camera_reset_screen_offset(void);
}

/* Puts the GS screen offset back at the centre of the screen (0x6C00, 0x7200). */
extern "C" void camera_reset_screen_offset(void) {
    igPsx2VisualContext *cast;
    igVisualContext *current;

    current = g_scene->context;
    if (current != NULL && ig_object_is_of_type(current, igPsx2VisualContext::_Meta)) {
        cast = (igPsx2VisualContext *)current;
    } else {
        cast = NULL;
    }
    igRef<igPsx2VisualContext> context = cast;
    func_001B5B10(context, 0x6C00, 0x7200);
}

extern "C" {
CamPose *cam_pose_copy(CamPose *dst, CamPose *src);
void func_001D9F90(igMatrix44f *dst, const igMatrix44f *src);
}

/* Animates the x offset (0x168) the point strip is drawn with (camera_node_draw_points). */
extern "C" void camera_node_set_points_offset_x(CamNode *node, s32 frames, s32 mode, f32 target) {
    anim_value_start(&node->pointsOffset[0], &target, frames, 7, mode);
}

/* Animates the y offset (0x16C) the point strip is drawn with (camera_node_draw_points). */
extern "C" void camera_node_set_points_offset_y(CamNode *node, s32 frames, s32 mode, f32 target) {
    anim_value_start(&node->pointsOffset[1], &target, frames, 7, mode);
}

/* Returns the node's projection matrix (0x88), rebuilt with func_001DAB70 from the fov, near,
 * far and aspect (0x150-0x15C) first when flag 8 says it changed. */
extern "C" igMatrix44f *camera_node_get_projection(CamNode *node) {
    if (node->flags & 8) {
        func_001DAB70(&node->projection, node->fov, -1.0f, node->aspect, node->nearZ,
                      node->farZ);
        node->flags &= ~8;
    }
    return &node->projection;
}

/* Copies node `index` of g_camera_nodes into this node (cam_pose_copy). */
void camera_node_copy_slot(CamNode *node, s32 index) {
    cam_pose_copy(&node->cur, &camera_nodes_get(g_camera_nodes, index)->cur);
}

/* Copies a camera pose: the transform, the look-at target and the distance (cam_state_copy's
 * fields, written out); returns dst. */
CamPose *cam_pose_copy(CamPose *dst, CamPose *src) {
    dst->pose.t.pos.x = src->pose.t.pos.x;
    dst->pose.t.pos.y = src->pose.t.pos.y;
    dst->pose.t.pos.z = src->pose.t.pos.z;
    dst->pose.t.pos.w = src->pose.t.pos.w;
    dst->pose.t.rot.x = src->pose.t.rot.x;
    dst->pose.t.rot.y = src->pose.t.rot.y;
    dst->pose.t.rot.z = src->pose.t.rot.z;
    dst->pose.t.rot.w = src->pose.t.rot.w;
    dst->pose.t.scale.x = src->pose.t.scale.x;
    dst->pose.t.scale.y = src->pose.t.scale.y;
    dst->pose.t.scale.z = src->pose.t.scale.z;
    dst->pose.t.scale.w = src->pose.t.scale.w;
    dst->pose.t.flags = src->pose.t.flags;
    func_001D9F90(&dst->pose.m, &src->pose.m);
    dst->target.x = src->target.x;
    dst->target.y = src->target.y;
    dst->target.z = src->target.z;
    dst->target.w = src->target.w;
    dst->distance = src->distance;
    return dst;
}

/* Gives the node `count` 2D points (script_op_camera_set_points), moving them over `time` in
 * (flags & 0xFF) + 1 steps with mode flags >> 8 (the last y with 0x8000, and 0x80 once a move
 * started); time 0, a new count or NULL points set them at once (zeroed for NULL) and make the
 * strip's two vertex arrays; count 0 frees them (camera_node_free_points). Sets flags 0x24. */
#ifdef NON_MATCHING
extern "C" {
void camera_node_free_points(CamNode *strip);
igRef<igVertexArray> scene_new_vertex_array(Scene *scene, u32 flags, s32 count);
}
extern "C" void camera_node_set_points(CamNode *node, igVec2f *src, s32 count, s32 time, s32 flags) {
    u16 steps = (u8)flags + 1;
    u16 mode = flags >> 8;

    if (count <= 0) {
        camera_node_free_points(node);
        return;
    }
    if (node->count != 0 && !(mode & 0x1028)) {
        anim_stop_in_range(node->points, &node->points[node->count]);
    }
    if (time == 0 || node->count != count || src == NULL) {
        s32 size;

        if (node->count != count) {
            camera_node_free_points(node);
        }
        size = (count + 1) * sizeof(igVec2f);
        if (node->points == NULL) {
            node->points = (igVec2f *)operator_new(size);
        }
        if (src != NULL) {
            memcpy(node->points, src, size - sizeof(igVec2f));
        } else {
            memset(node->points, 0, size - sizeof(igVec2f));
        }
        node->count = count;
        if (node->vertices == NULL) {
            node->vertices = scene_new_vertex_array(g_scene, 3, node->count + 1);
            node->unk178 = scene_new_vertex_array(g_scene, 3, 4);
        }
    } else {
        s32 i;
        s32 started = 0;

        for (i = 0; i < count; i++) {
            u16 frames;
            igVec2f *to = &node->points[i];
            igVec2f *from = &src[i];
            frames = steps;

            started += (s32)anim_start((u32)to, 0, (u32)to,
                                       (u32)from, 7, frames, mode, time);
            if (i == count - 1) {
                mode |= 0x8000;
                if (started) {
                    mode |= 0x80;
                }
            }
            started += (s32)anim_start((u32)&node->points[i].y, 0,
                                       (u32)&node->points[i].y, (u32)&from->y, 7, frames, mode, time);
        }
    }
    node->flags |= 0x24;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_node_set_points);
#endif

/* Misses on one mode mask (docs/hard-functions.md). */
#ifdef NON_MATCHING
extern "C" void *anim_start(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);

/* Sets point `index`'s x at once (time 0) or moves it there over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8; stops the running move first unless the mode has 0x1028. Marks the
 * strip changed (flag 0x20). */
extern "C" void camera_node_move_point_x(CamNode *strip, s32 index, s32 time, s32 flags, f32 x) {
    s32 steps = (u16)((u8)flags + 1);
    u16 mode = flags >> 8;

    if (index < 0 || (u32)index >= (u32)strip->count) {
        return;
    }
    if (!(mode & 0x1028)) {
        anim_stop_in_range(&strip->points[index].x, &strip->points[index].y);
    }
    if (time == 0) {
        strip->points[index].x = x;
        strip->flags |= 0x20;
    } else {
        anim_start((u32)&strip->points[index].x, 0, (u32)&strip->points[index].x, (u32)&x, 7, steps, mode | 0x8000, time);
        strip->flags |= 0x20;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_node_move_point_x);
#endif

/* Misses on one mode mask (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Sets point `index`'s y at once (time 0) or moves it there over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8; stops the running move first unless the mode has 0x1028. Marks the
 * strip changed (flag 0x20). */
extern "C" void camera_node_move_point_y(CamNode *strip, s32 index, s32 time, s32 flags, f32 y) {
    s32 steps = (u16)((u8)flags + 1);
    u16 mode = flags >> 8;

    if (index < 0 || (u32)index >= (u32)strip->count) {
        return;
    }
    if (!(mode & 0x1028)) {
        anim_stop_in_range(&strip->points[index].y, &strip->points[index].y + 1);
    }
    if (time == 0) {
        strip->points[index].y = y;
        strip->flags |= 0x20;
    } else {
        anim_start((u32)&strip->points[index].y, 0, (u32)&strip->points[index].y, (u32)&y, 7, steps, mode | 0x8000, time);
        strip->flags |= 0x20;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_node_move_point_y);
#endif

/* Frees the strip's points (stopping their move first) and drops its two references; clears
 * flag bits 2 and 5. */
extern "C" void camera_node_free_points(CamNode *strip) {
    if (strip->points) {
        anim_stop_in_range(strip->points, &strip->points[strip->count]);
        if (strip->points) {
            func_0014F610(strip->points);
        }
        strip->points = NULL;
        strip->count = 0;
        strip->vertices = NULL;
        strip->unk178 = NULL;
    }
    strip->flags &= ~0x24;
}

extern "C" {
void vtx_write_points_2d(igVertexArray *vertices, s32 start, igVec2f *points, VtxColor *colors, u32 count,
                   s32 step, f32 z);
}

#ifdef NON_MATCHING
extern "C" {
void func_001D9F90(igMatrix44f *dst, const igMatrix44f *src);
void func_001DA850(igMatrix44f *m, const igVec3f *axis, f32 angle);
igResult func_001DB2E0(igMatrix44f *dst, igMatrix44f *src);
void camera_node_aim(CamNode *cam);
void camera_node_orbit(CamNode *cam);
void camera_node_apply_shake(CamNode *cam);
}
extern igVec3f D_004372F8;
/* Closes the strip (the point after the last is the first) and writes it into the vertex array at 0x174, in its colour when
 * flag 0x40000 is set, else black. */
extern "C" void camera_node_write_points(CamNode *strip) {
    VtxColor color;
    igVec2f *points;
    igVec2f *end;

    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    points = strip->points;
    end = &points[strip->count];
    end->x = points[0].x;
    end->y = points[0].y;
    if (strip->flags & 0x40000) {
        color.r = strip->color[0];
        color.g = strip->color[1];
        color.b = strip->color[2];
        color.a = strip->color[3];
    }
    vtx_write_points_2d(strip->vertices, 0, strip->points, &color, strip->count + 1, 0, 0.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_node_write_points);
#endif

/* The node's frame: handbook section 13 (gamemid3) describes it; camera_nodes_update calls it for each
 * of the six nodes. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_node_update);

extern "C" void func_001DC620(igVec3f *out, const igVec3f *v, const igMatrix44f *matrix);
extern "C" void func_001DAFD0(igMatrix44f *m, igVec3f *eye, igVec3f *dir, igVec3f *up);
extern "C" void func_001DBE00(const igQuaternionf *q, igMatrix44f *m);
extern igVec3f D_00487800;
extern igVec3f D_004372F8;

/* Aims the camera node's view matrix from its position along its rotated forward axis. */
extern "C" void camera_node_aim(CamNode *cam) {
    igMatrix44f m;
    igVec3f dir;
    igVec3f eye;
    func_001DBE00((igQuaternionf *)&cam->cur.pose.t.rot, &m);
    D_00487800.x = 0.0f;
    D_00487800.y = 0.0f;
    D_00487800.z = 1.0f;
    func_001DC620(&dir, &D_00487800, &m);
    eye.x = cam->cur.pose.t.pos.x;
    eye.y = cam->cur.pose.t.pos.y;
    eye.z = cam->cur.pose.t.pos.z;
    func_001DAFD0(&cam->matrix, &eye, &dir, &D_004372F8);
    cam->flags &= ~0x10;
}

extern "C" {
void func_001D9A20(igMatrix44f *matrix);
igResult func_001DB2E0(igMatrix44f *dst, igMatrix44f *src);
void func_001D9B90(igMatrix44f *out, const igMatrix44f *a, const igMatrix44f *b);
void func_001DA0F0(igMatrix44f *matrix, const igVec3f *v);
void func_001DA810(igMatrix44f *matrix, const igVec3f *axis, f32 angle);
void func_001DBCE0(igQuaternionf *q, f32 x, f32 y, f32 z);
void func_001DC3C0(igQuaternionf *out, const igQuaternionf *a, const igQuaternionf *b);
void func_001DD370(igVec4f *dst, igVec4f *src, igMatrix44f *m);
void *xform_move_to(CamNode *node, igVec4f *pos, s32 time, s32 mode);
void math_angles_to_direction(igVec4f *out, igVec4f *angles);
}

#ifdef NON_MATCHING
/* Mode 5 of camera_node_update: orbits the node about its look-at point. Turns the point
 * `distance` behind it by the node's angles, moves the node there (xform_move_to), then builds
 * its matrix: a look-at along the angles' direction, or, when two of the direction's components
 * are zero, the rotation matrix moved to the position, turned half a circle and inverted. */
extern "C" void camera_node_orbit(CamNode *cam) {
    igQuaternionf turns[3];
    igQuaternionf q;
    igMatrix44f m;
    igMatrix44f rot;
    igVec4f offset;
    igVec4f dir;
    igVec4f angles;
    igVec3f up;
    igVec3f pos;
    igVec3f eye;
    igVec3f look;

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -cam->cur.distance;
    offset.w = 1.0f;
    func_001DBCE0(&turns[0], 0.0f, 0.0f, cam->cur.pose.t.rot.z);
    func_001DBCE0(&turns[1], cam->cur.pose.t.rot.x, 0.0f, 0.0f);
    func_001DBCE0(&turns[2], 0.0f, cam->cur.pose.t.rot.y, 0.0f);
    func_001DC3C0(&q, &turns[0], &turns[1]);
    func_001DC3C0(&q, &q, &turns[2]);
    func_001DBE00(&q, &rot);
    func_001DD370(&offset, &offset, &rot);
    offset.set(offset.x + cam->cur.target.x, offset.y + cam->cur.target.y, offset.z + cam->cur.target.z,
               offset.w + cam->cur.target.w);
    xform_move_to(cam, &offset, 0, 0);
    angles.x = cam->cur.pose.t.rot.x;
    angles.y = cam->cur.pose.t.rot.y;
    angles.z = cam->cur.pose.t.rot.z;
    angles.w = cam->cur.pose.t.rot.w;
    math_angles_to_direction(&dir, &angles);
    if ((dir.x == 0.0f && dir.y == 0.0f) || (dir.x == 0.0f && dir.z == 0.0f) ||
        (dir.y == 0.0f && dir.z == 0.0f)) {
        func_001D9A20(&m);
        func_001D9B90(&m, &m, &rot);
        pos.x = cam->cur.pose.t.pos.x;
        pos.y = cam->cur.pose.t.pos.y;
        pos.z = cam->cur.pose.t.pos.z;
        func_001DA0F0(&m, &pos);
        func_001DA810(&m, &D_004372F8, -3.141592f);
        func_001DB2E0(&cam->matrix, &m);
    } else {
        func_001DC620(&up, &D_004372F8, &rot);
        look.x = dir.x;
        look.y = dir.y;
        look.z = dir.z;
        eye.x = cam->cur.pose.t.pos.x;
        eye.y = cam->cur.pose.t.pos.y;
        eye.z = cam->cur.pose.t.pos.z;
        func_001DAFD0(&cam->matrix, &eye, &look, &up);
    }
    cam->flags &= ~0x10;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_node_orbit);
#endif

extern "C" void *anim_start(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);

/* Sets the colour at once (time 0) or fades it to `color` over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8; stops the running fade first unless the mode has 0x1028. */
extern "C" void camera_node_set_color(CamNode *obj, u8 *color, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    u16 mode = flags >> 8;

    if (!(mode & 0x1028)) {
        anim_stop_in_range(obj->color, &obj->borderColor);
    }
    if (time == 0) {
        obj->color[0] = color[0];
        obj->color[1] = color[1];
        obj->color[2] = color[2];
        obj->color[3] = color[3];
        obj->flags |= 0x20;
    } else {
        anim_start((u32)obj->color, 0, (u32)obj->color, (u32)color, 2, steps, mode, time);
        obj->flags |= 0x20;
    }
}

extern "C" {
void scene_load_matrices(Scene *renderer);
void scene_set_blend_mode(Scene *renderer, u32 bits);
void scene_draw_fullscreen_quad(Scene *renderer, u8 *colors, f32 z);
void camera_node_draw_border(CamNode *cam);
}

/* Draws the camera node's line strip (flag 4): offsets the screen by the node's 0x168/0x16C as
 * camera_node_apply_screen_offset does, then draws `count - 2` strip primitives from its vertex array with the
 * renderer's states around them. */
extern "C" void camera_node_draw_points(CamNode *cam) {
    if (cam->flags & 4) {
        igPsx2VisualContext *cast;
        igVisualContext *current;
        igVisualContext *context;
        u8 color[4];

        current = g_scene->context;
        if (current != NULL && ig_object_is_of_type(current, igPsx2VisualContext::_Meta)) {
            cast = (igPsx2VisualContext *)current;
        } else {
            cast = NULL;
        }
        {
            igRef<igPsx2VisualContext> ref = cast;
            func_001B5B10(ref, 0x6C00 - (s16)(16.0f * cam->pointsOffset[0]), 0x7200 - (s16)(16.0f * cam->pointsOffset[1]));
        }
        context = g_scene->context;
        scene_load_matrices(g_scene);
        scene_set_blend_mode(g_scene, 0x20000000);
        context->setAlphaEnable(false);
        context->setDepthTestFunc(7);
        context->setDepthWrite(true);
        context->setTexEnable(0, false);
        color[0] = 0;
        color[1] = 0;
        color[2] = 0x80;
        color[3] = 0;
        scene_draw_fullscreen_quad(g_scene, color, 320.0f);
        context->setVertexArray(cam->vertices);
        context->drawPrimitives(5, cam->count - 2, 0);
        context->setDepthTestFunc(3);
        context->setAlphaEnable(true);
        scene_set_blend_mode(g_scene, 0);
        scene_set_blend_mode(g_scene, 0);
        camera_node_draw_border(cam);
    }
}

extern "C" {
void func_001DA0B0(igMatrix44f *m, igVec3f *in);
void func_001DA0D0(igMatrix44f *m, igVec3f *out);
}

/* Draws a border along the polygon of the camera node's points when flags 4 and 0x100000 are set
 * (camera_node_draw_points and game_draw_frame call it), with the screen offset of 0x168.
 * - copies the points without repeats; fewer than 3 left draws nothing;
 * - for each edge takes its unit direction (func_002B7700) and moves it out by the width at 0x18C
 *   along its normal;
 * - each edge's two corners are where the moved edge meets its neighbours' (line2d_intersect), and
 *   the four points go to the vertex array at 0x178 in colour 0x188 at depth 318
 *   (vtx_write_points_2d), drawn as a two-primitive strip with depth test 7. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_node_draw_border);

/* Returns the screen-shake offset: it swings between 0x190 and 0x19C as the timer at 0x1A8 runs
 * down (handbook 3.6, game53). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_node_get_shake);

/* Moves the node's matrix by its shift (camera_node_get_shake). */
extern "C" void camera_node_apply_shake(CamNode *cam) {
    igVec3f shifted = camera_node_get_shake(cam);
    igVec3f pos;

    func_001DA0D0(&cam->matrix, &pos);
    pos.x += shifted.x;
    pos.y += shifted.y;
    pos.z += shifted.z;
    func_001DA0B0(&cam->matrix, &pos);
}

/* Stops every animation inside the node (anim range of the whole node) and clears flags 2 and 0x100. */
void cam_stop_anims(CamNode *node) {
    anim_stop_in_range(node, node + 1);
    node->flags &= ~0x102;
}

extern "C" {
void camera_node_update(CamNode *node);
}
/* Empties the six node slots and sets the current number to 0xFFFF; returns the slots. */
CamNodes *camera_nodes_init(CamNodes *slots) {
    slots->current = 0xFFFF;
    slots->nodes[0] = NULL;
    slots->nodes[1] = NULL;
    slots->nodes[2] = NULL;
    slots->nodes[3] = NULL;
    slots->nodes[4] = NULL;
    slots->nodes[5] = NULL;
    slots->flag = 0;
    return slots;
}

/* Destroys every node of the slots (camera_node_delete), then frees the slots when `flag` is
 * positive; returns them. */
extern "C" CamNodes *camera_nodes_delete(CamNodes *slots, s16 flag) {
    if (slots != NULL) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (slots->nodes[i] != NULL) {
                camera_node_delete(slots->nodes[i], 1);
                slots->nodes[i] = NULL;
            }
        }
        if (flag > 0) {
            func_0014F780(slots);
        }
    }
    return slots;
}

/* NonMatching: the game pads the loop's join label after a branch-likely (difference 33's open case); see docs/hard-functions.md */
/* Draws every node of the slots (camera_node_update) unless the slots are hidden. */
extern "C" void camera_nodes_update(CamNodes *slots) {
    if (!slots->flag) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (slots->nodes[i] != NULL) {
                camera_node_update(slots->nodes[i]);
            }
        }
    }
}

/* Returns node `index`, NULL from 6. */
CamNode *camera_nodes_get(CamNodes *slots, s32 index) {
    if (index < 6) {
        return slots->nodes[index];
    }
    return NULL;
}

/* Replaces the node in slot `index` with a new one (`delete slots[i]; slots[i] = new Node;`
 * written out with the calls the compiler makes) and returns it. */
CamNode *camera_nodes_create(CamNode **slots, s32 index) {
    CamNode **slot = &slots[index];
    CamNode *node;

    if (*slot != NULL) {
        camera_node_delete(*slot, 1);
    }
    node = (CamNode *)operator_new(sizeof(CamNode));
    if (node != NULL) {
        node = camera_node_init(node);
    }
    *slot = node;
    xform_reset(*slot);
    return *slot;
}

/* Misses on the loop induction variable (docs/hard-functions.md). */
s32 camera_nodes_find(CamNodes *slots, CamNode *node) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (slots->nodes[i] == node) {
            return i;
        }
    }
    return -1;
}

/* Makes node `index` the camera g_camera (creating it with camera_nodes_create when the slot is empty
 * or out of range), stores `index` as the current number and returns the node. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", camera_nodes_select);

/* Starts the node's border colour (borderColor, 0x188; anim_value_start type 2, four bytes)
 * towards target over arg2, the colour camera_node_draw_border draws the border in. */
void camera_node_set_border_color(CamNode *node, const void *target, s32 frames, s32 mode) {
    anim_value_start(&node->borderColor, target, frames, 2, mode);
}

/* Starts the node's border width (borderWidth, 0x18C; anim_value_start type 5, an int) towards
 * target over arg2: camera_node_draw_border moves each edge of the border out by it. */
void camera_node_set_border_width(CamNode *node, s32 target, s32 frames, s32 mode) {
    anim_value_start(&node->borderWidth, &target, frames, 5, mode);
}

/* Sets up animation tracking: clears D_0048F840 (the node bit map), sets D_0048F844 to -1 and
 * builds the heap g_anim_heap over the 0x8000 bytes of g_anim_heap_buffer (heap_init, 0x200 slots). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", anim_init);

#ifdef NON_MATCHING
extern "C" {
extern s32 D_0048F848;
extern u16 D_0048F84C[];
s32 anim_bit_alloc(void);
}

/* Finds the next free bit from the cursor on, wrapping at 0x200 and skipping full halfwords,
 * marks it used and returns it; -1 when every bit is taken. */
s32 anim_bit_alloc(void) {
    s32 n = D_0048F848;
    s32 count = 0x200;
    s32 bit;
    s32 mask;

    while (count-- != 0) {
        if (n >= 0x200) {
            n -= 0x200;
        }
        bit = n & 0xF;
        if (bit == 0 && D_0048F840.bits[n >> 4] == 0xFFFF) {
            n += 0x10;
            continue;
        }
        mask = 1 << bit;
        if (D_0048F840.bits[n >> 4] & mask) {
            n++;
            continue;
        }
        D_0048F84C[n >> 4] |= (u16)mask;
        D_0048F848 = n + 1;
        return n;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", anim_bit_alloc);
#endif

/* Matches, but its jump table is in the data the image keeps as assembly
 * (jtbl_00440CF0); it links from C once this unit's .rodata is split. */
/* Reads a value of type `type` into a 32-bit slot; types without a case are copied whole,
 * with their size from g_value_type_sizes. */
void value_read(s32 *dst, void *src, s32 type) {
    switch (type) {
    case 0:
        *dst = *(s8 *)src;
        break;
    case 1:
        *dst = *(u8 *)src;
        break;
    case 3:
        *dst = *(s16 *)src;
        break;
    case 4:
        *dst = *(u16 *)src;
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
        *dst = *(s32 *)src;
        break;
    default:
        memcpy(dst, src, g_value_type_sizes[type]);
        break;
    }
}

/* Starts animating a value: allocates a tracked node (anim_bit_alloc, heap_alloc) for the value,
 * its start and target, type, step count, mode and time, and returns it. anim_value_start wraps it. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", anim_start);

/* Steps one tracked node: adds the frame time to its elapsed time (0x18) against its duration
 * (0x14), writes the interpolated value by type (colour types through color_lerp), calls its
 * callback (0x1C, argument 0x20) and frees the node when it ends. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", anim_node_update);

/* The tracked node of a value's address, or NULL. */
AnimNode *anim_find_value(void *value) {
    HeapBlock *slot = g_anim_heap.slots;
    s32 i;
    for (i = 0; i <= g_anim_heap.last; i++, slot++) {
        if (((AnimNode *)slot->data) != NULL && ((AnimNode *)slot->data)->value == value) {
            return ((AnimNode *)slot->data);
        }
    }
    return NULL;
}

/* The first tracked node whose value address lies in [start, end), or 0. */
s32 anim_find_in_range(u32 start, u32 end) {
    HeapBlock *slot = g_anim_heap.slots;
    s32 i;
    for (i = 0; i <= g_anim_heap.last; i++, slot++) {
        if (((AnimNode *)slot->data) != NULL && (u32)((AnimNode *)slot->data)->value >= start && (u32)((AnimNode *)slot->data)->value < end) {
            return (s32)((AnimNode *)slot->data);
        }
    }
    return 0;
}

extern "C" {
extern u16 D_0048F84C[];
}

/* Stops tracking a value's address: frees its node's bit in the allocation map and removes the
 * node from the heap (heap_free); 1 if it was tracked, else 0. */
extern "C" s32 anim_stop_value(void *value) {
    HeapBlock *slot = g_anim_heap.slots;
    s32 i;
    for (i = 0; i <= g_anim_heap.last; i++, slot++) {
        AnimNode *node = ((AnimNode *)slot->data);
        if (node != NULL && node->value == value) {
            s32 bit = node->bit;
            s32 mask = (u16)~(1 << (bit & 0xF));
            D_0048F84C[bit >> 4] &= mask;
            heap_free(&g_anim_heap, node);
            return 1;
        }
    }
    return 0;
}

/* Stops every tracked node whose value address lies in [start, end) (interrupts off): frees its
 * bit and its heap block. Returns how many it stopped. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", anim_stop_in_range);

extern "C" void anim_node_update(AnimNode *node, s32 arg1, f32 time);

/* Calls anim_node_update for every tracked node whose value address lies in [start, end) and
 * returns how many there were. */
extern "C" s32 anim_update_in_range(void *start, void *end, s32 arg2, f32 time) {
    HeapBlock *slot = g_anim_heap.slots;
    s32 i;
    s32 count = 0;
    for (i = 0; i <= g_anim_heap.last; i++, slot++) {
        if (((AnimNode *)slot->data) != NULL && ((AnimNode *)slot->data)->value != NULL && ((AnimNode *)slot->data)->value >= start && ((AnimNode *)slot->data)->value < end) {
            anim_node_update(((AnimNode *)slot->data), arg2, time);
            count++;
        }
    }
    return count;
}

/* Starts tracking a value toward target over `frames` frames (type indexes g_value_type_sizes;
 * `mode`'s low byte is the step count minus one, its high bits the flags); with no frames it
 * copies at once. */
s32 anim_value_start(void *value, const void *target, s32 frames, s32 type, s32 mode) {
    s32 count = (u16)((mode & 0xFF) + 1);
    s32 flags = (u16)(mode >> 8);

    if (!(flags & 0x1028)) {
        anim_stop_in_range(value, (u8 *)value + g_value_type_sizes[type]);
    }
    if (frames == 0) {
        memcpy(value, target, g_value_type_sizes[type]);
        return 0;
    }
    return (s32)anim_start((u32)value, 0, (u32)value, (u32)target, type, count, flags | 0x8000, frames);
}

#ifdef NON_MATCHING
/* Whether another tracked node's value address lies inside this node's value
 * (hard-functions.md: the game's loop-padding nop, and slot/start colouring). */
extern "C" s32 anim_node_overlaps(AnimNode *node) {
    s32 i;
    HeapBlock *slot = g_anim_heap.slots;
    char *end = (char *)node->value + g_value_type_sizes[node->type];
    for (i = 0; i <= g_anim_heap.last; i++, slot++) {
        if (((AnimNode *)slot->data) == NULL) {
            continue;
        }
        if (((AnimNode *)slot->data) != node && ((AnimNode *)slot->data)->value != NULL && ((AnimNode *)slot->data)->value >= node->value && ((AnimNode *)slot->data)->value < end) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", anim_node_overlaps);
#endif

/* Sets a node's callback and its argument, unless the node is NULL. */
void anim_node_set_callback(UnkPair *pair, s32 callback, s32 arg) {
    if (pair != NULL) {
        pair->callback = callback;
        pair->callbackArg = arg;
    }
}

/* Sets the callback pair (0x1C/0x20) of every tracked node of a value's address. */
extern "C" void anim_set_callback(void *value, s32 callback, s32 arg) {
    HeapBlock *slot = g_anim_heap.slots;
    s32 i;
    for (i = 0; i <= g_anim_heap.last; i++, slot++) {
        if (((AnimNode *)slot->data) != NULL && ((AnimNode *)slot->data)->value == value) {
            anim_node_set_callback((UnkPair *)((AnimNode *)slot->data), callback, arg);
        }
    }
}

/* Brings a node's target angle (0x34) within half a turn of its start angle (0x30). */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", anim_node_wrap_angle);

#ifdef NON_MATCHING
/* Angles (view): a start and a target triple in radians. */
typedef struct UnkAngles {
    /* 0x00 */ char pad00[0x30];
    /* 0x30 */ f32 from[4];
    /* 0x40 */ f32 to[3];
} UnkAngles;

/* Brings each target angle within half a turn of its start angle (hard-functions.md: the
 * game reloads the constants on every pass). */
extern "C" void anim_node_wrap_angles(UnkAngles *a) {
    s32 i;
    for (i = 0; i < 3; i++) {
        f32 to = a->to[i];
        f32 d = to - a->from[i];
        if (d > 3.141592f) {
            to -= 6.283184f;
        } else if (d < -3.141592f) {
            to += 6.283184f;
        }
        a->to[i] = to;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", anim_node_wrap_angles);
#endif

/* Sets the elapsed time of every tracked node whose value address lies in [start, end). */
extern "C" void anim_set_elapsed_in_range(void *start, void *end, s32 value) {
    HeapBlock *slot = g_anim_heap.slots;
    f32 f = value;
    s32 i;
    for (i = 0; i <= g_anim_heap.last; i++, slot++) {
        if (((AnimNode *)slot->data) != NULL && ((AnimNode *)slot->data)->value >= start && ((AnimNode *)slot->data)->value < end) {
            ((AnimNode *)slot->data)->elapsed = f;
        }
    }
}

/* Alchemy class registration at start-up: app_register_classes registers 177 classes, one call each. */
extern "C" {
void registerClass__20igExternalImageEntryFv(void);
void registerClass__23igVirtualCFuncMetaFieldFv(void);
void registerClass__29igUnsignedShortArrayMetaFieldFv(void);
void registerClass__28igUnsignedLongArrayMetaFieldFv(void);
void registerClass__27igUnsignedIntArrayMetaFieldFv(void);
void registerClass__28igUnsignedCharArrayMetaFieldFv(void);
void registerClass__22igStringArrayMetaFieldFv(void);
void registerClass__21igShortArrayMetaFieldFv(void);
void registerClass__22igRawRefArrayMetaFieldFv(void);
void registerClass__17igObjectStringMapFv(void);
void registerClass__17igNamedObjectListFv(void);
void registerClass__25igObjectRefArrayMetaFieldFv(void);
void registerClass__25igMemoryRefArrayMetaFieldFv(void);
void registerClass__21igMemoryFileEntryListFv(void);
void registerClass__20igLongArrayMetaFieldFv(void);
void registerClass__21igFloatArrayMetaFieldFv(void);
void registerClass__20igEnumArrayMetaFieldFv(void);
void registerClass__17igDoubleMetaFieldFv(void);
void registerClass__22igDoubleArrayMetaFieldFv(void);
void registerClass__21igDependencyMetaFieldFv(void);
void registerClass__10igLongListFv(void);
void registerClass__20igBoolArrayMetaFieldFv(void);
void registerClass__27igMemoryDescriptorMetaFieldFv(void);
void registerClass__29igRayIntersectionFunctionListFv(void);
void registerClass__25igExtendByRayFunctionListFv(void);
void registerClass__25igContainsRayFunctionListFv(void);
void registerClass__25igExtendByVecFunctionListFv(void);
void registerClass__25igContainsVecFunctionListFv(void);
void registerClass__19igEmptyFunctionListFv(void);
void registerClass__21igIsEmptyFunctionListFv(void);
void registerClass__23igTransformFunctionListFv(void);
void registerClass__23igGetCenterFunctionListFv(void);
void registerClass__26igIntersectionFunctionListFv(void);
void registerClass__22igExtendByFunctionListFv(void);
void registerClass__22igContainsFunctionListFv(void);
void registerClass__16igVec3fMetaFieldFv(void);
void registerClass__16igVec2fMetaFieldFv(void);
void registerClass__11igVec3fListFv(void);
void registerClass__16igVec4fMetaFieldFv(void);
void registerClass__17igVec4ucMetaFieldFv(void);
void registerClass__20igMatrix44fMetaFieldFv(void);
void registerClass__25igTrackedElementMetaFieldFv(void);
void registerClass__14igViewportAttrFv(void);
void registerClass__18igTextureStateAttrFv(void);
void registerClass__24igTextureMatrixStateAttrFv(void);
void registerClass__13igTextureListFv(void);
void registerClass__21igTextureFunctionAttrFv(void);
void registerClass__19igLightingStateAttrFv(void);
void registerClass__21igDepthWriteStateAttrFv(void);
void registerClass__14igCullFaceAttrFv(void);
void registerClass__16igBlendStateAttrFv(void);
void registerClass__19igBlendFunctionAttrFv(void);
void registerClass__10igAttrPoolFv(void);
void registerClass__14igAttrListListFv(void);
void registerClass__10igAttrListFv(void);
void registerClass__16igAlphaStateAttrFv(void);
void registerClass__21igVec4fArrayMetaFieldFv(void);
void registerClass__23igNonRefCountedNodeListFv(void);
void registerClass__10igNodeListFv(void);
void registerClass__23igTraversalFunctionListFv(void);
void registerClass__22igTransformSequence1_5Fv(void);
void registerClass__17igQuaternionfListFv(void);
void registerClass__11igTransformFv(void);
void registerClass__9igAttrSetFv(void);
void registerClass__12igShaderInfoFv(void);
void registerClass__19igShaderFactoryListFv(void);
void registerClass__11igSceneInfoFv(void);
void registerClass__15igGraphPathListFv(void);
void registerClass__11igGraphPathFv(void);
void registerClass__11igAnimationFv(void);
void registerClass__22igAnimationBindingListFv(void);
void registerClass__20igAnimationTrackListFv(void);
void registerClass__35igAnimationTransitionDefinitionListFv(void);
void registerClass__31igAnimationCombinerBoneInfoPoolFv(void);
void registerClass__20igAnimationStatePoolFv(void);
void registerClass__18igIniShaderFactoryFv(void);
void registerClass__8igCameraFv(void);
void registerClass__7igAABoxFv(void);
void registerClass__11igVec4fListFv(void);
void registerClass__20igPrimLengthArray1_1Fv(void);
void registerClass__16igVertexArray1_1Fv(void);
void registerClass__14igMaterialAttrFv(void);
void registerClass__17igGeometrySetAttrFv(void);
void registerClass__17igGeometryAttr1_5Fv(void);
void registerClass__11igColorAttrFv(void);
void registerClass__14igDataPumpInfoFv(void);
void registerClass__14igDataPumpListFv(void);
void registerClass__10igDataPumpFv(void);
void registerClass__10igGeometryFv(void);
void registerClass__21igDataPumpVec4fSourceFv(void);
void registerClass__30igDataPumpVec4fLinearInterfaceFv(void);
void registerClass__7igGroupFv(void);
void registerClass__14igPropertyListFv(void);
void registerClass__10igPropertyFv(void);
void registerClass__13igStringValueFv(void);
void registerClass__11igStringKeyFv(void);
void registerClass__16igHashedUserInfoFv(void);
void registerClass__9igBitMaskFv(void);
void registerClass__10igSkinListFv(void);
void registerClass__18igSkeletonBoneInfoFv(void);
void registerClass__22igSkeletonBoneInfoListFv(void);
void registerClass__10igSkeletonFv(void);
void registerClass__14igSkeletonListFv(void);
void registerClass__18igAnimationBindingFv(void);
void registerClass__16igAnimationTrackFv(void);
void registerClass__19igAnimationDatabaseFv(void);
void registerClass__15igAnimationListFv(void);
void registerClass__16igAppearanceListFv(void);
void registerClass__23igAnimationCombinerListFv(void);
void registerClass__6igSkinFv(void);
void registerClass__27igModelViewMatrixBoneSelectFv(void);
void registerClass__31igAnimationTransitionDefinitionFv(void);
void registerClass__30igAnimationTransitionPointListFv(void);
void registerClass__26igAnimationTransitionPointFv(void);
void registerClass__27igAnimationTransitionParamsFv(void);
void registerClass__6igClutFv(void);
void registerClass__7igImageFv(void);
void registerClass__13igTextureAttrFv(void);
void registerClass__17igImageMipMapListFv(void);
void registerClass__17igTextureBindAttrFv(void);
void registerClass__18igMaterialModeAttrFv(void);
void registerClass__14igNodeListListFv(void);
void registerClass__28igInterpretedShaderProcessorFv(void);
void registerClass__23igInterpretedShaderDataFv(void);
void registerClass__19igInterpretedShaderFv(void);
void registerClass__11igIntObjectFv(void);
void registerClass__13igFloatObjectFv(void);
void registerClass__12igBoolObjectFv(void);
void registerClass__16igLightStateAttrFv(void);
void registerClass__11igLightAttrFv(void);
void registerClass__20igLightStateAttrListFv(void);
void registerClass__11igLightListFv(void);
void registerClass__15igLightStateSetFv(void);
void registerClass__10igLightSetFv(void);
void registerClass__16igDepthStateAttrFv(void);
void registerClass__22igVertexBlendStateAttrFv(void);
void registerClass__31igModelViewMatrixBoneSelectListFv(void);
void registerClass__7igActorFv(void);
void registerClass__12igAppearanceFv(void);
void registerClass__19igAnimationCombinerFv(void);
void registerClass__35igAnimationCombinerBoneInfoListListFv(void);
void registerClass__31igAnimationCombinerBoneInfoListFv(void);
void registerClass__27igAnimationCombinerBoneInfoFv(void);
void registerClass__16igAnimationStateFv(void);
void registerClass__20igAnimationStateListFv(void);
void registerClass__23igAnimationModifierListFv(void);
void registerClass__19igBlendMatrixSelectFv(void);
void registerClass__11igActorInfoFv(void);
void registerClass__11igActorListFv(void);
void registerClass__14igFogStateAttrFv(void);
void registerClass__9igFogAttrFv(void);
void registerClass__15igMatrix44fListFv(void);
void registerClass__24igTextureCoordSourceAttrFv(void);
void registerClass__25igModelViewMatrixAttrListFv(void);
void registerClass__20igMultiTextureShaderFv(void);
void registerClass__20igMatrixOptStateAttrFv(void);
void registerClass__12igShaderDataFv(void);
void registerClass__17igShaderProcessorFv(void);
void registerClass__14igSimpleShaderFv(void);
void registerClass__11igBillboardFv(void);
void registerClass__13igTextureInfoFv(void);
void registerClass__23igNonRefCountedAttrListFv(void);
void registerClass__27igEnvironmentMapShader2ListFv(void);
void registerClass__21igBlendListRecordListFv(void);
void registerClass__15igCompiledGraphFv(void);
void registerClass__23igCompiledTransformListFv(void);
void registerClass__18igUnsignedCharListFv(void);
void registerClass__11igFloatListFv(void);
void registerClass__13igIntListListFv(void);
void registerClass__15igVec3fListListFv(void);
void registerClass__19igMorphSequenceDataFv(void);
void registerClass__23igMorphSequenceDataListFv(void);
void registerClass__15igMorphSequenceFv(void);
void registerClass__15igMorphInstanceFv(void);
void registerClass__11igMorphBaseFv(void);
void registerClass__16igShadeModelAttrFv(void);
void registerClass__17igCommonTraversalFv(void);
}
/* Registers the Alchemy classes the game uses (177 registerClass calls); main calls it first. */
extern "C" void app_register_classes(void) {
    registerClass__20igExternalImageEntryFv();
    registerClass__23igVirtualCFuncMetaFieldFv();
    registerClass__29igUnsignedShortArrayMetaFieldFv();
    registerClass__28igUnsignedLongArrayMetaFieldFv();
    registerClass__27igUnsignedIntArrayMetaFieldFv();
    registerClass__28igUnsignedCharArrayMetaFieldFv();
    registerClass__22igStringArrayMetaFieldFv();
    registerClass__21igShortArrayMetaFieldFv();
    registerClass__22igRawRefArrayMetaFieldFv();
    registerClass__17igObjectStringMapFv();
    registerClass__17igNamedObjectListFv();
    registerClass__25igObjectRefArrayMetaFieldFv();
    registerClass__25igMemoryRefArrayMetaFieldFv();
    registerClass__21igMemoryFileEntryListFv();
    registerClass__20igLongArrayMetaFieldFv();
    registerClass__21igFloatArrayMetaFieldFv();
    registerClass__20igEnumArrayMetaFieldFv();
    registerClass__17igDoubleMetaFieldFv();
    registerClass__22igDoubleArrayMetaFieldFv();
    registerClass__21igDependencyMetaFieldFv();
    registerClass__10igLongListFv();
    registerClass__20igBoolArrayMetaFieldFv();
    registerClass__27igMemoryDescriptorMetaFieldFv();
    registerClass__29igRayIntersectionFunctionListFv();
    registerClass__25igExtendByRayFunctionListFv();
    registerClass__25igContainsRayFunctionListFv();
    registerClass__25igExtendByVecFunctionListFv();
    registerClass__25igContainsVecFunctionListFv();
    registerClass__19igEmptyFunctionListFv();
    registerClass__21igIsEmptyFunctionListFv();
    registerClass__23igTransformFunctionListFv();
    registerClass__23igGetCenterFunctionListFv();
    registerClass__26igIntersectionFunctionListFv();
    registerClass__22igExtendByFunctionListFv();
    registerClass__22igContainsFunctionListFv();
    registerClass__16igVec3fMetaFieldFv();
    registerClass__16igVec2fMetaFieldFv();
    registerClass__11igVec3fListFv();
    registerClass__16igVec4fMetaFieldFv();
    registerClass__17igVec4ucMetaFieldFv();
    registerClass__20igMatrix44fMetaFieldFv();
    registerClass__25igTrackedElementMetaFieldFv();
    registerClass__14igViewportAttrFv();
    registerClass__18igTextureStateAttrFv();
    registerClass__24igTextureMatrixStateAttrFv();
    registerClass__13igTextureListFv();
    registerClass__21igTextureFunctionAttrFv();
    registerClass__19igLightingStateAttrFv();
    registerClass__21igDepthWriteStateAttrFv();
    registerClass__14igCullFaceAttrFv();
    registerClass__16igBlendStateAttrFv();
    registerClass__19igBlendFunctionAttrFv();
    registerClass__10igAttrPoolFv();
    registerClass__14igAttrListListFv();
    registerClass__10igAttrListFv();
    registerClass__16igAlphaStateAttrFv();
    registerClass__21igVec4fArrayMetaFieldFv();
    registerClass__23igNonRefCountedNodeListFv();
    registerClass__10igNodeListFv();
    registerClass__23igTraversalFunctionListFv();
    registerClass__22igTransformSequence1_5Fv();
    registerClass__17igQuaternionfListFv();
    registerClass__11igTransformFv();
    registerClass__9igAttrSetFv();
    registerClass__12igShaderInfoFv();
    registerClass__19igShaderFactoryListFv();
    registerClass__11igSceneInfoFv();
    registerClass__15igGraphPathListFv();
    registerClass__11igGraphPathFv();
    registerClass__11igAnimationFv();
    registerClass__22igAnimationBindingListFv();
    registerClass__20igAnimationTrackListFv();
    registerClass__35igAnimationTransitionDefinitionListFv();
    registerClass__31igAnimationCombinerBoneInfoPoolFv();
    registerClass__20igAnimationStatePoolFv();
    registerClass__18igIniShaderFactoryFv();
    registerClass__8igCameraFv();
    registerClass__7igAABoxFv();
    registerClass__11igVec4fListFv();
    registerClass__20igPrimLengthArray1_1Fv();
    registerClass__16igVertexArray1_1Fv();
    registerClass__14igMaterialAttrFv();
    registerClass__17igGeometrySetAttrFv();
    registerClass__17igGeometryAttr1_5Fv();
    registerClass__11igColorAttrFv();
    registerClass__14igDataPumpInfoFv();
    registerClass__14igDataPumpListFv();
    registerClass__10igDataPumpFv();
    registerClass__10igGeometryFv();
    registerClass__21igDataPumpVec4fSourceFv();
    registerClass__30igDataPumpVec4fLinearInterfaceFv();
    registerClass__7igGroupFv();
    registerClass__14igPropertyListFv();
    registerClass__10igPropertyFv();
    registerClass__13igStringValueFv();
    registerClass__11igStringKeyFv();
    registerClass__16igHashedUserInfoFv();
    registerClass__9igBitMaskFv();
    registerClass__10igSkinListFv();
    registerClass__18igSkeletonBoneInfoFv();
    registerClass__22igSkeletonBoneInfoListFv();
    registerClass__10igSkeletonFv();
    registerClass__14igSkeletonListFv();
    registerClass__18igAnimationBindingFv();
    registerClass__16igAnimationTrackFv();
    registerClass__19igAnimationDatabaseFv();
    registerClass__15igAnimationListFv();
    registerClass__16igAppearanceListFv();
    registerClass__23igAnimationCombinerListFv();
    registerClass__6igSkinFv();
    registerClass__27igModelViewMatrixBoneSelectFv();
    registerClass__31igAnimationTransitionDefinitionFv();
    registerClass__30igAnimationTransitionPointListFv();
    registerClass__26igAnimationTransitionPointFv();
    registerClass__27igAnimationTransitionParamsFv();
    registerClass__6igClutFv();
    registerClass__7igImageFv();
    registerClass__13igTextureAttrFv();
    registerClass__17igImageMipMapListFv();
    registerClass__17igTextureBindAttrFv();
    registerClass__18igMaterialModeAttrFv();
    registerClass__14igNodeListListFv();
    registerClass__28igInterpretedShaderProcessorFv();
    registerClass__23igInterpretedShaderDataFv();
    registerClass__19igInterpretedShaderFv();
    registerClass__11igIntObjectFv();
    registerClass__13igFloatObjectFv();
    registerClass__12igBoolObjectFv();
    registerClass__16igLightStateAttrFv();
    registerClass__11igLightAttrFv();
    registerClass__20igLightStateAttrListFv();
    registerClass__11igLightListFv();
    registerClass__15igLightStateSetFv();
    registerClass__10igLightSetFv();
    registerClass__16igDepthStateAttrFv();
    registerClass__22igVertexBlendStateAttrFv();
    registerClass__31igModelViewMatrixBoneSelectListFv();
    registerClass__7igActorFv();
    registerClass__12igAppearanceFv();
    registerClass__19igAnimationCombinerFv();
    registerClass__35igAnimationCombinerBoneInfoListListFv();
    registerClass__31igAnimationCombinerBoneInfoListFv();
    registerClass__27igAnimationCombinerBoneInfoFv();
    registerClass__16igAnimationStateFv();
    registerClass__20igAnimationStateListFv();
    registerClass__23igAnimationModifierListFv();
    registerClass__19igBlendMatrixSelectFv();
    registerClass__11igActorInfoFv();
    registerClass__11igActorListFv();
    registerClass__14igFogStateAttrFv();
    registerClass__9igFogAttrFv();
    registerClass__15igMatrix44fListFv();
    registerClass__24igTextureCoordSourceAttrFv();
    registerClass__25igModelViewMatrixAttrListFv();
    registerClass__20igMultiTextureShaderFv();
    registerClass__20igMatrixOptStateAttrFv();
    registerClass__12igShaderDataFv();
    registerClass__17igShaderProcessorFv();
    registerClass__14igSimpleShaderFv();
    registerClass__11igBillboardFv();
    registerClass__13igTextureInfoFv();
    registerClass__23igNonRefCountedAttrListFv();
    registerClass__27igEnvironmentMapShader2ListFv();
    registerClass__21igBlendListRecordListFv();
    registerClass__15igCompiledGraphFv();
    registerClass__23igCompiledTransformListFv();
    registerClass__18igUnsignedCharListFv();
    registerClass__11igFloatListFv();
    registerClass__13igIntListListFv();
    registerClass__15igVec3fListListFv();
    registerClass__19igMorphSequenceDataFv();
    registerClass__23igMorphSequenceDataListFv();
    registerClass__15igMorphSequenceFv();
    registerClass__15igMorphInstanceFv();
    registerClass__11igMorphBaseFv();
    registerClass__16igShadeModelAttrFv();
    registerClass__17igCommonTraversalFv();
}

extern "C" void card_init(void);
extern "C" void anim_init(void);
extern "C" s32 game_systems_create(void);
extern "C" s32 snd_init(void);
extern "C" void script_start(s32 which);
extern "C" void board_marker_reset(void);
extern "C" void actors_init(void);
extern "C" void board_recreate(void);
extern "C" void file_queue_create(void);
extern "C" void *operator_new(u32 size);
extern "C" void *ray_probe_create(void *self);
extern Pads g_pads;
extern igObject *g_controller_mgr;
extern void *g_ray_probe;
extern igLongTimer *D_0048FC50;
extern s64 D_00493380;
extern s32 D_004933A0;
extern s64 D_004933A8;

/* Sets up the game's systems, its clock and the option bits. */
/* Sets up the game once at start: its clock, game_systems_create, animation tracking
 * (anim_init), scripts, sound, actors, the board and the option bits. */
extern "C" void game_init(void) {
    void *p;
    igLongTimer *timer;
    card_init();
    pads_hold_controllers(&g_pads, g_controller_mgr);
    anim_init();
    game_systems_create();
    snd_init();
    script_start(0);
    script_vars_reset(0);
    board_marker_reset();
    actors_init();
    board_recreate();
    file_queue_create();
    p = operator_new(0xB0);
    if (p != NULL) {
        p = ray_probe_create(p);
    }
    g_ray_probe = p;
    timer = igLongTimer::instantiateFromPool(NULL);
    D_0048FC50 = timer;
    timer->reset();
    D_00493380 = 0;
    D_004933A0 = 0;
    D_004933A8 = 0;
    g_frame_time = 0;
    g_script_options.unk0_5 = 0;
    g_script_options.unk0_6 = 0;
    g_script_options.unk0_7 = 0;
    g_script_options.unk28 = 0.0f;
    g_script_options.unk18 = 0x100;
}

/* One game frame, called by main before the draw game_draw_frame: pads, scripts and script
 * threads, animations (anim_update_in_range), sound, actors and the play-time clock. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", game_frame);

/* The program entry: registers classes (app_register_classes), makes the window and visual context,
 * runs game_init and then game_frame and the draw each frame until the app quits. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", main);

/* Drops a reference to an Alchemy object. */
void func_002B7480(igObject *object) {
    object->_refCount--;
    if ((object->_refCount & 0x7FFFFF) == 0) {
        ig_object_release(object);
    }
}

/* Stores object at index in list, counting it and releasing the old element. */
extern "C" void objlist_set(igObjectList *list, int index, igObject *object) {
    list->setObject(index, object);
}

extern "C" {
int rand(void);
extern u16 g_rand_table[];
extern s16 g_rand_index;
}

/* Fills the 97-entry random table at g_rand_table with 15-bit values and sets its index to 96. */
extern "C" void rand_init(void) {
    s32 i;

    for (i = 0; i < 0x61; i++) {
        g_rand_table[i] = rand() & 0x7FFF;
    }
    g_rand_index = 0x60;
}

/* A random number for a range of n (callers pick one of n entries with it), drawn from the
 * shuffled table g_rand_table at index g_rand_index. */
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", rand_n);

/* Misses on the loop layout (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* The smallest power of two not below n. */
s32 next_power_of_two(s32 n) {
    s32 p = 1;

    while (p < n) {
        p <<= 1;
    }
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", next_power_of_two);
#endif

#ifdef NON_MATCHING
/* The largest power of two not above n (0 for n < 1). */
extern "C" s32 prev_power_of_two(s32 n) {
    s32 p = 1;

    for (;;) {
        if (n < p) {
            p >>= 1;
            break;
        }
        p <<= 1;
    }
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2B2C00", prev_power_of_two);
#endif

/* Divides v by the length of dir. */
extern "C" void func_002B7700(UnkVec2f *v, UnkVec2f *dir) {
    f32 len = sqrtf(dir->x * dir->x + dir->y * dir->y);

    v->x /= len;
    v->y /= len;
}
