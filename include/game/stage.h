#ifndef GAME_STAGE_H
#define GAME_STAGE_H

#include "common.h"
#include "alchemy/igObject.h"
#include "game/actor.h"

/* The stage (D_004869B0, 0x7634 bytes; func_002AB7A0 creates it, game_2AB7A0): 320 clips,
 * 256 stage entries and 256 links, and the scene objects it draws with; the camera nodes
 * (D_004877F0, D_004877F8) and the memory files (D_004869D0). docs/game-structs.md.
 * C++ only, like the game code that includes it. */

/* A transform and the matrix built from it (func_002AFDA0): the start of every stage entry,
 * camera node and battle actor (UnkActor_copyPose). */
typedef struct UnkPose {
    /* 0x00 */ UnkTransform t;
    /* 0x34 */ igMatrix44f m;
} UnkPose;

/* A camera node (0x2D0 bytes; game_2B2C00 animates them, game_36DCC0 runs the camera
 * states on D_004877F8). */
typedef struct UnkCamNode UnkCamNode;

/* A camera state handler: called with the camera, returns 5 (0 for func_0036DEF0). */
typedef s32 (*UnkCamHandler)(UnkCamNode *cam);

struct UnkCamNode {
    /* 0x000 */ UnkPose pose;
    /* 0x074 */ igVec3f pos;
    /* 0x080 */ f32 unk80;
    /* 0x084 */ f32 unk84;
    /* 0x088 */ igMatrix44f projection; /* func_002B3060 */
    /* 0x0C8 */ igMatrix44f matrix; /* game_32B1C0 */
    /* 0x108 */ char pad108[0x40];
    /* 0x148 */ s32 mode;
    /* 0x14C */ u32 flags;
    /* 0x150 */ f32 unk150;
    /* 0x154 */ f32 unk154;
    /* 0x158 */ f32 unk158;
    /* 0x15C */ f32 unk15C;
    /* 0x160 */ f32 unk160;
    /* 0x164 */ f32 unk164;
    /* 0x168 */ f32 unk168;
    /* 0x16C */ f32 unk16C;
    /* 0x170 */ UnkCamHandler handler;
    /* 0x174 */ char pad174[0x14];
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ igVec3f unk190; /* func_002B4710: the offset swings between these two */
    /* 0x19C */ igVec3f unk19C;
    /* 0x1A8 */ f32 unk1A8; /* its timer, stepped down by 2 a frame */
    /* 0x1AC */ char pad1AC[0x88];
    /* 0x234 */ UnkPose saved; /* the opcode func_002BFA10 saves parts of the pose here */
    /* 0x2A8 */ igVec3f savedPos;
    /* 0x2B4 */ f32 savedUnk80;
    /* 0x2B8 */ f32 savedUnk84;
    /* 0x2BC */ char pad2BC[4];
    /* 0x2C0 */ union {
        u8 index;
        u8 indices[2];
        f32 value;
    } unk2C0;
    /* 0x2C4 */ char pad2C4[0xC];
};

/* The camera nodes at D_004877F0 (0x1C bytes; func_002B4960 constructs them, empty and with
 * no current node): six nodes, the current one's number at 0x18 (also the row of
 * D_005033B0 game_36DCC0 reads). func_002B4AB0 returns a node by number, func_002B4AE0
 * replaces one, func_002B4B50 finds one. */
typedef struct UnkCamSlots {
    /* 0x00 */ UnkCamNode *nodes[6];
    /* 0x18 */ u16 current;
    /* 0x1A */ u8 flag : 1;
} UnkCamSlots;

/* A list object: its count at virtual 0x54, an item at 0x58; the entries' object at 0xB4
 * (its word at 0x34 is the list func_00161B00 adds nodes to). */
class UnkObjList : public igObject {
public:
    virtual s32 count();
    virtual void *get(s32 index);
    char pad08[0x24];
    void *unk2C; /* func_002001D0 adds a bone select to it (func_0033ADA0) */
    char pad30[4];
    void *unk34;
};

/* A ring of up to 8 fading copies of a stage entry (func_002AF500). */
typedef struct UnkFadeSlot {
    /* 0x00 */ s32 entry;
    /* 0x04 */ f32 alpha;
} UnkFadeSlot;

typedef struct UnkFader {
    /* 0x00 */ UnkFadeSlot slots[8];
    /* 0x40 */ s32 target;
    /* 0x44 */ char pad44[4];
    /* 0x48 */ s64 interval;
    /* 0x50 */ s64 duration;
    /* 0x58 */ s64 timer;
    /* 0x60 */ u8 on : 1;
    /* 0x64 */ s32 count;
    /* 0x68 */ s32 head;
    /* 0x6C */ s32 tail;
} UnkFader;

/* game_32E630's UnkRefArray: the clip's reference array, with an owner reference. */
typedef struct UnkRefArray {
    /* 0x00 */ void *data;
    /* 0x04 */ s32 count;
    /* 0x08 */ igRef<UnkObjList> owner;
    UnkRefArray();
} UnkRefArray;

/* A clip (game_32E630's UnkClip, 0x58 bytes; func_00332A90 constructs it, func_00332AD0
 * destroys it): only the fields the stage's users read. */
typedef struct UnkStageClip {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ char pad08[0x18];
    /* 0x20 */ u32 flags;
    /* 0x24 */ u32 owner;
    /* 0x28 */ u16 wait;
    /* 0x2A */ char pad2A[0x1E];
    /* 0x48 */ UnkRefArray *refs;
    /* 0x4C */ char pad4C[8];
    /* 0x54 */ void *data;
} UnkStageClip;

class UnkEntryObj : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual void vfunc64();
    virtual void vfunc68();
    virtual void vfunc6C();
    virtual void vfunc70();
    virtual void vfunc74();
    virtual void vfunc78();
    virtual void vfunc7C();
    virtual void vfunc80();
    virtual void vfunc84();
    virtual void vfunc88();
    virtual void vfunc8C(igMatrix44f *matrix);
    char pad08[0x18];
    igMatrix44f m;
};

/* The entry's node (made by func_001F7270), holding its object. */
class UnkEntryNode : public igObject {
public:
    s32 unk08;
    igRef<UnkEntryObj> object;
    s32 unk10;
};

/* The track at a stage entry's 0xCC (game_32E630's UnkTrack; game_35A5E0 declares the
 * part it uses) and the int list at 0x170 (game_341B00). */
class UnkEntryTrack;
typedef struct UnkIntList UnkIntList;

/* A stage entry (a scene object, 0x188 bytes; func_00335790 constructs its base): flags at
 * 0xF0, id at 0xF4, its slot at 0xF6, clip number at 0xF8. */
typedef struct UnkStageEntry UnkStageEntry;
struct UnkStageEntry {
    /* 0x000 */ UnkPose pose;
    /* 0x074 */ char pad074[0x40];
    /* 0x0B4 */ UnkObjList *unkB4;
    /* 0x0B8 */ char pad0B8[8];
    /* 0x0C0 */ void *unkC0;
    /* 0x0C4 */ char pad0C4[8];
    /* 0x0CC */ UnkEntryTrack *track;
    /* 0x0D0 */ char pad0D0[0x20];
    /* 0x0F0 */ u32 flags;
    /* 0x0F4 */ u16 id;
    /* 0x0F6 */ u16 slot;
    /* 0x0F8 */ u16 clip;
    /* 0x0FA */ u16 unkFA;
    /* 0x0FC */ char pad0FC[4];
    /* 0x100 */ u16 *unk100; /* maps an index to a matrix index (func_0033ADA0) */
    /* 0x104 */ char pad104[8];
    /* 0x10C */ void *unk10C;
    /* 0x110 */ char pad110[8];
    /* 0x118 */ s32 (*follow)(UnkPose *pose, UnkStageEntry *leader);
    /* 0x11C */ void *unk11C;
    /* 0x120 */ char unk120[4]; /* func_002C4410 takes its address */
    /* 0x124 */ UnkStageEntry *prev;
    /* 0x128 */ UnkStageEntry *next;
    /* 0x12C */ union {
        UnkStageEntry *leader; /* a following entry's leader (func_002AD940) */
        s32 actor;             /* a battle actor's number (func_0032D420); provisional */
    };
    /* 0x130 */ char pad130[0xC];
    /* 0x13C */ igRef<UnkEntryNode> node;
    /* 0x140 */ igRef<UnkEntryObj> object;
    /* 0x144 */ UnkFader *fader;
    /* 0x148 */ u8 unk148;
    /* 0x14C */ u32 box[8];
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ UnkIntList *unk170;
    /* 0x174 */ char pad174[0x10];
    /* 0x184 */ s32 unk184;
    /* 0x188 */ char end[1];
    UnkStageEntry();
};

/* A link: flags at 0x14, clip number at 0x08. */
typedef struct UnkStageLink {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 clip;
    /* 0x0C */ char pad0C[8];
    /* 0x14 */ u32 flags;
} UnkStageLink;

class UnkStageObj : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C(s32 arg);
    virtual void vfunc60();
    virtual void vfunc64();
    virtual void vfunc68();
    virtual void vfunc6C();
    virtual void vfunc70();
    virtual void vfunc74();
    virtual void vfunc78(s32 arg);
};

/* The stage's renderer (made by func_0011DC00). */
class UnkStageRenderer : public igObject {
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

typedef struct UnkStage {
    /* 0x0000 */ UnkStageClip clips[320];
    /* 0x6E00 */ UnkStageEntry *entries[256];
    /* 0x7200 */ UnkStageLink *links[256];
    /* 0x7600 */ s32 load;
    /* 0x7604 */ u16 pending[4];
    /* 0x760C */ u16 pendingCount;
    /* 0x760E */ u16 loadStep;
    /* 0x7610 */ igRef<UnkStageRenderer> renderer;
    /* 0x7614 */ s32 unk7614;
    /* 0x7618 */ u8 unk7618;
    /* 0x7619 */ u8 paused : 1;
    /* 0x761C */ UnkStageObj *obj761C;
    /* 0x7620 */ UnkStageObj *obj7620;
    /* 0x7624 */ igRef<igObject> ref7624;
    /* 0x7628 */ igObject *obj7628;
    /* 0x762C */ igRef<UnkStageObj> ref762C;
    /* 0x7630 */ igRef<UnkStageObj> ref7630;
    UnkStage();
    /* Entry slot `i` (the call loops of func_002ADD50, func_002ADDE0 and func_002ADE70 index
     * with an unsigned slot: the game recomputes `i * 4` each pass). */
    UnkStageEntry *entryAt(u32 i) { return entries[i]; }
} UnkStage;

/* A memory file slot of D_004869D0 (32 of them). */
typedef struct UnkMemFile {
    /* 0x00 */ char name[0x20];
    /* 0x20 */ void *data;
    /* 0x24 */ void *file;
    /* 0x28 */ void *proxy;
    /* 0x2C */ u8 loaded : 1;
} UnkMemFile;

extern "C" {

extern UnkStage *D_004869B0;
extern UnkMemFile D_004869D0[32];
extern UnkCamSlots *D_004877F0;
extern UnkCamNode *D_004877F8;

}

#endif
