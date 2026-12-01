#include "common.h"
#include "game/layer2d.h"
#include "alchemy/igMemoryPool.h"
#include "game/scene.h"
#include "game/actor.h"
#include "game/color.h"
#include "game/pad.h"
#include "string.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igCommonTraversal.h"
#include "alchemy/igDisplayListAttr.h"
#include "alchemy/igNonRefCountedAttrList.h"
#include "game/light.h"
#include <math.h>

/* The start of the game code, built on Alchemy's application framework: the window, the
 * interface and controller managers and their input callbacks (keys, pointer, sticks), a viewer
 * trackball, a debug font, the creation, per-frame update and draw of the game's systems that
 * main calls, and the two pad records with their vibration motors (g_pads). Compiled as C++
 * (configure.py), so functions that keep their func_XXXXXXXX names are extern "C". */

/* A pointer position: trackball_set_size sets 0x00/0x04, the press and release handlers set
 * 0x28..0x3C. */
typedef struct Trackball {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ f32 rot[4]; /* the trackball rotation (quaternion), trackball_rotation */
    /* 0x18 */ f32 drag[4]; /* the rotation of the present drag, trackball_rotation */
    /* 0x28 */ s32 pressX;
    /* 0x2C */ s32 pressY;
    /* 0x30 */ s32 curX;
    /* 0x34 */ s32 curY;
    /* 0x38 */ s32 pressed;
    /* 0x3C */ s32 moved;
} Trackball;

/* The object at g_interface_mgr, called through its vtable (first virtual function at 0x08). */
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


extern "C" {
unsigned int func_001DC8D0(const igVec4f &color, int arg);
}
typedef struct DebugFont {
    /* 0x0000 */ char pad0000[0x1000];
    /* 0x1000 */ igVisualContext *context;
    /* 0x1004 */ igRef<igVertexArray> quads; /* debugfont_create_quads */
    /* 0x1008 */ int texture; /* debugfont_create_texture, -1 when none */
    /* 0x100C */ char projection[0x40];
    /* 0x104C */ char pad104C[0xD4];
    /* 0x1120 */ int errors; /* counts the texture failures */
} DebugFont;

typedef struct UnkRectObj {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ f32 left;
    /* 0x0C */ f32 top;
    /* 0x10 */ f32 right;
    /* 0x14 */ f32 bottom;
} UnkRectObj;

extern "C" void ig_free(void *block);

/* The view input (g_view_input, 0x70 bytes, made by app_init): the window size, the
 * trackball, the pointer drag modes (button 0 drags the trackball, button 1 turns `turn` by the
 * vertical movement since dragY) and the stick values of app_on_stick. */
typedef struct ViewInput {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ Trackball *cursor;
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
} ViewInput;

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

/* The device a stick event comes from: app_on_stick calls its virtual at 0x78 first. */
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

/* The object passed to the bit callbacks pad_on_button_down and pad_on_button_up (app_init stores
 * them in g_interface_mgr at 0x28 and 0x2C): its virtual at 0x78 returns its g_pads index. */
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

extern "C" {

void trackball_rotation(Trackball *cursor, f32 *q, f32 p1x, f32 p1y, f32 p2x, f32 p2y);
f32 trackball_project_to_sphere(Trackball *cursor, f32 r, f32 x, f32 y);
void trackball_axis_to_quat(Trackball *cursor, f32 phi, f32 *axis, f32 *q);

extern Pads g_pads;
/* g_pads.pads[1]: the symbol the original code names for the second pad record. */
extern Pad D_004866A8;
/* The 16 keys whose bits pad_key_down and pad_key_up set and clear. */
extern s32 D_00415130[16];
extern Flags8 g_settings;
extern s64 D_00493380;

void ss_module_register(void);
void particle_module_register(void);

extern u8 g_app_quit;
extern UnkSystem *g_interface_mgr;
extern ViewInput *g_view_input;
extern s32 g_window;
extern s32 D_004864E0;

void func_001DA430(f32 radians);
void func_001DA850(f32 radians);
void func_001DAA00(void *matrix, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far);
void func_001DBAC0(s32 q, s32 m);
void *sprite_delete(void *object, s32 flags);
void debugfont_set_projection(DebugFont *view);
igObjectRef *ref_assign(igObjectRef *slot, igObject *object);
void scene_sprite_delete(Scene *big, s32 which);
void trackball_normalize_quat(void *, igVec4f *v);
void *func_002A8DD0(void *object);
void func_002A8D60(s32 m, s32 q);
void math_sin_deg(f32 degrees);
void math_cos_deg(f32 degrees);
igVec3f *vec3_set(igVec3f *v, f32 x, f32 y, f32 z);
igVec4f *vec4_set(igVec4f *v, f32 x, f32 y, f32 z, f32 w);
s32 app_get_window(void);
s32 func_002A8E10(void);
u8 app_quit_requested(void);
void app_request_quit(void);
s32 func_002A8E40(void);
void trackball_set_size(Trackball *cursor, s32 x, s32 y);
void trackball_press(Trackball *cursor, s32 x, s32 y);
void trackball_move(Trackball *cursor, s32 x, s32 y);
void trackball_release(Trackball *cursor, s32 x, s32 y);
void func_002A9540(UnkRectObj *obj, f32 left, f32 top, f32 right, f32 bottom);
void pad_key_down(s32 bit, s32 key);
void pad_key_up(s32 mask, s32 key);
u16 func_002AB2D0(Pads *obj, u16 value);
u32 pads_set_flags(Pads *obj, u32 mask, s32 mode);

/* Window reshape callback (app_init installs it): keeps the new width and height in g_view_input
 * and gives them to the trackball (trackball_set_size). */
void app_on_reshape(s32, s32 width, s32 height) {
    ViewInput *mgr = g_view_input;

    mgr->width = width;
    mgr->height = height;
    trackball_set_size(mgr->cursor, width, height);
}

/* Key-down callback: Esc (27) sets the quit flag g_app_quit; every key then sets the pad bits
 * mapped to it (pad_key_down). */
void app_on_key_down(s32 bit, s32 key) {
    switch (key) {
    case 27:
        g_app_quit = 1;
        break;
    }
    pad_key_down(bit, key);
}

/* Key-up callback: clears the pad bits mapped to the key (pad_key_up). */
void app_on_key_up(s32 mask, s32 key) {
    pad_key_up(mask, key);
}

/* Pointer-press callback: button 0 starts a trackball drag, button 1 a vertical drag that turns
 * the value at 0x5C (handbook 3.4). */
void app_on_mouse_press(s32, UnkEvent *event, s32 mode) {
    s32 x = event->x;
    s32 y = event->y;
    ViewInput *mgr = g_view_input;

    mgr->unk50 = 1;
    mgr->dragTurn = 0;
    mgr->dragTrackball = 0;
    switch (mode) {
    case 0:
        trackball_press(mgr->cursor, x, y);
        mgr->dragTrackball = 1;
        break;
    case 1:
        mgr->dragY = y;
        mgr->dragTurn = 1;
        break;
    }
}

/* Pointer-release callback: ends the drag that app_on_mouse_press started. */
void app_on_mouse_release(s32, UnkEvent *event, s32 mode) {
    s32 x = event->x;
    s32 y = event->y;
    ViewInput *mgr = g_view_input;

    mgr->unk50 = 1;
    mgr->dragTurn = 0;
    mgr->dragTrackball = 0;
    switch (mode) {
    case 0:
        trackball_release(mgr->cursor, x, y);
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

/* Pointer moved: drags the cursor (mode 0 press) or turns g_view_input's value at 0x5C by the
 * vertical movement (mode 1). */
extern "C" void app_on_mouse_move(s32 unused, UnkEvent *event) {
    s32 x = event->x;
    s32 y = event->y;
    ViewInput *mgr;

    scaleEvent(event);
    scaleEvent(event);
    mgr = g_view_input;
    if (mgr->dragTrackball) {
        trackball_move(mgr->cursor, x, y);
    }
    if (mgr->dragTurn) {
        f32 d = y - mgr->dragY;

        mgr->dragY = y;
        mgr->turn -= 0.01f * (d * mgr->turnScale);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", app_on_mouse_move);
#endif

/* Stick moved: stick 0 sets g_view_input's x and y values (0x64, 0x68) outside a 0.25 dead
 * zone, stick 1 its turn speed (0x60) from y scaled by 0x6C; inside the dead zone they are 0. */
extern "C" void app_on_stick(s32, UnkStickDevice *device, u16 stick, f32 x, f32 y) {
    ViewInput *mgr;

    device->unk78();
    mgr = g_view_input;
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

/* Called first by main: queues the registration of the game's Alchemy classes (ss_module_register)
 * and the particle module. */
extern "C" void app_register_modules(void) {
    ss_module_register();
    particle_module_register();
}

/* Called once by main after app_register_modules: makes the igWindow (g_window, exit() when it
 * fails), the interface manager g_interface_mgr with the input callbacks of this file, the
 * controller manager g_controller_mgr, the visual context, the view-input object g_view_input with its
 * trackball, and the debug font. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", app_init);

/* Sets an orthographic projection for the 640x448 screen. */
void debugfont_set_projection(DebugFont *view) {
    func_001DAA00(&view->projection, 0.0f, 639.0f, 447.0f, 0.0f, -100.0f, 100.0f);
}

/* Makes the debug font's texture: an RGBA image of D_00401F98 x D_00401FA0 pixels, white where the
 * font bitmap D_00401FB0 (one bit per pixel, 32 to a word) has a bit set, loaded into a texture of
 * the font's context; when the load fails it frees the texture, sets `texture` to -1, prints
 * "couldn't create font texture." to stderr and counts it in `errors`. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", debugfont_create_texture);

#ifdef NON_MATCHING
/* Element k of a locked vertex array component. */
template <class T> static inline T &vertexAt(igVertexArrayLock &lock, s32 k) {
    return *(T *)((u32)lock._data + k * lock._stride);
}

/* Builds the view's vertex array: 80 quads of two triangles each (480 vertices), 8 units wide
 * and 16 high side by side along x, white, facing +z, texture coordinates zero. */
extern "C" void debugfont_create_quads(DebugFont *view) {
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
    view->quads->configure(&format, 480, 4, view->context);
    func_001A6FF0(&positions);
    func_001A6FF0(&normals);
    func_001A6FF0(&colors);
    func_001A6FF0(&uvs);
    positions._component = 0;
    positions._access = 0;
    positions._first = 0;
    positions._count = 480;
    view->quads->lock(&positions, 1);
    colors._component = 2;
    colors._access = 0;
    colors._first = 0;
    colors._count = 480;
    view->quads->lock(&colors, 1);
    normals._component = 1;
    normals._access = 0;
    normals._first = 0;
    normals._count = 480;
    view->quads->lock(&normals, 1);
    uvs._component = 3;
    uvs._access = 0;
    uvs._first = 0;
    uvs._count = 480;
    view->quads->lock(&uvs, 1);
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
    view->quads->unlock(&positions, 2);
    view->quads->unlock(&colors, 2);
    view->quads->unlock(&normals, 2);
    view->quads->unlock(&uvs, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", debugfont_create_quads);
#endif

/* Part of the debug font setup called by app_init: fills the texture coordinates of the 128
 * glyph cells (16 x 8 on a 128-texel texture), two (u, v) pairs for the top and two for the
 * bottom of each glyph (v = (16 * row + 12) / 128 and (16 * row - 1) / 128, or - 2 from
 * cell 0x60 on). */
#ifdef NON_MATCHING
extern "C" void debugfont_set_glyph_uvs(f32 (*cells)[16][8]) {
    s32 row;
    s32 col;
    f32 y;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    f32 d;

    for (row = 0; row < 8; row++) {
        y = 16.0f * row;
        top = (12.0f + y) / 128.0f;
        for (col = 0; col < 16; col++) {
            d = (col + row * 16 > 0x5F) ? 2.0f : 1.0f;
            bottom = (y - d) / 128.0f;
            left = (8.0f * col) / 128.0f;
            right = (8.0f * (col + 1)) / 128.0f;
            cells[row][col][4] = left;
            cells[row][col][5] = bottom;
            cells[row][col][6] = right;
            cells[row][col][7] = bottom;
            cells[row][col][0] = left;
            cells[row][col][1] = top;
            cells[row][col][2] = right;
            cells[row][col][3] = top;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", debugfont_set_glyph_uvs);
#endif

/* Assigns `object` to a reference slot: takes a reference on the new object and drops the one
 * held on the old (the inlined smart pointer assignment). */
igObjectRef *ref_assign(igObjectRef *slot, igObject *object) {
    igObject *old;

    if (object != NULL) {
        object->_refCount++;
    }
    old = slot->_ptr;
    if (old != NULL) {
        old->_refCount--;
        if ((old->_refCount & 0x7FFFFF) == 0) {
            ig_object_release(old);
        }
    }
    slot->_ptr = object;
    return slot;
}

/* Returns its argument (an inline constructor left out of line). */
extern "C" void *func_002A8B20(void *p) {
    return p;
}

/* Per-frame step of the trackball view g_view_input, called by game_draw_frame; writes the view
 * matrix to its argument and returns it.
 * - Takes the cursor's rotation (trackball_update) as a rotation matrix at g_view_input + 0x0C.
 * - Stick 0 (0x64, 0x68) turns the view about the y and x axes by up to 200 / 3 times the frame time
 *   in degrees, scaled by the deflection, and composes that turn into the cursor's rotation
 *   (trackball_add_quats, then written back).
 * - Stick 1 (0x60) changes the distance at 0x5C, and the matrix is moved along z by it before it
 *   is copied out. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", view_input_update);

/* Copies a matrix (func_001D9F90) and returns the destination. */
extern "C" igMatrix44f *func_002A8D30(igMatrix44f *dst, const igMatrix44f *src) {
    func_001D9F90(dst, src);
    return dst;
}

/* Calls func_001DBAC0 with its two arguments swapped (a quaternion to matrix conversion, by its
 * proposed name). */
void func_002A8D60(s32 m, s32 q) {
    func_001DBAC0(q, m);
}

void math_sin_deg(f32 degrees) {
    func_001DA850(0.017453292f * degrees);
}

void math_cos_deg(f32 degrees) {
    func_001DA430(0.017453292f * degrees);
}

igVec3f *vec3_set(igVec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

/* Returns its argument (an inline constructor left out of line). */
void *func_002A8DD0(void *object) {
    return object;
}

igVec4f *vec4_set(igVec4f *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
    return v;
}

/* Returns the window g_window (the scene constructor asks for it). */
s32 app_get_window(void) {
    return g_window;
}

/* Returns D_004864E0, the object app_init gets from the window (the scene constructor asks for
 * it). */
s32 func_002A8E10(void) {
    return D_004864E0;
}

/* Returns the quit flag g_app_quit; main's loop runs until it is set. */
u8 app_quit_requested(void) {
    return g_app_quit;
}

/* Sets the quit flag g_app_quit. */
void app_request_quit(void) {
    g_app_quit = 1;
}

/* Calls the interface manager's virtual at 0x54 and returns its result; main calls
 * app_request_quit when it reports the end. */
s32 func_002A8E40(void) {
    return g_interface_mgr->unk54();
}

/* Sets up a trackball: clears the press state, stores the size and starts the rotation at the
 * identity; returns the trackball. */
extern "C" Trackball *trackball_init(Trackball *cursor, s32 x, s32 y) {
    f32 zero = 0.0f;

    cursor->pressX = 0;
    cursor->pressY = 0;
    cursor->curX = 0;
    cursor->curY = 0;
    cursor->pressed = 0;
    cursor->moved = 0;
    cursor->x = x;
    cursor->y = y;
    trackball_rotation(cursor, cursor->rot, zero, zero, zero, zero);
    return cursor;
}

/* Stores the trackball's width and height. */
void trackball_set_size(Trackball *cursor, s32 x, s32 y) {
    cursor->x = x;
    cursor->y = y;
}

/* Trackball press: the press and current positions, pressed flag set. */
void trackball_press(Trackball *cursor, s32 x, s32 y) {
    cursor->pressX = cursor->curX = x;
    cursor->pressY = cursor->curY = y;
    cursor->pressed = 1;
}

/* Trackball move: the current position. */
void trackball_move(Trackball *cursor, s32 x, s32 y) {
    cursor->curX = x;
    cursor->curY = y;
}

/* Trackball release: clears the pressed flag. */
void trackball_release(Trackball *cursor, s32 x, s32 y) {
    cursor->curX = x;
    cursor->curY = y;
    cursor->pressed = 0;
    cursor->moved = 0;
}

/* SGI trackball(): the rotation quaternion between two points on a virtual sphere of radius 0.8
 * (handbook 3.4). */
extern "C" void trackball_rotation(Trackball *cursor, f32 *q, f32 p1x, f32 p1y, f32 p2x, f32 p2y) {
    f32 a[3];
    f32 z1, z2, dx, dy, dz, len, t;
    if (p1x == p2x && p1y == p2y) {
        q[0] = 0.0f;
        q[1] = 0.0f;
        q[2] = 0.0f;
        q[3] = 1.0f;
        return;
    }
    z1 = trackball_project_to_sphere(cursor, 0.8f, p1x, p1y);
    z2 = trackball_project_to_sphere(cursor, 0.8f, p2x, p2y);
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
    trackball_axis_to_quat(cursor, 2.0f * (f32)asin(t), a, q);
}

/* SGI axis_to_quat: normalises the axis in place and writes the quaternion for angle phi. */
extern "C" void trackball_axis_to_quat(Trackball *cursor, f32 phi, f32 *axis, f32 *q) {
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
extern "C" f32 trackball_project_to_sphere(Trackball *cursor, f32 r, f32 x, f32 y) {
    f32 d = sqrt(x * x + y * y);
    if (d < 0.70710677f * r) {
        return sqrt(r * r - d * d);
    } else {
        f32 t = r / 1.4142135f;
        return t * t / d;
    }
}

/* SGI add_quats: out = p * q, renormalised through trackball_normalize_quat every 98th call. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", trackball_add_quats);

/* Misses on multiply-add selection and the FPU hazard padding (docs/hard-functions.md). */
/* Divides each component of v by v's squared length. */
void trackball_normalize_quat(void *, igVec4f *v) {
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
extern "C" void trackball_add_quats(Trackball *cursor, f32 *a, f32 *b, f32 *out);

/* The trackball rotation: while pressed, turns the move since the last call into the drag
 * rotation (trackball_rotation, positions scaled to -1..1 of the size at 0x00/0x04) and composes it
 * into rot (trackball_add_quats); copies rot to out. */
extern "C" f32 *trackball_update(Trackball *cursor, f32 *out) {
    if (cursor->pressed) {
        if (cursor->curX != cursor->pressX || cursor->curY != cursor->pressY) {
            f32 w = cursor->x;
            f32 h = cursor->y;

            trackball_rotation(cursor, cursor->drag, -(2.0f * (cursor->x - cursor->pressX) / w - 1.0f),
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
        trackball_add_quats(cursor, cursor->drag, cursor->rot, cursor->rot);
    }
    out[0] = cursor->rot[0];
    out[1] = cursor->rot[1];
    out[2] = cursor->rot[2];
    out[3] = cursor->rot[3];
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", trackball_update);
#endif

extern "C" {
void __ct__5SceneFv(Scene *scene);
void *__ct__6FogSetFv(void *fog);
void image2d_bank_create(void);
void battle_mgr_create(void);
void anim2d_mgr_create(void);
void effect_list_clear(void *list);
extern s32 D_004933A0;
extern void *g_fog_set;
extern void *g_effect_list;
}

/* Creates the game's systems at start-up (game_init): the scene g_scene, the 2D layer, the
 * battle manager, game_objects_create's objects, the fog set g_fog_set and g_effect_list.
 * The scene's `new` is written out: Scene's constructor, then the loops over its eight lights'
 * four colours (whose constructor is empty) and the two sprite pointers cleared. Returns 0. */
extern "C" s32 game_systems_create(void) {
    Scene *scene;
    SceneLight *light;
    ColorRGBA *end;
    ColorRGBA *color;
    void *fog;
    void *list;

    scene = (Scene *)operator_new(sizeof(Scene));
    if (scene != NULL) {
        __ct__5SceneFv(scene);
        light = scene->lights.lights;
        do {
            color = light->colors;
            end = light->colors + 4;
            do {
                /* compiled out: the colours' empty constructor (the loops are kept) */
                color++;
            } while (color != end);
            light++;
        } while (light != scene->lights.lights + 8);
        scene->sprite185E0 = NULL;
        scene->overlay = NULL;
    }
    g_scene = scene;
    D_004933A0 = 0;
    scene_lights_reset();
    layer2d_create();
    image2d_bank_create();
    battle_mgr_create();
    game_objects_create();
    anim2d_mgr_create();
    fog = operator_new(0x28);
    if (fog != NULL) {
        fog = __ct__6FogSetFv(fog);
    }
    g_fog_set = fog;
    list = operator_new(0x44);
    if (list != NULL) {
        effect_list_clear(list);
    }
    g_effect_list = list;
    return 0;
}

extern "C" {
void __dt__6FogSetFv(void *fog, s32 flags);
void __dt__5SceneFv(void *scene, s32 flags);
s32 layer2d_model_release_pending(void *layer);
}

/* Deletes the scene, the stage objects (game_objects_delete), the fog set and g_effect_list;
 * scene_objects_create makes them again. First it clears the scene context's vertex, strip
 * length and index arrays. Returns 1 (and keeps the scene) while the 2D layer still has a model
 * release pending, else 0. The scene's delete is written out: scene_sprite_delete drops its first
 * sprite object, then UnkScene's destructor and operator delete. */
extern "C" s32 scene_objects_delete(void) {
    igVisualContext *context = g_scene->context;
    Scene *scene;

    context->setVertexArray(NULL);
    context->setStripLengthArray(NULL);
    context->setIndexArray(NULL);
    if (g_fog_set != NULL) {
        __dt__6FogSetFv(g_fog_set, 1);
        g_fog_set = NULL;
    }
    if (g_effect_list != NULL) {
        ig_free(g_effect_list);
        g_effect_list = NULL;
    }
    game_objects_delete();
    if (g_scene != NULL) {
        if (g_layer2d != NULL && layer2d_model_release_pending(g_layer2d)) {
            return 1;
        }
        scene = g_scene;
        if (scene != NULL) {
            scene_sprite_delete(scene, 0);
            __dt__5SceneFv(scene, 0);
            ig_free(scene);
        }
        g_scene = NULL;
    }
    return 0;
}

extern "C" {
void light_set_color(s32 index, ColorRGBA *color, s32 time, s32 packed);
}

/* Makes the scene, the stage objects, the fog set and g_effect_list again after scene_objects_delete. */
extern "C" void scene_objects_create(void) {
    Scene *scene;
    SceneLight *light;
    ColorRGBA *end;
    ColorRGBA *color;
    void *fog;
    void *list;

    scene = (Scene *)operator_new(sizeof(Scene));
    if (scene != NULL) {
        __ct__5SceneFv(scene);
        light = scene->lights.lights;
        do {
            color = light->colors;
            end = light->colors + 4;
            do {
                /* compiled out: the colours' empty constructor (the loops are kept) */
                color++;
            } while (color != end);
            light++;
        } while (light != scene->lights.lights + 8);
        scene->sprite185E0 = NULL;
        scene->overlay = NULL;
    }
    g_scene = scene;
    scene_lights_reset();
    game_objects_create();
    fog = operator_new(0x28);
    if (fog != NULL) {
        fog = __ct__6FogSetFv(fog);
    }
    g_fog_set = fog;
    list = operator_new(0x44);
    if (list != NULL) {
        effect_list_clear(list);
    }
    g_effect_list = list;
}

/* Misses: the game keeps the flag word's address in a register for the first update
 * (docs/hard-functions.md). */
#ifdef NON_MATCHING

/* Starts a fade of the full-screen light 7 (script op 0x4162D0_0): clears the low byte of the
 * scene's fade flags at 0x18474 and sets bit `bit`, then by the first flag set among bits 1, 0,
 * 3 and 2 fades light 7 over `time` frames: bit 1 to its own colour 0 with alpha 0; bit 0 to
 * alpha 0x80 from black at its alpha; bit 3 to alpha 0 from white at 0x80; bit 2 to white at
 * 0x80; bits 0 and 3 first set the start colour at once (time 0). */
extern "C" void scene_light_fade(u8 bit, u16 time) {
    SceneLight *light = &g_scene->lights.lights[7];
    ColorRGBA color;
    u32 flags;

    g_scene->fadeFlags &= ~0xFF;
    g_scene->fadeFlags |= 1 << bit;
    flags = g_scene->fadeFlags;
    if (flags & 0x1F) {
        if (flags & 2) {
            memcpy(&color, &light->colors[0], sizeof(ColorRGBA));
            color.a = 0;
        } else if (flags & 1) {
            color.r = 0;
            color.g = 0;
            color.b = 0;
            color.a = light->colors[0].a;
            light_set_color(7, &color, 0, 0);
            color.a = 0x80;
        } else if (flags & 8) {
            color.r = 0xFF;
            color.g = 0xFF;
            color.b = 0xFF;
            color.a = 0x80;
            light_set_color(7, &color, 0, 0);
            color.a = 0;
        } else if (flags & 4) {
            color.r = 0xFF;
            color.g = 0xFF;
            color.b = 0xFF;
            color.a = 0x80;
        }
        light_set_color(7, &color, time, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", scene_light_fade);
#endif

/* True when no light colour animation runs: bit 16 of the light set's flags (0x185D8), which
 * light_set_color and light_set_colors set when they start one and scene_lights_update clears once
 * no animation is left on the set. */
extern "C" bool scene_lights_anim_done(void) {
    return !(g_scene->lights.flags & 0x10000);
}

#ifdef NON_MATCHING
extern "C" {
extern void *g_anim2d;
extern void *g_camera_nodes;
extern void *g_fog_set;
extern void *g_stage;
extern void *g_image2d_bank;
extern void *g_battle_mgr;
void anim2d_mgr_update(void *p);
void camera_nodes_update(void *p);
void fogset_apply(void *p);
void stage_update(void *p);
void image2d_bank_update(void *p);
void battle_mgr_update(void *p);
void layer2d_texts_update(void);
void layer2d_update(void *p);
}

/* The per-frame updates of the systems that exist, then clears the low byte of fadeFlags when it
 * has bits other than 0x20, flags bit 16 is clear (scene_lights_anim_done) and unk185BF is 0. */
extern "C" void game_systems_update(void) {
    if (g_anim2d != NULL) {
        anim2d_mgr_update(g_anim2d);
    }
    if (g_camera_nodes != NULL) {
        camera_nodes_update(g_camera_nodes);
    }
    if (g_fog_set != NULL) {
        fogset_apply(g_fog_set);
    }
    if (g_stage != NULL) {
        stage_update(g_stage);
    }
    if (g_image2d_bank != NULL) {
        image2d_bank_update(g_image2d_bank);
    }
    if (g_battle_mgr != NULL) {
        battle_mgr_update(g_battle_mgr);
    }
    layer2d_texts_update();
    if (g_layer2d != NULL) {
        layer2d_update(g_layer2d);
    }
    scene_lights_update();
    {
        u32 *bits = &g_scene->fadeFlags;

        if (*bits & 0xDF) {
            SceneLightSet *sub = &g_scene->lights;

            if (!(sub->flags & 0x10000) && sub->lights[7].colors[0].a == 0) {
                *bits &= ~0xFF;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", game_systems_update);
#endif

#ifdef NON_MATCHING
/* The attribute set attr_set_cull_to_display_list takes (Scene.attrSets[i], an igAttrSet): its child list at 0x1C, whose count is read. */
typedef struct UnkCountList2A {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
} UnkCountList2A;

typedef struct UnkListNode2A {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ UnkCountList2A *list;
} UnkListNode2A;

extern "C" {
void func_00207860(igCommonTraversal *traversal, const igMatrix44f *viewMat);
igNode *stage_lights_attach_node(void *set, void *child);
s32 stage_lights_detach_node(void *set, void *child);
igNode *fogset_attach_node(void *ref, igNode *node);
s32 fogset_detach_node(void *ref, igNode *node);
}

/* Turns one of the scene's attribute sets into display lists: when the set has children, runs its
 * cull traversal (with the view matrix) over the set hung under the light set and the fog
 * (stage_lights_attach_node, fogset_attach_node), appends the display list the traversal gives to
 * *out's contents, or makes it *out, then takes the set out from under them again.
 * game_draw_frame calls it for sets 0-9 and for set 10, each when its bit of unkF4 is set, with
 * attrSets[i] and attrs[i] and one display list for the frame. */
extern "C" void attr_set_cull_to_display_list(void *unused, UnkListNode2A *node, igCommonTraversal *traversal,
                              const igMatrix44f *viewMat, igDisplayListAttr **out) {
    igNode *root;
    igDisplayListAttr *list;

    if ((node->list != NULL ? node->list->count : 0) != 0) {
        func_00207860(traversal, viewMat);
        traversal->_nodeSelectProcEnabled = false;
        root = fogset_attach_node(g_fog_set, stage_lights_attach_node(g_light_set, node));
        traversal->reset();
        traversal->apply(root);
        list = traversal->createOutput();
        if (*out != NULL) {
            (*out)->_contents->append(list);
        } else {
            *out = list;
        }
        fogset_detach_node(g_fog_set, root);
        stage_lights_detach_node(g_light_set, node);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", attr_set_cull_to_display_list);
#endif

/* Main's per-frame draw, called after game_frame in main's loop.
 * - Scene setup: scene_rebuild_traversals, scene_apply_frame_state, the stage's first draw pass
 *   (stage_entries_apply_tint) and stage_lights_build_scene.
 * - The 2D and light passes: image2d_bank_draw_quads, scene_draw_light_lists, the g_anim2d and
 *   g_layer2d draws, image2d_bank_queue_draw and scene_lights_draw, then scene_draw_object_lists.
 * - The view step (view_input_update), then the camera nodes (camera_nodes_select, their projections,
 *   points and screen offsets) with the stage's other passes (stage_entries_apply_colors, stage_entries_request_anim,
 *   attr_set_cull_to_display_list), stage_lights_enable_layer, scene_load_matrices and effect_list_update. The
 *   order inside the camera-node part is not read in detail. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", game_draw_frame);

extern "C" {
void layer2d_step_model_phases(void *mgr);
}
/* Redraws the scene's commands for one light (every light for -1) when that light is on,
 * then puts the visual context's states back. */
extern "C" void scene_draw_light_pass(Scene *scene, s32 light) {
    igMatrix44f matrix;

    if (light == -1 || ((1 << light) & scene->lightMask)) {
        scene_apply_frame_state(scene);
        if (light == -1) {
            scene->context->clear(2);
        }
        scene_load_matrices(scene);
        g_scene->context->setClippingEnable(false);
        scene_draw_light_lists(scene, light);
        if (g_layer2d != NULL) {
            layer2d_step_model_phases(g_layer2d);
        }
        scene_set_blend_mode(g_scene, 0);
        g_scene->context->setTexEnable(0, false);
        g_scene->context->setBlendSrcMode(4);
        g_scene->context->setBlendDestMode(5);
        g_scene->context->setDepthTestEnable(true);
        g_scene->context->setClippingEnable(true);
    }
}

/* pads_hold_controllers keeps g_controller_mgr in D_00486808. */
extern igObject *g_controller_mgr;
extern igObject *D_00486808;

/* Makes one of the scene's two sprite objects at 0x185DC/0x185E0 (deleting the old one with
 * scene_sprite_delete) and sets its size. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", scene_sprite_create);

/* Misses: the game loads the pointer through a computed field address (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Deletes one of the two objects at 0x185DC/0x185E0 (`delete p; p = NULL;` written out with
 * the deleting destructor's call). */
void scene_sprite_delete(Scene *big, s32 which) {
    if (which == 0) {
        if (big->overlay != NULL) {
            sprite_delete(big->overlay, 1);
        }
        big->overlay = NULL;
    } else {
        if (big->sprite185E0 != NULL) {
            sprite_delete(big->sprite185E0, 1);
        }
        big->sprite185E0 = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", scene_sprite_delete);
#endif

/* Asks for vibration: motor `index` of a pad record runs at strength `value` until the clock
 * D_00493380 plus `delay`, when the vibration setting (g_settings bit 2) is on. */
extern "C" void pad_vibrate(Pad *obj, s32 index, s64 delay, s32 value) {
    if (g_settings.bit2) {
        obj->slots[index].time = D_00493380 + delay;
        obj->slots[index].value = value;
    }
}

/* Called each frame and by script_op_scene_rebuild with the two pad records g_pads and D_004866A8;
 * its role is not worked out. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA810);

/* Holds g_controller_mgr in D_00486808 (the inlined smart pointer assignment) and sets flag 6 of
 * g_pads (pads_set_flags). */
extern "C" void pads_hold_controllers(Pads *pads, igObject *controllers) {
    igObject *object = g_controller_mgr;
    igObject *old;

    if (object != NULL) {
        object->_refCount++;
    }
    old = D_00486808;
    if (old != NULL) {
        old->_refCount--;
        if ((old->_refCount & 0x7FFFFF) == 0) {
            ig_object_release(old);
        }
    }
    D_00486808 = object;
    pads_set_flags(&g_pads, 6, 1);
}

/* Sets the bit of every entry of D_00415130 equal to key in both masks of g_pads. */
void pad_key_down(s32 bit, s32 key) {
    Pad *obj = &g_pads.pads[0];
    s32 i;
    for (i = 0; i < 16; i++) {
        if (key == D_00415130[i]) {
            bit = (u16)(1 << i);
            obj->unk118 |= bit;
            obj->unk116 |= bit;
        }
    }
}

/* Clears the bit of every entry of D_00415130 equal to key in both masks of g_pads. */
void pad_key_up(s32 mask, s32 key) {
    Pad *obj = &g_pads.pads[0];
    s32 i;
    for (i = 0; i < 16; i++) {
        if (key == D_00415130[i]) {
            mask = (u16)~(1 << i);
            obj->unk118 &= mask;
            obj->unk116 &= mask;
        }
    }
}

/* The interface manager's stick callback (stored at 0x24 by app_init): after app_on_stick it turns
 * the stick's two floats (-1 to 1) into pad bytes 0-255 centred on 0x80 and stores them in the
 * record of the controller's pad (g_pads, index from the controller's slot 0x78) at 0x134/0x135
 * for stick 0 or 0x136/0x137 for the other. With bit 3 of the Pads flags (D_00486804) the mapping
 * is straight; without it a dead zone of 64 around the centre is cut out and the rest doubled.
 * The vertical axis is inverted. */
#ifdef NON_MATCHING
extern "C" void pads_store_stick(s32 ctx, UnkSlotOwner *device, u16 stick, f32 x, f32 y) {
    Pad *pad;
    s32 px;
    s32 py;

    app_on_stick(ctx, (UnkStickDevice *)device, stick, x, y);
    pad = &g_pads.pads[device->unk78()];
    if (g_pads.flags & 8) {
        px = 128.0f * (1.0f + x);
        py = 128.0f * (1.0f - y);
    } else {
        px = 128.0f * x;
        py = -128.0f * y;
        if (px < -64) {
            px = (px + 64) * 128 / 64;
        } else if (px > 64) {
            px = (px - 64) * 128 / 64;
        } else {
            px = 0;
        }
        if (py < -64) {
            py = (py + 64) * 128 / 64;
        } else if (py > 64) {
            py = (py - 64) * 128 / 64;
        } else {
            py = 0;
        }
        px += 128;
        py += 128;
    }
    if (px < 0) {
        px = 0;
    }
    if (py < 0) {
        py = 0;
    }
    if (px > 255) {
        px = 255;
    }
    if (py > 255) {
        py = 255;
    }
    if (stick == 0) {
        pad->sticks[0][0] = px;
        pad->sticks[0][1] = py;
    } else {
        pad->sticks[1][0] = px;
        pad->sticks[1][1] = py;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", pads_store_stick);
#endif

#ifdef NON_MATCHING
/* Sets bit (below 16) in the unk110 mask of obj's g_pads entry. */
extern "C" void pad_on_button_down(void *ctx, UnkSlotOwner *obj, s32 bit) {
    if (bit < 16) {
        Pad *entry = &g_pads.pads[obj->unk78()];
        entry->unk110 |= (1 << bit) & 0xFFFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", pad_on_button_down);
#endif

#ifdef NON_MATCHING
/* Clears bit (below 16) in the unk110 mask of obj's g_pads entry. */
extern "C" void pad_on_button_up(void *ctx, UnkSlotOwner *obj, s32 bit) {
    if (bit < 16) {
        Pad *entry = &g_pads.pads[obj->unk78()];
        entry->unk110 &= ~(1 << bit) & 0xFFFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", pad_on_button_up);
#endif

/* Per-frame pad update (game_frame): reads each igPsx2Controller's analog and lock state and
 * runs the vibration motors (setActuator) until the times pad_vibrate stored. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", pads_update);

/* Stores the halfword at 0x2B0 of the pads object and returns the old value. */
u16 func_002AB2D0(Pads *obj, u16 value) {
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
u32 pads_set_flags(Pads *obj, u32 mask, s32 mode) {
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

/* Points g_pad at the pad slot the caller's mode (`value` & 0x1F) asks for and returns it; game
 * flag 0x445 picks the two-pad cases.
 * - 0 slot 0, 1 slot 1; other modes, and the listed ones when 0x445 does not match, slot 0.
 * - 16: with flag 0x445 at 2, the slot of the player whose turn it is (g_battle_player), which it
 *   also stores in D_00486988; else slot 0. 17: with 0x445 at 2, the other player's slot.
 * - 18: with 0x445 at 2, the slot at D_00486830, given both slots' words 0x100 and 0x102 or-ed
 *   together; else slot 0.
 * - 19: with 0x445 at 3 slot 1, at 2 slot 0, each also given bit 0x2000 of the other slot's words
 *   0x100, 0x102 and 0x104. 20: slot 1 with 0x445 at 3, else slot 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", pad_select);

/* The deleting destructor: the reference at 0x2B8's inline destructor, then the block. */
extern "C" Pads *func_002AB710(Pads *obj, s32 flags) {
    if (obj != NULL) {
        obj->ref.~igRef();
        if ((s16)flags > 0) {
            ig_free(obj);
        }
    }
    return obj;
}
