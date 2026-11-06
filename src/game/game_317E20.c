#include "common.h"
#include <string.h>
#include "game/anim.h"
#include "alchemy/igObject.h"
#include "alchemy/igNode.h"
#include "alchemy/igVolume.h"
#include "alchemy/igAABox.h"
#include "alchemy/igGeometry.h"
#include "alchemy/igGeometryList.h"
#include "alchemy/igTraversal.h"
#include "alchemy/igSimpleShader.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igAttrList.h"
#include "alchemy/igDepthStateAttr.h"
#include "alchemy/igSceneInfo.h"
#include "alchemy/igTextureList.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igArenaMemoryPool.h"
#include "alchemy/igGeometryAttr.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igImage.h"
#include "alchemy/igClut.h"

/* The traversal func_00317E90 runs (an igTraversal; its slot 0x5C, func_0022EB50, is a
 * placeholder in the generated header, so this view names it). */
class UnkApplyTraversal : public igObject {
public:
    virtual void unk54();
    virtual void unk58();
    virtual void apply(igNode *root); /* 0x5C */
    /* 0x08 */ bool _nodeSelectProcEnabled;
    /* 0x0C */ void *_nodeSelectProc;
};

/* A scene texture (an igTextureAttr) with its slot 0x58 named; a placeholder in the generated
 * header. */
class UnkTexture : public igObject {
public:
    virtual void unk54();
    virtual void prefix(igVisualContext *context); /* 0x58 */
};

/* The game's renderer (D_00486518); only its visual context is known. */
typedef struct UnkRenderer {
    /* 0x00 */ char pad00[0x94];
    /* 0x94 */ igVisualContext *context;
} UnkRenderer;

/* The renderer's visual context (an igPsx2VisualContext) with its slot 0x214 named; a
 * placeholder in the generated header. */
class UnkVisualContext : public igObject {
public:
    virtual void unk054();
    virtual void unk058();
    virtual void unk05C();
    virtual void unk060();
    virtual void unk064();
    virtual void unk068();
    virtual void unk06C();
    virtual void unk070();
    virtual void unk074();
    virtual void unk078();
    virtual void unk07C();
    virtual void unk080();
    virtual void unk084();
    virtual void unk088();
    virtual void unk08C();
    virtual void unk090();
    virtual void unk094();
    virtual void unk098();
    virtual void unk09C();
    virtual void unk0A0();
    virtual void unk0A4();
    virtual void unk0A8();
    virtual void unk0AC();
    virtual void unk0B0();
    virtual void unk0B4();
    virtual void unk0B8();
    virtual void unk0BC();
    virtual void unk0C0();
    virtual void unk0C4();
    virtual void unk0C8();
    virtual void unk0CC();
    virtual void unk0D0();
    virtual void unk0D4();
    virtual void unk0D8();
    virtual void unk0DC();
    virtual void unk0E0();
    virtual void unk0E4();
    virtual void unk0E8();
    virtual void unk0EC();
    virtual void unk0F0();
    virtual void unk0F4();
    virtual void unk0F8();
    virtual void unk0FC();
    virtual void unk100();
    virtual void unk104();
    virtual void unk108();
    virtual void unk10C();
    virtual void unk110();
    virtual void unk114();
    virtual void unk118();
    virtual void unk11C();
    virtual void unk120();
    virtual void unk124();
    virtual void unk128();
    virtual void unk12C();
    virtual void unk130();
    virtual void unk134();
    virtual void unk138();
    virtual void unk13C();
    virtual void unk140();
    virtual void unk144();
    virtual void unk148();
    virtual void unk14C();
    virtual void unk150();
    virtual void unk154();
    virtual void unk158();
    virtual void unk15C();
    virtual void unk160();
    virtual void unk164();
    virtual void unk168();
    virtual void unk16C();
    virtual void unk170();
    virtual void unk174();
    virtual void unk178();
    virtual void unk17C();
    virtual void unk180();
    virtual void unk184();
    virtual void unk188();
    virtual void unk18C();
    virtual void unk190();
    virtual void unk194();
    virtual void unk198();
    virtual void unk19C();
    virtual void unk1A0();
    virtual void unk1A4();
    virtual void unk1A8();
    virtual void unk1AC();
    virtual void unk1B0();
    virtual void unk1B4();
    virtual void unk1B8();
    virtual void unk1BC();
    virtual void unk1C0();
    virtual void unk1C4();
    virtual void unk1C8();
    virtual void unk1CC();
    virtual void unk1D0();
    virtual s32 createTexture(u32 width, u32 height, s32 format, s32 arg3, s32 arg4); /* 0x1D4 */
    virtual void unk1D8();
    virtual void unk1DC();
    virtual void unk1E0();
    virtual void unk1E4();
    virtual void unk1E8();
    virtual void unk1EC();
    virtual void unk1F0();
    virtual void unk1F4();
    virtual void unk1F8();
    virtual void unk1FC();
    virtual void freeTexture(s32 texture); /* 0x200 */
    virtual void loadTexture(s32 texture, igImage *image); /* 0x204 */
    virtual void unk208();
    virtual void unk20C();
    virtual void unk210();
    virtual void unk214(s32 texture, s32 arg1, s32 arg2); /* 0x214 */
    virtual void unk218();
    virtual void unk21C(s32 texture, s32 on); /* 0x21C */
    virtual void unk220();
    virtual void unk224(s32 texture, s32 on); /* 0x224 */
    virtual void unk228();
    virtual void unk22C();
    virtual void unk230();
    virtual void unk234();
    virtual void unk238();
    virtual void unk23C();
    virtual void unk240();
    virtual void unk244();
    virtual void unk248();
    virtual void unk24C();
    virtual void unk250();
    virtual void unk254();
    virtual void unk258();
    virtual void unk25C();
    virtual void unk260();
    virtual void unk264();
    virtual void unk268();
    virtual void unk26C();
    virtual void unk270();
    virtual void unk274();
    virtual void unk278();
    virtual void unk27C();
    virtual void unk280();
    virtual void unk284();
    virtual void unk288();
    virtual void unk28C();
    virtual void unk290();
    virtual void unk294();
    virtual void unk298();
    virtual void unk29C();
    virtual void unk2A0();
    virtual void unk2A4();
    virtual void unk2A8();
    virtual void unk2AC();
    virtual void unk2B0();
    virtual void unk2B4();
    virtual void unk2B8();
    virtual void unk2BC();
    virtual void unk2C0();
    virtual void unk2C4();
    virtual void unk2C8();
    virtual void unk2CC();
    virtual void unk2D0();
    virtual void unk2D4();
    virtual void unk2D8();
    virtual void unk2DC();
    virtual void unk2E0();
    virtual void unk2E4();
    virtual void unk2E8();
    virtual void unk2EC();
    virtual void unk2F0();
    virtual void unk2F4();
    virtual void unk2F8();
    virtual void unk2FC();
    virtual void unk300();
    virtual void unk304();
    virtual void unk308();
    virtual void unk30C();
    virtual void unk310();
    virtual void unk314();
    virtual void unk318();
    virtual void unk31C();
    virtual void unk320();
    virtual void unk324();
    virtual void unk328();
    virtual void unk32C();
    virtual void unk330();
    virtual void unk334();
    virtual void unk338();
    virtual void unk33C();
    virtual void begin(s32 on); /* 0x340 */
};

/* igDepthStateAttr with its slot 0x78 (func_001105B0) named; a placeholder in the generated
 * header. */
class UnkDepthStateAttr : public igObject {
public:
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void setEnabled(bool enabled); /* 0x78 */
};

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A counted slot of UnkSlotSet: constructed by func_00319570, destroyed by func_00319580. */
typedef struct UnkSlot4 {
    /* 0x00 */ igObject *value;
} UnkSlot4;

/* A memory pool as the game calls it (an igMemoryPool; igArenaMemoryPool for the ones
 * func_00318E30 makes). The slots it uses are placeholders in the generated headers. */
class UnkAllocator : public igObject {
public:
    virtual void unk54();
    virtual igResult init(void *block, u32 size, s32 arg); /* 0x58 */
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void activate(); /* 0x70 */
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual igResult unk84(u32 size); /* 0x84 */
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual igResult setSize(u32 size); /* 0x9C */
    virtual void unkA0();
    virtual igResult unkA4(u32 size); /* 0xA4 */
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void *alloc(u32 size, u16 align); /* 0xC8 */
};

/* The manager's pool 0 as func_00318E30 uses it. */
class UnkRootPool : public igObject {
public:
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
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual igResult setSize(u32 size); /* 0x9C */
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void *alloc(s32 size, s32 align); /* 0xC8 */
};

/* The pool manager func_001595F0 returns. */
class UnkPoolManager : public igObject {
public:
    virtual UnkRootPool *getPool(s32 index); /* 0x54 */
    virtual void unk58();
    virtual void setPool(s32 index, UnkAllocator *pool); /* 0x5C */
};

/* The pool set (D_004FE0B8): the default pool at 0x40 and arena pools; four counted slots
 * at 0x50 (func_00318E30 makes slot 1). */
typedef struct UnkSlotSet {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ igObject *fallback;
    /* 0x44 */ igRef<UnkAllocator> arena44;
    /* 0x48 */ UnkAllocator *arena48;
    /* 0x4C */ UnkAllocator *arena4C;
    /* 0x50 */ UnkAllocator *slots[4];
} UnkSlotSet;

/* The object at D_00470910 (Alchemy's; it also looks up files, func_001689F0): two counted
 * pool references. */
class UnkPoolHolder {
public:
    void setPool34(igObject *pool) {
        if (pool) {
            igObjectRef::addRef(pool);
        }
        if (_pool34) {
            igObjectRef::release(_pool34);
        }
        _pool34 = pool;
    }
    void setPool38(igObject *pool) {
        if (pool) {
            igObjectRef::addRef(pool);
        }
        if (_pool38) {
            igObjectRef::release(_pool38);
        }
        _pool38 = pool;
    }
    void setPool3C(igObject *pool) {
        if (pool) {
            igObjectRef::addRef(pool);
        }
        if (_pool3C) {
            igObjectRef::release(_pool3C);
        }
        _pool3C = pool;
    }
    /* 0x00 */ char pad00[0x34];
    /* 0x34 */ igObject *_pool34;
    /* 0x38 */ igObject *_pool38;
    /* 0x3C */ igObject *_pool3C;
};

typedef struct UnkAllocOwner {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ UnkAllocator *allocator;
} UnkAllocOwner;

/* 0x60-byte records of a model's table at 0x24. */
typedef struct UnkVec4 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
} UnkVec4;

typedef struct UnkVec2 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} UnkVec2;

/* A sprite: its four corners (func_0031B470), texture coordinates and pivot. */
typedef struct UnkModelRecord {
    /* 0x00 */ UnkVec4 pos[4];
    /* 0x40 */ f32 u0;
    /* 0x44 */ f32 v0;
    /* 0x48 */ f32 u1;
    /* 0x4C */ f32 v1;
    /* 0x50 */ f32 px;
    /* 0x54 */ f32 py;
    /* 0x58 */ u16 unk58;
    /* 0x5A */ char pad5A[2];
    /* 0x5C */ s32 index;
} UnkModelRecord;

typedef struct UnkModel {
    /* 0x00 */ u32 flags; /* 0xE000: the release state (func_0031D720) */
    /* 0x04 */ s32 key; /* -1: none (func_0031D7E0 looks models up by it) */
    /* 0x08 */ s32 refs;
    /* 0x0C */ igRef<igImage> images[4];
    /* 0x1C */ igObjectRef objectList;
    /* 0x20 */ igObject **objects;
    /* 0x24 */ UnkModelRecord *records;
    /* 0x28 */ char pad28[4];
    /* 0x2C */ s32 textureCount;
    /* 0x30 */ s32 values[4]; /* the textures' handles in the visual context */
    /* 0x40 */ u16 bpp; /* from the first image's format */
    /* 0x42 */ u16 recordCount;
    /* 0x44 */ u16 objectCount; /* CLUTs */
    /* 0x46 */ u16 widths[4];
    /* 0x4E */ u16 heights[4];
} UnkModel;

struct UnkUnit;

/* The units and models of the 2D layer (D_004FE0D0): constructed by func_0031D580. */
typedef struct UnkModelSet {
    /* 0x0000 */ struct UnkUnit *units[0x500];
    /* 0x1400 */ UnkModel *models[0x140];
    /* 0x1900 */ u16 count;
    /* 0x1902 */ u16 unk1902;
} UnkModelSet;

typedef struct UnkTypeTable {
    /* 0x00 */ u8 *entries[1];
} UnkTypeTable;

/* One of a unit's four channels (func_0031F700 sets one, func_0031FA20 all); bit 0 of `bits`
 * is copied into bit 1 each frame (func_0031C5A0). */
typedef struct UnkColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} UnkColor;

typedef struct UnkChannel {
    /* 0x00 */ UnkColor color;
    /* 0x04 */ u32 bits;
    /* 0x08 */ s32 unk8;
} UnkChannel;

/* A 2D unit: a pose (game_2AB7A0's functions take it), a sprite of a model, flags. Its first
 * 0xDC bytes are the range func_002B5EE0 and func_002B6000 take. */
typedef struct UnkUnit {
    /* 0x00 */ UnkVec4 pos;
    /* 0x10 */ UnkVec4 rot;
    /* 0x20 */ UnkVec4 scale;
    /* 0x30 */ u32 dirty;
    /* 0x34 */ struct UnkUnit *parent; /* its matrix and change bits apply to this unit */
    /* 0x38 */ s32 key; /* sort key, -1 when new; the renderer's list node starts here */
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ struct UnkUnit *self;
    /* 0x48 */ u32 flags; /* 0x8 shown, 0x80 updated, 0xE000 release state, 20-23 alignment */
    /* 0x4C */ UnkVec4 corners[4];
    /* 0x8C */ UnkChannel channels[4];
    /* 0xBC */ u16 model;
    /* 0xBE */ u16 record;
    /* 0xC0 */ u16 layer;
    /* 0xC2 */ u16 unkC2;
    /* 0xC4 */ f32 scrollU;
    /* 0xC8 */ f32 scrollV;
    /* 0xCC */ UnkVec2 offset;
    /* 0xD4 */ s32 value;
    /* 0xD8 */ u8 type;
    /* 0xD9 */ char padD9[3];
    /* 0xDC */ void *unkDC; /* func_0031F010's; first field after the range */
} UnkUnit;

/* A geometry's render list as func_00317FB0 builds it. */
typedef struct UnkRenderList {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ s32 state; /* -1 until built */
    /* 0x14 */ igAttrList *attributes;
} UnkRenderList;

/* A meta field's offset in its object. */
typedef struct UnkMetaFieldView {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 _offset;
} UnkMetaFieldView;

/* A counted reference made by func_00202E40 and destroyed by func_0010A4D0. */
typedef struct UnkAttrRef {
    /* 0x00 */ igObject *object;
} UnkAttrRef;

/* An animation as its callbacks see it: the animated value at 0x04. */
typedef struct UnkAnimRef {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 *value;
} UnkAnimRef;

/* The shader buffers func_0033C090 fills (as in game_337FF0). */
typedef struct UnkBuffers {
    /* 0x00 */ void *data0;
    /* 0x04 */ void *data4;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 unkC;
} UnkBuffers;

extern "C" {

/* Bit masks 1 << n for n = 0..7. */
extern u8 D_00441978[8];
/* The game's flags, one bit each (more than the 0x9A bytes the split gives: flags up to 0xA00). */
extern u8 D_0048FDE4[];
/* The same flags addressed from the object they sit in (+4), as the counter functions do. */
extern u8 D_0048FDE0[];
void func_003188D0(u16 first, u16 count, u16 value);
u16 func_003189D0(u16 first, u16 count);
void func_00318A60(u16 first, u16 count);
void func_00318C00(u16 first, u16 count);
extern igObject *D_00470A98;
extern UnkTypeTable *D_004FDFD0;
extern UnkModelSet *D_004FE0D0;
/* The geometry func_00317E90 collects (static initialiser #12). */
extern igRef<igGeometryList> D_004FE0B0;

extern igMetaObject *D_00473740; /* igAttrSet::_Meta */
extern UnkRenderer *D_00486518;
int printf(const char *fmt, ...);
extern igObject *D_00470AA0;
/* Byte 0x9A of the game flags (flag 0x4D2 picks the pool in func_00319760), split off by splat. */
extern u8 D_0048FE7E[];
extern UnkSlotSet *D_004FE0B8;
extern UnkPoolHolder *D_00470910;
s32 func_00153DC0(void);
UnkPoolManager *func_001595F0(void);
void func_00318E30(void);
void func_00100270(void *array, void *ctor, void *dtor, u32 size, u32 count);
void func_001004F0(void *p);
void func_0014F610(void *p);
void func_00318DD0(void);
UnkSlotSet *func_00319510(UnkSlotSet *set);
UnkSlot4 *func_00319580(UnkSlot4 *slot, s32 flags);
s32 func_003196E0(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align);
void func_00319760(igObject *pool);
s32 func_00319A60(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
s32 func_00319B00(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
s32 func_0031A830(void *arg0, void *arg1, void *arg2, u8 *data, s32 size);
void func_0031B3A0(igObjectRef *ref0, igObjectRef *ref1, void **buffer);
void func_0031B470(UnkModelRecord *rec, s32 u, s32 v, s32 w, s32 h, u16 id, s32 texW,
                   s32 texH, s32 index, f32 px, f32 py);
void func_0031B560(UnkModelRecord *rec, UnkVec4 *out, s32 alignX, s32 alignY);
void func_002B03F0(UnkUnit *unit, UnkVec4 *pos, s32 arg2, s32 arg3);
void func_002AFF50(UnkUnit *unit, UnkVec4 *scale, s32 arg2, s32 arg3);
s32 func_0031CBB0(UnkUnit *unit);
void func_0031CBC0(UnkUnit *unit, s32 layer, s32 record, s32 x, s32 y, s32 sx, s32 sy, u32 flags);
void func_0031CD10(UnkUnit *unit, s32 sx, s32 sy);
void func_0031CDB0(UnkUnit *unit, s32 channel, UnkColor *color, s32 arg3, s32 arg4);
void func_0031F700(UnkChannel *channel, UnkColor *color, s32 arg2, s32 arg3);
void func_0031FA20(UnkChannel *channels, UnkColor *color, s32 arg2, s32 arg3);
void func_0031FC20(UnkChannel *channels, UnkColor *colors, s32 arg2, s32 arg3);
void func_0031F830(UnkChannel *channel, UnkColor *out);
void func_0031F010(void *arg0, s32 arg1);
void func_00304940(s32 index);
void func_0031CE10(UnkUnit *unit, s32 channel, u8 alpha, s32 arg3, s32 arg4);
void func_0031CF30(UnkUnit *unit, s32 arg1, s32 arg2, f32 target);
void func_0031CFF0(UnkUnit *unit, s32 arg1, s32 arg2, f32 target);
void func_0031D2A0(UnkUnit *unit, UnkVec4 *out);
u8 func_0031D3A0(UnkUnit *unit, s32 channel);
void func_0031D510(UnkAnimRef *anim, UnkUnit *unit);
UnkModelSet *func_0031D580(UnkModelSet *set);
UnkModelSet *func_0031D610(UnkModelSet *set, s32 flags);
s32 func_0031D6D0(UnkModelSet *set);
s32 func_0031D990(UnkModelSet *set, s32 index);
void *func_0014F420(u32 size);
UnkModel *func_0031B730(UnkModel *model, u8 *data, s32 *key, u32 flags);
UnkUnit *func_0031BFF0(UnkUnit *unit, s32 model, u32 flags);
void func_00322590(UnkRenderer *renderer, u16 layer, s32 *node);
s32 func_0031D7E0(UnkModelSet *set, s32 index, s32 *key, u8 *data, u32 flags);
void func_0031DAF0(UnkModelSet *set);
void func_0031DC70(void *arg0, UnkUnit **units, s32 count);
void func_0031DD80(UnkModelSet *set);
void func_002AFD20(UnkUnit *unit);
/* Out-of-line copies of Alchemy inlines placed after zlib (0x278FA0-0x2790A0). */
igMetaObject *func_00278FA0(void);
igMetaObject *func_00278FB0(void);
igObject *func_00278FC0(UnkAttrRef *ref);
s32 func_00278FD0(igObject *object, igMetaObject *meta);
igMetaObject *func_00279010(void);
void func_00279020(igGeometry *geometry, s32 arg1);
u8 func_00279030(igObject *object);
igObject *func_00279050(igObject *attr);
igObject *func_00279070(igAttrList *list, s32 index);
igAttrList *func_00279090(igRef<igAttrList> *ref);
s32 func_002790A0(igGeometry *geometry);
void func_00202E40(UnkAttrRef *ref, igObject *object);
void func_0010A4D0(UnkAttrRef *ref, s32 flags);
s32 func_001A8930(igObject *object, s32 arg1, s32 arg2);
u8 func_00112170(UnkRenderList *list, igVisualContext *context);
/* The meta field giving the geometry's render list (its offset at 0x08). */
extern UnkMetaFieldView *D_00473D78;
void func_00317FB0(void);
void func_001B3A40(igPsx2VisualContext *context, igObject *object);
void func_00100200(void *array, void *dtor, u32 size, u32 count);
void func_00105460(igObjectRef *ref);
void func_001054E0(igObjectRef *ref);
igObject *func_001B3BE0(igPsx2VisualContext *context, s32 size, s32 arg2);
void func_001B3E20(igPsx2VisualContext *context, igObject *object, igClut *clut);
void func_0031FDB0(s32 *node, s32 key);
UnkUnit *func_0031C120(UnkUnit *unit, UnkUnit *other);
void func_00319910(u8 *dst, s32 stride, s32 arg2, s32 x, s32 y, u8 *src, s32 width, s32 height);
void func_00319980(u8 *dst, s32 stride, s32 arg2, s32 x, s32 y, u8 *src, s32 width, s32 height);
void func_0031BF50(UnkModel *model, s32 arg1);
/* Registers `callback(anim, arg)` on the animation of the value at `value` (game_2AFC10). */
void func_002B6360(void *value, void (*callback)(UnkAnimRef *, UnkUnit *), UnkUnit *arg);
void func_002B6000(u32 start, u32 end);
/* An animation of the value at `value` from `base` to `*target` (header view: game_32E630
 * declares count and mode u16; the callers here pass them unmasked). */
void func_002B4E30(void *value, s32 arg1, void *base, void *target, s32 type, s32 count, u32 mode,
                   f32 time);
UnkModel *func_0031BCC0(UnkModel *model, s32 flags);
void func_0031D0B0(UnkUnit *unit, UnkVec2 offset, s32 frames, s32 packed);
void func_0031D190(UnkUnit *unit, s32 arg1, s32 arg2, f32 target);
void func_0031D1C0(UnkUnit *unit, s32 arg1, s32 arg2, f32 target);
void func_0031D1F0(UnkUnit *unit, UnkVec4 *out);
void func_002B02D0(UnkUnit *unit, u32 on);
void func_002B0360(UnkUnit *unit, u32 on);
void func_0014F780(void *p);
void func_001D9B90(igMatrix44f *out, igMatrix44f *a, igMatrix44f *b);
UnkUnit *func_0031C370(UnkUnit *unit, s32 flags);
void func_0031C3F0(UnkUnit *unit, u16 model);
void func_0031C4C0(UnkUnit *unit, u32 bits, s32 mode);
s32 func_0031C5A0(UnkUnit *unit);
void func_0031C6E0(UnkUnit *unit);
void func_0031C830(igMatrix44f *m, igMatrix44f *other);
void func_0031C840(UnkUnit *unit, igMatrix44f *out);
s32 func_0031C9C0(UnkUnit *unit);
void func_002AFDA0(UnkUnit *unit, igMatrix44f *out);
void func_001DB8C0(igMatrix44f *m, UnkVec4 *out, UnkVec4 *in, s32 count);
s32 func_0031D720(UnkModelSet *set, s32 index);
void func_003182B0(igSceneInfo *scene);

void func_00161B00(igObjectList *list, igObject *object);
void func_0013AA20(igDataList *list, s32 index);
igObject *func_00318350(igObject *object, s32 disable);
/* igAABox's corners (0x1D41C0) and its growth by a point (0x1D4FB0). */
void func_001D41C0(igAABox *box, igVec3f *corners);
void func_001D4FB0(igAABox *box, igVec3f *point);
igNode *func_003185C0(igNode *node, igMatrix44f *matrix, igAABox *box);
s32 func_00160B00(igObject *object, igMetaObject *meta);
void func_0033C190(UnkBuffers *buffers, igObject *object);
s32 func_00317E20(void *traversal, igObject *object);
void func_00317E90(igNode *root);
igNode *func_00318560(igNode *node);
igNode *func_003186D0(igNode *node);
igObject *func_00318760(igObject *object, UnkBuffers *buffers);

s32 func_00318730(void *arg0, u8 *found);
void *func_00318740(void *arg0, s32 *count);
void func_003187D0(u16 flag);
void func_00318810(u16 flag);
void func_00318850(u16 flag);
s32 func_00318890(u16 flag);
s32 func_00318DA0(u8 *bits, u16 bit);
UnkSlot4 *func_00319570(UnkSlot4 *slot);
void *func_00319600(UnkSlotSet *set, s32 index);
void *func_00319640(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align);
void func_003196A0(UnkSlotSet *set, s32 index);
s32 func_0031C470(UnkUnit *unit);
void func_0031CEE0(UnkUnit *unit, s32 value);
void func_0031D490(UnkUnit *unit, s32 on);
void func_0031D4C0(UnkUnit *unit, u8 type);

}

/* Replaces the pool in `*ref` with a new arena pool (the release before the new pool is made;
 * three times in func_00318E30). */
static inline void UnkAllocator_create(UnkAllocator **ref) {
    UnkAllocator *old = *ref;

    if (old) {
        igObjectRef::release(old);
    }
    *ref = (UnkAllocator *)igArenaMemoryPool::instantiateFromPool(NULL);
}

/* The node-select function of func_00317E90's traversal: adds every igGeometry whose flag 4
 * is set to D_004FE0B0. */
s32 func_00317E20(void *traversal, igObject *object) {
    igMetaObject *meta = igGeometry::_Meta;

    if (object->getMeta() == meta && (((igNode *)object)->_flags & 4)) {
        func_00161B00(D_004FE0B0, object);
    }
    return 2;
}

/* Collects the flagged geometry under `root` into a new list at D_004FE0B0. */
void func_00317E90(igNode *root) {
    D_004FE0B0 = NULL;
    if (D_004FE0B0._ptr) {
        igRef<igGeometryList>::release(D_004FE0B0._ptr);
    }
    D_004FE0B0._ptr = igGeometryList::instantiateFromPool(NULL);
    igRef<UnkApplyTraversal> traversal = (UnkApplyTraversal *)igTraversal::instantiateFromPool(NULL);
    traversal->_nodeSelectProcEnabled = true;
    traversal->_nodeSelectProc = (void *)func_00317E20;
    traversal->apply(root);
}

#ifdef NON_MATCHING
/* Builds the render list of every geometry func_00317E90 collected: gives each list the
 * geometry's attributes, then builds it in the visual context, inside a begin/end pair (slot
 * 0x340) when one of the geometry attributes has vertex data or a drawable attribute is
 * found. */
void func_00317FB0(void) {
    s32 count = D_004FE0B0->_count;
    s32 i;

    for (i = 0; i < count; i++) {
        igGeometry *geometry = ((igGeometry **)D_004FE0B0->_data)[i];
        UnkRenderList *list = *(UnkRenderList **)((u8 *)geometry + D_00473D78->_offset);

        if (list->attributes == NULL) {
            igAttrList *attributes = geometry->_attributes;

            if (attributes) {
                igObjectRef::addRef(attributes);
            }
            if (list->attributes) {
                igObjectRef::release(list->attributes);
            }
            list->attributes = attributes;
        }
        if (list->state == -1) {
            s32 n = func_002790A0(geometry);
            s32 found = 0;
            s32 j;

            for (j = 0; j < n; j++) {
                igObject *attr = func_00279070(func_00279090(&geometry->_attributes), j);

                if (func_00160B00(attr, igGeometryAttr::getStaticMeta())) {
                    if (func_00279030(func_00279050(attr)) > 0) {
                        func_00279020(geometry, 0);
                        found = 1;
                        break;
                    }
                } else if (func_00278FD0(attr, func_00279010())) {
                    UnkAttrRef ref;
                    s32 drawable;

                    func_00202E40(&ref, attr);
                    drawable = func_001A8930(func_00278FC0(&ref), 5, 0);
                    func_0010A4D0(&ref, -1);
                    if (drawable) {
                        func_00279020(geometry, 0);
                        found = 1;
                        break;
                    }
                } else if (!func_00160B00(attr, func_00278FB0())) {
                    func_00160B00(attr, func_00278FA0());
                }
            }
            if (found) {
                ((UnkVisualContext *)D_00486518->context)->begin(1);
                if (func_00112170(list, D_00486518->context) < 0) {
                    printf(">> buildRenderList error!!\n");
                }
                ((UnkVisualContext *)D_00486518->context)->begin(0);
            } else if (func_00112170(list, D_00486518->context) < 0) {
                printf(">> buildRenderList error!!\n");
            }
        } else {
            printf(">> render list has been created\n");
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00317FB0);
#endif

#ifdef NON_MATCHING
/* Hands every texture of a scene to the renderer's visual context ("prefixTextures"). */
void func_003182B0(igSceneInfo *scene) {
    if (scene != NULL) {
        igTextureList *textures = scene->_textures;
        s32 i;

        if (textures != NULL) {
            for (i = 0; i < textures->_count; i++) {
                ((UnkTexture **)textures->_data)[i]->prefix(D_00486518->context);
            }
        }
    } else {
        printf(">> prefixTextures : warning : igSceneInfo is NULL\n");
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003182B0);
#endif

#ifdef NON_MATCHING
/* A node walker's callback (func_002AE8B0): on an igAttrSet, adds a disabled igDepthStateAttr
 * when `disable` is set, else removes every igDepthStateAttr from its attributes. */
igObject *func_00318350(igObject *object, s32 disable) {
    igAttrSet *cast;

    if (object != NULL && func_00160B00(object, D_00473740)) {
        cast = (igAttrSet *)object;
    } else {
        cast = NULL;
    }
    igRef<igAttrSet> set = cast;
    if (set._ptr) {
        igRef<igAttrSet>::addRef(set._ptr);
    }
    if (set) {
        if (disable) {
            igRef<UnkDepthStateAttr> attr =
                (UnkDepthStateAttr *)igDepthStateAttr::instantiateFromPool(NULL);
            attr->setEnabled(false);
            func_00161B00(set->_attributes, attr);
        } else {
            s32 i;

            for (i = 0; i < set->_attributes->_count; i++) {
                igMetaObject *meta = igDepthStateAttr::_Meta;

                if (((igObject **)set->_attributes->_data)[i]->getMeta() == meta) {
                    igAttrList *list = set->_attributes;
                    igObject *item = ((igObject **)list->_data)[i];

                    if (item) {
                        igObjectRef::release(item);
                    }
                    func_0013AA20(list, i);
                    ((igObject **)list->_data)[list->_count] = NULL;
                }
            }
        }
    }
    return object;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318350);
#endif

/* A node walker's callback: drops the node's bound. */
igNode *func_00318560(igNode *node) {
    node->_bound = NULL;
    return node;
}

#ifdef NON_MATCHING
/* A node walker's callback: grows `box` by the node's igAABox bound moved by the translation
 * row of `matrix`. */
igNode *func_003185C0(igNode *node, igMatrix44f *matrix, igAABox *box) {
    igVolume *volume = node->_bound;
    igAABox *bound;
    s32 i;

    if (volume != NULL && func_00160B00(volume, igAABox::_Meta)) {
        bound = (igAABox *)volume;
    } else {
        bound = NULL;
    }
    igAABox scratch;
    igVec3f corners[8];
    if (bound != NULL) {
        f32 x = matrix->m[3][0];
        f32 y = matrix->m[3][1];
        f32 z = matrix->m[3][2];

        func_001D41C0(bound, corners);
        for (i = 0; i < 8; i++) {
            corners[i].x += x;
            corners[i].y += y;
            corners[i].z += z;
            func_001D4FB0(box, &corners[i]);
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003185C0);
#endif

igNode *func_003186D0(igNode *node) {
    node->_bound = NULL;
    return node;
}

s32 func_00318730(void *arg0, u8 *found) {
    *found = 1;
    return 0;
}

void *func_00318740(void *arg0, s32 *count) {
    (*count)++;
    return arg0;
}

/* A node walker's callback: hands every igSimpleShader to func_0033C190 and counts it. */
igObject *func_00318760(igObject *object, UnkBuffers *buffers) {
    igSimpleShader *shader;

    if (object != NULL && func_00160B00(object, igSimpleShader::_Meta)) {
        shader = (igSimpleShader *)object;
    } else {
        shader = NULL;
    }
    if (shader != NULL) {
        func_0033C190(buffers, shader);
        buffers->unkC++;
    }
    return object;
}

void func_003187D0(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] |= mask;
}

/* Misses: the game loads the mask with lb and inverts it with xori/andi (docs/hard-functions.md). */
#ifdef NON_MATCHING
void func_00318810(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] &= ~mask;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318810);
#endif

void func_00318850(u16 flag) {
    s32 mask = D_00441978[flag & 7];

    D_0048FDE4[flag >> 3] ^= mask;
}

s32 func_00318890(u16 flag) {
    return (D_0048FDE4[flag >> 3] & D_00441978[flag & 7]) != 0;
}

#ifdef NON_MATCHING
/* Stores `value` (clamped to `count` bits) in the `count` game flags from `first`, low bit
 * first; nothing when the range passes flag 0xA00 or is wider than 16. */
void func_003188D0(u16 first, u16 count, u16 value) {
    u16 max;
    u16 bit;
    s32 i;

    if (first + count < 0xA00 && count <= 16) {
        bit = 1;
        max = (1 << count) - 1;
        if (value > max) {
            value = max;
        }
        for (i = 0; i < count; i++) {
            if (value & bit) {
                D_0048FDE0[(first >> 3) + 4] |= D_00441978[first & 7];
            } else {
                D_0048FDE0[(first >> 3) + 4] &= ~(s8)D_00441978[first & 7];
            }
            first++;
            bit <<= 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003188D0);
#endif

#ifdef NON_MATCHING
/* Reads the `count` game flags from `first` as a number, low bit first (0 out of range). */
u16 func_003189D0(u16 first, u16 count) {
    u16 value = 0;
    u16 bit;
    s32 i;

    if (first + count < 0xA00 && count <= 16) {
        bit = 1;
        for (i = 0; i < count; i++) {
            if (D_0048FDE0[(first >> 3) + 4] & D_00441978[first & 7]) {
                value |= bit;
            }
            first++;
            bit <<= 1;
        }
    }
    return value;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_003189D0);
#endif

#ifdef NON_MATCHING
/* Adds one to the number in the `count` game flags from `first`, unless it is at its maximum. */
void func_00318A60(u16 first, u16 count) {
    u16 value = 0;
    u16 next;
    u16 flag;
    u16 bit;
    u16 max;
    s32 i;

    if (first + count < 0xA00 && count <= 16) {
        flag = first;
        bit = 1;
        for (i = 0; i < count; i++) {
            if (D_0048FDE0[(flag >> 3) + 4] & D_00441978[flag & 7]) {
                value |= bit;
            }
            flag++;
            bit <<= 1;
        }
    }
    if (value < (1 << count) - 1) {
        next = value + 1;
        if (first + count < 0xA00 && count <= 16) {
            bit = 1;
            max = (1 << count) - 1;
            if (next > max) {
                next = max;
            }
            for (i = 0; i < count; i++) {
                if (next & bit) {
                    D_0048FDE0[(first >> 3) + 4] |= D_00441978[first & 7];
                } else {
                    D_0048FDE0[(first >> 3) + 4] &= ~(s8)D_00441978[first & 7];
                }
                first++;
                bit <<= 1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318A60);
#endif

#ifdef NON_MATCHING
/* Takes one from the number in the `count` game flags from `first`, unless it is 0. */
void func_00318C00(u16 first, u16 count) {
    u16 value = 0;
    u16 next;
    u16 flag;
    u16 bit;
    u16 max;
    s32 i;

    if (first + count < 0xA00 && count <= 16) {
        flag = first;
        bit = 1;
        for (i = 0; i < count; i++) {
            if (D_0048FDE0[(flag >> 3) + 4] & D_00441978[flag & 7]) {
                value |= bit;
            }
            flag++;
            bit <<= 1;
        }
    }
    if (value != 0) {
        next = (s16)value - 1;
        if (first + count < 0xA00 && count <= 16) {
            bit = 1;
            max = (1 << count) - 1;
            if (next > max) {
                next = max;
            }
            for (i = 0; i < count; i++) {
                if (next & bit) {
                    D_0048FDE0[(first >> 3) + 4] |= D_00441978[first & 7];
                } else {
                    D_0048FDE0[(first >> 3) + 4] &= ~(s8)D_00441978[first & 7];
                }
                first++;
                bit <<= 1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318C00);
#endif

s32 func_00318DA0(u8 *bits, u16 bit) {
    return (D_00441978[bit & 7] & bits[bit >> 3]) != 0;
}

#ifdef NON_MATCHING
/* Prints the current and default memory pools and the allocated size. */
void func_00318DD0(void) {
    printf("currentMemPool = 0x%x\n", D_00470AA0);
    printf("defaultMemPool = 0x%x\n", D_00470A98);
    printf("   alloc size  = %d\n", func_00153DC0());
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318DD0);
#endif

#ifdef NON_MATCHING
/* Sets the memory pools up: grows the manager's pool 0, makes the pool set D_004FE0B8 with
 * the default pool and three arena pools (0x133333 bytes for every pool index but 3, 9
 * and 0x13, 0x40000 for index 3, 0x80000 for slot 1, which also becomes D_00470910's pool), then
 * makes the set's default current. */
void func_00318E30(void) {
    UnkPoolManager *manager = func_001595F0();
    UnkRootPool *root = manager->getPool(0);
    UnkSlotSet *set;
    igObject *def;
    UnkAllocator *arena;
    UnkAllocator *pool;
    void *block1;
    void *block2;
    void *block3;

    root->setSize(0x1A8CD00);
    set = (UnkSlotSet *)func_0014F420(0x60);
    if (set) {
        set = func_00319510(set);
    }
    D_004FE0B8 = set;
    D_004FE0B8->fallback = D_00470AA0;
    def = D_00470AA0;
    if (def != NULL && func_00160B00(def, igArenaMemoryPool::_Meta)) {
        arena = (UnkAllocator *)def;
    } else {
        arena = NULL;
    }
    D_004FE0B8->arena44 = arena;

    block1 = root->alloc(0x133333, 0x80);
    UnkAllocator_create(&D_004FE0B8->arena48);
    D_004FE0B8->arena48->init(block1, 0x133333, 1);
    D_004FE0B8->arena48->setSize(0x133333);
    D_004FE0B8->arena48->unk84(0x133333);
    D_004FE0B8->arena48->unkA4(0x133333);
    D_004FE0B8->arena48->activate();
    pool = D_004FE0B8->arena48;
    manager->setPool(0, pool);
    manager->setPool(1, pool);
    manager->setPool(2, pool);
    manager->setPool(4, pool);
    manager->setPool(5, pool);
    manager->setPool(6, pool);
    manager->setPool(7, pool);
    manager->setPool(8, pool);
    manager->setPool(0xA, pool);
    manager->setPool(0xB, pool);
    manager->setPool(0xC, pool);
    manager->setPool(0xD, pool);
    manager->setPool(0xE, pool);
    manager->setPool(0xF, pool);
    manager->setPool(0x10, pool);
    manager->setPool(0x11, pool);
    manager->setPool(0x12, pool);
    manager->setPool(0x14, pool);
    manager->setPool(0x15, pool);
    manager->setPool(0x16, pool);

    block2 = root->alloc(0x40000, 0x80);
    UnkAllocator_create(&D_004FE0B8->arena4C);
    D_004FE0B8->arena4C->init(block2, 0x40000, 1);
    D_004FE0B8->arena4C->setSize(0x40000);
    D_004FE0B8->arena4C->unk84(0x40000);
    D_004FE0B8->arena4C->unkA4(0x40000);
    D_004FE0B8->arena4C->activate();
    manager->setPool(3, D_004FE0B8->arena4C);

    block3 = root->alloc(0x80000, 0x80);
    UnkAllocator_create(&D_004FE0B8->slots[1]);
    D_004FE0B8->slots[1]->init(block3, 0x80000, 1);
    D_004FE0B8->slots[1]->setSize(0x80000);
    D_004FE0B8->slots[1]->unk84(0x80000);
    D_004FE0B8->slots[1]->unkA4(0x80000);
    D_004FE0B8->slots[1]->activate();
    D_00470910->setPool34(D_004FE0B8->slots[1]);
    func_003196A0(D_004FE0B8, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00318E30);
#endif

#ifdef NON_MATCHING
/* UnkSlotSet's constructor: clears 0x44-0x4C and constructs the four slots. */
UnkSlotSet *func_00319510(UnkSlotSet *set) {
    set->arena44._ptr = NULL;
    set->arena48 = NULL;
    set->arena4C = NULL;
    func_00100270(set->slots, (void *)func_00319570, (void *)func_00319580, 4, 4);
    return set;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319510);
#endif

UnkSlot4 *func_00319570(UnkSlot4 *slot) {
    slot->value = 0;
    return slot;
}

/* UnkSlot4's deleting destructor: releases the slot's object. */
UnkSlot4 *func_00319580(UnkSlot4 *slot, s32 flags) {
    if (slot) {
        if (slot->value) {
            igObjectRef::release(slot->value);
        }
        if ((s16)flags > 0) {
            func_001004F0(slot);
        }
    }
    return slot;
}

void *func_00319600(UnkSlotSet *set, s32 index) {
    if (index >= 0 && index < 4 && set->slots[index] != NULL) {
        return set->slots[index];
    }
    return set->fallback;
}

/* Allocates `size` bytes through the owner's allocator and clears them. */
void *func_00319640(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align) {
    void *p;
    u32 n = size;

    p = owner->allocator->alloc(size, align);
    memset(p, 0, n);
    return p;
}

void func_003196A0(UnkSlotSet *set, s32 index) {
    if (index >= 0 && set->slots[index] != NULL) {
        D_00470A98 = set->slots[index];
    } else {
        D_00470A98 = set->fallback;
    }
}

/* Checks that `size` bytes can be allocated through the owner's allocator (allocates, clears
 * and frees them). */
s32 func_003196E0(UnkAllocOwner *owner, s32 arg1, u32 size, s32 align) {
    void *p;
    u32 n = size;

    p = owner->allocator->alloc(size, align);

    memset(p, 0, n);
    if (p == NULL) {
        return 0;
    }
    if (p) {
        func_0014F610(p);
    }
    return 1;
}

#ifdef NON_MATCHING
/* Makes `pool` (or slot 2 of D_004FE0B8 while game flag 0x4D2 is set) the pool of both
 * of D_00470910's references. */
void func_00319760(igObject *pool) {
    if ((D_0048FE7E[0] & D_00441978[2]) ? 1 : 0) {
        if (D_004FE0B8->slots[2] != NULL) {
            D_00470910->setPool38(D_004FE0B8->slots[2]);
            D_00470910->setPool3C(D_004FE0B8->slots[2]);
        }
    } else {
        if (pool == NULL) {
            return;
        }
        D_00470910->setPool38(pool);
        D_00470910->setPool3C(pool);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319760);
#endif

#ifdef NON_MATCHING
/* Copies a width x height block of 4-bit pixels (two per byte) from `src` to (x, y) of a page
 * `stride` pixels wide. */
void func_00319910(u8 *dst, s32 stride, s32 arg2, s32 x, s32 y, u8 *src, s32 width, s32 height) {
    s32 skip;
    s32 row;
    s32 i;

    dst += (x + y * stride) >> 1;
    skip = (stride - width) >> 1;
    for (row = 0; row < height; row++) {
        for (i = 0; i < width; i += 2) {
            *dst++ = *src++;
        }
        dst += skip;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319910);
#endif

#ifdef NON_MATCHING
/* Copies a width x height block of 8-bit pixels from `src` to (x, y) of a page `stride` pixels
 * wide. */
void func_00319980(u8 *dst, s32 stride, s32 arg2, s32 x, s32 y, u8 *src, s32 width, s32 height) {
    s32 row;
    s32 i;

    dst += x + y * stride;
    for (row = 0; row < height; row++) {
        for (i = 0; i < width; i++) {
            *dst++ = *src++;
        }
        dst += stride - width;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319980);
#endif

/* Loads an image by its magic: "q_"/"Q_" through func_00319B00, "BM" through func_0031A830;
 * PNG is recognised but not loaded. */
s32 func_00319A60(void *arg0, void *arg1, void *arg2, u8 *data, s32 size) {
    s32 byte1 = data[1] << 8;
    u16 magic = data[0] | byte1;

    if (magic == 0x5F71 || magic == 0x5F51) {
        return func_00319B00(arg0, arg1, arg2, data, size);
    }
    if (magic == 0x4D42) {
        return func_0031A830(arg0, arg1, arg2, data, size);
    }
    if ((data[3] << 24 | (byte1 | data[2] << 16)) == 0x474E5000) {
        return 0;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_00319B00);

INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031A830);

/* Drops two references and frees a buffer (an image loader's clean-up). */
void func_0031B3A0(igObjectRef *ref0, igObjectRef *ref1, void **buffer) {
    if (ref0) {
        *ref0 = NULL;
    }
    if (ref1) {
        *ref1 = NULL;
    }
    if (buffer && *buffer) {
        func_0014F610(*buffer);
    }
}

/* Fills a sprite record: the four corners of a w x h quad with its pivot (px, py) at the
 * origin, and the texture coordinates of the (u, v, w, h) rectangle of a texW x texH page. */
void func_0031B470(UnkModelRecord *rec, s32 u, s32 v, s32 w, s32 h, u16 id, s32 texW,
                   s32 texH, s32 index, f32 px, f32 py) {
    rec->pos[0].x = -px;
    rec->pos[0].y = -py;
    rec->pos[0].z = 0.0f;
    rec->pos[0].w = 1.0f;
    rec->pos[1].x = w - px;
    rec->pos[1].y = -py;
    rec->pos[1].z = 0.0f;
    rec->pos[1].w = 1.0f;
    rec->pos[2].x = -px;
    rec->pos[2].y = h - py;
    rec->pos[2].z = 0.0f;
    rec->pos[2].w = 1.0f;
    rec->pos[3].x = w - px;
    rec->pos[3].y = h - py;
    rec->pos[3].z = 0.0f;
    rec->pos[3].w = 1.0f;
    rec->u0 = (f32)u / texW;
    rec->v0 = (f32)v / texH;
    rec->unk58 = id;
    rec->u1 = (f32)(u + w) / texW;
    rec->v1 = (f32)(v + h) / texH;
    rec->px = px;
    rec->py = py;
    rec->index = index;
}

#ifdef NON_MATCHING
/* Writes a sprite record's corners into `out`, moved by the alignment: 0 the pivot, 1 the
 * left/top edge, 2 the right/bottom edge, 3 the centre (per axis). */
void func_0031B560(UnkModelRecord *rec, UnkVec4 *out, s32 alignX, s32 alignY) {
    if (alignX == 0 && alignY == 0) {
        out[0].x = rec->pos[0].x;
        out[0].y = rec->pos[0].y;
        out[0].z = rec->pos[0].z;
        out[0].w = rec->pos[0].w;
        out[1].x = rec->pos[1].x;
        out[1].y = rec->pos[1].y;
        out[1].z = rec->pos[1].z;
        out[1].w = rec->pos[1].w;
        out[2].x = rec->pos[2].x;
        out[2].y = rec->pos[2].y;
        out[2].z = rec->pos[2].z;
        out[2].w = rec->pos[2].w;
        out[3].x = rec->pos[3].x;
        out[3].y = rec->pos[3].y;
        out[3].z = rec->pos[3].z;
        out[3].w = rec->pos[3].w;
    } else {
        f32 w = rec->pos[1].x - rec->pos[0].x;
        f32 h = rec->pos[2].y - rec->pos[0].y;
        f32 y;
        f32 x;

        y = x = 0.0f;

        switch (alignX) {
        case 0:
            x = -rec->px;
            break;
        case 1:
            break;
        case 2:
            x = -w;
            break;
        case 3:
            x = -w / 2.0f;
            break;
        }
        switch (alignY) {
        case 0:
            y = -rec->py;
            break;
        case 1:
            y = 0.0f;
            break;
        case 2:
            y = -h;
            break;
        case 3:
            y = -h / 2.0f;
            break;
        }
        out[0].x = x;
        out[0].y = y;
        out[0].z = 0.0f;
        out[0].w = 1.0f;
        out[1].x = x + w;
        out[1].y = y;
        out[1].z = 0.0f;
        out[1].w = 1.0f;
        out[2].x = x;
        out[2].y = y + h;
        out[2].z = 0.0f;
        out[2].w = 1.0f;
        out[3].x = x + w;
        out[3].y = y + h;
        out[3].z = 0.0f;
        out[3].w = 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B560);
#endif

#ifdef NON_MATCHING
/* UnkModel's constructor: loads the image file `data` (up to four images, a CLUT list and the
 * sprite records), makes a texture in the visual context for each image (from pool slot 0
 * of D_004FE0B8), a CLUT object per CLUT, and sets the textures' filtering by flag 2. */
UnkModel *func_0031B730(UnkModel *model, u8 *data, s32 *key, u32 flags) {
    s32 result;
    s32 i;

    func_00100270(model->images, (void *)func_001054E0, (void *)func_00105460, 4, 4);
    model->objectList._ptr = NULL;
    u32 byte1 = data[1] << 8;
    u16 magic = data[0] | byte1;

    if (magic == 0x5F71 || magic == 0x5F51) {
        result = func_00319B00(model->images, &model->objectList, &model->records, data,
                               (flags & 4) | 0x60000);
    } else if (magic == 0x4D42) {
        result = func_0031A830(model->images, &model->objectList, &model->records, data,
                               (flags & 4) | 0x60000);
    } else if ((data[3] << 24 | (byte1 | data[2] << 16)) == 0x474E5000) {
        result = 0;
    } else {
        result = 0;
    }
    model->flags = flags & 6;
    model->refs = 0;
    model->key = *key;
    model->objects = NULL;
    model->objectCount = result & 0xFFFF;
    model->recordCount = (u32)result >> 16;
    switch (model->images[0]->_pfmt) {
    case 7:
        model->bpp = 32;
        break;
    case 5:
        model->bpp = 24;
        break;
    case 0xA:
        model->bpp = 16;
        break;
    case 8:
        model->bpp = 16;
        break;
    case 0x10000:
        model->bpp = 8;
        break;
    case 0x10001:
        model->bpp = 4;
        break;
    default:
        model->bpp = 0;
        break;
    }
    model->textureCount = 0;
    for (i = 0; i < 4; i++) {
        if (model->images[i]) {
            model->widths[i] = model->images[i]->_px;
            model->heights[i] = model->images[i]->_py;
            model->textureCount++;
            model->values[i] = ((UnkVisualContext *)D_00486518->context)
                                   ->createTexture(model->images[i]->_px, model->images[i]->_py,
                                                   model->images[i]->_pfmt, 0, 0);
        }
    }
    if (model->objectList) {
        igPsx2VisualContext *cast;
        igVisualContext *current;

        model->objects = (igObject **)func_0014F420(model->objectCount * 4);
        current = D_00486518->context;
        if (current != NULL && func_00160B00(current, igPsx2VisualContext::_Meta)) {
            cast = (igPsx2VisualContext *)current;
        } else {
            cast = NULL;
        }
        igRef<igPsx2VisualContext> context = cast;
        if (context._ptr) {
            igRef<igPsx2VisualContext>::addRef(context._ptr);
        }
        for (i = 0; i < model->objectCount; i++) {
            igObject *clut;

            if (model->bpp == 4) {
                model->objects[i] = func_001B3BE0(context, 0x10, 0);
            } else {
                model->objects[i] = func_001B3BE0(context, 0x100, 1);
            }
            clut = ((igObject **)((igDataList *)model->objectList._ptr)->_data)[i];
            if (clut == NULL || !func_00160B00(clut, igClut::_Meta)) {
                clut = NULL;
            }
            func_001B3E20(context, model->objects[i], (igClut *)clut);
        }
    }
    func_003196A0(D_004FE0B8, 0);
    for (i = 0; i < model->textureCount; i++) {
        ((UnkVisualContext *)D_00486518->context)->loadTexture(model->values[i], model->images[i]);
    }
    func_003196A0(D_004FE0B8, -1);
    UnkVisualContext *context = (UnkVisualContext *)D_00486518->context;
    for (i = 0; i < model->textureCount; i++) {
        if (flags & 2) {
            context->unk21C(model->values[i], 1);
            context->unk224(model->values[i], 1);
        } else {
            context->unk21C(model->values[i], 0);
            context->unk224(model->values[i], 0);
        }
        context->unk214(model->values[i], 0, 0);
    }
    return model;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031B730);
#endif

#ifdef NON_MATCHING
/* UnkModel's deleting destructor: drops its images and frees its textures in the visual
 * context, hands its objects back to the igPsx2VisualContext, frees its buffers; then the
 * members' destructors (written out, as the compiler-generated destructor runs them). */
UnkModel *func_0031BCC0(UnkModel *model, s32 flags) {
    s32 i;

    if (model) {
        {
            igPsx2VisualContext *cast;
            igVisualContext *current;

            for (i = 0; i < model->textureCount; i++) {
                model->images[i] = NULL;
                ((UnkVisualContext *)D_00486518->context)->freeTexture(model->values[i]);
            }
            current = D_00486518->context;
            if (current != NULL && func_00160B00(current, igPsx2VisualContext::_Meta)) {
                cast = (igPsx2VisualContext *)current;
            } else {
                cast = NULL;
            }
            igRef<igPsx2VisualContext> context = cast;
            if (context._ptr) {
                igRef<igPsx2VisualContext>::addRef(context._ptr);
            }
            if (model->objectList) {
                for (i = 0; i < model->objectCount; i++) {
                    func_001B3A40(context, model->objects[i]);
                }
                model->objectList = NULL;
                if (model->objects) {
                    if (model->objects) {
                        func_0014F610(model->objects);
                    }
                    model->objects = NULL;
                }
            }
            if (model->records) {
                if (model->records) {
                    func_0014F610(model->records);
                }
                model->records = NULL;
            }
        }
        model->objectList.~igRef();
        func_00100200(model->images, (void *)func_00105460, 4, 4);
        if ((s16)flags > 0) {
            func_0014F780(model);
        }
    }
    return model;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BCC0);
#endif

#ifdef NON_MATCHING
/* Passes each of the model's textures to the renderer's visual context (slot 0x214). */
void func_0031BF50(UnkModel *model, s32 arg1) {
    UnkVisualContext *context = (UnkVisualContext *)D_00486518->context;
    s32 i;

    for (i = 0; i < model->textureCount; i++) {
        context->unk214(model->values[i], arg1, arg1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BF50);
#endif

#ifdef NON_MATCHING
/* UnkUnit's constructor: on model `model` with `flags`, white-grey channels, no parent. */
UnkUnit *func_0031BFF0(UnkUnit *unit, s32 model, u32 flags) {
    s32 i;

    for (i = 0; i < 4; i++) {
        unit->channels[i].color.r = 0xCD;
        unit->channels[i].color.g = 0xCD;
        unit->channels[i].color.b = 0xCD;
        unit->channels[i].color.a = 0x80;
        unit->channels[i].bits = 0;
        unit->channels[i].unk8 = 0;
    }
    unit->model = model;
    unit->flags = flags;
    unit->layer = 0;
    unit->record = 0;
    unit->unkC2 = 0;
    unit->scrollU = 0.0f;
    unit->scrollV = 0.0f;
    unit->offset.x = 1.0f;
    unit->offset.y = 1.0f;
    unit->unk40 = 0;
    unit->self = unit;
    unit->key = -1;
    for (i = 0; i < 4; i++) {
        unit->channels[i].color.r = 0xCD;
        unit->channels[i].color.g = 0xCD;
        unit->channels[i].color.b = 0xCD;
        unit->channels[i].color.a = 0x80;
        unit->channels[i].bits = 0;
        unit->channels[i].unk8 = 0;
    }
    func_002AFD20(unit);
    unit->pos.z = 318.0f;
    unit->parent = NULL;
    return unit;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031BFF0);
#endif

#ifdef NON_MATCHING
/* UnkUnit's copy constructor: the other unit's model, flags (bits 3-7 and 16-30), layer, key,
 * scroll, offset, colours, pose, change bits (marked changed) and parent. */
UnkUnit *func_0031C120(UnkUnit *unit, UnkUnit *other) {
    s32 i;

    for (i = 0; i < 4; i++) {
        unit->channels[i].color.r = 0xCD;
        unit->channels[i].color.g = 0xCD;
        unit->channels[i].color.b = 0xCD;
        unit->channels[i].color.a = 0x80;
        unit->channels[i].bits = 0;
        unit->channels[i].unk8 = 0;
    }
    unit->flags = other->flags & 0x7FFF00F8;
    unit->layer = other->layer;
    unit->unk40 = 0;
    unit->self = unit;
    unit->key = -1;
    func_0031FDB0(&unit->key, other->key);
    unit->model = other->model;
    unit->record = other->record;
    unit->unkC2 = other->unkC2;
    /* The game loads and stores this byte twice (probably two members or views at 0xD8). */
    unit->type = other->type;
    unit->scrollU = other->scrollU;
    unit->scrollV = other->scrollV;
    unit->offset.x = other->offset.x;
    unit->offset.y = other->offset.y;
    unit->channels[0].color.r = other->channels[0].color.r;
    unit->channels[0].color.g = other->channels[0].color.g;
    unit->channels[0].color.b = other->channels[0].color.b;
    unit->channels[0].color.a = other->channels[0].color.a;
    unit->channels[0].bits |= 1;
    unit->channels[1].color.r = other->channels[1].color.r;
    unit->channels[1].color.g = other->channels[1].color.g;
    unit->channels[1].color.b = other->channels[1].color.b;
    unit->channels[1].color.a = other->channels[1].color.a;
    unit->channels[1].bits |= 1;
    unit->channels[2].color.r = other->channels[2].color.r;
    unit->channels[2].color.g = other->channels[2].color.g;
    unit->channels[2].color.b = other->channels[2].color.b;
    unit->channels[2].color.a = other->channels[2].color.a;
    unit->channels[2].bits |= 1;
    unit->channels[3].color.r = other->channels[3].color.r;
    unit->channels[3].color.g = other->channels[3].color.g;
    unit->channels[3].color.b = other->channels[3].color.b;
    unit->channels[3].color.a = other->channels[3].color.a;
    unit->channels[3].bits |= 1;
    func_002AFD20(unit);
    unit->pos.z = 318.0f;
    unit->parent = NULL;
    unit->pos.x = other->pos.x;
    unit->pos.y = other->pos.y;
    unit->pos.z = other->pos.z;
    unit->pos.w = other->pos.w;
    unit->rot.x = other->rot.x;
    unit->rot.y = other->rot.y;
    unit->rot.z = other->rot.z;
    unit->rot.w = other->rot.w;
    unit->scale.x = other->scale.x;
    unit->scale.y = other->scale.y;
    unit->scale.z = other->scale.z;
    unit->scale.w = other->scale.w;
    unit->dirty = other->dirty;
    unit->dirty |= 3;
    unit->parent = other->parent;
    return unit;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C120);
#endif

/* UnkUnit's deleting destructor. */
UnkUnit *func_0031C370(UnkUnit *unit, s32 flags) {
    if (unit) {
        func_002B03F0(unit, &unit->pos, 0, 0);
        func_002AFF50(unit, &unit->scale, 0, 0);
        func_002B6000((u32)unit, (u32)&unit->unkDC);
        if ((s16)flags > 0) {
            func_0014F780(unit);
        }
    }
    return unit;
}

/* Switches the unit to model `model`: releases the old one and takes a reference to the new. */
void func_0031C3F0(UnkUnit *unit, u16 model) {
    UnkModel *m;

    func_0031D720(D_004FE0D0, unit->model);
    unit->model = model;
    m = D_004FE0D0->models[unit->model];
    m->refs++;
    m->flags &= ~0xE000;
}

s32 func_0031C470(UnkUnit *unit) {
    UnkModel *model = D_004FE0D0->models[unit->model];
    UnkModelRecord *record = &model->records[unit->record];

    return model->values[record->index];
}

#ifdef NON_MATCHING
/* Sets (mode > 0), clears (mode 0) or keeps (mode < 0) the unit's flag bits 16-30 in `bits`,
 * then applies the changed visibility bits. */
void func_0031C4C0(UnkUnit *unit, u32 bits, s32 mode) {
    if (mode < 0) {
        unit->flags = (u64)unit->flags;
    } else if (mode != 0) {
        unit->flags |= bits & 0x7FFF0000;
    } else {
        unit->flags &= ~bits | 0x8000FFFF;
    }
    if (bits & 0x10000) {
        func_002B02D0(unit, unit->flags & 0x10000);
    }
    if (bits & 0x20000) {
        func_002B0360(unit, unit->flags & 0x20000);
    }
    if (bits & 0xF30000) {
        unit->dirty |= 3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C4C0);
#endif

#ifdef NON_MATCHING
/* Updates a unit for the frame: -1 when it is waiting on func_002B5EE0, 0 when hidden, else
 * rebuilds it and latches its change bits. */
s32 func_0031C5A0(UnkUnit *unit) {
    if ((unit->flags & 0x4000000) && !func_002B5EE0((u32)unit, (u32)&unit->unkDC)) {
        return -1;
    }
    if (!(unit->flags & 0x80)) {
        return 0;
    }
    func_0031C6E0(unit);
    unit->dirty = (unit->dirty & 3) ? unit->dirty | 8 : unit->dirty & ~8;
    unit->dirty &= ~3;
    unit->channels[0].bits = (unit->channels[0].bits & 1) ? unit->channels[0].bits | 2 : unit->channels[0].bits & 2;
    unit->channels[0].bits &= ~1;
    unit->channels[1].bits = (unit->channels[1].bits & 1) ? unit->channels[1].bits | 2 : unit->channels[1].bits & 2;
    unit->channels[1].bits &= ~1;
    unit->channels[2].bits = (unit->channels[2].bits & 1) ? unit->channels[2].bits | 2 : unit->channels[2].bits & 2;
    unit->channels[2].bits &= ~1;
    unit->channels[3].bits = (unit->channels[3].bits & 1) ? unit->channels[3].bits | 2 : unit->channels[3].bits & 2;
    unit->channels[3].bits &= ~1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C5A0);
#endif

#ifdef NON_MATCHING
/* Rebuilds the unit's corners when it or a parent changed: the record's corners, aligned by
 * flag bits 20-23, through the unit's matrix (times its parents' with z dropped), less half
 * a pixel. */
void func_0031C6E0(UnkUnit *unit) {
    s32 dirty;

    if (unit->parent) {
        dirty = func_0031CBB0(unit) || func_0031C9C0(unit->parent);
    } else {
        dirty = func_0031CBB0(unit);
    }
    if (dirty) {
        UnkVec4 *row;
        UnkVec4 t;
        igMatrix44f world;
        igMatrix44f unused;

        func_002AFDA0(unit, &world);
        if (unit->parent) {
            /* The game calls func_001999F0 here, Alchemy's out-of-line copy of this
             * constructor (it calls func_001D9A20 and returns the matrix). */
            igMatrix44f parent;

            func_0031C840(unit->parent, &parent);
            world.m[3][2] = 0.0f;
            func_0031C830(&world, &parent);
        }
        func_0031B560(&D_004FE0D0->models[unit->model]->records[unit->record], unit->corners,
                      (unit->flags & 0x300000) >> 20, (unit->flags & 0xC00000) >> 22);
        row = (UnkVec4 *)world.m[3];
        t.x = row->x - 0.5f;
        t.y = row->y - 0.5f;
        t.z = row->z;
        t.w = row->w;
        row->x = t.x;
        row->y = t.y;
        row->z = t.z;
        row->w = t.w;
        func_001DB8C0(&world, unit->corners, unit->corners, 4);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C6E0);
#endif

/* m = m * other. */
void func_0031C830(igMatrix44f *m, igMatrix44f *other) {
    func_001D9B90(m, m, other);
}

#ifdef NON_MATCHING
/* The unit's matrix times its parent's world matrix, the unit's translation z dropped first. */
void func_0031C840(UnkUnit *unit, igMatrix44f *out) {
    func_002AFDA0(unit, out);
    if (unit->parent) {
        igMatrix44f parent;

        func_0031C840(unit->parent, &parent);
        out->m[3][2] = 0.0f;
        func_001D9B90(out, out, &parent);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C840);
#endif

#ifdef NON_MATCHING
/* Whether the unit or one of its parents changed. */
s32 func_0031C9C0(UnkUnit *unit) {
    if (unit->parent) {
        return func_0031CBB0(unit) || func_0031C9C0(unit->parent);
    }
    return func_0031CBB0(unit);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031C9C0);
#endif

/* The unit's own change bits (0, 1 and 3). */
s32 func_0031CBB0(UnkUnit *unit) {
    return unit->dirty & 0xB;
}

#ifdef NON_MATCHING
/* Sets a unit up: layer (0-63), record of its model (clamped), position, scale and flags. */
void func_0031CBC0(UnkUnit *unit, s32 layer, s32 record, s32 x, s32 y, s32 sx, s32 sy, u32 flags) {
    UnkModel *model;
    UnkVec4 pos;

    if (layer < 0) {
        layer = 0;
    }
    if (layer >= 0x40) {
        layer = 0x3F;
    }
    unit->layer = layer;
    model = D_004FE0D0->models[unit->model];
    if (record >= model->recordCount) {
        record = model->recordCount - 1;
    }
    if (record < 0) {
        record = 0;
    }
    unit->record = record;
    unit->unkC2 = model->records[record].unk58;
    unit->value = D_004FE0D0->models[unit->model]->values[D_004FE0D0->models[unit->model]->records[unit->record].index];
    unit->flags = flags | 0x88;
    pos.x = x;
    pos.y = y;
    pos.z = 318.0f;
    pos.w = 1.0f;
    func_002B03F0(unit, &pos, 0, 0);
    func_0031CD10(unit, sx, sy);
    unit->dirty |= 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CBC0);
#endif

/* Sets the unit's scale in 1/256ths. */
void func_0031CD10(UnkUnit *unit, s32 sx, s32 sy) {
    UnkVec4 scale;

    scale.x = sx / 256.0f;
    scale.y = sy / 256.0f;
    scale.z = 1.0f;
    scale.w = 1.0f;
    func_002AFF50(unit, &scale, 0, 0);
    func_002B02D0(unit, unit->flags & 0x10000);
    func_002B0360(unit, unit->flags & 0x20000);
    unit->dirty |= 3;
}

/* Sets one of the unit's channels, or all four when `channel` is negative. */
void func_0031CDB0(UnkUnit *unit, s32 channel, UnkColor *color, s32 arg3, s32 arg4) {
    if (channel < 0) {
        func_0031FA20(unit->channels, color, arg3, arg4);
    } else {
        func_0031F700(&unit->channels[channel], color, arg3, arg4);
    }
}

#ifdef NON_MATCHING
/* Sets the alpha of one channel's colour, or of all four when `channel` is negative. */
void func_0031CE10(UnkUnit *unit, s32 channel, u8 alpha, s32 arg3, s32 arg4) {
    if (channel < 0) {
        UnkColor colors[4];
        s32 i;

        for (i = 0; i < 4; i++) {
            colors[i].r = unit->channels[i].color.r;
            colors[i].g = unit->channels[i].color.g;
            colors[i].b = unit->channels[i].color.b;
            colors[i].a = unit->channels[i].color.a;
            colors[i].a = alpha;
        }
        func_0031FC20(unit->channels, colors, arg3, arg4);
    } else {
        UnkColor color;

        color.r = unit->channels[channel].color.r;
        color.g = unit->channels[channel].color.g;
        color.b = unit->channels[channel].color.b;
        color.a = unit->channels[channel].color.a;
        color.a = alpha;
        func_0031F700(&unit->channels[channel], &color, arg3, arg4);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CE10);
#endif

/* Sets unkC2 to `value`, or to the record's default when `value` is negative. */
void func_0031CEE0(UnkUnit *unit, s32 value) {
    if (value < 0) {
        value = D_004FE0D0->models[unit->model]->records[unit->record].unk58;
    }
    unit->unkC2 = value;
}

#ifdef NON_MATCHING
/* Animates the unit's u scroll towards `target`, kept in [0, 1]. */
void func_0031CF30(UnkUnit *unit, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&unit->scrollU, &target, arg1, 7, arg2);
    func_002B6360(&unit->scrollU, func_0031D510, unit);
    while (unit->scrollU < 0.0f) {
        unit->scrollU += 1.0f;
    }
    while (unit->scrollU > 1.0f) {
        unit->scrollU -= 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CF30);
#endif

#ifdef NON_MATCHING
/* Animates the unit's v scroll towards `target`, kept in [0, 1]. */
void func_0031CFF0(UnkUnit *unit, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&unit->scrollV, &target, arg1, 7, arg2);
    func_002B6360(&unit->scrollV, func_0031D510, unit);
    while (unit->scrollV < 0.0f) {
        unit->scrollV += 1.0f;
    }
    while (unit->scrollV > 1.0f) {
        unit->scrollV -= 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031CFF0);
#endif

#ifdef NON_MATCHING
/* Moves the unit's offset to `offset` now, or animates it there over `frames` frames; the low
 * byte of `packed` is a count less one, the high bits a mode (as func_00331060). */
void func_0031D0B0(UnkUnit *unit, UnkVec2 offset, s32 frames, s32 packed) {
    u32 mode;
    s32 count;

    count = (packed & 0xFF) + 1;
    mode = (packed >> 8) & 0xFFFFFF;

    if (!(mode & 0x1028)) {
        func_002B6000((u32)&unit->offset.x, (u32)&unit->value);
    }
    if (frames == 0) {
        unit->offset.x = offset.x;
        unit->offset.y = offset.y;
    } else {
        func_002B4E30(&unit->offset.x, 0, &unit->offset.x, &offset.x, 7, count, mode, frames);
        func_002B4E30(&unit->offset.y, 0, &unit->offset.y, &offset.y, 7, count, mode | 0x8000, frames);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D0B0);
#endif

/* Animates the unit's x offset towards `target`. */
void func_0031D190(UnkUnit *unit, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&unit->offset.x, &target, arg1, 7, arg2);
}

/* Animates the unit's y offset towards `target`. */
void func_0031D1C0(UnkUnit *unit, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&unit->offset.y, &target, arg1, 7, arg2);
}

/* Rebuilds the unit and copies out its four corners. */
void func_0031D1F0(UnkUnit *unit, UnkVec4 *out) {
    func_0031C6E0(unit);
    out[0].x = unit->corners[0].x;
    out[0].y = unit->corners[0].y;
    out[0].z = unit->corners[0].z;
    out[0].w = unit->corners[0].w;
    out[1].x = unit->corners[1].x;
    out[1].y = unit->corners[1].y;
    out[1].z = unit->corners[1].z;
    out[1].w = unit->corners[1].w;
    out[2].x = unit->corners[2].x;
    out[2].y = unit->corners[2].y;
    out[2].z = unit->corners[2].z;
    out[2].w = unit->corners[2].w;
    out[3].x = unit->corners[3].x;
    out[3].y = unit->corners[3].y;
    out[3].z = unit->corners[3].z;
    out[3].w = unit->corners[3].w;
}

#ifdef NON_MATCHING
/* The unit's record corners through its matrix, less half a pixel. */
void func_0031D2A0(UnkUnit *unit, UnkVec4 *out) {
    UnkModel *model;
    UnkVec4 *row;
    UnkVec4 t;
    s32 i;
    igMatrix44f world;

    func_002AFDA0(unit, &world);
    model = D_004FE0D0->models[unit->model];
    for (i = 0; i < 4; i++) {
        out[i].x = model->records[unit->record].pos[i].x;
        out[i].y = model->records[unit->record].pos[i].y;
        out[i].z = model->records[unit->record].pos[i].z;
        out[i].w = model->records[unit->record].pos[i].w;
    }
    row = (UnkVec4 *)world.m[3];
    t.x = row->x - 0.5f;
    t.y = row->y - 0.5f;
    t.z = row->z;
    t.w = row->w;
    row->x = t.x;
    row->y = t.y;
    row->z = t.z;
    row->w = t.w;
    func_001DB8C0(&world, out, out, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D2A0);
#endif

#ifdef NON_MATCHING
/* The mean alpha of one channel, or of all four when `channel` is out of range (the count
 * starts at one). */
u8 func_0031D3A0(UnkUnit *unit, s32 channel) {
    UnkColor color;
    s32 first = (channel >= 0 && channel < 4) ? channel : 0;
    s32 last = (channel >= 0 && channel < 4) ? channel : 3;
    u32 sum = 0;
    u32 count = 1;
    s32 i;

    for (i = first; i <= last; i++) {
        func_0031F830(&unit->channels[i], &color);
        sum += unit->channels[i].color.a;
        count++;
    }
    return sum / count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D3A0);
#endif

void func_0031D490(UnkUnit *unit, s32 on) {
    if (on) {
        unit->flags |= 8;
    } else {
        unit->flags &= ~8;
    }
}

void func_0031D4C0(UnkUnit *unit, u8 type) {
    unit->flags &= ~0x70;
    unit->flags |= 0x20;
    unit->type = type;
    unit->parent = (UnkUnit *)(D_004FDFD0->entries[type] + 0x40);
}

#ifdef NON_MATCHING
/* The scroll animations' callback: keeps the value in [0, 1]. */
void func_0031D510(UnkAnimRef *anim, UnkUnit *unit) {
    f32 *value = anim->value;

    while (*value < 0.0f) {
        *value += 1.0f;
    }
    while (*value > 1.0f) {
        *value -= 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D510);
#endif

#ifdef NON_MATCHING
/* UnkModelSet's constructor: no units, no models. */
UnkModelSet *func_0031D580(UnkModelSet *set) {
    s32 i;

    set->count = 0;
    for (i = 0; i < 0x500; i++) {
        set->units[i] = NULL;
    }
    for (i = 0; i < 0x140; i++) {
        set->models[i] = NULL;
    }
    return set;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D580);
#endif

#ifdef NON_MATCHING
/* UnkModelSet's deleting destructor: frees every unit and model. */
UnkModelSet *func_0031D610(UnkModelSet *set, s32 flags) {
    s32 i;

    if (set) {
        for (i = 0; i < 0x500; i++) {
            if (set->units[i] != NULL) {
                func_0031D990(set, i);
            }
        }
        for (i = 0; i < 0x140; i++) {
            if (set->models[i] != NULL) {
                func_0031BCC0(set->models[i], 1);
            }
        }
        if ((s16)flags > 0) {
            func_0014F780(set);
        }
    }
    return set;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D610);
#endif

#ifdef NON_MATCHING
/* Whether a model is marked for release (state 0x2000). */
s32 func_0031D6D0(UnkModelSet *set) {
    s32 i;

    for (i = 0; i < 0x140; i++) {
        if (set->models[i] != NULL && (set->models[i]->flags & 0x2000)) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D6D0);
#endif

#ifdef NON_MATCHING
/* Drops a reference to model `index` of the set: returns -1 for no model, 0 once it is marked
 * for release (state 0x2000), 1 when it is still used or was freed (states above 0x4000). */
inline s32 func_0031D720(UnkModelSet *set, s32 index) {
    if (index < 0x140) {
        UnkModel **slot = &set->models[index];

        if (*slot != NULL) {
            u32 state;

            if (!((*slot)->flags & 0xE000)) {
                (*slot)->refs--;
            }
            if ((*slot)->refs > 0) {
                return 1;
            }
            state = (*slot)->flags & 0xE000;
            if (state == 0) {
                (*slot)->flags |= 0x2000;
                return 0;
            }
            if (state > 0x4000) {
                func_0031BCC0(*slot, 1);
                *slot = NULL;
                return 1;
            }
            return 1;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D720);
#endif

#ifdef NON_MATCHING
/* Creates unit `index` on the model whose key is `*key`, loading the model from `data` into a
 * free slot when none has it; 1 when the unit exists or nothing could be made, else 0. */
s32 func_0031D7E0(UnkModelSet *set, s32 index, s32 *key, u8 *data, u32 flags) {
    UnkUnit **slot = &set->units[index];
    UnkUnit *unit;
    UnkModel *model;
    s32 i;

    if (*slot != NULL) {
        return 1;
    }
    for (i = 0; i < 0x140; i++) {
        if (set->models[i] != NULL && set->models[i]->key == *key && set->models[i]->key != -1) {
            break;
        }
    }
    if (i == 0x140) {
        for (i = 0; i < 0x140; i++) {
            if (set->models[i] == NULL) {
                break;
            }
        }
        if (i >= 0x140 || data == NULL) {
            return 1;
        }
        model = (UnkModel *)func_0014F420(0x58);
        if (model) {
            model = func_0031B730(model, data, key, flags);
        }
        set->models[i] = model;
    }
    unit = (UnkUnit *)func_0014F420(0xE0);
    if (unit) {
        unit = func_0031BFF0(unit, i, flags);
    }
    *slot = unit;
    (*slot)->unkDC = NULL;
    set->models[i]->refs++;
    set->models[i]->flags &= ~0xE000;
    set->count++;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D7E0);
#endif

#ifdef NON_MATCHING
/* Frees unit `index` of the set and drops its model; -1 when there is no unit. */
s32 func_0031D990(UnkModelSet *set, s32 index) {
    UnkUnit **slot = &set->units[index];
    UnkUnit *unit;
    s32 model;

    if (*slot != NULL) {
        func_00304940(index);
        if ((*slot)->unkDC) {
            func_0031F010((*slot)->unkDC, 1);
        }
        unit = *slot;
        model = unit->model;
        if (unit) {
            if (unit) {
                func_002B03F0(unit, &unit->pos, 0, 0);
                func_002AFF50(unit, &unit->scale, 0, 0);
                func_002B6000((u32)unit, (u32)&unit->unkDC);
            }
            func_0014F780(unit);
        }
        *slot = NULL;
        func_0031D720(set, model);
        set->count--;
        return 1;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031D990);
#endif

#ifdef NON_MATCHING
/* The layer's frame: updates every unit, frees units being released (state above 0x4000) or
 * whose update failed, then frees the models being released. */
void func_0031DAF0(UnkModelSet *set) {
    s32 left = set->count;
    s32 i;

    for (i = 0; left != 0; i++) {
        UnkUnit *unit = set->units[i];

        if (unit != NULL) {
            u32 state = unit->flags & 0xE000;

            if (state > 0x4000) {
                func_0031D990(set, i);
            } else if (state == 0 && func_0031C5A0(unit) < 0) {
                func_0031D990(set, i);
            }
            left--;
        }
    }
    for (i = 0; i < 0x140; i++) {
        if (set->models[i] != NULL && (set->models[i]->flags & 0xE000) > 0x4000) {
            func_0031D720(set, i);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DAF0);
#endif

#ifdef NON_MATCHING
/* Bubble-sorts `count` units: by model, then key (0x38), then for one model by record value
 * and flag bits 28-30. */
void func_0031DC70(void *arg0, UnkUnit **units, s32 count) {
    s32 limit = count - 1;
    s32 passes = limit;
    s32 last;
    s32 swap;
    s32 i;

    if (limit > 0) {
        do {
            last = 0;
            for (i = 0; i < limit; i++) {
                UnkUnit *a = units[i];
                UnkUnit *b = units[i + 1];

                swap = 0;
                if (b->model < a->model || b->key < a->key) {
                    swap = 1;
                } else if (a->model == b->model) {
                    if (b->unkC2 < a->unkC2) {
                        swap = 1;
                    } else if ((b->flags & 0x60000000) < (a->flags & 0x60000000)) {
                        swap = 1;
                    } else if ((b->flags & 0x10000000) < (a->flags & 0x10000000)) {
                        swap = 1;
                    }
                }
                if (swap) {
                    units[i] = b;
                    units[i + 1] = a;
                    last = i + 1;
                }
            }
            limit = last;
        } while (--passes > 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DC70);
#endif

#ifdef NON_MATCHING
/* Hands every shown unit (flag 8, state 0, a non-zero scale, flag 27 clear) to the renderer's
 * layer list. */
void func_0031DD80(UnkModelSet *set) {
    s32 left = set->count;
    s32 i;

    for (i = 0; left != 0; i++) {
        UnkUnit *unit = set->units[i];

        if (unit != NULL) {
            if ((unit->flags & 8) && !(unit->flags & 0xE000) && unit->scale.x != 0.0f &&
                unit->scale.y != 0.0f && !(unit->flags & 0x8000000)) {
                func_00322590(D_00486518, unit->layer, &unit->key);
            }
            left--;
        }
    }
    set->unk1902 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_317E20", func_0031DD80);
#endif
