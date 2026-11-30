#include "common.h"
#include <string.h>
#include "alchemy/igTypes.h"
#include "game/stage.h"
#include "game/orient.h"
#include "game/camera.h"
#include "game/board.h"

/* The camera's states: camera_set_state picks a mode or a per-frame handler for g_camera (the
 * handlers below, one per state, ease it towards the board marker or run the debug camera), and
 * the animated camera slots of g_cam_anims give a position, target and angles from the stage's
 * camera nodes.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. The camera
 * g_camera and its nodes are game/stage.h's CamNode. */


typedef struct UnkNode UnkNode;

/* The vtable of the Alchemy node cam_anim_get_view looks up (MWCC's 8-byte header, then the
 * virtual functions). */
typedef struct UnkNodeVtbl {
    /* 0x00 */ void *pad00[22];
    /* 0x58 */ UnkNode *(*getChild)(UnkNode *node, s32 index);
} UnkNodeVtbl;

/* An Alchemy node with a name at 0x08. */
struct UnkNode {
    /* 0x00 */ UnkNodeVtbl *vtbl;
    /* 0x04 */ s32 refCount;
    /* 0x08 */ const char *name;
};

extern "C" {

extern u16 g_pad_held;
extern igVec3f D_004FE9C0;
extern void *_Meta__8igCamera;

s32 ig_object_is_of_type(void *object, void *meta);
void node_visit_tree(igObject *root, void *meta, s32 (*callback)(void *, void **), void **out);

igVec4f *xform_get_angles(CamNode *cam);
CamNode *camera_nodes_get(CamNodes *slots, s32 index);
CamPose *cam_pose_copy(CamPose *dst, CamPose *src);

void camera_set_state(s32 mode, u8 index);
s32 func_0036DEF0(CamNode *cam);
s32 func_0036DF30(CamNode *cam);
s32 func_0036DF40(CamNode *cam);
s32 func_0036DF50(CamNode *cam);
s32 camera_state_follow_marker(CamNode *cam);
s32 camera_state_follow_saved_marker(CamNode *cam);
s32 func_0036E0B0(CamNode *cam);
s32 camera_state_wait_11(CamNode *cam);
s32 camera_state_wait_12(CamNode *cam);
s32 func_0036E140(CamNode *cam);
s32 camera_debug_update(CamNode *cam);
s32 camera_search_found(void *object, void **out);
void *cam_anim_find_camera(s32 index);
CamAnim *cam_anim_init(CamAnim *entry);
void cam_anim_get_view(s32 slot, igVec3f *pos, igVec3f *target, igVec4f *angles);


void func_001D9B90(igMatrix44f *out, igMatrix44f *a, igMatrix44f *b);
void func_001DA0D0(igMatrix44f *m, igVec3f *out);
void func_001DD370(igVec4f *out, const igVec4f *in, igMatrix44f *m);
void xform_build_matrix(void *entry, igMatrix44f *out);
UnkNode *node_find_by_name(s32 list, const char *name);
igMatrix44f node_get_world_matrix(UnkNode *node, s32 time);

}

/* Sets the camera's mode (0-5) or its state handler (6 and up). */
void camera_set_state(s32 mode, u8 index) {
    switch (mode) {
    case 0:
        g_camera->mode = 0;
        g_camera->handler = NULL;
        break;
    case 1:
        g_camera->mode = 1;
        g_camera->handler = NULL;
        break;
    case 2:
        g_camera->mode = 2;
        g_camera->handler = NULL;
        break;
    case 3:
        g_camera->mode = 3;
        g_camera->handler = NULL;
        break;
    case 4:
        g_camera->mode = 4;
        g_camera->handler = NULL;
        break;
    case 5:
        g_camera->mode = 5;
        g_camera->handler = NULL;
        break;
    case 6:
        g_camera->unk2C0.index = index;
        g_camera->handler = func_0036DEF0;
        break;
    case 7:
        g_camera->handler = func_0036DF30;
        break;
    case 8:
        g_camera->handler = func_0036DF40;
        break;
    case 9:
        g_camera->unk2C0.index = index;
        g_camera->handler = func_0036DF50;
        break;
    case 10:
        g_camera->unk2C0.index = index;
        g_camera->handler = func_0036DF50;
        break;
    case 11:
    case 12:
        g_camera->handler = camera_state_follow_marker;
        break;
    case 13:
        g_camera->handler = func_0036E0B0;
        break;
    case 14:
        g_camera->handler = camera_state_wait_11;
        break;
    case 15:
        g_camera->handler = camera_state_wait_12;
        break;
    case 16:
        g_camera->handler = func_0036E140;
        break;
    case 17:
        g_camera->handler = camera_debug_update;
        break;
    case 23:
    case 24:
        g_camera->handler = camera_state_follow_saved_marker;
        break;
    }
}

/* Camera state 6: cam_pose_copy with camera node `cam->unk2C0.index` each frame; returns 0. */
s32 func_0036DEF0(CamNode *cam) {
    cam_pose_copy(&cam->cur, &camera_nodes_get(g_camera_nodes, cam->unk2C0.index)->cur);
    return 0;
}

/* Camera state 7: does nothing; returns 0. */
s32 func_0036DF30(CamNode *cam) {
    return 0;
}

/* Camera state 8: does nothing; returns 0. */
s32 func_0036DF40(CamNode *cam) {
    return 0;
}

/* Camera states 9 and 10 (they also store an index at 0x2C0): does nothing; returns 5. */
s32 func_0036DF50(CamNode *cam) {
    return 5;
}

/* Camera states 11 and 12: eases the position towards g_board_marker.pos, the board marker's world
 * position (marker g_board_marker + 0x30), while bit 0 or 2 of the marker's g_board_marker.flags is set; returns 5. */
#ifdef NON_MATCHING
s32 camera_state_follow_marker(CamNode *cam) {
    if (g_board_marker.flags & 5) {
        igVec4f *pos = &cam->cur.target;
        pos->x += 60.0f * ((g_board_marker.pos.x - pos->x) / 4.0f) / 30.0f;
        pos->y += 60.0f * ((g_board_marker.pos.y - pos->y) / 32.0f) / 30.0f;
        pos->z += 60.0f * ((g_board_marker.pos.z - pos->z) / 4.0f) / 30.0f;
    }
    return 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", camera_state_follow_marker);
#endif

/* Camera states 23 and 24: eases the position towards D_004FE9C0 (y eight times slower), a copy of
 * the board marker's position that only script_op_board_cursor writes; camera_state_follow_marker
 * without the marker flag test. Returns 5. */
#ifdef NON_MATCHING
s32 camera_state_follow_saved_marker(CamNode *cam) {
    cam->cur.target.x += 60.0f * ((D_004FE9C0.x - cam->cur.target.x) / 4.0f) / 30.0f;
    cam->cur.target.y += 60.0f * ((D_004FE9C0.y - cam->cur.target.y) / 32.0f) / 30.0f;
    cam->cur.target.z += 60.0f * ((D_004FE9C0.z - cam->cur.target.z) / 4.0f) / 30.0f;
    return 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", camera_state_follow_saved_marker);
#endif

/* Camera state 13: does nothing; returns 5. */
s32 func_0036E0B0(CamNode *cam) {
    return 5;
}

/* Camera state 14: switches to state 11 (follow the board marker) once the float at 0x2C0 is 0;
 * returns 5. */
s32 camera_state_wait_11(CamNode *cam) {
    if (cam->unk2C0.value == 0.0f) {
        camera_set_state(11, 0);
    }
    return 5;
}

/* Camera state 15: switches to state 12 (follow the board marker) once the float at 0x2C0 is 0;
 * returns 5. */
s32 camera_state_wait_12(CamNode *cam) {
    if (cam->unk2C0.value == 0.0f) {
        camera_set_state(12, 0);
    }
    return 5;
}

/* Camera state 16: does nothing; returns 5. */
s32 func_0036E140(CamNode *cam) {
    return 5;
}

/* Debug camera: R1/R2 change the value at 0x84, triangle/circle, cross/square and L1/L2 move
 * the position, the d-pad turns the camera; both angles are kept in [-pi, pi]. */
#ifdef NON_MATCHING
s32 camera_debug_update(CamNode *cam) {
    if (g_pad_held & 0x800) {
        cam->cur.distance -= 1.0f;
    } else if (g_pad_held & 0x200) {
        cam->cur.distance += 1.0f;
    }
    if (g_pad_held & 0x1000) {
        cam->cur.target.z += 1.0f;
    } else if (g_pad_held & 0x2000) {
        cam->cur.target.z -= 1.0f;
    }
    if (g_pad_held & 0x4000) {
        cam->cur.target.x += 1.0f;
    } else if (g_pad_held & 0x8000) {
        cam->cur.target.x -= 1.0f;
    }
    if (g_pad_held & 0x400) {
        cam->cur.target.y += 1.0f;
    } else if (g_pad_held & 0x100) {
        cam->cur.target.y -= 1.0f;
    }
    if (g_pad_held & 0x10) {
        xform_get_angles(cam)->x += 0.1f;
    } else if (g_pad_held & 0x40) {
        xform_get_angles(cam)->x -= 0.1f;
    }
    while (xform_get_angles(cam)->x < -3.141592f) {
        xform_get_angles(cam)->x += 6.283184f;
    }
    while (xform_get_angles(cam)->x > 3.141592f) {
        xform_get_angles(cam)->x -= 6.283184f;
    }
    if (g_pad_held & 0x20) {
        xform_get_angles(cam)->y += 0.1f;
    } else if (g_pad_held & 0x80) {
        xform_get_angles(cam)->y -= 0.1f;
    }
    while (xform_get_angles(cam)->y < -3.141592f) {
        xform_get_angles(cam)->y += 6.283184f;
    }
    while (xform_get_angles(cam)->y > 3.141592f) {
        xform_get_angles(cam)->y -= 6.283184f;
    }
    return 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", camera_debug_update);
#endif

/* Search callback: stores the object found. */
s32 camera_search_found(void *object, void **out) {
    *out = object;
    return 0;
}

#ifdef NON_MATCHING
/* Finds the record of camera slot `slot`, its "<name>.Target" node (or its first child's
 * "<name>_aim" node), and writes the target's and the record's positions at the entry's time
 * (relative to the stage entry in camera byte 0x2C0 unless it is 0xFF) to `pos` and `target`;
 * `angles` gets the look angles, y turned by pi and kept in [-pi, pi]. */
void cam_anim_get_view(s32 slot, igVec3f *pos, igVec3f *target, igVec4f *angles) {
    UnkNode *found = NULL;
    char name[0x100];
    igVec3f v;
    s32 id = (s32)(g_cam_anims[g_camera_nodes->current].clips[slot] & 0xFFFFFFFFLL);
    Clip *rec;
    UnkNode *node;
    UnkNode *child;
    const char *s;
    char *p;
    u8 index;
    void *entry;

    if (id == -1) {
        return;
    }
    rec = &g_stage->clips[id];
    node_visit_tree(rec->ref04._ptr, _Meta__8igCamera, camera_search_found, (void **)&found);
    if (found == NULL) {
        return;
    }
    memset(name, 0, sizeof(name));
    s = found->name != NULL ? found->name : "";
    memcpy(name, s, strlen(s));
    p = name + strlen(name);
    memcpy(p, ".Target", strlen(".Target"));
    node = node_find_by_name((s32)rec->ref04._ptr, name);
    if (node == NULL) {
        child = found->vtbl->getChild(found, 0);
        memset(name, 0, sizeof(name));
        s = child->name != NULL ? child->name : "";
        memcpy(name, s, strlen(s));
        p = name + strlen(name);
        memcpy(p, "_aim", strlen("_aim"));
        node = node_find_by_name((s32)rec->ref04._ptr, name);
    }
    if (node == NULL) {
        return;
    }
    igMatrix44f m;
    index = g_camera->unk2C0.index;
    m = node_get_world_matrix(node, (f32)(g_cam_anims[g_camera_nodes->current].pos * 3 / 12500) / 4000.0f);
    if (index != 0xFF) {
        entry = g_stage->entries[index];
        igMatrix44f rel0;
        xform_build_matrix(entry, &rel0);
        func_001D9B90(&m, &m, &rel0);
    }
    func_001DA0D0(&m, &v);
    pos->x = v.x;
    pos->y = v.y;
    pos->z = v.z;
    m = node_get_world_matrix(found, (f32)(g_cam_anims[g_camera_nodes->current].pos * 3 / 12500) / 4000.0f);
    if (index != 0xFF) {
        entry = g_stage->entries[index];
        igMatrix44f rel1;
        xform_build_matrix(entry, &rel1);
        func_001D9B90(&m, &m, &rel1);
    }
    func_001DA0D0(&m, &v);
    target->x = v.x;
    target->y = v.y;
    target->z = v.z;
    func_001DD370(angles, &D_004FE090, &m);
    math_direction_to_angles(angles, angles);
    angles->y += 3.141592f;
    while (angles->y < -3.141592f) {
        angles->y += 6.283184f;
    }
    while (!(angles->y <= 3.141592f)) {
        angles->y -= 6.283184f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", cam_anim_get_view);
#endif

#ifdef NON_MATCHING
void *cam_anim_find_camera(s32 index) {
    void *found = NULL;
    s32 id = (s32)(g_cam_anims[g_camera_nodes->current].clips[index] & 0xFFFFFFFFLL);
    Clip *rec;

    if (id == -1) {
        return NULL;
    }
    rec = &g_stage->clips[id];
    node_visit_tree(rec->ref04._ptr, _Meta__8igCamera, camera_search_found, &found);
    if (found != NULL && ig_object_is_of_type(found, _Meta__8igCamera)) {
        return found;
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", cam_anim_find_camera);
#endif

CamAnim *cam_anim_init(CamAnim *entry) {
    return entry;
}
