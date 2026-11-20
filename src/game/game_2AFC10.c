/* The transform every stage entry, camera node, 2D unit and actor starts with (UnkTransform:
 * position 0x00, rotation 0x10, scale 0x20, flags 0x30) and its animated setters: set at once
 * (time 0) or moved over a time through anim_start/anim_value_start, with func_002B0150
 * marking the transform dirty (flags bits 0 and 1) on each step. The rotation is kept either
 * as a quaternion or, with flags bit 2, as Euler angles (func_002B0730, func_002B09D0). Then
 * the camera's look-at target and distance, the disc file loader (IOP reset and archive lookup
 * in func_002B13D0, 64 load slots in D_00486FD0 started by func_002B17D0 and stepped each
 * frame by func_002B1B10, the unpacker func_002B2500), IOP module loading, the Alchemy
 * configuration path and the camera node's set-up, destructor and flags. */
#include "common.h"
#include "game/anim.h"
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

/* An object with three floats animated by anim_value_start; func_002B0150 sets its flags when an
 * animation step runs. */
typedef struct UnkAnimObj {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char pad0C[0x14];
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ f32 sz;
    /* 0x2C */ char pad2C[4];
    /* 0x30 */ s32 flags;
} UnkAnimObj;

typedef struct UnkVec4 {
    f32 x, y, z, w;
} UnkVec4;

typedef struct UnkObj2B09D0 {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkVec4 rot; /* angles in, rebuilt as a quaternion by func_002B0A10 */
    /* 0x20 */ char pad20[0x10];
    /* 0x30 */ s32 flags; /* bit 2: rot needs rebuilding */
} UnkObj2B09D0;

/* Initialised by func_002AFD20: a vector from D_004373E0, (0, 0, 0, 1), a vector from
 * D_004373F0 and clear flags. */
typedef struct UnkObj2AFD20 {
    /* 0x00 */ UnkVec4 a;
    /* 0x10 */ UnkVec4 b;
    /* 0x20 */ UnkVec4 c;
    /* 0x30 */ s32 flags;
} UnkObj2AFD20;

/* Caches a vector at 0x10 (computed by func_001DBF80 from the data there); flags bit 2 marks
 * it valid. */
typedef struct UnkObj2B0730 {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkVec4 vec;
    /* 0x20 */ char pad20[0x10];
    /* 0x30 */ u32 flags;
} UnkObj2B0730;

/* A camera pose's look-at point and its distance from it (game_2BFB00's CamPose). */
typedef struct UnkObj2B2860 {
    /* 0x00 */ char pad00[0x74];
    /* 0x74 */ UnkVec4 target;
    /* 0x84 */ f32 distance;
} UnkObj2B2860;

typedef struct UnkObj2B2B40 {
    /* 0x000 */ char pad000[0x14C];
    /* 0x14C */ u32 flags;
    /* 0x150 */ char pad150[0x30];
    /* 0x180 */ s32 points; /* func_002B2B70 calls camera_node_write_points when set */
} UnkObj2B2B40;

typedef struct UnkObj2B13C0 {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkVec4 vec;
} UnkObj2B13C0;

/* An offset table entry: a 31-bit offset and a flag in the top bit. */
typedef struct UnkOffsetEntry {
    u32 offset : 31;
    u32 flag : 1;
} UnkOffsetEntry;

/* One of the 64 load slots (0x1C bytes) of D_00486FD0, from 0x108. */
typedef struct UnkSlot {
    /* 0x00 */ s32 state; /* 0 free, 7 loaded */
    /* 0x04 */ s32 data;
    /* 0x08 */ char pad08[8];
    /* 0x10 */ s32 size;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ char pad18[4];
} UnkSlot;

/* D_00486FD0: the 32 archives' disc positions (func_002B13D0), then the load slots. */
typedef struct UnkSlotSys {
    /* 0x000 */ char pad000[0x108];
    /* 0x108 */ UnkSlot slots[1];
} UnkSlotSys;

typedef struct UnkVec3f {
    f32 x, y, z;
} UnkVec3f;

/* A camera node's line strip references (game_2B2C00's UnkStrip2B3 view of UnkCamNode). */
typedef struct UnkCamStrip {
    /* 0x000 */ char pad000[0x174];
    /* 0x174 */ igRef<igObject> device;
    /* 0x178 */ igRef<igObject> ref178;
} UnkCamStrip;

extern "C" {

void camera_node_free_points(UnkCamStrip *strip);
void func_0014F780(void *block);

extern const char *D_00470C98;
extern const float D_004373E0[4];
extern const float D_004373F0[4];
extern UnkOffsetEntry *D_00415030[32];
extern s32 *D_004150B0[];
extern UnkSlotSys D_00486FD0;

void func_001DBF80(UnkVec4 *v, f32 *x, f32 *y, f32 *z);
UnkVec4 *func_002B0730(UnkObj2B0730 *obj);
void func_002B0150(void *value, UnkAnimObj *obj);
void func_002B04E0(UnkAnimObj *obj, s32 time, s32 mode, f32 target);
void func_002B0540(UnkAnimObj *obj, s32 time, s32 mode, f32 target);
void func_002B05A0(UnkAnimObj *obj, s32 time, s32 mode, f32 target);
void *func_002B09D0(UnkObj2B09D0 *obj);
void func_002B0A10(UnkObj2B09D0 *obj, UnkVec4 *angles);
void func_001DBCE0(UnkVec4 *q, f32 x, f32 y, f32 z);
void func_001DC3C0(UnkVec4 *out, const UnkVec4 *a, const UnkVec4 *b);
UnkVec4 *func_002B12D0(UnkVec4 *v, f32 x, f32 y, f32 z, f32 w);
void func_002B13A0(u8 *value, s32 elapsed);
s32 func_002B13C0(UnkObj2B13C0 *obj);
s32 func_002B16C0(u16 table, u16 index);
s32 func_002B1720(u16 table, u16 index);
s32 func_002B1770(s32 slot);
u16 func_002B1790(s32 slot);
u16 func_002B17B0(s32 slot);
s32 func_002B1EA0(s32 slot);
s32 func_002B1EF0(s32 slot);
void func_002B27F0(void);
void func_002B2850(UnkObj2B2860 *obj, UnkVec4 *target, s32 time, s32 mode);
f32 cam_set_distance(UnkObj2B2860 *obj, s32 time, s32 mode, f32 target);
f32 cam_add_distance(UnkObj2B2860 *obj, s32 time, s32 mode, f32 delta);
void func_002B2B40(UnkObj2B2B40 *obj, s32 on);
u32 func_002B2B70(UnkObj2B2B40 *obj, u32 bits, s32 mode);
UnkCamStrip *func_002B2A60(UnkCamStrip *strip, s32 flags);
/* Registers `callback(value, arg)` on the animation of the value at `value`. */
void anim_set_callback(void *value, void (*callback)(void *, UnkAnimObj *), UnkAnimObj *arg);
void anim_set_elapsed_in_range(u8 *arg0, u8 *arg1, s32 arg2);

}

/* Sets four colour bytes to `target` at once (time 0) or fades them there over `time` in
 * (flags & 0xFF) + 1 steps (move type 2), mode flags >> 8; stops the running fade first unless
 * the mode has 0x1028. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002AFC10);

/* Resets a transform: position D_004373E0, the identity quaternion, scale D_004373F0, flags 0. */
extern "C" void func_002AFD20(UnkObj2AFD20 *obj) {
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
 * quaternion, made from the angles by func_002B07B0 when flags bit 2 is set), then the
 * position as translation. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002AFDA0);

#ifdef NON_MATCHING
/* An object with a rotation at 0x10 (view of UnkObj2AFD20; flags bit 2: func_002B07B0 first). */
typedef struct UnkRotObj {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ igQuaternionf rot;
    /* 0x20 */ char pad20[0x10];
    /* 0x30 */ s32 flags;
} UnkRotObj;

extern "C" igQuaternionf func_002B07B0(const igQuaternionf *q);
extern "C" void func_001DBE00(const igQuaternionf *q, igMatrix44f *m);

/* The object's rotation as a matrix (hard-functions.md: the copy of the returned quaternion;
 * the two unused matrices are the game's, their constructors run). */
extern "C" void func_002AFEB0(UnkRotObj *obj, igMatrix44f *m) {
    igMatrix44f unused0;
    igMatrix44f unused1;
    if (obj->flags & 4) {
        igQuaternionf q = func_002B07B0(&obj->rot);
        func_001DBE00(&q, m);
    } else {
        func_001DBE00(&obj->rot, m);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002AFEB0);
#endif

/* Sets the scale to `target`'s sizes at once (time 0) or over `time`, each axis keeping its
 * current sign (a mirrored axis stays mirrored); stops the running scale first unless the
 * mode has 0x1028. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002AFF50);

/* Animation callback: marks the transform it was registered with dirty (flags bits 0 and 1). */
void func_002B0150(void *value, UnkAnimObj *obj) {
    obj->flags |= 3;
}

#ifdef NON_MATCHING
/* Animates scale x to the size of `x` with its current sign, over `time` (type 7). */
extern "C" void func_002B0160(UnkAnimObj *obj, s32 time, s32 mode, f32 x) {
    f32 target;
    f32 size;
    f32 sign;

    sign = obj->sx < 0.0f ? -1.0f : 1.0f;
    size = x < 0.0f ? -x : x;
    target = size * sign;
    anim_value_start(&obj->sx, &target, time, 7, mode);
    anim_set_callback(&obj->sx, func_002B0150, obj);
    obj->flags |= 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B0160);
#endif

#ifdef NON_MATCHING
/* The same for scale y. */
extern "C" void func_002B0210(UnkAnimObj *obj, s32 time, s32 mode, f32 y) {
    f32 *value = &obj->sy;
    f32 sign = *value < 0.0f ? -1.0f : 1.0f;
    f32 size = y < 0.0f ? -y : y;
    f32 target = size * sign;

    anim_value_start(value, &target, time, 7, mode);
    anim_set_callback(value, func_002B0150, obj);
    obj->flags |= 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B0210);
#endif

/* Mirrors the unit on x: the scale's x keeps its size and takes the sign of `flip`. */
extern "C" void func_002B02D0(UnkObj2AFD20 *obj, s32 flip) {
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
extern "C" void func_002B0360(UnkObj2AFD20 *obj, s32 flip) {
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
void anim_node_set_callback(void *anim, void (*callback)(void *, UnkAnimObj *), void *arg);
}

/* Sets the position at once (time 0) or moves it to `target` over `time` in (flags & 0xFF) + 1
 * steps, mode flags >> 8; stops the running move first unless the mode has 0x1028. Returns
 * the move (NULL when set at once). */
extern "C" void *func_002B03F0(UnkObj2AFD20 *obj, UnkVec4 *target, s32 time, s32 flags) {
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
        anim_node_set_callback(anim, func_002B0150, obj);
    }
    obj->flags |= 3;
    return anim;
}

/* Moves position x to `target` over `time` (type 7) and marks the transform dirty. */
void func_002B04E0(UnkAnimObj *obj, s32 time, s32 mode, f32 target) {
    anim_value_start(&obj->x, &target, time, 7, mode);
    anim_set_callback(&obj->x, func_002B0150, obj);
    obj->flags |= 3;
}

/* Moves position y to `target` over `time` (type 7) and marks the transform dirty. */
void func_002B0540(UnkAnimObj *obj, s32 time, s32 mode, f32 target) {
    anim_value_start(&obj->y, &target, time, 7, mode);
    anim_set_callback(&obj->y, func_002B0150, obj);
    obj->flags |= 3;
}

/* Moves position z to `target` over `time` (type 7) and marks the transform dirty. */
void func_002B05A0(UnkAnimObj *obj, s32 time, s32 mode, f32 target) {
    anim_value_start(&obj->z, &target, time, 7, mode);
    anim_set_callback(&obj->z, func_002B0150, obj);
    obj->flags |= 3;
}

/* Moves the position by `by` at once (time 0) or over `time` in (flags & 0xFF) + 1 steps, mode
 * flags >> 8; stops the running move first unless the mode has 0x1028. */
extern "C" void func_002B0600(UnkObj2AFD20 *obj, UnkVec4 *by, s32 time, s32 flags) {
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
        anim_set_callback(obj, func_002B0150, (UnkAnimObj *)obj);
    }
    obj->flags |= 3;
}

/* Returns the rotation as Euler angles (w 1), converting the quaternion (func_001DBF80) and
 * setting flags bit 2 when it is not already in that form. */
UnkVec4 *func_002B0730(UnkObj2B0730 *obj) {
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

/* Returns the quaternion of the Euler angles at `angles` by value: func_002B0A10's product
 * without storing it. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B07B0);

/* Sets the rotation to the Euler angles `angles` at once (time 0) or turns it there over
 * `time` (move type 13), first putting the rotation in angle form; stops the running turn
 * first unless the mode has 0x1028. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B0870);

/* Returns the rotation as a quaternion, rebuilding it from the angles when flags bit 2 is set. */
void *func_002B09D0(UnkObj2B09D0 *obj) {
    if (obj->flags & 4) {
        func_002B0A10(obj, &obj->rot);
    }
    return &obj->rot;
}

#ifdef NON_MATCHING
/* Rebuilds obj->rot from the x, y, z angles: the z, x and y rotations multiplied in that order
 * (func_001DBCE0, func_001DC3C0), then clears flags bit 2. */
void func_002B0A10(UnkObj2B09D0 *obj, UnkVec4 *angles) {
    UnkVec4 q;
    UnkVec4 qz;
    UnkVec4 qx;
    UnkVec4 qy;
    UnkVec4 *px;
    UnkVec4 *py;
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
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B0A10);
#endif

/* Sets the rotation at once (time 0, angles to rebuild) or turns it to `target` over `time` in
 * (flags & 0xFF) + 1 steps, mode flags >> 8; stops the running turn first unless the mode has
 * 0x1028. As func_002B03F0 for obj->rot, with move type 12. */
extern "C" void func_002B0AE0(UnkObj2B09D0 *obj, UnkVec4 *target, s32 time, s32 flags) {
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
            func_002B0A10(obj, &obj->rot);
        }
        anim_start((u32)&obj->rot, 0, (u32)&obj->rot, (u32)target, 12, steps, (u16)mode, time);
        anim_set_callback(&obj->rot, func_002B0150, (UnkAnimObj *)obj);
    }
    obj->flags |= 3;
}

extern "C" {
void math_direction_to_angles(UnkVec4 *out, const UnkVec4 *q);
void func_002B0870(UnkObj2B0730 *obj, UnkVec4 *angles, s32 time, s32 mode);
}

/* func_002B0730's body, inlined in func_002B0BF0. */
static inline UnkVec4 *UnkObj2B0730_vec(UnkObj2B0730 *obj) {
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
extern "C" void func_002B0BF0(UnkObj2B0730 *obj, UnkVec4 *q, s32 time, s32 flags) {
    s32 steps = (u16)((u8)flags + 1);
    u16 mode = flags >> 8;
    UnkVec4 n;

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
                func_002B0870(obj, UnkObj2B0730_vec(obj), 0, 0);
            }
            anim_start((u32)&obj->vec, 0, (u32)&obj->vec, (u32)&n, 13, steps, mode, time);
            anim_set_callback(&obj->vec, func_002B0150, (UnkAnimObj *)obj);
        }
        obj->flags |= 3;
    }
}

/* As func_002B0870, but the turn is a plain vector move (type 10) whose steps wrap the
 * angles into -pi..pi (func_002B1080), and the angles are wrapped once more at the end. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B0DA0);

/* func_002B1080's views: an object whose 0x04 points to three Euler angles, and the object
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

typedef struct UnkFlagObj2B1 {
    /* 0x00 */ char pad00[0x30];
    /* 0x30 */ s32 flags;
} UnkFlagObj2B1;

#ifdef NON_MATCHING
/* func_002B0DA0's animation callback: wraps the three angles into -pi..pi and marks the
 * object (flags bits 0 and 1). */
extern "C" void func_002B1080(UnkAngleSrc2B1 *src, UnkFlagObj2B1 *obj) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B1080);
#endif

/* Puts obj at from at once, then moves it to to over time (func_002B03F0, w = 1). */
extern "C" void func_002B1220(UnkObj2AFD20 *obj, UnkVec3f *from, UnkVec3f *to, s32 time, s32 mode) {
    UnkVec4 start;
    UnkVec4 end;

    func_002B03F0(obj, func_002B12D0(&start, from->x, from->y, from->z, 1.0f), 0, 0);
    func_002B03F0(obj, func_002B12D0(&end, to->x, to->y, to->z, 1.0f), time, mode);
}

/* Stores four floats and returns the vector (a twin of vec4_set). */
UnkVec4 *func_002B12D0(UnkVec4 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
    return v;
}

#ifdef NON_MATCHING
extern "C" void func_002AFF50(void *obj, UnkVec4 *target, s32 time, s32 mode);

/* func_002B1220 for func_002AFF50 (the scale), the vectors filled in place. */
extern "C" void func_002B12F0(void *obj, UnkVec3f *from, UnkVec3f *to, s32 time, s32 mode) {
    UnkVec4 start;
    UnkVec4 end;

    start.x = from->x;
    start.y = from->y;
    start.z = from->z;
    start.w = 1.0f;
    func_002AFF50(obj, &start, 0, 0);
    end.x = to->x;
    end.y = to->y;
    end.z = to->z;
    end.w = 1.0f;
    func_002AFF50(obj, &end, time, mode);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B12F0);
#endif

/* Sets the elapsed time of the animations on the byte at `value` (anim_set_elapsed_in_range). */
void func_002B13A0(u8 *value, s32 elapsed) {
    anim_set_elapsed_in_range(value, value + 1, elapsed);
}

/* Whether an animation runs on any part of the 0x34-byte transform at `xform`. */
extern "C" s32 func_002B13B0(u8 *xform) {
    return anim_find_in_range((u32)xform, (u32)(xform + 0x34));
}

/* Whether an animation runs on the transform's rotation. */
s32 func_002B13C0(UnkObj2B13C0 *obj) {
    return anim_find_in_range((u32)&obj->vec, (u32)(&obj->vec + 1));
}

/* The disc file system's start-up (main): resets the IOP with IOPRP271.IMG (retrying with
 * "iop reset error"), starts the CD, looks up each archive name of D_00414FB0 as \NAME;1 and
 * keeps its disc position, then clears the 64 load slots. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B13D0);

/* Size of file `index` of archive table `table` (the next offset minus its own), rounded up to
 * whole 2 KB sectors. */
s32 func_002B16C0(u16 table, u16 index) {
    UnkOffsetEntry *entry = D_00415030[table & 0x1F] + index;

    return (entry[1].offset - entry[0].offset + 0x7FF) & ~0x7FF;
}

/* The unpacked size of packed file `index` of archive `table` (D_004150B0; func_002B17D0
 * allocates it plus 0x180 for a packed load), or 0 when the archive has no such table (-1). */
s32 func_002B1720(u16 table, u16 index) {
    s32 *entries = D_004150B0[table];

    if (entries == (s32 *)-1) {
        return 0;
    }
    return entries[index];
}

/* A load slot's size, without func_002B1EF0's handle check. */
s32 func_002B1770(s32 slot) {
    return D_00486FD0.slots[slot].size;
}

/* The halfwords at 0x14 and 0x16 of a load slot (script_op_board_load reads them). */
u16 func_002B1790(s32 slot) {
    return D_00486FD0.slots[slot].unk14;
}

u16 func_002B17B0(s32 slot) {
    return D_00486FD0.slots[slot].unk16;
}

/* Starts loading file `index` of archive table `table` into `dest` (NULL: a new block): takes a
 * free load slot of the 64, searching from D_004877DC, and returns its handle, -1 when none is
 * free (handbook 13.1). */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B17D0);

/* Steps the load slots once a frame (game_frame): issues and polls the CD reads (sceCdRead,
 * "error sceCdRead:%d") and unpacks packed files with func_002B2500. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B1B10);

/* Returns a load's data; a loaded slot (state 7) is freed. 0 for a negative handle. */
s32 func_002B1EA0(s32 slot) {
    UnkSlot *s;

    if (slot < 0) {
        return 0;
    }
    s = &D_00486FD0.slots[slot];
    if (s->state == 7) {
        s->state = 0;
    }
    return s->data;
}

/* Returns a load's size, 0 for a negative handle. */
s32 func_002B1EF0(s32 slot) {
    UnkSlot *s;

    if (slot < 0) {
        return 0;
    }
    s = &D_00486FD0.slots[slot];
    return s->size;
}

/* Whether a load is over: its slot's state is 7 (loaded) or 0 (free). */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B1F30);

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
extern "C" bool func_002B1FE0(u16 id) {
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

/* func_002B17D0 for a record id of the tables at 0x40C810 and 0x40C850 (func_002B1FE0 checks
 * the id); returns the load handle or -1. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B2130);

/* Another form of func_002B17D0 with two more arguments, used by the sound code (game_2FC0B0);
 * it calls func_0014F460. Its role beyond taking a load slot is not worked out. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B2300);

/* Unpacks `src` into `dest`: flag bytes pick literal bytes or copies from earlier output, an
 * 0xFF flag byte meaning eight literals. Returns the end of the output. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B2500);

/* Matches, but its string is in the data the image keeps as assembly (D_00440CA0); it links
 * from C once this unit's data is split. */
/* Sets the Alchemy configuration file's path. */
void func_002B27F0(void) {
    D_00470C98 = "cdrom0:\\ALCHEMY.INI;1";
    D_00470C80 = 2;
}

/* Moves the camera's look-at point to the point `v` (w 1) over `time` (func_002B2850). */
extern "C" void cam_move_target(UnkObj2B2860 *obj, UnkVec3f *v, s32 time, s32 mode) {
    UnkVec4 target;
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
    func_002B2850(obj, &target, time, mode);
}

/* Moves the camera's look-at point to `target` over `time` (anim_value_start, type 10). */
void func_002B2850(UnkObj2B2860 *obj, UnkVec4 *target, s32 time, s32 mode) {
    anim_value_start(&obj->target, target, time, 10, mode);
}

/* Moves the camera's distance from its target to `target` over `time`; returns the old
 * distance. */
f32 cam_set_distance(UnkObj2B2860 *obj, s32 time, s32 mode, f32 target) {
    f32 old = obj->distance;

    anim_value_start(&obj->distance, &target, time, 7, mode);
    return old;
}

/* Moves the camera's distance by `delta` over `time`; returns the old distance. */
f32 cam_add_distance(UnkObj2B2860 *obj, s32 time, s32 mode, f32 delta) {
    f32 old = obj->distance;
    f32 target = old + delta;

    anim_value_start(&obj->distance, &target, time, 7, mode);
    return old;
}

/* Sets up a new camera node (camera_nodes_create): its matrices to identity, the transform
 * reset (func_002AFD20), its animated values started and cam_anims_reset. */
INCLUDE_ASM("asm/nonmatchings/game/game_2AFC10", func_002B28F0);

/* A camera node's deleting destructor: frees the strip, then the two references' inline
 * destructors in reverse order. */
UnkCamStrip *func_002B2A60(UnkCamStrip *strip, s32 flags) {
    if (strip != NULL) {
        camera_node_free_points(strip);
        strip->ref178.~igRef();
        strip->device.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(strip);
        }
    }
    return strip;
}

extern "C" {
void camera_node_write_points(UnkObj2B2B40 *obj);
}

/* Switches a camera node on or off (flags bit 0). */
void func_002B2B40(UnkObj2B2B40 *obj, s32 on) {
    if (on) {
        obj->flags |= 1;
    } else {
        obj->flags &= ~1;
    }
}

/* Sets the high half of the flags: replaced (mode < 0), or `bits` added (mode > 0) or taken
 * off (mode 0); returns the old flags. */
u32 func_002B2B70(UnkObj2B2B40 *obj, u32 bits, s32 mode) {
    u32 old = obj->flags;

    if (mode < 0) {
        obj->flags = (old & 0xFFFF) | (bits & 0xFFFF0000);
    } else if (mode != 0) {
        obj->flags = old | (bits & 0xFFFF0000);
    } else {
        obj->flags = old & (~bits | 0xFFFF);
    }
    if (obj->points != 0 && (bits & 0xC0000)) {
        camera_node_write_points(obj);
    }
    return old;
}
