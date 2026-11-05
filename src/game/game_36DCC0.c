#include "common.h"
#include <string.h>

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkCam UnkCam;

/* A camera state handler: called with the camera, returns 5 (0 for func_0036DEF0). */
typedef s32 (*UnkCamHandler)(UnkCam *cam);

typedef struct UnkVec3 {
    f32 x, y, z;
} UnkVec3;

typedef struct UnkVec4 {
    f32 x, y, z, w;
} UnkVec4;

/* The camera object at D_004877F8 (docs/game-engine.md, "Camera states"). */
struct UnkCam {
    /* 0x000 */ char pad000[0x74];
    /* 0x074 */ UnkVec3 pos;
    /* 0x080 */ char pad080[4];
    /* 0x084 */ f32 unk84;
    /* 0x088 */ char pad088[0xC0];
    /* 0x148 */ s32 mode;
    /* 0x14C */ char pad14C[0x24];
    /* 0x170 */ UnkCamHandler handler;
    /* 0x174 */ char pad174[0x14C];
    /* 0x2C0 */ union {
        u8 index;
        f32 value;
    } unk2C0;
};

/* The object at D_004877F0: a 16-bit index at 0x18 into the table D_005033B0. */
typedef struct UnkCamOwner {
    /* 0x00 */ char pad00[0x18];
    /* 0x18 */ u16 index;
} UnkCamOwner;

/* A record of 0x58 bytes at the start of the D_004869B0 object. */
typedef struct UnkStageRecord {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ s32 unk04;
    /* 0x08 */ char pad08[0x50];
} UnkStageRecord;

typedef struct UnkStage {
    /* 0x0000 */ UnkStageRecord records[320];
    /* 0x6E00 */ void *entries[256];
} UnkStage;

typedef struct UnkCamSlot {
    s32 id;
    s32 unk04;
} UnkCamSlot;

/* An entry of the static array D_005033B0 (6 entries of 0x118 bytes; the static initialiser
 * builds them through func_0036EAF0). */
typedef struct UnkCamEntry {
    /* 0x000 */ s32 unk000;
    /* 0x004 */ s32 unk004;
    /* 0x008 */ UnkCamSlot slots[17];
    /* 0x090 */ s64 time;
    /* 0x098 */ char pad098[0x80];
} UnkCamEntry;

typedef struct UnkNode UnkNode;

/* The vtable of the Alchemy node func_0036E510 looks up (MWCC's 8-byte header, then the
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

/* A 0x40-byte matrix of the Alchemy math library. */
typedef struct UnkMatrix {
    f32 m[16];
} UnkMatrix;

extern "C" {

extern UnkCamOwner *D_004877F0;
extern UnkCam *D_004877F8;
extern u16 D_00486650;
extern UnkVec3 D_004FE940;
extern u8 D_004FE96A;
extern UnkVec3 D_004FE9C0;
extern UnkStage *D_004869B0;
extern void *D_00473568;
extern UnkCamEntry D_005033B0[6];

s32 func_00160B00(void *object, void *meta);
void func_003170D0(s32 arg0, void *meta, s32 (*callback)(void *, void **), void **out);

UnkVec4 *func_002B0730(UnkCam *cam);
s32 func_002B4AB0(UnkCamOwner *owner, s32 index);
void func_002B3100(UnkCam *cam, s32 value);

void func_0036DCC0(s32 mode, u8 index);
s32 func_0036DEF0(UnkCam *cam);
s32 func_0036DF30(UnkCam *cam);
s32 func_0036DF40(UnkCam *cam);
s32 func_0036DF50(UnkCam *cam);
s32 func_0036DF60(UnkCam *cam);
s32 func_0036E010(UnkCam *cam);
s32 func_0036E0B0(UnkCam *cam);
s32 func_0036E0C0(UnkCam *cam);
s32 func_0036E100(UnkCam *cam);
s32 func_0036E140(UnkCam *cam);
s32 func_0036E150(UnkCam *cam);
s32 func_0036E500(void *object, void **out);
void *func_0036EA00(s32 index);
UnkCamEntry *func_0036EAF0(UnkCamEntry *entry);
void func_0036E510(s32 slot, UnkVec3 *pos, UnkVec3 *target, UnkVec3 *angles);

extern UnkMatrix D_004FE090;

void func_001D9A20(UnkMatrix *m);
void func_001D9B90(UnkMatrix *out, UnkMatrix *a, UnkMatrix *b);
void func_001D9F90(UnkMatrix *out, UnkMatrix *in);
void func_001DA0D0(UnkMatrix *m, UnkVec3 *out);
void func_001DD370(UnkVec3 *out, UnkMatrix *a, UnkMatrix *b);
void func_002AFDA0(void *entry, UnkMatrix *out);
void func_00312240(UnkVec3 *out, UnkVec3 *in);
UnkNode *func_003175F0(s32 list, const char *name);
void func_00317CB0(UnkMatrix *out, UnkNode *node, s32 time);

}

#ifdef NON_MATCHING
/* Sets the camera's mode (0-5) or its state handler (6 and up). */
void func_0036DCC0(s32 mode, u8 index) {
    switch (mode) {
    case 0:
        D_004877F8->mode = 0;
        D_004877F8->handler = NULL;
        break;
    case 1:
        D_004877F8->mode = 1;
        D_004877F8->handler = NULL;
        break;
    case 2:
        D_004877F8->mode = 2;
        D_004877F8->handler = NULL;
        break;
    case 3:
        D_004877F8->mode = 3;
        D_004877F8->handler = NULL;
        break;
    case 4:
        D_004877F8->mode = 4;
        D_004877F8->handler = NULL;
        break;
    case 5:
        D_004877F8->mode = 5;
        D_004877F8->handler = NULL;
        break;
    case 6:
        D_004877F8->unk2C0.index = index;
        D_004877F8->handler = func_0036DEF0;
        break;
    case 7:
        D_004877F8->handler = func_0036DF30;
        break;
    case 8:
        D_004877F8->handler = func_0036DF40;
        break;
    case 9:
        D_004877F8->unk2C0.index = index;
        D_004877F8->handler = func_0036DF50;
        break;
    case 10:
        D_004877F8->unk2C0.index = index;
        D_004877F8->handler = func_0036DF50;
        break;
    case 11:
    case 12:
        D_004877F8->handler = func_0036DF60;
        break;
    case 13:
        D_004877F8->handler = func_0036E0B0;
        break;
    case 14:
        D_004877F8->handler = func_0036E0C0;
        break;
    case 15:
        D_004877F8->handler = func_0036E100;
        break;
    case 16:
        D_004877F8->handler = func_0036E140;
        break;
    case 17:
        D_004877F8->handler = func_0036E150;
        break;
    case 23:
    case 24:
        D_004877F8->handler = func_0036E010;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", func_0036DCC0);
#endif

s32 func_0036DEF0(UnkCam *cam) {
    func_002B3100(cam, func_002B4AB0(D_004877F0, cam->unk2C0.index));
    return 0;
}

s32 func_0036DF30(UnkCam *cam) {
    return 0;
}

s32 func_0036DF40(UnkCam *cam) {
    return 0;
}

s32 func_0036DF50(UnkCam *cam) {
    return 5;
}

/* Moves the camera position towards D_004FE940 while bit 0 or 2 of D_004FE96A is set. */
#ifdef NON_MATCHING
s32 func_0036DF60(UnkCam *cam) {
    if (D_004FE96A & 5) {
        UnkVec3 *pos = &cam->pos;
        pos->x += 60.0f * ((D_004FE940.x - pos->x) / 4.0f) / 30.0f;
        pos->y += 60.0f * ((D_004FE940.y - pos->y) / 32.0f) / 30.0f;
        pos->z += 60.0f * ((D_004FE940.z - pos->z) / 4.0f) / 30.0f;
    }
    return 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", func_0036DF60);
#endif

/* Moves the camera position towards D_004FE9C0. */
#ifdef NON_MATCHING
s32 func_0036E010(UnkCam *cam) {
    cam->pos.x += 60.0f * ((D_004FE9C0.x - cam->pos.x) / 4.0f) / 30.0f;
    cam->pos.y += 60.0f * ((D_004FE9C0.y - cam->pos.y) / 32.0f) / 30.0f;
    cam->pos.z += 60.0f * ((D_004FE9C0.z - cam->pos.z) / 4.0f) / 30.0f;
    return 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", func_0036E010);
#endif

s32 func_0036E0B0(UnkCam *cam) {
    return 5;
}

s32 func_0036E0C0(UnkCam *cam) {
    if (cam->unk2C0.value == 0.0f) {
        func_0036DCC0(11, 0);
    }
    return 5;
}

s32 func_0036E100(UnkCam *cam) {
    if (cam->unk2C0.value == 0.0f) {
        func_0036DCC0(12, 0);
    }
    return 5;
}

s32 func_0036E140(UnkCam *cam) {
    return 5;
}

/* Debug camera: R1/R2 change the value at 0x84, triangle/circle, cross/square and L1/L2 move
 * the position, the d-pad turns the camera; both angles are kept in [-pi, pi]. */
#ifdef NON_MATCHING
s32 func_0036E150(UnkCam *cam) {
    if (D_00486650 & 0x800) {
        cam->unk84 -= 1.0f;
    } else if (D_00486650 & 0x200) {
        cam->unk84 += 1.0f;
    }
    if (D_00486650 & 0x1000) {
        cam->pos.z += 1.0f;
    } else if (D_00486650 & 0x2000) {
        cam->pos.z -= 1.0f;
    }
    if (D_00486650 & 0x4000) {
        cam->pos.x += 1.0f;
    } else if (D_00486650 & 0x8000) {
        cam->pos.x -= 1.0f;
    }
    if (D_00486650 & 0x400) {
        cam->pos.y += 1.0f;
    } else if (D_00486650 & 0x100) {
        cam->pos.y -= 1.0f;
    }
    if (D_00486650 & 0x10) {
        func_002B0730(cam)->x += 0.1f;
    } else if (D_00486650 & 0x40) {
        func_002B0730(cam)->x -= 0.1f;
    }
    while (func_002B0730(cam)->x < -3.141592f) {
        func_002B0730(cam)->x += 6.283184f;
    }
    while (func_002B0730(cam)->x > 3.141592f) {
        func_002B0730(cam)->x -= 6.283184f;
    }
    if (D_00486650 & 0x20) {
        func_002B0730(cam)->y += 0.1f;
    } else if (D_00486650 & 0x80) {
        func_002B0730(cam)->y -= 0.1f;
    }
    while (func_002B0730(cam)->y < -3.141592f) {
        func_002B0730(cam)->y += 6.283184f;
    }
    while (func_002B0730(cam)->y > 3.141592f) {
        func_002B0730(cam)->y -= 6.283184f;
    }
    return 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", func_0036E150);
#endif

/* Search callback: stores the object found. */
s32 func_0036E500(void *object, void **out) {
    *out = object;
    return 0;
}

#ifdef NON_MATCHING
/* Finds the record of camera slot `slot`, its "<name>.Target" node (or its first child's
 * "<name>_aim" node), and writes the target's and the record's positions at the entry's time
 * (relative to the stage entry in camera byte 0x2C0 unless it is 0xFF) to `pos` and `target`;
 * `angles` gets the look angles, y turned by pi and kept in [-pi, pi]. */
void func_0036E510(s32 slot, UnkVec3 *pos, UnkVec3 *target, UnkVec3 *angles) {
    UnkNode *found = NULL;
    char name[0x100];
    UnkMatrix m;
    UnkMatrix rel0;
    UnkMatrix rel1;
    UnkMatrix anim0;
    UnkMatrix anim1;
    UnkVec3 v;
    s32 id = D_005033B0[D_004877F0->index].slots[slot].id;
    UnkStageRecord *rec;
    UnkNode *node;
    UnkNode *child;
    const char *s;
    char *p;
    u8 index;
    void *entry;

    if (id == -1) {
        return;
    }
    rec = &D_004869B0->records[id];
    func_003170D0(rec->unk04, D_00473568, func_0036E500, (void **)&found);
    if (found == NULL) {
        return;
    }
    memset(name, 0, sizeof(name));
    s = found->name != NULL ? found->name : "";
    memcpy(name, s, strlen(s));
    p = name + strlen(name);
    memcpy(p, ".Target", strlen(".Target"));
    node = func_003175F0(rec->unk04, name);
    if (node == NULL) {
        child = found->vtbl->getChild(found, 0);
        memset(name, 0, sizeof(name));
        s = child->name != NULL ? child->name : "";
        memcpy(name, s, strlen(s));
        p = name + strlen(name);
        memcpy(p, "_aim", strlen("_aim"));
        node = func_003175F0(rec->unk04, name);
    }
    if (node == NULL) {
        return;
    }
    func_001D9A20(&m);
    index = D_004877F8->unk2C0.index;
    func_00317CB0(&anim0, node,
                  (f32)(D_005033B0[D_004877F0->index].time * 3 / 12500) / 4000.0f);
    func_001D9F90(&m, &anim0);
    if (index != 0xFF) {
        entry = D_004869B0->entries[index];
        func_001D9A20(&rel0);
        func_002AFDA0(entry, &rel0);
        func_001D9B90(&m, &m, &rel0);
    }
    func_001DA0D0(&m, &v);
    pos->x = v.x;
    pos->y = v.y;
    pos->z = v.z;
    func_00317CB0(&anim1, found,
                  (f32)(D_005033B0[D_004877F0->index].time * 3 / 12500) / 4000.0f);
    func_001D9F90(&m, &anim1);
    if (index != 0xFF) {
        entry = D_004869B0->entries[index];
        func_001D9A20(&rel1);
        func_002AFDA0(entry, &rel1);
        func_001D9B90(&m, &m, &rel1);
    }
    func_001DA0D0(&m, &v);
    target->x = v.x;
    target->y = v.y;
    target->z = v.z;
    func_001DD370(angles, &D_004FE090, &m);
    func_00312240(angles, angles);
    angles->y += 3.141592f;
    while (angles->y < -3.141592f) {
        angles->y += 6.283184f;
    }
    while (!(angles->y <= 3.141592f)) {
        angles->y -= 6.283184f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", func_0036E510);
#endif

#ifdef NON_MATCHING
void *func_0036EA00(s32 index) {
    void *found = NULL;
    s32 id = D_005033B0[D_004877F0->index].slots[index].id;
    UnkStageRecord *rec;

    if (id == -1) {
        return NULL;
    }
    rec = &D_004869B0->records[id];
    func_003170D0(rec->unk04, D_00473568, func_0036E500, &found);
    if (found != NULL && func_00160B00(found, D_00473568)) {
        return found;
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_36DCC0", func_0036EA00);
#endif

UnkCamEntry *func_0036EAF0(UnkCamEntry *entry) {
    return entry;
}
