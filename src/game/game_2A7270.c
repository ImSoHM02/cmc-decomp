#include "common.h"
#include "game/actor.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igCommonTraversal.h"
#include "alchemy/igDisplayListAttr.h"
#include "alchemy/igNonRefCountedAttrList.h"
#include <math.h>

/* The start of the game code, built on Alchemy's application framework: the window, the
 * interface and controller managers and their input callbacks (keys, pointer, sticks), a viewer
 * trackball, a debug font, the creation, per-frame update and draw of the game's systems that
 * main calls, and the two pad records with their vibration motors (D_00486550). Compiled as C++
 * (configure.py), so functions that keep their func_XXXXXXXX names are extern "C". */

/* A pointer position: func_002A8EC0 sets 0x00/0x04, the press and release handlers set
 * 0x28..0x3C. */
typedef struct UnkCursor {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ f32 rot[4]; /* the trackball rotation (quaternion), func_002A8F20 */
    /* 0x18 */ f32 drag[4]; /* the rotation of the present drag, func_002A8F20 */
    /* 0x28 */ s32 pressX;
    /* 0x2C */ s32 pressY;
    /* 0x30 */ s32 curX;
    /* 0x34 */ s32 curY;
    /* 0x38 */ s32 pressed;
    /* 0x3C */ s32 moved;
} UnkCursor;

/* The object at D_004864C8, called through its vtable (first virtual function at 0x08). */
class UnkSystem {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual s32 unk54();
};

typedef struct UnkVec3 {
    f32 x, y, z;
} UnkVec3;

typedef struct UnkVec4 {
    f32 x, y, z, w;
} UnkVec4;

/* A reference-counted Alchemy object: the count is the low 23 bits of the word at 0x04. */
typedef struct UnkRefObject {
    /* 0x00 */ void *vtable;
    /* 0x04 */ s32 refCount;
} UnkRefObject;

typedef struct UnkRefSlot {
    UnkRefObject *object;
} UnkRefSlot;

/* UnkBig's block at 0x18478 (view). */
typedef struct UnkBigSub {
    /* 0x000 */ char pad000[0x147];
    /* 0x147 */ u8 unk147;
    /* 0x148 */ char pad148[0x18];
    /* 0x160 */ u32 flags; /* bit 16 tested by func_002A9B80 */
    /* 0x164 */ void *unk164;
    /* 0x168 */ void *unk168;
} UnkBigSub;

/* The scene (game_31DE60's UnkScene, g_scene). */
typedef struct UnkBig {
    /* 0x00000 */ char pad00000[0x94];
    /* 0x00094 */ igVisualContext *context;
    /* 0x00098 */ char pad00098[0x183CC];
    /* 0x18464 */ u16 lightMask;
    /* 0x18466 */ char pad18466[0xE];
    /* 0x18474 */ u32 unk18474; /* low byte cleared by func_002A9BB0 */
    /* 0x18478 */ UnkBigSub sub;
} UnkBig;

extern "C" {
unsigned int func_001DC8D0(const igVec4f &color, int arg);
}
typedef struct UnkView {
    /* 0x0000 */ char pad0000[0x1000];
    /* 0x1000 */ igVisualContext *context;
    /* 0x1004 */ igRef<igVertexArray> quads; /* func_002A83A0 */
    /* 0x1008 */ char pad1008[0x4];
    /* 0x100C */ char projection[0x40];
} UnkView;

typedef struct UnkRectObj {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ f32 left;
    /* 0x0C */ f32 top;
    /* 0x10 */ f32 right;
    /* 0x14 */ f32 bottom;
} UnkRectObj;

typedef struct UnkFlagsObj {
    /* 0x000 */ char pad000[0x2B0];
    /* 0x2B0 */ u16 unk2B0;
    /* 0x2B2 */ char pad2B2[2];
    /* 0x2B4 */ u32 flags;
    /* 0x2B8 */ igRef<igObject> ref; /* released by func_002AB710 */
} UnkFlagsObj;

extern "C" void func_0014F780(void *block);

/* The view input (D_004864D0, 0x70 bytes, made by func_002A76D0): the window size, the
 * trackball, the pointer drag modes (button 0 drags the trackball, button 1 turns `turn` by the
 * vertical movement since dragY) and the stick values of func_002A7560. */
typedef struct UnkMgr {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ UnkCursor *cursor;
    /* 0x0C */ char pad0C[0x40];
    /* 0x4C */ s32 dragY;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ char pad54[4];
    /* 0x58 */ u8 dragTrackball;
    /* 0x59 */ u8 dragTurn;
    /* 0x5A */ char pad5A[2];
    /* 0x5C */ f32 turn;
    /* 0x60 */ f32 turnSpeed;
    /* 0x64 */ f32 stickX;
    /* 0x68 */ f32 stickY;
    /* 0x6C */ f32 turnScale;
} UnkMgr;

/* The window an event comes from: its virtual at 0x78 gives its width and height. */
class UnkEventWindow {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void getSize(s32 *width, s32 *height);
};

/* The device a stick event comes from: func_002A7560 calls its virtual at 0x78 first. */
class UnkStickDevice {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
};

typedef struct UnkEvent {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
    /* 0x10 */ UnkEventWindow *window;
    /* 0x14 */ u8 scaled; /* nx and ny are set */
    /* 0x18 */ f32 nx;    /* x across the window, -1 to 1 */
    /* 0x1C */ f32 ny;
} UnkEvent;

/* The object passed to the bit callbacks func_002AABC0 and func_002AAC30 (func_002A76D0 stores
 * them in D_004864C8 at 0x28 and 0x2C): its virtual at 0x78 returns its D_00486550 index. */
class UnkSlotOwner {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual u16 unk78();
};

/* A timed value slot (func_002AA7D0 sets it to the clock D_00493380 plus a delay). */
typedef struct UnkTimedSlot {
    /* 0x00 */ s64 time;
    /* 0x08 */ s32 value;
    /* 0x0C */ char pad0C[4];
} UnkTimedSlot;

/* D_00486550 and D_004866A8 (0x158 bytes apart): two timed slots at 0x138 each. */
typedef struct UnkTimedObj {
    /* 0x000 */ char pad000[0x110];
    /* 0x110 */ u16 unk110;
    /* 0x112 */ char pad112[4];
    /* 0x116 */ u16 unk116;
    /* 0x118 */ u16 unk118;
    /* 0x11A */ char pad11A[0x1E];
    /* 0x138 */ UnkTimedSlot slots[2];
} UnkTimedObj;

extern "C" {

void func_002A8F20(UnkCursor *cursor, f32 *q, f32 p1x, f32 p1y, f32 p2x, f32 p2y);
f32 func_002A9350(UnkCursor *cursor, f32 r, f32 x, f32 y);
void func_002A9150(UnkCursor *cursor, f32 phi, f32 *axis, f32 *q);

extern UnkBig *g_scene;
extern UnkTimedObj D_00486550;
extern UnkTimedObj D_004866A8;
/* The 16 keys whose bits func_002AA8E0 and func_002AA950 set and clear. */
extern s32 D_00415130[16];
extern UnkBits8 g_settings;
extern s64 D_00493380;

void func_00340C20(void);
void particle_module_register(void);

extern u8 D_004864C0;
extern UnkSystem *D_004864C8;
extern UnkMgr *D_004864D0;
extern s32 D_004864D8;
extern s32 D_004864E0;

void func_001DA430(f32 radians);
void func_001DA850(f32 radians);
void func_001DAA00(void *matrix, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far);
void func_001DBAC0(s32 arg0, s32 arg1);
void func_00322A80(void *object, s32 flags);
void func_002A8120(UnkView *view);
UnkRefSlot *ref_assign(UnkRefSlot *slot, UnkRefObject *object);
void func_002AA750(UnkBig *big, s32 which);
void func_002A94E0(void *arg0, UnkVec4 *v);
void *func_002A8DD0(void *arg0);
void func_002A8D60(s32 arg0, s32 arg1);
void math_sin_deg(f32 degrees);
void math_cos_deg(f32 degrees);
UnkVec3 *vec3_set(UnkVec3 *v, f32 x, f32 y, f32 z);
UnkVec4 *vec4_set(UnkVec4 *v, f32 x, f32 y, f32 z, f32 w);
s32 func_002A8E00(void);
s32 func_002A8E10(void);
u8 func_002A8E20(void);
void func_002A8E30(void);
s32 func_002A8E40(void);
void func_002A8EC0(UnkCursor *cursor, s32 x, s32 y);
void func_002A8ED0(UnkCursor *cursor, s32 x, s32 y);
void func_002A8EF0(UnkCursor *cursor, s32 x, s32 y);
void func_002A8F00(UnkCursor *cursor, s32 x, s32 y);
void func_002A9540(UnkRectObj *obj, f32 left, f32 top, f32 right, f32 bottom);
void func_002AA8E0(s32 arg0, s32 key);
void func_002AA950(s32 arg0, s32 key);
u16 func_002AB2D0(UnkFlagsObj *obj, u16 value);
u32 func_002AB2F0(UnkFlagsObj *obj, u32 mask, s32 mode);

/* Window reshape callback (app_init installs it): keeps the new width and height in D_004864D0
 * and gives them to the trackball (func_002A8EC0). */
void func_002A7270(s32 arg0, s32 width, s32 height) {
    UnkMgr *mgr = D_004864D0;

    mgr->width = width;
    mgr->height = height;
    func_002A8EC0(mgr->cursor, width, height);
}

/* Key-down callback: Esc (27) sets the quit flag D_004864C0; every key then sets the pad bits
 * mapped to it (func_002AA8E0). */
void func_002A7290(s32 arg0, s32 key) {
    switch (key) {
    case 27:
        D_004864C0 = 1;
        break;
    }
    func_002AA8E0(arg0, key);
}

/* Key-up callback: clears the pad bits mapped to the key (func_002AA950). */
void func_002A72C0(s32 arg0, s32 key) {
    func_002AA950(arg0, key);
}

/* Pointer-press callback: button 0 starts a trackball drag, button 1 a vertical drag that turns
 * the value at 0x5C (handbook 3.4). */
void func_002A72D0(s32 arg0, UnkEvent *event, s32 mode) {
    s32 x = event->x;
    s32 y = event->y;
    UnkMgr *mgr = D_004864D0;

    mgr->unk50 = 1;
    mgr->dragTurn = 0;
    mgr->dragTrackball = 0;
    switch (mode) {
    case 0:
        func_002A8ED0(mgr->cursor, x, y);
        mgr->dragTrackball = 1;
        break;
    case 1:
        mgr->dragY = y;
        mgr->dragTurn = 1;
        break;
    }
}

/* Pointer-release callback: ends the drag that func_002A72D0 started. */
void func_002A7340(s32 arg0, UnkEvent *event, s32 mode) {
    s32 x = event->x;
    s32 y = event->y;
    UnkMgr *mgr = D_004864D0;

    mgr->unk50 = 1;
    mgr->dragTurn = 0;
    mgr->dragTrackball = 0;
    switch (mode) {
    case 0:
        func_002A8F00(mgr->cursor, x, y);
        mgr->dragTrackball = 0;
        break;
    case 1:
        mgr->dragTurn = 0;
        break;
    }
}

}

#ifdef NON_MATCHING
/* Sets the event's position across its window (-1 to 1) once. */
static inline void scaleEvent(UnkEvent *event) {
    if (!event->scaled) {
        s32 width;
        s32 height;

        event->window->getSize(&width, &height);
        event->nx = 2.0f * ((f32)event->x / (f32)width - 0.5f);
        event->ny = 2.0f * ((f32)event->y / (f32)height - 0.5f);
        event->scaled = 1;
    }
}

/* Pointer moved: drags the cursor (mode 0 press) or turns D_004864D0's value at 0x5C by the
 * vertical movement (mode 1). */
extern "C" void func_002A73B0(s32 arg0, UnkEvent *event) {
    s32 x = event->x;
    s32 y = event->y;
    UnkMgr *mgr;

    scaleEvent(event);
    scaleEvent(event);
    mgr = D_004864D0;
    if (mgr->dragTrackball) {
        func_002A8EF0(mgr->cursor, x, y);
    }
    if (mgr->dragTurn) {
        f32 d = y - mgr->dragY;

        mgr->dragY = y;
        mgr->turn -= 0.01f * (d * mgr->turnScale);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A73B0);
#endif

/* Stick moved: stick 0 sets D_004864D0's x and y values (0x64, 0x68) outside a 0.25 dead
 * zone, stick 1 its turn speed (0x60) from y scaled by 0x6C; inside the dead zone they are 0. */
extern "C" void func_002A7560(s32 arg0, UnkStickDevice *device, u16 stick, f32 x, f32 y) {
    UnkMgr *mgr;

    device->unk78();
    mgr = D_004864D0;
    if (stick == 0) {
        if (x > 0.25f || x < -0.25f) {
            mgr->stickX = x;
        } else {
            mgr->stickX = 0.0f;
        }
        if (y > 0.25f || y < -0.25f) {
            mgr->stickY = y;
        } else {
            mgr->stickY = 0.0f;
        }
    }
    if (stick == 1) {
        if (y > 0.25f || y < -0.25f) {
            mgr->turnSpeed = 0.05f * (y * mgr->turnScale);
        } else {
            mgr->turnSpeed = 0.0f;
        }
    }
}

/* Called first by main: queues the registration of the game's Alchemy classes (func_00340C20)
 * and the particle module. */
extern "C" void func_002A76A0(void) {
    func_00340C20();
    particle_module_register();
}

/* Called once by main after func_002A76A0: makes the igWindow (D_004864D8, exit() when it
 * fails), the interface manager D_004864C8 with the input callbacks of this file, the
 * controller manager D_004864E8, the visual context, the view-input object D_004864D0 with its
 * trackball, and the debug font. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A76D0);

/* Sets an orthographic projection for the 640x448 screen. */
void func_002A8120(UnkView *view) {
    func_001DAA00(&view->projection, 0.0f, 639.0f, 447.0f, 0.0f, -100.0f, 100.0f);
}

/* Makes the debug font's texture (an igImage from the font data at D_00401FB0); prints
 * "couldn't create font texture." when it fails. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8160);

#ifdef NON_MATCHING
/* Element k of a locked vertex array component. */
template <class T> static inline T &vertexAt(igVertexArrayLock &lock, s32 k) {
    return *(T *)((u32)lock._data + k * lock._stride);
}

/* Builds the view's vertex array: 80 quads of two triangles each (480 vertices), 8 units wide
 * and 16 high side by side along x, white, facing +z, texture coordinates zero. */
extern "C" void func_002A83A0(UnkView *view) {
    igVertexArrayLock positions;
    igVertexArrayLock normals;
    igVertexArrayLock colors;
    igVertexArrayLock uvs;
    unsigned int format;
    s32 i;

    view->quads.instantiate(NULL);
    format = 0;
    format |= 1;
    format |= 2;
    format |= 4;
    format &= 0xFFF0FFFF;
    format |= 0x10000;
    view->quads->vfunc58(&format, 480, 4, view->context);
    func_001A6FF0(&positions);
    func_001A6FF0(&normals);
    func_001A6FF0(&colors);
    func_001A6FF0(&uvs);
    positions._component = 0;
    positions._access = 0;
    positions._first = 0;
    positions._count = 480;
    view->quads->vfunc64(&positions, 1);
    colors._component = 2;
    colors._access = 0;
    colors._first = 0;
    colors._count = 480;
    view->quads->vfunc64(&colors, 1);
    normals._component = 1;
    normals._access = 0;
    normals._first = 0;
    normals._count = 480;
    view->quads->vfunc64(&normals, 1);
    uvs._component = 3;
    uvs._access = 0;
    uvs._first = 0;
    uvs._count = 480;
    view->quads->vfunc64(&uvs, 1);
    for (i = 0; i < 480; i += 6) {
        f32 x = (8.0f * i) / 6.0f;
        f32 x8 = x + 8.0f;
        s32 i1 = i + 1;
        s32 i2 = i + 2;
        s32 i3 = i + 3;
        s32 i4 = i + 4;
        s32 i5 = i + 5;

        ((igVec3f *)(positions._data + i * positions._stride))->set(x, 0.0f, 0.0f);
        ((igVec3f *)(positions._data + i1 * positions._stride))->set(x8, 0.0f, 0.0f);
        ((igVec3f *)(positions._data + i2 * positions._stride))->set(x, 16.0f, 0.0f);
        ((igVec3f *)(positions._data + i3 * positions._stride))->set(x8, 0.0f, 0.0f);
        ((igVec3f *)(positions._data + i4 * positions._stride))->set(x8, 16.0f, 0.0f);
        ((igVec3f *)(positions._data + i5 * positions._stride))->set(x, 16.0f, 0.0f);
        vertexAt<u32>(colors, i) = func_001DC8D0(igVec4f(1.0f, 1.0f, 1.0f, 1.0f), 1);
        vertexAt<u32>(colors, i1) = func_001DC8D0(igVec4f(1.0f, 1.0f, 1.0f, 1.0f), 1);
        vertexAt<u32>(colors, i2) = func_001DC8D0(igVec4f(1.0f, 1.0f, 1.0f, 1.0f), 1);
        vertexAt<u32>(colors, i3) = func_001DC8D0(igVec4f(1.0f, 1.0f, 1.0f, 1.0f), 1);
        vertexAt<u32>(colors, i4) = func_001DC8D0(igVec4f(1.0f, 1.0f, 1.0f, 1.0f), 1);
        vertexAt<u32>(colors, i5) = func_001DC8D0(igVec4f(1.0f, 1.0f, 1.0f, 1.0f), 1);
        vertexAt<igVec3f>(normals, i).set(0.0f, 0.0f, 1.0f);
        vertexAt<igVec3f>(normals, i1).set(0.0f, 0.0f, 1.0f);
        vertexAt<igVec3f>(normals, i2).set(0.0f, 0.0f, 1.0f);
        vertexAt<igVec3f>(normals, i3).set(0.0f, 0.0f, 1.0f);
        vertexAt<igVec3f>(normals, i4).set(0.0f, 0.0f, 1.0f);
        vertexAt<igVec3f>(normals, i5).set(0.0f, 0.0f, 1.0f);
        vertexAt<igVec2f>(uvs, i).set(0.0f, 0.0f);
        vertexAt<igVec2f>(uvs, i1).set(0.0f, 0.0f);
        vertexAt<igVec2f>(uvs, i2).set(0.0f, 0.0f);
        vertexAt<igVec2f>(uvs, i3).set(0.0f, 0.0f);
        vertexAt<igVec2f>(uvs, i4).set(0.0f, 0.0f);
        vertexAt<igVec2f>(uvs, i5).set(0.0f, 0.0f);
    }
    view->quads->vfunc68(&positions, 2);
    view->quads->vfunc68(&colors, 2);
    view->quads->vfunc68(&normals, 2);
    view->quads->vfunc68(&uvs, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A83A0);
#endif

/* Part of the debug font setup called by func_002A76D0; its role is not worked out. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A89A0);

/* Assigns `object` to a reference slot: takes a reference on the new object and drops the one
 * held on the old (the inlined smart pointer assignment). */
UnkRefSlot *ref_assign(UnkRefSlot *slot, UnkRefObject *object) {
    UnkRefObject *old;

    if (object != NULL) {
        object->refCount++;
    }
    old = slot->object;
    if (old != NULL) {
        old->refCount--;
        if ((old->refCount & 0x7FFFFF) == 0) {
            ig_object_release((igObject *)old);
        }
    }
    slot->object = object;
    return slot;
}

/* Returns its argument (an inline constructor left out of line). */
extern "C" void *func_002A8B20(void *p) {
    return p;
}

/* Per-frame view step called by func_002A9E20: builds a view matrix from the trackball rotation
 * (func_002A9560), the stick values of D_004864D0 and the frame time. The exact roles of its
 * matrices are not worked out. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8B30);

/* Copies a matrix (func_001D9F90) and returns the destination. */
extern "C" igMatrix44f *func_002A8D30(igMatrix44f *dst, const igMatrix44f *src) {
    func_001D9F90(dst, src);
    return dst;
}

/* Calls func_001DBAC0 with its two arguments swapped (a quaternion to matrix conversion, by its
 * proposed name). */
void func_002A8D60(s32 arg0, s32 arg1) {
    func_001DBAC0(arg1, arg0);
}

void math_sin_deg(f32 degrees) {
    func_001DA850(0.017453292f * degrees);
}

void math_cos_deg(f32 degrees) {
    func_001DA430(0.017453292f * degrees);
}

UnkVec3 *vec3_set(UnkVec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

/* Returns its argument (an inline constructor left out of line). */
void *func_002A8DD0(void *arg0) {
    return arg0;
}

UnkVec4 *vec4_set(UnkVec4 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
    return v;
}

/* Returns the window D_004864D8 (the scene constructor asks for it). */
s32 func_002A8E00(void) {
    return D_004864D8;
}

/* Returns D_004864E0, the object app_init gets from the window (the scene constructor asks for
 * it). */
s32 func_002A8E10(void) {
    return D_004864E0;
}

/* Returns the quit flag D_004864C0; main's loop runs until it is set. */
u8 func_002A8E20(void) {
    return D_004864C0;
}

/* Sets the quit flag D_004864C0. */
void func_002A8E30(void) {
    D_004864C0 = 1;
}

/* Calls the interface manager's virtual at 0x54 and returns its result; main calls
 * func_002A8E30 when it reports the end. */
s32 func_002A8E40(void) {
    return D_004864C8->unk54();
}

/* Sets up a trackball: clears the press state, stores the size and starts the rotation at the
 * identity; returns the trackball. */
extern "C" UnkCursor *func_002A8E60(UnkCursor *cursor, s32 x, s32 y) {
    f32 zero = 0.0f;

    cursor->pressX = 0;
    cursor->pressY = 0;
    cursor->curX = 0;
    cursor->curY = 0;
    cursor->pressed = 0;
    cursor->moved = 0;
    cursor->x = x;
    cursor->y = y;
    func_002A8F20(cursor, cursor->rot, zero, zero, zero, zero);
    return cursor;
}

/* Stores the trackball's width and height. */
void func_002A8EC0(UnkCursor *cursor, s32 x, s32 y) {
    cursor->x = x;
    cursor->y = y;
}

/* Trackball press: the press and current positions, pressed flag set. */
void func_002A8ED0(UnkCursor *cursor, s32 x, s32 y) {
    cursor->pressX = cursor->curX = x;
    cursor->pressY = cursor->curY = y;
    cursor->pressed = 1;
}

/* Trackball move: the current position. */
void func_002A8EF0(UnkCursor *cursor, s32 x, s32 y) {
    cursor->curX = x;
    cursor->curY = y;
}

/* Trackball release: clears the pressed flag. */
void func_002A8F00(UnkCursor *cursor, s32 x, s32 y) {
    cursor->curX = x;
    cursor->curY = y;
    cursor->pressed = 0;
    cursor->moved = 0;
}

/* SGI trackball(): the rotation quaternion between two points on a virtual sphere of radius 0.8
 * (handbook 3.4). */
extern "C" void func_002A8F20(UnkCursor *cursor, f32 *q, f32 p1x, f32 p1y, f32 p2x, f32 p2y) {
    f32 a[3];
    f32 z1, z2, dx, dy, dz, len, t;
    if (p1x == p2x && p1y == p2y) {
        q[0] = 0.0f;
        q[1] = 0.0f;
        q[2] = 0.0f;
        q[3] = 1.0f;
        return;
    }
    z1 = func_002A9350(cursor, 0.8f, p1x, p1y);
    z2 = func_002A9350(cursor, 0.8f, p2x, p2y);
    dz = z1 - z2;
    a[0] = p2y * z1 - p1y * z2;
    a[1] = z2 * p1x - z1 * p2x;
    dx = p1x - p2x;
    a[2] = p2x * p1y - p1x * p2y;
    dy = p1y - p2y;
    len = sqrt((f64)dx * dx + (f64)dy * dy + (f64)dz * dz);
    t = len / 1.6f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    if (t < -1.0f) {
        t = -1.0f;
    }
    func_002A9150(cursor, 2.0f * (f32)asin(t), a, q);
}

/* SGI axis_to_quat: normalises the axis in place and writes the quaternion for angle phi. */
extern "C" void func_002A9150(UnkCursor *cursor, f32 phi, f32 *axis, f32 *q) {
    f64 len = sqrt((f64)axis[0] * axis[0] + (f64)axis[1] * axis[1] + (f64)axis[2] * axis[2]);
    if (len != 0.0) {
        axis[0] = axis[0] / (f32)len;
        axis[1] = axis[1] / (f32)len;
        axis[2] = axis[2] / (f32)len;
    }
    q[0] = axis[0];
    q[1] = axis[1];
    q[2] = axis[2];
    q[0] = q[0] * (f32)sin(phi / 2.0f);
    q[1] = q[1] * (f32)sin(phi / 2.0f);
    q[2] = q[2] * (f32)sin(phi / 2.0f);
    q[3] = cos(phi / 2.0f);
}

/* SGI tb_project_to_sphere: the height of (x, y) on the sphere, or on its hyperbolic sheet. */
extern "C" f32 func_002A9350(UnkCursor *cursor, f32 r, f32 x, f32 y) {
    f32 d = sqrt(x * x + y * y);
    if (d < 0.70710677f * r) {
        return sqrt(r * r - d * d);
    } else {
        f32 t = r / 1.4142135f;
        return t * t / d;
    }
}

/* SGI add_quats: out = p * q, renormalised through func_002A94E0 every 98th call. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A93F0);

/* Misses on multiply-add selection and the FPU hazard padding (docs/hard-functions.md). */
/* Divides each component of v by v's squared length. */
void func_002A94E0(void *arg0, UnkVec4 *v) {
    f32 d = v->x * v->x + v->y * v->y + v->z * v->z + v->w * v->w;

    v->x = v->x / d;
    v->y = v->y / d;
    v->z = v->z / d;
    v->w = v->w / d;
}

/* Stores a rectangle (left, top, right, bottom) at 0x08. */
void func_002A9540(UnkRectObj *obj, f32 left, f32 top, f32 right, f32 bottom) {
    obj->left = left;
    obj->top = top;
    obj->right = right;
    obj->bottom = bottom;
}

#ifdef NON_MATCHING
extern "C" void func_002A93F0(UnkCursor *cursor, f32 *a, f32 *b, f32 *out);

/* The trackball rotation: while pressed, turns the move since the last call into the drag
 * rotation (func_002A8F20, positions scaled to -1..1 of the size at 0x00/0x04) and composes it
 * into rot (func_002A93F0); copies rot to out. */
extern "C" f32 *func_002A9560(UnkCursor *cursor, f32 *out) {
    if (cursor->pressed) {
        if (cursor->curX != cursor->pressX || cursor->curY != cursor->pressY) {
            f32 w = cursor->x;
            f32 h = cursor->y;

            func_002A8F20(cursor, cursor->drag, -(2.0f * (cursor->x - cursor->pressX) / w - 1.0f),
                          2.0f * cursor->pressY / h - 1.0f, -(2.0f * (cursor->x - cursor->curX) / w - 1.0f),
                          2.0f * cursor->curY / h - 1.0f);
            cursor->moved = 1;
        } else {
            cursor->moved = 0;
        }
        cursor->pressX = cursor->curX;
        cursor->pressY = cursor->curY;
    }
    if (cursor->moved) {
        func_002A93F0(cursor, cursor->drag, cursor->rot, cursor->rot);
    }
    out[0] = cursor->rot[0];
    out[1] = cursor->rot[1];
    out[2] = cursor->rot[2];
    out[3] = cursor->rot[3];
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9560);
#endif

/* Creates the game's systems at start-up (func_002B6B30): the scene g_scene, the 2D layer, the
 * battle manager, game_objects_create's objects, the fog set D_005040E8 and D_00486520. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A96B0);

/* Deletes the scene, the stage objects (game_objects_delete), the fog set and D_00486520;
 * func_002A9900 makes them again. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A97E0);

/* Makes the scene, the stage objects, the fog set and D_00486520 again after func_002A97E0. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9900);

/* Sets a light's rectangle in the scene (func_003200A0); the meaning of its arguments is not
 * worked out. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9A00);

/* True while bit 16 of the scene's flags at 0x185D8 is clear. */
extern "C" bool func_002A9B80(void) {
    return !(g_scene->sub.flags & 0x10000);
}

#ifdef NON_MATCHING
extern "C" {
extern void *D_00503A40;
extern void *g_camera_nodes;
extern void *D_005040E8;
extern void *g_stage;
extern void *D_005032D0;
extern void *g_battle_mgr;
extern void *D_004FE0D0;
void func_003776C0(void *p);
void func_002B4A40(void *p);
void func_003794F0(void *p);
void stage_update(void *p);
void func_003402E0(void *p);
void func_00305DA0(void *p);
void func_00304800(void);
void func_0031DAF0(void *p);
void func_00320810(void);
}

/* The per-frame updates of the systems that exist, then clears the low byte of unk18474 when it
 * has bits other than 0x20, flags bit 16 is clear (func_002A9B80) and unk185BF is 0. */
extern "C" void func_002A9BB0(void) {
    if (D_00503A40 != NULL) {
        func_003776C0(D_00503A40);
    }
    if (g_camera_nodes != NULL) {
        func_002B4A40(g_camera_nodes);
    }
    if (D_005040E8 != NULL) {
        func_003794F0(D_005040E8);
    }
    if (g_stage != NULL) {
        stage_update(g_stage);
    }
    if (D_005032D0 != NULL) {
        func_003402E0(D_005032D0);
    }
    if (g_battle_mgr != NULL) {
        func_00305DA0(g_battle_mgr);
    }
    func_00304800();
    if (D_004FE0D0 != NULL) {
        func_0031DAF0(D_004FE0D0);
    }
    func_00320810();
    {
        u32 *bits = &g_scene->unk18474;

        if (*bits & 0xDF) {
            UnkBigSub *sub = &g_scene->sub;

            if (!(sub->flags & 0x10000) && sub->unk147 == 0) {
                *bits &= ~0xFF;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9BB0);
#endif

#ifdef NON_MATCHING
/* A node of func_002A9CD0's second argument (view): a list at 0x1C whose count is read. */
typedef struct UnkCountList2A {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
} UnkCountList2A;

typedef struct UnkListNode2A {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ UnkCountList2A *list;
} UnkListNode2A;

extern "C" {
extern void *D_004869B8;
void func_00207860(igCommonTraversal *traversal, const igMatrix44f *viewMat);
igNode *func_00326800(void *set, void *child);
void func_00326840(void *set, void *child);
igNode *func_00379550(void *ref, igNode *node);
void func_00379590(void *ref, igNode *node);
}

/* Runs the traversal over the light set's and the fog's copies of node (func_00326800,
 * func_00379550) with the view matrix, and appends the display list it gives to *out's
 * contents, or makes it *out; then puts the copies back. */
extern "C" void func_002A9CD0(void *arg0, UnkListNode2A *node, igCommonTraversal *traversal,
                              const igMatrix44f *viewMat, igDisplayListAttr **out) {
    igNode *root;
    igDisplayListAttr *list;

    if ((node->list != NULL ? node->list->count : 0) != 0) {
        func_00207860(traversal, viewMat);
        traversal->_nodeSelectProcEnabled = false;
        root = func_00379550(D_005040E8, func_00326800(D_004869B8, node));
        traversal->vfunc74();
        traversal->apply(root);
        list = traversal->vfunc70();
        if (*out != NULL) {
            (*out)->_contents->append(list);
        } else {
            *out = list;
        }
        func_00379590(D_005040E8, root);
        func_00326840(D_004869B8, node);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9CD0);
#endif

/* Main's per-frame draw: the view step (func_002A8B30), the stage entries' draw passes
 * (func_002ADD50, func_002ADDE0, func_002ADE70), the scene lights and the 2D layer. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9E20);

extern "C" {
void func_00321DB0(UnkBig *scene);
void func_003224B0(UnkBig *scene);
u16 scene_draw_light_lists(UnkBig *scene, s32 light);
void func_00321F60(UnkBig *scene, u32 bits);
void func_0031DE60(void *mgr);
extern void *D_004FE0D0;
}
/* Redraws the scene's commands for one light (every light for -1) when that light is on,
 * then puts the visual context's states back. */
extern "C" void func_002AA4B0(UnkBig *scene, s32 light) {
    igMatrix44f matrix;

    if (light == -1 || ((1 << light) & scene->lightMask)) {
        func_00321DB0(scene);
        if (light == -1) {
            scene->context->vfunc2B4(2);
        }
        func_003224B0(scene);
        g_scene->context->vfunc370(false);
        scene_draw_light_lists(scene, light);
        if (D_004FE0D0 != NULL) {
            func_0031DE60(D_004FE0D0);
        }
        func_00321F60(g_scene, 0);
        g_scene->context->vfunc1C8(0, false);
        g_scene->context->vfunc25C(4);
        g_scene->context->vfunc264(5);
        g_scene->context->vfunc398(true);
        g_scene->context->vfunc370(true);
    }
}

/* Makes one of the scene's two sprite objects at 0x185DC/0x185E0 (deleting the old one with
 * func_002AA750) and sets its size. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA630);

/* Misses: the game loads the pointer through a computed field address (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Deletes one of the two objects at 0x185DC/0x185E0 (`delete p; p = NULL;` written out with
 * the deleting destructor's call). */
void func_002AA750(UnkBig *big, s32 which) {
    if (which == 0) {
        if (big->sub.unk164 != NULL) {
            func_00322A80(big->sub.unk164, 1);
        }
        big->sub.unk164 = NULL;
    } else {
        if (big->sub.unk168 != NULL) {
            func_00322A80(big->sub.unk168, 1);
        }
        big->sub.unk168 = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA750);
#endif

/* Asks for vibration: motor `index` of a pad record runs at strength `value` until the clock
 * D_00493380 plus `delay`, when the vibration setting (g_settings bit 2) is on. */
extern "C" void func_002AA7D0(UnkTimedObj *obj, s32 index, s64 delay, s32 value) {
    if (g_settings.bit2) {
        obj->slots[index].time = D_00493380 + delay;
        obj->slots[index].value = value;
    }
}

/* Called each frame and by func_002F2710 with the two pad records D_00486550 and D_004866A8;
 * its role is not worked out. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA810);

extern UnkRefObject *D_004864E8;
extern UnkRefObject *D_00486808;
/* Holds D_004864E8 in D_00486808 (the inlined smart pointer assignment) and sets flag 6 of
 * D_00486550 (func_002AB2F0). */
extern "C" void func_002AA850(void) {
    UnkRefObject *object = D_004864E8;
    UnkRefObject *old;

    if (object != NULL) {
        object->refCount++;
    }
    old = D_00486808;
    if (old != NULL) {
        old->refCount--;
        if ((old->refCount & 0x7FFFFF) == 0) {
            ig_object_release((igObject *)old);
        }
    }
    D_00486808 = object;
    func_002AB2F0((UnkFlagsObj *)&D_00486550, 6, 1);
}

/* Sets the bit of every entry of D_00415130 equal to key in both masks of D_00486550. */
void func_002AA8E0(s32 bit, s32 key) {
    UnkTimedObj *obj = &D_00486550;
    s32 i;
    for (i = 0; i < 16; i++) {
        if (key == D_00415130[i]) {
            bit = (u16)(1 << i);
            obj->unk118 |= bit;
            obj->unk116 |= bit;
        }
    }
}

/* Clears the bit of every entry of D_00415130 equal to key in both masks of D_00486550. */
void func_002AA950(s32 mask, s32 key) {
    UnkTimedObj *obj = &D_00486550;
    s32 i;
    for (i = 0; i < 16; i++) {
        if (key == D_00415130[i]) {
            mask = (u16)~(1 << i);
            obj->unk118 &= mask;
            obj->unk116 &= mask;
        }
    }
}

/* The interface manager's stick callback (stored at 0x24 by func_002A76D0); passes the stick to
 * func_002A7560 (the rest, around D_00486804 and D_00486550, is not worked out). */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA9C0);

#ifdef NON_MATCHING
/* Sets bit (below 16) in the unk110 mask of obj's D_00486550 entry. */
extern "C" void func_002AABC0(void *ctx, UnkSlotOwner *obj, s32 bit) {
    if (bit < 16) {
        UnkTimedObj *entry = &D_00486550 + obj->unk78();
        entry->unk110 |= (1 << bit) & 0xFFFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AABC0);
#endif

#ifdef NON_MATCHING
/* Clears bit (below 16) in the unk110 mask of obj's D_00486550 entry. */
extern "C" void func_002AAC30(void *ctx, UnkSlotOwner *obj, s32 bit) {
    if (bit < 16) {
        UnkTimedObj *entry = &D_00486550 + obj->unk78();
        entry->unk110 &= ~(1 << bit) & 0xFFFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AAC30);
#endif

/* Per-frame pad update (func_002B6C80): reads each igPsx2Controller's analog and lock state and
 * runs the vibration motors (setActuator) until the times func_002AA7D0 stored. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AACA0);

/* Stores the halfword at 0x2B0 of the pads object and returns the old value. */
u16 func_002AB2D0(UnkFlagsObj *obj, u16 value) {
    u16 old = obj->unk2B0;

    obj->unk2B0 = value;
    return old;
}

/* Returns 0. */
extern "C" s32 func_002AB2E0(void) {
    return 0;
}

/* Sets the flags to `mask` (mode < 0), sets the bits of `mask` (mode > 0) or clears them
 * (mode 0); returns the old flags. */
u32 func_002AB2F0(UnkFlagsObj *obj, u32 mask, s32 mode) {
    u32 old = obj->flags;

    if (mode < 0) {
        obj->flags = mask;
    } else if (mode != 0) {
        obj->flags = old | mask;
    } else {
        obj->flags = old & ~mask;
    }
    return old;
}

/* Reads the pads for the game (many callers, from scripts to message windows); its exact result
 * is not worked out. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AB330);

/* The deleting destructor: the reference at 0x2B8's inline destructor, then the block. */
extern "C" UnkFlagsObj *func_002AB710(UnkFlagsObj *obj, s32 flags) {
    if (obj != NULL) {
        obj->ref.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(obj);
        }
    }
    return obj;
}
