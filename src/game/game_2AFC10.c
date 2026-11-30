/* The transform every stage entry, camera node, 2D unit and actor starts with (Transform:
 * position 0x00, rotation 0x10, scale 0x20, flags 0x30) and its animated setters: set at once
 * (time 0) or moved over a time through anim_start/anim_value_start, with xform_mark_dirty
 * marking the transform dirty (flags bits 0 and 1) on each step. The rotation is kept either
 * as a quaternion or, with flags bit 2, as Euler angles (xform_get_angles, xform_get_quat). Then
 * the camera's look-at target and distance, the disc file loader (IOP reset and archive lookup
 * in file_init, 64 load slots in g_file_loader started by file_load_start and stepped each
 * frame by file_loads_update, the unpacker file_decompress), IOP module loading, the Alchemy
 * configuration path and the camera node's set-up, destructor and flags. */
#include "common.h"
#include "game/anim.h"
#include "game/stage.h"
#include "math.h"
#include "alchemy/igPsx2Media.h"
extern "C" u8 D_0040C810;
extern "C" u8 D_0040C811;
extern "C" u8 D_0040C814[];
extern "C" u8 D_0040C815[];
/* Byte tables func_002B20A0 reads: a little-endian u16 start per high byte at 0x40C812, then
 * 8-byte records at 0x40C850 whose bytes 1-3 hold a 24-bit value. */
extern "C" u8 D_0040C812[];
extern "C" u8 D_0040C813[];
extern "C" u8 D_0040C851[];
extern "C" u8 D_0040C852[];
extern "C" u8 D_0040C853[];
extern "C" u32 func_002B20A0(s32 id);

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* An object with three floats animated by anim_value_start; xform_mark_dirty sets its flags when an
 * animation step runs. */
typedef struct XformFloats {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char pad0C[0x14];
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ f32 sz;
    /* 0x2C */ char pad2C[4];
    /* 0x30 */ s32 flags;
} XformFloats;

typedef struct XformQuat {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ igVec4f rot; /* angles in, rebuilt as a quaternion by xform_angles_to_quat */
    /* 0x20 */ char pad20[0x10];
    /* 0x30 */ s32 flags; /* bit 2: rot needs rebuilding */
} XformQuat;

/* Initialised by xform_reset: a vector from D_004373E0, (0, 0, 0, 1), a vector from
 * D_004373F0 and clear flags. */
typedef struct XformVecs {
    /* 0x00 */ igVec4f a;
    /* 0x10 */ igVec4f b;
    /* 0x20 */ igVec4f c;
    /* 0x30 */ s32 flags;
} XformVecs;

/* Caches a vector at 0x10 (computed by func_001DBF80 from the data there); flags bit 2 marks
 * it valid. */
typedef struct XformAngles {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ igVec4f vec;
    /* 0x20 */ char pad20[0x10];
    /* 0x30 */ u32 flags;
} XformAngles;

typedef struct XformRotView {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ igVec4f vec;
} XformRotView;

/* An offset table entry: a 31-bit offset and a flag in the top bit. */
typedef struct FileTableEntry {
    u32 offset : 31;
    u32 flag : 1;
} FileTableEntry;

/* One of the 64 load slots (0x1C bytes) of g_file_loader, from 0x108. */
typedef struct FileLoad {
    /* 0x00 */ s32 state; /* 0 free, 7 loaded */
    /* 0x04 */ void *data;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 size;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u32 start; /* the file's offset in its archive plus the caller's offset (file_load_start_at) */
} FileLoad;

/* g_file_loader: the 32 archives' disc positions (file_init), then the load slots. */
typedef struct FileLoader {
    /* 0x000 */ u8 unk000; /* file_init: 0; D_00486FD1 (1) and D_00486FD2 (0) follow */
    /* 0x001 */ char pad001[7];
    /* 0x008 */ u32 lsn[32]; /* each archive's first sector (sceCdSearchFile), 0 if not found */
    /* 0x088 */ u32 sizes[32]; /* each archive's size in bytes */
    /* 0x108 */ FileLoad slots[64];
    /* 0x808 */ u32 unk808; /* advanced modulo 64 by each load file_load_start_at starts */
    /* 0x80C */ u32 searchStart; /* the slot the free-slot search starts from */
} FileLoader;

extern "C" {

void camera_node_free_points(CamNode *strip);
void func_0014F780(void *block);
void *func_0014F460(s32 size, s32 align);

extern const char *D_00470C98;
extern const float D_004373E0[4];
extern const float D_004373F0[4];
extern FileTableEntry *g_archive_tables[32];
extern s32 *g_archive_unpacked_sizes[];
extern FileLoader g_file_loader;

void func_001DBF80(igVec4f *v, f32 *x, f32 *y, f32 *z);
igVec4f *xform_get_angles(XformAngles *obj);
void xform_mark_dirty(void *value, XformFloats *obj);
void xform_move_x_to(XformFloats *obj, s32 time, s32 mode, f32 target);
void xform_move_y_to(XformFloats *obj, s32 time, s32 mode, f32 target);
void xform_move_z_to(XformFloats *obj, s32 time, s32 mode, f32 target);
void *xform_get_quat(XformQuat *obj);
void xform_angles_to_quat(XformQuat *obj, igVec4f *angles);
void func_001DBCE0(igVec4f *q, f32 x, f32 y, f32 z);
void func_001DC3C0(igVec4f *out, const igVec4f *a, const igVec4f *b);
igVec4f *func_002B12D0(igVec4f *v, f32 x, f32 y, f32 z, f32 w);
void anim_set_elapsed_at(u8 *value, s32 elapsed);
s32 xform_rot_is_animating(XformRotView *obj);
s32 file_entry_size(u16 table, u16 index);
s32 file_unpacked_size(u16 table, u16 index);
s32 func_002B1770(s32 slot);
u16 func_002B1790(s32 slot);
u16 func_002B17B0(s32 slot);
void *file_load_take(s32 slot);
s32 file_load_size(s32 slot);
void alchemy_set_ini_path(void);
void cam_move_target_vec4(CamNode *obj, igVec4f *target, s32 time, s32 mode);
f32 cam_set_distance(CamNode *obj, s32 time, s32 mode, f32 target);
f32 cam_add_distance(CamNode *obj, s32 time, s32 mode, f32 delta);
void camera_node_enable(CamNode *obj, s32 on);
u32 camera_node_set_flags(CamNode *obj, u32 bits, s32 mode);
CamNode *camera_node_delete(CamNode *strip, s32 flags);
/* Registers `callback(value, arg)` on the animation of the value at `value`. */
void anim_set_callback(void *value, void (*callback)(void *, XformFloats *), XformFloats *arg);
void anim_set_elapsed_in_range(u8 *start, u8 *end, s32 value);

}

/* Sets four colour bytes to `target` at once (time 0) or fades them there over `time` in
 * (flags & 0xFF) + 1 steps (move type 2), mode flags >> 8; stops the running fade first unless
 * the mode has 0x1028. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", color_fade_to);

/* Resets a transform: position D_004373E0, the identity quaternion, scale D_004373F0, flags 0. */
extern "C" void xform_reset(XformVecs *obj) {
    obj->a.x = D_004373E0[0];
    obj->a.y = D_004373E0[1];
    obj->a.z = D_004373E0[2];
    obj->a.w = D_004373E0[3];
    obj->b.x = 0.0f;
    obj->b.y = 0.0f;
    obj->b.z = 0.0f;
    obj->b.w = 1.0f;
    obj->c.x = D_004373F0[0];
    obj->c.y = D_004373F0[1];
    obj->c.z = D_004373F0[2];
    obj->c.w = D_004373F0[3];
    obj->flags = 0;
}

/* Builds the transform's matrix into `out`: the scale, times the rotation (func_001DBE00 of the
 * quaternion, made from the angles by math_angles_to_quat when flags bit 2 is set), then the
 * position as translation. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_build_matrix);

#ifdef NON_MATCHING
/* An object with a rotation at 0x10 (view of XformVecs; flags bit 2: math_angles_to_quat first). */
typedef struct UnkRotObj {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ igQuaternionf rot;
    /* 0x20 */ char pad20[0x10];
    /* 0x30 */ s32 flags;
} UnkRotObj;

extern "C" igQuaternionf math_angles_to_quat(const igQuaternionf *q);
extern "C" void func_001DBE00(const igQuaternionf *q, igMatrix44f *m);

/* The object's rotation as a matrix (hard-functions.md: the copy of the returned quaternion;
 * the two unused matrices are the game's, their constructors run). */
extern "C" void xform_get_rotation_matrix(UnkRotObj *obj, igMatrix44f *m) {
    igMatrix44f unused0;
    igMatrix44f unused1;
    if (obj->flags & 4) {
        igQuaternionf q = math_angles_to_quat(&obj->rot);
        func_001DBE00(&q, m);
    } else {
        func_001DBE00(&obj->rot, m);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_get_rotation_matrix);
#endif

/* Sets the scale to `target`'s sizes at once (time 0) or over `time`, each axis keeping its
 * current sign (a mirrored axis stays mirrored); stops the running scale first unless the
 * mode has 0x1028. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_scale_to);

/* Animation callback: marks the transform it was registered with dirty (flags bits 0 and 1). */
void xform_mark_dirty(void *value, XformFloats *obj) {
    obj->flags |= 3;
}

#ifdef NON_MATCHING
/* Animates scale x to the size of `x` with its current sign, over `time` (type 7). */
extern "C" void xform_scale_x_to(XformFloats *obj, s32 time, s32 mode, f32 x) {
    f32 target;
    f32 size;
    f32 sign;

    sign = obj->sx < 0.0f ? -1.0f : 1.0f;
    size = x < 0.0f ? -x : x;
    target = size * sign;
    anim_value_start(&obj->sx, &target, time, 7, mode);
    anim_set_callback(&obj->sx, xform_mark_dirty, obj);
    obj->flags |= 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_scale_x_to);
#endif

#ifdef NON_MATCHING
/* The same for scale y. */
extern "C" void xform_scale_y_to(XformFloats *obj, s32 time, s32 mode, f32 y) {
    f32 *value = &obj->sy;
    f32 sign = *value < 0.0f ? -1.0f : 1.0f;
    f32 size = y < 0.0f ? -y : y;
    f32 target = size * sign;

    anim_value_start(value, &target, time, 7, mode);
    anim_set_callback(value, xform_mark_dirty, obj);
    obj->flags |= 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_scale_y_to);
#endif

/* Mirrors the unit on x: the scale's x keeps its size and takes the sign of `flip`. */
extern "C" void xform_mirror_x(XformVecs *obj, s32 flip) {
    f32 x = obj->c.x;
    f64 sign;

    if (x < 0.0f) {
        x = -x;
    }
    sign = flip ? -1.0 : 1.0;
    obj->c.x = sign * x;
    obj->flags |= 3;
}

/* The same on y, through a pointer to the field. */
extern "C" void xform_mirror_y(XformVecs *obj, s32 flip) {
    f32 *y = &obj->c.y;
    f32 v = *y;
    f64 sign;

    if (v < 0.0f) {
        v = -v;
    }
    sign = flip ? -1.0 : 1.0;
    *y = sign * v;
    obj->flags |= 3;
}

extern "C" {
void anim_stop_in_range(void *value, void *anim);
void *anim_start(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, u32 mode, f32 time);
void anim_node_set_callback(void *anim, void (*callback)(void *, XformFloats *), void *arg);
}

/* Sets the position at once (time 0) or moves it to `target` over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8; stops the running move first unless the mode has 0x1028. Returns
 * the move (NULL when set at once). */
extern "C" void *xform_move_to(XformVecs *obj, igVec4f *target, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    s32 mode = (u16)(flags >> 8);
    void *anim;

    if (!(mode & 0x1028)) {
        anim_stop_in_range(obj, &obj->b);
    }
    if (time == 0) {
        anim = NULL;
        obj->a.x = target->x;
        obj->a.y = target->y;
        obj->a.z = target->z;
        obj->a.w = target->w;
    } else {
        anim = anim_start((u32)obj, 0, (u32)obj, (u32)target, 10, steps, mode | 0x8000, time);
        anim_node_set_callback(anim, xform_mark_dirty, obj);
    }
    obj->flags |= 3;
    return anim;
}

/* Moves position x to `target` over `time` (type 7) and marks the transform dirty. */
void xform_move_x_to(XformFloats *obj, s32 time, s32 mode, f32 target) {
    anim_value_start(&obj->x, &target, time, 7, mode);
    anim_set_callback(&obj->x, xform_mark_dirty, obj);
    obj->flags |= 3;
}

/* Moves position y to `target` over `time` (type 7) and marks the transform dirty. */
void xform_move_y_to(XformFloats *obj, s32 time, s32 mode, f32 target) {
    anim_value_start(&obj->y, &target, time, 7, mode);
    anim_set_callback(&obj->y, xform_mark_dirty, obj);
    obj->flags |= 3;
}

/* Moves position z to `target` over `time` (type 7) and marks the transform dirty. */
void xform_move_z_to(XformFloats *obj, s32 time, s32 mode, f32 target) {
    anim_value_start(&obj->z, &target, time, 7, mode);
    anim_set_callback(&obj->z, xform_mark_dirty, obj);
    obj->flags |= 3;
}

/* Moves the position by `by` at once (time 0) or over `time` in (flags & 0xFF) + 1 steps, mode
 * flags >> 8; stops the running move first unless the mode has 0x1028. */
extern "C" void xform_move_by(XformVecs *obj, igVec4f *by, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    s32 mode = (u16)(flags >> 8);

    if (!(mode & 0x1028)) {
        anim_stop_in_range(obj, &obj->b);
    }
    if (time == 0) {
        obj->a.x += by->x;
        obj->a.y += by->y;
        obj->a.z += by->z;
    } else {
        igVec4f target(obj->a.x + by->x, obj->a.y + by->y, obj->a.z + by->z, obj->a.w + by->w);
        anim_start((u32)obj, 0, (u32)obj, (u32)&target, 10, steps, mode | 0x8000, time);
        anim_set_callback(obj, xform_mark_dirty, (XformFloats *)obj);
    }
    obj->flags |= 3;
}

/* Returns the rotation as Euler angles (w 1), converting the quaternion (func_001DBF80) and
 * setting flags bit 2 when it is not already in that form. */
igVec4f *xform_get_angles(XformAngles *obj) {
    f32 x, y, z;

    if (obj->flags & 4) {
        return &obj->vec;
    }
    func_001DBF80(&obj->vec, &x, &y, &z);
    obj->vec.x = x;
    obj->vec.y = y;
    obj->vec.z = z;
    obj->vec.w = 1.0f;
    obj->flags |= 4;
    return &obj->vec;
}

/* Returns the quaternion of the Euler angles at `angles` by value: xform_angles_to_quat's product
 * without storing it. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", math_angles_to_quat);

/* Sets the rotation to the Euler angles `angles` at once (time 0) or turns it there over
 * `time` (move type 13), first putting the rotation in angle form; stops the running turn
 * first unless the mode has 0x1028. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_turn_to_angles);

/* Returns the rotation as a quaternion, rebuilding it from the angles when flags bit 2 is set. */
void *xform_get_quat(XformQuat *obj) {
    if (obj->flags & 4) {
        xform_angles_to_quat(obj, &obj->rot);
    }
    return &obj->rot;
}

#ifdef NON_MATCHING
/* Rebuilds obj->rot from the x, y, z angles: the z, x and y rotations multiplied in that order
 * (func_001DBCE0, func_001DC3C0), then clears flags bit 2. */
void xform_angles_to_quat(XformQuat *obj, igVec4f *angles) {
    igVec4f q;
    igVec4f qz;
    igVec4f qx;
    igVec4f qy;
    igVec4f *px;
    igVec4f *py;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    func_001DBCE0(&qz, 0.0f, 0.0f, angles->z);
    w = angles->x;
    px = &qx;
    func_001DBCE0(px, w, 0.0f, 0.0f);
    py = &qy;
    func_001DBCE0(py, 0.0f, angles->y, 0.0f);
    func_001DC3C0(&q, &qz, px);
    func_001DC3C0(&q, &q, py);
    x = q.x;
    y = q.y;
    z = q.z;
    w = q.w;
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
    obj->rot.w = w;
    obj->flags &= ~4;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_angles_to_quat);
#endif

/* Sets the rotation at once (time 0, angles to rebuild) or turns it to `target` over `time` in
 * (flags & 0xFF) + 1 steps, mode flags >> 8; stops the running turn first unless the mode has
 * 0x1028. As xform_move_to for obj->rot, with move type 12. */
extern "C" void xform_turn_to_quat(XformQuat *obj, igVec4f *target, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    s32 mode = (u16)(flags >> 8);

    if (!(mode & 0x1028)) {
        anim_stop_in_range(&obj->rot, obj->pad20);
    }
    if (time == 0) {
        obj->rot.x = target->x;
        obj->rot.y = target->y;
        obj->rot.z = target->z;
        obj->rot.w = target->w;
        obj->flags &= ~4;
    } else {
        if (obj->flags & 4) {
            xform_angles_to_quat(obj, &obj->rot);
        }
        anim_start((u32)&obj->rot, 0, (u32)&obj->rot, (u32)target, 12, steps, (u16)mode, time);
        anim_set_callback(&obj->rot, xform_mark_dirty, (XformFloats *)obj);
    }
    obj->flags |= 3;
}

extern "C" {
void math_direction_to_angles(igVec4f *out, const igVec4f *q);
void xform_turn_to_angles(XformAngles *obj, igVec4f *angles, s32 time, s32 mode);
}

/* xform_get_angles's body, inlined in xform_face_direction. */
static inline igVec4f *UnkObj2B0730_vec(XformAngles *obj) {
    f32 x, y, z;

    if (obj->flags & 4) {
        return &obj->vec;
    }
    func_001DBF80(&obj->vec, &x, &y, &z);
    obj->vec.x = x;
    obj->vec.y = y;
    obj->vec.z = z;
    obj->vec.w = 1.0f;
    obj->flags |= 4;
    return &obj->vec;
}

/* Turns the object to face the direction `q`: its look angles (math_direction_to_angles) are
 * set at once (time 0) or turned to over `time` in (flags & 0xFF) + 1 steps, mode flags >> 8
 * (move type 13); a zero vector does nothing. */
extern "C" void xform_face_direction(XformAngles *obj, igVec4f *q, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    u16 mode = flags >> 8;
    igVec4f n;

    if (sqrtf(q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w) > 0.0f) {
        math_direction_to_angles(&n, q);
        if (!(mode & 0x1028)) {
            anim_stop_in_range(&obj->vec, obj->pad20);
        }
        if (time == 0) {
            obj->vec.x = n.x;
            obj->vec.y = n.y;
            obj->vec.z = n.z;
            obj->flags |= 4;
        } else {
            if (!(obj->flags & 4)) {
                xform_turn_to_angles(obj, UnkObj2B0730_vec(obj), 0, 0);
            }
            anim_start((u32)&obj->vec, 0, (u32)&obj->vec, (u32)&n, 13, steps, mode, time);
            anim_set_callback(&obj->vec, xform_mark_dirty, (XformFloats *)obj);
        }
        obj->flags |= 3;
    }
}

/* As xform_turn_to_angles, but the turn is a plain vector move (type 10) whose steps wrap the
 * angles into -pi..pi (xform_wrap_angles_step), and the angles are wrapped once more at the end. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_turn_to_angles_wrapped);

/* xform_wrap_angles_step's views: an object whose 0x04 points to three Euler angles, and the object
 * whose flags at 0x30 it marks. */
typedef struct UnkAngles2B1 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} UnkAngles2B1;

typedef struct UnkAngleSrc2B1 {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ UnkAngles2B1 *angles;
} UnkAngleSrc2B1;

typedef struct XformFlagsView {
    /* 0x00 */ char pad00[0x30];
    /* 0x30 */ s32 flags;
} XformFlagsView;

#ifdef NON_MATCHING
/* xform_turn_to_angles_wrapped's animation callback: wraps the three angles into -pi..pi and marks the
 * object (flags bits 0 and 1). */
extern "C" void xform_wrap_angles_step(UnkAngleSrc2B1 *src, XformFlagsView *obj) {
    UnkAngles2B1 *angles = src->angles;

    while (angles->x < -3.141592f) {
        angles->x += 6.283184f;
    }
    while (angles->x > 3.141592f) {
        angles->x -= 6.283184f;
    }
    while (angles->y < -3.141592f) {
        angles->y += 6.283184f;
    }
    while (angles->y > 3.141592f) {
        angles->y -= 6.283184f;
    }
    while (angles->z < -3.141592f) {
        angles->z += 6.283184f;
    }
    while (angles->z > 3.141592f) {
        angles->z -= 6.283184f;
    }
    obj->flags |= 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_wrap_angles_step);
#endif

/* Puts obj at from at once, then moves it to to over time (xform_move_to, w = 1). */
extern "C" void xform_move_from_to(XformVecs *obj, igVec3f *from, igVec3f *to, s32 time, s32 mode) {
    igVec4f start;
    igVec4f end;

    xform_move_to(obj, func_002B12D0(&start, from->x, from->y, from->z, 1.0f), 0, 0);
    xform_move_to(obj, func_002B12D0(&end, to->x, to->y, to->z, 1.0f), time, mode);
}

/* Stores four floats and returns the vector (a twin of vec4_set). */
igVec4f *func_002B12D0(igVec4f *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
    return v;
}

#ifdef NON_MATCHING
extern "C" void xform_scale_to(void *obj, igVec4f *target, s32 time, s32 mode);

/* xform_move_from_to for xform_scale_to (the scale), the vectors filled in place. */
extern "C" void xform_scale_from_to(void *obj, igVec3f *from, igVec3f *to, s32 time, s32 mode) {
    igVec4f start;
    igVec4f end;

    start.x = from->x;
    start.y = from->y;
    start.z = from->z;
    start.w = 1.0f;
    xform_scale_to(obj, &start, 0, 0);
    end.x = to->x;
    end.y = to->y;
    end.z = to->z;
    end.w = 1.0f;
    xform_scale_to(obj, &end, time, mode);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", xform_scale_from_to);
#endif

/* Sets the elapsed time of the animations on the byte at `value` (anim_set_elapsed_in_range). */
void anim_set_elapsed_at(u8 *value, s32 elapsed) {
    anim_set_elapsed_in_range(value, value + 1, elapsed);
}

/* Whether an animation runs on any part of the 0x34-byte transform at `xform`. */
extern "C" s32 xform_is_animating(u8 *xform) {
    return anim_find_in_range((u32)xform, (u32)(xform + 0x34));
}

/* Whether an animation runs on the transform's rotation. */
s32 xform_rot_is_animating(XformRotView *obj) {
    return anim_find_in_range((u32)&obj->vec, (u32)(&obj->vec + 1));
}

/* The disc file system's start-up (main): resets the IOP with IOPRP271.IMG (retrying with
 * "iop reset error"), starts the CD, looks up each archive name of g_archive_names as \NAME;1 and
 * keeps its disc position, then clears the 64 load slots. */
#ifdef NON_MATCHING
typedef struct CdFile {
    /* 0x00 */ u32 lsn;
    /* 0x04 */ u32 size;
    /* 0x08 */ char name[16];
    /* 0x18 */ u8 date[8];
    /* 0x20 */ u32 flag;
} CdFile;

extern "C" {
extern u8 D_00486FD1;
extern u8 D_00486FD2;
extern s32 D_00486FD4;
extern u32 D_004877D8;
extern u32 D_004877DC;
extern char *g_archive_names[32];
s32 sceSifInitRpc(s32 mode);
s32 sceCdInit(s32 mode);
s32 SifIopReboot(const char *image);
s32 SifIopSync(void);
s32 sceCdMmode(s32 media);
void SifLoadFileExit(void);
s32 SifInitIopHeap(void);
void fioExit(void);
s32 sceCdDiskReady(s32 mode);
s32 sceCdSearchFile(CdFile *file, const char *name);
s32 printf(const char *format, ...);
unsigned int strlen(const char *s);
}
extern "C" s32 file_init(void) {
    CdFile file;
    char path[0x40];
    s32 i;
    s32 n;
    long j;
    char *p;
    char c;
    s32 found;

    g_file_loader.unk000 = 0;
    D_00486FD1 = 1;
    D_00486FD2 = 0;
    sceSifInitRpc(0);
    sceCdInit(0);
    while (!SifIopReboot("cdrom0:\\IRX\\IOPRP271.IMG")) {
        printf("iop reset error\n");
    }
    while (!SifIopSync()) {
    }
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(2);
    SifLoadFileExit();
    SifInitIopHeap();
    fioExit();
    sceCdDiskReady(0);
    for (i = 0; i < 32; i++) {
        if (strlen(g_archive_names[i]) != 0) {
            p = path;
            *p++ = '\\';
            for (j = 0;; j++) {
                c = g_archive_names[(u16)i][j];
                if (c == 0) {
                    break;
                }
                *p++ = c;
            }
            p[0] = ';';
            p[1] = '1';
            p[2] = 0;
            found = sceCdSearchFile(&file, path);
            if (found != 0 && found != -1) {
                g_file_loader.lsn[i] = file.lsn;
                g_file_loader.sizes[i] = file.size;
            } else {
                g_file_loader.lsn[i] = 0;
                g_file_loader.sizes[i] = 0;
            }
        } else {
            g_file_loader.lsn[i] = 0;
            g_file_loader.sizes[i] = 0;
        }
    }
    D_00486FD4 = 0;
    D_004877D8 = 0;
    D_004877DC = 0;
    for (n = 0; n < 64; n++) {
        g_file_loader.slots[n].state = 0;
        g_file_loader.slots[n].data = NULL;
        g_file_loader.slots[n].unk0C = 0;
        g_file_loader.slots[n].unk14 = 0;
        g_file_loader.slots[n].unk16 = 0;
        g_file_loader.slots[n].start = 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", file_init);
#endif

/* Size of file `index` of archive table `table` (the next offset minus its own), rounded up to
 * whole 2 KB sectors. */
s32 file_entry_size(u16 table, u16 index) {
    FileTableEntry *entry = g_archive_tables[table & 0x1F] + index;

    return (entry[1].offset - entry[0].offset + 0x7FF) & ~0x7FF;
}

/* The unpacked size of packed file `index` of archive `table` (g_archive_unpacked_sizes; file_load_start
 * allocates it plus 0x180 for a packed load), or 0 when the archive has no such table (-1). */
s32 file_unpacked_size(u16 table, u16 index) {
    s32 *entries = g_archive_unpacked_sizes[table];

    if (entries == (s32 *)-1) {
        return 0;
    }
    return entries[index];
}

/* A load slot's size, without file_load_size's handle check. */
s32 func_002B1770(s32 slot) {
    return g_file_loader.slots[slot].size;
}

/* The halfwords at 0x14 and 0x16 of a load slot (script_op_board_load reads them). */
u16 func_002B1790(s32 slot) {
    return g_file_loader.slots[slot].unk14;
}

u16 func_002B17B0(s32 slot) {
    return g_file_loader.slots[slot].unk16;
}

/* Starts loading file `index` of archive table `table` into `dest` (NULL: a new block): takes a
 * free load slot of the 64, searching from D_004877DC, and returns its handle, -1 when none is
 * free (handbook 13.1). */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", file_load_start);

/* Steps the current load slot (searchStart) once a frame (game_frame): state 1 issues its
 * sceCdRead once the drive is ready (after a failure it waits g_cd_read_retry_delay = 60 frames), 2 polls
 * sceCdSync and unpacks a packed file with file_decompress (then frees the packed copy), 5 and
 * finished reads become 6, and 6 ends as 7 (kept) or 0 (unk0C clear) and moves on; then it moves
 * searchStart to the next busy slot. Returns 1 when the slot was done or idle (6, 7, 0), else 0. */
#ifdef NON_MATCHING
extern "C" {
extern u8 D_00486FD1;
extern u8 D_00486FD2;
extern u32 D_004877DC;
extern s32 g_cd_read_retry_delay;
extern s32 g_cd_read_result;
s32 sceCdDiskReady(s32 mode);
s32 printf(const char *format, ...);
extern char D_00440C80[]; /* "error sceCdRead:%d\n" */
s32 sceCdRead(u32 lsn, u32 sectors, void *buf, void *mode);
s32 sceCdSync(s32 mode);
s32 sceCdGetError(void);
void func_0014F610(void *block);
u8 *file_decompress(u8 *dest, u8 *src);
}
extern "C" s32 file_loads_update(void) {
    u32 cur = D_004877DC;
    FileLoad *slot = &g_file_loader.slots[cur];

    switch (slot->state) {
    case 1:
        if (sceCdDiskReady(1) != 2) {
            return 0;
        }
        if (g_cd_read_retry_delay != 0) {
            g_cd_read_retry_delay--;
        } else {
            s32 result;

            if (sceCdRead(g_file_loader.lsn[slot->unk14] + (slot->start >> 11),
                          (u32)(slot->size + 0x7FF) >> 11,
                          slot->unk08 != 0 ? (void *)slot->unk08 : slot->data, &g_file_loader) != 0) {
                slot->state++;
                result = 0;
            } else {
                printf(D_00440C80, sceCdGetError());
                g_cd_read_retry_delay = 60;
                g_file_loader.unk000 = 0;
                D_00486FD1 = 1;
                D_00486FD2 = 0;
                result = -1;
            }
            g_cd_read_result = result;
        }
        break;
    case 2: {
        s32 done = 1;

        if (g_cd_read_result >= 0) {
            if (sceCdSync(1) != 0) {
                done = 0;
            } else if (sceCdGetError() != 0) {
                slot->state = 1;
                g_cd_read_retry_delay = 60;
                g_file_loader.unk000 = 0;
                D_00486FD1 = 1;
                D_00486FD2 = 0;
                done = 0;
            } else {
                done = 1;
            }
        }
        if (done) {
            if (slot->unk08 != 0) {
                u8 *end = file_decompress((u8 *)slot->data, (u8 *)slot->unk08);

                if (slot->unk08 != 0) {
                    func_0014F610((void *)slot->unk08);
                }
                slot->size = end - (u8 *)slot->data;
            }
            g_file_loader.slots[cur].state = 6;
        }
        break;
    }
    case 3:
    case 4:
        break;
    case 5:
        g_file_loader.slots[cur].state = 6;
        break;
    }
    switch (slot->state) {
    case 6:
        if (g_file_loader.slots[cur].unk0C != 0) {
            g_file_loader.slots[cur].state = 7;
        } else {
            g_file_loader.slots[cur].state = 0;
        }
        if (cur + 1 >= 64) {
            D_004877DC = 0;
        } else {
            D_004877DC = cur + 1;
        }
    case 7:
    case 0: {
        u32 n = D_004877DC;
        s32 k;

        for (k = 0; k < 64; k++) {
            s32 state = g_file_loader.slots[n].state;

            if (state != 7 && state != 0) {
                D_004877DC = n;
                return 1;
            }
            n++;
            if (n >= 64) {
                n = 0;
            }
        }
        D_004877DC = n;
        return 1;
    }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", file_loads_update);
#endif

/* Returns a load's data; a loaded slot (state 7) is freed. 0 for a negative handle. */
void *file_load_take(s32 slot) {
    FileLoad *s;

    if (slot < 0) {
        return NULL;
    }
    s = &g_file_loader.slots[slot];
    if (s->state == 7) {
        s->state = 0;
    }
    return s->data;
}

/* Returns a load's size, 0 for a negative handle. */
s32 file_load_size(s32 slot) {
    FileLoad *s;

    if (slot < 0) {
        return 0;
    }
    s = &g_file_loader.slots[slot];
    return s->size;
}

/* Whether a load is over: its slot's state is 7 (loaded) or 0 (free). */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", file_load_done);

extern "C" int SifLoadModule(const char *path, int arglen, const char *args);
extern "C" unsigned int strlen(const char *s);

/* Loads the IOP module path with args (none: D_00440C98), retrying until SifLoadModule
 * succeeds. */
extern "C" void iop_load_module(const char *path, const char *args) {
    extern char D_00440C98[];
    s32 len = 0;
    s32 result;

    if (args != NULL) {
        len = strlen(args);
    } else {
        args = D_00440C98;
    }
    do {
        result = SifLoadModule(path, len, args);
    } while (result < 0);
}

/* Whether id names a record: its high byte below the table's count (a little-endian u16 at
 * 0x40C810), its low byte below that entry's record count (the next start minus its own). */
extern "C" bool file_record_exists(u16 id) {
    u16 hi = id >> 8;
    u16 lo = id & 0xFF;

    if (id == 0xFFFF || hi >= (D_0040C811 << 8 | D_0040C810)) {
        return 0;
    }
    return !(lo >= (u16)((D_0040C815[hi * 2] << 8 | D_0040C814[hi * 2]) -
                      (D_0040C813[hi * 2] << 8 | D_0040C812[hi * 2])));
}

/* The 24-bit value of record `id` (bytes 1-3 of its 8-byte entry at 0x40C850). */
u32 func_002B20A0(s32 id) {
    s32 hi = (u16)id >> 8;
    s32 lo = (id & 0xFF) * 8;
    s32 start = (D_0040C813[hi * 2] << 8 | D_0040C812[hi * 2]) * 8;
    s32 index = start + lo;

    return D_0040C851[index] | (D_0040C853[index] << 16 | D_0040C852[index] << 8);
}

/* file_load_start for a record id of the tables at 0x40C810 and 0x40C850 (file_record_exists checks
 * the id); returns the load handle or -1. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", file_record_load);

#ifdef NON_MATCHING
/* NonMatching: a branch-slot nop (compiler 33b) and the start offset's mask; see docs/hard-functions.md */
/* Another form of file_load_start, used by the sound code (game_2FC0B0): takes a free load slot of
 * the 64 (searching from searchStart) for file `index` of archive `table`, from `offset` bytes into
 * the file and at most `maxSize` bytes of its whole sectors. Returns the slot, -1 when none is free
 * or func_0014F460 fails for a NULL `dest` (its block is not kept), -2 when nothing is left to read. */
extern "C" s32 file_load_start_at(void *dest, s32 table, u16 index, s32 offset, u32 maxSize) {
    u32 slot = g_file_loader.searchStart;
    u32 i;
    FileTableEntry *entry;
    u32 size;

    for (i = 0; i < 64; i++) {
        if (g_file_loader.slots[slot].state == 0) {
            break;
        }
        slot++;
        if (slot >= 64) {
            slot = 0;
        }
    }
    if (i == 64) {
        slot = -1;
    }
    if (slot != -1) {
        g_file_loader.slots[slot].unk14 = table & 0x1F;
        g_file_loader.slots[slot].unk16 = index;
        entry = g_archive_tables[table] + index;
        g_file_loader.slots[slot].start = entry->offset + offset;
        size = ((entry[1].offset - entry[0].offset + 0x7FF) & ~0x7FF) - offset;
        size = (maxSize < size) ? maxSize : size;
        g_file_loader.slots[slot].data = dest;
        g_file_loader.slots[slot].unk08 = 0;
        g_file_loader.slots[slot].size = size;
        if (size != 0) {
            if (dest == NULL && func_0014F460(size, 0x40) == NULL) {
                return -1;
            }
            g_file_loader.slots[slot].unk0C = 0;
            g_file_loader.slots[slot].state = 1;
            g_file_loader.unk808++;
            if (g_file_loader.unk808 >= 64) {
                g_file_loader.unk808 = 0;
            }
            return slot;
        }
        return -2;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", file_load_start_at);
#endif

/* Unpacks `src` into `dest` (an LZ77 bit stream, docs/game-engine.md section 13): flag bytes read
 * MSB first, 1 a literal byte, 01 a 2-byte match (13-bit back offset, length 3-9, or a length byte,
 * 0 ending the data), 00 two more bits and a 1-byte back offset (length 2-5); a 0xFF flag byte read
 * for literals is followed by eight literals at once. Returns the end of the output. */
#ifdef NON_MATCHING
extern "C" u8 *file_decompress(u8 *dest, u8 *src) {
    u16 flags = 0;
    u16 bits = 0x80;
    long len;
    u8 *from;

    for (;;) {
        bits <<= 1;
        if (bits & 0x100) {
            bits = 1;
            while ((flags = *src++) == 0xFF) {
                dest[0] = src[0];
                dest[1] = src[1];
                dest[2] = src[2];
                dest[3] = src[3];
                dest[4] = src[4];
                dest[5] = src[5];
                dest[6] = src[6];
                dest[7] = src[7];
                dest += 8;
                src += 8;
            }
        }
        while ((flags <<= 1) & 0x100) {
            *dest++ = *src++;
            bits <<= 1;
            if (bits & 0x100) {
                bits = 1;
                while ((flags = *src++) == 0xFF) {
                    dest[0] = src[0];
                    dest[1] = src[1];
                    dest[2] = src[2];
                    dest[3] = src[3];
                    dest[4] = src[4];
                    dest[5] = src[5];
                    dest[6] = src[6];
                    dest[7] = src[7];
                    dest += 8;
                    src += 8;
                }
            }
        }
        bits <<= 1;
        if (bits & 0x100) {
            flags = *src++;
            bits = 1;
        }
        flags <<= 1;
        if (!(flags & 0x100)) {
            bits <<= 1;
            if (bits & 0x100) {
                flags = *src++;
                bits = 1;
            }
            flags <<= 1;
            len = (flags & 0x100) >> 7;
            bits <<= 1;
            if (bits & 0x100) {
                flags = *src++;
                bits = 1;
            }
            flags <<= 1;
            len = (len | ((flags & 0x100) >> 8)) + 2;
            from = dest + (s32)(*src++ | 0xFFFFFF00L);
            while (len != 0) {
                len--;
                *dest++ = *from++;
            }
        } else {
            u32 word = (src[0] << 8) | src[1];

            src += 2;
            from = dest + (s32)((word >> 3) | 0xFFFFE000L);
            len = word & 7;
            if (len != 0) {
                len += 2;
                while (len != 0) {
                    len--;
                    *dest++ = *from++;
                }
            } else {
                len = *src++;
                if (len == 0) {
                    return dest;
                }
                len += 1;
                while (len != 0) {
                    len--;
                    *dest++ = *from++;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", file_decompress);
#endif

/* Matches, but its string is in the data the image keeps as assembly (D_00440CA0); it links
 * from C once this unit's data is split. */
/* Sets the Alchemy configuration file's path. */
void alchemy_set_ini_path(void) {
    D_00470C98 = "cdrom0:\\ALCHEMY.INI;1";
    D_00470C80 = 2;
}

/* Moves the camera's look-at point to the point `v` (w 1) over `time` (cam_move_target_vec4). */
extern "C" void cam_move_target(CamNode *obj, igVec3f *v, s32 time, s32 mode) {
    igVec4f target;
    f32 x;
    f32 y;
    f32 z;

    z = v->z;
    y = v->y;
    x = v->x;
    target.x = x;
    target.y = y;
    target.z = z;
    target.w = 1.0f;
    cam_move_target_vec4(obj, &target, time, mode);
}

/* Moves the camera's look-at point to `target` over `time` (anim_value_start, type 10). */
void cam_move_target_vec4(CamNode *obj, igVec4f *target, s32 time, s32 mode) {
    anim_value_start(&obj->cur.target, target, time, 10, mode);
}

/* Moves the camera's distance from its target to `target` over `time`; returns the old
 * distance. */
f32 cam_set_distance(CamNode *obj, s32 time, s32 mode, f32 target) {
    f32 old = obj->cur.distance;

    anim_value_start(&obj->cur.distance, &target, time, 7, mode);
    return old;
}

/* Moves the camera's distance by `delta` over `time`; returns the old distance. */
f32 cam_add_distance(CamNode *obj, s32 time, s32 mode, f32 delta) {
    f32 old = obj->cur.distance;
    f32 target = old + delta;

    anim_value_start(&obj->cur.distance, &target, time, 7, mode);
    return old;
}

/* Sets up a new camera node (camera_nodes_create): its matrices to identity, the transform
 * reset (xform_reset), its animated values started and cam_anims_reset. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", camera_node_init);

/* A camera node's deleting destructor: frees the strip, then the two references' inline
 * destructors in reverse order. */
CamNode *camera_node_delete(CamNode *strip, s32 flags) {
    if (strip != NULL) {
        camera_node_free_points(strip);
        strip->unk178.~igRef();
        strip->vertices.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(strip);
        }
    }
    return strip;
}

extern "C" {
void camera_node_write_points(CamNode *obj);
}

/* Switches a camera node on or off (flags bit 0). */
void camera_node_enable(CamNode *obj, s32 on) {
    if (on) {
        obj->flags |= 1;
    } else {
        obj->flags &= ~1;
    }
}

/* Sets the high half of the flags: replaced (mode < 0), or `bits` added (mode > 0) or taken
 * off (mode 0); returns the old flags. */
u32 camera_node_set_flags(CamNode *obj, u32 bits, s32 mode) {
    u32 old = obj->flags;

    if (mode < 0) {
        obj->flags = (old & 0xFFFF) | (bits & 0xFFFF0000);
    } else if (mode != 0) {
        obj->flags = old | (bits & 0xFFFF0000);
    } else {
        obj->flags = old & (~bits | 0xFFFF);
    }
    if (obj->count != 0 && (bits & 0xC0000)) {
        camera_node_write_points(obj);
    }
    return old;
}
