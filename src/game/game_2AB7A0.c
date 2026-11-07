#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igMetaObject.h"

/* The stage (D_004869B0, 0x7634 bytes; func_002AB7A0 creates it): 320 clips, 256 stage
 * entries and 256 links, and the scene objects it draws with. Also the table of memory
 * files at D_004869D0. Compiled as C++ (configure.py), so functions that keep their
 * func_XXXXXXXX names are declared extern "C". */

typedef igRef<igObject> UnkObjRef;

/* A list object: its count at virtual 0x54, an item at 0x58; the entries' object at 0xB4
 * (its word at 0x34 is the list func_00161B00 adds nodes to). */
class UnkObjList : public igObject {
public:
    virtual s32 count();
    virtual void *get(s32 index);
    char pad08[0x2C];
    void *unk34;
};

typedef struct UnkVec3 {
    f32 v[3];
} UnkVec3;

typedef struct UnkVec4 {
    f32 v[4];
} UnkVec4;

/* Position, rotation and scale with a flag word (bits 0, 1 and 3 say which are set). */
typedef struct UnkTransform {
    /* 0x00 */ f32 v[12];
    /* 0x30 */ u32 flags;
} UnkTransform;

/* A transform and the matrix built from it (func_002AFDA0): the start of every stage entry
 * and camera node. */
typedef struct UnkPose {
    /* 0x00 */ UnkTransform t;
    /* 0x34 */ igMatrix44f m;
} UnkPose;

/* The camera nodes at D_004877F0: the current one's number at 0x18. */
typedef struct UnkCamSlots {
    /* 0x00 */ char pad00[0x18];
    /* 0x18 */ u16 current;
} UnkCamSlots;

typedef struct UnkTime {
    f32 value;
} UnkTime;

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
 * destroys it): only the fields this file reads. */
typedef struct UnkStageClip {
    /* 0x00 */ char pad00[4];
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

/* A stage entry (a scene object, 0x188 bytes; func_00335790 constructs its base): flags at
 * 0xF0, id at 0xF4, its slot at 0xF6, clip number at 0xF8. */
typedef struct UnkStageEntry {
    /* 0x000 */ UnkPose pose;
    /* 0x074 */ char pad074[0x40];
    /* 0x0B4 */ UnkObjList *unkB4;
    /* 0x0B8 */ char pad0B8[8];
    /* 0x0C0 */ void *unkC0;
    /* 0x0C4 */ char pad0C4[8];
    /* 0x0CC */ void *unkCC;
    /* 0x0D0 */ char pad0D0[0x20];
    /* 0x0F0 */ u32 flags;
    /* 0x0F4 */ u16 id;
    /* 0x0F6 */ u16 slot;
    /* 0x0F8 */ u16 clip;
    /* 0x0FA */ u16 unkFA;
    /* 0x0FC */ char pad0FC[0x10];
    /* 0x10C */ void *unk10C;
    /* 0x110 */ char pad110[8];
    /* 0x118 */ s32 (*follow)(UnkPose *pose, UnkStageEntry *leader);
    /* 0x11C */ void *unk11C;
    /* 0x120 */ char pad120[4];
    /* 0x124 */ UnkStageEntry *unk124;
    /* 0x128 */ UnkStageEntry *next;
    /* 0x12C */ UnkStageEntry *leader;
    /* 0x130 */ char pad130[0xC];
    /* 0x13C */ igRef<UnkEntryNode> node;
    /* 0x140 */ igRef<UnkEntryObj> object;
    /* 0x144 */ UnkFader *fader;
    /* 0x148 */ u8 unk148;
    /* 0x14C */ u32 box[8];
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ s32 unk170;
    /* 0x174 */ char pad174[0x10];
    /* 0x184 */ s32 unk184;
    /* 0x188 */ char end[1];
    UnkStageEntry();
} UnkStageEntry;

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
    virtual igResult vfunc60(s32 arg1, s32 arg2);
    virtual void vfunc64();
    virtual void vfunc68();
    virtual void vfunc6C();
    virtual igResult vfunc70(s32 arg);
    virtual void vfunc74();
    virtual igResult vfunc78(s32 arg);
};

/* What D_00470B30's slot 0x54 returns; only slots 0x58 and 0xD8 are used, the others are
 * placeholders. It is not an igVisualContext: its 0xD8 returns an igResult through a hidden
 * pointer (func_002ABC60), while igPsx2VisualContext's 0xD8 (func_001B3460) takes an index
 * and returns a word (units4). */
class UnkGfxContext : public igObject {
public:
    virtual void vfunc54();
    virtual igResult vfunc58(s32 arg);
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
    virtual void vfunc8C();
    virtual void vfunc90();
    virtual void vfunc94();
    virtual void vfunc98();
    virtual void vfunc9C();
    virtual void vfuncA0();
    virtual void vfuncA4();
    virtual void vfuncA8();
    virtual void vfuncAC();
    virtual void vfuncB0();
    virtual void vfuncB4();
    virtual void vfuncB8();
    virtual void vfuncBC();
    virtual void vfuncC0();
    virtual void vfuncC4();
    virtual void vfuncC8();
    virtual void vfuncCC();
    virtual void vfuncD0();
    virtual void vfuncD4();
    virtual igResult vfuncD8(s32 arg);
};

/* The object at D_00470B30 and the chain to a drawable with a virtual setter at 0x5C
 * (func_002AF8A0). */
typedef struct UnkColorResult {
    s32 value;
} UnkColorResult;

class UnkDrawable {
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
    virtual UnkColorResult unk5C(u32 color);
};

typedef struct UnkDrawableList {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkDrawable **data;
} UnkDrawableList;

class UnkGfxManager : public igObject {
public:
    virtual UnkGfxContext *vfunc54();
    /* 0x08 */ UnkDrawableList *list;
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
    /* 0x7624 */ UnkObjRef ref7624;
    /* 0x7628 */ igObject *obj7628;
    /* 0x762C */ igRef<UnkStageObj> ref762C;
    /* 0x7630 */ igRef<UnkStageObj> ref7630;
    UnkStage();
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
extern void *D_004869B8;
extern UnkCamSlots *D_004877F0;
extern UnkPose *D_004877F8;
extern const UnkVec4 D_00437420;
extern const UnkTime D_00415170;
extern igMetaObject *D_0046FAF8;
extern igMetaObject *D_0046FF58;
extern UnkGfxManager *D_00470B30;
extern void *D_00470910;
extern UnkMemFile D_004869D0[32];

int strncmp(const char *a, const char *b, u32 n);
char *strncpy(char *dst, const char *src, u32 n);

void func_00100200(void *array, void *dtor, u32 size, u32 count);
void func_00100270(void *array, void *ctor, void *dtor, u32 size, u32 count);
UnkStageObj *func_00103FF0(s32 pool);
UnkStageObj *func_00104280(s32 pool);
UnkStageObj *func_00104510(s32 pool);
UnkStageObj *func_00108CB0(s32 pool);
UnkStageRenderer *func_0011DC00(s32 pool);
void *func_0014F420(u32 size);
void func_0014F610(void *p);
void func_0014F780(void *p);
void func_00151B50(const char *name, void *data, s32 size);
s32 func_00164AE0(UnkStageRenderer *renderer, void *func, s32 arg);
void func_00164CA0(UnkStageRenderer *renderer);
void *func_001689F0(void *core, const char *name);
UnkEntryObj *func_001E0130(s32 pool);
s32 func_002AF500(UnkFader *fader);
s32 func_002AF8A0(UnkStage *stage);
void func_002B2B40(UnkPose *node, s32 on);
UnkCamSlots *func_002B4960(UnkCamSlots *mem);
void func_002B49A0(UnkCamSlots *slots, s32 flags);
UnkPose *func_002B4AB0(UnkCamSlots *slots, s32 index);
void func_002B4AE0(UnkCamSlots *slots, s32 index);
void func_002B4B90(UnkCamSlots *slots, s32 index);
void func_003250B0(void *p);
void *func_003259B0(void *mem);
void func_00325B90(void *p, s32 flags);
void func_00332A90(void);
void func_00332AD0(void);
void func_00332D50(UnkStageClip *clip);
void func_00332E20(UnkStageClip *clip, s32 arg1);
s32 func_00333090(UnkStageClip *clip);
void func_003330F0(UnkStageClip *clip);
void func_00334030(UnkStageClip *clip);
u32 func_003362F0(UnkStageEntry *entry);
void func_00336300(UnkStageEntry *entry);
void func_00337140(UnkStageEntry *entry);
s32 func_003374A0(UnkStageEntry *entry);
void func_0033BCC0(UnkStageLink *link, s32 arg1);
s32 func_0033BD50(UnkStageLink *link);
void func_0033BE70(void);

s32 func_002AB7A0(void);
s32 func_002AB860(void);
UnkStage *func_002AB8F0(UnkStage *stage);
igMetaObject *func_002AB8E0(void);
igResult func_002ABC60(s32 arg);
UnkStage *func_002ABCC0(UnkStage *stage, s32 flags);
void func_002ACC40(UnkStage *stage);
s32 func_002ADB90(UnkStage *stage, s32 index);
s32 func_002ABFC0(UnkStage *stage, UnkStageEntry *entry);
s32 func_002AC000(UnkStage *stage, s32 id, s32 start);
s32 func_002AC070(UnkStage *stage, const char *name, void *data, s32 size);
s32 func_002AC200(UnkStage *stage, const char *name);
s32 func_002AC2E0(UnkStage *stage, s32 index, s32 free);
void func_002AC3B0(UnkStage *stage);
u32 func_002AC6D0(UnkStage *stage, s32 owner);
u32 func_002AC750(UnkStage *stage, s32 value);
s32 func_002AC7A0(UnkStage *stage, s32 owner, u32 flags);
s32 func_002AC910(UnkStage *stage, s32 owner, u32 flags, void *arg3, s32 arg4);
s32 func_002ACA80(UnkStage *stage, s32 owner, u32 flags, UnkObjList *list, igObject *arg4);
void func_003336F0(UnkStageClip *clip, void *arg1, s32 arg2);
void func_00333900(UnkStageClip *clip, UnkObjList *list, igObject *arg2);
void func_00214590(void *item, UnkObjList *list);
void func_002ACCB0(UnkStage *stage);
s32 func_002ACDF0(UnkStage *stage, s32 slot, s32 owner, s32 arg3, s32 arg4, s32 arg5, u32 flags);
igRef<UnkEntryObj> *func_002AD030(igRef<UnkEntryObj> *ref, UnkEntryObj *object);
igRef<UnkEntryNode> *func_002AD0B0(igRef<UnkEntryNode> *ref, UnkEntryNode *object);
void *func_002AD130(void *box);
igRef<UnkEntryObj> *func_002AD170(igRef<UnkEntryObj> *ref);
igRef<UnkEntryNode> *func_002AD180(igRef<UnkEntryNode> *ref);
s32 func_002AD190(UnkStage *stage, s32 slot, s32 owner, u32 flags);
s32 func_002AD3D0(UnkStage *stage, s32 slot, s32 owner, u32 flags, void *arg4, s32 arg5);
s32 func_002AD630(UnkStage *stage, s32 slot, s32 owner, u32 flags, s32 source, UnkObjList *list);
igRef<UnkObjList> func_002AD8E0(UnkStageClip *clip);
igRef<UnkObjList> func_002AD910(UnkRefArray *array);
s32 func_002AD940(UnkStage *stage, s32 slot, s32 owner, u32 flags, UnkObjList *list);
s32 func_002ADCC0(UnkStage *stage, s32 slot);
void func_002ADD50(UnkStage *stage);
void func_002ADDE0(UnkStage *stage);
void func_002ADE70(UnkStage *stage, s32 arg1);
s32 func_002AE6C0(UnkStage *stage);
s32 func_002B17D0(s32 arg0, s32 arg1, s32 arg2);
void *func_002B1EA0(s32 handle);
s32 func_002B1EF0(s32 handle);
s32 func_002B1F30(s32 handle);
void func_002B6000(u32 start, u32 end);
void func_00324890(void *p, s32 slot);
void func_00335730(void *p);
void func_00335790(UnkStageEntry *entry);
void func_00336060(UnkStageEntry *entry);
void func_00337FF0(UnkStageEntry *entry);
void func_00338600(UnkStageEntry *entry);
void func_00338610(UnkStageEntry *entry, u32 mask, s32 arg2);
void func_00338C80(UnkStageEntry *entry);
void func_00338D70(UnkStageEntry *entry, s32 arg1);
void func_00338EA0(UnkStageEntry *entry, s32 arg1);
void func_0033BBF0(UnkStageEntry *entry);
UnkStageLink *func_0033BC90(UnkStageLink *link, s32 slot);
void func_0033BD10(UnkStageLink *link);
extern void *D_00486520;
extern void *D_00473740;
s32 func_002AE340(UnkStage *stage, s32 slot);
s32 func_002ADF00(UnkStage *stage, s32 slot, s32 id, u32 flags, u8 *data);
s32 func_002AE180(UnkStage *stage, s32 slot, s32 id, u32 flags, u8 *data, s32 arg5, s32 *index);
void func_002AE530(UnkStageClip *clip, u32 flags);
s32 func_002AE540(UnkStageClip *clip);
UnkStageClip *func_002AE550(UnkStage *stage, s32 index);
s32 func_002AE570(UnkStageEntry *entry);
UnkStageEntry *func_002AE580(UnkStageEntry *entry);
UnkStageEntry *func_002AE590(UnkStageEntry *entry);
void func_002AE720(UnkStageEntry *entry, void *arg1, igMatrix44f *matrix);
igRef<UnkObjList> func_002AE880(UnkRefArray *array);
s32 func_002AE8B0(UnkStageEntry *entry, s32 arg1);
void func_00161B00(void *list, UnkEntryNode *node);
s32 func_003170D0(void *list, void *meta, void *callback, s32 arg);
void func_00318350(void);
void func_001D9B90(igMatrix44f *out, igMatrix44f *a, igMatrix44f *b);
void func_001DA4B0(igMatrix44f *m, f32 x, f32 y, f32 z);
void func_001DA850(igMatrix44f *m, UnkVec3 *axis, f32 angle);
void func_001DD370(UnkVec4 *out, const UnkVec4 *in, igMatrix44f *m);
void func_002AFD20(UnkPose *pose);
void func_002AFDA0(UnkPose *pose, igMatrix44f *out);
void func_002AFF50(UnkPose *pose, f32 *color, s32 arg2, s32 arg3);
void func_002B03F0(UnkPose *pose, UnkStageEntry *target, s32 arg2, s32 arg3);
UnkVec4 *func_002B0730(UnkPose *pose);
void func_002B0870(UnkPose *pose, UnkVec4 *angles, s32 arg2, s32 arg3);
void func_002B0BF0(UnkPose *pose, UnkVec4 *dir, s32 arg2, s32 arg3);
void func_00339940(UnkStageEntry *entry, u32 flags);
s32 func_0033A760(UnkStageEntry *entry);
s32 func_0033A790(UnkStageEntry *entry, UnkTime *time, s32 arg2);
void func_0033A910(UnkStageEntry *entry, igMatrix44f *out, s32 node);
s32 func_002AE5A0(UnkPose *pose, UnkStageEntry *src);
s32 func_002AE8D0(UnkStageEntry *entry, s32 slot);
s32 func_002AEA30(UnkStageEntry *entry, s32 pair);
s32 func_002AEBA0(UnkStageEntry *entry, s32 packed);
s32 func_002AEF30(UnkStageEntry *entry);
f32 sqrtf(f32 x);
s32 func_002AEFE0(UnkStageEntry *entry);
s32 func_002AF070(UnkStageEntry *entry, u32 pair);
s32 func_002AF0F0(UnkStageEntry *entry, s32 pair);
s32 func_002AF190(UnkStageEntry *entry, s32 pair);
UnkFader *func_002AF270(UnkFader *fader);
UnkFader *func_002AF2D0(UnkFader *fader, s32 flags);
void func_002AF3E0(UnkFader *fader, s32 target);
void func_002AF3F0(UnkFader *fader);
s32 func_002AF410(UnkFader *fader);

/* Used by the fader and the slot functions at the end of the file. */
extern s64 D_004933A8;
extern s32 D_0048FDB4;
extern s32 D_0048FDB8;
extern s32 D_0048FDBC;
extern s32 D_0048FDC0;
extern s32 D_0048FDC4;
extern s32 D_0048FDC8;
extern s32 D_0048FDCC;
extern s32 D_0048FDD0;

u16 func_002AF9B0(u16 id);
void func_002AFAA0(u16 id, u16 slot);
void func_00339E10(UnkStageEntry *entry, u8 *color, s32 arg2, s32 arg3);
void func_0033A190(UnkStageEntry *entry, s32 alpha, s32 arg2, s32 arg3);
void func_0033AC60(UnkStageEntry *entry, s32 target);
u16 func_002AF930(void);
s32 func_00318890(u16 flag);
u8 *func_002AFC00(u8 *obj);
UnkEntryNode *func_001F7270(s32 pool);
s32 func_0033A8F0(UnkStageEntry *entry, void *arg1);

}

/* A clip is shown when flag 2 is set and flag 0x20 clear (six copies). */
static inline bool UnkStageClip_shown(UnkStageClip *clip) {
    u32 flags = clip->flags;
    return (flags & 2) && !(flags & 0x20);
}

/* The first slot from 16 with neither an entry nor a link, or 256 (five copies). */
static inline s32 UnkStage_freeSlot(UnkStage *stage) {
    s32 i;

    for (i = 16; i < 256; i++) {
        if (stage->entries[i] == NULL && D_004869B0->links[i] == NULL) {
            break;
        }
    }
    return i;
}

/* A new entry with its members constructed (five copies). */
static inline UnkStageEntry *UnkStageEntry_new(void) {
    UnkStageEntry *entry = (UnkStageEntry *)func_0014F420(0x188);
    if (entry) {
        func_00335790(entry);
        func_002AD180(&entry->node);
        func_002AD170(&entry->object);
        func_002AD130(entry->box);
        func_002AD0B0(&entry->node, NULL);
        func_002AD030(&entry->object, NULL);
        entry->fader = NULL;
        entry->unk148 = 0xFF;
        entry->unk16C = 0;
        entry->unk170 = 0;
        entry->unk184 = 0;
    }
    return entry;
}

/* Marks a new entry and records its slot (five copies). */
static inline void UnkStage_initEntry(UnkStage *stage, UnkStageEntry *entry, u32 flags) {
    s32 i;

    entry->flags |= 1;
    entry->id = 0xFFFF;
    entry->unkFA = 6;
    entry->flags = flags;
    entry->slot = 0xFFFF;
    for (i = 0; i < 256; i++) {
        if (stage->entries[i] == entry) {
            entry->slot = i;
        }
    }
}

/* The clip owned by `owner` that is in use and free to start, or 320: func_002AC6D0, and
 * inlined at the start of func_002AC7A0, func_002AC910 and func_002ACA80. */
static inline u32 UnkStage_findClip(UnkStage *stage, s32 owner) {
    u32 i;

    if (owner == -1) {
        return 320;
    }
    for (i = 0; i < 320; i++) {
        UnkStageClip *clip = &stage->clips[i];
        if (clip && (clip->flags & 1) && owner == clip->owner && !(clip->flags & 0xC60) &&
            !(clip->flags & 0x8000000)) {
            return i;
        }
    }
    return i;
}

/* The game's object creation at boot: the stage, the camera slots and the object at
 * D_004869B8. */
s32 func_002AB7A0(void) {
    UnkStage *stage;
    UnkCamSlots *slots;
    void *p;

    stage = (UnkStage *)func_0014F420(0x7634);
    if (stage) {
        stage = func_002AB8F0(stage);
    }
    D_004869B0 = stage;
    slots = (UnkCamSlots *)func_0014F420(0x1C);
    if (slots) {
        slots = func_002B4960(slots);
    }
    D_004877F0 = slots;
    p = func_0014F420(0x218);
    if (p) {
        p = func_003259B0(p);
    }
    D_004869B8 = p;
    func_002B4AE0(D_004877F0, 0);
    func_002B2B40(func_002B4AB0(D_004877F0, 0), 1);
    func_002B4B90(D_004877F0, 0);
    return 0;
}

s32 func_002AB860(void) {
    if (D_004869B0) {
        func_002ABCC0(D_004869B0, 1);
        D_004869B0 = NULL;
    }
    if (D_004877F0) {
        func_002B49A0(D_004877F0, 1);
        D_004877F0 = NULL;
    }
    if (D_004869B8) {
        func_00325B90(D_004869B8, 1);
        D_004869B8 = NULL;
    }
    return 0;
}

igMetaObject *func_002AB8E0(void) {
    return D_0046FAF8;
}

/* The stage's constructor. */
#ifdef NON_MATCHING
UnkStage *func_002AB8F0(UnkStage *stage) {
    s32 i;

    func_00100270(stage, (void *)func_00332A90, (void *)func_00332AD0, 0x58, 0x140);
    stage->renderer._ptr = NULL;
    stage->ref7624._ptr = NULL;
    stage->ref762C._ptr = NULL;
    stage->ref7630._ptr = NULL;
    stage->pendingCount = 0;
    stage->loadStep = 0;
    for (i = 0; i < 256; i++) {
        stage->entries[i] = NULL;
        stage->links[i] = NULL;
    }
    stage->paused = 0;
    stage->obj761C = func_00104510(0);
    stage->obj7620 = func_00104280(0);
    stage->obj761C->vfunc5C(0);
    stage->obj7620->vfunc78(1);
    stage->obj7620->vfunc5C(0);
    stage->obj7628 = func_001E0130(0);
    if (stage->renderer) {
        igObjectRef::release(stage->renderer);
    }
    stage->renderer._ptr = func_0011DC00(0);
    stage->renderer->vfunc70(0x60);
    stage->renderer->vfunc78(0x60);
    stage->renderer->vfunc54();
    stage->unk7614 = func_00164AE0(stage->renderer, (void *)func_0033BE70, 0x20000);
    func_002ABC60(1);
    stage->unk7618 = 0;
    if (stage->ref762C) {
        igObjectRef::release(stage->ref762C);
    }
    stage->ref762C._ptr = func_00108CB0(0);
    stage->ref762C->vfunc78(0);
    if (stage->ref7630) {
        igObjectRef::release(stage->ref7630);
    }
    stage->ref7630._ptr = func_00103FF0(0);
    stage->ref7630->vfunc78(0);
    return stage;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AB8F0);
#endif

igResult func_002ABC60(s32 arg) {
    return D_00470B30->vfunc54()->vfuncD8(arg);
}

/* The stage's deleting destructor. */
#ifdef NON_MATCHING
UnkStage *func_002ABCC0(UnkStage *stage, s32 flags) {
    s32 i;

    if (stage) {
        stage->pendingCount = 0;
        stage->loadStep = 0;
        for (i = 0; i < 256; i++) {
            func_002ADB90(stage, i);
        }
        func_002ACC40(stage);
        for (i = 0; i < 320; i++) {
            UnkStageClip *clip = &stage->clips[i];
            if (clip && clip->wait) {
                func_00332E20(clip, 0);
            }
        }
        igObjectRef::release(stage->obj761C);
        igObjectRef::release(stage->obj7620);
        igObjectRef::release(stage->obj7628);
        stage->renderer->vfunc60(0, 1);
        D_00470B30->vfunc54()->vfunc58(stage->unk7614);
        func_00164CA0(stage->renderer);
        stage->renderer = NULL;
        stage->unk7614 = 0;
        stage->ref7630.~igRef();
        stage->ref762C.~igRef();
        stage->ref7624.~igRef();
        stage->renderer.~igRef();
        func_00100200(stage, (void *)func_00332AD0, 0x58, 0x140);
        if ((s16)flags > 0) {
            func_0014F780(stage);
        }
    }
    return stage;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ABCC0);
#endif

/* The slot of a stage entry, or -1. */
#ifdef NON_MATCHING
s32 func_002ABFC0(UnkStage *stage, UnkStageEntry *entry) {
    s32 i;

    for (i = 0; i < 256; i++) {
        if (stage->entries[i] == entry) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ABFC0);
#endif

/* The first slot from `start` whose entry has the id, or -1. */
#ifdef NON_MATCHING
s32 func_002AC000(UnkStage *stage, s32 id, s32 start) {
    s32 i;

    if ((u16)id == 0xFFFF) {
        return -1;
    }
    for (i = start; i < 256; i++) {
        UnkStageEntry *entry = stage->entries[i];
        if (entry && (u16)id == entry->id) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC000);
#endif

/* Registers a memory file: its name, data and size; returns its slot, or -1. */
#ifdef NON_MATCHING
s32 func_002AC070(UnkStage *stage, const char *name, void *data, s32 size) {
    s32 i;
    UnkMemFile *file;

    for (i = 0; i < 32; i++) {
        if (strncmp(D_004869D0[i].name, name, 0x1F) == 0) {
            return i;
        }
    }
    for (i = 0; i < 32; i++) {
        if (D_004869D0[i].name[0] == 0) {
            break;
        }
    }
    if (i == 32) {
        return -1;
    }
    D_004869D0[i].data = data;
    file = &D_004869D0[i];
    strncpy(file->name, name, 0x1F);
    D_004869D0[i].name[0x1F] = 0;
    D_004869D0[i].proxy = D_0046FF58->_abstractProxy;
    func_00151B50(file->name, data, size);
    D_0046FF58->_abstractProxy = (void *)func_002AB8E0;
    D_004869D0[i].file = func_001689F0(D_00470910, file->name);
    file->loaded = 1;
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC070);
#endif

/* Frees the memory file of that name; returns its slot, or -1. */
#ifdef NON_MATCHING
s32 func_002AC200(UnkStage *stage, const char *name) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (D_004869D0[i].name[0] != 0 && strncmp(D_004869D0[i].name, name, 0x1F) == 0) {
            UnkMemFile *file = &D_004869D0[i];
            if (file->name[0] != 0) {
                file->name[0] = 0;
                if (D_004869D0[i].data) {
                    if (D_004869D0[i].data) {
                        func_0014F610(D_004869D0[i].data);
                    }
                }
                file->name[0] = 0;
            }
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC200);
#endif

/* Closes memory file `index` (freeing its data when asked) and restores igFile's proxy. */
s32 func_002AC2E0(UnkStage *stage, s32 index, s32 free) {
    if (D_004869D0[index].name[0] != 0) {
        if (D_004869D0[index].loaded) {
            if (free) {
                if (D_004869D0[index].data) {
                    func_0014F610(D_004869D0[index].data);
                }
                D_004869D0[index].data = NULL;
            }
            D_0046FF58->_abstractProxy = D_004869D0[index].proxy;
            D_004869D0[index].loaded = 0;
        }
        return 1;
    }
    return 0;
}

/* The stage's update: clips, entries (faders, scene updates), links that finished, then the
 * entries waiting to be shown. */
#ifdef NON_MATCHING
void func_002AC3B0(UnkStage *stage) {
    igMatrix44f matrix;
    u8 removed;
    s32 i;
    UnkStageEntry *entry;
    UnkStageLink **link;

    func_002AF8A0(stage);
    removed = 0;
    for (i = 0; i < 320; i++) {
        if (func_00333090(&stage->clips[i]) == 0) {
            break;
        }
    }
    for (i = 0; i < 320; i++) {
        func_00334030(&stage->clips[i]);
    }
    if (stage->paused) {
        return;
    }
    for (i = 0; i < 256; i++) {
        entry = stage->entries[i];
        if (entry) {
            if (func_003362F0(entry) == 0) {
                func_00337140(entry);
            }
            if (entry->fader) {
                func_002AF500(entry->fader);
            }
            if (entry->unk11C) {
                func_003250B0(entry->unk11C);
            }
        }
        link = &stage->links[i];
        if (*link && ((*link)->flags & 0x400) && func_0033BD50(*link)) {
            func_00332E20(&stage->clips[(*link)->clip], 1);
            func_0033BCC0(*link, 1);
            *link = NULL;
        }
    }
    for (i = 0; i < 256; i++) {
        entry = stage->entries[i];
        if (entry == NULL) {
            continue;
        }
        if (func_003362F0(entry) == 0 && !(entry->flags & 8)) {
            u8 shown = UnkStageClip_shown(&stage->clips[entry->clip]);
            if (!shown) {
                continue;
            }
            func_00336300(entry);
        }
        if (entry->unk124 == NULL && func_003362F0(entry) && !(entry->flags & 0x10000) &&
            func_003374A0(entry) < 0 && !removed) {
            removed = func_002ADB90(stage, i);
        }
    }
    for (i = 0; i < 256; i++) {
        entry = stage->entries[i];
        if (entry == NULL) {
            continue;
        }
        if (func_003362F0(entry) && entry->unk124 == NULL && (entry->flags & 0x10000) &&
            func_003374A0(entry) < 0 && !removed) {
            removed = func_002ADB90(stage, i);
        }
    }
    if (stage->pendingCount) {
        func_002ACCB0(stage);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC3B0);
#endif

/* Copies a transform member by member (func_002AE5A0, func_002AE8D0). */
static inline void UnkTransform_copy(UnkTransform *dst, UnkTransform *src) {
    dst->v[0] = src->v[0];
    dst->v[1] = src->v[1];
    dst->v[2] = src->v[2];
    dst->v[3] = src->v[3];
    dst->v[4] = src->v[4];
    dst->v[5] = src->v[5];
    dst->v[6] = src->v[6];
    dst->v[7] = src->v[7];
    dst->v[8] = src->v[8];
    dst->v[9] = src->v[9];
    dst->v[10] = src->v[10];
    dst->v[11] = src->v[11];
    dst->flags = src->flags;
}

/* Scales a vector to length 1 (twice in func_002AEBA0). */
static inline void UnkVec3_normalize(UnkVec3 *v) {
    f32 inv = 1.0f / sqrtf(v->v[0] * v->v[0] + v->v[1] * v->v[1] + v->v[2] * v->v[2]);

    v->v[0] *= inv;
    v->v[1] *= inv;
    v->v[2] *= inv;
}

/* A little-endian word of a packed clip set (four copies). */
static inline s32 UnkLE32(u8 *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

/* Stops the entry in `slot` (if any): its clip finishes at its next wait. Inlined at the end
 * of func_002AE340 and in func_002AF2D0. */
static inline void UnkStage_stopEntry(UnkStage *stage, s32 slot) {
    UnkStageEntry *entry;
    UnkStageClip *clip;

    if (slot >= 0) {
        entry = stage->entries[slot];
        if (entry) {
            func_00338610(entry, 0x10000000, 1);
            clip = &D_004869B0->clips[entry->clip];
            if (clip->wait == 1) {
                clip->flags |= 0x400;
            }
        }
    }
}

/* The clip owned by `owner` that is in use and free to play, or 320. */
#ifdef NON_MATCHING
u32 func_002AC6D0(UnkStage *stage, s32 owner) {
    return UnkStage_findClip(stage, owner);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC6D0);
#endif

/* The first clip in use whose word at 0x04 is `value`, or 320. */
#ifdef NON_MATCHING
u32 func_002AC750(UnkStage *stage, s32 value) {
    u32 i;

    for (i = 0; i < 320; i++) {
        UnkStageClip *clip = &stage->clips[i];
        if (clip && (clip->flags & 1) && clip->unk04 == value) {
            break;
        }
    }
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC750);
#endif

/* Starts a clip for `owner`: its own clip if it has a free one, else the first unused clip;
 * queues it (up to 4). Returns the clip number, or -1. */
#ifdef NON_MATCHING
s32 func_002AC7A0(UnkStage *stage, s32 owner, u32 flags) {
    u32 i = UnkStage_findClip(stage, owner);
    u32 j;

    if (i < 320 && !(flags & 0x8000000)) {
        u32 clipFlags = stage->clips[i].flags;
        if (!(clipFlags & 0xC60) && !(clipFlags & 0x8000000)) {
            return i;
        }
    }
    for (j = 0; j < 320; j++) {
        UnkStageClip *free = &stage->clips[j];
        if (free == NULL || !(free->flags & 1)) {
            break;
        }
    }
    if (j >= 320) {
        return -1;
    }
    func_00332D50(&stage->clips[j]);
    if (stage->pendingCount < 4) {
        stage->pending[stage->pendingCount++] = j;
    }
    return j;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC7A0);
#endif

#ifdef NON_MATCHING
s32 func_002AC910(UnkStage *stage, s32 owner, u32 flags, void *arg3, s32 arg4) {
    u32 i = UnkStage_findClip(stage, owner);
    u32 j;
    UnkStageClip *clip;

    if (i < 320 && !(flags & 0x8000000)) {
        u32 clipFlags = stage->clips[i].flags;
        if (!(clipFlags & 0xC60) && !(clipFlags & 0x8000000)) {
            return i;
        }
    }
    for (j = 0; j < 320; j++) {
        UnkStageClip *free = &stage->clips[j];
        if (free == NULL || !(free->flags & 1)) {
            break;
        }
    }
    if (j >= 320) {
        return -1;
    }
    clip = &stage->clips[j];
    func_00332D50(clip);
    func_003336F0(clip, arg3, arg4);
    return j;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC910);
#endif

#ifdef NON_MATCHING
s32 func_002ACA80(UnkStage *stage, s32 owner, u32 flags, UnkObjList *list, igObject *arg4) {
    u32 i = UnkStage_findClip(stage, owner);
    u32 j;
    s32 k;
    s32 n;
    UnkStageClip *clip;

    if (i < 320 && !(flags & 0x8000000)) {
        u32 clipFlags = stage->clips[i].flags;
        if (!(clipFlags & 0xC60) && !(clipFlags & 0x8000000)) {
            return i;
        }
    }
    for (j = 0; j < 320; j++) {
        UnkStageClip *free = &stage->clips[j];
        if (free == NULL || !(free->flags & 1)) {
            break;
        }
    }
    if (j >= 320) {
        return -1;
    }
    clip = &stage->clips[j];
    func_00332D50(clip);
    func_00333900(clip, list, arg4);
    n = list->count();
    for (k = 0; k < n; k++) {
        func_00214590(list->get(0), list);
    }
    return j;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ACA80);
#endif

#ifdef NON_MATCHING
void func_002ACC40(UnkStage *stage) {
    s32 i;

    for (i = 0; i < 320; i++) {
        if (stage->clips[i].flags & 1) {
            func_003330F0(&stage->clips[i]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ACC40);
#endif

/* Loads the first queued clip: step 0 starts the load of its owner's data, step 1 waits
 * for it, hands it to the clip and drops the clip from the queue. */
#ifdef NON_MATCHING
void func_002ACCB0(UnkStage *stage) {
    UnkStageClip *clip;
    void *data;
    s32 i;

    if (stage->pendingCount == 0) {
        return;
    }
    clip = &stage->clips[stage->pending[0]];
    switch (stage->loadStep) {
    case 0:
        stage->load = func_002B17D0(0, (clip->owner >> 16) & 0xFF, clip->owner & 0xFFFF);
        if (stage->load < 0) {
            return;
        }
        stage->loadStep++;
    case 1:
        if (func_002B1F30(stage->load) == 0) {
            return;
        }
        if (func_002AE6C0(D_004869B0)) {
            return;
        }
        data = func_002B1EA0(stage->load);
        func_003336F0(clip, data, func_002B1EF0(stage->load));
        clip->data = data;
        clip->flags |= 0x10;
        stage->loadStep = 0;
        stage->pendingCount--;
        for (i = 0; i < stage->pendingCount; i++) {
            stage->pending[i] = stage->pending[i + 1];
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ACCB0);
#endif

/* Creates a stage entry in `slot` (or the first free slot from 16 when negative) with a
 * clip for `owner`; returns the slot, or -1. */
#ifdef NON_MATCHING
s32 func_002ACDF0(UnkStage *stage, s32 slot, s32 owner, s32 arg3, s32 arg4, s32 arg5, u32 flags) {
    UnkStageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = func_002AC7A0(stage, owner, flags & 0xC8000040);
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&D_004869B0->clips[entry->clip]);
    if (shown) {
        func_00336300(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ACDF0);
#endif

igRef<UnkEntryObj> *func_002AD030(igRef<UnkEntryObj> *ref, UnkEntryObj *object) {
    *ref = object;
    return ref;
}

igRef<UnkEntryNode> *func_002AD0B0(igRef<UnkEntryNode> *ref, UnkEntryNode *object) {
    *ref = object;
    return ref;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AD130);

igRef<UnkEntryObj> *func_002AD170(igRef<UnkEntryObj> *ref) {
    ref->_ptr = NULL;
    return ref;
}

igRef<UnkEntryNode> *func_002AD180(igRef<UnkEntryNode> *ref) {
    ref->_ptr = NULL;
    return ref;
}

#ifdef NON_MATCHING
s32 func_002AD190(UnkStage *stage, s32 slot, s32 owner, u32 flags) {
    UnkStageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = func_002AC7A0(stage, owner, flags & 0xC8000040);
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&D_004869B0->clips[entry->clip]);
    if (shown) {
        func_00336300(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AD190);
#endif

#ifdef NON_MATCHING
s32 func_002AD3D0(UnkStage *stage, s32 slot, s32 owner, u32 flags, void *arg4, s32 arg5) {
    UnkStageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = func_002AC910(stage, owner, flags & 0xC8000040, arg4, arg5);
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&D_004869B0->clips[entry->clip]);
    if (shown) {
        func_00336300(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AD3D0);
#endif

/* As func_002AD940, with the owner reference of clip `source`'s array. */
#ifdef NON_MATCHING
s32 func_002AD630(UnkStage *stage, s32 slot, s32 owner, u32 flags, s32 source, UnkObjList *list) {
    UnkStageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = func_002ACA80(stage, owner, flags & 0xC8000040, list,
                                func_002AD8E0(&stage->clips[source]));
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&D_004869B0->clips[entry->clip]);
    if (shown) {
        func_00336300(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AD630);
#endif

igRef<UnkObjList> func_002AD8E0(UnkStageClip *clip) {
    return func_002AD910(clip->refs);
}

igRef<UnkObjList> func_002AD910(UnkRefArray *array) {
    return array->owner;
}

#ifdef NON_MATCHING
s32 func_002AD940(UnkStage *stage, s32 slot, s32 owner, u32 flags, UnkObjList *list) {
    UnkStageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = func_002ACA80(stage, owner, flags & 0xC8000040, list, NULL);
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&D_004869B0->clips[entry->clip]);
    if (shown) {
        func_00336300(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AD940);
#endif

/* Removes the entry in `slot`, leaving a link to its clip that plays out; 1 if removed. */
s32 func_002ADB90(UnkStage *stage, s32 slot) {
    UnkStageEntry *entry = stage->entries[slot];
    UnkStageLink *link;

    if (entry) {
        if (entry->flags & 0x400) {
            return 0;
        }
        func_002B6000((u32)entry, (u32)&entry->end);
        if (entry->unk10C) {
            func_00335730(entry->unk10C);
        }
        if (D_00486520) {
            func_00324890(D_00486520, slot);
        }
        func_0033BBF0(entry);
        func_00338EA0(entry, 0);
        func_00338C80(entry);
        func_00336060(entry);
        entry->flags |= 0x400;
        link = (UnkStageLink *)func_0014F420(0x18);
        if (link) {
            link = func_0033BC90(link, slot);
        }
        stage->links[slot] = link;
        stage->entries[slot] = NULL;
        stage->links[slot]->flags |= 0x400;
        func_0033BD10(stage->links[slot]);
        return 1;
    }
    return 0;
}

s32 func_002ADCC0(UnkStage *stage, s32 slot) {
    UnkStageEntry *entry;
    UnkStageClip *clip;

    if (slot < 0) {
        return 1;
    }
    entry = stage->entries[slot];
    if (entry) {
        func_00338610(entry, 0x10000000, 1);
        clip = &D_004869B0->clips[entry->clip];
        if (clip->wait == 1) {
            clip->flags |= 0x400;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
void func_002ADD50(UnkStage *stage) {
    s32 i;

    for (i = 0; i < 256; i++) {
        UnkStageEntry *entry = stage->entries[i];
        if (entry && (entry->flags & 2) && !(entry->flags & 0x10000000) && entry->unkCC) {
            func_00337FF0(entry);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ADD50);
#endif

#ifdef NON_MATCHING
void func_002ADDE0(UnkStage *stage) {
    s32 i;

    for (i = 0; i < 256; i++) {
        UnkStageEntry *entry = stage->entries[i];
        if (entry && func_003362F0(entry) && !(entry->flags & 0x10000000) && entry->unkCC) {
            func_00338600(entry);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ADDE0);
#endif

#ifdef NON_MATCHING
void func_002ADE70(UnkStage *stage, s32 arg1) {
    s32 i;

    for (i = 0; i < 256; i++) {
        UnkStageEntry *entry = stage->entries[i];
        if (entry && func_003362F0(entry) && entry->unkCC) {
            func_00338D70(entry, arg1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ADE70);
#endif

/* Creates one entry per part of a packed clip set: `data` holds pairs of little-endian
 * offsets (start and end of each part, relative to the pair), ended by a zero end; without
 * data, one entry per existing clip of the owner `id` (its top byte counts the parts). The
 * entries after the first are chained to it (0x124/0x128) and follow it (func_002AE5A0).
 * Returns the first entry's slot, or -1. */
#ifdef NON_MATCHING
s32 func_002ADF00(UnkStage *stage, s32 slot, s32 id, u32 flags, u8 *data) {
    u8 mid = (id >> 16) & 0xFF;
    u8 part = (id >> 24) & 0xFF;
    u32 lo = id & 0xFFFF;
    s32 first = -1;
    s32 offset = 0;
    u8 *start;
    u8 *end;
    s32 index;
    s32 len;
    UnkStageEntry *last;
    UnkStageEntry *entry;

    for (;;) {
        if (data) {
            u8 *p = data + offset;
            start = p + UnkLE32(p);
            len = UnkLE32(p + 4);
            end = p + len + 4;
            if (len == 0) {
                break;
            }
            if (start == end) {
                offset += 4;
                continue;
            }
        } else {
            start = NULL;
            end = NULL;
            if (UnkStage_findClip(D_004869B0, ((part << 24) | (mid << 16) | lo) & 0x7FFFFFFF) == 320) {
                break;
            }
        }
        index = func_002AD3D0(D_004869B0, slot, ((part << 24) | (mid << 16) | lo) & 0x7FFFFFFF,
                              flags, start, end - start);
        part++;
        if (index < 0) {
            break;
        }
        if (first == -1) {
            first = index;
            slot = -1;
        } else {
            entry = stage->entries[index];
            last = stage->entries[first];
            while (last->next) {
                last = last->next;
            }
            last->next = entry;
            entry->unk124 = last;
            entry = stage->entries[index];
            entry->follow = func_002AE5A0;
            entry->leader = stage->entries[first];
            entry->pose.t.flags |= 3;
        }
        offset += 4;
    }
    return first;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002ADF00);
#endif

/* Creates the entry for part `*index` of a packed clip set (see func_002ADF00) and advances
 * `*index`; returns its slot, or -1. */
#ifdef NON_MATCHING
s32 func_002AE180(UnkStage *stage, s32 slot, s32 id, u32 flags, u8 *data, s32 arg5, s32 *index) {
    u8 mid = (id >> 16) & 0xFF;
    u32 lo = id & 0xFFFF;
    u8 *start;
    u8 *end;
    s32 len;
    s32 result;

    for (;;) {
        if (data) {
            u8 *p = data + *index * 4;
            start = p + UnkLE32(p);
            len = UnkLE32(p + 4);
            end = p + len + 4;
            if (len == 0) {
                return -1;
            }
            if (start != end) {
                break;
            }
        } else {
            start = NULL;
            end = NULL;
            if (UnkStage_findClip(D_004869B0, ((*index << 24) | (mid << 16) | lo) & 0x7FFFFFFF) == 320) {
                return -1;
            }
            break;
        }
    }
    result = func_002AD3D0(D_004869B0, slot, ((*index << 24) | (mid << 16) | lo) & 0x7FFFFFFF, flags,
                           start, end - start);
    if (result < 0) {
        return -1;
    }
    (*index)++;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AE180);
#endif

/* Stops the entry in `slot` and the chain of entries linked after it (0x128): their clips
 * finish at their next wait. */
#ifdef NON_MATCHING
s32 func_002AE340(UnkStage *stage, s32 slot) {
    UnkStageEntry *next;
    UnkStageEntry *entry;
    UnkStageClip *clip;
    s32 i;
    s32 j;

    if (stage->entries[slot] == NULL) {
        return 1;
    }
    next = stage->entries[slot]->next;
    if (next) {
        for (i = 0; i < 256; i++) {
            if (stage->entries[i] == next) {
                break;
            }
        }
        if (i == 256) {
            i = -1;
        }
        entry = stage->entries[i];
        if (entry) {
            if (func_002AE590(entry)) {
                j = func_002ABFC0(stage, func_002AE580(entry));
                entry = stage->entries[j];
                if (entry) {
                    if (func_002AE580(entry)) {
                        func_002AE340(stage, func_002ABFC0(stage, func_002AE580(entry)));
                    }
                    func_002ADCC0(stage, j);
                }
            }
        }
        if (i >= 0) {
            entry = stage->entries[i];
            if (entry) {
                func_00338610(entry, 0x10000000, 1);
                clip = func_002AE550(D_004869B0, func_002AE570(entry));
                if (func_002AE540(clip) == 1) {
                    func_002AE530(clip, 0x400);
                }
            }
        }
    }
    UnkStage_stopEntry(stage, slot);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AE340);
#endif

void func_002AE530(UnkStageClip *clip, u32 flags) {
    clip->flags |= flags;
}

s32 func_002AE540(UnkStageClip *clip) {
    return clip->wait;
}

UnkStageClip *func_002AE550(UnkStage *stage, s32 index) {
    return &stage->clips[index];
}

s32 func_002AE570(UnkStageEntry *entry) {
    return entry->clip;
}

UnkStageEntry *func_002AE580(UnkStageEntry *entry) {
    return entry->next;
}

UnkStageEntry *func_002AE590(UnkStageEntry *entry) {
    return entry->next;
}

/* Copies the pose of `src` (a stage entry) to `pose` when `src` has one; 1 if copied, -1 when
 * `src` has none, 0 when `src` is not on the stage. */
#ifdef NON_MATCHING
s32 func_002AE5A0(UnkPose *pose, UnkStageEntry *src) {
    UnkPose scratch; /* constructed, never used */
    s32 i;

    if (src == NULL) {
        return 0;
    }
    for (i = 0; i < 256; i++) {
        if (D_004869B0->entries[i] == src) {
            break;
        }
    }
    if (i == 256) {
        i = -1;
    }
    if (i < 0) {
        return 0;
    }
    if (!(src->pose.t.flags & 0xB)) {
        return -1;
    }
    UnkTransform_copy(&pose->t, &src->pose.t);
    func_001D9F90(&pose->m, &src->pose.m);
    func_002AFDA0(pose, &pose->m);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AE5A0);
#endif

/* 1 if a clip in use is still loading (flag 4). */
#ifdef NON_MATCHING
s32 func_002AE6C0(UnkStage *stage) {
    s32 i;

    for (i = 0; i < 320; i++) {
        u32 flags = stage->clips[i].flags;
        if (flags & 1) {
            bool loading = (flags & 4) ? 1 : 0;
            if (loading) {
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AE6C0);
#endif

/* Gives the entry its node and object (made on first use) and passes `arg2` to the object
 * (virtual 0x8C). */
#ifdef NON_MATCHING
void func_002AE720(UnkStageEntry *entry, void *arg1, igMatrix44f *matrix) {
    UnkEntryNode *node;
    UnkEntryObj *object;
    s32 value;

    if (entry->node == NULL) {
        if (entry->node) {
            igObjectRef::release(entry->node);
        }
        entry->node._ptr = func_001F7270(0);
        if (entry->object) {
            igObjectRef::release(entry->object);
        }
        entry->object._ptr = func_001E0130(0);
        object = entry->object;
        value = func_0033A8F0(entry, arg1);
        node = entry->node;
        node->unk08 = value;
        node->object = object;
        node->unk10 = 0;
        func_00161B00(entry->unkB4->unk34, entry->node);
    }
    entry->object->vfunc8C(matrix);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AE720);
#endif

igRef<UnkObjList> func_002AE880(UnkRefArray *array) {
    return array->owner;
}

s32 func_002AE8B0(UnkStageEntry *entry, s32 arg1) {
    return func_003170D0(entry->unkC0, D_00473740, (void *)func_00318350, arg1);
}

/* Puts `entry` in the frame of the entry in `slot`. */
s32 func_002AE8D0(UnkStageEntry *entry, s32 slot) {
    igMatrix44f matrix;
    UnkPose pose;
    UnkStageEntry *other;
    f32 color[4];

    other = D_004869B0->entries[slot];
    if (other == NULL) {
        return 0;
    }
    if (!(other->pose.t.flags & 0xB) && !(entry->pose.t.flags & 0xB)) {
        return -1;
    }
    UnkTransform_copy(&pose.t, &other->pose.t);
    func_001D9F90(&pose.m, &other->pose.m);
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    func_002AFF50(&pose, color, 0, 0);
    func_002AFDA0(&pose, &matrix);
    func_002AFDA0(&entry->pose, &entry->pose.m);
    func_001D9B90(&entry->pose.m, &entry->pose.m, &matrix);
    return 1;
}

/* Puts `entry` between two stage entries (slots in the low and high halves of `pair`),
 * facing from the first to the second. */
#ifdef NON_MATCHING
s32 func_002AEA30(UnkStageEntry *entry, s32 pair) {
    igMatrix44f matrix;
    UnkPose pose;
    UnkVec4 dir;
    UnkStageEntry *a;
    UnkStageEntry *b;

    a = D_004869B0->entries[(u16)(pair & 0xFFFF)];
    b = D_004869B0->entries[(u16)(pair >> 16)];
    if (a == NULL || b == NULL) {
        return 0;
    }
    if (!(a->pose.t.flags & 0xB) && !(b->pose.t.flags & 0xB) && !(entry->pose.t.flags & 0xB)) {
        return -1;
    }
    dir.v[0] = b->pose.t.v[0] - a->pose.t.v[0];
    dir.v[1] = b->pose.t.v[1] - a->pose.t.v[1];
    dir.v[2] = b->pose.t.v[2] - a->pose.t.v[2];
    dir.v[3] = b->pose.t.v[3] - a->pose.t.v[3];
    dir.v[1] = 0;
    func_002AFD20(&pose);
    func_002B03F0(&pose, a, 0, 0);
    func_002B0BF0(&pose, &dir, 0, 0);
    func_002AFDA0(&pose, &matrix);
    func_002AFDA0(&entry->pose, &entry->pose.m);
    func_001D9B90(&entry->pose.m, &entry->pose.m, &matrix);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AEA30);
#endif

/* Places `entry` in front of the camera: `packed` holds four signed bytes, the x, y and z
 * offsets in the camera's frame and a scale change in percent; the entry gets the camera's
 * matrix turned by pi, moved by the offset, with its axes scaled. */
#ifdef NON_MATCHING
s32 func_002AEBA0(UnkStageEntry *entry, s32 packed) {
    igMatrix44f matrix;
    UnkVec4 offset;
    UnkVec4 moved;
    UnkVec3 axis;
    UnkVec4 *row;
    f32 scale;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    s32 i;
    u16 lo;
    u16 hi;

    offset.v[0] = 0;
    offset.v[1] = 0;
    offset.v[2] = 0;
    offset.v[3] = 0;
    lo = packed & 0xFFFF;
    hi = (packed >> 16) & 0xFFFF;
    offset.v[0] += (s8)(lo & 0xFF);
    offset.v[1] += (s8)((lo >> 8) & 0xFF);
    offset.v[2] += (s8)(hi & 0xFF);
    scale = 1.0f + (s8)((hi >> 8) & 0xFF) / 100.0f;
    func_001D9F90(&matrix, &func_002B4AB0(D_004877F0, D_004877F0->current)->m);
    row = (UnkVec4 *)matrix.m[3];
    x = row->v[0];
    y = row->v[1];
    z = row->v[2];
    w = row->v[3];
    func_001DD370(&offset, &offset, &matrix);
    row = (UnkVec4 *)matrix.m[1];
    axis.v[0] = row->v[0];
    axis.v[1] = row->v[1];
    axis.v[2] = row->v[2];
    UnkVec3_normalize(&axis);
    func_001DA850(&matrix, &axis, 3.141592f);
    moved.v[0] = offset.v[0] + x;
    moved.v[1] = offset.v[1] + y;
    moved.v[2] = offset.v[2] + z;
    moved.v[3] = offset.v[3] + w;
    row = (UnkVec4 *)matrix.m[3];
    row->v[0] = moved.v[0];
    row->v[1] = moved.v[1];
    row->v[2] = moved.v[2];
    row->v[3] = moved.v[3];
    for (i = 0; i < 3; i++) {
        row = (UnkVec4 *)matrix.m[i];
        axis.v[0] = row->v[0];
        axis.v[1] = row->v[1];
        axis.v[2] = row->v[2];
        UnkVec3_normalize(&axis);
        if (scale != 0.0f) {
            axis.v[0] *= scale;
            axis.v[1] *= scale;
            axis.v[2] *= scale;
        }
        row->v[0] = axis.v[0];
        row->v[1] = axis.v[1];
        row->v[2] = axis.v[2];
    }
    func_001D9F90(&entry->pose.m, &matrix);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AEBA0);
#endif

/* Turns `entry` to face the camera. */
s32 func_002AEF30(UnkStageEntry *entry) {
    UnkVec4 dir;
    igMatrix44f matrix;
    UnkVec3 axis;
    UnkVec4 *row;

    func_001D9F90(&matrix, &func_002B4AB0(D_004877F0, D_004877F0->current)->m);
    row = (UnkVec4 *)matrix.m[1];
    axis.v[0] = row->v[0];
    axis.v[1] = row->v[1];
    axis.v[2] = row->v[2];
    func_001DA850(&matrix, &axis, 3.141592f);
    func_001DD370(&dir, &D_00437420, &matrix);
    func_002B0BF0(&entry->pose, &dir, 0, 0);
    return 0;
}

/* Gives `entry` the camera's heading turned by pi. */
s32 func_002AEFE0(UnkStageEntry *entry) {
    f32 heading = func_002B0730(D_004877F8)->v[1];
    UnkVec4 *src = func_002B0730(&entry->pose);
    UnkVec4 angles;

    angles.v[0] = src->v[0];
    angles.v[1] = src->v[1];
    angles.v[2] = src->v[2];
    angles.v[3] = src->v[3];
    angles.v[1] = 3.141592f + heading;
    func_002B0870(&entry->pose, &angles, 0, 0);
    return 0;
}

/* Copies node `pair >> 16` of the entry in slot `pair & 0xFFFF` into `entry`'s matrix. */
#ifdef NON_MATCHING
s32 func_002AF070(UnkStageEntry *entry, u32 pair) {
    UnkStageEntry *src = D_004869B0->entries[pair & 0xFFFF];
    igMatrix44f matrix;

    func_0033A910(src, &matrix, (pair >> 16) & 0xFFFF);
    func_001D9F90(&entry->pose.m, &matrix);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AF070);
#endif

/* As func_002AF070, the position only. */
#ifdef NON_MATCHING
s32 func_002AF0F0(UnkStageEntry *entry, s32 pair) {
    UnkStageEntry *src = D_004869B0->entries[pair & 0xFFFF];
    igMatrix44f matrix;

    func_0033A910(src, &matrix, (pair >> 16) & 0xFFFF);
    *(UnkVec4 *)entry->pose.m.m[3] = *(UnkVec4 *)matrix.m[3];
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AF0F0);
#endif

/* As func_002AF070, the position, with the source entry's heading. */
#ifdef NON_MATCHING
s32 func_002AF190(UnkStageEntry *entry, s32 pair) {
    UnkStageEntry *src = D_004869B0->entries[pair & 0xFFFF];
    igMatrix44f matrix;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    func_0033A910(src, &matrix, (pair >> 16) & 0xFFFF);
    x = matrix.m[3][0];
    y = matrix.m[3][1];
    z = matrix.m[3][2];
    w = matrix.m[3][3];
    func_001D9A20(&entry->pose.m);
    func_001DA4B0(&entry->pose.m, 0.0f, func_002B0730(&src->pose)->v[1], 0.0f);
    entry->pose.m.m[3][0] = x;
    entry->pose.m.m[3][1] = y;
    entry->pose.m.m[3][2] = z;
    entry->pose.m.m[3][3] = w;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AF190);
#endif

/* UnkFader's constructor. */
UnkFader *func_002AF270(UnkFader *fader) {
    fader->target = -1;
    fader->slots[0].entry = -1;
    fader->slots[1].entry = -1;
    fader->slots[2].entry = -1;
    fader->slots[3].entry = -1;
    fader->slots[4].entry = -1;
    fader->slots[5].entry = -1;
    fader->slots[6].entry = -1;
    fader->slots[7].entry = -1;
    fader->interval = 0;
    fader->duration = 0;
    fader->timer = 0;
    fader->on = 0;
    fader->count = 0;
    fader->head = 0;
    fader->tail = 0;
    return fader;
}

/* UnkFader's deleting destructor: stops every live copy. */
#ifdef NON_MATCHING
UnkFader *func_002AF2D0(UnkFader *fader, s32 flags) {
    s32 i;

    if (fader) {
        for (i = 0; i < 8; i++) {
            UnkFadeSlot *slot = &fader->slots[i];
            if (slot->entry >= 0) {
                UnkStage_stopEntry(D_004869B0, slot->entry);
                slot->entry = -1;
            }
        }
        if ((s16)flags > 0) {
            func_0014F780(fader);
        }
    }
    return fader;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AF2D0);
#endif

void func_002AF3E0(UnkFader *fader, s32 target) {
    fader->target = target;
}

void func_002AF3F0(UnkFader *fader) {
    fader->on = 1;
    fader->timer = 0;
}

/* Makes a new copy of the fader's target entry; returns its slot. */
#ifdef NON_MATCHING
s32 func_002AF410(UnkFader *fader) {
    s32 slot;
    UnkStageEntry *target = D_004869B0->entries[fader->target];
    UnkStageEntry *entry;
    UnkTime time;

    slot = func_002AD940(D_004869B0, -1, func_0033A760(target), 0x20000020, target->unkB4);
    entry = D_004869B0->entries[slot];
    func_00339940(entry, 0x40000000);
    if (target->node) {
        time = D_00415170;
        if (entry->unkB4) {
            if (func_0033A790(entry, &time, 1) > 0) {
                igMatrix44f matrix(target->object->m);
                func_002AE720(entry, NULL, &matrix);
            }
        }
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AF410);
#endif

/* Misses on the div hazard nops and branch-likely choices (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Releases an entry: clears its 0x10000000 flag and marks its record (state 1) with 0x400. */
static inline void releaseEntry(s32 id) {
    if (id >= 0) {
        UnkStageEntry *entry = D_004869B0->entries[id];

        if (entry != NULL) {
            UnkStageClip *record;

            func_00338610(entry, 0x10000000, 1);
            record = &D_004869B0->clips[entry->clip];
            if (record->wait == 1) {
                record->flags |= 0x400;
            }
        }
    }
}

s32 func_002AF500(UnkFader *fader) {
    s32 i;

    if (fader->on) {
        if (fader->timer > D_004933A8) {
            fader->timer -= D_004933A8;
        } else {
            s32 next;

            fader->timer = 0;
            next = (fader->tail + 1) % fader->count;
            if (next != fader->head) {
                UnkFadeSlot *slot = &fader->slots[next];
                UnkStageEntry *entry;
                UnkStageEntry *target;

                if (slot->entry >= 0) {
                    releaseEntry(slot->entry);
                }
                slot->entry = func_002AF410(fader);
                fader->slots[next].alpha = 1.0f;
                entry = D_004869B0->entries[slot->entry];
                target = D_004869B0->entries[fader->target];
                if (entry != NULL && target != NULL) {
                    u8 color[4];

                    func_0033AC60(entry, fader->target);
                    func_00338EA0(entry, 1);
                    func_002B03F0(&entry->pose, target, 0, 0);
                    func_002B0870(&entry->pose, func_002B0730(&target->pose), 0, 0);
                    func_002AFF50(&entry->pose, &target->pose.t.v[8], 0, 0);
                    func_00339940(entry, 0x40000000);
                    color[0] = 0x40;
                    color[1] = 0x80;
                    color[2] = 0xFF;
                    color[3] = 128.0f;
                    func_00339E10(entry, color, 0, 0);
                    fader->tail = next;
                }
            }
            fader->timer = fader->interval;
        }
    }

    for (i = fader->head;; i++) {
        s32 count = fader->count;
        UnkFadeSlot *slot;

        i %= count;
        slot = &fader->slots[i];
        if (slot->entry >= 0) {
            UnkStageEntry *entry = D_004869B0->entries[slot->entry];

            if (entry != NULL) {
                f32 step = 1.0f * D_004933A8;
                f32 alpha = slot->alpha - step / fader->duration;

                if (alpha <= 0.0f) {
                    fader->head = (fader->head + 1) % count;
                    releaseEntry(slot->entry);
                    slot->entry = -1;
                } else {
                    slot->alpha = alpha;
                    func_0033A190(entry, (s32)(128.0f * alpha), 0, 0);
                }
            }
        }
        if (i == fader->tail) {
            break;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AF500);
#endif

/* Sets the color of the scene's first drawable from game flag 0x454. */
s32 func_002AF8A0(UnkStage *stage) {
    if (stage->unk7618) {
        if (func_00318890(0x454)) {
            D_00470B30->list->data[0]->unk5C(0xCB7355);
        } else {
            D_00470B30->list->data[0]->unk5C(0x3F940A);
        }
    }
    return 0;
}

/* Misses on the loop induction variable and short-loop padding (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Returns the first id in 0xE000..0xEFFF that no entry uses, or 0xFFFF. */
u16 func_002AF930(void) {
    s32 id;
    s32 i;

    for (id = 0xE000; id < 0xF000; id++) {
        for (i = 0; i < 256; i++) {
            UnkStageEntry *entry = D_004869B0->entries[i];

            if (entry != NULL && entry->id == id) {
                break;
            }
        }
        if (i == 256) {
            return id;
        }
    }
    return 0xFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AF930);
#endif

/* The game's compiler compares the u16 with slt and biases the switch with lui/ori/add;
 * 2.3-991202 uses sltu and two addi (mechanism 1, docs/hard-functions.md). */
#ifdef NON_MATCHING
/* The id of one of eight slots (0xF000-0xF007); other ids below 0xE000 pass through and
 * 0xE000-0xEFFF give 0xFFFF. */
u16 func_002AF9B0(u16 id) {
    if (id < 0xE000) {
        return id;
    }
    if (id < 0xF000) {
        return 0xFFFF;
    }
    switch (id) {
    case 0xF000:
        return D_0048FDB4;
    case 0xF001:
        return D_0048FDB8;
    case 0xF002:
        return D_0048FDBC;
    case 0xF003:
        return D_0048FDC0;
    case 0xF004:
        return D_0048FDC4;
    case 0xF005:
        return D_0048FDC8;
    case 0xF006:
        return D_0048FDCC;
    case 0xF007:
        return D_0048FDD0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AF9B0);
#endif

/* Mechanism 1 as func_002AF9B0. */
#ifdef NON_MATCHING
/* Stores an id of 0xE000-0xEFFF in one of the eight slots. */
void func_002AFAA0(u16 id, u16 slot) {
    if (id >= 0xE000 && id < 0xF000) {
        switch (slot) {
        case 0xF000:
            D_0048FDB4 = id;
            break;
        case 0xF001:
            D_0048FDB8 = id;
            break;
        case 0xF002:
            D_0048FDBC = id;
            break;
        case 0xF003:
            D_0048FDC0 = id;
            break;
        case 0xF004:
            D_0048FDC4 = id;
            break;
        case 0xF005:
            D_0048FDC8 = id;
            break;
        case 0xF006:
            D_0048FDCC = id;
            break;
        case 0xF007:
            D_0048FDD0 = id;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AFAA0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AFB60);

INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AFB80);

u8 *func_002AFC00(u8 *obj) {
    *obj = 0;
    return obj;
}
