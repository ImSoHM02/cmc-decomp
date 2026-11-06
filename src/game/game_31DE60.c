#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igFrustCullTraversal.h"
#include "game/anim.h"

/* The unit manager D_004FE0D0 (0x1904 bytes: 0x500 unit pointers, 0x140 model pointers,
 * a count at 0x1902) and the units' animated values. Compiled as C++ (configure.py), so
 * functions that keep their func_XXXXXXXX names are declared extern "C". */

/* A model (D_004FE0D0->models): flags at 0x00, bits 13-15 a phase that func_0031DE60
 * advances from 1 or 2 to the next. */
typedef struct UnkModel {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 id;
} UnkModel;

/* A unit's 0x10-byte value block (func_0031EC00, func_0031EFE0, func_0031F010). */
typedef struct UnkUnitBlock {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 value;
} UnkUnitBlock;

typedef struct UnkRGBA {
    u8 r, g, b, a;
} UnkRGBA;

/* A colour that is scaled by its parent's (func_0031F830): red, green and blue by
 * parent / 205, alpha by parent / 128. */
typedef struct UnkColorNode {
    /* 0x00 */ UnkRGBA color;
    /* 0x04 */ u32 flags;
    /* 0x08 */ struct UnkColorNode *parent;
} UnkColorNode;

typedef struct UnkUnit {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ s32 unk38;
    /* 0x3C */ char pad3C[4];
    /* 0x40 */ s32 unk40;
    /* 0x44 */ struct UnkUnit *self;
    /* 0x48 */ u32 flags48;
    /* 0x4C */ char pad4C[0x70];
    /* 0xBC */ u16 model;
    /* 0xBE */ u16 unkBE;
    /* 0xC0 */ u16 unkC0;
    /* 0xC2 */ u16 unkC2;
    /* 0xC4 */ char padC4[0x10];
    /* 0xD4 */ s32 unkD4;
    /* 0xD8 */ char padD8[4];
    /* 0xDC */ UnkUnitBlock *block;
} UnkUnit;

typedef struct UnkUnitMgr {
    /* 0x0000 */ UnkUnit *units[0x500];
    /* 0x1400 */ UnkModel *models[0x140];
    /* 0x1900 */ u16 unk1900;
    /* 0x1902 */ u16 unk1902;
} UnkUnitMgr;

/* A light (0x2C bytes; eight in UnkScene from 0x18478, the last one the ambient light). */
typedef struct UnkLight {
    /* 0x00 */ s32 value[4];
    /* 0x10 */ UnkRGBA colors[4];
    /* 0x20 */ u32 flags;
    /* 0x24 */ u32 unk24;
    /* 0x28 */ s32 unk28;
} UnkLight;

typedef struct UnkLightSet {
    /* 0x000 */ UnkLight lights[8];
    /* 0x160 */ union {
        u32 flags; /* bits 0-7 the lights that are on, 0x10000 animating */
        u8 on;
    };
} UnkLightSet;

/* The renderer object at UnkScene 0x94 (virtual functions by their vtable offset). */
class UnkRenderer : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void * vfunc60(const char *name);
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
    virtual void vfuncD8();
    virtual void vfuncDC();
    virtual void vfuncE0();
    virtual void vfuncE4(void *vertices);
    virtual void vfuncE8(s32 arg);
    virtual void vfuncEC();
    virtual void vfuncF0();
    virtual void vfuncF4(void *vertices);
    virtual void vfuncF8();
    virtual void vfuncFC();
    virtual void vfunc100();
    virtual void vfunc104();
    virtual void vfunc108();
    virtual void vfunc10C();
    virtual void vfunc110(s32 arg1, u16 arg2, u16 arg3);
    virtual void vfunc114();
    virtual void vfunc118();
    virtual void vfunc11C(s32 arg1, u16 arg2, u16 arg3, s32 arg4);
    virtual void vfunc120(s32 arg);
    virtual void vfunc124();
    virtual void vfunc128();
    virtual void vfunc12C();
    virtual void vfunc130();
    virtual void vfunc134();
    virtual void vfunc138();
    virtual void vfunc13C();
    virtual void vfunc140();
    virtual void vfunc144();
    virtual void vfunc148();
    virtual void vfunc14C();
    virtual void vfunc150();
    virtual void vfunc154();
    virtual void vfunc158();
    virtual void vfunc15C();
    virtual void vfunc160();
    virtual void vfunc164();
    virtual void vfunc168();
    virtual void vfunc16C();
    virtual void vfunc170();
    virtual void vfunc174();
    virtual void vfunc178();
    virtual void vfunc17C();
    virtual void vfunc180();
    virtual void vfunc184();
    virtual void vfunc188();
    virtual void vfunc18C();
    virtual void vfunc190();
    virtual void vfunc194();
    virtual void vfunc198();
    virtual void vfunc19C();
    virtual void vfunc1A0();
    virtual void vfunc1A4();
    virtual void vfunc1A8();
    virtual void vfunc1AC();
    virtual void vfunc1B0();
    virtual void vfunc1B4();
    virtual void vfunc1B8();
    virtual void vfunc1BC();
    virtual void vfunc1C0(void *arg);
    virtual void vfunc1C4();
    virtual void vfunc1C8(s32 arg1, s32 arg2);
    virtual void vfunc1CC();
    virtual void vfunc1D0();
    virtual void vfunc1D4();
    virtual void vfunc1D8();
    virtual void vfunc1DC();
    virtual void vfunc1E0();
    virtual void vfunc1E4();
    virtual void vfunc1E8();
    virtual void vfunc1EC();
    virtual void vfunc1F0(s32 arg1, s32 arg2);
    virtual void vfunc1F4();
    virtual void vfunc1F8();
    virtual void vfunc1FC();
    virtual void vfunc200();
    virtual void vfunc204();
    virtual void vfunc208();
    virtual void vfunc20C();
    virtual void vfunc210();
    virtual void vfunc214();
    virtual void vfunc218();
    virtual void vfunc21C();
    virtual void vfunc220();
    virtual void vfunc224();
    virtual void vfunc228();
    virtual void vfunc22C();
    virtual void vfunc230();
    virtual void vfunc234();
    virtual void vfunc238();
    virtual void vfunc23C();
    virtual void vfunc240();
    virtual void vfunc244();
    virtual void vfunc248();
    virtual void vfunc24C();
    virtual void vfunc250();
    virtual void vfunc254(s32 arg);
    virtual void vfunc258();
    virtual void vfunc25C(s32 arg);
    virtual void vfunc260();
    virtual void vfunc264(s32 arg);
    virtual void vfunc268();
    virtual void vfunc26C();
    virtual void vfunc270();
    virtual void vfunc274();
    virtual void vfunc278();
    virtual void vfunc27C();
    virtual void vfunc280();
    virtual void vfunc284();
    virtual void vfunc288();
    virtual void vfunc28C();
    virtual void vfunc290();
    virtual void vfunc294();
    virtual void vfunc298();
    virtual void vfunc29C();
    virtual void vfunc2A0();
    virtual void vfunc2A4();
    virtual void vfunc2A8();
    virtual void vfunc2AC();
    virtual void vfunc2B0();
    virtual void vfunc2B4();
    virtual void vfunc2B8();
    virtual void vfunc2BC(u32 color);
    virtual void vfunc2C0();
    virtual void vfunc2C4();
    virtual void vfunc2C8();
    virtual void vfunc2CC();
    virtual void vfunc2D0();
    virtual void vfunc2D4();
    virtual void vfunc2D8();
    virtual void vfunc2DC();
    virtual void vfunc2E0();
    virtual void vfunc2E4();
    virtual void vfunc2E8();
    virtual void vfunc2EC();
    virtual void vfunc2F0();
    virtual void vfunc2F4();
    virtual void vfunc2F8();
    virtual void vfunc2FC();
    virtual void vfunc300();
    virtual void vfunc304();
    virtual void vfunc308();
    virtual void vfunc30C();
    virtual void vfunc310();
    virtual void vfunc314();
    virtual void vfunc318();
    virtual void vfunc31C();
    virtual void vfunc320(s32 arg1, void *arg2);
    virtual void vfunc324();
    virtual void vfunc328();
    virtual void vfunc32C();
    virtual void vfunc330();
    virtual void vfunc334();
    virtual void vfunc338();
    virtual void vfunc33C();
    virtual void vfunc340();
    virtual void vfunc344();
    virtual void vfunc348();
    virtual void vfunc34C();
    virtual void vfunc350();
    virtual void vfunc354();
    virtual void vfunc358(s32 arg);
    virtual void vfunc35C();
    virtual void vfunc360();
    virtual void vfunc364();
    virtual void vfunc368(f32 arg);
    virtual void vfunc36C();
    virtual void vfunc370();
    virtual void vfunc374();
    virtual void vfunc378();
    virtual void vfunc37C();
    virtual void vfunc380();
    virtual void vfunc384();
    virtual void vfunc388();
    virtual void vfunc38C();
    virtual void vfunc390();
    virtual void vfunc394();
    virtual void vfunc398();
    virtual void vfunc39C();
    virtual void vfunc3A0();
    virtual void vfunc3A4();
    virtual void vfunc3A8();
    virtual void vfunc3AC();
    virtual void vfunc3B0();
    virtual void vfunc3B4();
    virtual void vfunc3B8();
    virtual void vfunc3BC();
    virtual void vfunc3C0();
    virtual void vfunc3C4();
    virtual void vfunc3C8();
    virtual void vfunc3CC();
    virtual void vfunc3D0();
    virtual void vfunc3D4();
    virtual void vfunc3D8();
    virtual void vfunc3DC();
    virtual void vfunc3E0();
    virtual void vfunc3E4();
    virtual void vfunc3E8();
    virtual void vfunc3EC();
    virtual void vfunc3F0();
    virtual void vfunc3F4();
    virtual void vfunc3F8();
    virtual void vfunc3FC();
    virtual void vfunc400();
    virtual void vfunc404();
    virtual void vfunc408(s32 arg1, s32 arg2);
};

/* A view of igVertexArray with the one virtual function used here (slot 0x58: sets the
 * vertex format, the vertex count, an access mode and the visual context). */
class UnkVertexArray : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58(u32 *format, s32 count, s32 access, UnkRenderer *context);
};

/* The scene's double-buffered vertex arrays (UnkScene 0x18448; func_00321470 destroys the
 * members in reverse order, the two arrays with different element destructors). */
typedef struct UnkVertexBuffers {
    /* 0x00 */ igRef<UnkVertexArray> arrays1[2];
    /* 0x08 */ igRef<UnkVertexArray> arrays0[2];
    /* 0x10 */ igRef<UnkVertexArray> vertices;
} UnkVertexBuffers;

/* A draw command (0x30 bytes; UnkScene keeps them from 0x43C, func_00322640 makes one,
 * func_0031FDC0 draws one). */
typedef struct UnkDrawState {
    /* 0x00 */ s32 index; /* the light, or -1 */
    /* 0x04 */ struct UnkDrawState *next;
    /* 0x08 */ s32 type;
    /* 0x0C */ void *user;
    /* 0x10 */ s32 prim; /* low half a primitive count, else a type in the high half */
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u32 flags;
    /* 0x20 */ s32 texture;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 (*callback)(struct UnkDrawState *state);
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ char pad2D[3];
} UnkDrawState;

/* The attribute state an UnkAttr points to (0x0C flags, 0x4C mode). */
typedef struct UnkAttrState {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u32 flags;
    /* 0x10 */ char pad10[0x3C];
    /* 0x4C */ s32 mode;
} UnkAttrState;

/* A view of the scene's 11 igFrustCullTraversal objects (UnkScene 0xC8). */
class UnkAttr : public igObject {
public:
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual void vfunc64();
    virtual void vfunc68(UnkRenderer *context);
    /* 0x08 */ char pad08[0x3C];
    /* 0x44 */ UnkAttrState *state;
    /* 0x48 */ char pad48[0x9C];
    /* 0xE4 */ u32 flagsE4;
};

/* The scene object D_00486518 (size unknown; offsets above 0x18000). */
typedef struct UnkScene {
    /* 0x00000 */ char matrix00[0x40];
    /* 0x00040 */ char matrix40[0x40];
    /* 0x00080 */ char unk80[0x10];
    /* 0x00090 */ igObjectRef ref90;
    /* 0x00094 */ igRef<UnkRenderer> renderer;
    /* 0x00098 */ igObject *obj98;
    /* 0x0009C */ igRef<igAttrSet> attrSets[11];
    /* 0x000C8 */ igRef<UnkAttr> attrs[11];
    /* 0x000F4 */ char pad000F4[4];
    /* 0x000F8 */ s32 unkF8[11];
    /* 0x00124 */ igObjectRef ref124;
    /* 0x00128 */ igObjectRef ref128;
    /* 0x0012C */ igObjectRef unk12C;
    /* 0x00130 */ igObjectRef unk130;
    /* 0x00134 */ igObjectRef unk134;
    /* 0x00138 */ u8 unk138;
    /* 0x00139 */ char pad00139[3];
    /* 0x0013C */ UnkDrawState *others[64];
    /* 0x0023C */ UnkDrawState *heads[64];
    /* 0x0033C */ UnkDrawState *tails[64];
    /* 0x0043C */ UnkDrawState cmds[0x800];
    /* 0x1843C */ u16 cmdCount;
    /* 0x1843E */ char pad1843E[2];
    /* 0x18440 */ igRef<UnkVertexArray> vertices1;
    /* 0x18444 */ u16 count1;
    /* 0x18446 */ char pad18446[2];
    /* 0x18448 */ UnkVertexBuffers buffers;
    /* 0x1845C */ u16 buffer;
    /* 0x1845E */ u16 vertexCount;
    /* 0x18460 */ igRef<UnkVertexArray> screenVertices;
    /* 0x18464 */ u16 lightMask;
    /* 0x18466 */ char pad18466[2];
    /* 0x18468 */ u32 flags18468; /* bit 31: the clear colour is animating */
    /* 0x1846C */ UnkRGBA clear;
    /* 0x18470 */ char pad18470[4];
    /* 0x18474 */ s32 unk18474;
    /* 0x18478 */ UnkLightSet lights;
} UnkScene;

/* A screen sprite (func_003229E0 constructs, func_00322A80 deletes): a quad of four vec4
 * corners at 0x38, its size at 0x88, two members at 0xA0 (destructor func_00106D50). */
typedef struct UnkVec4f {
    f32 x, y, z, w;
} UnkVec4f;

typedef struct UnkSprite {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ f32 unk08;
    /* 0x0C */ char pad0C[0x28];
    /* 0x34 */ s32 unk34;
    /* 0x38 */ UnkVec4f corners[4];
    /* 0x78 */ UnkVec4f center;
    /* 0x88 */ u16 width;
    /* 0x8A */ u16 height;
    /* 0x8C */ u16 texWidth;
    /* 0x8E */ u16 texHeight;
    /* 0x90 */ UnkRGBA colors[4];
    /* 0xA0 */ igRef<UnkVertexArray> refs[2];
    /* 0xA8 */ u16 unkA8;
    /* 0xAA */ char padAA[2];
    /* 0xAC */ s32 unkAC;
} UnkSprite;

/* The global at D_004FE0B8: the memory pool new scene objects come from at 0x44. */
typedef struct UnkPoolHolder {
    /* 0x00 */ char pad00[0x44];
    /* 0x44 */ igMemoryPool *pool;
} UnkPoolHolder;

/* One counted reference (func_003213D0 is its deleting destructor). */
typedef struct UnkRefHolder {
    igObjectRef ref;
} UnkRefHolder;

typedef struct UnkSlot4 {
    /* 0x00 */ s32 value;
} UnkSlot4;

extern "C" {

extern UnkScene *D_00486518;
void func_0031DC70(UnkUnitMgr *mgr, UnkUnit **units, s32 count);
void func_0031E0E0(UnkUnitMgr *mgr, UnkUnit **units, u16 base, u16 first, s32 count);
}

/* Whether two units need separate draw batches (their 0xD4, 0xC2, 0x38 or flag bits 28-30
 * differ); inlined in func_0031DED0. */
static inline bool UnkUnit_newBatch(UnkUnit *a, UnkUnit *b) {
    if (a->unkD4 == b->unkD4) {
        if (a->unkC2 == b->unkC2 && a->unk38 == b->unk38) {
            if (((a->flags48 ^ b->flags48) & 0x70000000) == 0) {
                return false;
            }
        }
        return true;
    }
    return true;
}

/* Takes `count` vertices from the scene's vertex counter and returns the first (both of
 * func_0031DED0's batch calls). */
static inline u16 UnkScene_takeVertices(u16 count) {
    u16 *counter = &D_00486518->vertexCount;
    u16 first = *counter;
    *counter = first + count;
    return first;
}

extern "C" {
extern u32 D_004FE0D8;
extern UnkPoolHolder *D_004FE0B8;
void func_001004F0(void *p);
s32 func_00160B00(igObject *object, igMetaObject *meta);
void func_001B3F80(igObject *context, s32 arg);
void func_00321F60(UnkScene *scene, u32 bits);
s32 func_002B76A0(s32 n);
void func_002AFD20(void *pose);
void *func_00319640(void *owner, s32 arg1, u32 size, s32 align);
void func_0014F610(void *p);
void func_0033FBD0(void *object);
void func_00376150(void *object);
void func_0031EC60(UnkUnit *unit);

void func_00161B00(void *list, void *item);
void func_00213830(UnkAttr *attr, f32 value);
void func_00213880(UnkAttr *attr, f32 value);
void func_001EA350(void);
void func_0010A3D0(void);
void func_00227E90(void);
void func_00100270(void *array, void (*ctor)(void), void (*dtor)(void), u32 size, u32 count);
void func_002AFC10(UnkRGBA *color, s32 arg1, s32 arg2, s32 arg3);
void func_00100200(void *array, void (*dtor)(void), u32 size, u32 count);
void func_00106D50(void);
void func_001C3BE0(igObject *context, s32 arg1, s32 arg2);
void func_00322DA0(struct UnkSprite *sprite, s32 arg);
extern char D_00441A60[];
void func_00316CA0(void *vertices, u16 start, f32 *rect, UnkRGBA *colors, s32 arg, f32 z);
extern s32 D_004419E0[][2];
extern s32 D_004419E4[][2];
void func_001B8B80(void *attr, s32 arg);
void func_001B8B90(void *attr, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u32 D_00441A00[11];
void func_00214250(void *object, s32 arg);
void func_00214590(void *object, s32 arg);
s32 func_002B5E80(void *value);
void func_00321BA0(UnkScene *scene);
void func_003219C0(UnkScene *scene);
}

/* The object if it is an igPsx2VisualContext, else NULL. */
static inline igObject *UnkScene_psx2Context(igObject *object) {
    if (object && func_00160B00(object, igPsx2VisualContext::_Meta)) {
        return object;
    }
    return NULL;
}

extern "C" {

void *memcpy(void *dst, const void *src, u32 n);
void func_002B5F50(void *value);
s32 func_002B5EE0(u32 start, u32 end);
void func_003200A0(s32 index, UnkRGBA *color, s32 frames, s32 packed);

extern UnkUnitMgr *D_004FE0D0;

void *memset(void *dst, int c, u32 n);
void *func_0014F420(u32 size);
void func_0014F780(void *p);
void func_002B6000(u32 start, u32 end);
/* base and target are addresses passed as integers (the game sets a2 and a3 before a1). */
void func_002B4E30(void *value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);
void func_002B6360(void *value, void (*callback)(void *, UnkColorNode *), void *arg);
UnkUnitMgr *func_0031D580(UnkUnitMgr *mgr);
void func_0031D610(UnkUnitMgr *mgr, s32 flags);

void func_0031DE60(UnkUnitMgr *mgr);
s32 func_0031EA60(UnkUnitMgr *mgr, s32 count);
s32 func_0031EAB0(UnkUnitMgr *mgr);
void func_0031EB70(void);
void func_0031EBB0(void);
UnkUnitBlock *func_0031EC00(UnkUnit *unit);
UnkUnitBlock *func_0031EFE0(UnkUnitBlock *block);
UnkUnitBlock *func_0031F010(UnkUnitBlock *block, s32 flags);
void func_0031F070(UnkUnitBlock *block, f32 x, f32 y, s32 arg1, s32 arg2, u32 flags);
void func_0031F0F0(UnkUnitBlock *block, f32 start, f32 target, u32 frames, s32 mode);
void func_0031F700(UnkColorNode *node, UnkRGBA *color, s32 frames, s32 packed);
void func_0031F820(void *value, UnkColorNode *node);
void func_0031F830(UnkColorNode *node, UnkRGBA *out);
UnkRGBA *func_0031FA10(UnkRGBA *color);
void func_0031FD70(void *value, UnkColorNode *nodes);
void func_0031FDB0(void **slot, void *value);
void func_0031FF90(s32 index, s32 *value, s32 frames, s32 packed);
void func_00320430(s32 index, u8 alpha, s32 frames, s32 packed);
void func_003204E0(s32 index, u32 bits);
void func_00320530(s32 index, u32 value, s32 frames, u16 count);
void func_00320610(s32 index, s32 value);
void func_00320810(void);
void func_00320930(void);
void func_00320640(void);
void func_0031FDC0(UnkDrawState *state);
UnkRefHolder *func_003213D0(UnkRefHolder *holder, s32 flags);
UnkSlot4 *func_00321450(UnkSlot4 *slot);
UnkSlot4 *func_00321460(UnkSlot4 *slot);
void func_00321910(UnkScene *scene);
void func_00321990(UnkScene *scene);
void func_00321C30(UnkScene *scene, s32 index);
void func_00321C90(UnkScene *scene, s32 index);
void func_00321CF0(UnkScene *scene);
void func_00321D60(UnkScene *scene, s32 index);
void func_00321DB0(UnkScene *scene);
void func_00321EC0(UnkScene *scene, s32 index, s32 arg);
void func_00321EE0(UnkScene *scene, s32 index, s32 arg);
void func_00321F00(UnkScene *scene, UnkRGBA *target, s32 arg2, s32 arg4);
void func_003224B0(UnkScene *scene);
void func_00322500(UnkScene *scene, s32 list, UnkDrawState *cmd);
void func_00322590(UnkScene *scene, s32 list, UnkDrawState *cmd);
UnkDrawState *func_00322640(UnkScene *scene, u32 list, s32 index, UnkRGBA *colors, u32 flags, f32 x, f32 y, f32 w, f32 h, f32 z);
void func_00322940(UnkScene *scene, UnkRGBA *colors);
UnkSprite *func_00322A80(UnkSprite *sprite, s32 flags);
void func_00322F80(UnkSprite *sprite, s32 arg);
s32 func_00322FC0(UnkDrawState *state);
void func_00322BC0(UnkSprite *sprite, u32 width, u32 height);
UnkUnit *func_0031E9E0(UnkUnitMgr *mgr, s32 id);
s32 func_0031EAF0(UnkUnitMgr *mgr, s32 id);
void func_0031FA20(UnkColorNode *nodes, UnkRGBA *color, s32 frames, s32 packed);
void func_0031FC20(UnkColorNode *nodes, UnkRGBA *colors, s32 frames, s32 packed);
void func_00320250(s32 index, UnkRGBA *colors, s32 frames, s32 packed);
void func_00322AF0(UnkSprite *sprite, s32 corner, s32 arg2, s32 arg3, s32 arg4);
igRef<UnkVertexArray> func_00322760(UnkScene *scene, u32 flags, s32 count);
UnkSprite *func_003229E0(UnkSprite *sprite, s32 arg);
u16 func_00322090(UnkScene *scene, s32 light);
void func_0031DED0(UnkUnitMgr *mgr, UnkUnit **units, s32 count, s32 sort);
void func_00322340(UnkScene *scene);
UnkScene *func_00321470(UnkScene *scene, s32 flags);
/* unit prototypes end */

}

#ifdef NON_MATCHING
void func_0031DE60(UnkUnitMgr *mgr) {
    s32 i;
    for (i = 0; i < 0x140; i++) {
        UnkModel *model = mgr->models[i];
        if (model) {
            u32 phase = model->flags & 0xE000;
            if (phase >= 0x2000 && phase <= 0x4000) {
                model->flags = (model->flags & ~0xE000) | ((model->flags + 0x2000) & 0xE000);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031DE60);
#endif

#ifdef NON_MATCHING
void func_0031DED0(UnkUnitMgr *mgr, UnkUnit **units, s32 count, s32 sort) {
    UnkRenderer *renderer;
    u16 base;
    UnkUnit *prev;
    s32 start;
    s32 i;
    if (sort) {
        func_0031DC70(mgr, units, count);
    }
    renderer = D_00486518->renderer;
    renderer->vfuncE4(D_00486518->buffers.vertices);
    base = mgr->unk1902;
    prev = NULL;
    start = 0;
    for (i = 0; i < count; i++) {
        UnkUnit *unit = units[i];
        if (prev && UnkUnit_newBatch(prev, unit)) {
            func_0031E0E0(mgr, &units[start], base, UnkScene_takeVertices((i - start) * 4), i - start);
            start = i;
        }
        prev = unit;
    }
    renderer->vfuncE4(D_00486518->buffers.vertices);
    func_0031E0E0(mgr, &units[start], base, UnkScene_takeVertices((i - start) * 4), i - start);
    mgr->unk1902 += count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031DED0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031E0E0);

#ifdef NON_MATCHING
UnkUnit *func_0031E9E0(UnkUnitMgr *mgr, s32 id) {
    UnkUnitMgr *units = D_004FE0D0;
    s32 i;
    for (i = 0; i < 0x500; i++) {
        UnkUnit *unit = mgr->units[i];
        if (unit && units->models[unit->model]->id == id) {
            return mgr->units[i];
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031E9E0);
#endif

#ifdef NON_MATCHING
s32 func_0031EA60(UnkUnitMgr *mgr, s32 count) {
    s32 i;
    if (count > 0x500) {
        count = 0x4FF;
    }
    for (i = count - 1; i >= 0; i--) {
        if (mgr->units[i] == NULL) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031EA60);
#endif

#ifdef NON_MATCHING
s32 func_0031EAB0(UnkUnitMgr *mgr) {
    s32 i;
    for (i = 0x4FF; i >= 0; i--) {
        if (mgr->units[i] == NULL) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031EAB0);
#endif

#ifdef NON_MATCHING
s32 func_0031EAF0(UnkUnitMgr *mgr, s32 id) {
    UnkUnitMgr *units = D_004FE0D0;
    s32 i;
    for (i = 0; i < 0x500; i++) {
        UnkUnit *unit = mgr->units[i];
        if (unit && units->models[unit->model]->id == id) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031EAF0);
#endif

void func_0031EB70(void) {
    UnkUnitMgr *mgr = (UnkUnitMgr *)func_0014F420(0x1904);
    if (mgr) {
        func_0031D580(mgr);
    }
    D_004FE0D0 = mgr;
}

void func_0031EBB0(void) {
    UnkUnitMgr *mgr = D_004FE0D0;
    if (mgr) {
        func_0031D610(mgr, 0);
        func_0014F780(mgr);
    }
    D_004FE0D0 = NULL;
}

UnkUnitBlock *func_0031EC00(UnkUnit *unit) {
    UnkUnitBlock *mem = (UnkUnitBlock *)func_0014F420(0x10);
    UnkUnitBlock *block = mem;
    if (mem) {
        block = func_0031EFE0(mem);
    }
    unit->block = block;
    unit->unk40 = 1;
    unit->self = unit;
    unit->unk38 = -1;
    return unit->block;
}

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031EC60);

UnkUnitBlock *func_0031EFE0(UnkUnitBlock *block) {
    memset(block, 0, 0x10);
    return block;
}

UnkUnitBlock *func_0031F010(UnkUnitBlock *block, s32 flags) {
    if (block) {
        func_002B6000((u32)block, (u32)(block + 1));
        if ((s16)flags > 0) {
            func_0014F780(block);
        }
    }
    return block;
}

void func_0031F070(UnkUnitBlock *block, f32 x, f32 y, s32 arg1, s32 arg2, u32 flags) {
    block->flags |= flags;
    func_002B61D0(&block->x, &x, arg1, 7, arg2);
    func_002B61D0(&block->y, &y, arg1, 7, arg2);
}

void func_0031F0F0(UnkUnitBlock *block, f32 start, f32 target, u32 frames, s32 mode) {
    func_002B6000((u32)&block->value, (u32)(block + 1));
    if (frames == 0) {
        block->value = target;
    }
    func_002B4E30(&block->value, 0, (u32)&start, (u32)&target, 7, 0, mode, frames);
}

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031F1A0);

#ifdef NON_MATCHING
void func_0031F700(UnkColorNode *node, UnkRGBA *color, s32 frames, s32 packed) {
    UnkRGBA target;
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    target.r = color->r;
    target.g = color->g;
    target.b = color->b;
    target.a = color->a;
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)node, (u32)&node->flags);
    }
    if (frames == 0) {
        node->color = target;
    } else {
        func_002B4E30(node, 0, (u32)node, (u32)&target, 2, count, mode | 0x8000, frames);
        func_002B6360(node, func_0031F820, node);
    }
    node->flags |= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031F700);
#endif

void func_0031F820(void *value, UnkColorNode *node) {
    node->flags |= 1;
}

#ifdef NON_MATCHING
/* The game inlines the recursive call once (its out-of-line constructor call is in the
 * inner copy only); this is that form written out. */
void func_0031F830(UnkColorNode *node, UnkRGBA *out) {
    UnkColorNode *parent;
    out->r = node->color.r;
    out->g = node->color.g;
    out->b = node->color.b;
    out->a = node->color.a;
    parent = node->parent;
    if (parent) {
        u8 r = parent->color.r;
        u8 g = parent->color.g;
        u8 b = parent->color.b;
        u8 a = parent->color.a;
        if (parent->parent) {
            UnkRGBA up;
            func_0031FA10(&up);
            func_0031F830(parent->parent, &up);
            r = r * up.r / 205;
            g = g * up.g / 205;
            b = b * up.b / 205;
            a = a * up.a / 128;
        }
        out->r = out->r * r / 205;
        out->g = out->g * g / 205;
        out->b = out->b * b / 205;
        out->a = out->a * a / 128;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031F830);
#endif

UnkRGBA *func_0031FA10(UnkRGBA *color) {
    return color;
}

#ifdef NON_MATCHING
void func_0031FA20(UnkColorNode *nodes, UnkRGBA *color, s32 frames, s32 packed) {
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    s32 i;
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)nodes, (u32)&nodes[4]);
    }
    if (frames == 0) {
        nodes[0].color = *color;
        nodes[1].color = *color;
        nodes[2].color = *color;
        nodes[3].color = *color;
    } else {
        UnkRGBA from[4];
        UnkRGBA to[4];
        for (i = 0; i < 4; i++) {
            from[i] = nodes[i].color;
        }
        to[0] = *color;
        to[1] = *color;
        to[2] = *color;
        to[3] = *color;
        func_002B4E30(nodes, 0, (u32)from, (u32)to, 14, count, mode | 0x8000, frames);
        func_002B6360(nodes, func_0031FD70, nodes);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031FA20);
#endif

#ifdef NON_MATCHING
void func_0031FC20(UnkColorNode *nodes, UnkRGBA *colors, s32 frames, s32 packed) {
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    s32 i;
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)nodes, (u32)&nodes[4]);
    }
    if (frames == 0) {
        for (i = 0; i < 4; i++) {
            nodes[i].color = colors[i];
        }
    } else {
        UnkRGBA from[4];
        for (i = 0; i < 4; i++) {
            from[i] = nodes[i].color;
        }
        func_002B4E30(nodes, 0, (u32)from, (u32)colors, 14, count, mode | 0x8000, frames);
        func_002B6360(nodes, func_0031FD70, nodes);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031FC20);
#endif

void func_0031FD70(void *value, UnkColorNode *nodes) {
    nodes[0].flags |= 1;
    nodes[1].flags |= 1;
    nodes[2].flags |= 1;
    nodes[3].flags |= 1;
}

void func_0031FDB0(void **slot, void *value) {
    *slot = value;
}

void func_0031FDC0(UnkDrawState *state) {
    UnkRenderer *renderer = D_00486518->renderer;
    if ((state->flags ^ D_004FE0D8) & 0x60000000) {
        func_00321F60(D_00486518, state->flags & 0x60000000);
        D_004FE0D8 = state->flags & 0x60000000;
    }
    if (state->texture != -1) {
        renderer->vfunc1F0(state->texture, 0);
        {
            igObjectRef context = UnkScene_psx2Context(renderer);
            if (context._ptr) {
                igObjectRef::addRef(context._ptr);
            }
            if (state->unk24 >= 0) {
                func_001B3F80(context, state->unk24);
            }
            renderer->vfunc1C8(0, 1);
        }
    } else {
        renderer->vfunc1C8(0, 0);
    }
    if (state->callback == NULL || !state->callback(state)) {
        if (state->prim & 0xFFFF) {
            renderer->vfunc110(state->prim, state->unk16, state->unk14);
        } else {
            renderer->vfunc11C(state->prim >> 16, state->unk16, state->unk14, state->unk18);
        }
    }
}

#ifdef NON_MATCHING
void func_0031FF90(s32 index, s32 *value, s32 frames, s32 packed) {
    UnkLight *light;
    UnkLightSet *set;
    s32 count;
    s32 mode;
    set = &D_00486518->lights;
    light = &set->lights[index];
    count = (u16)((packed & 0xFF) + 1);
    mode = (u16)(packed >> 8);
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)light, (u32)light->colors);
    }
    if (frames == 0) {
        memcpy(light, value, 0x10);
        set->flags &= ~0x10000;
    } else {
        func_002B4E30(light, 0, (u32)light, (u32)value, 9, count, mode | 0x8000, frames);
        set->flags |= 0x10000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_0031FF90);
#endif

#ifdef NON_MATCHING
void func_003200A0(s32 index, UnkRGBA *color, s32 frames, s32 packed) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = &set->lights[index];
    s32 count = (u16)((packed & 0xFF) + 1);
    s32 mode = (u16)(packed >> 8);
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)light->colors, (u32)&light->flags);
    }
    if (frames == 0) {
        memcpy(light->colors, color, 4);
        if (color->a == 0) {
            D_00486518->lights.flags &= ~(1 << index);
        } else {
            D_00486518->lights.flags |= 1 << index;
        }
        set->flags &= ~0x10000;
    } else {
        func_002B4E30(light->colors, 0, (u32)light->colors, (u32)color, 2, count, mode | 0x8000, frames);
        set->flags |= 0x10000;
        D_00486518->lights.flags |= 1 << index;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003200A0);
#endif

#ifdef NON_MATCHING
void func_00320250(s32 index, UnkRGBA *colors, s32 frames, s32 packed) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = &set->lights[index];
    s32 count = (u16)((packed & 0xFF) + 1);
    u16 mode = packed >> 8;
    s32 i;
    if ((mode & 0x1028) == 0) {
        func_002B6000((u32)light->colors, (u32)&light->flags);
    }
    if (frames == 0) {
        memcpy(light->colors, colors, 0x10);
        if (colors[0].a == 0) {
            D_00486518->lights.flags &= ~(1 << index);
        } else {
            D_00486518->lights.flags |= 1 << index;
        }
        set->flags &= ~0x10000;
    } else {
        for (i = 0; i < 4; i++) {
            if (i == 3) {
                mode |= 0x8000;
            }
            func_002B4E30(&light->colors[i], 0, (u32)&light->colors[i], (u32)&colors[i], 2, count, mode,
                          frames);
        }
        set->flags |= 0x10000;
        D_00486518->lights.flags |= 1 << index;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320250);
#endif

#ifdef NON_MATCHING
void func_00320430(s32 index, u8 alpha, s32 frames, s32 packed) {
    UnkLight *light = &D_00486518->lights.lights[index];
    UnkRGBA color;
    func_002B6000((u32)light->colors, (u32)&light->flags);
    memcpy(&color, light->colors, 4);
    color.a = alpha;
    func_003200A0(index, &color, frames, packed);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320430);
#endif

#ifdef NON_MATCHING
void func_003204E0(s32 index, u32 bits) {
    UnkScene *scene = D_00486518;
    UnkLight *light = &scene->lights.lights[index];
    light->flags = (light->flags & 0x9FFFFFFF) | bits;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003204E0);
#endif

#ifdef NON_MATCHING
void func_00320530(s32 index, u32 value, s32 frames, u16 count) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = &set->lights[index];
    func_002B5F50(&light->unk24);
    if (value >= 0x40) {
        value = 0x3F;
    }
    if (frames == 0) {
        light->unk24 = value;
    } else {
        func_002B4E30(&light->unk24, 0, (u32)&light->unk24, (u32)&value, 6, count, 0, frames);
        set->flags |= 0x10000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320530);
#endif

void func_00320610(s32 index, s32 value) {
    D_00486518->lights.lights[index].unk28 = value;
}

#ifdef NON_MATCHING
void func_00320640(void) {
    s32 rect[4];
    UnkLightSet *set;
    UnkLight *light;
    memset(&D_00486518->lights, 0, sizeof(UnkLightSet));
    D_00486518->unk18474 = 0;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    D_00486518->lights.lights[7].unk28 = -1;
    rect[0] = 0x1C0;
    rect[1] = 0;
    rect[2] = 0x280;
    rect[3] = 0;
    set = &D_00486518->lights;
    light = &set->lights[7];
    func_002B6000((u32)light, (u32)light->colors);
    memcpy(light, rect, 0x10);
    set->flags &= ~0x10000;
    light = &D_00486518->lights.lights[7];
    func_002B5F50(&light->unk24);
    light->unk24 = 0x3F;
    light = &D_00486518->lights.lights[7];
    light->flags = (light->flags & 0x9FFFFFFF) | 0x20000000;
    D_00486518->lights.lights[7].unk28 = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320640);
#endif

#ifdef NON_MATCHING
void func_00320810(void) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = set->lights;
    s32 mask = set->on;
    while (mask) {
        if (mask & 1) {
            s32 i;
            for (i = 1; i < 4; i++) {
                memcpy(&light->colors[i], &light->colors[0], 4);
            }
            /* The game clears bit i (4 here), not the light's bit. */
            if (light->colors[0].a == 0) {
                D_00486518->lights.flags &= ~(1 << i);
            }
        }
        mask >>= 1;
        light++;
    }
    if (set->flags & 0x10000) {
        if (!func_002B5EE0((u32)set, (u32)(set + 1))) {
            set->flags &= ~0x10000;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320810);
#endif

#ifdef NON_MATCHING
void func_00320930(void) {
    UnkLightSet *set = &D_00486518->lights;
    UnkLight *light = set->lights;
    s32 mask = set->on;
    while (mask) {
        if (mask & 1) {
            u32 flags = light->flags & 0x60000000;
            if (flags == 0) {
                flags |= 0x20000000;
            }
            func_00322640(D_00486518, light->unk24, light->unk28, light->colors, flags,
                          (f32)light->value[3], (f32)light->value[1],
                          (f32)(light->value[2] - light->value[3]),
                          (f32)(light->value[0] - light->value[1]), 318.0f);
        }
        mask >>= 1;
        light++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320930);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00320A10);

UnkRefHolder *func_003213D0(UnkRefHolder *holder, s32 flags) {
    if (holder) {
        if (holder->ref._ptr) {
            igObjectRef::release(holder->ref._ptr);
        }
        if ((s16)flags > 0) {
            func_001004F0(holder);
        }
    }
    return holder;
}

UnkSlot4 *func_00321450(UnkSlot4 *slot) {
    slot->value = 0;
    return slot;
}

UnkSlot4 *func_00321460(UnkSlot4 *slot) {
    slot->value = 0;
    return slot;
}

/* @func_00321470 */
#ifdef NON_MATCHING
UnkScene *func_00321470(UnkScene *scene, s32 flags) {
    s32 i;
    if (scene) {
        igObjectRef::release(scene->obj98);
        for (i = 0; i < 2; i++) {
            scene->buffers.arrays1[i] = NULL;
            scene->buffers.arrays0[i] = NULL;
        }
        scene->screenVertices.~igRef();
        scene->buffers.vertices.~igRef();
        func_00100200(scene->buffers.arrays0, func_00106D50, 4, 2);
        func_00100200(scene->buffers.arrays1, func_0010A3D0, 4, 2);
        scene->vertices1.~igRef();
        scene->unk134.~igRef();
        scene->unk130.~igRef();
        scene->unk12C.~igRef();
        scene->ref128.~igRef();
        scene->ref124.~igRef();
        func_00100200(scene->attrs, (void (*)(void))func_003213D0, 4, 11);
        func_00100200(scene->attrSets, func_00227E90, 4, 11);
        scene->renderer.~igRef();
        scene->ref90.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(scene);
        }
    }
    return scene;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321470);
#endif

void func_00321910(UnkScene *scene) {
    UnkRenderer *renderer = scene->renderer;
    renderer->vfuncE4(NULL);
    renderer->vfunc408(0, 0);
    renderer->vfuncF4(NULL);
    renderer->vfuncE8(0);
}

void func_00321990(UnkScene *scene) {
    func_00321BA0(scene);
    func_003219C0(scene);
    scene->unk138 = 0;
}

#ifdef NON_MATCHING
void func_003219C0(UnkScene *scene) {
    s32 i;
    for (i = 0; i < 11; i++) {
        if (scene->attrSets[i] == NULL) {
            igMemoryPool *pool = D_004FE0B8->pool;
            if (scene->attrSets[i]._ptr) {
                igObjectRef::release(scene->attrSets[i]._ptr);
            }
            scene->attrSets[i]._ptr = igAttrSet::instantiateFromPool(pool);
            func_00161B00(scene->attrSets[i]->_attributes, scene->unk130);
            func_00161B00(scene->attrSets[i]->_attributes, scene->unk12C);
            func_00161B00(scene->attrSets[i]->_attributes, scene->unk134);
        }
        if (scene->attrs[i] == NULL) {
            igMemoryPool *pool = D_004FE0B8->pool;
            UnkAttrState *state;
            u32 mask;
            if (scene->attrs[i]._ptr) {
                igObjectRef::release(scene->attrs[i]._ptr);
            }
            scene->attrs[i]._ptr = (UnkAttr *)igFrustCullTraversal::instantiateFromPool(pool);
            scene->attrs[i]->vfunc68(scene->renderer);
            func_00213830(scene->attrs[i], 1.2f);
            func_00213880(scene->attrs[i], 1.2f);
            scene->attrs[i]->flagsE4 |= 0x200;
            state = scene->attrs[i]->state;
            mask = D_00441A00[i];
            if (mask) {
                state->flags |= mask;
                state->mode = 1;
            } else {
                state->flags &= ~1;
            }
        }
        scene->unkF8[i] = 0;
    }
    func_00321CF0(scene);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003219C0);
#endif

#ifdef NON_MATCHING
void func_00321BA0(UnkScene *scene) {
    s32 i;
    for (i = 0; i < 11; i++) {
        scene->attrs[i] = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321BA0);
#endif

void func_00321C30(UnkScene *scene, s32 index) {
    UnkAttr *attr = scene->attrs[index];
    UnkAttrState *state;
    index = D_00441A00[index];
    state = attr->state;
    if (index) {
        state->flags |= index;
        state->mode = 1;
    } else {
        state->flags &= ~1;
    }
}

void func_00321C90(UnkScene *scene, s32 index) {
    UnkAttr *attr = scene->attrs[index];
    UnkAttrState *state;
    index = D_00441A00[index];
    state = attr->state;
    if (index) {
        state->flags |= index;
        state->mode = 2;
    } else {
        state->flags &= ~1;
    }
}

#ifdef NON_MATCHING
void func_00321CF0(UnkScene *scene) {
    s32 i;
    for (i = 0; i < 11; i++) {
        UnkAttrState *state = scene->attrs[i]->state;
        u32 mask = D_00441A00[i];
        if (mask) {
            state->flags |= mask;
            state->mode = 1;
        } else {
            state->flags &= ~1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321CF0);
#endif

#ifdef NON_MATCHING
void func_00321D60(UnkScene *scene, s32 index) {
    UnkAttr *attr = scene->attrs[index];
    u32 mask = D_00441A00[index];
    UnkAttrState *state = attr->state;
    if (mask) {
        state->flags |= mask;
    } else {
        state->flags &= ~1;
    }
    state->mode = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321D60);
#endif

#ifdef NON_MATCHING
void func_00321DB0(UnkScene *scene) {
    UnkRenderer *renderer = scene->renderer;
    renderer->vfunc2BC(scene->clear.r | (scene->clear.g << 8) | (scene->clear.b << 16) |
                       (scene->clear.a << 24));
    if (!func_002B5E80(&scene->clear)) {
        scene->flags18468 &= ~0x80000000;
    }
    renderer->vfunc358(1);
    renderer->vfunc368(0.015625f);
    renderer->vfunc120(0);
    renderer->vfunc1C0(scene->unk80);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00321DB0);
#endif

void func_00321EC0(UnkScene *scene, s32 index, s32 arg) {
    func_00214250(scene->attrSets[index], arg);
}

void func_00321EE0(UnkScene *scene, s32 index, s32 arg) {
    func_00214590(scene->attrSets[index], arg);
}

void func_00321F00(UnkScene *scene, UnkRGBA *target, s32 arg2, s32 arg4) {
    func_002B61D0(&scene->clear, target, arg2, 2, arg4);
    scene->flags18468 |= 0x80000000;
}

void func_00321F60(UnkScene *scene, u32 bits) {
    UnkRenderer *renderer = scene->renderer;
    void *attr = renderer->vfunc60(D_00441A60);
    u32 blend;
    func_001B8B80(attr, 0);
    blend = bits & 0x60000000;
    if (blend) {
        s32 mode = (blend >> 29) - 1;
        if (mode != 2) {
            renderer->vfunc25C(D_004419E0[mode][0]);
            renderer->vfunc264(D_004419E4[mode][0]);
        } else {
            func_001B8B80(attr, 1);
            func_001B8B90(attr, 2, 0, 0, 1, 0x80, 0);
        }
        renderer->vfunc254(1);
    } else {
        renderer->vfunc254(0);
    }
}

#ifdef NON_MATCHING
u16 func_00322090(UnkScene *scene, s32 light) {
    s32 i;
    scene->renderer->vfuncE4(scene->buffers.vertices);
    scene->renderer->vfuncF4(scene->vertices1);
    D_004FE0D8 = 0;
    for (i = 0; i < 64; i++) {
        UnkDrawState *cmd;
        for (cmd = scene->heads[i]; cmd; cmd = cmd->next) {
            if (light == cmd->index) {
                func_0031FDC0(cmd);
                cmd->flags &= ~0x1000000;
            }
        }
        if (light == -1) {
            scene->heads[i] = NULL;
        }
    }
    if (light == -1) {
        scene->buffer = scene->buffer ? 0 : 1;
        scene->buffers.vertices = scene->buffers.arrays0[scene->buffer];
        scene->vertexCount = 0;
        scene->renderer->vfuncE4(scene->buffers.vertices);
        scene->vertices1 = scene->buffers.arrays1[scene->buffer];
        scene->count1 = 0;
        scene->renderer->vfuncF4(scene->vertices1);
        scene->cmdCount = 0;
        scene->lightMask = 0;
        scene->vertexCount = 0;
    }
    return scene->buffer;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322090);
#endif

/* @func_00322340 */
#ifdef NON_MATCHING
void func_00322340(UnkScene *scene) {
    s32 n = 0;
    UnkUnit **units = (UnkUnit **)func_00319640(D_004FE0B8, 0, 0x1400, 0x10);
    s32 i;
    for (i = 0; i < 64; i++) {
        UnkDrawState *cmd;
        for (cmd = scene->others[i]; cmd; cmd = cmd->next) {
            switch (cmd->type) {
            case 0:
                units[n++] = (UnkUnit *)cmd->user;
                ((UnkUnit *)cmd->user)->flags48 &= ~0x1000000;
                break;
            case 1:
                func_0031EC60((UnkUnit *)cmd->user);
                break;
            case 2:
                func_0033FBD0(cmd->user);
                break;
            case 3:
            case 4:
                break;
            case 5:
                func_00376150(cmd->user);
                break;
            }
        }
        if (n) {
            func_0031DED0(D_004FE0D0, units, n, 1);
            n = 0;
        }
        scene->others[i] = NULL;
    }
    if (units) {
        func_0014F610(units);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322340);
#endif

void func_003224B0(UnkScene *scene) {
    scene->renderer->vfunc320(0, scene->matrix00);
    scene->renderer->vfunc320(1, scene->matrix40);
}

void func_00322500(UnkScene *scene, s32 list, UnkDrawState *cmd) {
    s32 index;
    if (scene->heads[list]) {
        scene->tails[list]->next = cmd;
    } else {
        scene->heads[list] = cmd;
    }
    scene->tails[list] = cmd;
    cmd->next = NULL;
    cmd->flags |= 0x1000000;
    index = cmd->index;
    if (index != -1) {
        s32 bit = (u16)(1 << index);
        D_00486518->lightMask |= bit;
    }
}

void func_00322590(UnkScene *scene, s32 list, UnkDrawState *cmd) {
    s32 index;
    if (cmd->type != 3) {
        if (scene->others[list]) {
            cmd->next = scene->others[list];
        } else {
            cmd->next = NULL;
        }
        scene->others[list] = cmd;
    } else {
        if (scene->heads[list]) {
            cmd->next = scene->heads[list];
        } else {
            scene->tails[list] = cmd;
            cmd->next = NULL;
        }
        scene->heads[list] = cmd;
        index = cmd->index;
        if (index != -1) {
            s32 bit = (u16)(1 << index);
            D_00486518->lightMask |= bit;
        }
    }
}

#ifdef NON_MATCHING
UnkDrawState *func_00322640(UnkScene *scene, u32 list, s32 index, UnkRGBA *colors, u32 flags, f32 x, f32 y, f32 w, f32 h, f32 z) {
    void *vertices = scene->buffers.vertices;
    UnkDrawState *cmd = &scene->cmds[scene->cmdCount++];
    u16 start;
    f32 rect[4];
    cmd->type = 3;
    cmd->user = NULL;
    cmd->index = -1;
    cmd->callback = NULL;
    cmd->type = 3;
    cmd->user = cmd;
    cmd->index = -1;
    cmd->prim = 4;
    cmd->index = index;
    start = scene->vertexCount;
    cmd->unk14 = start;
    scene->vertexCount += 4;
    cmd->unk16 = 2;
    cmd->texture = -1;
    cmd->unk24 = -1;
    cmd->flags = flags;
    rect[0] = y + h;
    rect[1] = y;
    rect[2] = x + w;
    rect[3] = x;
    func_00316CA0(vertices, start, rect, colors, 1, z);
    func_00322590(scene, list, cmd);
    return cmd;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322640);
#endif

igRef<UnkVertexArray> func_00322760(UnkScene *scene, u32 flags, s32 count) {
    igRef<UnkVertexArray> array;
    u32 format = 0;
    igMemoryPool *pool;
    bool on;
    on = (flags & 1) ? true : false;
    if (on) {
        format |= 1;
    } else {
        format &= ~1;
    }
    on = (flags & 2) ? true : false;
    if (on) {
        format |= 4;
    } else {
        format &= ~4;
    }
    on = (flags & 4) ? true : false;
    if (on) {
        format |= 2;
    } else {
        format &= ~2;
    }
    format &= 0xFFF0FFFF;
    on = (flags & 8) ? true : false;
    format |= (u8)on << 16;
    pool = D_004FE0B8->pool;
    if (array._ptr) {
        igObjectRef::release(array._ptr);
    }
    array._ptr = (UnkVertexArray *)igVertexArray::instantiateFromPool(pool);
    array->vfunc58(&format, count, 6, scene->renderer);
    return array;
}

#ifdef NON_MATCHING
void func_00322940(UnkScene *scene, UnkRGBA *colors) {
    UnkRenderer *renderer = scene->renderer;
    f32 rect[4];
    rect[0] = 448.0f;
    rect[1] = 0.0f;
    rect[2] = 640.0f;
    rect[3] = 0.0f;
    /* The game passes no z here (f12 is left as it is); 0.0f stands in. */
    func_00316CA0(scene->screenVertices, 0, rect, colors, 0, 0.0f);
    renderer->vfuncE4(scene->screenVertices);
    renderer->vfunc110(4, 2, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322940);
#endif

#ifdef NON_MATCHING
UnkSprite *func_003229E0(UnkSprite *sprite, s32 arg) {
    func_00100270(sprite->refs, func_001EA350, func_00106D50, 4, 2);
    func_00322DA0(sprite, arg);
    return sprite;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003229E0);
#endif

UnkSprite *func_00322A80(UnkSprite *sprite, s32 flags) {
    if (sprite) {
        func_00322F80(sprite, 1);
        func_00100200(sprite->refs, func_00106D50, 4, 2);
        if ((s16)flags > 0) {
            func_0014F780(sprite);
        }
    }
    return sprite;
}

#ifdef NON_MATCHING
void func_00322AF0(UnkSprite *sprite, s32 corner, s32 arg2, s32 arg3, s32 arg4) {
    s32 first;
    s32 last;
    s32 i;
    if (corner < 0) {
        first = 0;
    } else if (corner < 4) {
        first = corner;
    } else {
        first = 0;
    }
    if (corner < 0) {
        last = 3;
    } else if (corner < 4) {
        last = corner;
    } else {
        last = 3;
    }
    for (i = first; i <= last; i++) {
        func_002AFC10(&sprite->colors[i], arg2, arg3, arg4);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322AF0);
#endif

#ifdef NON_MATCHING
void func_00322BC0(UnkSprite *sprite, u32 width, u32 height) {
    s32 half;
    s32 th;
    s32 tw;
    sprite->corners[0].x = 0.0f;
    sprite->corners[0].y = 0.0f;
    sprite->corners[0].z = 0.0f;
    sprite->corners[0].w = 1.0f;
    sprite->corners[1].x = width;
    sprite->corners[1].y = 0.0f;
    sprite->corners[1].z = 0.0f;
    sprite->corners[1].w = 1.0f;
    sprite->corners[2].x = 0.0f;
    sprite->corners[2].y = height;
    sprite->corners[2].z = 0.0f;
    sprite->corners[2].w = 1.0f;
    sprite->corners[3].x = width;
    sprite->corners[3].y = height;
    sprite->corners[3].z = 0.0f;
    sprite->corners[3].w = 1.0f;
    sprite->width = width;
    sprite->height = height;
    sprite->texWidth = func_002B76A0((u16)width);
    sprite->texHeight = func_002B76A0((u16)height);
    sprite->center.x = sprite->width / 2;
    sprite->center.y = sprite->height / 2;
    sprite->center.z = 0.0f;
    sprite->center.w = 1.0f;
    tw = sprite->texWidth;
    th = sprite->texHeight;
    half = tw >> 1;
    if (half >= th) {
        sprite->texHeight = half;
    } else if (th < tw) {
        sprite->texHeight = tw;
    } else {
        sprite->texWidth = th;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322BC0);
#endif

#ifdef NON_MATCHING
void func_00322DA0(UnkSprite *sprite, s32 arg) {
    s32 i;
    sprite->width = 0;
    sprite->height = 0;
    sprite->texWidth = 0;
    sprite->texHeight = 0;
    sprite->unkA8 = 0;
    sprite->corners[0].x = 0.0f;
    sprite->corners[0].y = sprite->corners[0].x;
    sprite->corners[0].z = sprite->corners[0].x;
    sprite->corners[0].w = 1.0f;
    sprite->corners[1].x = 0.0f;
    sprite->corners[1].y = sprite->corners[1].x;
    sprite->corners[1].z = sprite->corners[1].x;
    sprite->corners[1].w = 1.0f;
    sprite->corners[2].x = 0.0f;
    sprite->corners[2].y = sprite->corners[2].x;
    sprite->corners[2].z = sprite->corners[2].x;
    sprite->corners[2].w = 1.0f;
    sprite->corners[3].x = 0.0f;
    sprite->corners[3].y = sprite->corners[3].x;
    sprite->corners[3].z = sprite->corners[3].x;
    sprite->corners[3].w = 1.0f;
    sprite->colors[0].r = 0xFF;
    sprite->colors[0].g = 0xFF;
    sprite->colors[0].b = 0xFF;
    sprite->colors[0].a = 0;
    sprite->colors[1].r = 0xFF;
    sprite->colors[1].g = 0xFF;
    sprite->colors[1].b = 0xFF;
    sprite->colors[1].a = 0;
    sprite->colors[2].r = 0xFF;
    sprite->colors[2].g = 0xFF;
    sprite->colors[2].b = 0xFF;
    sprite->colors[2].a = 0;
    sprite->colors[3].r = 0xFF;
    sprite->colors[3].g = 0xFF;
    sprite->colors[3].b = 0xFF;
    sprite->colors[3].a = 0;
    func_002AFD20(sprite);
    sprite->unk08 = 318.0f;
    sprite->unk34 = 0;
    if (sprite->refs[0] == NULL) {
        for (i = 0; i < 2; i++) {
            sprite->refs[i] = func_00322760(D_00486518, 0xB, 4);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322DA0);
#endif

void func_00322F80(UnkSprite *sprite, s32 arg) {
    func_002B6000((u32)sprite, (u32)&sprite->unkAC);
    func_00322DA0(sprite, arg);
}

#ifdef NON_MATCHING
s32 func_00322FC0(UnkDrawState *state) {
    UnkRenderer *renderer = D_00486518->renderer;
    igObjectRef context = UnkScene_psx2Context(renderer);
    void *attr;
    if (context._ptr) {
        igObjectRef::addRef(context._ptr);
    }
    attr = renderer->vfunc60(D_00441A60);
    func_001B8B80(attr, 1);
    func_001B8B90(attr, 0, 1, 2, 1, state->unk2C, 0);
    renderer->vfunc1C8(0, 1);
    func_001C3BE0(context, 0, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_00322FC0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_31DE60", func_003230F0);
