/* Alchemy's graphics library (handbook 2.7 and 2.13): the IG_GFX_* enums, the base visual
   context (custom state fields, blend matrices, software skinning, state resets, the frame-rate
   counter) and its PS2 implementation igPsx2VisualContext (render buffers, viewport and scissor,
   clear values, lights and material, matrix stacks, render state, fog, textures, display lists
   and statistics), images and CLUTs with their format helpers, loaders and the PS2 channel
   converter, vertex arrays (1.1, 2 and the helper), index and prim length arrays, vertex streams,
   particle arrays and the point sprite and other context extensions (multi-texture, scissor,
   disable switches, blend equation, decal, user microcode). The PS2 vertex stream records its
   draw into a render list and saves it through a DMA buffer; vertex blending runs on the CPU
   when the GS path needs skinned copies. */
#include "common.h"
/* First, so that igTObjectList<igVertexData> is instantiated before the custom state lists:
   MWCC 3.0b52 emits a template's members at the file's end, in reverse order of instantiation, and the original
   has igTObjectList<igVertexData>::getElementMeta last (0x1C9810). */
#include "alchemy/igVertexDataList.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/igBlendEquationExt.h"
#include "alchemy/igCapabilityManager.h"
#include "alchemy/igClut.h"
#include "alchemy/igCompoundMetaField.h"
#include "alchemy/igContext.h"
#include "alchemy/igContextExt.h"
#include "alchemy/igContextExtInfoList.h"
#include "alchemy/igContextExtList.h"
#include "alchemy/igCustomState.h"
#include "alchemy/igCustomStateCollection.h"
#include "alchemy/igCustomStateCollectionList.h"
#include "alchemy/igCustomStateField.h"
#include "alchemy/igCustomStateFieldList.h"
#include "alchemy/igDataList.h"
#include "alchemy/igDecalExt.h"
#include "alchemy/igDisableExt.h"
#include "alchemy/igExternalDirEntry.h"
#include "alchemy/igExternalImageEntry.h"
#include "alchemy/igFile.h"
#include "alchemy/igFileImage.h"
#include "alchemy/igFileImagePng.h"
#include "alchemy/igGenericCapabilityManager.h"
#include "alchemy/igImage.h"
#include "alchemy/igImageConvert.h"
#include "alchemy/igImageLoader.h"
#include "alchemy/igImageUtils.h"
#include "alchemy/igIndexArray.h"
#include "alchemy/igIntList.h"
#include "alchemy/igLineWidthExt.h"
#include "alchemy/igMatrixStack.h"
#include "alchemy/igMemoryImage.h"
#include "alchemy/igMemoryPool.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igMetaFieldList.h"
#include "alchemy/igMultiTextureExt.h"
#include "alchemy/igNamedObject.h"
#include "alchemy/igNonRefCountedObjectList.h"
#include "alchemy/igObject.h"
#include "alchemy/igObjectList.h"
#include "alchemy/igParticleArray.h"
#include "alchemy/igParticleFormat.h"
#include "alchemy/igPointSpriteExt.h"
#include "alchemy/igPointerList.h"
#include "alchemy/igPrimLengthArray.h"
#include "alchemy/igPrimLengthArray1_1.h"
#include "alchemy/igPsx2BlendEquationExt.h"
#include "alchemy/igPsx2Clut.h"
#include "alchemy/igPsx2DecalExt.h"
#include "alchemy/igPsx2DisableExt.h"
#include "alchemy/igPsx2Image.h"
#include "alchemy/igPsx2ImageConvert.h"
#include "alchemy/igPsx2IndexArray.h"
#include "alchemy/igPsx2LongList.h"
#include "alchemy/igPsx2MultiTextureExt.h"
#include "alchemy/igPsx2ParticleArray.h"
#include "alchemy/igPsx2PointSpriteExt.h"
#include "alchemy/igPsx2ScissorExt.h"
#include "alchemy/igPsx2UserUCodeExt.h"
#include "alchemy/igPsx2VertexArray1_1.h"
#include "alchemy/igPsx2VertexArray2.h"
#include "alchemy/igPsx2VertexStream.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igScissorExt.h"
#include "alchemy/igTgaLoader.h"
#include "alchemy/igTimer.h"
#include "alchemy/igTrackedElementMetaField.h"
#include "alchemy/igUnsignedIntMetaField.h"
#include "alchemy/igUserUCodeExt.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igVertexArray1_1.h"
#include "alchemy/igVertexArray2.h"
#include "alchemy/igVertexArray2Helper.h"
#include "alchemy/igVertexData.h"
#include "alchemy/igFloatList.h"
#include "alchemy/igUnsignedIntList.h"
#include "alchemy/igVec2fList.h"
#include "alchemy/igVec3fList.h"
#include "alchemy/igVec4ucList.h"
#include "alchemy/igVertexDataList.h"
#include "alchemy/igVertexStream.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igVisualContextCapabilityManager.h"
#include "alchemy/igVisualContextList.h"
#include "alchemy/igContextList.h"
#include "alchemy/igDriverDatabase.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* ig_object_list_get_static_meta();
extern "C" igMetaObject* ig_object_get_static_meta();
extern "C" igObjectRef ig_object_list_ark_register();
extern "C" igObjectRef func_0015F280();
extern "C" void func_001918D0();
extern "C" void ig_visual_context_register_class();
extern "C" void func_00193B00();
extern "C" igObjectRef ig_particle_array_ark_register();
extern "C" void func_00196B20();
extern "C" void func_0019AF70();
extern "C" igMetaObject* ig_particle_array_get_static_meta();
/* tools/alchemy_twins.py: end */
#include "alchemy/igCharMetaField.h" /* hand */
#include "alchemy/igStructMetaField.h" /* hand */
#include "alchemy/igUnsignedIntArrayMetaField.h" /* hand */
#include "alchemy/igUnsignedCharMetaField.h" /* hand */
#include "alchemy/igRawRefMetaField.h" /* hand */
#include "alchemy/igMetaObject.h" /* hand */
#include "alchemy/igMemoryRefMetaField.h" /* hand */
#include "alchemy/igMatrix44fMetaField.h" /* hand */
#include "alchemy/igVec4fMetaField.h"
#include "alchemy/igLongMetaField.h" /* hand */
#include "alchemy/igIntMetaField.h" /* hand */
#include "alchemy/igIntArrayMetaField.h" /* hand */
#include "alchemy/igFloatMetaField.h" /* hand */
/* hand. Module functions of this unit named by address; signatures read from the code. */
extern igMetaField* D_00472648;
extern "C" void func_0014DDE0(igMetaField* field, long value);
extern "C" void ig_bool_meta_field_set_default_value(igMetaField* field, bool value);
extern "C" igMetaField* func_0011D500(igMemoryPool* pool);
extern "C" igMetaField* func_0012FF10(igMemoryPool* pool);
extern "C" void func_0016DF50(igMetaField* field, unsigned int value);
extern igMetaField* D_0046F9E0;
extern "C" igMetaField* func_00121250(igMemoryPool* pool);
extern igMetaField* D_0046F3F0;
extern igMetaField* D_0046FF28;
extern igMetaObject* D_0046FF58;
extern "C" igMetaField* func_001173B0(igMemoryPool* pool);
extern igMetaField* D_0046FC30;
extern "C" void func_0016DD70(igMetaField* field, unsigned char value);
extern "C" igMetaField* ig_meta_object_find_meta_field(igMetaObject* meta, const char* name);
extern "C" igObject* func_00160A90(igObject* object, int mode); /* clones object into its own pool (mode as func_00160A30) */
extern "C" void func_0015DAA0(igMetaObject* meta, int index, igMetaField* field);
struct igPsx2BufEntry { int _00; int _04; int _08; int _0C; int _10; int _14; float _18; int _1C; int _20; int _24; Ps2VramBlock* _28; int _2C; }; /* 0x30 bytes, read from the accessors; _24 a texture id or -1; _28/_2C go to func_0025EA10 for kind 2 */
struct igPsx2BufList { unsigned short _count; unsigned short _activeCapacity; unsigned short _activeCount; unsigned short* _active; igPsx2BufEntry* _data; /* header as igPsx2LightList */ bool isUsed(int id) { if (id < _count && id >= 0) { for (int i = 0; i < _activeCount; i++) { if (id == _active[i]) { return false; } } return true; } return false; } igPsx2BufEntry* at(int index) { return &_data[index]; } };
struct igPsx2LightEntry { int _00; bool _enabled; int _08; igVec3f _0C; float _18; igVec4f _1C; igVec4f _2C; igVec4f _3C; igVec3f _4C; float _58; float _5C; igVec3f _60; int _6C; igVec3f _70; igVec3f _7C; int _88; char _pad8C[4]; }; /* 0x90 bytes; _88 flags: 2 attenuated, 4 spot cone on, 8 changed; _7C eye-space position; _70 the normalised eye-space direction toward the light */
struct igPsx2LightList { unsigned short _count; unsigned short _activeCapacity; unsigned short _activeCount; unsigned short* _active; igPsx2LightEntry* _data; /* _active: ids of deleted (free) light slots; vfunc12C pushes on it */ bool isUsed(int id) { if (id < _count && id >= 0) { for (int i = 0; i < _activeCount; i++) { if (id == _active[i]) { return false; } } return true; } return false; } igPsx2LightEntry* at(int index) { return &_data[index]; } };
struct igPsx2TexEntry { int _00; int _04; int _08; int _0C; int _10; int _14; int _18; int _1C; unsigned int _20; unsigned int _24; int _28; int _2C; igRef<igImage> _30; igRef<igImage> _34; igRef<igImage>* _38; unsigned int _3C; char _pad40[8]; Ps2VramBlock** _48; Ps2VramBlock* _4C; bool _50; bool _51; char _pad52[2]; int _54; int _58; int _5C; int _60; int _64; int _68; int _6C; int _70; int _74; int _78; int _7C; int _80; int _84; }; /* 0x88 bytes; func_001C2820 resets one, func_001C2930 frees its references */
struct igPsx2TexList { unsigned short _count; unsigned short _freeCapacity; unsigned short _freeCount; unsigned short* _free; igPsx2TexEntry* _data; /* _free: ids of freed texture slots, as igPsx2ClutList */ bool isUsed(int texture) { if (texture < _count && texture >= 0) { for (int i = 0; i < _freeCount; i++) { if (texture == _free[i]) { return false; } } return true; } return false; } igPsx2TexEntry* at(int index) { return &_data[index]; } };
struct igPsx2Material { int _00; igVec4f _04; igVec4f _14; igVec4f _24; igVec4f _34; float _44; int _48; IG_GFX_MATERIAL_COMPONENT _4C; igVec4f _50; };
struct igPngSigBits { unsigned char red; unsigned char green; unsigned char blue; unsigned char gray; unsigned char alpha; }; /* libpng's png_color_8 (the sBIT chunk) */
struct igVertexFormat { unsigned int _value; }; /* the 32-bit vertex format word (igVertexArray1_1::_vertexFormat is an igStructMetaField); masks on _value stay separate store/reload steps, a plain unsigned int merges them */
extern int D_00471F80; /* counts redundant state sets, like its neighbours */
extern int D_00471F98[]; /* counts redundant blend source sets, per stage */
extern int D_00471FB8[]; /* counts redundant blend constant sets, per stage */
extern int D_00471FD8[]; /* counts redundant blend destination sets, per stage */
extern int D_00472008;
extern int D_0047200C;
extern int D_00472024;
extern int D_0047202C;
extern "C" void func_001BD130(igPsx2VisualContext* context, int arg);
extern "C" void func_001BD2E0(igPsx2VisualContext* context);
extern "C" void func_001BD8A0(igPsx2VisualContext* context);
extern "C" void ig_ps2_gs_set_datm(int value);
extern "C" void func_0024E440(int on);
extern "C" void func_00243C20(int red, int green, int blue, int alpha);
extern "C" void func_001DCC60(igVec4f* out, int count, unsigned int value);
extern "C" void func_0024D430();
extern "C" int func_001C3100(igPsx2VisualContext* context, unsigned int width, unsigned int height, int format, int kind, int flags, int count);
extern "C" void func_001B5B20();
extern "C" void func_002400B0(int flags, unsigned int color, unsigned int depth);
extern "C" int ig_ps2_gs_signal_issue(int arg);
extern "C" void func_0025B2A0();
extern "C" bool func_0019E650(igClut* clut);
extern "C" bool func_0019E3E0(igClut* clut);
extern "C" bool func_0019E6A0(igClut* clut);
extern "C" bool func_0019E450(igClut* clut);
extern "C" void func_001BAE20(igPsx2VisualContext* context, void* material);
extern "C" void ig_ps2_state_enable(int state);
extern "C" void ig_ps2_state_disable(int state);
extern "C" void func_0024D150(int mode);
extern "C" int func_001B2DE0(igPsx2VisualContext* context, int index, igImage* image, int c, int d, int width, int height, int g);
extern "C" void func_0024D050(float size);
extern "C" int func_001ABF80(void* entry);
extern "C" int func_001AC0D0(void* entry);
extern "C" void* func_001A8930(igVertexArray2* array, int kind, int index);
extern "C" int func_00244E80(unsigned char* buffer, unsigned char* header);
extern "C" void* func_00244D90(int handle);
extern "C" igVisualContext* func_001AFDC0();
extern "C" void ig_free_block(void* data);
extern "C" void func_001A19B0(igImage* image);
extern "C" void* func_00160CD0(void* owner, void* data, int size, int align); /* hand: resizes owner-pool memory */
extern "C" bool func_001A33F0(IG_GFX_TEXTURE_FORMAT format);
extern "C" void* memcpy(void* dst, const void* src, unsigned int size);
extern "C" void func_001BA250(igPsx2VisualContext* context, igPsx2LightEntry* light);
extern "C" void func_001C4EF0(igPsx2VisualContext* context);
extern "C" void func_001A19A0(igImage* image);
extern "C" void func_001A4260(void* self, igImage* image, unsigned char* data);
extern "C" void func_00196850();
extern int D_00471F58;
extern int D_00471F78;
extern int D_0047206C;
extern int D_00472034;
extern int D_00472038;
extern int D_00472060;
extern int D_00472064;
extern int D_00472054;
extern int D_0047205C;
extern int D_003F31E0[];
extern int D_003F31C0[];
extern "C" void ig_ps2_gs_set_alpha_test(int func, int ref, int arg);
extern "C" void func_001C50B0(igPsx2VisualContext* context, int unitID, int function, bool colorComponent); /* bool from the body */
extern int D_004356C0[]; /* stage type to texture function */
extern unsigned int D_00471F30[]; /* 126 redundant-set counters; unsigned (vfunc400 converts them) */
extern igMetaObject* D_00471DC0[];
extern const char D_0042B1F0[];
extern "C" void ig_external_dir_entry_set_directory_name(igExternalDirEntry* entry, const char* name);
extern int D_003F3900[];
extern int D_003F3970[];
extern "C" int func_00244D50(int handle);
extern "C" int func_00244DA0(int handle, unsigned char* dst);
extern "C" unsigned char* func_00244E30(int handle);
extern "C" void* ig_malloc_aligned(int size, int align);
extern "C" bool ig_object_is_of_type(igObject* object, igMetaObject* meta);
extern int D_00472070;
extern int D_00471F7C;
extern "C" void* func_00160C80(void* owner, void* data, unsigned int size);
extern "C" void ig_ps2_gs_set_colclamp(int on);
extern "C" void func_00240080(int value);
extern "C" void func_0025B2B0(int value);
extern "C" void func_00243B20(short a, short b);
extern "C" void func_00244350();
extern "C" void ig_ps2_gs_set_pabe(int on);
extern "C" void ig_ps2_gs_set_fba(int on);
extern "C" void func_001B8BD0(igPsx2MultiTextureExt* ext, int unitID);
extern int D_00472098;
extern int D_0047209C;
extern igMetaField* D_00470450;
extern "C" int func_001A7590(unsigned int bits);
extern "C" int func_001A0310(int value, int limit, float scale);
extern igObject* D_00471EB0;
extern "C" void* func_001B0390(void* png, unsigned int size);
extern "C" void func_001B03A0(void* png, void* data);
extern "C" void* png_get_io_ptr(void* png);
extern "C" void func_001B03B0(void* png, unsigned char* data, unsigned int length);
extern "C" void func_001B0400();
extern "C" void func_001B0410();
extern "C" bool func_001A37D0(igImage* image);
extern "C" bool func_001A3B40(igImage* image); /* returns true, or func_0019E650 of the CLUT */
/* hand end */
#include "alchemy/igTextureFunctionAttr.h" /* hand (its enums' meta getters are here) */
#include "alchemy/igObjectRefMetaField.h" /* hand */
#include "alchemy/igEnumMetaField.h" /* hand */
#include "alchemy/__internalObjectList.h" /* hand */
#include <string.h>
#include "alchemy/igResource.h"
#include "alchemy/igVec4fList.h"
#include "alchemy/igUnsignedCharList.h"
#include "alchemy/igCharList.h"
#include "alchemy/igShortList.h"
#include "alchemy/igUnsignedShortList.h"
#include "alchemy/igStringObj.h"
#include "alchemy/ps2layer.h"
#include "alchemy/igReport.h"
#include "alchemy/placement.h"
extern "C" void* func_0014F440(size_t size, igMemoryPool* pool);
extern "C" bool func_0023DA10(igRegistry* registry, int section, const char* name, int* value, int defaultValue, int a);
extern "C" bool D_0046EA00;
extern "C" bool D_0046EA08;
extern "C" char D_004353A0[];
extern "C" char D_004353C0[];
extern "C" char D_00435410[];
extern "C" void* ig_realloc_block(void* block, size_t size);
extern "C" char D_00436A50[]; /* ">> internal list [%s] extpanded %d\n" */
extern "C" char D_004353F0[]; /* "IG_GFX_VC_CLUT_ARRAY_SIZE" */
extern "C" bool D_0046EA0C;
struct igPsx2ClutSlot { int _00; igRef<igClut> _04; Ps2ListNode* _node; int _0C; void* _10; int _14; }; /* 0x18 bytes, entries of _pClutList; word 0x4 the handle's igClut (its _clutDirty and _pData in ig_psx2_visual_context_bind_clut); word 0x8 is the GS memory node, word 0x10 a heap block */
/* The CLUT pool: same header as igPsx2MediaHandlePool; a handle is in use when it is in range and not on the free list. */
struct igPsx2ClutList {
    unsigned short _count;
    unsigned short _freeCapacity;
    unsigned short _freeCount;
    unsigned short* _free;
    igPsx2ClutSlot* _data;
    bool isUsed(int handle) {
        if (handle < _count && handle >= 0) {
            for (int i = 0; i < _freeCount; i++) {
                if (handle == _free[i]) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }
    igPsx2ClutSlot* at(int index) { return &_data[index]; }
};
extern "C" void ig_psx2_visual_context_free_clut(igPsx2VisualContext* context, int handle);
extern "C" void func_0024CC30(void* arg);
struct igPsx2ContextNode { char _pad00[4]; int _04; int _08; igObject* _object; bool _10; char _pad11[7]; char _18[0x1C8]; char _1E0[0x1C8]; long _3A8; char _pad3B0[8]; igPsx2ContextNode* _next; }; /* hand. List node at igPsx2VisualContext 0x610, at least 0x3BC bytes, freed through the context's memory pool (func_001C1090) */
extern "C" void func_001C2F50(igPsx2VisualContext* context, int keep);
extern "C" void func_00243B90(int* w, int* h, int* x, int* y);
extern int (*D_003F38C0[])[5]; /* GS alpha-blend settings per source mode, per destination mode: a, b, c, d, fix (-2: the unit's blend constant) */
extern int D_00472074; /* counts redundant multi-pass count sets */
extern "C" void func_00251DD0(int numPasses);
extern int D_00472010; /* counts redundant matrix-optimisation sets */
extern int D_004720AC[]; /* counts redundant projective-texture sets, per unit */
extern "C" void func_001A7C10(igVertexArray1_1* array);
extern "C" void func_001C5AC0(igPsx2VertexArray1_1* array);
extern "C" long D_00471CD0;
extern "C" void ig_ps2_particle_draw(void* format, unsigned int num, unsigned int offset, float time);
extern "C" bool D_0046EA40;
extern "C" bool D_0046EA44;
extern "C" bool D_0046EA48;
extern "C" bool D_0046EA54;
extern "C" void func_001A74B0(igVertexArray1_1* array);
extern "C" void func_001C5980(igPsx2VertexArray1_1* array);
extern "C" void func_0024D020(int value);
extern "C" int func_0024D040();
extern "C" int D_004357D0[];
extern int D_00472058;
extern "C" void func_001C8700(igPsx2VisualContext* context);
extern "C" void func_001C9140(igPsx2VisualContext* context, igVertexData* positions, igVertexData* blendedPositions, igVertexData* normals, igVertexData* normalData, igVertexData* weights, igVertexData* indices, int indexCount);
extern "C" void func_0013A690(igDataList* list, int index, int elementSize);
extern long D_003F39C0;
extern "C" void ig_matrix44f_transpose(igMatrix44f* matrix);
extern "C" bool func_0023DA30(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a);
extern const char D_004350F0[]; /* "showFrameRate" */
extern const char D_00435100[]; /* "commandLineFrameRate" */
struct igParticleUpdateTable { void* _functions[2][3][3][2]; }; /* update functions by position, colour, width and texture coordinate kind */
extern igParticleUpdateTable D_003F30A0;
extern igVisualContextList* D_00471DC8; /* the visual contexts (was igObjectList*); func_001AFDC0 returns its first visual context */
extern "C" bool func_001ADF00(igVertexArray2* array, igVertexData* data);
/* A particle record of 0x7C bytes (D_00472130 is one; ig_ps2_particle_get_positions fills its first three vectors). */
struct igPsx2Particle { igVec3f _00; igVec3f _0C; igVec3f _18; float _24; float _28; float _2C; float _30; float _34; float _38; float _3C; float _40; float _44; float _48; float _4C; float _50; float _54; float _58; float _5C; float _60; float _64; float _68; float _6C; float _70; float _74; float _78; };
extern int D_003F31B0[]; /* render-list mode to packet kind */
extern "C" short* func_002441D0(int kind);
extern igMetaObject* D_004726F8; /* a list class's meta: 3 bytes per component */
extern "C" void ig_free(void* data);
extern "C" void func_002515F0(int kind, igMatrix44f* matrix);
/* hand. A compiled display list (_pDLists 0x3C0: handle -> entry -> list of GS packets). */
struct Ps2DList : igDataList { short** packets() { return (short**)_data; } }; /* igDataList layout, GS packet pointers */
struct Ps2DListEntry {
    Ps2DListEntry() : _list(NULL), _04(0) {}
    static void* operator new(size_t size, igMemoryPool* pool) { return func_0014F440(size, pool); }
    Ps2DList* _list;
    int _04;
}; /* 8 bytes, made zeroed from the context pool (vfunc2F4) */
/* Same header as igPsx2ClutList: a handle is free when it is on the free list (vfunc2F4). */
struct Ps2DListTable { unsigned short _count; unsigned short _freeCapacity; unsigned short _freeCount; unsigned short* _free; Ps2DListEntry** _entries; /* isUsed as igPsx2ClutList's (vfunc2F8) */ bool isUsed(int handle) { if (handle < _count && handle >= 0) { for (int i = 0; i < _freeCount; i++) { if (handle == _free[i]) { return false; } } return true; } return false; } };
extern "C" char D_00436A20[]; /* ">> internal list [%s] extpanded %d" (a second copy) */
extern "C" char D_00435450[]; /* "IG_GFX_VC_RENDERLIST_ARRAY_SIZE" */
extern "C" bool D_0046EA14;
extern "C" int func_001BF7D0(igPsx2VisualContext* context, char** positions, char** normals, short* packet, int handle);
extern "C" int func_00244690(short* packet); /* returns the packet's short at 0x30 widened (the callers here do not sign-extend) */
extern "C" void func_002446B0(short* packet);
extern "C" void func_0023FD90(int a, int b);
extern int D_004720EC[]; /* counts redundant texture coordinate source sets, per unit */
extern int D_0047210C[]; /* counts redundant texture coordinate index sets, per unit */
extern "C" void func_0025BED0(int source);
extern "C" void func_001B40C0(igPsx2VisualContext* context, int handle);
extern int D_00471F3C;
extern int D_00471EC0; /* number of hardware light slots */
extern int* D_00471EC8; /* slot -> light entry, -1 when free */
extern "C" void ig_ps2_light_enable(int slot);
extern "C" void ig_ps2_light_disable(int slot);
extern int D_00471F40;
extern int D_00471F44;
extern "C" igMemoryPool* func_0014F6B0(void* owner);
extern int D_00471F84; /* counts redundant material modes */
extern "C" void func_00250B00(int mode);
extern "C" void ig_ps2_viewport_set(int x, int y, int w, int h, float nearZ, float farZ);
/* hand. The PS2 driver's per-texture-unit draw state (0x1C0 bytes each), its current
   unit index and the pointer to the current unit's state (alchemy_23DC20.c). */
struct Ps2UnitState { char _000[0x1C0]; };
extern int D_0047A9D0;
extern Ps2UnitState D_0047A9E0[];
extern Ps2UnitState* D_0047C420;
extern int D_00472078[]; /* counts redundant texture enables, per unit */
extern int D_004720CC[]; /* counts redundant texture stage functions, per unit */
extern int D_003F39B0[];
extern "C" void ig_ps2_gs_set_tfx(int function);
extern int D_00471F4C;
extern "C" void ig_vec3f_transform_point(igVec3f* out, const igVec3f* in, const igMatrix44f* matrix);
extern int D_00471F54;
extern int D_004720A4;
extern int D_004720A8;
extern int D_00472030;
extern long D_00471F10;
extern "C" void func_0024CF30(unsigned int color);
extern "C" unsigned int ig_vec4f_pack_color(const igVec4f* color, int arg);
extern int D_00472048;
extern int D_00472068;
extern "C" void ig_ps2_gs_set_fog_color(float red, float green, float blue);
extern "C" int ig_ps2_state_is_enabled(int state);
extern "C" bool D_0046EA34; /* forces face culling off when set */
extern int D_00472014;
extern int D_00472018;
extern int D_003F31F8[]; /* IG_GFX_CULL_FACE_MODE to the device cull state */
extern "C" bool D_0046EA2C; /* forces alpha test off when set */
extern "C" bool D_0046EA38; /* forces depth test off when set */
extern int D_00471FFC;
extern int D_0047201C;
extern long D_00471F20;
extern int D_00472028;
extern int D_00472040;
extern int D_00472044;
extern int D_0047204C;
extern int D_00472050;
extern int D_003F31F0[]; /* 1 for the shading modes that turn state 0x11 off */
extern int D_003F3220[]; /* IG_GFX_FOG_MODE to the device fog mode */
extern "C" bool D_0046EA3C; /* forces fog off when set */
extern "C" bool D_0046EA24; /* forces blending off when set */
extern "C" bool D_0046EA30; /* forces clipping off when set */
extern "C" bool D_0046EA28; /* forces vertex blending off when set */
extern "C" bool D_0046EA18; /* forces lighting off when set */
extern int D_0047203C;
extern int D_00471F94;
extern long D_00471F28;
extern long D_00471F18;
extern long D_00471EB8;
extern int D_00471F8C;
extern int D_00471F90;
/* Bytes per pixel by igPsx2TexEntry format (_00). */
extern int D_003F3930[];
/* igResource::_alignmentStrings/_alignmentValues: register a named alignment (0x1681D0, alchemy_1169E0),
   and give a memory-ref field the alignment of that name (0x15B730, stored at field 0x44). */
extern "C" void func_001681D0(igResource* resource, const char* name, int alignment);
extern "C" void func_0015B730(igMetaField* field, const char* name);
extern const char D_00434ED0[]; /* "ImageData" */
extern const char D_00435050[]; /* "VertexArrayData" */
extern "C" bool func_001A36C0(IG_GFX_TEXTURE_FORMAT format);
extern "C" void func_001A2F10(IG_GFX_TEXTURE_FORMAT format, unsigned int* bitsInt, unsigned int* bitsIdx, unsigned int* bitsRed, unsigned int* bitsGrn, unsigned int* bitsBlu, unsigned int* bitsAlpha, unsigned int* bitsDepth);
extern "C" int func_001A27B0(igImage* image, IG_GFX_TEXTURE_FORMAT format, unsigned int width, unsigned int height, int* imageSize, unsigned int* depth, int* bytesPerRow);
extern "C" void func_001A3580(igImage* image);
extern "C" const char* func_001A4290(const char* name);
extern "C" bool func_0019E840(igClut* clut, const char* name);
extern const char D_00434700[];
extern const char D_00434708[];
extern int D_00471F88;
extern "C" bool func_001A3680(IG_GFX_TEXTURE_FORMAT format);
extern "C" void func_001A3750(unsigned char* pixels, int count, IG_GFX_TEXTURE_FORMAT format);
extern int D_00471F68;
extern int D_00471F6C;
extern int D_00471F70;
extern int D_00471F74;
extern "C" void func_001A75C0(unsigned int* format, unsigned int flags);
extern "C" void func_001B2270(igPsx2VisualContext* context, int arg);
extern "C" void func_001C2CC0(igPsx2VisualContext* context, int arg);
extern "C" void func_001B3950(igPsx2VisualContext* context, int arg);
extern "C" void func_001B9200(igPsx2VisualContext* context, int arg);
extern "C" void func_001B53F0(igPsx2VisualContext* context, int arg);
extern "C" void func_001C1090(igPsx2VisualContext* context, int arg);
extern "C" void ig_ps2_display_close();
extern "C" igMemoryPool* func_00160E30(igObject* object);

class igMetaEnum;
/* Builds an igMetaEnum from its name, member names and values (0x15BF90). */
extern "C" igMetaEnum* ig_meta_enum_create(const char* name, const char** names, int* values,
                                     int count);
extern "C" igMetaField* func_0011EDB0(igMemoryPool* pool); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_00117A90(igMemoryPool* pool); /* makes an igUnsignedIntMetaField */
extern "C" igMetaField* ig_float_meta_field_instantiate_from_pool(igMemoryPool* pool); /* makes an igFloatMetaField */
extern "C" igMetaField* func_0011AAF0(igMemoryPool* pool); /* makes an igStringMetaField */
extern "C" igMetaField* func_001252B0(igMemoryPool* pool); /* makes an igIntMetaField */
extern "C" igMetaField* func_00128E30(igMemoryPool* pool); /* makes an igEnumMetaField */
/* Field defaults: int (0x14CB20), enum (0x13F9F0), float (0x1465F0) and string (0x16A420). */
extern "C" void ig_int_meta_field_set_default_value(igMetaField* field, int value);
extern "C" void ig_enum_meta_field_set_default_value(igMetaField* field, int* value);
extern "C" void ig_float_meta_field_set_default_value(igMetaField* field, float value);
extern "C" void ig_string_meta_field_set_default_value(igMetaField* field, const char* value);
/* The meta-field type list (created in func_00135060) and its append (0x14CFB0). */
extern __internalObjectList* D_00470AE8;
extern "C" int func_0014CFB0(__internalObjectList* list, igObject* object);
extern "C" igMemoryPool* func_001523F0();
extern "C" void func_0015C6B0(igMetaField* field);
/* The igMetaEnum igBlendEquationExt::_equation uses (alchemy_1169E0). */
extern "C" igMetaEnum* func_00134EA0();
/* Setup functions the classes' setup callbacks run (this unit). */
extern "C" void func_0019FBC0();
extern "C" void func_001A7470();
extern "C" void func_001C7C60();
/* Updates the hardware scissor from the context's scissor box (0x1B34C0). */
extern "C" void func_001B34C0(igPsx2VisualContext* context);
/* Sets the hardware scissor box (0x23F440). */
extern "C" void ig_ps2_gs_set_scissor(int x, int y, int w, int h);
/* Sets the decal depth offset (0x2614B0). */

static igMetaEnum* sIndexDataSizeMetaEnum;

/* getMetaEnum of IG_GFX_INDEX_DATA_SIZE. */
extern "C" igMetaEnum* func_001911B0() {
    static const char* names[] = {
        "IG_GFX_INDEX_SIZE_16_BIT",
        "IG_GFX_INDEX_SIZE_32_BIT",
    };
    static int values[] = {
        IG_GFX_INDEX_SIZE_16_BIT,
        IG_GFX_INDEX_SIZE_32_BIT,
    };
    if (!sIndexDataSizeMetaEnum) {
        sIndexDataSizeMetaEnum = ig_meta_enum_create("IG_GFX_INDEX_DATA_SIZE", names, values, 2);
    }
    return sIndexDataSizeMetaEnum;
}

static igMetaEnum* sScissorTypeMetaEnum;

/* getMetaEnum of IG_GFX_SCISSOR_TYPE. */
extern "C" igMetaEnum* func_00191210() {
    static const char* names[] = {
        "IG_GFX_SCISSOR_TYPE_EQUALS_VIEWPORT",
        "IG_GFX_SCISSOR_TYPE_INDEPENDENT",
    };
    static int values[] = {
        IG_GFX_SCISSOR_TYPE_EQUALS_VIEWPORT,
        IG_GFX_SCISSOR_TYPE_INDEPENDENT,
    };
    if (!sScissorTypeMetaEnum) {
        sScissorTypeMetaEnum = ig_meta_enum_create("IG_GFX_SCISSOR_TYPE", names, values, 2);
    }
    return sScissorTypeMetaEnum;
}

static igMetaEnum* sStencilOperationMetaEnum;

/* getMetaEnum of IG_GFX_STENCIL_OPERATION. */
extern "C" igMetaEnum* func_00191270() {
    static const char* names[] = {
        "IG_GFX_STENCIL_OPERATION_KEEP",
        "IG_GFX_STENCIL_OPERATION_ZERO",
        "IG_GFX_STENCIL_OPERATION_REPLACE",
        "IG_GFX_STENCIL_OPERATION_INCR",
        "IG_GFX_STENCIL_OPERATION_INCR_WRAP",
        "IG_GFX_STENCIL_OPERATION_DECR",
        "IG_GFX_STENCIL_OPERATION_DECR_WRAP",
        "IG_GFX_STENCIL_OPERATION_INVERT",
    };
    static int values[] = {
        IG_GFX_STENCIL_OPERATION_KEEP,
        IG_GFX_STENCIL_OPERATION_ZERO,
        IG_GFX_STENCIL_OPERATION_REPLACE,
        IG_GFX_STENCIL_OPERATION_INCR,
        IG_GFX_STENCIL_OPERATION_INCR_WRAP,
        IG_GFX_STENCIL_OPERATION_DECR,
        IG_GFX_STENCIL_OPERATION_DECR_WRAP,
        IG_GFX_STENCIL_OPERATION_INVERT,
    };
    if (!sStencilOperationMetaEnum) {
        sStencilOperationMetaEnum = ig_meta_enum_create("IG_GFX_STENCIL_OPERATION", names, values, 8);
    }
    return sStencilOperationMetaEnum;
}

static igMetaEnum* sStencilFunctionMetaEnum;

/* getMetaEnum of IG_GFX_STENCIL_FUNCTION. */
extern "C" igMetaEnum* func_001912D0() {
    static const char* names[] = {
        "IG_GFX_STENCIL_FUNCTION_NEVER",
        "IG_GFX_STENCIL_FUNCTION_LESS",
        "IG_GFX_STENCIL_FUNCTION_EQUAL",
        "IG_GFX_STENCIL_FUNCTION_LEQUAL",
        "IG_GFX_STENCIL_FUNCTION_GREATER",
        "IG_GFX_STENCIL_FUNCTION_NOTEQUAL",
        "IG_GFX_STENCIL_FUNCTION_GEQUAL",
        "IG_GFX_STENCIL_FUNCTION_ALWAYS",
    };
    static int values[] = {
        IG_GFX_STENCIL_FUNCTION_NEVER,
        IG_GFX_STENCIL_FUNCTION_LESS,
        IG_GFX_STENCIL_FUNCTION_EQUAL,
        IG_GFX_STENCIL_FUNCTION_LEQUAL,
        IG_GFX_STENCIL_FUNCTION_GREATER,
        IG_GFX_STENCIL_FUNCTION_NOTEQUAL,
        IG_GFX_STENCIL_FUNCTION_GEQUAL,
        IG_GFX_STENCIL_FUNCTION_ALWAYS,
    };
    if (!sStencilFunctionMetaEnum) {
        sStencilFunctionMetaEnum = ig_meta_enum_create("IG_GFX_STENCIL_FUNCTION", names, values, 8);
    }
    return sStencilFunctionMetaEnum;
}

static igMetaEnum* sFogModeMetaEnum;

/* getMetaEnum of IG_GFX_FOG_MODE. */
extern "C" igMetaEnum* func_00191330() {
    static const char* names[] = {
        "IG_GFX_FOG_MODE_LINEAR",
        "IG_GFX_FOG_MODE_EXP",
        "IG_GFX_FOG_MODE_EXP2",
    };
    static int values[] = {
        IG_GFX_FOG_MODE_LINEAR,
        IG_GFX_FOG_MODE_EXP,
        IG_GFX_FOG_MODE_EXP2,
    };
    if (!sFogModeMetaEnum) {
        sFogModeMetaEnum = ig_meta_enum_create("IG_GFX_FOG_MODE", names, values, 3);
    }
    return sFogModeMetaEnum;
}

static igMetaEnum* sCullFaceModeMetaEnum;

/* getMetaEnum of IG_GFX_CULL_FACE_MODE. */
extern "C" igMetaEnum* func_00191390() {
    static const char* names[] = {
        "IG_GFX_CULL_FACE_MODE_BACK",
        "IG_GFX_CULL_FACE_MODE_FRONT",
    };
    static int values[] = {
        IG_GFX_CULL_FACE_MODE_BACK,
        IG_GFX_CULL_FACE_MODE_FRONT,
    };
    if (!sCullFaceModeMetaEnum) {
        sCullFaceModeMetaEnum = ig_meta_enum_create("IG_GFX_CULL_FACE_MODE", names, values, 2);
    }
    return sCullFaceModeMetaEnum;
}

static igMetaEnum* sShadingModeMetaEnum;

/* getMetaEnum of IG_GFX_SHADING_MODE. */
extern "C" igMetaEnum* func_001913F0() {
    static const char* names[] = {
        "IG_GFX_SHADING_MODE_FACET",
        "IG_GFX_SHADING_MODE_SMOOTH",
    };
    static int values[] = {
        IG_GFX_SHADING_MODE_FACET,
        IG_GFX_SHADING_MODE_SMOOTH,
    };
    if (!sShadingModeMetaEnum) {
        sShadingModeMetaEnum = ig_meta_enum_create("IG_GFX_SHADING_MODE", names, values, 2);
    }
    return sShadingModeMetaEnum;
}

static igMetaEnum* sAlphaFunctionMetaEnum;

/* getMetaEnum of IG_GFX_ALPHA_FUNCTION. */
extern "C" igMetaEnum* func_00191450() {
    static const char* names[] = {
        "IG_GFX_ALPHA_FUNCTION_NEVER",
        "IG_GFX_ALPHA_FUNCTION_LESS",
        "IG_GFX_ALPHA_FUNCTION_EQUAL",
        "IG_GFX_ALPHA_FUNCTION_LEQUAL",
        "IG_GFX_ALPHA_FUNCTION_GREATER",
        "IG_GFX_ALPHA_FUNCTION_NOTEQUAL",
        "IG_GFX_ALPHA_FUNCTION_GEQUAL",
        "IG_GFX_ALPHA_FUNCTION_ALWAYS",
    };
    static int values[] = {
        IG_GFX_ALPHA_FUNCTION_NEVER,
        IG_GFX_ALPHA_FUNCTION_LESS,
        IG_GFX_ALPHA_FUNCTION_EQUAL,
        IG_GFX_ALPHA_FUNCTION_LEQUAL,
        IG_GFX_ALPHA_FUNCTION_GREATER,
        IG_GFX_ALPHA_FUNCTION_NOTEQUAL,
        IG_GFX_ALPHA_FUNCTION_GEQUAL,
        IG_GFX_ALPHA_FUNCTION_ALWAYS,
    };
    if (!sAlphaFunctionMetaEnum) {
        sAlphaFunctionMetaEnum = ig_meta_enum_create("IG_GFX_ALPHA_FUNCTION", names, values, 8);
    }
    return sAlphaFunctionMetaEnum;
}

static igMetaEnum* sBlendingFunctionMetaEnum;

/* getMetaEnum of IG_GFX_BLENDING_FUNCTION. */
extern "C" igMetaEnum* func_001914B0() {
    static const char* names[] = {
        "IG_GFX_BLENDING_FUNCTION_ZERO",
        "IG_GFX_BLENDING_FUNCTION_ONE",
        "IG_GFX_BLENDING_FUNCTION_SOURCE_COLOR",
        "IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_COLOR",
        "IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA",
        "IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA",
        "IG_GFX_BLENDING_FUNCTION_DESTINATION_COLOR",
        "IG_GFX_BLENDING_FUNCTION_ONE_MINUS_DESTINATION_COLOR",
        "IG_GFX_BLENDING_FUNCTION_DESTINATION_ALPHA",
        "IG_GFX_BLENDING_FUNCTION_ONE_MINUS_DESTINATION_ALPHA",
        "IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA_SATURATE",
    };
    static int values[] = {
        IG_GFX_BLENDING_FUNCTION_ZERO,
        IG_GFX_BLENDING_FUNCTION_ONE,
        IG_GFX_BLENDING_FUNCTION_SOURCE_COLOR,
        IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_COLOR,
        IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA,
        IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA,
        IG_GFX_BLENDING_FUNCTION_DESTINATION_COLOR,
        IG_GFX_BLENDING_FUNCTION_ONE_MINUS_DESTINATION_COLOR,
        IG_GFX_BLENDING_FUNCTION_DESTINATION_ALPHA,
        IG_GFX_BLENDING_FUNCTION_ONE_MINUS_DESTINATION_ALPHA,
        IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA_SATURATE,
    };
    if (!sBlendingFunctionMetaEnum) {
        sBlendingFunctionMetaEnum = ig_meta_enum_create("IG_GFX_BLENDING_FUNCTION", names, values, 11);
    }
    return sBlendingFunctionMetaEnum;
}

static igMetaEnum* sTextureCoordSourceMetaEnum;

/* getMetaEnum of IG_GFX_TEXTURE_COORD_SOURCE. */
extern "C" igMetaEnum* func_00191510() {
    static const char* names[] = {
        "IG_GFX_TEXTURE_COORD_SOURCE_VERTEX",
        "IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION",
        "IG_GFX_TEXTURE_COORD_SOURCE_SPHERE_MAP",
        "IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_NORMAL",
        "IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_REFLECTION_VEC",
        "IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION_WITH_COLOR_PS2",
    };
    static int values[] = {
        IG_GFX_TEXTURE_COORD_SOURCE_VERTEX,
        IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION,
        IG_GFX_TEXTURE_COORD_SOURCE_SPHERE_MAP,
        IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_NORMAL,
        IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_REFLECTION_VEC,
        IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION_WITH_COLOR_PS2,
    };
    if (!sTextureCoordSourceMetaEnum) {
        sTextureCoordSourceMetaEnum = ig_meta_enum_create("IG_GFX_TEXTURE_COORD_SOURCE", names, values, 6);
    }
    return sTextureCoordSourceMetaEnum;
}

static igMetaEnum* sPixelPipelineModeMetaEnum;

/* getMetaEnum of IG_GFX_PIXEL_PIPELINE_MODE. */
extern "C" igMetaEnum* func_00191570() {
    static const char* names[] = {
        "IG_GFX_PIXEL_PIPELINE_MODE_DEFAULT",
        "IG_GFX_PIXEL_PIPELINE_MODE_DX_FIXED_FUNCTION",
        "IG_GFX_PIXEL_PIPELINE_MODE_DX_PIXEL_SHADER",
        "IG_GFX_PIXEL_PIPELINE_MODE_SHADER",
        "IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE",
    };
    static int values[] = {
        IG_GFX_PIXEL_PIPELINE_MODE_DEFAULT,
        IG_GFX_PIXEL_PIPELINE_MODE_DX_FIXED_FUNCTION,
        IG_GFX_PIXEL_PIPELINE_MODE_DX_PIXEL_SHADER,
        IG_GFX_PIXEL_PIPELINE_MODE_SHADER,
        IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE,
    };
    if (!sPixelPipelineModeMetaEnum) {
        sPixelPipelineModeMetaEnum = ig_meta_enum_create("IG_GFX_PIXEL_PIPELINE_MODE", names, values, 5);
    }
    return sPixelPipelineModeMetaEnum;
}

static igMetaEnum* sTextureModeMetaEnum;

/* getMetaEnum of IG_GFX_TEXTURE_MODE. */
extern "C" igMetaEnum* func_001915D0() {
    static const char* names[] = {
        "IG_GFX_TEXTURE_MODE_NONE",
        "IG_GFX_TEXTURE_MODE_AUTO_GENERATE_MIPMAPS",
        "IG_GFX_TEXTURE_MODE_AUTO_LOAD_MIPMAPS",
        "IG_GFX_TEXTURE_MODE_SUB_IMAGE",
    };
    static int values[] = {
        IG_GFX_TEXTURE_MODE_NONE,
        IG_GFX_TEXTURE_MODE_AUTO_GENERATE_MIPMAPS,
        IG_GFX_TEXTURE_MODE_AUTO_LOAD_MIPMAPS,
        IG_GFX_TEXTURE_MODE_SUB_IMAGE,
    };
    if (!sTextureModeMetaEnum) {
        sTextureModeMetaEnum = ig_meta_enum_create("IG_GFX_TEXTURE_MODE", names, values, 4);
    }
    return sTextureModeMetaEnum;
}

static igMetaEnum* sTextureSourceMetaEnum;

/* getMetaEnum of IG_GFX_TEXTURE_SOURCE. */
extern "C" igMetaEnum* func_00191630() {
    static const char* names[] = {
        "IG_GFX_TEXTURE_SOURCE_IMAGE",
        "IG_GFX_TEXTURE_SOURCE_IMAGE_REF",
        "IG_GFX_TEXTURE_SOURCE_VIDEO",
        "IG_GFX_TEXTURE_SOURCE_BUFFER",
        "IG_GFX_TEXTURE_SOURCE_BUFFER_REF",
    };
    static int values[] = {
        IG_GFX_TEXTURE_SOURCE_IMAGE,
        IG_GFX_TEXTURE_SOURCE_IMAGE_REF,
        IG_GFX_TEXTURE_SOURCE_VIDEO,
        IG_GFX_TEXTURE_SOURCE_BUFFER,
        IG_GFX_TEXTURE_SOURCE_BUFFER_REF,
    };
    if (!sTextureSourceMetaEnum) {
        sTextureSourceMetaEnum = ig_meta_enum_create("IG_GFX_TEXTURE_SOURCE", names, values, 5);
    }
    return sTextureSourceMetaEnum;
}

static igMetaEnum* sTextureWrapMetaEnum;

/* getMetaEnum of IG_GFX_TEXTURE_WRAP. */
extern "C" igMetaEnum* func_00191690() {
    static const char* names[] = {
        "IG_GFX_TEXTURE_WRAP_CLAMP",
        "IG_GFX_TEXTURE_WRAP_REPEAT",
        "IG_GFX_TEXTURE_WRAP_REGION_CLAMP",
        "IG_GFX_TEXTURE_WRAP_REGION_REPEAT",
    };
    static int values[] = {
        IG_GFX_TEXTURE_WRAP_CLAMP,
        IG_GFX_TEXTURE_WRAP_REPEAT,
        IG_GFX_TEXTURE_WRAP_REGION_CLAMP,
        IG_GFX_TEXTURE_WRAP_REGION_REPEAT,
    };
    if (!sTextureWrapMetaEnum) {
        sTextureWrapMetaEnum = ig_meta_enum_create("IG_GFX_TEXTURE_WRAP", names, values, 4);
    }
    return sTextureWrapMetaEnum;
}

static igMetaEnum* sTextureFilterMetaEnum;

/* getMetaEnum of IG_GFX_TEXTURE_FILTER. */
extern "C" igMetaEnum* func_001916F0() {
    static const char* names[] = {
        "IG_GFX_TEXTURE_FILTER_NEAREST",
        "IG_GFX_TEXTURE_FILTER_LINEAR",
        "IG_GFX_TEXTURE_FILTER_NEAREST_MIPMAP_NEAREST",
        "IG_GFX_TEXTURE_FILTER_NEAREST_MIPMAP_LINEAR",
        "IG_GFX_TEXTURE_FILTER_LINEAR_MIPMAP_NEAREST",
        "IG_GFX_TEXTURE_FILTER_LINEAR_MIPMAP_LINEAR",
    };
    static int values[] = {
        IG_GFX_TEXTURE_FILTER_NEAREST,
        IG_GFX_TEXTURE_FILTER_LINEAR,
        IG_GFX_TEXTURE_FILTER_NEAREST_MIPMAP_NEAREST,
        IG_GFX_TEXTURE_FILTER_NEAREST_MIPMAP_LINEAR,
        IG_GFX_TEXTURE_FILTER_LINEAR_MIPMAP_NEAREST,
        IG_GFX_TEXTURE_FILTER_LINEAR_MIPMAP_LINEAR,
    };
    if (!sTextureFilterMetaEnum) {
        sTextureFilterMetaEnum = ig_meta_enum_create("IG_GFX_TEXTURE_FILTER", names, values, 6);
    }
    return sTextureFilterMetaEnum;
}

static igMetaEnum* sTextureFormatMetaEnum;

/* getMetaEnum of IG_GFX_TEXTURE_FORMAT. */
extern "C" igMetaEnum* func_00191750() {
    static const char* names[] = {
        "IG_GFX_TEXTURE_FORMAT_INVALID",
        "IG_GFX_TEXTURE_FORMAT_L_8",
        "IG_GFX_TEXTURE_FORMAT_A_8",
        "IG_GFX_TEXTURE_FORMAT_LA_44_8",
        "IG_GFX_TEXTURE_FORMAT_LA_88_16",
        "IG_GFX_TEXTURE_FORMAT_RGB_332_8",
        "IG_GFX_TEXTURE_FORMAT_RGB_888_24",
        "IG_GFX_TEXTURE_FORMAT_RGBA_2222_8",
        "IG_GFX_TEXTURE_FORMAT_RGBA_8888_32",
        "IG_GFX_TEXTURE_FORMAT_RGBA_5551_16",
        "IG_GFX_TEXTURE_FORMAT_RGBA_4444_16",
        "IG_GFX_TEXTURE_FORMAT_RGB_565_16",
        "IG_GFX_TEXTURE_FORMAT_RGBA_3328_16",
        "IG_GFX_TEXTURE_FORMAT_RGBA_5553_16",
        "IG_GFX_TEXTURE_FORMAT_RGB_DXT1",
        "IG_GFX_TEXTURE_FORMAT_RGBA_DXT1",
        "IG_GFX_TEXTURE_FORMAT_RGBA_DXT3",
        "IG_GFX_TEXTURE_FORMAT_RGBA_DXT5",
        "IG_GFX_TEXTURE_FORMAT_Z_8",
        "IG_GFX_TEXTURE_FORMAT_Z_16",
        "IG_GFX_TEXTURE_FORMAT_Z_24",
        "IG_GFX_TEXTURE_FORMAT_Z_32",
        "IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_TILED_Z_8_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_TILED_Z_16_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_TILED_Z_32_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_V8U8_DX",
        "IG_GFX_TEXTURE_FORMAT_V16U16_DX",
        "IG_GFX_TEXTURE_FORMAT_L6V5U5_DX",
        "IG_GFX_TEXTURE_FORMAT_Q8W8V8U8_DX",
        "IG_GFX_TEXTURE_FORMAT_X8L8V8U8_DX",
        "IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE",
        "IG_GFX_TEXTURE_FORMAT_UNINTERPRETED",
        "IG_GFX_TEXTURE_FORMAT_DDS",
        "IG_GFX_TEXTURE_FORMAT_X_8",
        "IG_GFX_TEXTURE_FORMAT_X_4",
        "IG_GFX_TEXTURE_FORMAT_XA_88_16",
        "IG_GFX_TEXTURE_FORMAT_HAS_CLUT_MASK",
        "IG_GFX_TEXTURE_FORMAT_INTENSITY_8",
        "IG_GFX_TEXTURE_FORMAT_ALPHA_8",
        "IG_GFX_TEXTURE_FORMAT_INTENSITY_ALPHA_8",
        "IG_GFX_TEXTURE_FORMAT_INTENSITY_ALPHA_16",
        "IG_GFX_TEXTURE_FORMAT_RGB_8",
        "IG_GFX_TEXTURE_FORMAT_RGB_24",
        "IG_GFX_TEXTURE_FORMAT_RGBA_8",
        "IG_GFX_TEXTURE_FORMAT_RGBA_32",
        "IG_GFX_TEXTURE_FORMAT_R5G5B5A1_16",
        "IG_GFX_TEXTURE_FORMAT_R4G4B4A4_16",
        "IG_GFX_TEXTURE_FORMAT_R5G6B5_16",
        "IG_GFX_TEXTURE_FORMAT_R3G3B2A8_16",
        "IG_GFX_TEXTURE_FORMAT_R5G5B5A3_16",
        "IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8",
        "IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4",
        "IG_GFX_TEXTURE_FORMAT_CLUT_INDEX_ALPHA_16",
    };
    static int values[] = {
        IG_GFX_TEXTURE_FORMAT_INVALID,
        IG_GFX_TEXTURE_FORMAT_L_8,
        IG_GFX_TEXTURE_FORMAT_A_8,
        IG_GFX_TEXTURE_FORMAT_LA_44_8,
        IG_GFX_TEXTURE_FORMAT_LA_88_16,
        IG_GFX_TEXTURE_FORMAT_RGB_332_8,
        IG_GFX_TEXTURE_FORMAT_RGB_888_24,
        IG_GFX_TEXTURE_FORMAT_RGBA_2222_8,
        IG_GFX_TEXTURE_FORMAT_RGBA_8888_32,
        IG_GFX_TEXTURE_FORMAT_RGBA_5551_16,
        IG_GFX_TEXTURE_FORMAT_RGBA_4444_16,
        IG_GFX_TEXTURE_FORMAT_RGB_565_16,
        IG_GFX_TEXTURE_FORMAT_RGBA_3328_16,
        IG_GFX_TEXTURE_FORMAT_RGBA_5553_16,
        IG_GFX_TEXTURE_FORMAT_RGB_DXT1,
        IG_GFX_TEXTURE_FORMAT_RGBA_DXT1,
        IG_GFX_TEXTURE_FORMAT_RGBA_DXT3,
        IG_GFX_TEXTURE_FORMAT_RGBA_DXT5,
        IG_GFX_TEXTURE_FORMAT_Z_8,
        IG_GFX_TEXTURE_FORMAT_Z_16,
        IG_GFX_TEXTURE_FORMAT_Z_24,
        IG_GFX_TEXTURE_FORMAT_Z_32,
        IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_TILED_Z_8_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_TILED_Z_16_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_TILED_Z_32_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_V8U8_DX,
        IG_GFX_TEXTURE_FORMAT_V16U16_DX,
        IG_GFX_TEXTURE_FORMAT_L6V5U5_DX,
        IG_GFX_TEXTURE_FORMAT_Q8W8V8U8_DX,
        IG_GFX_TEXTURE_FORMAT_X8L8V8U8_DX,
        IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE,
        IG_GFX_TEXTURE_FORMAT_UNINTERPRETED,
        IG_GFX_TEXTURE_FORMAT_DDS,
        IG_GFX_TEXTURE_FORMAT_X_8,
        IG_GFX_TEXTURE_FORMAT_X_4,
        IG_GFX_TEXTURE_FORMAT_XA_88_16,
        IG_GFX_TEXTURE_FORMAT_HAS_CLUT_MASK,
        IG_GFX_TEXTURE_FORMAT_INTENSITY_8,
        IG_GFX_TEXTURE_FORMAT_ALPHA_8,
        IG_GFX_TEXTURE_FORMAT_INTENSITY_ALPHA_8,
        IG_GFX_TEXTURE_FORMAT_INTENSITY_ALPHA_16,
        IG_GFX_TEXTURE_FORMAT_RGB_8,
        IG_GFX_TEXTURE_FORMAT_RGB_24,
        IG_GFX_TEXTURE_FORMAT_RGBA_8,
        IG_GFX_TEXTURE_FORMAT_RGBA_32,
        IG_GFX_TEXTURE_FORMAT_R5G5B5A1_16,
        IG_GFX_TEXTURE_FORMAT_R4G4B4A4_16,
        IG_GFX_TEXTURE_FORMAT_R5G6B5_16,
        IG_GFX_TEXTURE_FORMAT_R3G3B2A8_16,
        IG_GFX_TEXTURE_FORMAT_R5G5B5A3_16,
        IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8,
        IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4,
        IG_GFX_TEXTURE_FORMAT_CLUT_INDEX_ALPHA_16,
    };
    if (!sTextureFormatMetaEnum) {
        sTextureFormatMetaEnum = ig_meta_enum_create("IG_GFX_TEXTURE_FORMAT", names, values, 58);
    }
    return sTextureFormatMetaEnum;
}

static igMetaEnum* sMaterialComponentMetaEnum;

/* getMetaEnum of IG_GFX_MATERIAL_COMPONENT. */
extern "C" igMetaEnum* func_001917B0() {
    static const char* names[] = {
        "IG_GFX_MATERIAL_COMPONENT_NONE",
        "IG_GFX_MATERIAL_COMPONENT_AMBIENT",
        "IG_GFX_MATERIAL_COMPONENT_DIFFUSE",
        "IG_GFX_MATERIAL_COMPONENT_AMBIENT_AND_DIFFUSE",
        "IG_GFX_MATERIAL_COMPONENT_SPECULAR",
        "IG_GFX_MATERIAL_COMPONENT_EMISSIVE",
    };
    static int values[] = {
        IG_GFX_MATERIAL_COMPONENT_NONE,
        IG_GFX_MATERIAL_COMPONENT_AMBIENT,
        IG_GFX_MATERIAL_COMPONENT_DIFFUSE,
        IG_GFX_MATERIAL_COMPONENT_AMBIENT_AND_DIFFUSE,
        IG_GFX_MATERIAL_COMPONENT_SPECULAR,
        IG_GFX_MATERIAL_COMPONENT_EMISSIVE,
    };
    if (!sMaterialComponentMetaEnum) {
        sMaterialComponentMetaEnum = ig_meta_enum_create("IG_GFX_MATERIAL_COMPONENT", names, values, 6);
    }
    return sMaterialComponentMetaEnum;
}

static igMetaEnum* sLightTypeMetaEnum;

/* getMetaEnum of IG_GFX_LIGHT_TYPE. */
extern "C" igMetaEnum* func_00191810() {
    static const char* names[] = {
        "IG_GFX_LIGHT_TYPE_DIRECTIONAL",
        "IG_GFX_LIGHT_TYPE_POINT",
        "IG_GFX_LIGHT_TYPE_SPOT",
    };
    static int values[] = {
        IG_GFX_LIGHT_TYPE_DIRECTIONAL,
        IG_GFX_LIGHT_TYPE_POINT,
        IG_GFX_LIGHT_TYPE_SPOT,
    };
    if (!sLightTypeMetaEnum) {
        sLightTypeMetaEnum = ig_meta_enum_create("IG_GFX_LIGHT_TYPE", names, values, 3);
    }
    return sLightTypeMetaEnum;
}

static igMetaEnum* sDrawMetaEnum;

/* getMetaEnum of IG_GFX_DRAW. */
extern "C" igMetaEnum* func_00191870() {
    static const char* names[] = {
        "IG_GFX_DRAW_POINTS",
        "IG_GFX_DRAW_LINES",
        "IG_GFX_DRAW_LINE_STRIP",
        "IG_GFX_DRAW_TRIANGLES",
        "IG_GFX_DRAW_TRIANGLE_STRIP",
        "IG_GFX_DRAW_TRIANGLE_FAN",
    };
    static int values[] = {
        IG_GFX_DRAW_POINTS,
        IG_GFX_DRAW_LINES,
        IG_GFX_DRAW_LINE_STRIP,
        IG_GFX_DRAW_TRIANGLES,
        IG_GFX_DRAW_TRIANGLE_STRIP,
        IG_GFX_DRAW_TRIANGLE_FAN,
    };
    if (!sDrawMetaEnum) {
        sDrawMetaEnum = ig_meta_enum_create("IG_GFX_DRAW", names, values, 6);
    }
    return sDrawMetaEnum;
}

/* The file's module-init flag (0x46E9D8). */
static bool sModuleInitialised;

/* The file's module init, which the file's arkRegisters run first: once, it registers the eight
   visual-context extensions igUserUCodeExt, igScissorExt, igPointSpriteExt, igMultiTextureExt,
   igLineWidthExt, igDisableExt, igDecalExt and igBlendEquationExt. */
extern "C" void func_001918D0() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
        igUserUCodeExt::registerClass();
        igScissorExt::registerClass();
        igPointSpriteExt::registerClass();
        igMultiTextureExt::registerClass();
        igLineWidthExt::registerClass();
        igDisableExt::registerClass();
        igDecalExt::registerClass();
        igBlendEquationExt::registerClass();
    }
}

/* Registers igVisualContextCapabilityManager when needed and returns a new instance made in the
   given memory pool. */
igVisualContextCapabilityManager* igVisualContextCapabilityManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVisualContextCapabilityManager*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVisualContextCapabilityManager (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igVisualContextCapabilityManager::instantiateVtable() {
    igVisualContextCapabilityManager* object = new (0) igVisualContextCapabilityManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVisualContextCapabilityManager by handing its arkRegister to the meta system
   (0x15E780). */
void igVisualContextCapabilityManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVisualContextCapabilityManager's meta
   object (base igCapabilityManager, instance size 0xC; depends on ig_visual_context_register_class). */
igObjectRef igVisualContextCapabilityManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {ig_visual_context_register_class, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igCapabilityManager::arkRegister,
                                     igCapabilityManager::getStaticMeta, getClassMeta,
                                     "igVisualContextCapabilityManager", 0xC, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igVisualContextCapabilityManager's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igVisualContextCapabilityManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igCapabilityManager's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igCapabilityManager::getStaticMeta() {
    return _Meta;
}

igMetaField* igVisualContextCapabilityManager_k_visualContext;

/* Adds igVisualContextCapabilityManager's own meta-fields after the inherited ones, in order:
   `_visualContext` (igVisualContext reference). */
void igVisualContextCapabilityManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_visualContext"};
    static igMetaField** slots[] = {&igVisualContextCapabilityManager_k_visualContext};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igVisualContextList when needed and returns a new instance made in the given memory
   pool. */
igVisualContextList* igVisualContextList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVisualContextList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVisualContextList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVisualContextList::instantiateVtable() {
    igVisualContextList* object = new (0) igVisualContextList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVisualContextList by handing its arkRegister to the meta system (0x15E780). */
void igVisualContextList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVisualContextList's meta object (base
   igNonRefCountedObjectList, instance size 0x14; depends on ig_visual_context_register_class). */
igObjectRef igVisualContextList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {ig_visual_context_register_class, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igVisualContextList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igVisualContextList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igVisualContextList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* igVisualContext's instantiateFromPool (other files call it by address). */
extern "C" igVisualContext* ig_visual_context_instantiate_from_pool(igMemoryPool* pool) {
    ig_visual_context_register_class();
    return (igVisualContext*)func_0015D620(igVisualContext::_Meta, pool);
}

/* igVisualContext's registerClass (other files call it by address). */
extern "C" void ig_visual_context_register_class() {
    func_0015E780(igVisualContext::arkRegister);
}

/* Runs the file's module init, then creates and returns igVisualContext's meta object (base
   igContext, instance size 0x140, abstract; depends on igTimer and igVertexArray2 and
   igCustomStateCollectionList and igCustomStateFieldList). */
igObjectRef igVisualContext::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTimer::registerClass, igVertexArray2::registerClass, igCustomStateCollectionList::registerClass, igCustomStateFieldList::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContext::arkRegister,
                                     igContext::getStaticMeta, getClassMeta, "igVisualContext",
                                     0x140, NULL, NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igVisualContext's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVisualContext::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        ig_visual_context_register_class();
    }
    return _Meta;
}

/* Registers igVisualContext's reflected fields with its meta object, among them the
   IG_GFX_SCISSOR_TYPE enum field. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__15igVisualContextFv);

/* Returns igPsx2VisualContext's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPsx2VisualContext::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igVertexArray2Helper when needed and returns a new instance made in the given memory
   pool. */
igVertexArray2Helper* igVertexArray2Helper::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArray2Helper*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVertexArray2Helper (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexArray2Helper::instantiateVtable() {
    igVertexArray2Helper* object = new (0) igVertexArray2Helper;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexArray2Helper by handing its arkRegister to the meta system (0x15E780). */
void igVertexArray2Helper::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexArray2Helper's meta object (base
   igNamedObject, instance size 0x10; depends on igVertexArray2). */
igObjectRef igVertexArray2Helper::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexArray2::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igVertexArray2Helper", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igVertexArray2Helper's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igVertexArray2Helper::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexArray2Helper_k_vertexArray;

/* Adds igVertexArray2Helper's own meta-fields after the inherited ones, in order: `_vertexArray`
   (igVertexArray2 reference). */
void igVertexArray2Helper::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_vertexArray"};
    static igMetaField** slots[] = {&igVertexArray2Helper_k_vertexArray};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igVertexArray2::_Meta) {
        igVertexArray2::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexArray2::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igVertexArray2 when needed and returns a new instance made in the given memory pool. */
igVertexArray2* igVertexArray2::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArray2*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVertexArray2 (no pool), reads its vtable pointer at the core's vtable-
   pointer offset, destroys the object and returns the vtable. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__14igVertexArray2Fv);

/* igRef<igVertexStream>'s destructor: releases the held stream and frees the igRef itself when
   the delete flag is set. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001928D0);

/* Registers igVertexArray2 by handing its arkRegister to the meta system (0x15E780). */
void igVertexArray2::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexArray2's meta object (base
   igNamedObject, instance size 0x18; depends on igObjectList and igVertexStream). */
igObjectRef igVertexArray2::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igObjectList::registerClass, igVertexStream::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igVertexArray2",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igVertexArray2's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVertexArray2::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexArray2_k_objList;
igMetaField* igVertexArray2_k_vertexStream;
igMetaField* igVertexArray2_k_internalBuffer;

/* Adds igVertexArray2's own meta-fields after the inherited ones, in order: `_objList`
   (igObjectList reference), `_vertexStream` (igVertexStream reference), `_internalBuffer`
   (igObject reference). Sets the abstract proxy, so that instantiating igVertexArray2 makes a
   igPsx2VertexArray2. */
void igVertexArray2::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_objList", "_vertexStream", "_internalBuffer"};
    static igMetaField** slots[] = {&igVertexArray2_k_objList, &igVertexArray2_k_vertexStream, &igVertexArray2_k_internalBuffer};
    static int offsets[] = {0x10, 0x14, 0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igObjectList::_Meta) {
        igObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igObjectList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igVertexStream::_Meta) {
        igVertexStream::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexStream::_Meta;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    field->_metaObject = igObject::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2VertexArray2::getClassMeta;
}

/* Returns igPsx2VertexArray2's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2VertexArray2::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

static igMetaEnum* sVertexStreamCompileModeMetaEnum;

/* getMetaEnum of IG_VERTEX_STREAM_COMPILE_MODE. */
extern "C" igMetaEnum* func_00192C20() {
    static const char* names[] = {
        "IG_VERTEX_STREAM_COMPILE_EVERYTHING",
        "IG_VERTEX_STREAM_COMPILE_COMPACT_MAX",
    };
    static int values[] = {
        IG_VERTEX_STREAM_COMPILE_EVERYTHING,
        IG_VERTEX_STREAM_COMPILE_COMPACT_MAX,
    };
    if (!sVertexStreamCompileModeMetaEnum) {
        sVertexStreamCompileModeMetaEnum = ig_meta_enum_create("IG_VERTEX_STREAM_COMPILE_MODE", names, values, 2);
    }
    return sVertexStreamCompileModeMetaEnum;
}

static igMetaEnum* sVertexAccessModeMetaEnum;

/* getMetaEnum of IG_VERTEX_ACCESS_MODE. */
extern "C" igMetaEnum* func_00192C80() {
    static const char* names[] = {
        "IG_VERTEX_ACCESS_READ_WRITE",
        "IG_VERTEX_ACCESS_READ",
        "IG_VERTEX_ACCESS_WRITE",
        "IG_VERTEX_ACCESS_WRITE_ONCE",
    };
    static int values[] = {
        IG_VERTEX_ACCESS_READ_WRITE,
        IG_VERTEX_ACCESS_READ,
        IG_VERTEX_ACCESS_WRITE,
        IG_VERTEX_ACCESS_WRITE_ONCE,
    };
    if (!sVertexAccessModeMetaEnum) {
        sVertexAccessModeMetaEnum = ig_meta_enum_create("IG_VERTEX_ACCESS_MODE", names, values, 4);
    }
    return sVertexAccessModeMetaEnum;
}

/* Registers igVertexStream when needed and returns a new instance made in the given memory pool. */
igVertexStream* igVertexStream::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexStream*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVertexStream (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexStream::instantiateVtable() {
    igVertexStream* object = new (0) igVertexStream;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexStream by handing its arkRegister to the meta system (0x15E780). */
void igVertexStream::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexStream's meta object (base
   igNamedObject, instance size 0x24; depends on igVertexDataList). */
igObjectRef igVertexStream::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexDataList::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igVertexStream",
                                     0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igVertexStream's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVertexStream::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexStream_k_stream;
igMetaField* igVertexStream_k_isConfigured;
igMetaField* igVertexStream_k_vertexDataList;
igMetaField* igVertexStream_k_accessMode;
igMetaField* igVertexStream_k_primitive;
igMetaField* igVertexStream_k_streamMode;

/* Adds igVertexStream's own meta-fields after the inherited ones, in order: `_stream` (raw
   pointer), `_isConfigured` (bool), `_vertexDataList` (igVertexDataList reference), `_accessMode`
   (enum), `_primitive` (enum), `_streamMode` (enum). Sets the abstract proxy, so that
   instantiating igVertexStream makes a igPsx2VertexStream. */
void igVertexStream::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011D500, func_0012FF10, func_0011EDB0, func_00128E30, func_00128E30, func_00128E30};
    static const char* names[] = {"_stream", "_isConfigured", "_vertexDataList", "_accessMode", "_primitive", "_streamMode"};
    static igMetaField** slots[] = {&igVertexStream_k_stream, &igVertexStream_k_isConfigured, &igVertexStream_k_vertexDataList, &igVertexStream_k_accessMode, &igVertexStream_k_primitive, &igVertexStream_k_streamMode};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 6);
    ig_meta_object_get_meta_field(meta, first)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 1)->_persistent = false;
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    if (!igVertexDataList::_Meta) {
        igVertexDataList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexDataList::_Meta;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00192C80;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    static int defaultValue2 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_00191870;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 5);
    static int defaultValue3 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_00192C20;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2VertexStream::getClassMeta;
}

/* Returns igPsx2VertexStream's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2VertexStream::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igVertexDataList when needed and returns a new instance made in the given memory
   pool. */
igVertexDataList* igVertexDataList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexDataList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVertexDataList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexDataList::instantiateVtable() {
    igVertexDataList* object = new (0) igVertexDataList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexDataList by handing its arkRegister to the meta system (0x15E780). */
void igVertexDataList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexDataList's meta object (base
   igObjectList, instance size 0x14; depends on igVertexData). */
igObjectRef igVertexDataList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexData::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igVertexDataList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igVertexDataList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVertexDataList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

static igMetaEnum* sVertexComponentTypeMetaEnum;

/* getMetaEnum of IG_VERTEX_COMPONENT_TYPE. */
extern "C" igMetaEnum* func_00193370() {
    static const char* names[] = {
        "IG_VERTEX_COMPONENT_NONE",
        "IG_VERTEX_COMPONENT_POSITION",
        "IG_VERTEX_COMPONENT_COLOR",
        "IG_VERTEX_COMPONENT_NORMAL",
        "IG_VERTEX_COMPONENT_TEXCOORD",
        "IG_VERTEX_COMPONENT_WEIGHT",
        "IG_VERTEX_COMPONENT_INDEX",
        "IG_VERTEX_COMPONENT_BINORMAL",
        "IG_VERTEX_COMPONENT_TANGENT",
        "IG_VERTEX_COMPONENT_SIZE",
        "IG_VERTEX_COMPONENT_CUSTOM",
    };
    static int values[] = {
        IG_VERTEX_COMPONENT_NONE,
        IG_VERTEX_COMPONENT_POSITION,
        IG_VERTEX_COMPONENT_COLOR,
        IG_VERTEX_COMPONENT_NORMAL,
        IG_VERTEX_COMPONENT_TEXCOORD,
        IG_VERTEX_COMPONENT_WEIGHT,
        IG_VERTEX_COMPONENT_INDEX,
        IG_VERTEX_COMPONENT_BINORMAL,
        IG_VERTEX_COMPONENT_TANGENT,
        IG_VERTEX_COMPONENT_SIZE,
        IG_VERTEX_COMPONENT_CUSTOM,
    };
    if (!sVertexComponentTypeMetaEnum) {
        sVertexComponentTypeMetaEnum = ig_meta_enum_create("IG_VERTEX_COMPONENT_TYPE", names, values, 11);
    }
    return sVertexComponentTypeMetaEnum;
}

/* Registers igVertexData when needed and returns a new instance made in the given memory pool. */
igVertexData* igVertexData::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexData*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVertexData (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexData::instantiateVtable() {
    igVertexData* object = new (0) igVertexData;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexData by handing its arkRegister to the meta system (0x15E780). */
void igVertexData::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexData's meta object (base
   igNamedObject, instance size 0x24; depends on igDataList). */
igObjectRef igVertexData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataList::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igVertexData",
                                     0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igVertexData's meta object, registering the class first when it is not registered yet. */
igMetaObject* igVertexData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexData_k_data;
igMetaField* igVertexData_k_componentType;
igMetaField* igVertexData_k_componentIndex;
igMetaField* igVertexData_k_componentSize;
igMetaField* igVertexData_k_userID;
igMetaField* igVertexData_k_componentFraction;

/* Adds igVertexData's own meta-fields after the inherited ones, in order: `_data` (igDataList
   reference), `_componentType` (enum), `_componentIndex` (unsigned int), `_componentSize`
   (unsigned int), `_userID` (int), `_componentFraction` (unsigned int). */
void igVertexData::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00128E30, func_00117A90, func_00117A90, func_001252B0, func_00117A90};
    static const char* names[] = {"_data", "_componentType", "_componentIndex", "_componentSize", "_userID", "_componentFraction"};
    static igMetaField** slots[] = {&igVertexData_k_data, &igVertexData_k_componentType, &igVertexData_k_componentIndex, &igVertexData_k_componentSize, &igVertexData_k_userID, &igVertexData_k_componentFraction};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    ig_meta_object_append_meta_fields(meta, factories, 6);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igDataList::_Meta) {
        igDataList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataList::_Meta;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00193370;
    func_0016DF50(ig_meta_object_get_meta_field(meta, first + 3), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igVertexArray1_1 when needed and returns a new instance made in the given memory
   pool. */
igVertexArray1_1* igVertexArray1_1::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArray1_1*)func_0015D620(_Meta, pool);
}

/* Registers igVertexArray1_1 by handing its arkRegister to the meta system (0x15E780). */
void igVertexArray1_1::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexArray1_1's meta object (base
   igVertexArray, instance size 0x30, abstract). */
igObjectRef igVertexArray1_1::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igVertexArray::arkRegister,
                                     igVertexArray::getStaticMeta, getClassMeta,
                                     "igVertexArray1_1", 0x30, NULL, NULL, arkRegisterFields,
                                     func_00193B00, NULL);
    return list;
}

/* Returns igVertexArray1_1's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVertexArray1_1::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igVertexArray's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igVertexArray::getStaticMeta() {
    return _Meta;
}

igMetaField* igVertexArray1_1_k_vertexFormat;
igMetaField* igVertexArray1_1_k_blendWeights;
igMetaField* igVertexArray1_1_k_blendIndices;
igMetaField* igVertexArray1_1_k_blendIndex;
igMetaField* igVertexArray1_1_k_pointSpriteSize;
igMetaField* igVertexArray1_1_k_memPool;

/* Adds igVertexArray1_1's own meta-fields after the inherited ones, in order: `_vertexFormat`
   (struct), `_blendWeights` (memory reference), `_blendIndices` (memory reference), `_blendIndex`
   (unsigned int), `_pointSpriteSize` (memory reference), `_memPool` (igMemoryPool reference).
   Sets the abstract proxy, so that instantiating igVertexArray1_1 makes a igPsx2VertexArray1_1. */
void igVertexArray1_1::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igStructMetaField::instantiateFromPool, func_00121250, func_00121250, func_00117A90, func_00121250, func_0011EDB0};
    static const char* names[] = {"_vertexFormat", "_blendWeights", "_blendIndices", "_blendIndex", "_pointSpriteSize", "_memPool"};
    static igMetaField** slots[] = {&igVertexArray1_1_k_vertexFormat, &igVertexArray1_1_k_blendWeights, &igVertexArray1_1_k_blendIndices, &igVertexArray1_1_k_blendIndex, &igVertexArray1_1_k_pointSpriteSize, &igVertexArray1_1_k_memPool};
    static int offsets[] = {0x1C, 0x20, 0x24, 0x28, 0x2C, 0x18};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMemoryRefMetaField* memField;
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 6);
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first);
    baseField->_size = 4;
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    memField->_memType = D_0046FF28;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    ig_meta_object_get_meta_field(meta, first + 3)->_persistent = false;
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    memField->_memType = D_0046FF28;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 5);
    field->_metaObject = igMemoryPool::_Meta;
    field->_resetMethod = 3;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2VertexArray1_1::getClassMeta;
}

/* Returns igPsx2VertexArray1_1's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPsx2VertexArray1_1::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* igVertexArray1_1's setup function. */
extern "C" void func_00193B00() {
    func_001A7470();
}

/* Registers igVertexArray when needed and returns a new instance made in the given memory pool. */
igVertexArray* igVertexArray::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArray*)func_0015D620(_Meta, pool);
}

/* Registers igVertexArray by handing its arkRegister to the meta system (0x15E780). */
void igVertexArray::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexArray's meta object (base
   igObject, instance size 0x18, abstract). */
igObjectRef igVertexArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igVertexArray", 0x18, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

/* Returns igVertexArray's meta object, registering the class first when it is not registered yet. */
igMetaObject* igVertexArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexArray_k_vdata;
igMetaField* igVertexArray_k_numVerts;
igMetaField* igVertexArray_k_vtype;
igMetaField* igVertexArray_k_usageFlags;

/* Adds igVertexArray's own meta-fields after the inherited ones, in order: `_vdata` (memory
   reference), `_numVerts` (unsigned int), `_vtype` (unsigned int), `_usageFlags` (unsigned int).
   Sets the abstract proxy, so that instantiating igVertexArray makes a igPsx2VertexArray1_1. */
void igVertexArray::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_00117A90, func_00117A90, func_00117A90};
    static const char* names[] = {"_vdata", "_numVerts", "_vtype", "_usageFlags"};
    static igMetaField** slots[] = {&igVertexArray_k_vdata, &igVertexArray_k_numVerts, &igVertexArray_k_vtype, &igVertexArray_k_usageFlags};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMemoryRefMetaField* memField;

    ig_meta_object_append_meta_fields(meta, factories, 4);
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!D_0046F9E0) {
        igMemoryRefMetaField::registerClass();
    }
    memField->_memType = D_0046F9E0;
    memField->_deepCopyMethod = 0;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2VertexArray1_1::getClassMeta;
}

/* Registers igUserUCodeExt by handing its arkRegister to the meta system (0x15E780). */
void igUserUCodeExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igUserUCodeExt's meta object (base
   igContextExt, instance size 0x14, abstract). */
igObjectRef igUserUCodeExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igUserUCodeExt",
                                     0x14, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igUserUCodeExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igUserUCodeExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igContextExt's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igContextExt::getStaticMeta() {
    return _Meta;
}

/* Sets the abstract proxy, so that instantiating igUserUCodeExt makes a igPsx2UserUCodeExt. */
void igUserUCodeExt::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2UserUCodeExt::getClassMeta;
}

/* Returns igPsx2UserUCodeExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2UserUCodeExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igScissorExt by handing its arkRegister to the meta system (0x15E780). */
void igScissorExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igScissorExt's meta object (base
   igContextExt, instance size 0x14, abstract). */
igObjectRef igScissorExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igScissorExt",
                                     0x14, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igScissorExt's meta object, registering the class first when it is not registered yet. */
igMetaObject* igScissorExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Sets the abstract proxy, so that instantiating igScissorExt makes a igPsx2ScissorExt. */
void igScissorExt::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2ScissorExt::getClassMeta;
}

/* Returns igPsx2ScissorExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2ScissorExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igPrimLengthArray1_1 (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPrimLengthArray1_1::instantiateVtable() {
    igPrimLengthArray1_1* object = new (0) igPrimLengthArray1_1;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPrimLengthArray1_1 by handing its arkRegister to the meta system (0x15E780). */
void igPrimLengthArray1_1::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPrimLengthArray1_1's meta object (base
   igPrimLengthArray, instance size 0x14). */
igObjectRef igPrimLengthArray1_1::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igPrimLengthArray::arkRegister,
                                     igPrimLengthArray::getStaticMeta, getClassMeta,
                                     "igPrimLengthArray1_1", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igPrimLengthArray1_1's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPrimLengthArray1_1::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igPrimLengthArray's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igPrimLengthArray::getStaticMeta() {
    return _Meta;
}

extern char D_00432038[];
extern igMetaField* D_0046F3C8;
extern "C" void func_0015AEA0(igMetaField* field, int value);
igMetaField* D_004711D0;

/* Overrides the inherited data field: an igMemoryRefMetaField of unsigned ints. */
void igPrimLengthArray1_1::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, D_00432038);
    int index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F3C8) {
        igUnsignedIntMetaField::registerClass();
    }
    field->_memType = D_0046F3C8;
    field->_memSize = 0;
    func_0015AEA0(field, 0);
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    field->_externalEnumStorage = &D_004711D0;
    func_0015DAA0(meta, index, field);
}

/* Registers igPrimLengthArray when needed and returns a new instance made in the given memory
   pool. */
igPrimLengthArray* igPrimLengthArray::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPrimLengthArray*)func_0015D620(_Meta, pool);
}

/* Registers igPrimLengthArray by handing its arkRegister to the meta system (0x15E780). */
void igPrimLengthArray::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPrimLengthArray's meta object (base
   igObject, instance size 0x14, abstract). */
igObjectRef igPrimLengthArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igPrimLengthArray", 0x14, NULL, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}

/* Returns igPrimLengthArray's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPrimLengthArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igPrimLengthArray_k_lengthData;
igMetaField* igPrimLengthArray_k_numStrips;
igMetaField* igPrimLengthArray_k_dataSize;

/* Adds igPrimLengthArray's own meta-fields after the inherited ones, in order: `_lengthData`
   (memory reference), `_numStrips` (unsigned int), `_dataSize` (unsigned int). Sets the abstract
   proxy, so that instantiating igPrimLengthArray makes a igPrimLengthArray1_1. */
void igPrimLengthArray::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_00117A90, func_00117A90};
    static const char* names[] = {"_lengthData", "_numStrips", "_dataSize"};
    static igMetaField** slots[] = {&igPrimLengthArray_k_lengthData, &igPrimLengthArray_k_numStrips, &igPrimLengthArray_k_dataSize};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMemoryRefMetaField* memField;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    func_0016DF50(ig_meta_object_get_meta_field(meta, first + 2), 32);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPrimLengthArray1_1::getClassMeta;
}

static igMetaEnum* sSpriteTypeMetaEnum;

/* getMetaEnum of IG_GFX_SPRITE_TYPE. */
extern "C" igMetaEnum* func_001945D0() {
    static const char* names[] = {
        "IG_GFX_SPRITE_TYPE_NONE",
        "IG_GFX_SPRITE_TYPE_POINTS",
    };
    static int values[] = {
        IG_GFX_SPRITE_TYPE_NONE,
        IG_GFX_SPRITE_TYPE_POINTS,
    };
    if (!sSpriteTypeMetaEnum) {
        sSpriteTypeMetaEnum = ig_meta_enum_create("IG_GFX_SPRITE_TYPE", names, values, 2);
    }
    return sSpriteTypeMetaEnum;
}

static igMetaEnum* sSpriteSizeSpaceMetaEnum;

/* getMetaEnum of IG_GFX_SPRITE_SIZE_SPACE. */
extern "C" igMetaEnum* func_00194630() {
    static const char* names[] = {
        "IG_GFX_SPRITE_SIZE_WORLD_COORDINATE",
        "IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE",
    };
    static int values[] = {
        IG_GFX_SPRITE_SIZE_WORLD_COORDINATE,
        IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE,
    };
    if (!sSpriteSizeSpaceMetaEnum) {
        sSpriteSizeSpaceMetaEnum = ig_meta_enum_create("IG_GFX_SPRITE_SIZE_SPACE", names, values, 2);
    }
    return sSpriteSizeSpaceMetaEnum;
}

/* Builds a throwaway igPointSpriteExt (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPointSpriteExt::instantiateVtable() {
    igPointSpriteExt* object = new (0) igPointSpriteExt;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPointSpriteExt by handing its arkRegister to the meta system (0x15E780). */
void igPointSpriteExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPointSpriteExt's meta object (base
   igContextExt, instance size 0x188; depends on ig_visual_context_register_class and igVertexArray). */
igObjectRef igPointSpriteExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {ig_visual_context_register_class, igVertexArray::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igPointSpriteExt",
                                     0x188, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igPointSpriteExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPointSpriteExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igPointSpriteExt_k_context;
igMetaField* igPointSpriteExt_k_vertexArray;
igMetaField* igPointSpriteExt_k_spriteSize;
igMetaField* igPointSpriteExt_k_inSpriteMode;
igMetaField* igPointSpriteExt_k_spriteSizeSpace;
igMetaField* igPointSpriteExt_k_previousModelview;
igMetaField* igPointSpriteExt_k_previousProjection;
igMetaField* igPointSpriteExt_k_orthoMatrix;
igMetaField* igPointSpriteExt_k_modelviewMatrix;
igMetaField* igPointSpriteExt_k_modelviewMatrixFrustum;
igMetaField* igPointSpriteExt_k_currentWindowWidth;
igMetaField* igPointSpriteExt_k_currentWindowHeight;
igMetaField* igPointSpriteExt_k_frustumLeft;
igMetaField* igPointSpriteExt_k_frustumRight;
igMetaField* igPointSpriteExt_k_frustumBottom;
igMetaField* igPointSpriteExt_k_frustumTop;
igMetaField* igPointSpriteExt_k_frustumNear;
igMetaField* igPointSpriteExt_k_frustumFar;

/* Adds igPointSpriteExt's own meta-fields after the inherited ones, in order: `_context`
   (igVisualContext reference), `_vertexArray` (igVertexArray reference), `_spriteSize` (float),
   `_inSpriteMode` (bool), `_spriteSizeSpace` (enum), `_previousModelview` (igMatrix44f),
   `_previousProjection` (igMatrix44f), `_orthoMatrix` (igMatrix44f), `_modelviewMatrix`
   (igMatrix44f), `_modelviewMatrixFrustum` (igMatrix44f), `_currentWindowWidth` (int),
   `_currentWindowHeight` (int), `_frustumLeft` (float), `_frustumRight` (float), `_frustumBottom`
   (float), `_frustumTop` (float), `_frustumNear` (float), `_frustumFar` (float). Sets the
   abstract proxy, so that instantiating igPointSpriteExt makes a igPsx2PointSpriteExt. */
void igPointSpriteExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, ig_float_meta_field_instantiate_from_pool, func_0012FF10, func_00128E30, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_001252B0, func_001252B0, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_context", "_vertexArray", "_spriteSize", "_inSpriteMode", "_spriteSizeSpace", "_previousModelview", "_previousProjection", "_orthoMatrix", "_modelviewMatrix", "_modelviewMatrixFrustum", "_currentWindowWidth", "_currentWindowHeight", "_frustumLeft", "_frustumRight", "_frustumBottom", "_frustumTop", "_frustumNear", "_frustumFar"};
    static igMetaField** slots[] = {&igPointSpriteExt_k_context, &igPointSpriteExt_k_vertexArray, &igPointSpriteExt_k_spriteSize, &igPointSpriteExt_k_inSpriteMode, &igPointSpriteExt_k_spriteSizeSpace, &igPointSpriteExt_k_previousModelview, &igPointSpriteExt_k_previousProjection, &igPointSpriteExt_k_orthoMatrix, &igPointSpriteExt_k_modelviewMatrix, &igPointSpriteExt_k_modelviewMatrixFrustum, &igPointSpriteExt_k_currentWindowWidth, &igPointSpriteExt_k_currentWindowHeight, &igPointSpriteExt_k_frustumLeft, &igPointSpriteExt_k_frustumRight, &igPointSpriteExt_k_frustumBottom, &igPointSpriteExt_k_frustumTop, &igPointSpriteExt_k_frustumNear, &igPointSpriteExt_k_frustumFar};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x68, 0xA8, 0xE8, 0x128, 0x168, 0x16C, 0x170, 0x174, 0x178, 0x17C, 0x180, 0x184};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;
    igEnumMetaField* enumField;

    ig_meta_object_append_meta_fields(meta, factories, 18);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_refCounted = false;
    field->_persistent = false;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igVertexArray::_Meta) {
        igVertexArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexArray::_Meta;
    field->_persistent = false;
    baseField = ig_meta_object_get_meta_field(meta, first + 2);
    ig_float_meta_field_set_default_value(baseField, 1.0f);
    baseField->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 3)->_persistent = false;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_persistent = false;
    enumField->_getMetaEnumFunction = func_00194630;
    ig_meta_object_get_meta_field(meta, first + 5)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 6)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 7)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 8)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 9)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 10)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 11)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 12)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 13)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 14)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 15)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 16)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 17)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2PointSpriteExt::getClassMeta;
}

/* Returns igPsx2PointSpriteExt's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPsx2PointSpriteExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igParticleArray (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igParticleArray::instantiateVtable() {
    igParticleArray* object = new (0) igParticleArray;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igParticleArray by handing its arkRegister to the meta system (0x15E780). */
void igParticleArray::registerClass() {
    func_0015E780(ig_particle_array_ark_register);
}

extern "C" igObjectRef ig_particle_array_ark_register() {
    static igRegisterClassFunction dependencies[] = {igParticleFormat::registerClass, igVertexArray::registerClass, ig_visual_context_register_class, igPointSpriteExt::registerClass, igPrimLengthArray::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &igParticleArray::_Meta, func_0015F280, ig_object_get_static_meta,
                                     igParticleArray::getClassMeta, "igParticleArray", 0x50,
                                     igParticleArray::instantiateVtable, NULL,
                                     igParticleArray::arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igParticleArray's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igParticleArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igParticleArray_k_particleFormat;
igMetaField* igParticleArray_k_maxNum;
igMetaField* igParticleArray_k_arrayIndex;
igMetaField* igParticleArray_k_particleLifeStart;
igMetaField* igParticleArray_k_particleLifeEnd;
igMetaField* igParticleArray_k_currentTime;
igMetaField* igParticleArray_k_particleDataSize;
igMetaField* igParticleArray_k_particleArray;
igMetaField* igParticleArray_k_internalVertexArray;
igMetaField* igParticleArray_k_context;
igMetaField* igParticleArray_k_pointSpriteInterface;
igMetaField* igParticleArray_k_particleOffset;
igMetaField* igParticleArray_k_particleNum;
igMetaField* igParticleArray_k_primLengthArrayNum;
igMetaField* igParticleArray_k_primLengthArrayOffset;
igMetaField* igParticleArray_k_primLengthArray;
igMetaField* igParticleArray_k_setConstant;
igMetaField* igParticleArray_k_configured;
igMetaField* igParticleArray_k_updateFunction;

/* Adds igParticleArray's own meta-fields after the inherited ones, in order: `_particleFormat`
   (igParticleFormat reference), `_maxNum` (unsigned int), `_arrayIndex` (unsigned int),
   `_particleLifeStart` (float), `_particleLifeEnd` (float), `_currentTime` (float),
   `_particleDataSize` (unsigned int), `_particleArray` (memory reference), `_internalVertexArray`
   (igVertexArray reference), `_context` (igVisualContext reference), `_pointSpriteInterface`
   (igPointSpriteExt reference), `_particleOffset` (unsigned int), `_particleNum` (unsigned int),
   `_primLengthArrayNum` (int), `_primLengthArrayOffset` (int), `_primLengthArray`
   (igPrimLengthArray reference), `_setConstant` (bool), `_configured` (bool), `_updateFunction`
   (raw pointer). Sets the abstract proxy, so that instantiating igParticleArray makes a
   igPsx2ParticleArray. */
void igParticleArray::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00117A90, func_00117A90, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, func_00117A90, func_00121250, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_00117A90, func_00117A90, func_001252B0, func_001252B0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0011D500};
    static const char* names[] = {"_particleFormat", "_maxNum", "_arrayIndex", "_particleLifeStart", "_particleLifeEnd", "_currentTime", "_particleDataSize", "_particleArray", "_internalVertexArray", "_context", "_pointSpriteInterface", "_particleOffset", "_particleNum", "_primLengthArrayNum", "_primLengthArrayOffset", "_primLengthArray", "_setConstant", "_configured", "_updateFunction"};
    static igMetaField** slots[] = {&igParticleArray_k_particleFormat, &igParticleArray_k_maxNum, &igParticleArray_k_arrayIndex, &igParticleArray_k_particleLifeStart, &igParticleArray_k_particleLifeEnd, &igParticleArray_k_currentTime, &igParticleArray_k_particleDataSize, &igParticleArray_k_particleArray, &igParticleArray_k_internalVertexArray, &igParticleArray_k_context, &igParticleArray_k_pointSpriteInterface, &igParticleArray_k_particleOffset, &igParticleArray_k_particleNum, &igParticleArray_k_primLengthArrayNum, &igParticleArray_k_primLengthArrayOffset, &igParticleArray_k_primLengthArray, &igParticleArray_k_setConstant, &igParticleArray_k_configured, &igParticleArray_k_updateFunction};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x49, 0x4C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igMemoryRefMetaField* memField;

    ig_meta_object_append_meta_fields(meta, factories, 19);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igParticleFormat::_Meta) {
        igParticleFormat::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igParticleFormat::_Meta;
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 4), 1.0f);
    ig_meta_object_get_meta_field(meta, first + 5)->_persistent = false;
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 7);
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    memField->_memType = D_0046FF28;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 8);
    if (!igVertexArray::_Meta) {
        igVertexArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexArray::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 9);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 10);
    if (!igPointSpriteExt::_Meta) {
        igPointSpriteExt::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPointSpriteExt::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 15);
    if (!igPrimLengthArray::_Meta) {
        igPrimLengthArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPrimLengthArray::_Meta;
    ig_meta_object_get_meta_field(meta, first + 16)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 17)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 18)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2ParticleArray::getClassMeta;
}

/* Returns igPsx2ParticleArray's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPsx2ParticleArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

static igMetaEnum* sParticleCoordMetaEnum;

/* getMetaEnum of IG_GFX_PARTICLE_COORD. */
extern "C" igMetaEnum* func_00195230() {
    static const char* names[] = {
        "IG_GFX_PARTICLE_COORD_NONE",
        "IG_GFX_PARTICLE_COORD_CONSTANT",
        "IG_GFX_PARTICLE_COORD_LINEAR",
        "IG_GFX_PARTICLE_COORD_QUADRATIC",
    };
    static int values[] = {
        IG_GFX_PARTICLE_COORD_NONE,
        IG_GFX_PARTICLE_COORD_CONSTANT,
        IG_GFX_PARTICLE_COORD_LINEAR,
        IG_GFX_PARTICLE_COORD_QUADRATIC,
    };
    if (!sParticleCoordMetaEnum) {
        sParticleCoordMetaEnum = ig_meta_enum_create("IG_GFX_PARTICLE_COORD", names, values, 4);
    }
    return sParticleCoordMetaEnum;
}

/* Registers igParticleFormat when needed and returns a new instance made in the given memory
   pool. */
igParticleFormat* igParticleFormat::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igParticleFormat*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igParticleFormat (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igParticleFormat::instantiateVtable() {
    igParticleFormat* object = new (0) igParticleFormat;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igParticleFormat by handing its arkRegister to the meta system (0x15E780). */
void igParticleFormat::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igParticleFormat's meta object (base
   igObject, instance size 0x28). */
igObjectRef igParticleFormat::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igParticleFormat", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igParticleFormat's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igParticleFormat::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igParticleFormat_k_position;
igMetaField* igParticleFormat_k_color;
igMetaField* igParticleFormat_k_width;
igMetaField* igParticleFormat_k_height;
igMetaField* igParticleFormat_k_textureCoord;
igMetaField* igParticleFormat_k_primType;
igMetaField* igParticleFormat_k_spriteType;
igMetaField* igParticleFormat_k_spriteSpace;

/* Adds igParticleFormat's own meta-fields after the inherited ones, in order: `_position` (enum),
   `_color` (enum), `_width` (enum), `_height` (enum), `_textureCoord` (enum), `_primType` (enum),
   `_spriteType` (enum), `_spriteSpace` (enum). */
void igParticleFormat::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00128E30, func_00128E30, func_00128E30, func_00128E30, func_00128E30, func_00128E30, func_00128E30};
    static const char* names[] = {"_position", "_color", "_width", "_height", "_textureCoord", "_primType", "_spriteType", "_spriteSpace"};
    static igMetaField** slots[] = {&igParticleFormat_k_position, &igParticleFormat_k_color, &igParticleFormat_k_width, &igParticleFormat_k_height, &igParticleFormat_k_textureCoord, &igParticleFormat_k_primType, &igParticleFormat_k_spriteType, &igParticleFormat_k_spriteSpace};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* enumField;

    ig_meta_object_append_meta_fields(meta, factories, 8);
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00195230;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    static int defaultValue2 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_00195230;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    static int defaultValue3 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_00195230;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    static int defaultValue4 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue4);
    enumField->_getMetaEnumFunction = func_00195230;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    static int defaultValue5 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue5);
    enumField->_getMetaEnumFunction = func_00195230;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 5);
    static int defaultValue6 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue6);
    enumField->_getMetaEnumFunction = func_00191870;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 6);
    static int defaultValue7 = 1;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue7);
    enumField->_getMetaEnumFunction = func_001945D0;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 7);
    static int defaultValue8 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue8);
    enumField->_getMetaEnumFunction = func_00194630;
    func_0015DBF0(meta, names, slots, offsets, first);
}

static igMetaEnum* sTextureArgumentMetaEnum;

/* getMetaEnum of TEXTURE_ARGUMENT. */
extern "C" igMetaEnum* func_00195660() {
    static const char* names[] = {
        "IG_MULTITEXTURE_ARGUMENT_PREV_STAGE_OUTPUT",
        "IG_MULTITEXTURE_ARGUMENT_DIFFUSE",
        "IG_MULTITEXTURE_ARGUMENT_SPECULAR",
        "IG_MULTITEXTURE_ARGUMENT_TEXTURE",
    };
    static int values[] = {
        igTextureFunctionAttr::IG_MULTITEXTURE_ARGUMENT_PREV_STAGE_OUTPUT,
        igTextureFunctionAttr::IG_MULTITEXTURE_ARGUMENT_DIFFUSE,
        igTextureFunctionAttr::IG_MULTITEXTURE_ARGUMENT_SPECULAR,
        igTextureFunctionAttr::IG_MULTITEXTURE_ARGUMENT_TEXTURE,
    };
    if (!sTextureArgumentMetaEnum) {
        sTextureArgumentMetaEnum = ig_meta_enum_create("TEXTURE_ARGUMENT", names, values, 4);
    }
    return sTextureArgumentMetaEnum;
}

static igMetaEnum* sTextureStageTypeMetaEnum;

/* getMetaEnum of TEXTURE_STAGE_TYPE. */
extern "C" igMetaEnum* func_001956C0() {
    static const char* names[] = {
        "IG_MULTITEXTURE_STAGE_DISABLE",
        "IG_MULTITEXTURE_STAGE_COMBINE1",
        "IG_MULTITEXTURE_STAGE_COMBINE2",
    };
    static int values[] = {
        igTextureFunctionAttr::IG_MULTITEXTURE_STAGE_DISABLE,
        igTextureFunctionAttr::IG_MULTITEXTURE_STAGE_COMBINE1,
        igTextureFunctionAttr::IG_MULTITEXTURE_STAGE_COMBINE2,
    };
    if (!sTextureStageTypeMetaEnum) {
        sTextureStageTypeMetaEnum = ig_meta_enum_create("TEXTURE_STAGE_TYPE", names, values, 3);
    }
    return sTextureStageTypeMetaEnum;
}

static igMetaEnum* sTextureFunctionTypeMetaEnum;

/* getMetaEnum of TEXTURE_FUNCTION_TYPE. */
extern "C" igMetaEnum* func_00195720() {
    static const char* names[] = {
        "IG_MULTITEXTURE_FUNCTION_TYPE_COLOR",
        "IG_MULTITEXTURE_FUNCTION_TYPE_ALPHA",
        "IG_MULTITEXTURE_FUNCTION_TYPE_COLOR_AND_ALPHA",
    };
    static int values[] = {
        igTextureFunctionAttr::IG_MULTITEXTURE_FUNCTION_TYPE_COLOR,
        igTextureFunctionAttr::IG_MULTITEXTURE_FUNCTION_TYPE_ALPHA,
        igTextureFunctionAttr::IG_MULTITEXTURE_FUNCTION_TYPE_COLOR_AND_ALPHA,
    };
    if (!sTextureFunctionTypeMetaEnum) {
        sTextureFunctionTypeMetaEnum = ig_meta_enum_create("TEXTURE_FUNCTION_TYPE", names, values, 3);
    }
    return sTextureFunctionTypeMetaEnum;
}

/* Registers igMultiTextureExt by handing its arkRegister to the meta system (0x15E780). */
void igMultiTextureExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMultiTextureExt's meta object (base
   igContextExt, instance size 0x14, abstract). */
igObjectRef igMultiTextureExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta,
                                     "igMultiTextureExt", 0x14, NULL, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}

/* Returns igMultiTextureExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igMultiTextureExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Sets the abstract proxy, so that instantiating igMultiTextureExt makes a igPsx2MultiTextureExt. */
void igMultiTextureExt::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2MultiTextureExt::getClassMeta;
}

/* Returns igPsx2MultiTextureExt's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPsx2MultiTextureExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igLineWidthExt by handing its arkRegister to the meta system (0x15E780). */
void igLineWidthExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLineWidthExt's meta object (base
   igContextExt, instance size 0x18, abstract). */
igObjectRef igLineWidthExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igLineWidthExt",
                                     0x18, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igLineWidthExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igLineWidthExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLineWidthExt_k_fWidth;

/* Adds igLineWidthExt's own meta-fields after the inherited ones, in order: `_fWidth` (float). */
void igLineWidthExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_fWidth"};
    static igMetaField** slots[] = {&igLineWidthExt_k_fWidth};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), 1.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igIndexArray when needed and returns a new instance made in the given memory pool. */
igIndexArray* igIndexArray::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIndexArray*)func_0015D620(_Meta, pool);
}

/* Registers igIndexArray by handing its arkRegister to the meta system (0x15E780). */
void igIndexArray::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igIndexArray's meta object (base
   igObject, instance size 0x1C, abstract). */
igObjectRef igIndexArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igIndexArray", 0x1C, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

/* Returns igIndexArray's meta object, registering the class first when it is not registered yet. */
igMetaObject* igIndexArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igIndexArray_k_indexData;
igMetaField* igIndexArray_k_numIndices;
igMetaField* igIndexArray_k_dataSize;
igMetaField* igIndexArray_k_usageFlags;
igMetaField* igIndexArray_k_memPool;

/* Adds igIndexArray's own meta-fields after the inherited ones, in order: `_indexData` (memory
   reference), `_numIndices` (unsigned int), `_dataSize` (enum), `_usageFlags` (unsigned int),
   `_memPool` (igMemoryPool reference). Sets the abstract proxy, so that instantiating
   igIndexArray makes a igPsx2IndexArray. */
void igIndexArray::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_00117A90, func_00128E30, func_00117A90, func_0011EDB0};
    static const char* names[] = {"_indexData", "_numIndices", "_dataSize", "_usageFlags", "_memPool"};
    static igMetaField** slots[] = {&igIndexArray_k_indexData, &igIndexArray_k_numIndices, &igIndexArray_k_dataSize, &igIndexArray_k_usageFlags, &igIndexArray_k_memPool};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMemoryRefMetaField* memField;
    igEnumMetaField* enumField;
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 5);
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001911B0;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    field->_metaObject = igMemoryPool::_Meta;
    field->_resetMethod = 3;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2IndexArray::getClassMeta;
}

/* Returns igPsx2IndexArray's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2IndexArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igImageLoader by handing its arkRegister to the meta system (0x15E780). */
void igImageLoader::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igImageLoader's meta object (base
   igImageUtils, instance size 0x8, abstract). */
igObjectRef igImageLoader::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igImageUtils::arkRegister,
                                     igImageUtils::getStaticMeta, getClassMeta, "igImageLoader",
                                     0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igImageLoader's meta object, registering the class first when it is not registered yet. */
igMetaObject* igImageLoader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igImageUtils's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igImageUtils::getStaticMeta() {
    return _Meta;
}

/* Registers igImageConvert when needed and returns a new instance made in the given memory pool. */
igImageConvert* igImageConvert::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igImageConvert*)func_0015D620(_Meta, pool);
}

/* Registers igImageConvert by handing its arkRegister to the meta system (0x15E780). */
void igImageConvert::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igImageConvert's meta object (base
   igImageUtils, instance size 0x8, abstract). */
igObjectRef igImageConvert::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igImageUtils::arkRegister,
                                     igImageUtils::getStaticMeta, getClassMeta, "igImageConvert",
                                     0x8, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igImageConvert's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igImageConvert::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Sets the abstract proxy, so that instantiating igImageConvert makes a igPsx2ImageConvert. */
void igImageConvert::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2ImageConvert::getClassMeta;
}

/* Returns igPsx2ImageConvert's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2ImageConvert::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igImageUtils by handing its arkRegister to the meta system (0x15E780). */
void igImageUtils::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igImageUtils's meta object (base
   igObject, instance size 0x8, abstract). */
igObjectRef igImageUtils::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igImageUtils", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igImageUtils's meta object, registering the class first when it is not registered yet. */
igMetaObject* igImageUtils::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igMemoryImage by handing its arkRegister to the meta system (0x15E780). */
void igMemoryImage::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMemoryImage's meta object (base
   igImage, instance size 0x5C, abstract). */
igObjectRef igMemoryImage::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igImage::arkRegister, igImage::getStaticMeta,
                                     getClassMeta, "igMemoryImage", 0x5C, NULL, NULL, NULL, NULL,
                                     NULL);
    return list;
}

/* Returns igMemoryImage's meta object, registering the class first when it is not registered yet. */
igMetaObject* igMemoryImage::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igImage's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igImage::getStaticMeta() {
    return _Meta;
}

/* Registers igFileImage by handing its arkRegister to the meta system (0x15E780). */
void igFileImage::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igFileImage's meta object (base igImage,
   instance size 0x5C, abstract). */
igObjectRef igFileImage::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igImage::arkRegister, igImage::getStaticMeta,
                                     getClassMeta, "igFileImage", 0x5C, NULL, NULL, NULL, NULL,
                                     NULL);
    return list;
}

/* Returns igFileImage's meta object, registering the class first when it is not registered yet. */
igMetaObject* igFileImage::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igImage when needed and returns a new instance made in the given memory pool. */
igImage* igImage::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igImage*)func_0015D620(_Meta, pool);
}

/* Registers igImage by handing its arkRegister to the meta system (0x15E780). */
void igImage::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igImage's meta object (base igObject,
   instance size 0x5C, abstract; depends on igClut). */
igObjectRef igImage::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igClut::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igImage", 0x5C, NULL, NULL, arkRegisterFields, func_00196850,
                                     dependencies);
    return list;
}

/* Returns igImage's meta object, registering the class first when it is not registered yet. */
igMetaObject* igImage::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igImage_k_px;
igMetaField* igImage_k_py;
igMetaField* igImage_k_pz;
igMetaField* igImage_k_ps;
igMetaField* igImage_k_order;
igMetaField* igImage_k_bitsRed;
igMetaField* igImage_k_bitsGrn;
igMetaField* igImage_k_bitsBlu;
igMetaField* igImage_k_bitsAlpha;
igMetaField* igImage_k_pfmt;
igMetaField* igImage_k_imageSize;
igMetaField* igImage_k_pImage;
igMetaField* igImage_k_pName;
igMetaField* igImage_k_localImage;
igMetaField* igImage_k_bitsInt;
igMetaField* igImage_k_pClut;
igMetaField* igImage_k_bitsIdx;
igMetaField* igImage_k_bytesPerRow;
igMetaField* igImage_k_compressed;
igMetaField* igImage_k_bitsDepth;
igMetaField* igImage_k_pNameString;

/* Adds igImage's own meta-fields after the inherited ones, in order: `_px` (unsigned int), `_py`
   (unsigned int), `_pz` (unsigned int), `_ps` (unsigned int), `_order` (unsigned int), `_bitsRed`
   (unsigned int), `_bitsGrn` (unsigned int), `_bitsBlu` (unsigned int), `_bitsAlpha` (unsigned
   int), `_pfmt` (enum), `_imageSize` (int), `_pImage` (memory reference), `_pName` (memory
   reference), `_localImage` (bool), `_bitsInt` (unsigned int), `_pClut` (igClut reference),
   `_bitsIdx` (unsigned int), `_bytesPerRow` (int), `_compressed` (bool), `_bitsDepth` (unsigned
   int), `_pNameString` (string). Sets the abstract proxy, so that instantiating igImage makes a
   igPsx2Image. */
void igImage::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, func_00117A90, func_00117A90, func_00117A90, func_00117A90, func_00117A90, func_00117A90, func_00117A90, func_00117A90, func_00128E30, func_001252B0, func_00121250, func_00121250, func_0012FF10, func_00117A90, func_0011EDB0, func_00117A90, func_001252B0, func_0012FF10, func_00117A90, func_0011AAF0};
    static const char* names[] = {"_px", "_py", "_pz", "_ps", "_order", "_bitsRed", "_bitsGrn", "_bitsBlu", "_bitsAlpha", "_pfmt", "_imageSize", "_pImage", "_pName", "_localImage", "_bitsInt", "_pClut", "_bitsIdx", "_bytesPerRow", "_compressed", "_bitsDepth", "_pNameString"};
    static igMetaField** slots[] = {&igImage_k_px, &igImage_k_py, &igImage_k_pz, &igImage_k_ps, &igImage_k_order, &igImage_k_bitsRed, &igImage_k_bitsGrn, &igImage_k_bitsBlu, &igImage_k_bitsAlpha, &igImage_k_pfmt, &igImage_k_imageSize, &igImage_k_pImage, &igImage_k_pName, &igImage_k_localImage, &igImage_k_bitsInt, &igImage_k_pClut, &igImage_k_bitsIdx, &igImage_k_bytesPerRow, &igImage_k_compressed, &igImage_k_bitsDepth, &igImage_k_pNameString};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* enumField;
    igMemoryRefMetaField* memField;
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 21);
    func_0016DF50(ig_meta_object_get_meta_field(meta, first + 3), 1);
    func_0016DF50(ig_meta_object_get_meta_field(meta, first + 4), 100);
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 9);
    static int defaultValue1 = 7;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00191750;
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 10), -2);
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 11);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    memField->_construct = true;
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 12);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    memField->_memType = D_00470450;
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 13), true);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 15);
    if (!igClut::_Meta) {
        igClut::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igClut::_Meta;
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 17), -1);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2Image::getClassMeta;
}

/* Returns igPsx2Image's meta object, registering the class first when it is not registered yet. */
igMetaObject* igPsx2Image::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* igImage's setup function. */
extern "C" void func_00196850() {
    func_0019FBC0();
}

static igMetaEnum* sContextTrackableMetaEnum;

/* getMetaEnum of CONTEXT_TRACKABLE. */
extern "C" igMetaEnum* func_00196860() {
    static const char* names[] = {
        "TRACK_PROJECTION_MODELVIEW",
        "TRACK_PROJECTION",
        "TRACK_MODELVIEW",
        "TRACK_TEXTURE_0",
        "TRACK_TEXTURE_1",
        "TRACK_TEXTURE_2",
        "TRACK_TEXTURE_3",
        "TRACK_TEXTURE_4",
        "TRACK_TEXTURE_5",
        "TRACK_TEXTURE_6",
        "TRACK_TEXTURE_7",
        "TRACK_VERTEX_BLEND_0",
        "TRACK_VERTEX_BLEND_1",
        "TRACK_VERTEX_BLEND_2",
        "TRACK_VERTEX_BLEND_3",
        "TRACK_VERTEX_BLEND_MATRICES",
        "TRACK_DIRECTIONAL_LIGHT_BUNDLE",
        "TRACK_POINT_LIGHT_BUNDLE",
        "TRACK_AMBIENT_LIGHT",
        "TRACK_DIRECTIONAL_LIGHT_BUNDLE_WORLD",
        "TRACK_POINT_LIGHT_BUNDLE_WORLD",
        "TRACK_TRACKABLE_COUNT",
    };
    static int values[] = {
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        7,
        8,
        9,
        10,
        11,
        12,
        13,
        14,
        15,
        16,
        17,
        18,
        19,
        20,
        21,
    };
    if (!sContextTrackableMetaEnum) {
        sContextTrackableMetaEnum = ig_meta_enum_create("CONTEXT_TRACKABLE", names, values, 22);
    }
    return sContextTrackableMetaEnum;
}

/* Builds a throwaway igTrackedElementMetaField (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTrackedElementMetaField::instantiateVtable() {
    igTrackedElementMetaField* object = new (0) igTrackedElementMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTrackedElementMetaField by handing its arkRegister to the meta system (0x15E780). */
void igTrackedElementMetaField::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTrackedElementMetaField's meta object
   (base igCompoundMetaField, instance size 0x38; depends on func_00196B20). */
igObjectRef igTrackedElementMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00196B20, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igCompoundMetaField::arkRegister,
                                     igCompoundMetaField::getStaticMeta, getClassMeta,
                                     "igTrackedElementMetaField", 0x38, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igTrackedElementMetaField's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTrackedElementMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* D_004714D8;

/* Creates the file's igTrackedElementMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00196B20() {
    if (!D_004714D8) {
        D_004714D8 = (igMetaField*)func_0015D620(igTrackedElementMetaField::_Meta, func_001523F0());
        if (D_004714D8) {
            func_0014CFB0(D_00470AE8, D_004714D8);
            D_004714D8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004714D8);
        }
    }
}

/* The field takes 12 bytes (an enum and two ints). */
unsigned short igTrackedElementMetaField::getTypeSize() {
    return 12;
}

extern "C" void func_00196BD0(igMetaFieldList* list);
/* Builds the field list of the struct's three fields (func_00196BD0). */
void igTrackedElementMetaField::construct() {
    func_00196BD0(_fieldList);
}

extern "C" void ig_meta_field_set_field_name(igMetaField* field, igStringRef name);
extern "C" char D_00432C90[];
extern "C" char D_00432C98[];
extern "C" char D_00432CA0[];
/* igTrackedElementMetaField's three fields: an enum at 0 (func_00196860's enum), ints at 4 and 8. */
extern "C" void func_00196BD0(igMetaFieldList* list) {
    igEnumMetaField* field = (igEnumMetaField*)func_00128E30(func_001523F0());
    ig_meta_field_set_field_name(field, D_00432C90);
    field->_offset = 0;
    field->_getMetaEnumFunction = func_00196860;
    func_0015C6B0(field);
    list->append(field);
    igRef<igMetaField>::release(field);
    igMetaField* field2 = func_001252B0(func_001523F0());
    ig_meta_field_set_field_name(field2, D_00432C98);
    field2->_offset = 4;
    func_0015C6B0(field2);
    list->append(field2);
    igRef<igMetaField>::release(field2);
    igMetaField* field3 = func_001252B0(func_001523F0());
    ig_meta_field_set_field_name(field3, D_00432CA0);
    field3->_offset = 8;
    func_0015C6B0(field3);
    list->append(field3);
    igRef<igMetaField>::release(field3);
}

/* Registers igCustomStateFieldList when needed and returns a new instance made in the given
   memory pool. */
igCustomStateFieldList* igCustomStateFieldList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCustomStateFieldList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igCustomStateFieldList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCustomStateFieldList::instantiateVtable() {
    igCustomStateFieldList* object = new (0) igCustomStateFieldList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCustomStateFieldList by handing its arkRegister to the meta system (0x15E780). */
void igCustomStateFieldList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCustomStateFieldList's meta object
   (base igObjectList, instance size 0x14; depends on igCustomStateField). */
igObjectRef igCustomStateFieldList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCustomStateField::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igCustomStateFieldList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igCustomStateFieldList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igCustomStateFieldList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igCustomStateField when needed and returns a new instance made in the given memory
   pool. */
igCustomStateField* igCustomStateField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCustomStateField*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igCustomStateField (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCustomStateField::instantiateVtable() {
    igCustomStateField* object = new (0) igCustomStateField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCustomStateField by handing its arkRegister to the meta system (0x15E780). */
void igCustomStateField::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCustomStateField's meta object (base
   igNamedObject, instance size 0x14). */
igObjectRef igCustomStateField::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igCustomStateField", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igCustomStateField's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igCustomStateField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igCustomStateField_k_stateCollectionHandle;
igMetaField* igCustomStateField_k_stateField;

/* Adds igCustomStateField's own meta-fields after the inherited ones, in order:
   `_stateCollectionHandle` (unsigned int), `_stateField` (igMetaField reference). */
void igCustomStateField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, func_0011EDB0};
    static const char* names[] = {"_stateCollectionHandle", "_stateField"};
    static igMetaField** slots[] = {&igCustomStateField_k_stateCollectionHandle,
                                    &igCustomStateField_k_stateField};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    field->_metaObject = igMetaField::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igCustomStateCollectionList when needed and returns a new instance made in the given
   memory pool. */
igCustomStateCollectionList* igCustomStateCollectionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCustomStateCollectionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igCustomStateCollectionList (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igCustomStateCollectionList::instantiateVtable() {
    igCustomStateCollectionList* object = new (0) igCustomStateCollectionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCustomStateCollectionList by handing its arkRegister to the meta system (0x15E780). */
void igCustomStateCollectionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCustomStateCollectionList's meta object
   (base igObjectList, instance size 0x14; depends on igCustomStateCollection). */
igObjectRef igCustomStateCollectionList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCustomStateCollection::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igCustomStateCollectionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igCustomStateCollectionList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igCustomStateCollectionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igCustomStateCollection when needed and returns a new instance made in the given
   memory pool. */
igCustomStateCollection* igCustomStateCollection::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCustomStateCollection*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igCustomStateCollection (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCustomStateCollection::instantiateVtable() {
    igCustomStateCollection* object = new (0) igCustomStateCollection;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCustomStateCollection by handing its arkRegister to the meta system (0x15E780). */
void igCustomStateCollection::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCustomStateCollection's meta object
   (base igObjectList, instance size 0x1C; depends on igCustomState). */
igObjectRef igCustomStateCollection::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCustomState::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igCustomStateCollection", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igCustomStateCollection's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igCustomStateCollection::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igCustomStateCollection_k_name;
igMetaField* igCustomStateCollection_k_flags;

/* Adds igCustomStateCollection's own meta-fields after the inherited ones, in order: `_name`
   (string), `_flags` (unsigned int). */
void igCustomStateCollection::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_00117A90};
    static const char* names[] = {"_name", "_flags"};
    static igMetaField** slots[] = {&igCustomStateCollection_k_name, &igCustomStateCollection_k_flags};
    static int offsets[] = {0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 2);
    ig_string_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), "");
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igCustomState by handing its arkRegister to the meta system (0x15E780). */
void igCustomState::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCustomState's meta object (base
   igNamedObject, instance size 0xC, abstract). */
igObjectRef igCustomState::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igCustomState",
                                     0xC, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igCustomState's meta object, registering the class first when it is not registered yet. */
igMetaObject* igCustomState::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igGenericCapabilityManager when needed and returns a new instance made in the given
   memory pool. */
igGenericCapabilityManager* igGenericCapabilityManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGenericCapabilityManager*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igGenericCapabilityManager (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igGenericCapabilityManager::instantiateVtable() {
    igGenericCapabilityManager* object = new (0) igGenericCapabilityManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGenericCapabilityManager by handing its arkRegister to the meta system (0x15E780). */
void igGenericCapabilityManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGenericCapabilityManager's meta object
   (base igCapabilityManager, instance size 0x8). */
igObjectRef igGenericCapabilityManager::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igCapabilityManager::arkRegister,
                                     igCapabilityManager::getStaticMeta, getClassMeta,
                                     "igGenericCapabilityManager", 0x8, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igGenericCapabilityManager's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igGenericCapabilityManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igExternalImageEntry (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igExternalImageEntry::instantiateVtable() {
    igExternalImageEntry* object = new (0) igExternalImageEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igExternalImageEntry by handing its arkRegister to the meta system (0x15E780). */
void igExternalImageEntry::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igExternalImageEntry's meta object (base
   igExternalDirEntry, instance size 0x2C). */
igObjectRef igExternalImageEntry::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igExternalDirEntry::arkRegister,
                                     igExternalDirEntry::getStaticMeta, getClassMeta,
                                     "igExternalImageEntry", 0x2C, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}

/* Returns igExternalImageEntry's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igExternalImageEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igExternalDirEntry's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igExternalDirEntry::getStaticMeta() {
    return _Meta;
}

/* Registers igDisableExt by handing its arkRegister to the meta system (0x15E780). */
void igDisableExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDisableExt's meta object (base
   igContextExt, instance size 0x14, abstract). */
igObjectRef igDisableExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igDisableExt",
                                     0x14, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igDisableExt's meta object, registering the class first when it is not registered yet. */
igMetaObject* igDisableExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Sets the abstract proxy, so that instantiating igDisableExt makes a igPsx2DisableExt. */
void igDisableExt::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2DisableExt::getClassMeta;
}

/* Returns igPsx2DisableExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2DisableExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igDecalExt by handing its arkRegister to the meta system (0x15E780). */
void igDecalExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDecalExt's meta object (base
   igContextExt, instance size 0x18, abstract). */
igObjectRef igDecalExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igDecalExt", 0x18,
                                     NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igDecalExt's meta object, registering the class first when it is not registered yet. */
igMetaObject* igDecalExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDecalExt_k_decalOffset;

/* Adds igDecalExt's own meta-fields after the inherited ones, in order: `_decalOffset` (unsigned
   int). Sets the abstract proxy, so that instantiating igDecalExt makes a igPsx2DecalExt. */
void igDecalExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90};
    static const char* names[] = {"_decalOffset"};
    static igMetaField** slots[] = {&igDecalExt_k_decalOffset};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2DecalExt::getClassMeta;
}

/* Returns igPsx2DecalExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2DecalExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igClut when needed and returns a new instance made in the given memory pool. */
igClut* igClut::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igClut*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igClut (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igClut::instantiateVtable() {
    igClut* object = new (0) igClut;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igClut by handing its arkRegister to the meta system (0x15E780). */
void igClut::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igClut's meta object (base igObject,
   instance size 0x20). */
igObjectRef igClut::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igClut", 0x20, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}

/* Returns igClut's meta object, registering the class first when it is not registered yet. */
igMetaObject* igClut::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igClut_k_fmt;
igMetaField* igClut_k_numEntries;
igMetaField* igClut_k_stride;
igMetaField* igClut_k_pData;
igMetaField* igClut_k_clutSize;
igMetaField* igClut_k_clutDirty;
igMetaField* igClut_k_isAlphaScaled;

/* Adds igClut's own meta-fields after the inherited ones, in order: `_fmt` (enum), `_numEntries`
   (unsigned int), `_stride` (int), `_pData` (memory reference), `_clutSize` (int), `_clutDirty`
   (bool), `_isAlphaScaled` (bool). Sets the abstract proxy, so that instantiating igClut makes a
   igPsx2Clut. */
void igClut::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00117A90, func_001252B0, func_00121250, func_001252B0, func_0012FF10, func_0012FF10};
    static const char* names[] = {"_fmt", "_numEntries", "_stride", "_pData", "_clutSize", "_clutDirty", "_isAlphaScaled"};
    static igMetaField** slots[] = {&igClut_k_fmt, &igClut_k_numEntries, &igClut_k_stride, &igClut_k_pData, &igClut_k_clutSize, &igClut_k_clutDirty, &igClut_k_isAlphaScaled};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x1D};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* enumField;
    igMemoryRefMetaField* memField;
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 7);
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    static int defaultValue1 = 4294967295;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00134EA0;
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 2), -1);
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 4), -1);
    baseField = ig_meta_object_get_meta_field(meta, first + 5);
    ig_bool_meta_field_set_default_value(baseField, true);
    baseField->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 6)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2Clut::getClassMeta;
}

/* Returns igPsx2Clut's meta object, registering the class first when it is not registered yet. */
igMetaObject* igPsx2Clut::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igCapabilityManager by handing its arkRegister to the meta system (0x15E780). */
void igCapabilityManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCapabilityManager's meta object (base
   igObject, instance size 0x8, abstract). */
igObjectRef igCapabilityManager::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igCapabilityManager", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igCapabilityManager's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igCapabilityManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igBlendEquationExt by handing its arkRegister to the meta system (0x15E780). */
void igBlendEquationExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendEquationExt's meta object (base
   igContextExt, instance size 0x18, abstract). */
igObjectRef igBlendEquationExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta,
                                     "igBlendEquationExt", 0x18, NULL, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}

/* Returns igBlendEquationExt's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igBlendEquationExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendEquationExt_k_equation;

/* Adds igBlendEquationExt's own meta-fields after the inherited ones, in order: `_equation`
   (enum). Sets the abstract proxy, so that instantiating igBlendEquationExt makes a
   igPsx2BlendEquationExt. */
void igBlendEquationExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30};
    static const char* names[] = {"_equation"};
    static igMetaField** slots[] = {&igBlendEquationExt_k_equation};
    static int offsets[] = {0x14};
    static int equationDefault = 0;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    ig_enum_meta_field_set_default_value(field, &equationDefault);
    field->_getMetaEnumFunction = func_00134EA0;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2BlendEquationExt::getClassMeta;
}

/* Returns igPsx2BlendEquationExt's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPsx2BlendEquationExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igTgaLoader when needed and returns a new instance made in the given memory pool. */
igTgaLoader* igTgaLoader::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTgaLoader*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTgaLoader (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igTgaLoader::instantiateVtable() {
    igTgaLoader* object = new (0) igTgaLoader;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTgaLoader by handing its arkRegister to the meta system (0x15E780). */
void igTgaLoader::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTgaLoader's meta object (base
   igImageLoader, instance size 0x30; depends on igFile). */
igObjectRef igTgaLoader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFile::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igImageLoader::arkRegister,
                                     igImageLoader::getStaticMeta, getClassMeta, "igTgaLoader",
                                     0x30, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igTgaLoader's meta object, registering the class first when it is not registered yet. */
igMetaObject* igTgaLoader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igImageLoader's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igImageLoader::getStaticMeta() {
    return _Meta;
}

igMetaField* igTgaLoader_k_file;
igMetaField* igTgaLoader_k_palette;
igMetaField* igTgaLoader_k_tempMap;
igMetaField* igTgaLoader_k_tempRow;
igMetaField* igTgaLoader_k_bCount;
igMetaField* igTgaLoader_k_bType;
igMetaField* igTgaLoader_k_psize;
igMetaField* igTgaLoader_k_nextChar;
igMetaField* igTgaLoader_k_limitChar;
igMetaField* igTgaLoader_k_sbpr;

/* Adds igTgaLoader's own meta-fields after the inherited ones, in order: `_file` (object
   reference), `_palette` (memory reference), `_tempMap` (memory reference), `_tempRow` (memory
   reference), `_bCount` (int), `_bType` (int), `_psize` (int), `_nextChar` (int), `_limitChar`
   (int), `_sbpr` (int). */
void igTgaLoader::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00121250, func_00121250, func_00121250, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0};
    static const char* names[] = {"_file", "_palette", "_tempMap", "_tempRow", "_bCount", "_bType", "_psize", "_nextChar", "_limitChar", "_sbpr"};
    static igMetaField** slots[] = {&igTgaLoader_k_file, &igTgaLoader_k_palette, &igTgaLoader_k_tempMap, &igTgaLoader_k_tempRow, &igTgaLoader_k_bCount, &igTgaLoader_k_bType, &igTgaLoader_k_psize, &igTgaLoader_k_nextChar, &igTgaLoader_k_limitChar, &igTgaLoader_k_sbpr};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igMemoryRefMetaField* memField;

    ig_meta_object_append_meta_fields(meta, factories, 10);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!D_0046FF58) {
        D_0046FF58 = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = D_0046FF58;
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igFileImagePng when needed and returns a new instance made in the given memory pool. */
igFileImagePng* igFileImagePng::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFileImagePng*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igFileImagePng (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igFileImagePng::instantiateVtable() {
    igFileImagePng* object = new (0) igFileImagePng;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igFileImagePng by handing its arkRegister to the meta system (0x15E780). */
void igFileImagePng::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igFileImagePng's meta object (base
   igFileImage, instance size 0x60; depends on igFile). */
igObjectRef igFileImagePng::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFile::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igFileImage::arkRegister,
                                     igFileImage::getStaticMeta, getClassMeta, "igFileImagePng",
                                     0x60, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igFileImagePng's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igFileImagePng::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igFileImage's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igFileImage::getStaticMeta() {
    return _Meta;
}

igMetaField* igFileImagePng_k_file;

/* Adds igFileImagePng's own meta-fields after the inherited ones, in order: `_file` (object
   reference). */
void igFileImagePng::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_file"};
    static igMetaField** slots[] = {&igFileImagePng_k_file};
    static int offsets[] = {0x5C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!D_0046FF58) {
        D_0046FF58 = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = D_0046FF58;
    func_0015DBF0(meta, names, slots, offsets, first);
}

static igMetaEnum* sClearrenderdestinationTypePsx2MetaEnum;

/* getMetaEnum of IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2. */
extern "C" igMetaEnum* func_00199210() {
    static const char* names[] = {
        "IG_GFX_CLEARRENDERDESTINATION_ONE_PSX2",
        "IG_GFX_CLEARRENDERDESTINATION_MULTIPLE_PSX2",
    };
    static int values[] = {
        IG_GFX_CLEARRENDERDESTINATION_ONE_PSX2,
        IG_GFX_CLEARRENDERDESTINATION_MULTIPLE_PSX2,
    };
    if (!sClearrenderdestinationTypePsx2MetaEnum) {
        sClearrenderdestinationTypePsx2MetaEnum = ig_meta_enum_create("IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2", names, values, 2);
    }
    return sClearrenderdestinationTypePsx2MetaEnum;
}

static igMetaEnum* sClippingTypePsx2MetaEnum;

/* getMetaEnum of IG_GFX_CLIPPING_TYPE_PSX2. */
extern "C" igMetaEnum* func_00199270() {
    static const char* names[] = {
        "IG_GFX_CLIPPING_TYPE_FULL_PSX2",
        "IG_GFX_CLIPPING_TYPE_GUARDBAND_PSX2",
    };
    static int values[] = {
        IG_GFX_CLIPPING_TYPE_FULL_PSX2,
        IG_GFX_CLIPPING_TYPE_GUARDBAND_PSX2,
    };
    if (!sClippingTypePsx2MetaEnum) {
        sClippingTypePsx2MetaEnum = ig_meta_enum_create("IG_GFX_CLIPPING_TYPE_PSX2", names, values, 2);
    }
    return sClippingTypePsx2MetaEnum;
}

/* Builds a throwaway igPsx2VisualContext (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2VisualContext::instantiateVtable() {
    igPsx2VisualContext* object = new (0) igPsx2VisualContext;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

igVisualContext::igVisualContext() {
}

/* Registers igPsx2VisualContext by handing its arkRegister to the meta system (0x15E780). */
void igPsx2VisualContext::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2VisualContext's meta object (base
   igVisualContext, instance size 0x618; depends on igIntList and igPsx2VertexArray1_1 and
   igIndexArray and igPrimLengthArray and igMatrixStack and igPsx2ScissorExt). */
igObjectRef igPsx2VisualContext::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igIntList::registerClass, igPsx2VertexArray1_1::registerClass, igIndexArray::registerClass, igPrimLengthArray::registerClass, igMatrixStack::registerClass, igPsx2ScissorExt::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualContext::arkRegister,
                                     igVisualContext::getStaticMeta, getClassMeta,
                                     "igPsx2VisualContext", 0x618, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igVisualContext's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igVisualContext::getStaticMeta() {
    return _Meta;
}

/* Registers igPsx2VisualContext's reflected fields with its meta object. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__19igPsx2VisualContextFv);

/* Builds a throwaway igPsx2VertexStream (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2VertexStream::instantiateVtable() {
    igPsx2VertexStream* object = new (0) igPsx2VertexStream;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2VertexStream by handing its arkRegister to the meta system (0x15E780). */
void igPsx2VertexStream::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2VertexStream's meta object (base
   igVertexStream, instance size 0x90). */
igObjectRef igPsx2VertexStream::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVertexStream::arkRegister,
                                     igVertexStream::getStaticMeta, getClassMeta,
                                     "igPsx2VertexStream", 0x90, instantiateVtable, NULL,
                                     arkRegisterFields, func_0019AF70, NULL);
    return list;
}

/* Returns igVertexStream's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igVertexStream::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2VertexStream_k_scaleAlphaState;
igMetaField* igPsx2VertexStream_k_syncSequence;
igMetaField* igPsx2VertexStream_k_textureCoordCompiled;
igMetaField* igPsx2VertexStream_k_multipassCompiled;
igMetaField* igPsx2VertexStream_k_blendMatrixCount;
igMetaField* igPsx2VertexStream_k_blendIndexCount;
igMetaField* igPsx2VertexStream_k_vertexCountCompiled;
igMetaField* igPsx2VertexStream_k_renderListHandle;
igMetaField* igPsx2VertexStream_k_dmaBuffer;
igMetaField* igPsx2VertexStream_k_dmaBufferStruct;

/* Adds igPsx2VertexStream's own meta-fields after the inherited ones, in order:
   `_scaleAlphaState` (bool), `_syncSequence` (unsigned long), `_textureCoordCompiled` (unsigned
   int array), `_multipassCompiled` (unsigned int), `_blendMatrixCount` (unsigned int),
   `_blendIndexCount` (unsigned int), `_vertexCountCompiled` (unsigned int), `_renderListHandle`
   (int), `_dmaBuffer` (memory reference), `_dmaBufferStruct` (memory reference). */
void igPsx2VertexStream::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_001173B0, (igMetaFieldFactory)igUnsignedIntArrayMetaField::instantiateFromPool, func_00117A90, func_00117A90, func_00117A90, func_00117A90, func_001252B0, func_00121250, func_00121250};
    static const char* names[] = {"_scaleAlphaState", "_syncSequence", "_textureCoordCompiled", "_multipassCompiled", "_blendMatrixCount", "_blendIndexCount", "_vertexCountCompiled", "_renderListHandle", "_dmaBuffer", "_dmaBufferStruct"};
    static igMetaField** slots[] = {&igPsx2VertexStream_k_scaleAlphaState, &igPsx2VertexStream_k_syncSequence, &igPsx2VertexStream_k_textureCoordCompiled, &igPsx2VertexStream_k_multipassCompiled, &igPsx2VertexStream_k_blendMatrixCount, &igPsx2VertexStream_k_blendIndexCount, &igPsx2VertexStream_k_vertexCountCompiled, &igPsx2VertexStream_k_renderListHandle, &igPsx2VertexStream_k_dmaBuffer, &igPsx2VertexStream_k_dmaBufferStruct};
    static int offsets[] = {0x24, 0x28, 0x30, 0x70, 0x74, 0x78, 0x7C, 0x80, 0x84, 0x88};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 10);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), true);
    ig_meta_object_get_meta_field(meta, first + 1)->_persistent = false;
    {
    igUnsignedIntArrayMetaField* arrField = (igUnsignedIntArrayMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    arrField->_num = 16;
    ig_meta_object_get_meta_field(meta, first + 7)->_persistent = false;
    }
    {
    igMemoryRefMetaField* memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 8);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    }
    {
    igMemoryRefMetaField* memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 9);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    memField->_memType = D_0046F3F0;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* igPsx2VertexStream's setup function. */
extern "C" void func_0019AF70() {
    func_001C7C60();
}

/* Builds a throwaway igPsx2VertexArray2 (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2VertexArray2::instantiateVtable() {
    igPsx2VertexArray2* object = new (0) igPsx2VertexArray2;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2VertexArray2 by handing its arkRegister to the meta system (0x15E780). */
void igPsx2VertexArray2::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2VertexArray2's meta object (base
   igVertexArray2, instance size 0x18). */
igObjectRef igPsx2VertexArray2::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVertexArray2::arkRegister,
                                     igVertexArray2::getStaticMeta, getClassMeta,
                                     "igPsx2VertexArray2", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igVertexArray2's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igVertexArray2::getStaticMeta() {
    return _Meta;
}

void igPsx2VertexArray2::arkRegisterFields() {
    _Meta->_writeProxy = igVertexArray2::getClassMeta;
}

/* Builds a throwaway igPsx2VertexArray1_1 (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2VertexArray1_1::instantiateVtable() {
    igPsx2VertexArray1_1* object = new (0) igPsx2VertexArray1_1;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2VertexArray1_1 by handing its arkRegister to the meta system (0x15E780). */
void igPsx2VertexArray1_1::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2VertexArray1_1's meta object (base
   igVertexArray1_1, instance size 0x90; depends on igPointerList and igPsx2LongList). */
igObjectRef igPsx2VertexArray1_1::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPointerList::registerClass, igPsx2LongList::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVertexArray1_1::arkRegister,
                                     igVertexArray1_1::getStaticMeta, getClassMeta,
                                     "igPsx2VertexArray1_1", 0x90, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igVertexArray1_1's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igVertexArray1_1::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2VertexArray1_1_k_pBlendedVertsList;
igMetaField* D_00471B28;
igMetaField* igPsx2VertexArray1_1_k_pWaitSeqList;
igMetaField* D_00471B38;
igMetaField* igPsx2VertexArray1_1_k_lSequence;
igMetaField* D_00471B48;
igMetaField* igPsx2VertexArray1_1_k_multipassCompiled;

/* Adds igPsx2VertexArray1_1's own meta-fields after the inherited ones, in order:
   `_pBlendedVertsList` (igPointerList reference), `_pBlendedNormsList` (igPointerList reference),
   `_pWaitSeqList` (igPsx2LongList reference), `_lastArrayUsed` (int), `_lSequence` (long),
   `_textureCoordCompiled` (int array), `_multipassCompiled` (int). */
void igPsx2VertexArray1_1::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_001252B0, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, func_001252B0};
    static const char* names[] = {"_pBlendedVertsList", "_pBlendedNormsList", "_pWaitSeqList", "_lastArrayUsed", "_lSequence", "_textureCoordCompiled", "_multipassCompiled"};
    static igMetaField** slots[] = {&igPsx2VertexArray1_1_k_pBlendedVertsList, &D_00471B28, &igPsx2VertexArray1_1_k_pWaitSeqList, &D_00471B38, &igPsx2VertexArray1_1_k_lSequence, &D_00471B48, &igPsx2VertexArray1_1_k_multipassCompiled};
    static int offsets[] = {0x30, 0x34, 0x38, 0x3C, 0x40, 0x48, 0x88};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 7);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPointerList::_Meta) {
        igPointerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPointerList::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igPointerList::_Meta) {
        igPointerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPointerList::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    if (!igPsx2LongList::_Meta) {
        igPsx2LongList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2LongList::_Meta;
    field->_persistent = false;
    igMetaField* intField = ig_meta_object_get_meta_field(meta, first + 3);
    ig_int_meta_field_set_default_value(intField, -1);
    intField->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 4)->_persistent = false;
    igIntArrayMetaField* arrField = (igIntArrayMetaField*)ig_meta_object_get_meta_field(meta, first + 5);
    arrField->_num = 16;
    arrField->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 6)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igVertexArray1_1::getClassMeta;
}

/* Registers igPsx2LongList when needed and returns a new instance made in the given memory pool. */
igPsx2LongList* igPsx2LongList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2LongList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igPsx2LongList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2LongList::instantiateVtable() {
    igPsx2LongList* object = new (0) igPsx2LongList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2LongList by handing its arkRegister to the meta system (0x15E780). */
void igPsx2LongList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2LongList's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igPsx2LongList::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igPsx2LongList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igPsx2LongList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2LongList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* D_00471B60;
void igPsx2LongList::arkRegisterFields() {
    igMetaObject* meta = _Meta;

    {
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
    int index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046FC30) {
        igLongMetaField::registerClass();
    }
    field->_memType = D_0046FC30;
    field->_memSize = 0;
    field->_externalEnumStorage = &D_00471B60;
    func_0015DAA0(meta, index, field);
    }
}

/* Builds a throwaway igPsx2UserUCodeExt (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2UserUCodeExt::instantiateVtable() {
    igPsx2UserUCodeExt* object = new (0) igPsx2UserUCodeExt;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2UserUCodeExt by handing its arkRegister to the meta system (0x15E780). */
void igPsx2UserUCodeExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2UserUCodeExt's meta object (base
   igUserUCodeExt, instance size 0x24; depends on igPsx2VisualContext). */
igObjectRef igPsx2UserUCodeExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igUserUCodeExt::arkRegister,
                                     igUserUCodeExt::getStaticMeta, getClassMeta,
                                     "igPsx2UserUCodeExt", 0x24, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igUserUCodeExt's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igUserUCodeExt::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2UserUCodeExt_k_context;
igMetaField* igPsx2UserUCodeExt_k_currentDListHandle;
igMetaField* igPsx2UserUCodeExt_k_pDLists;
igMetaField* igPsx2UserUCodeExt_k_bCompiling;

/* Adds igPsx2UserUCodeExt's own meta-fields after the inherited ones, in order: `_context`
   (igPsx2VisualContext reference), `_currentDListHandle` (igIntMetaField reference), `_pDLists`
   (igRawRefMetaField reference), `_bCompiling` (bool). */
void igPsx2UserUCodeExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0012FF10};
    static const char* names[] = {"_context", "_currentDListHandle", "_pDLists", "_bCompiling"};
    static igMetaField** slots[] = {&igPsx2UserUCodeExt_k_context, &igPsx2UserUCodeExt_k_currentDListHandle, &igPsx2UserUCodeExt_k_pDLists, &igPsx2UserUCodeExt_k_bCompiling};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 4);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    field->_metaObject = igIntMetaField::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    field->_metaObject = igRawRefMetaField::_Meta;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igPsx2ScissorExt (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2ScissorExt::instantiateVtable() {
    igPsx2ScissorExt* object = new (0) igPsx2ScissorExt;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2ScissorExt by handing its arkRegister to the meta system (0x15E780). */
void igPsx2ScissorExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2ScissorExt's meta object (base
   igScissorExt, instance size 0x2C; depends on igPsx2VisualContext). */
igObjectRef igPsx2ScissorExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igScissorExt::arkRegister,
                                     igScissorExt::getStaticMeta, getClassMeta, "igPsx2ScissorExt",
                                     0x2C, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igScissorExt's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igScissorExt::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2ScissorExt_k_context;
igMetaField* igPsx2ScissorExt_k_scissorEnable;
igMetaField* igPsx2ScissorExt_k_scissorOrgX;
igMetaField* igPsx2ScissorExt_k_scissorOrgY;
igMetaField* igPsx2ScissorExt_k_scissorWidth;
igMetaField* igPsx2ScissorExt_k_scissorHeight;

/* Adds igPsx2ScissorExt's own meta-fields after the inherited ones, in order: `_context`
   (igPsx2VisualContext reference), `_scissorEnable` (bool), `_scissorOrgX` (int), `_scissorOrgY`
   (int), `_scissorWidth` (int), `_scissorHeight` (int). */
void igPsx2ScissorExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0012FF10, func_001252B0, func_001252B0, func_001252B0, func_001252B0};
    static const char* names[] = {"_context", "_scissorEnable", "_scissorOrgX", "_scissorOrgY", "_scissorWidth", "_scissorHeight"};
    static igMetaField** slots[] = {&igPsx2ScissorExt_k_context, &igPsx2ScissorExt_k_scissorEnable, &igPsx2ScissorExt_k_scissorOrgX, &igPsx2ScissorExt_k_scissorOrgY, &igPsx2ScissorExt_k_scissorWidth, &igPsx2ScissorExt_k_scissorHeight};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x24, 0x28};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 6);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 4), 640);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 5), 448);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igPsx2PointSpriteExt (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2PointSpriteExt::instantiateVtable() {
    igPsx2PointSpriteExt* object = new (0) igPsx2PointSpriteExt;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2PointSpriteExt by handing its arkRegister to the meta system (0x15E780). */
void igPsx2PointSpriteExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2PointSpriteExt's meta object (base
   igPointSpriteExt, instance size 0x18C; depends on igPsx2VisualContext). */
igObjectRef igPsx2PointSpriteExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igPointSpriteExt::arkRegister,
                                     igPointSpriteExt::getStaticMeta, getClassMeta,
                                     "igPsx2PointSpriteExt", 0x18C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igPointSpriteExt's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igPointSpriteExt::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2PointSpriteExt_k_context;

/* Adds igPsx2PointSpriteExt's own meta-fields after the inherited ones, in order: `_context`
   (igPsx2VisualContext reference). */
void igPsx2PointSpriteExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_context"};
    static igMetaField** slots[] = {&igPsx2PointSpriteExt_k_context};
    static int offsets[] = {0x188};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igPsx2ParticleArray (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2ParticleArray::instantiateVtable() {
    igPsx2ParticleArray* object = new (0) igPsx2ParticleArray;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2ParticleArray by handing its arkRegister to the meta system (0x15E780). */
void igPsx2ParticleArray::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2ParticleArray's meta object (base
   igParticleArray, instance size 0x68). */
igObjectRef igPsx2ParticleArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_particle_array_ark_register, ig_particle_array_get_static_meta, getClassMeta,
                                     "igPsx2ParticleArray", 0x68, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* igParticleArray's getStaticMeta (other files call it by address). */
extern "C" igMetaObject* ig_particle_array_get_static_meta() {
    return igParticleArray::_Meta;
}

igMetaField* igPsx2ParticleArray_k_hardwareSupport;
igMetaField* igPsx2ParticleArray_k_currentEditIndex;
igMetaField* igPsx2ParticleArray_k_ps2ParticleFormat;
igMetaField* igPsx2ParticleArray_k_bSynchronize;
igMetaField* igPsx2ParticleArray_k_lSequence;

/* Adds igPsx2ParticleArray's own meta-fields after the inherited ones, in order:
   `_hardwareSupport` (bool), `_currentEditIndex` (unsigned int), `_ps2ParticleFormat` (raw
   pointer), `_bSynchronize` (bool), `_lSequence` (long). */
void igPsx2ParticleArray::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_00117A90, func_0011D500, func_0012FF10, (igMetaFieldFactory)igLongMetaField::instantiateFromPool};
    static const char* names[] = {"_hardwareSupport", "_currentEditIndex", "_ps2ParticleFormat", "_bSynchronize", "_lSequence"};
    static igMetaField** slots[] = {&igPsx2ParticleArray_k_hardwareSupport, &igPsx2ParticleArray_k_currentEditIndex, &igPsx2ParticleArray_k_ps2ParticleFormat, &igPsx2ParticleArray_k_bSynchronize, &igPsx2ParticleArray_k_lSequence};
    static int offsets[] = {0x50, 0x54, 0x58, 0x5C, 0x60};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 5);
    ig_meta_object_get_meta_field(meta, first)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 1)->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 2)->_persistent = false;
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 3), true);
    ig_meta_object_get_meta_field(meta, first + 4)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igParticleArray::getClassMeta;
}

static igMetaEnum* sBlendingFunctionAlphaPsx2MetaEnum;

/* getMetaEnum of BLENDING_FUNCTION_ALPHA_PSX2. */
extern "C" igMetaEnum* func_0019CA80() {
    static const char* names[] = {
        "IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE",
        "IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION",
        "IG_MULTITEXTURE_BLENDING_ALPHA_FIX",
    };
    static int values[] = {
        igPsx2MultiTextureExt::IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_BLENDING_ALPHA_FIX,
    };
    if (!sBlendingFunctionAlphaPsx2MetaEnum) {
        sBlendingFunctionAlphaPsx2MetaEnum = ig_meta_enum_create("BLENDING_FUNCTION_ALPHA_PSX2", names, values, 3);
    }
    return sBlendingFunctionAlphaPsx2MetaEnum;
}

static igMetaEnum* sBlendingFunctionColorPsx2MetaEnum;

/* getMetaEnum of BLENDING_FUNCTION_COLOR_PSX2. */
extern "C" igMetaEnum* func_0019CAE0() {
    static const char* names[] = {
        "IG_MULTITEXTURE_BLENDING_COLOR_SOURCE",
        "IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION",
        "IG_MULTITEXTURE_BLENDING_COLOR_ZERO",
    };
    static int values[] = {
        igPsx2MultiTextureExt::IG_MULTITEXTURE_BLENDING_COLOR_SOURCE,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
    };
    if (!sBlendingFunctionColorPsx2MetaEnum) {
        sBlendingFunctionColorPsx2MetaEnum = ig_meta_enum_create("BLENDING_FUNCTION_COLOR_PSX2", names, values, 3);
    }
    return sBlendingFunctionColorPsx2MetaEnum;
}

static igMetaEnum* sTextureFunctionPsx2MetaEnum;

/* getMetaEnum of TEXTURE_FUNCTION_PSX2. */
extern "C" igMetaEnum* func_0019CB40() {
    static const char* names[] = {
        "IG_MULTITEXTURE_FUNCTION_REPLACE",
        "IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA",
        "IG_MULTITEXTURE_FUNCTION_ADD",
        "IG_MULTITEXTURE_FUNCTION_SUBTRACT",
        "IG_MULTITEXTURE_FUNCTION_DESTINATION_MINUS_SOURCE",
        "IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_ADD_COLOR",
        "IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_SUBTRACT",
        "IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_DESTINATION_MINUS_SOURCE",
        "IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA",
        "IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_ADD_COLOR",
        "IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_SUBTRACT",
        "IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_DESTINATION_MINUS_SOURCE",
    };
    static int values[] = {
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_ADD,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_SUBTRACT,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_DESTINATION_MINUS_SOURCE,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_ADD_COLOR,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_SUBTRACT,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_DESTINATION_MINUS_SOURCE,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_ADD_COLOR,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_SUBTRACT,
        igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_DESTINATION_MINUS_SOURCE,
    };
    if (!sTextureFunctionPsx2MetaEnum) {
        sTextureFunctionPsx2MetaEnum = ig_meta_enum_create("TEXTURE_FUNCTION_PSX2", names, values, 12);
    }
    return sTextureFunctionPsx2MetaEnum;
}

/* Builds a throwaway igPsx2MultiTextureExt (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2MultiTextureExt::instantiateVtable() {
    igPsx2MultiTextureExt* object = new (0) igPsx2MultiTextureExt;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2MultiTextureExt by handing its arkRegister to the meta system (0x15E780). */
void igPsx2MultiTextureExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2MultiTextureExt's meta object (base
   igMultiTextureExt, instance size 0x34; depends on igPsx2VisualContext). */
igObjectRef igPsx2MultiTextureExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igMultiTextureExt::arkRegister,
                                     igMultiTextureExt::getStaticMeta, getClassMeta,
                                     "igPsx2MultiTextureExt", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igMultiTextureExt's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igMultiTextureExt::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2MultiTextureExt_k_context;
igMetaField* igPsx2MultiTextureExt_k_blendFunction;
igMetaField* igPsx2MultiTextureExt_k_blendingState;
igMetaField* igPsx2MultiTextureExt_k_blendA;
igMetaField* igPsx2MultiTextureExt_k_blendB;
igMetaField* igPsx2MultiTextureExt_k_blendC;
igMetaField* igPsx2MultiTextureExt_k_blendD;
igMetaField* igPsx2MultiTextureExt_k_blendFIX;

/* Adds igPsx2MultiTextureExt's own meta-fields after the inherited ones, in order: `_context`
   (igPsx2VisualContext reference), `_blendFunction` (enum), `_blendingState` (bool), `_blendA`
   (enum), `_blendB` (enum), `_blendC` (enum), `_blendD` (enum), `_blendFIX` (unsigned char). */
void igPsx2MultiTextureExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00128E30, func_0012FF10, func_00128E30, func_00128E30, func_00128E30, func_00128E30, (igMetaFieldFactory)igUnsignedCharMetaField::instantiateFromPool};
    static const char* names[] = {"_context", "_blendFunction", "_blendingState", "_blendA", "_blendB", "_blendC", "_blendD", "_blendFIX"};
    static igMetaField** slots[] = {&igPsx2MultiTextureExt_k_context, &igPsx2MultiTextureExt_k_blendFunction, &igPsx2MultiTextureExt_k_blendingState, &igPsx2MultiTextureExt_k_blendA, &igPsx2MultiTextureExt_k_blendB, &igPsx2MultiTextureExt_k_blendC, &igPsx2MultiTextureExt_k_blendD, &igPsx2MultiTextureExt_k_blendFIX};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    ig_meta_object_append_meta_fields(meta, factories, 8);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_0019CB40;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    static int defaultValue2 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_0019CAE0;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    static int defaultValue3 = 2;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_0019CAE0;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 5);
    static int defaultValue4 = 2;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue4);
    enumField->_getMetaEnumFunction = func_0019CA80;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 6);
    static int defaultValue5 = 1;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue5);
    enumField->_getMetaEnumFunction = func_0019CAE0;
    func_0016DD70(ig_meta_object_get_meta_field(meta, first + 7), 128);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igPsx2IndexArray (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2IndexArray::instantiateVtable() {
    igPsx2IndexArray* object = new (0) igPsx2IndexArray;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2IndexArray by handing its arkRegister to the meta system (0x15E780). */
void igPsx2IndexArray::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2IndexArray's meta object (base
   igIndexArray, instance size 0x1C). */
igObjectRef igPsx2IndexArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igIndexArray::arkRegister,
                                     igIndexArray::getStaticMeta, getClassMeta, "igPsx2IndexArray",
                                     0x1C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igIndexArray's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igIndexArray::getStaticMeta() {
    return _Meta;
}

void igPsx2IndexArray::arkRegisterFields() {
    _Meta->_writeProxy = igIndexArray::getClassMeta;
}

/* Builds a throwaway igPsx2ImageConvert (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2ImageConvert::instantiateVtable() {
    igPsx2ImageConvert* object = new (0) igPsx2ImageConvert;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2ImageConvert by handing its arkRegister to the meta system (0x15E780). */
void igPsx2ImageConvert::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2ImageConvert's meta object (base
   igImageConvert, instance size 0x8). */
igObjectRef igPsx2ImageConvert::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igImageConvert::arkRegister,
                                     igImageConvert::getStaticMeta, getClassMeta,
                                     "igPsx2ImageConvert", 0x8, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igImageConvert's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igImageConvert::getStaticMeta() {
    return _Meta;
}

void igPsx2ImageConvert::arkRegisterFields() {
    _Meta->_writeProxy = igImageConvert::getClassMeta;
}

/* Builds a throwaway igPsx2Image (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igPsx2Image::instantiateVtable() {
    igPsx2Image* object = new (0) igPsx2Image;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2Image by handing its arkRegister to the meta system (0x15E780). */
void igPsx2Image::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2Image's meta object (base
   igMemoryImage, instance size 0x5C). */
igObjectRef igPsx2Image::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryImage::arkRegister,
                                     igMemoryImage::getStaticMeta, getClassMeta, "igPsx2Image",
                                     0x5C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igMemoryImage's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igMemoryImage::getStaticMeta() {
    return _Meta;
}

void igPsx2Image::arkRegisterFields() {
    _Meta->_writeProxy = igImage::getClassMeta;
}

/* Builds a throwaway igPsx2DisableExt (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2DisableExt::instantiateVtable() {
    igPsx2DisableExt* object = new (0) igPsx2DisableExt;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2DisableExt by handing its arkRegister to the meta system (0x15E780). */
void igPsx2DisableExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2DisableExt's meta object (base
   igDisableExt, instance size 0x18; depends on igPsx2VisualContext). */
igObjectRef igPsx2DisableExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igDisableExt::arkRegister,
                                     igDisableExt::getStaticMeta, getClassMeta, "igPsx2DisableExt",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igDisableExt's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igDisableExt::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2DisableExt_k_context;

/* Adds igPsx2DisableExt's own meta-fields after the inherited ones, in order: `_context`
   (igPsx2VisualContext reference). */
void igPsx2DisableExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_context"};
    static igMetaField** slots[] = {&igPsx2DisableExt_k_context};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igPsx2DecalExt (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2DecalExt::instantiateVtable() {
    igPsx2DecalExt* object = new (0) igPsx2DecalExt;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2DecalExt by handing its arkRegister to the meta system (0x15E780). */
void igPsx2DecalExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2DecalExt's meta object (base
   igDecalExt, instance size 0x20; depends on igPsx2VisualContext). */
igObjectRef igPsx2DecalExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igDecalExt::arkRegister,
                                     igDecalExt::getStaticMeta, getClassMeta, "igPsx2DecalExt",
                                     0x20, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igDecalExt's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igDecalExt::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2DecalExt_k_context;
igMetaField* igPsx2DecalExt_k_offsetUnits;

/* Adds igPsx2DecalExt's own meta-fields after the inherited ones, in order: `_context`
   (igPsx2VisualContext reference), `_offsetUnits` (unsigned int). */
void igPsx2DecalExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00117A90};
    static const char* names[] = {"_context", "_offsetUnits"};
    static igMetaField** slots[] = {&igPsx2DecalExt_k_context, &igPsx2DecalExt_k_offsetUnits};
    static int offsets[] = {0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    func_0016DF50(ig_meta_object_get_meta_field(meta, first + 1), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igPsx2Clut (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igPsx2Clut::instantiateVtable() {
    igPsx2Clut* object = new (0) igPsx2Clut;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2Clut by handing its arkRegister to the meta system (0x15E780). */
void igPsx2Clut::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2Clut's meta object (base igClut,
   instance size 0x28). */
igObjectRef igPsx2Clut::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igClut::arkRegister, igClut::getStaticMeta,
                                     getClassMeta, "igPsx2Clut", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igClut's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igClut::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2Clut_k_id;
igMetaField* igPsx2Clut_k_refCount;

/* Adds igPsx2Clut's own meta-fields after the inherited ones, in order: `_id` (int), `_refCount`
   (int). */
void igPsx2Clut::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0};
    static const char* names[] = {"_id", "_refCount"};
    static igMetaField** slots[] = {&igPsx2Clut_k_id, &igPsx2Clut_k_refCount};
    static int offsets[] = {0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = ig_meta_object_get_meta_field(meta, first);
    ig_int_meta_field_set_default_value(field, -1);
    field->_persistent = false;
    ig_meta_object_get_meta_field(meta, first + 1)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igClut::getClassMeta;
}

/* Builds a throwaway igPsx2BlendEquationExt (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2BlendEquationExt::instantiateVtable() {
    igPsx2BlendEquationExt* object = new (0) igPsx2BlendEquationExt;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2BlendEquationExt by handing its arkRegister to the meta system (0x15E780). */
void igPsx2BlendEquationExt::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2BlendEquationExt's meta object
   (base igBlendEquationExt, instance size 0x1C; depends on igPsx2VisualContext). */
igObjectRef igPsx2BlendEquationExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igBlendEquationExt::arkRegister,
                                     igBlendEquationExt::getStaticMeta, getClassMeta,
                                     "igPsx2BlendEquationExt", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igBlendEquationExt's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igBlendEquationExt::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2BlendEquationExt_k_context;

/* Adds igPsx2BlendEquationExt's own meta-fields after the inherited ones, in order: `_context`
   (igPsx2VisualContext reference). */
void igPsx2BlendEquationExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_context"};
    static igMetaField** slots[] = {&igPsx2BlendEquationExt_k_context};
    static int offsets[] = {0x18};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Writes the 27 capabilities into the driver database: for each id in D_003F2E40 it reads the
   value (slot 0x54), prints it with the format D_004346F8 and stores the text under the
   capability's name from D_003F2EB0 (func_0013C940, section 8). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc58__19igCapabilityManagerFP16igDriverDatabase);

extern "C" int func_0019E490(int format, int count, int* size, int* stride);
extern "C" void func_0019E750(igClut* clut, unsigned int count);

/* Sets the palette up for count entries of format: allocates the entries (128-byte aligned) and
   copies data in, or zeroes them when data is NULL. When data already is the palette's own
   buffer in the same format it only resizes it (func_0019E750). Returns true. */
bool igClut::vfunc5C(int format, unsigned int count, void* data) {
    if (data != NULL && _pData == data && format == _fmt && format != -1) {
        func_0019E750(this, count);
        return true;
    }
    if (_pData != NULL) {
        func_00160D80(this, _pData);
    }
    _fmt = format;
    _numEntries = count;
    int size;
    int stride;
    func_0019E490(format, count, &size, &stride);
    _clutSize = size;
    _stride = stride;
    _pData = (unsigned char*)func_00160BE0(this, _clutSize, 0x80);
    if (data != NULL) {
        memcpy(_pData, data, _clutSize);
        return true;
    }
    memset(_pData, 0, _clutSize);
    return true;
}

/* Sets the palette up through slot 0x5C, then halves its alpha for the GS (func_0019E650).
   Returns slot 0x5C's result. */
bool igClut::vfunc58(int format, unsigned int count, void* data) {
    bool result = vfunc5C(format, count, data);
    func_0019E650(this);
    return result;
}

/* Doubles every entry's alpha of an RGBA_8888_32 palette, back from the GS's 0-0x80 range to
   0-0xFF. True for RGBA_8888_32, false for formats other than RGB_888_24 (which has no alpha). */
extern "C" bool func_0019E3E0(igClut* clut) {
    unsigned int i;
    unsigned char* data;
    bool result = false;
    if (clut->_fmt == 7) {
        data = clut->_pData;
        for (i = 0; i < clut->_numEntries; i++) {
            unsigned int alpha = data[3];
            data[3] = (alpha & 0x80) ? ~(unsigned char)alpha << 1 : alpha << 1;
            data += 4;
        }
        result = true;
    } else if (clut->_fmt != 5) {
        return false;
    }
    return result;
}

/* Undoes the GS alpha scaling (func_0019E3E0) when the palette has it and clears _isAlphaScaled;
   true when there was nothing to undo. */
extern "C" bool func_0019E450(igClut* clut) {
    if (clut->_isAlphaScaled) {
        bool result = func_0019E3E0(clut);
        clut->_isAlphaScaled = false;
        return result;
    }
    return true;
}

/* Bytes per entry (stride) and total size of a palette of count entries in format; both -2 for
   an unknown format. Returns the size. */
extern "C" int func_0019E490(int format, int count, int* size, int* stride) {
    switch (format) {
    case 0:
        *stride = 1;
        break;
    case 1:
        *stride = 1;
        break;
    case 2:
        *stride = 1;
        break;
    case 3:
        *stride = 2;
        break;
    case 4:
        *stride = 1;
        break;
    case 5:
        *stride = 3;
        break;
    case 6:
        *stride = 1;
        break;
    case 7:
        *stride = 4;
        break;
    case 8:
        *stride = 2;
        break;
    case 0x10000:
        *stride = 1;
        break;
    case 0x10001:
        *stride = 1;
        break;
    default:
        *size = -2;
        *stride = -2;
        return *size;
    }
    *size = count * *stride;
    return *size;
}

/* Copies src's palette settings into clut, and its entries too when copyData is set. */
extern "C" void func_0019E5A0(igClut* clut, igClut* src, bool copyData) {
    if (clut != src) {
        if (clut->_pData != NULL) {
            func_00160D80(clut, clut->_pData);
            clut->_pData = NULL;
        }
        clut->_fmt = src->_fmt;
        clut->_numEntries = src->_numEntries;
        clut->_stride = src->_stride;
        clut->_clutSize = src->_clutSize;
        clut->_isAlphaScaled = src->_isAlphaScaled;
        if (copyData) {
            clut->_pData = (unsigned char*)func_00160BE0(clut, clut->_clutSize, 0x80);
            memcpy(clut->_pData, src->_pData, clut->_clutSize);
        }
    }
}

/* Scales the palette's alpha for the GS (func_0019E6A0) unless it already is, and sets
   _isAlphaScaled; true when it already was. */
extern "C" bool func_0019E650(igClut* clut) {
    if (!clut->_isAlphaScaled) {
        bool result = func_0019E6A0(clut);
        clut->_isAlphaScaled = true;
        return result;
    }
    return true;
}

/* Halves every entry's alpha of an RGBA_8888_32 palette, rounding up, so 0xFF becomes the GS's
   full 0x80. True for RGBA_8888_32, false for formats other than RGB_888_24. */
extern "C" bool func_0019E6A0(igClut* clut) {
    unsigned int i;
    unsigned char* data;
    bool result = false;
    if (clut->_fmt == 7) {
        data = clut->_pData;
        for (i = 0; i < clut->_numEntries; i++) {
            int alpha = data[3];
            data[3] = (alpha >> 1) + (alpha & 1);
            data += 4;
        }
        result = true;
    } else if (clut->_fmt != 5) {
        return false;
    }
    return result;
}

/* Frees the palette entries. */
void igClut::destruct() {
    if (_pData) {
        func_00160D80(this, _pData);
        _pData = NULL;
    }
}

/* Resizes the palette to count entries (reallocating the buffer), keeping its format and stride. */
extern "C" void func_0019E750(igClut* clut, unsigned int count) {
    if (count != clut->_numEntries) {
        clut->_pData = (unsigned char*)func_00160CD0(clut, clut->_pData, count * clut->_stride, 0x80);
        clut->_numEntries = count;
        clut->_clutSize = count * clut->_stride;
    }
}

/* Loads the palette from a file named name when its extension is ".act" or ".ACT"
   (func_0019E840); false for any other file. */
bool igClut::load(const char* name) {
    const char* extension = func_001A4290(name);
    if (extension && (!strcmp(extension, D_00434700) || !strcmp(extension, D_00434708))) {
        return func_0019E840(this, name);
    }
    return false;
}

extern const char D_00434710[];

/* Reads an Adobe colour table (.act): 256 RGB triples, each stored as an RGBA_8888_32 entry with
   alpha 0xFF. False when the file does not open. */
extern "C" bool func_0019E840(igClut* clut, const char* name) {
    igRef<igFile> file = igFile::instantiateFromPool(NULL);
    igRef<igFile>::release(file);
    if (clut->_pData) {
        func_00160D80(clut, clut->_pData);
    }
    clut->_pData = NULL;
    if (!file->open(name, D_00434710)) {
        return false;
    }
    clut->_pData = (unsigned char*)func_00160BE0(clut, 0x400, 0x80);
    unsigned int i = 0;
    unsigned char* entry = clut->_pData;
    for (; i < 0x100; i++) {
        file->read(entry, 1, 3);
        entry[3] = 0xFF;
        entry += 4;
    }
    if (i < 0x100) {
        memset(entry, 0, (0x100 - i) * 4);
    }
    clut->_clutSize = 0x400;
    clut->_stride = 4;
    clut->_numEntries = 0x100;
    clut->_fmt = 7;
    file->fclose();
    return true;
}

extern "C" bool func_0019EAE0(igExternalImageEntry* entry, igImage* image);

/* Loads the entry's image: makes an igImage in the entry's pool, reads the file into it
   (func_0019EAE0) and keeps it as the entry's object; false when the file cannot be read. */
bool igExternalImageEntry::resolveFromFile(void* load) {
    igImage* image = igImage::instantiateFromPool(func_00160E30(this));
    if (!func_0019EAE0(this, image)) {
        igRef<igImage>::release(image);
        return false;
    }
    setRef(image);
    igRef<igImage>::release(image);
    return true;
}

extern "C" char D_00434718[]; /* "/" */

/* Loads the entry's image file into image (slot 0x7C) by its name, and when that fails by the
   external file path, "/" and the name; returns false when both fail. */
extern "C" bool func_0019EAE0(igExternalImageEntry* entry, igImage* image) {
    if (!image->load(entry->_entryName._string)) {
        const char* name = entry->_entryName._string;
        char* path = (char*)func_00160BA0(entry, strlen(entry->_externalFilePath._string) + strlen(D_00434718) + strlen(name) + 1);
        strcpy(path, entry->_externalFilePath._string);
        strcat(path, D_00434718);
        strcat(path, entry->_entryName._string);
        if (!image->load(path)) {
            func_00160D80(entry, path);
            return false;
        }
        func_00160D80(entry, path);
    }
    return true;
}

/* Runs igExternalDirEntry's slot 0x28, then sets the directory name to D_0042B1F0. */
void igExternalImageEntry::construct() {
    igExternalDirEntry::construct();
    ig_external_dir_entry_set_directory_name(this, D_0042B1F0);
}

/* Reports every capability as 1. */
int igGenericCapabilityManager::getCapability(int capability) {
    return 1;
}

/* Meta type of state field index: built-in fields 0-39 are igVec4f, 40-46 igMatrix44f, and an
   index from 47 up is a custom field, whose own meta field's meta is returned. NULL past the end
   or for an empty custom slot. */
igMetaObject* igVisualContext::vfunc410(int index) {
    if ((unsigned int)index < 47) {
        switch (index) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
        case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
            return igVec4fMetaField::_Meta;
        case 40: case 41: case 42: case 43: case 44: case 45: case 46:
            return igMatrix44fMetaField::_Meta;
        }
        return NULL;
    }
    igCustomStateFieldList* list = _customFields;
    if (index < list->_count + 47) {
        index -= 47;
        igRef<igCustomStateField> field(((igCustomStateField**)list->_data)[index]);
        if (!field) {
            return NULL;
        }
        return field->_stateField->getMeta();
    }
    return NULL;
}

extern "C" igMemoryPool* func_00159600(int index);
extern "C" void func_0016ACE0(igStringObj* string, const char* value);
extern "C" void func_0016AEE0(igStringObj* string);
extern "C" void func_0016B2D0(igStringObj* string, int index, int count);
extern "C" const char* D_003F0408;

/* A state name's key for vfunc41C/42C/430: the name with func_0016AEE0 applied and every '_'
   removed, as a counted string. */
extern "C" igStringRef func_0019ED80(const char* name) {
    igRef<igStringObj> key(igStringObj::instantiateFromPool(func_00159600(4)), igTakeOver);
    func_0016ACE0(key, name);
    func_0016AEE0(key);
    for (int i = key->_length - 1; i >= 0; i--) {
        if (key->_buffer[i] == '_') {
            func_0016B2D0(key, i, 1);
        }
    }
    const char* string = key->_buffer;
    if (!string) {
        string = D_003F0408;
    }
    return igStringRef(string);
}

#ifdef NON_MATCHING
extern "C" void func_0016AD80(igStringObj* string, const char* text, int position, int length);
extern "C" char D_00434930[]; /* "light." */

/* Makes a custom state collection of the count objects under the key of name ("light." keys
   set flag 1), puts it in the first free slot of _customStates (or appends it), then adds one
   custom state field per igVec4f or igMatrix44f meta field of objects[0], named
   "<key>.<field key>". Returns the collection's index (271 diff from the first
   find(NULL) on: the target reads the list before it stores the null and the count before
   it loads it, hard-functions row). */
int igVisualContext::vfunc41C(igObject** objects, unsigned int count, const char* name) {
    igStringRef key = func_0019ED80(name);
    igRef<igCustomStateCollection> collection(igCustomStateCollection::instantiateFromPool(func_00160E30(this)), igTakeOver);
    collection->setName(key.getString());
    const char* keyName = key._string;
    if (strstr(keyName, D_00434930) == keyName) {
        collection->_flags = 1;
    }
    for (unsigned int i = 0; i < count; i++) {
        collection->append(objects[i]);
    }
    int index = _customStates->find((igCustomStateCollection*)NULL);
    if (index < 0) {
        index = _customStates->_count;
        _customStates->append(collection);
    } else {
        _customStates->setObject(index, collection);
    }
    for (int f = 0; f < ig_meta_object_get_meta_field_count(objects[0]->getMeta()); f++) {
        igMetaField* field = ig_meta_object_get_meta_field(objects[0]->getMeta(), f);
        if (igVec4fMetaField::_Meta == field->getMeta() || igMatrix44fMetaField::_Meta == field->getMeta()) {
            igRef<igCustomStateField> state(igCustomStateField::instantiateFromPool(func_00160E30(this)), igTakeOver);
            state->_stateCollectionHandle = index;
            state->_stateField = field;
            igRef<igStringObj> stateName(igStringObj::instantiateFromPool(func_00160E30(this)), igTakeOver);
            func_0016ACE0(stateName, key._string);
            char dot = '.';
            func_0016AD80(stateName, &dot, stateName->_length, 1);
            {
                igStringRef fieldKey = func_0019ED80(field->_fieldName._string);
                func_0016AD80(stateName, fieldKey._string, stateName->_length, strlen(fieldKey._string));
            }
            ig_named_object_set_name(state, stateName->_buffer == NULL ? D_003F0408 : stateName->_buffer);
            int slot = _customFields->find((igCustomStateField*)NULL);
            if (slot < 0) {
                _customFields->append(state);
            } else {
                _customFields->setObject(slot, state);
            }
        }
    }
    return index;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc41C__15igVisualContextFPP8igObjectUiPCc);
#endif

/* Returns state stateIndex of custom state collection collectionIndex, or NULL when either index
   is out of range or its slot is empty. */
#ifdef NON_MATCHING
igCustomState* igVisualContext::vfunc420(int collectionIndex, unsigned int stateIndex) {
    igCustomStateCollectionList* list = _customStates;
    if (collectionIndex < list->_count) {
        igCustomStateCollection* collection = ((igCustomStateCollection**)list->_data)[collectionIndex];
        if (collection != NULL) {
            if (stateIndex < (unsigned int)collection->_count) {
                igCustomState* state = ((igCustomState**)collection->_data)[stateIndex];
                if (state != NULL) {
                    return state;
                }
            }
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc420__15igVisualContextFiUi);
#endif

/* Removes custom state collection index: clears every custom field bound to it, then its own
   slot. Fails (D_0042B278) when the slot is out of range or already empty. */
igResult igVisualContext::vfunc424(int index) {
    igCustomStateCollectionList* states = _customStates;
    if (index >= states->_count || ((igObject**)states->_data)[index] == NULL) {
        return D_0042B278;
    }
    for (int i = 0; i < _customFields->_count; i++) {
        igCustomStateField* field = ((igCustomStateField**)_customFields->_data)[i];
        if (field && index == field->_stateCollectionHandle) {
            _customFields->setObject(i, NULL);
        }
    }
    _customStates->setObject(index, NULL);
    return D_0042B270;
}

/* Empties the custom field and custom state lists, releasing their entries. */
void igVisualContext::vfunc428() {
    igObjectList* list = _customFields;
    int count = list->_count;
    int i;
    for (i = 0; i < count; i++) {
        igObject* object = ((igObject**)list->_data)[i];
        if (object) {
            igObjectRef::release(object);
        }
    }
    count = list->_count;
    for (i = 0; i < count; i++) {
        ((igObject**)list->_data)[i] = NULL;
    }
    list->_count = 0;
    list = _customStates;
    count = list->_count;
    for (i = 0; i < count; i++) {
        igObject* object = ((igObject**)list->_data)[i];
        if (object) {
            igObjectRef::release(object);
        }
    }
    count = list->_count;
    for (i = 0; i < count; i++) {
        ((igObject**)list->_data)[i] = NULL;
    }
    list->_count = 0;
}

/* Index of the custom state collection named name (by its pooled key), -1 if none. The loop
   sits inside a count test: the target checks the count with blez before its jump to the loop
   condition. */
int igVisualContext::vfunc42C(const char* name) {
    igStringRef key = func_0019ED80(name);
    if (_customStates->_count > 0) {
        for (int i = 0; i < _customStates->_count; i++) {
            igRef<igCustomStateCollection> collection(((igCustomStateCollection**)_customStates->_data)[i]);
            if (!collection) {
                continue;
            }
            if (collection->_name._string == key._string) {
                return i;
            }
        }
    }
    return -1;
}

/* The built-in field names (47 entries, name and index), checked after the custom fields. */
struct igVisualContextFieldName {
    const char* name;
    int index;
};
extern "C" igVisualContextFieldName D_003F2F20[47];
extern "C" char D_0042F108[];

/* State field index of name (compared by its key from func_0019ED80): a custom field gives its
   list index plus 47, else the built-in name table D_003F2F20 gives its index; -1 when neither
   has it. */
int igVisualContext::vfunc430(const char* name) {
    igStringRef key = func_0019ED80(name);
    int i;
    if (_customFields->_count > 0) {
        for (i = 0; i < _customFields->_count; i++) {
            igRef<igCustomStateField> field(((igCustomStateField**)_customFields->_data)[i]);
            if (field) {
                if ((field->_name._string ? field->_name._string : D_0042F108) == key._string) {
                    return i + 47;
                }
            }
        }
    }
    for (i = 0; i < 47; i++) {
        if (strcmp(D_003F2F20[i].name, key._string) == 0) {
            return D_003F2F20[i].index;
        }
    }
    return -1;
}

/* Returns -1 in the base class. */
int igVisualContext::vfunc414() {
    return -1;
}

/* Returns -1 in the base class. */
int igVisualContext::vfunc418() {
    return -1;
}

/* Custom state collection that state field field belongs to; -1 for the built-in fields (below
   47). */
int igVisualContext::vfunc434(int field) {
    if (field >= 47) {
        return ((igCustomStateField**)_customFields->_data)[field - 47]->_stateCollectionHandle;
    }
    return -1;
}

/* Registers igImage's pixel buffer field with the memory pool name "ImageData", so image pixels
   are counted under that name. */
extern "C" void func_0019FBC0() {
    func_001681D0(D_00470910, D_00434ED0, 0x80);
    func_0015B730(igImage_k_pImage, D_00434ED0);
}

/* Sets the image's name string (_pNameString), taking a reference to the new string and
   releasing the old one. */
extern "C" void func_0019FC00(igImage* image, const igStringRef& name) {
    if (name._string) {
        int* header = (int*)name._string - 2;
        header[1]++;
    }
    if (image->_pNameString._string) {
        int* header = (int*)image->_pNameString._string - 2;
        if (--header[1] == 0) {
            func_0016BEE0((void*)header[0], header);
        }
    }
    image->_pNameString._string = name._string;
}

/* Copies other's description into the image: size, depth, order, format, name, row bytes and
   channel bits. When flag is set the pixels and CLUT are copied too; with other == this, flag
   makes borrowed pixels a local copy. */
void igImage::copy(igImage* other, bool flag) {
    if (other == this) {
        if (!_localImage && flag && _pImage) {
            unsigned char* data = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
            memcpy(data, _pImage, _imageSize);
            _localImage = true;
            _pImage = data;
        }
        return;
    }
    _px = other->_px;
    _py = other->_py;
    _pz = other->_pz;
    _ps = other->_ps;
    _order = other->_order;
    _pfmt = other->_pfmt;
    _compressed = other->_compressed;
    func_0019FC00(this, igStringRef(other->_pNameString._string));
    _imageSize = other->_imageSize;
    _bytesPerRow = other->_bytesPerRow;
    _bitsInt = other->_bitsInt;
    _bitsRed = other->_bitsRed;
    _bitsGrn = other->_bitsGrn;
    _bitsBlu = other->_bitsBlu;
    _bitsAlpha = other->_bitsAlpha;
    _bitsIdx = other->_bitsIdx;
    _bitsDepth = other->_bitsDepth;
    if (_pImage && _localImage) {
        ig_free_block(_pImage);
    }
    _pImage = NULL;
    if (_pClut._ptr) {
        _pClut = NULL;
    }
    if (flag) {
        if (other->_pImage) {
            _pImage = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
            _localImage = true;
            memcpy(_pImage, other->_pImage, _imageSize);
        }
        if (other->_pClut) {
            _pClut.instantiate(func_00160E30(this));
            func_0019E5A0(_pClut, other->_pClut, true);
        }
    }
}

extern "C" bool func_001A0950(igImage* image, int format, igImage* source);
extern "C" int func_001A4150(int format);

/* Makes the image a width by height copy of source's region at x, y (with its CLUT). A source
   whose pixels are not whole bytes is converted to a byte format first and the copy converted
   back to it after. */
void igImage::copyRegion(igImage* source, int x, int y, int width, int height) {
    igRef<igImage> temp;
    igRef<igImageConvert> convert(igImageConvert::instantiateFromPool(func_00160E30(this)), igTakeOver);
    int bits = source->_bitsRed + source->_bitsGrn + source->_bitsBlu + source->_bitsAlpha + source->_bitsIdx + source->_bitsInt + source->_bitsDepth;
    if (bits & 7) {
        temp.instantiate(func_00160E30(this));
        bool ok = func_001A0950(temp, func_001A4150(source->_pfmt), source);
        if (!ok) {
            return;
        }
        copy(temp, false);
    } else {
        copy(source, false);
    }
    igImage* src = source;
    if (temp) {
        src = temp;
    }
    _px = width;
    _py = height;
    int imageSize;
    int bytesPerRow;
    unsigned int depth;
    func_001A27B0(this, _pfmt, _px, _py, &imageSize, &depth, &bytesPerRow);
    _imageSize = imageSize;
    _pz = depth;
    _bytesPerRow = bytesPerRow;
    _pImage = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
    _localImage = true;
    int srcBits = src->_bitsRed + src->_bitsGrn + src->_bitsBlu + src->_bitsAlpha + src->_bitsIdx + src->_bitsInt + src->_bitsDepth;
    unsigned char* dst = _pImage;
    unsigned char* row = src->_pImage + y * src->_bytesPerRow + x * (srcBits >> 3);
    for (int i = 0; i < height; i++) {
        memcpy(dst, row, _bytesPerRow);
        row += src->_bytesPerRow;
        dst += _bytesPerRow;
    }
    if (source->_pClut) {
        _pClut.instantiate(func_00160E30(this));
        func_0019E5A0(_pClut, source->_pClut, true);
    }
    int sourceBits = source->_bitsRed + source->_bitsGrn + source->_bitsBlu + source->_bitsAlpha + source->_bitsIdx + source->_bitsInt + source->_bitsDepth;
    if (sourceBits & 7) {
        func_001A0950(this, source->_pfmt, this);
    }
}

/* Nearest source index for a resample: value times scale, rounded, clamped below limit. */
int func_001A0310(int value, int limit, float scale) {
    int result = (int)(0.5f + value * scale);
    if (result >= limit) {
        result = limit - 1;
    }
    return result;
}

/* Sets the image's CLUT reference. */
extern "C" void ig_image_set_clut(igImage* image, igClut* clut) {
    image->_pClut = clut;
}

extern "C" bool func_001A3400(int format);
extern "C" int func_001A4150(int format);

/* Resamples source to width by height into the image by nearest-neighbour (func_001A0310),
   unpacking each row to a byte format first when source's pixels are packed, and copies source's
   CLUT for a CLUT format. */
void igImage::resample(int width, int height, igImage* source) {
    int srcBytesPerRow;
    unsigned int srcDepth;
    unsigned char* srcImage;
    igImageConvertFunc toFunc;
    igImageConvertFunc fromFunc;
    unsigned char* image;
    int y;
    unsigned char* dstLine;
    unsigned int srcWidth;
    unsigned int srcHeight;
    unsigned char* srcRow;
    igRef<igImageConvert> convert(igImageConvert::instantiateFromPool(func_00160E30(this)), igTakeOver);
    if (!source) {
        source = this;
    } else {
        copy(source, false);
    }
    IG_GFX_TEXTURE_FORMAT format = source->_pfmt;
    srcRow = NULL;
    toFunc = NULL;
    srcBytesPerRow = source->_bytesPerRow;
    fromFunc = NULL;
    srcWidth = source->_px;
    srcHeight = source->_py;
    srcDepth = source->_pz;
    unsigned int order = source->_order;
    srcImage = source->_pImage;
    int imageSize = source->_imageSize;
    unsigned int depth = srcDepth;
    int bytesPerRow = srcBytesPerRow;
    unsigned char* dstRow = NULL;
    if (func_001A3400(source->_pfmt)) {
        int rowFormat = func_001A4150(format);
        int dstBytesPerRow;
        int dstImageSize;
        func_001A27B0(this, (IG_GFX_TEXTURE_FORMAT)rowFormat, srcWidth, srcHeight, &imageSize, &depth, &bytesPerRow);
        srcRow = (unsigned char*)func_00160BE0(this, bytesPerRow, 0x80);
        toFunc = convert->getConverter(order, format, true);
        fromFunc = convert->getConverter(order, format, false);
        func_001A27B0(this, (IG_GFX_TEXTURE_FORMAT)rowFormat, width, height, &dstImageSize, &depth, &dstBytesPerRow);
        dstRow = (unsigned char*)func_00160BE0(this, dstBytesPerRow, 0x80);
    }
    float scaleX = (float)srcWidth / (float)width;
    float scaleY = (float)srcHeight / (float)height;
    _px = width;
    _py = height;
    int newImageSize;
    int newBytesPerRow;
    unsigned int newDepth;
    func_001A27B0(this, format, _px, _py, &newImageSize, &newDepth, &newBytesPerRow);
    _imageSize = newImageSize;
    _pz = newDepth;
    _bytesPerRow = newBytesPerRow;
    image = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
    dstLine = image;
    for (y = 0; y < height; y++) {
        int sy = func_001A0310(y, srcHeight, scaleY);
        if (toFunc) {
            toFunc(srcRow, srcImage + sy * srcBytesPerRow, srcWidth, NULL);
        } else {
            dstRow = dstLine;
            srcRow = srcImage + sy * srcBytesPerRow;
        }
        for (int x = 0; x < width; x++) {
            int sx = func_001A0310(x, srcWidth, scaleX);
            memcpy(dstRow + x * srcDepth, srcRow + sx * srcDepth, srcDepth);
        }
        if (fromFunc) {
            fromFunc(dstLine, dstRow, width, NULL);
        }
        dstLine += _bytesPerRow;
    }
    if (func_001A3400(source->_pfmt)) {
        func_00160D80(this, dstRow);
        func_00160D80(this, srcRow);
    }
    if (_pImage && _localImage) {
        ig_free_block(_pImage);
    }
    _pImage = image;
    _localImage = true;
    if (func_001A33F0(source->_pfmt) && source != this && source->_pClut) {
        igRef<igClut> clut(igClut::instantiateFromPool(func_00160E30(this)), igTakeOver);
        func_0019E5A0(clut, source->_pClut, true);
        ig_image_set_clut(this, clut);
    }
}

/* Whether the image can be converted to format: true for its own format, else the converter's
   slot 0x58 decides, and CLUT_INDEX8 to CLUT_INDEX4 also needs a CLUT of at most 16 entries. */
extern "C" bool func_001A0890(igImage* image, IG_GFX_TEXTURE_FORMAT format, igRef<igImageConvert> converter) {
    bool ok = false;
    if (format == image->_pfmt) {
        return true;
    }
    if (converter->getConverter(image->_order, image->_pfmt, format, image->_px, image->_py)) {
        ok = true;
        if (image->_pfmt == IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8 && format == IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4) {
            if (!image->_pClut) {
                ok = false;
            } else if ((int)image->_pClut->_numEntries > 16) {
                ok = false;
            }
        }
    }
    return ok;
}

#ifdef NON_MATCHING
extern "C" igStringRef func_0015BE60(igMetaEnum* metaEnum, int value);
extern "C" void func_001A3C90(igImage* image, unsigned char* dst);

/* Converts source (image itself when NULL) to format into image: the converter's per-row or
   whole-image function, a copied CLUT for paletted formats, then a swizzle for the PS2 formats.
   57 diffs, s-register colouring only (row). */
extern "C" bool func_001A0950(igImage* image, int format, igImage* source) {
    igRef<igImageConvert> convert(igImageConvert::instantiateFromPool(func_00160E30(image)), igTakeOver);
    if (!source) {
        source = image;
    }
    IG_GFX_TEXTURE_FORMAT oldFormat = source->_pfmt;
    if (oldFormat == format) {
        image->copy(source, true);
        return true;
    }
    igMetaEnum* formats = func_00191750();
    igStringRef fromName = func_0015BE60(formats, source->_pfmt);
    igStringRef toName = func_0015BE60(formats, format);
    if (!func_001A0890(source, (IG_GFX_TEXTURE_FORMAT)format, convert)) {
        return false;
    }
    bool done = image->vfuncA0((IG_GFX_TEXTURE_FORMAT)format, source);
    if (done) {
        return done;
    }
    igImageConvertFunc func = convert->getConverter(source->_order, source->_pfmt, (IG_GFX_TEXTURE_FORMAT)format, image->_px, image->_py);
    if (source != image) {
        if (image->_pImage && image->_localImage) {
            ig_free_block(image->_pImage);
        }
        image->_pImage = NULL;
        if (image->_pClut._ptr) {
            image->_pClut = NULL;
        }
    }
    int srcBytesPerRow = source->_bytesPerRow;
    image->_px = source->_px;
    image->_py = source->_py;
    image->_order = source->_order;
    image->_pfmt = (IG_GFX_TEXTURE_FORMAT)format;
    int imageSize;
    int bytesPerRow;
    unsigned int depth;
    func_001A27B0(image, (IG_GFX_TEXTURE_FORMAT)format, image->_px, image->_py, &imageSize, &depth, &bytesPerRow);
    image->_imageSize = imageSize;
    image->_pz = depth;
    image->_bytesPerRow = bytesPerRow;
    unsigned int bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth;
    func_001A2F10((IG_GFX_TEXTURE_FORMAT)format, &bitsInt, &bitsIdx, &bitsRed, &bitsGrn, &bitsBlu, &bitsAlpha, &bitsDepth);
    image->_bitsInt = bitsInt;
    image->_bitsIdx = bitsIdx;
    image->_bitsRed = bitsRed;
    image->_bitsGrn = bitsGrn;
    image->_bitsBlu = bitsBlu;
    image->_bitsAlpha = bitsAlpha;
    image->_bitsDepth = bitsDepth;
    igClut* clut = NULL;
    unsigned char* data = (unsigned char*)func_00160BE0(image, image->_imageSize, 0x80);
    if (source == image) {
        if (func_001A33F0(source->_pfmt) && func_001A33F0((IG_GFX_TEXTURE_FORMAT)format)) {
            clut = image->_pClut;
        }
    } else if (func_001A33F0(source->_pfmt) && func_001A33F0((IG_GFX_TEXTURE_FORMAT)format) && source->_pClut) {
        clut = igClut::instantiateFromPool(NULL);
        func_0019E5A0(clut, source->_pClut, true);
    }
    igClut* srcClut = source->_pClut;
    if ((unsigned int)(format - 0xD) <= 3 || format == 0x22 || oldFormat == 0x22 || (unsigned int)(oldFormat - 0xD) <= 2 || oldFormat == 0x10) {
        func(data, source->_pImage, (unsigned short)image->_px | ((unsigned short)image->_py << 16), srcClut);
        image->_compressed = true;
    } else {
        unsigned char* src = source->_pImage;
        unsigned char* dst = data;
        for (unsigned int row = 0; row < image->_py; row++) {
            func(dst, src, image->_px, srcClut);
            dst += image->_bytesPerRow;
            src += srcBytesPerRow;
        }
    }
    if (image->_pImage && image->_localImage) {
        ig_free_block(image->_pImage);
    }
    image->_pImage = data;
    image->_localImage = true;
    if (format == 0x15 || format == 0x22 || (unsigned int)(format - 0x17) <= 2 || format == 0x16) {
        int swizzledSize;
        int swizzledBytesPerRow;
        unsigned int swizzledDepth;
        func_001A27B0(image, (IG_GFX_TEXTURE_FORMAT)format, image->_px, image->_py, &swizzledSize, &swizzledDepth, &swizzledBytesPerRow);
        unsigned char* swizzled = (unsigned char*)func_00160BE0(image, swizzledSize, 0x80);
        func_001A3C90(image, swizzled);
        ig_free_block(image->_pImage);
        image->_pImage = swizzled;
    }
    if (image->_pClut != clut) {
        image->_pClut = clut;
        if (image->_pClut) {
            igRef<igClut>::release(image->_pClut);
        }
    }
    func_001A19B0(image);
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A0950);
#endif

/* Returns false in the base class. */
bool igImage::vfuncA0(IG_GFX_TEXTURE_FORMAT format, igImage* source) {
    return false;
}

/* Sets the pixel format and, unless it is UNINTERPRETED, the channel bit counts and depth that
   go with it. */
void igImage::setFormat(IG_GFX_TEXTURE_FORMAT format) {
    int imageSize;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    unsigned int depth;
    _pfmt = format;
    if (!func_001A36C0(_pfmt)) {
        func_001A2F10(_pfmt, &bitsInt, &bitsIdx, &bitsRed, &bitsGrn, &bitsBlu, &bitsAlpha, &bitsDepth);
        _bitsInt = bitsInt;
        _bitsIdx = bitsIdx;
        _bitsRed = bitsRed;
        _bitsGrn = bitsGrn;
        _bitsBlu = bitsBlu;
        _bitsAlpha = bitsAlpha;
        _bitsDepth = bitsDepth;
        func_001A27B0(this, _pfmt, _px, _py, &imageSize, &depth, &bytesPerRow);
        _pz = depth;
    }
}

/* Calls slot 0x90 with source (the image itself when NULL), passing true when source's format
   uses a CLUT. */
void igImage::vfunc60(igImage* source) {
    if (!source) {
        source = this;
    }
    if (func_001A33F0(source->_pfmt)) {
        vfunc90(source, true);
    } else {
        vfunc90(source, false);
    }
}

/* The body of slot 0x60: rebuilds the image's pixels from source through an igImageConvert row
   converter (its slot 0x54), unpacking packed formats through a row format first (func_001A3400,
   func_001A4150) and sizing each buffer with func_001A27B0; flag is true when source's format
   uses a CLUT. Read from its calls only (526 lines of asm). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc90__7igImageFP7igImageb);

/* Points the image at caller-owned pixels of size bytes, freeing its own local pixels first, and
   rederives its description. */
void igImage::setImage(unsigned char* image, int size) {
    if (_pImage && _localImage) {
        ig_free_block(_pImage);
    }
    _pImage = image;
    _localImage = false;
    func_001A19B0(this);
    _imageSize = size;
}

/* Sets the image's channel order to 0x66. */
extern "C" void func_001A19A0(igImage* image) {
    image->_order = 0x66;
}

extern "C" IG_GFX_TEXTURE_FORMAT func_001A3380(int components);

/* Completes an image's description from its format: the format from the component count when unset, the compressed flag, the size, depth and row bytes, and the channel bit counts. */
extern "C" void func_001A19B0(igImage* image) {
    if (func_001A36C0(image->_pfmt)) {
        return;
    }
    if (image->_pfmt < 0 && image->_pz > 0 && image->_pz < 5) {
        image->_pfmt = func_001A3380(image->_pz);
    }
    switch (image->_pfmt) {
    case 34:
    case 13:
    case 14:
    case 15:
    case 16:
        image->_compressed = true;
        break;
    }
    IG_GFX_TEXTURE_FORMAT format = image->_pfmt;
    unsigned int depth;
    int imageSize;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    func_001A27B0(image, format, image->_px, image->_py, &imageSize, &depth, &bytesPerRow);
    image->_imageSize = imageSize;
    image->_bytesPerRow = bytesPerRow;
    func_001A2F10(format, &bitsInt, &bitsIdx, &bitsRed, &bitsGrn, &bitsBlu, &bitsAlpha, &bitsDepth);
    image->_bitsInt = bitsInt;
    image->_bitsIdx = bitsIdx;
    image->_bitsRed = bitsRed;
    image->_bitsGrn = bitsGrn;
    image->_bitsBlu = bitsBlu;
    image->_bitsAlpha = bitsAlpha;
    image->_bitsDepth = bitsDepth;
    image->_pz = depth;
}

/* Rederives the image's size from its description and allocates a fresh local pixel buffer of
   that size, freeing the old local one. */
void igImage::allocImage() {
    if (_pImage && _localImage) {
        ig_free_block(_pImage);
        _pImage = NULL;
    }
    func_001A19B0(this);
    _pImage = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
    _localImage = true;
}

/* Copies one pixel from src to x, y. */
void igImage::setPixel(int x, int y, const void* src) {
    int bits = _bitsRed + _bitsGrn + _bitsBlu + _bitsAlpha + _bitsIdx + _bitsInt + _bitsDepth;
    int bytes = bits >> 3;
    memcpy(_pImage + (y * _bytesPerRow + bytes * x), src, bytes);
}

/* hand. Puts the texels in the platform's channel order through the image converter's slot for
   the pixel format; the Gamecube tiled formats and RGBA 5553 go through func_001A19A0 instead, and the
   compressed and 8-bit alpha or luminance formats need nothing. False for a format it can't handle,
   else true or the result of slot 0xAC. */
bool igImage::swapOrder() {
    bool result = true;
    igRef<igImageConvert> convert(igImageConvert::instantiateFromPool(func_00160E30(this)), igTakeOver);
    switch (_pfmt) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        convert->swapOrderRGBA_8888_32(_pImage, _px * _py, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24: {
        unsigned char* row = _pImage;
        for (unsigned int y = _py; y != 0; y--) {
            convert->swapOrderRGB_888_24(row, _px, (const int*)&_order);
            row += _bytesPerRow;
        }
        break;
    }
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        convert->swapOrderRGBA_5551_16(_pImage, (_bytesPerRow >> 1) * _py, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        convert->swapOrderRGBA_4444_16(_pImage, (_bytesPerRow >> 1) * _py, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
        convert->swapOrderRGB_332_8(_pImage, _imageSize, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
        convert->swapOrderRGBA_3328_16(_pImage, (_bytesPerRow >> 1) * _py, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        convert->swapOrderRGB_565_16(_pImage, (_bytesPerRow >> 1) * _py, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        convert->swapOrderLA_88_16(_pImage, (_bytesPerRow >> 1) * _py, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
        convert->swapOrderRGBA_2222_8(_pImage, _imageSize, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        convert->swapOrderLA_44_8(_pImage, _imageSize, (const int*)&_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_L_8:
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_X_8:
    case IG_GFX_TEXTURE_FORMAT_X_4:
    case IG_GFX_TEXTURE_FORMAT_DDS:
    case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
        break;
    case IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16:
    case IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE:
        func_001A19A0(this);
        return true;
    default:
        result = false;
        break;
    }
    if (result) {
        result = toggleOrder();
    }
    return result;
}

/* Reads an image in Alchemy's native format (magic 0x1F295FF4) from an open file: the header,
   then the pixels, closing the file; the format follows from the component count. */
bool igImage::vfuncA8(igFile* file) {
    int imageSize;
    unsigned int depth;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    file->read(&_imageSize, 4, 1);
    file->read(&_pz, 4, 1);
    file->read(&_px, 4, 1);
    file->read(&_py, 4, 1);
    _ps = 1;
    _pImage = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
    _localImage = true;
    file->read(_pImage, 1, _imageSize);
    file->fclose();
    switch (_pz) {
    case 1:
        _pfmt = (IG_GFX_TEXTURE_FORMAT)0;
        break;
    case 2:
        _pfmt = (IG_GFX_TEXTURE_FORMAT)3;
        break;
    case 3:
        _pfmt = (IG_GFX_TEXTURE_FORMAT)5;
        break;
    case 4:
        _pfmt = (IG_GFX_TEXTURE_FORMAT)7;
        break;
    default:
        _pfmt = (IG_GFX_TEXTURE_FORMAT)5;
        _pz = 3;
        break;
    }
    IG_GFX_TEXTURE_FORMAT format = _pfmt;
    func_001A27B0(this, format, _px, _py, &imageSize, &depth, &bytesPerRow);
    _bytesPerRow = bytesPerRow;
    func_001A2F10(format, &bitsInt, &bitsIdx, &bitsRed, &bitsGrn, &bitsBlu, &bitsAlpha, &bitsDepth);
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    _order = 100;
    return 1;
}

/* Load an image from an open file: the image's own slot 0x98 first; otherwise the raw header
   (size, width, height, depth, 1, packed channel bits, two skipped words) and the pixels, closing
   the file; then the derived sizes and bit counts, order 100. */
extern "C" bool func_001A2180(igImage* image, igFile* file) {
    int skipped;
    unsigned int bits;
    int imageSize;
    unsigned int depth;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    if (image->readRaw(file) == false) {
        file->read(&image->_imageSize, 4, 1);
        file->read(&image->_px, 4, 1);
        file->read(&image->_py, 4, 1);
        file->read(&image->_pz, 4, 1);
        file->read(&image->_ps, 4, 1);
        file->read(&bits, 4, 1);
        image->_bitsRed = bits >> 24 & 0xFF;
        image->_bitsGrn = bits >> 16 & 0xFF;
        image->_bitsBlu = bits >> 8 & 0xFF;
        image->_bitsAlpha = bits & 0xFF;
        image->_bitsDepth = 0;
        image->_bitsIdx = 0;
        image->_bitsInt = 0;
        file->read(&skipped, 4, 1);
        file->read(&skipped, 4, 1);
        image->_pImage = (unsigned char*)func_00160BE0(image, image->_imageSize, 0x80);
        image->_localImage = true;
        file->read(image->_pImage, 1, image->_imageSize);
        file->fclose();
        image->_pfmt = func_001A3380(image->_pz);
    }
    IG_GFX_TEXTURE_FORMAT format = image->_pfmt;
    func_001A27B0(image, format, image->_px, image->_py, &imageSize, &depth, &bytesPerRow);
    image->_bytesPerRow = bytesPerRow;
    func_001A2F10(format, &bitsInt, &bitsIdx, &bitsRed, &bitsGrn, &bitsBlu, &bitsAlpha, &bitsDepth);
    image->_bitsInt = bitsInt;
    image->_bitsIdx = bitsIdx;
    image->_bitsRed = bitsRed;
    image->_bitsGrn = bitsGrn;
    image->_bitsBlu = bitsBlu;
    image->_bitsAlpha = bitsAlpha;
    image->_bitsDepth = bitsDepth;
    image->_order = 100;
    return 1;
}

/* Returns false in the base class. */
bool igImage::readRaw(igFile* file) {
    return false;
}

/* Loads the image from a file: frees the pixels, clears the channel bits, takes the name, then
   tries vfunc94 (by extension); failing that, reads the file's first word and loads the Alchemy
   image formats by their magic (either byte order), through vfuncA8 or func_001A2180. */
bool igImage::load(const char* name) {
    if (_pImage && _localImage) {
        ig_free_block(_pImage);
    }
    _pImage = NULL;
    _bitsInt = 0;
    _bitsIdx = 0;
    _bitsRed = 0;
    _bitsGrn = 0;
    _bitsBlu = 0;
    _bitsAlpha = 0;
    _bitsDepth = 0;
    func_0019FC00(this, igStringRef(name));
    if (loadFile(name) == true) {
        if (_pfmt < 0) {
            _pfmt = func_001A3380(_pz);
            unsigned int bitsInt;
            unsigned int bitsIdx;
            unsigned int bitsRed;
            unsigned int bitsGrn;
            unsigned int bitsBlu;
            unsigned int bitsAlpha;
            unsigned int bitsDepth;
            func_001A2F10(_pfmt, &bitsInt, &bitsIdx, &bitsRed, &bitsGrn, &bitsBlu, &bitsAlpha, &bitsDepth);
            _bitsInt = bitsInt;
            _bitsIdx = bitsIdx;
            _bitsRed = bitsRed;
            _bitsGrn = bitsGrn;
            _bitsBlu = bitsBlu;
            _bitsAlpha = bitsAlpha;
            _bitsDepth = bitsDepth;
        }
        return true;
    }
    igRef<igFile> file(igFile::instantiateFromPool(func_00160E30(this)), igTakeOver);
    unsigned int magic;
    if (!file->open(name, D_00434710)) {
        return false;
    }
    file->read(&magic, 4, 1);
    switch (magic) {
    case 0x1F295FF4:
    case 0xF45F291F:
        return vfuncA8(file);
    case 0x312A57F2:
    case 0xF2572A31:
        return func_001A2180(this, file);
    default:
        file->fclose();
        return false;
    }
}

/* Loads by file extension; false in the base class (igPsx2Image overrides it). */
bool igImage::loadFile(const char* name) {
    return false;
}

/* Returns 0 in the base class. */
int igImage::writeRaw(igFile* file) {
    return 0;
}

/* Frees the name buffer and the local pixels. */
void igImage::destruct() {
    if (_pName) {
        func_00160D80(this, _pName);
    }
    if (_pImage && _localImage) {
        ig_free_block(_pImage);
        _pImage = NULL;
    }
}

/* Depth (components), row bytes and total size of a width by height image in format, with the
   compressed formats counted in blocks. Returns -1 for the 0x8000 format. */
extern "C" int func_001A27B0(igImage* image, IG_GFX_TEXTURE_FORMAT format, unsigned int width, unsigned int height, int* imageSize, unsigned int* depth, int* bytesPerRow) {
    int bw;
    int bh;
    if (format == 0x8000) {
        return -1;
    }
    switch (format) {
    case 0x0:
        *depth = 1;
        *bytesPerRow = width;
        break;
    case 0x1:
        *depth = 1;
        *bytesPerRow = width;
        break;
    case 0x2:
        *depth = 2;
        *bytesPerRow = width;
        break;
    case 0x3:
        *depth = 2;
        *bytesPerRow = width * 2;
        break;
    case 0x4:
        *depth = 3;
        *bytesPerRow = width;
        break;
    case 0x5:
        *depth = 3;
        *bytesPerRow = width * 3;
        break;
    case 0x11:
        *depth = 1;
        *bytesPerRow = width;
        break;
    case 0x12:
        *depth = 2;
        *bytesPerRow = width * 2;
        break;
    case 0x13:
        *depth = 3;
        *bytesPerRow = width * 3;
        break;
    case 0x14:
        *depth = 4;
        *bytesPerRow = width * 4;
        break;
    case 0x6:
        *depth = 4;
        *bytesPerRow = width;
        break;
    case 0x7:
        *depth = 4;
        *bytesPerRow = width * 4;
        break;
    case 0x8:
        *depth = 4;
        *bytesPerRow = width * 2;
        break;
    case 0xA:
        *depth = 3;
        *bytesPerRow = width * 2;
        break;
    case 0x9:
        *depth = 4;
        *bytesPerRow = width * 2;
        break;
    case 0xB:
        *depth = 4;
        *bytesPerRow = width * 2;
        break;
    case 0x10000:
        *depth = 1;
        *bytesPerRow = width;
        break;
    case 0x10001:
        *depth = 1;
        *bytesPerRow = (width + 1) >> 1;
        break;
    case 0x10002:
        *depth = 2;
        *bytesPerRow = width * 2;
        break;
    case 0xC:
    case 0x15:
        *depth = 4;
        bw = width >> 2;
        bh = height >> 2;
        bw = bw > 1 ? bw : 1;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 32;
        *bytesPerRow = bw * 8;
        return *imageSize;
    case 0x18:
        *depth = 2;
        bw = width >> 2;
        bh = height >> 2;
        bw = bw > 1 ? bw : 1;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 32;
        *bytesPerRow = bw * 8;
        return *imageSize;
    case 0x17:
        *depth = 1;
        bw = width >> 2;
        bh = height >> 3;
        bw = bw > 1 ? bw : 1;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 32;
        *bytesPerRow = bw * 4;
        return *imageSize;
    case 0x19:
        *depth = 2;
        bw = width >> 2;
        bh = height >> 3;
        bw = bw > 1 ? bw : 1;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 32;
        *bytesPerRow = bw * 4;
        return *imageSize;
    case 0x16:
        *depth = 3;
        bw = width >> 2;
        bh = height >> 2;
        bw = bw > 1 ? bw : 1;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 32;
        *bytesPerRow = bw * 8;
        return *imageSize;
    case 0x1A:
        *depth = 1;
        bw = width >> 2;
        bh = height >> 3;
        bw = bw > 1 ? bw : 1;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 64;
        *bytesPerRow = bw * 4;
        return *imageSize;
    case 0x1B:
        *depth = 1;
        bw = width >> 2;
        bh = height >> 2;
        bw = bw > 1 ? bw : 1;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 32;
        *bytesPerRow = bw * 8;
        return *imageSize;
    case 0x1C:
        *depth = 1;
        bw = width >> 2;
        bh = height >> 2;
        bw = bw > 1 ? bw : 1;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 64;
        *bytesPerRow = bw * 16;
        return *imageSize;
    case 0x22:
    case 0xD:
    case 0xE:
        *depth = 4;
        bw = width >> 2;
        bw = bw > 1 ? bw : 1;
        bh = height >> 2;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 8;
        *bytesPerRow = bw * 8;
        return *imageSize;
    case 0xF:
    case 0x10:
        *depth = 4;
        bw = width >> 2;
        bw = bw > 1 ? bw : 1;
        bh = height >> 2;
        bh = bh > 1 ? bh : 1;
        *imageSize = bw * bh * 16;
        *bytesPerRow = bw * 16;
        return *imageSize;
    case 0x1D:
        *depth = 2;
        *bytesPerRow = width * 2;
        break;
    case 0x1E:
        *depth = 2;
        *bytesPerRow = width * 4;
        break;
    case 0x1F:
        *depth = 3;
        *bytesPerRow = width * 2;
        break;
    case 0x20:
        *depth = 4;
        *bytesPerRow = width * 4;
        break;
    case 0x21:
        *depth = 4;
        *bytesPerRow = width * 4;
        break;
    default:
        return *imageSize;
    }
    image->vfuncA4(bytesPerRow);
    *imageSize = height * *bytesPerRow;
    return *imageSize;
}

/* Empty in the base class. */
void igImage::vfuncA4(int* bytesPerRow) {
}

/* Returns format's bits per channel (intensity, index, red, green, blue, alpha, depth), zero for
   the channels it lacks; leaves them all untouched for UNINTERPRETED. */
#ifdef NON_MATCHING
extern "C" void func_001A2F10(IG_GFX_TEXTURE_FORMAT format, unsigned int* bitsInt, unsigned int* bitsIdx, unsigned int* bitsRed, unsigned int* bitsGrn, unsigned int* bitsBlu, unsigned int* bitsAlpha, unsigned int* bitsDepth) {
    if (func_001A36C0(format)) {
        return;
    }
    *bitsInt = 0;
    *bitsIdx = 0;
    *bitsRed = 0;
    *bitsGrn = 0;
    *bitsBlu = 0;
    *bitsAlpha = 0;
    *bitsDepth = 0;
    switch (format) {
    case IG_GFX_TEXTURE_FORMAT_L_8:
    case IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE:
        *bitsInt = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_A_8:
        *bitsAlpha = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE:
        *bitsInt = 4;
        *bitsAlpha = 4;
        return;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE:
        *bitsInt = 8;
        *bitsAlpha = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
        *bitsRed = 3;
        *bitsGrn = 3;
        *bitsBlu = 2;
        *bitsAlpha = 0;
        return;
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_8_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_Z_8:
        *bitsDepth = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_Z_16:
        *bitsDepth = 16;
        return;
    case IG_GFX_TEXTURE_FORMAT_Z_24:
        *bitsDepth = 24;
        return;
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_32_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_Z_32:
        *bitsDepth = 32;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
        *bitsRed = 8;
        *bitsGrn = 8;
        *bitsBlu = 8;
        *bitsAlpha = 0;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
        *bitsRed = 2;
        *bitsGrn = 2;
        *bitsBlu = 2;
        *bitsAlpha = 2;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        *bitsRed = 8;
        *bitsGrn = 8;
        *bitsBlu = 8;
        *bitsAlpha = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        *bitsRed = 5;
        *bitsGrn = 5;
        *bitsBlu = 5;
        *bitsAlpha = 1;
        return;
    case IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        *bitsRed = 5;
        *bitsGrn = 6;
        *bitsBlu = 5;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        *bitsRed = 4;
        *bitsGrn = 4;
        *bitsBlu = 4;
        *bitsAlpha = 4;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
        *bitsRed = 3;
        *bitsGrn = 3;
        *bitsBlu = 2;
        *bitsAlpha = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_X_8:
        *bitsIdx = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_X_4:
        *bitsIdx = 4;
        return;
    case IG_GFX_TEXTURE_FORMAT_XA_88_16:
        *bitsIdx = 8;
        *bitsAlpha = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE:
        *bitsRed = 4;
        *bitsGrn = 4;
        *bitsBlu = 4;
        *bitsAlpha = 4;
        return;
    case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
        *bitsRed = 1;
        *bitsGrn = 1;
        *bitsBlu = 1;
        *bitsAlpha = 1;
        return;
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
        *bitsRed = 2;
        *bitsGrn = 2;
        *bitsBlu = 2;
        *bitsAlpha = 2;
        return;
    case IG_GFX_TEXTURE_FORMAT_V8U8_DX:
        *bitsRed = 8;
        *bitsGrn = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_V16U16_DX:
        *bitsRed = 16;
        *bitsGrn = 16;
        return;
    case IG_GFX_TEXTURE_FORMAT_L6V5U5_DX:
        *bitsRed = 5;
        *bitsGrn = 5;
        *bitsAlpha = 6;
        return;
    case IG_GFX_TEXTURE_FORMAT_Q8W8V8U8_DX:
        *bitsRed = 8;
        *bitsGrn = 8;
        *bitsBlu = 8;
        *bitsAlpha = 8;
        return;
    case IG_GFX_TEXTURE_FORMAT_X8L8V8U8_DX:
        *bitsRed = 8;
        *bitsGrn = 8;
        *bitsBlu = 8;
        *bitsAlpha = 8;
        return;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A2F10);
#endif

/* The format of an image with the given number of 8-bit components. */
extern "C" IG_GFX_TEXTURE_FORMAT func_001A3380(int components) {
    switch (components) {
    case 1:
        return IG_GFX_TEXTURE_FORMAT_L_8;
    case 2:
        return IG_GFX_TEXTURE_FORMAT_LA_88_16;
    case 3:
        return IG_GFX_TEXTURE_FORMAT_RGB_888_24;
    case 4:
        return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
    }
    return IG_GFX_TEXTURE_FORMAT_INVALID;
}

/* Whether the format indexes a CLUT (X_8, X_4, XA_88_16). */
extern "C" bool func_001A33F0(IG_GFX_TEXTURE_FORMAT format) {
    return (unsigned int)(format - IG_GFX_TEXTURE_FORMAT_X_8) < 3;
}

/* Whether format packs or compresses its channels below a byte each: X_4, LA_44_8, RGB_332_8,
   RGBA_2222_8, the 16-bit RGB and RGBA formats, the DXT formats and the GameCube tiled 5553, 565
   and LA_44 formats. Image conversion goes through a row format for these (func_001A4150). The
   body also compares format with 0x22 (TILED_DXT1_GAMECUBE), but that path returns false too. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3400);

/* Whether format is the 4-bit CLUT index format X_4. */
extern "C" bool func_001A3490(IG_GFX_TEXTURE_FORMAT format) {
    return format == IG_GFX_TEXTURE_FORMAT_X_4;
}

/* Calls igObject's slot 0x40, then moves the old char name into _pNameString and frees it, then
   fixes the row padding (func_001A3580). */
void igImage::readFilePostProcess() {
    igObject::readFilePostProcess();
    if (_pName) {
        _pNameString = _pName;
        func_00160D80(this, _pName);
        _pName = NULL;
    }
    func_001A3580(this);
}

/* Passes to igObject's slot 0x3C. */
void igImage::readObjectPostProcess() {
    igObject::readObjectPostProcess();
}

/* Rederives the image's description and, when the stored row bytes differ from the derived ones,
   copies the pixels row by row into a buffer with the new row stride. */
extern "C" void func_001A3580(igImage* image) {
    int rowBytes = image->_bytesPerRow > 0 ? image->_bytesPerRow : image->_imageSize / image->_py;
    func_001A19B0(image);
    if (image->_pImage && rowBytes != image->_bytesPerRow) {
        int x;
        unsigned int y;
        unsigned char* source;
        unsigned char* dest;
        unsigned char* data = (unsigned char*)func_00160BE0(image, image->_imageSize, 0x80);
        source = image->_pImage;
        dest = data;
        for (y = 0; y < image->_py; y++) {
            for (x = 0; x < rowBytes; x++) {
                *dest++ = *source++;
            }
            dest += image->_bytesPerRow - rowBytes;
        }
        ig_free_block(image->_pImage);
        image->_pImage = data;
    }
}

/* Whether format has an alpha channel: A_8, the LA and RGBA formats and the GameCube tiled
   RGBA_5553 and LA formats (the DXT formats do not count). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3680);

/* Whether format is UNINTERPRETED (raw data with no derived sizes). */
extern "C" bool func_001A36C0(IG_GFX_TEXTURE_FORMAT format) {
    return format == IG_GFX_TEXTURE_FORMAT_UNINTERPRETED;
}

/* Halves the alpha of count RGBA_8888_32 pixels for the GS (rounding up); other formats are left
   alone. */
extern "C" void func_001A36D0(unsigned char* pixels, int count, IG_GFX_TEXTURE_FORMAT format) {
    switch (format) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        for (int i = 0; i < count; i++) {
            pixels[3] = (pixels[3] >> 1) + (pixels[3] & 1);
            pixels += 4;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        break;
    }
}

/* Doubles the alpha of count RGBA_8888_32 pixels back from the GS range; other formats are left
   alone. */
extern "C" void func_001A3750(unsigned char* pixels, int count, IG_GFX_TEXTURE_FORMAT format) {
    switch (format) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        for (int i = 0; i < count; i++) {
            pixels[3] = (pixels[3] & 0x80) ? ~(pixels[3] & 0xFF) << 1 : pixels[3] << 1;
            pixels += 4;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        break;
    }
}

/* Undoes the GS alpha scaling of an image with alpha or a CLUT: its pixels, and its CLUT through
   func_0019E450. True for other formats. */
extern "C" bool func_001A37D0(igImage* image) {
    if (!func_001A3680(image->_pfmt) && !func_001A33F0(image->_pfmt)) {
        return true;
    }
    if (image->_pImage) {
        func_001A3750(image->_pImage, image->_px * image->_py, image->_pfmt);
    }
    if (func_001A33F0(image->_pfmt) && image->_pClut) {
        return func_0019E450(image->_pClut);
    }
    return true;
}

/* Sets format, width, height and channel order and takes the pixels: copies them into a fresh
   buffer unless they already are the image's own, which is then marked local. */
void igImage::vfunc8C(unsigned char* pixels, IG_GFX_TEXTURE_FORMAT format, unsigned int order, unsigned short x, unsigned short y) {
    setFormat(format);
    setPx(x);
    setPy(y);
    setOrder(order);
    if (pixels != _pImage) {
        allocImage();
        memcpy(_pImage, pixels, _imageSize);
    } else {
        _localImage = true;
        func_001A19B0(this);
    }
}

/* Sets the channel order. */
void igImage::setOrder(unsigned int arg) {
    _order = arg;
}

/* Sets the height. */
void igImage::setPy(unsigned short y) {
    _py = y;
}

/* Sets the width. */
void igImage::setPx(unsigned short x) {
    _px = x;
}

/* Like slot 0x8C with channel order 100, then calls slot 0x4C with igImage's meta. */
extern "C" void func_001A3980(igImage* image, unsigned char* pixels, IG_GFX_TEXTURE_FORMAT format, unsigned short x, unsigned short y) {
    image->setFormat(format);
    image->setPx(x);
    image->setPy(y);
    image->setOrder(100);
    if (pixels != image->_pImage) {
        image->allocImage();
        memcpy(image->_pImage, pixels, image->_imageSize);
    } else {
        image->_localImage = true;
        func_001A19B0(image);
    }
    image->convertFromAbstractProxy(igImage::_Meta);
}

/* Sets an image's size and format and takes its pixels: copies them unless they already are
   the image's buffer, which is then marked local. */
extern "C" void func_001A3A70(igImage* image, unsigned char* pixels, IG_GFX_TEXTURE_FORMAT format, unsigned short x, unsigned short y) {
    image->setPx(x);
    image->setPy(y);
    func_001A19A0(image);
    image->setFormat(format);
    if (pixels != image->_pImage) {
        image->allocImage();
        memcpy(image->_pImage, pixels, image->_imageSize);
    } else {
        image->_localImage = true;
        func_001A19B0(image);
    }
}

/* Scales the alpha of an image with alpha or a CLUT for the GS: its pixels, and its CLUT through
   func_0019E650. True for other formats. */
extern "C" bool func_001A3B40(igImage* image) {
    if (!func_001A3680(image->_pfmt) && !func_001A33F0(image->_pfmt)) {
        return true;
    }
    if (image->_pImage) {
        func_001A36D0(image->_pImage, image->_px * image->_py, image->_pfmt);
    }
    if (func_001A33F0(image->_pfmt) && image->_pClut) {
        return func_0019E650(image->_pClut);
    }
    return true;
}

/* Copies a compressed image's 16-byte blocks out in 2x2 groups: two blocks of a block row, then
   the two below them (called by func_001A3C90 when _compressed is set). */
extern "C" void func_001A3BE0(igImage* image, long* dst) {
    int blocksX = (int)image->_px >> 2;
    int blocksY = (int)image->_py >> 2;
    long* row = (long*)image->_pImage;
    long* next = row + blocksX * 2;
    int x;
    int y;
    for (y = 0; y < blocksY; y += 2) {
        for (x = 0; x < blocksX; x += 2) {
            long lo;
            long hi;
            lo = row[0];
            hi = row[1];
            dst[0] = lo;
            dst[1] = hi;
            lo = row[2];
            hi = row[3];
            dst[2] = lo;
            dst[3] = hi;
            row += 4;
            lo = next[0];
            hi = next[1];
            dst[4] = lo;
            dst[5] = hi;
            lo = next[2];
            hi = next[3];
            dst[6] = lo;
            dst[7] = hi;
            next += 4;
            dst += 8;
        }
        row += blocksX * 2;
        next += blocksX * 2;
    }
}

#ifdef NON_MATCHING
/* NonMatching: same size, saved registers assigned differently and the 32-bit case does not spill
   (row in hard-functions.md). */
/* Copies the image out in tiles (4x4 for 32 and 16 bits, 8x4 for 8 bits, 8x8 for 4 bits), tile
   after tile; a 32-bit tile's pixels go out as their high halves then their low halves. A
   compressed image goes through func_001A3BE0. */
extern "C" void func_001A3C90(igImage* image, unsigned char* dst) {
    if (image->_compressed) {
        func_001A3BE0(image, (long*)dst);
        return;
    }
    unsigned int bits = image->_bitsRed + image->_bitsGrn + image->_bitsBlu + image->_bitsAlpha +
                        image->_bitsIdx + image->_bitsInt + image->_bitsDepth;
    unsigned int tileW;
    unsigned int tileH;
    unsigned int scale;
    switch (bits) {
    case 4:
        tileW = 8;
        tileH = 8;
        scale = 1;
        break;
    case 8:
        tileW = 8;
        tileH = 4;
        scale = 2;
        break;
    case 16:
        tileW = 4;
        tileH = 4;
        scale = 4;
        break;
    case 32:
        tileW = 4;
        tileH = 4;
        scale = 8;
        break;
    default:
        return;
    }
    unsigned int width = (image->_px + tileW - 1) & ~(tileW - 1);
    unsigned int height = (image->_py + tileH - 1) & ~(tileH - 1);
    unsigned int tilesX = width / tileW;
    unsigned int tilesY = height / tileH;
    unsigned char* src = image->_pImage;
    for (unsigned int ty = 0; ty < tilesY; ty++) {
        for (unsigned int tx = 0; tx < tilesX; tx++) {
            unsigned char* tile = dst + (((tx + ty * tilesX) * tileW * tileH * scale) >> 1);
            unsigned int x0 = tx * tileW;
            unsigned int y0 = ty * tileH;
            switch (bits) {
            case 4:
                for (unsigned int y = 0; y < tileH; y++) {
                    for (unsigned int x = 0; x < tileW; x += 2) {
                        tile[(x + y * tileW) >> 1] = src[(x0 + x + width * (y0 + y)) >> 1];
                    }
                }
                break;
            case 8:
                for (unsigned int y = 0; y < tileH; y++) {
                    unsigned char* in = src + x0 + width * (y0 + y);
                    unsigned char* out = tile + y * tileW;
                    for (unsigned int x = 0; x < tileW; x++) {
                        out[x] = in[x];
                    }
                }
                break;
            case 16:
                for (unsigned int y = 0; y < tileH; y++) {
                    unsigned short* out = (unsigned short*)tile + y * tileW;
                    for (unsigned int x = 0; x < tileW; x++) {
                        out[x] = ((unsigned short*)src)[x0 + x + width * (y0 + y)];
                    }
                }
                break;
            case 32: {
                unsigned short* high = (unsigned short*)tile;
                unsigned short* low = (unsigned short*)(tile + 32);
                for (unsigned int y = 0; y < tileH; y++) {
                    unsigned short* highRow = high + y * tileW;
                    unsigned short* lowRow = low + y * tileW;
                    for (unsigned int x = 0; x < tileW; x++) {
                        unsigned int pixel = ((unsigned int*)src)[x0 + x + width * (y0 + y)];
                        highRow[x] = pixel >> 16;
                        lowRow[x] = pixel;
                    }
                }
                break;
            }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3C90);
#endif

/* Packs pairs of 4-bit values (one per source byte) into bytes, low nibble first. */
extern "C" void func_001A4030(unsigned char* dst, const unsigned char* src, int count) {
    int i;
    for (i = 0; i < count - 1; i += 2) {
        int value = src[0] & 0xF;
        value |= src[1] << 4;
        *dst = value;
        src += 2;
        dst++;
    }
    if (i < count) {
        *dst = (*src & 0xF) << 4;
    }
}

/* Image conversion entries for formats that are copied as they are (func_001B7F70's table). */
extern "C" void func_001A4090(void* dst, const void* src, int size) {
    if (dst != src) {
        memmove(dst, src, size);
    }
}

/* Moves size bytes unless dst is src (memmove). */
extern "C" void func_001A40B0(void* dst, const void* src, int size) {
    if (dst != src) {
        memmove(dst, src, size);
    }
}

#ifdef NON_MATCHING
/* Unpacks count 4-bit pixels from src into bytes at dst, from the end, so dst may be src. */
extern "C" void func_001A40D0(unsigned char* dst, unsigned char* src, int count) {
    dst = dst + count - 1;
    int i = 0;
    src = src + ((count + 1) >> 1) - 1;
    if (count & 1) {
        unsigned int last = *src--;
        *dst-- = (last >> 4) & 0xF;
        i++;
    }
    for (; i < count; i += 2) {
        unsigned int pair = *src--;
        dst[0] = (pair >> 4) & 0xF;
        dst[-1] = pair & 0xF;
        dst -= 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A40D0);
#endif

extern "C" bool func_001A3400(int format);

/* The unpacked format a packed one is worked on in: LA_44_8 to LA_88_16, RGB_332_8 and
   RGB_565_16 to RGB_888_24, the packed RGBA formats to RGBA_8888_32, the 4-bit index format
   0x10001 to 0x10000. Another packed format gives -1 (INVALID); the rest are returned unchanged. */
extern "C" int func_001A4150(int format) {
    switch (format) {
    case 2:
        return 3;
    case 4:
        return 5;
    case 6:
        return 7;
    case 8:
    case 12:
        return 7;
    case 0x10001:
        return 0x10000;
    case 10:
        return 5;
    case 9:
        return 7;
    case 11:
        return 7;
    }
    if (func_001A3400(format)) {
        format = -1;
    }
    return format;
}

/* Sets the image's pixel pointer to data (an image loader callback). */
extern "C" void func_001A4260(void* self, igImage* image, unsigned char* data) {
    image->_pImage = data;
}

/* An image loader's size query: passes to func_001A27B0. */
extern "C" void func_001A4270(igImageLoader* loader, igImage* image, IG_GFX_TEXTURE_FORMAT format, unsigned int width, unsigned int height, int* imageSize, unsigned int* depth, int* bytesPerRow) {
    func_001A27B0(image, format, width, height, imageSize, depth, bytesPerRow);
}

/* The extension of a file name: the last "." and what follows, or NULL. */
extern "C" const char* func_001A4290(const char* name) {
    int i = strlen(name);
    while (i > 0) {
        i--;
        if (name[i] == '.') {
            return name + i;
        }
    }
    return NULL;
}

/* Allocates the index data once for numIndices indices of dataSize (2 or 4 bytes each) from
   _memPool, the object's own pool when unset. Returns the bytes allocated, 0 when the data
   already exists. */
int igIndexArray::configure(unsigned int numIndices, unsigned int usageFlags, IG_GFX_INDEX_DATA_SIZE dataSize, igVisualContext* context) {
    if (_indexData != NULL) {
        return 0;
    }
    _numIndices = numIndices;
    _dataSize = dataSize;
    _usageFlags = usageFlags;
    int size;
    if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
        size = _numIndices * 2;
    } else {
        size = _numIndices * 4;
    }
    if (_memPool == NULL) {
        _memPool = func_00160E30(this);
    }
    _indexData = (unsigned char*)_memPool->allocDefault(size);
    return size;
}

/* Resizes the index data to numIndices of dataSize through slot 0x54, keeping the indices both
   sizes share, between slots 0x84 and 0x88. It picks the old buffer's width from the new
   dataSize, so the 16-to-32 and 32-to-16 conversion loops are never reached. Returns slot 0x54's
   result. */
int igIndexArray::reconfigure(unsigned int numIndices, unsigned int usageFlags, IG_GFX_INDEX_DATA_SIZE dataSize, igVisualContext* context) {
    unsigned int count = _numIndices < numIndices ? _numIndices : numIndices;
    unsigned int* old32 = NULL;
    unsigned short* old16 = NULL;
    vfunc84();
    if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
        old16 = (unsigned short*)_indexData;
    } else {
        old32 = (unsigned int*)_indexData;
    }
    _indexData = NULL;
    _numIndices = 0;
    int result = configure(numIndices, usageFlags, dataSize, context);
    if (old16 != NULL) {
        if (dataSize == IG_GFX_INDEX_SIZE_16_BIT) {
            memcpy(_indexData, old16, count * 2);
        } else {
            unsigned int i;
            unsigned int* dst = (unsigned int*)_indexData;
            for (i = 0; i < count; i++) {
                dst[i] = old16[i];
            }
        }
        ig_free_block(old16);
    } else {
        if (dataSize == IG_GFX_INDEX_SIZE_32_BIT) {
            memcpy(_indexData, old32, count * 4);
        } else {
            unsigned short* dst = (unsigned short*)_indexData;
            for (unsigned int i = 0; i < count; i++) {
                dst[i] = old32[i];
            }
        }
        ig_free_block(old32);
    }
    vfunc88();
    return result;
}

/* Empty in the base class (called after a resize, slot 0x58). */
void igIndexArray::vfunc88() {
}

/* Sets 16-bit index index. */
void igIndexArray::setIndex16(unsigned int index, unsigned short value) {
    ((unsigned short*)_indexData)[index] = value;
}

/* Sets 32-bit index index. */
void igIndexArray::setIndex32(unsigned int index, unsigned int value) {
    ((unsigned int*)_indexData)[index] = value;
}

/* Sets index index at the array's data size. */
void igIndexArray::setIndex(unsigned int index, unsigned int value) {
    switch (_dataSize) {
    case IG_GFX_INDEX_SIZE_32_BIT:
        setIndex32(index, value);
        break;
    case IG_GFX_INDEX_SIZE_16_BIT:
        setIndex16((unsigned short)index, value);
        break;
    }
}

/* Returns 16-bit index index. */
unsigned short igIndexArray::getIndex16(unsigned int index) {
    return ((unsigned short*)_indexData)[index];
}

/* Returns 32-bit index index. */
unsigned int igIndexArray::getIndex32(unsigned int index) {
    return ((unsigned int*)_indexData)[index];
}

/* Returns index index at the array's data size. */
unsigned int igIndexArray::getIndex(unsigned int index) {
    switch (_dataSize) {
    case IG_GFX_INDEX_SIZE_32_BIT:
        return getIndex32(index);
    case IG_GFX_INDEX_SIZE_16_BIT:
        return getIndex16((unsigned short)index);
    }
    return 0;
}

/* Lock: returns a pointer to 16-bit index index (released by slot 0x64). */
unsigned short* igIndexArray::lock16(int mode, unsigned int index, int count) {
    return (unsigned short*)_indexData + index;
}

/* Lock: returns a pointer to 32-bit index index (released by slot 0x64). */
unsigned int* igIndexArray::lock32(int mode, unsigned int index, int count) {
    return (unsigned int*)_indexData + index;
}

/* Unlock of a pointer from slot 0x5C or 0x60; nothing to do in the base class. */
void igIndexArray::unlock(void* data, int mode, unsigned int index, int count) {
}

/* Empty in the base class. */
void igIndexArray::vfunc68() {
}

/* Clears a particle record; the two scales at 0x74 and 0x78 start at 1. */
extern "C" void func_001A4720(igPsx2Particle* p) {
    p->_00.x = 0.0f; p->_00.y = 0.0f; p->_00.z = 0.0f;
    p->_0C.x = 0.0f; p->_0C.y = 0.0f; p->_0C.z = 0.0f;
    p->_18.x = 0.0f; p->_18.y = 0.0f; p->_18.z = 0.0f;
    p->_24 = 0.0f; p->_28 = 0.0f; p->_2C = 0.0f; p->_30 = 0.0f;
    p->_34 = 0.0f; p->_38 = 0.0f; p->_3C = 0.0f; p->_40 = 0.0f;
    p->_44 = 0.0f; p->_48 = 0.0f; p->_4C = 0.0f; p->_50 = 0.0f;
    p->_54 = 0.0f; p->_58 = 0.0f; p->_5C = 0.0f; p->_60 = 0.0f;
    p->_64 = 0.0f; p->_68 = 0.0f; p->_6C = 0.0f; p->_70 = 0.0f;
    p->_74 = 1.0f; p->_78 = 1.0f;
}

#ifdef NON_MATCHING
/* Sets the array up for maxNum particles; returns the vertex bytes (registers differ: docs/hard-functions.md). */
extern "C" void func_00160A30(igObject* dst, igObject* src, int deep);
extern "C" void* operator_new(size_t size);
extern "C" void func_001A5B90(igParticleArray* array, unsigned int* format);

/* Sets the particle array up: life span, context and maximum count, a copy of the particle
   format, the particle data (0x7C bytes each unless set) and, with a context, the internal
   vertex array the particles are drawn from, in a format from the particle format. Returns the
   bytes allocated. */
int igParticleArray::vfunc54(igParticleFormat* format, unsigned int maxNum, igVisualContext* context, float start, float end) {
    int size = 0;
    _particleLifeStart = start;
    _particleLifeEnd = end;
    _currentTime = 0.0f;
    _context = context;
    _maxNum = maxNum;
    if (_particleFormat == NULL) {
        _particleFormat.instantiate(func_00160E30(this));
    }
    func_00160A30(_particleFormat, format, 1);
    if (_particleDataSize == 0) {
        _particleDataSize = 0x7C;
    }
    if (_particleArray == NULL) {
        _particleArray = (float*)operator_new(_particleDataSize * maxNum);
    }
    if (_particleArray && context) {
        size = _particleDataSize * maxNum;
        _internalVertexArray = igRef<igVertexArray>(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        unsigned int vertexFormat = 0;
        vertexFormat |= 1;
        vertexFormat &= ~2;
        if (_particleFormat->_color) {
            vertexFormat |= 4;
        }
        if (_particleFormat->_textureCoord) {
            vertexFormat &= ~0xF0000;
            vertexFormat |= 0x10000;
        }
        if (_particleFormat->_spriteType) {
            int sizes = 0;
            if (_particleFormat->_height) {
                sizes += 2;
            } else if (_particleFormat->_width) {
                sizes += 1;
            }
            unsigned char units = sizes;
            if (units) {
                vertexFormat &= ~0x300000;
                vertexFormat |= units << 20;
            } else {
                vertexFormat &= ~0x300000;
            }
            if (_pointSpriteInterface == NULL) {
                _pointSpriteInterface = (igPointSpriteExt*)_context->getExtension("igPointSpriteExt");
            }
            _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->_spriteSpace);
            size += _pointSpriteInterface->configureVertexArray(_internalVertexArray, &vertexFormat, maxNum, 4);
        } else {
            size += _internalVertexArray->configure(&vertexFormat, maxNum, 4, NULL);
        }
        if (_updateFunction == NULL) {
            func_001A5B90(this, &vertexFormat);
        }
    }
    if (size > 0) {
        _configured = true;
    }
    return size;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc54__15igParticleArrayFP16igParticleFormatUiP15igVisualContextff);
#endif

/* Appends a particle copied from data after the last one; returns its index. */
unsigned int igParticleArray::vfunc58(void* data) {
    vfunc5C(data, _arrayIndex);
    return _arrayIndex - 1;
}

/* Copies a particle from data into slot count, extending the used count past it when needed, and
   marks the vertices for rebuilding. */
void igParticleArray::vfunc5C(void* data, unsigned int count) {
    igParticle* particle = (igParticle*)((char*)_particleArray + count * _particleDataSize);
    *particle = *(igParticle*)data;
    _setConstant = false;
    if (_arrayIndex <= count) {
        _arrayIndex = count + 1;
    }
}




/* Returns particle index's data, or NULL past the used count. */
float* igParticleArray::vfunc60(unsigned int index) {
    if (index >= _arrayIndex) {
        return NULL;
    }
    return (float*)((char*)_particleArray + index * _particleDataSize);
}

/* Marks the vertices for rebuilding (clears _setConstant); the particle is not read. */
void igParticleArray::vfunc64(const igParticle& particle) {
    _setConstant = false;
}

#ifdef NON_MATCHING
extern long D_00471CD8;
extern "C" void func_001A6F80(igPointSpriteExt* ext, int index, float size);
extern "C" void func_001A6FA0(igPointSpriteExt* ext, int index, igVec2f size);
typedef void (*UnkParticleUpdate)(unsigned int num, unsigned int offset, float* array, unsigned int size,
                                  igVertexArray* vertices, igPointSpriteExt* sprites, float time);

/* (326 diff, 575 vs 633: the rate terms stay in registers where the target keeps them
   in stack slots, hard-functions row.)
   Updates particles offset..offset+num at time: *status 1 or 2 when time is outside the life span,
   0 when the vertices were written (through the update function when one is set). */
int igParticleArray::update(unsigned int num, unsigned int offset, int* status, float time) {
    igVec3f pos;
    igVec4f colour;
    _currentTime = time;
    if (time > _particleLifeEnd) {
        *status = 1;
        return 1;
    }
    if (time < _particleLifeStart) {
        *status = 2;
        return 1;
    }
    D_00471CD8++;
    if (!_context) {
        if (!_context) {
            _context = func_001AFDC0();
            if (_configured && _particleFormat->_spriteType && !_pointSpriteInterface) {
                _pointSpriteInterface = (igPointSpriteExt*)_context->getExtension("igPointSpriteExt");
            }
        }
        if (_context) {
            if (!_configured) {
                vfunc54(_particleFormat, _maxNum, _context, _particleLifeStart, _particleLifeEnd);
            }
        } else {
            *status = 1;
            return 0;
        }
    }
    _particleNum = num;
    _particleOffset = offset;
    igVertexArrayLock lock;
    ig_vertex_array_lock_init(&lock);
    lock._component = 0;
    lock._access = 0;
    _internalVertexArray->lock(&lock, 1);
    _internalVertexArray->unlock(&lock, 2);
    if (!_setConstant) {
        if (_pointSpriteInterface) {
            igPointSpriteExt* ext = _pointSpriteInterface;
            ext->_vertexArray = _internalVertexArray;
            _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->_spriteSpace);
        }
        for (unsigned int i = offset; i < offset + num; i++) {
            igParticle* p = (igParticle*)((char*)_particleArray + i * _particleDataSize);
            if (_particleFormat->_color == 1) {
                igVec4f c(p->_24);
                if (_pointSpriteInterface) {
                    _pointSpriteInterface->setColor(i, ig_vec4f_pack_color(&c, 1));
                } else {
                    _internalVertexArray->setColor(i, ig_vec4f_pack_color(&c, 1));
                }
            }
            if (_particleFormat->_textureCoord == 1) {
                if (_pointSpriteInterface) {
                    _pointSpriteInterface->setTextureCoord(0, i, &p->_6C);
                    _pointSpriteInterface->setTextureCoord(1, i, &p->_74);
                } else {
                    _internalVertexArray->setTextureCoord(0, i, &p->_6C);
                }
            }
            igParticleFormat* format = _particleFormat;
            if (format->_spriteType) {
                if (format->_width < 2 && format->_height == 1) {
                    func_001A6FA0(_pointSpriteInterface, i, p->_54);
                } else if (format->_width == 1 && format->_height == 0) {
                    func_001A6F80(_pointSpriteInterface, i, p->_54.x);
                }
            }
        }
        if (_pointSpriteInterface) {
            _pointSpriteInterface->_vertexArray = NULL;
        }
    }
    if (_updateFunction) {
        if (_pointSpriteInterface) {
            _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->_spriteSpace);
        }
        ((UnkParticleUpdate)_updateFunction)(num, offset, _particleArray, _particleDataSize,
                                             _internalVertexArray, _pointSpriteInterface, time);
    } else {
        float t2 = time * time;
        if (_pointSpriteInterface) {
            igPointSpriteExt* ext = _pointSpriteInterface;
            ext->_vertexArray = _internalVertexArray;
            _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->_spriteSpace);
            unsigned int end = offset + num;
            for (; offset < end; offset++) {
                igParticle* p = (igParticle*)((char*)_particleArray + offset * _particleDataSize);
                igVec3f vel;
                vel.x = p->_0C.x * time;
                vel.y = p->_0C.y * time;
                vel.z = p->_0C.z * time;
                pos.x = p->_00.x + vel.x + p->_18.x * t2;
                pos.y = p->_00.y + vel.y + p->_18.y * t2;
                pos.z = p->_00.z + vel.z + p->_18.z * t2;
                _pointSpriteInterface->setPosition(offset, &pos);
                if (_particleFormat->_color >= 2) {
                    igVec4f d;
                    d.x = p->_34.x * time;
                    d.y = p->_34.y * time;
                    d.z = p->_34.z * time;
                    d.w = p->_34.w * time;
                    colour.x = p->_24.x + d.x + p->_44.x * t2;
                    colour.y = p->_24.y + d.y + p->_44.y * t2;
                    colour.z = p->_24.z + d.z + p->_44.z * t2;
                    colour.w = p->_24.w + d.w + p->_44.w * t2;
                    _pointSpriteInterface->setColor(offset, ig_vec4f_pack_color(&colour, 1));
                }
                igParticleFormat* format = _particleFormat;
                if (format->_height == 0) {
                    if (format->_width >= 2) {
                        func_001A6F80(_pointSpriteInterface, offset, p->_54.x + p->_5C.x * time + p->_64.x * t2);
                    }
                } else if (format->_height >= 2) {
                    igVec2f d;
                    d.x = p->_5C.x * time;
                    d.y = p->_5C.y * time;
                    igVec2f size;
                    size.x = p->_54.x + d.x + p->_64.x * t2;
                    size.y = p->_54.y + d.y + p->_64.y * t2;
                    func_001A6FA0(_pointSpriteInterface, offset, size);
                }
            }
            _pointSpriteInterface->_vertexArray = NULL;
        } else {
            unsigned int end = offset + num;
            for (; offset < end; offset++) {
                igParticle* p = (igParticle*)((char*)_particleArray + offset * _particleDataSize);
                igVec3f vel;
                vel.x = p->_0C.x * time;
                vel.y = p->_0C.y * time;
                vel.z = p->_0C.z * time;
                pos.x = p->_00.x + vel.x + p->_18.x * t2;
                pos.y = p->_00.y + vel.y + p->_18.y * t2;
                pos.z = p->_00.z + vel.z + p->_18.z * t2;
                _internalVertexArray->setPosition(offset, &pos);
                if (_particleFormat->_color >= 2) {
                    igVec4f d;
                    d.x = p->_34.x * time;
                    d.y = p->_34.y * time;
                    d.z = p->_34.z * time;
                    d.w = p->_34.w * time;
                    colour.x = p->_24.x + d.x + p->_44.x * t2;
                    colour.y = p->_24.y + d.y + p->_44.y * t2;
                    colour.z = p->_24.z + d.z + p->_44.z * t2;
                    colour.w = p->_24.w + d.w + p->_44.w * t2;
                    _internalVertexArray->setColor(offset, ig_vec4f_pack_color(&colour, 1));
                }
            }
        }
    }
    _setConstant = true;
    *status = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", update__15igParticleArrayFUiUiPif);
#endif

/* Draws the particles while the current time is inside the life span: through the point sprite
   extension when there is one, else as the format's primitive type (strips through the prim
   length array when it has more than one). */
void igParticleArray::vfunc6C() {
    if (_currentTime > _particleLifeEnd || _currentTime < _particleLifeStart) {
        return;
    }
    _context->setVertexArray(_internalVertexArray);
    D_00471CD0 += _particleNum;
    if (_pointSpriteInterface) {
        _pointSpriteInterface->beginSpriteMode();
        _pointSpriteInterface->drawSprites(_particleNum, _particleOffset);
        _pointSpriteInterface->endSpriteMode();
    } else {
        unsigned int count = 0;
        bool strip = false;
        int prim = 0;
        switch (_particleFormat->_primType) {
        case IG_GFX_DRAW_POINTS:
            count = _particleNum;
            break;
        case IG_GFX_DRAW_LINES:
            count = _particleNum / 2;
            break;
        case IG_GFX_DRAW_TRIANGLES:
            count = _particleNum / 3;
            break;
        case IG_GFX_DRAW_LINE_STRIP:
            strip = true;
            if (!_primLengthArray) {
                count = _particleNum - 1;
            } else {
                count = _primLengthArray->getLength(0) - 1;
            }
            break;
        case IG_GFX_DRAW_TRIANGLE_STRIP:
            prim = 1;
            strip = true;
            if (!_primLengthArray) {
                count = _particleNum - 2;
            } else {
                count = _primLengthArray->getLength(0) - 2;
            }
            break;
        case IG_GFX_DRAW_TRIANGLE_FAN:
            strip = true;
            prim = 2;
            if (!_primLengthArray) {
                count = _particleNum - 2;
            } else {
                count = _primLengthArray->getLength(0) - 2;
            }
            break;
        }
        if (strip && _primLengthArrayNum > 1) {
            _context->setStripLengthArray(_primLengthArray);
            _context->drawPrimitives(prim, _primLengthArrayNum, _particleOffset, _primLengthArrayOffset);
        } else {
            _context->drawPrimitives(_particleFormat->_primType, count, _particleOffset);
        }
    }
    _context->setVertexArray(NULL);
}

/* Sets the prim length array used for strip particles, with its strip count and first entry. */
void igParticleArray::vfunc70(igPrimLengthArray* array, int num, int offset) {
    _primLengthArray = array;
    _primLengthArrayNum = num;
    _primLengthArrayOffset = offset;
}

/* Returns the particle format. */
igParticleFormat* igParticleArray::getParticleFormat() {
    return _particleFormat;
}

/* Returns the particle capacity. */
unsigned int igParticleArray::getMaxNum() {
    return _maxNum;
}

/* Frees the particle data and detaches the internal vertex array from the point sprite
   extension. */
void igParticleArray::destruct() {
    if (_particleArray) {
        ig_free_block(_particleArray);
    }
    _particleArray = NULL;
    igPointSpriteExt* ext = _pointSpriteInterface;
    if (ext && ext->_vertexArray == _internalVertexArray) {
        ext->_vertexArray = NULL;
    }
}

/* Clears the update function, so the next setup picks one again. */
void igParticleArray::resetFields(bool reset) {
    _updateFunction = 0;
}

/* Sets the array up again (slot 0x54) with its stored format, capacity and life span on the
   first visual context, if there is one. */
void igParticleArray::readFilePostProcess() {
    igVisualContext* context = func_001AFDC0();
    if (context) {
        vfunc54(_particleFormat, _maxNum, context, _particleLifeStart, _particleLifeEnd);
    }
}

#ifdef NON_MATCHING
/* Picks a particle array's update function from its format. */
extern "C" void func_001A5B90(igParticleArray* array, unsigned int* format) {
    int texCoord = (unsigned char)((*format & 0x300000) >> 20) - 1;
    int position = array->_particleFormat->_position - 2;
    int color = array->_particleFormat->_color - 1;
    int width = array->_particleFormat->_width - 1;
    if (color < 0) {
        color = 0;
    }
    if (width < 0) {
        width = 0;
    }
    if (texCoord < 0) {
        texCoord = 0;
    }
    igParticleUpdateTable table = D_003F30A0;
    if (position >= 0) {
        array->_updateFunction = table._functions[position][color][width][texCoord];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5B90);
#endif

/* Drops the context and the point sprite extension (detaching the internal vertex array from it)
   and calls the vertex array's slot 0xDC. */
void igParticleArray::vfunc90() {
    _context = NULL;
    igPointSpriteExt* sprites = _pointSpriteInterface;
    if (sprites != NULL) {
        if (sprites->_vertexArray == _internalVertexArray) {
            sprites->_vertexArray = NULL;
        }
        _pointSpriteInterface = NULL;
    }
    if (_internalVertexArray != NULL) {
        _internalVertexArray->vfuncDC();
    }
}

/* Attaches the extension to a visual context. */
void igPointSpriteExt::attachToContext(igContext* context) {
    _context = (igVisualContext*)context;
}

/* Sets vertexArray up for count sprites drawn as six vertices (two triangles) each, keeping the
   sprite centres in _vdata[16]; returns the bytes allocated. */
#ifdef NON_MATCHING
int igPointSpriteExt::configureVertexArray(igVertexArray* vertexArray, unsigned int* format, int count, int access) {
    unsigned int i;
    int size;
    unsigned int bytes;
    _vertexArray = vertexArray;
    unsigned int spriteFormat = *format;
    if ((unsigned char)((*format & 0xF0000) >> 16) == 0) {
        spriteFormat &= 0xFFF0FFFF;
        spriteFormat |= 0x10000;
    }
    unsigned int vertexCount = count * 6;
    size = _vertexArray->configure(&spriteFormat, vertexCount, access, NULL);
    bytes = count * 12;
    void* positions = g_default_mem_pool->allocDefault(bytes);
    _vertexArray->_vdata[16] = positions;
    size += bytes;
    unsigned char units = (*format & 0x300000) >> 20;
    if (units) {
        bytes = units * (count * 24);
        if (_vertexArray->_vdata[15] != NULL) {
            ig_free_block(_vertexArray->_vdata[15]);
            size -= bytes;
            _vertexArray->_vdata[15] = NULL;
        }
        bytes = count * ((unsigned char)((*format & 0x300000) >> 20) * 4);
        void* coords = ((igVertexArray1_1*)vertexArray)->_memPool->allocDefault(bytes);
        _vertexArray->_vdata[15] = coords;
        size += bytes;
    }
    for (i = 0; i < vertexCount; i++) {
        igVec2f zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        _vertexArray->setTextureCoord(0, i, &zero);
    }
    if ((unsigned char)((*format & 0xF0000) >> 16) == 0) {
        for (i = 0; i < (unsigned int)count; i++) {
            igVec2f zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            setTextureCoord(0, i, &zero);
            igVec2f one;
            one.x = 1.0f;
            one.y = 1.0f;
            setTextureCoord(1, i, &one);
        }
    }
    return size;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", configureVertexArray__16igPointSpriteExtFP13igVertexArrayPUiii);
#endif

extern const igMatrix44f D_00437160; /* the identity matrix */
extern "C" void func_001A6970(igPointSpriteExt* ext);

/* Begins sprite drawing: takes the context's vertex array and saves the model view matrix,
   loading D_00437160 in its place; with _spriteSizeSpace 1 it also saves the projection and
   loads an orthographic one (func_001A6970), else it keeps a copy of the old model view for
   placing the corners. */
void igPointSpriteExt::beginSpriteMode() {
    _inSpriteMode = true;
    _vertexArray = _context->getVertexArray();
    _context->getMatrix(1, _previousModelview);
    _context->setMatrix(1, &D_00437160);
    if (_spriteSizeSpace == 1) {
        _context->getMatrix(0, _previousProjection);
        func_001A6970(this);
        _context->setMatrix(0, &_orthoMatrix);
    } else {
        ig_matrix44f_copy(&_modelviewMatrix, &_previousModelview);
    }
}

/* Ends sprite drawing: restores the saved model view matrix, and the projection when sizes are
   in screen space. */
void igPointSpriteExt::endSpriteMode() {
    _inSpriteMode = false;
    _context->setMatrix(1, &_previousModelview);
    if (_spriteSizeSpace == 1) {
        _context->setMatrix(0, &_previousProjection);
    }
    _vertexArray = NULL;
}

#ifdef NON_MATCHING
extern "C" void func_001DD4B0(igVec4f* out, const igVec3f* v, const igMatrix44f* matrix);
/* Draws count point sprites from vertex offset: each point's position (in screen space when
   _spriteSizeSpace is 1, else through the modelview) is expanded to the six corners of two
   triangles, by half the sprite size or by the point's texture-coordinate size. */
void igPointSpriteExt::drawSprites(unsigned int count, unsigned int offset) {
    igVertexArrayLock lock;
    ig_vertex_array_lock_init(&lock);
    lock._component = 0;
    lock._access = 0;
    _vertexArray->lock(&lock, 1);
    _vertexArray->unlock(&lock, 2);
    if ((unsigned char)((*_vertexArray->getVertexFormat() & 0x300000) >> 20) == 0) {
        float half = 0.5f * _spriteSize;
        float corners[6][2];
        new (corners) float[6][2]();
        corners[0][0] = -half;
        corners[0][1] = half;
        corners[1][0] = -half;
        corners[1][1] = -half;
        corners[2][0] = half;
        corners[2][1] = half;
        corners[3][0] = half;
        corners[3][1] = -half;
        corners[4][0] = half;
        corners[4][1] = half;
        corners[5][0] = -half;
        corners[5][1] = -half;
        int i;
        int j;
        for (i = 0; i < (int)count; i++) {
            igVec3f pos;
            int index;
            if (_spriteSizeSpace == 1) {
                index = offset + i;
                getPosition(index, &pos);
                igVec4f clip;
                func_001DD4B0(&clip, &pos, &_modelviewMatrix);
                float w = 1.0f / clip.w;
                pos.x = w * clip.x;
                pos.y = w * clip.y;
                pos.z = -clip.w;
            } else {
                index = offset + i;
                getPosition(index, &pos);
                ig_vec3f_transform_point(&pos, &pos, &_modelviewMatrix);
            }
            int first = index * 6;
            for (j = 0; j < 6; j++) {
                igVec3f v;
                float* corner = corners[j];
                v.x = corner[0] + pos.x;
                v.y = corner[1] + pos.y;
                v.z = pos.z;
                _vertexArray->setPosition(first + j, &v);
            }
        }
    } else if ((unsigned char)((*_vertexArray->getVertexFormat() & 0x300000) >> 20) == 1) {
        for (int i = 0; i < (int)count; i++) {
            int index = offset + i;
            float size = ((float*)_vertexArray->_vdata[15])[index];
            igVec3f pos;
            if (_spriteSizeSpace == 1) {
                getPosition(index, &pos);
                igVec4f clip;
                func_001DD4B0(&clip, &pos, &_modelviewMatrix);
                float w = 1.0f / clip.w;
                pos.x = w * clip.x;
                pos.y = w * clip.y;
                pos.z = -clip.w;
            } else {
                getPosition(index, &pos);
                ig_vec3f_transform_point(&pos, &pos, &_modelviewMatrix);
            }
            int first = index * 6;
            igVec3f v;
            v[0] = pos[0] - size;
            v[1] = pos[1] + size;
            v[2] = pos[2];
            _vertexArray->setPosition(first, &v);
            v[0] = pos[0] - size;
            v[1] = pos[1] - size;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 1, &v);
            v[0] = pos[0] + size;
            v[1] = pos[1] + size;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 2, &v);
            v[0] = pos[0] + size;
            v[1] = pos[1] - size;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 3, &v);
            v[0] = pos[0] + size;
            v[1] = pos[1] + size;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 4, &v);
            v[0] = pos[0] - size;
            v[1] = pos[1] - size;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 5, &v);
        }
    } else if ((unsigned char)((*_vertexArray->getVertexFormat() & 0x300000) >> 20) == 2) {
        for (int i = 0; i < (int)count; i++) {
            int index = offset + i;
            igVec2f* size = &((igVec2f*)_vertexArray->_vdata[15])[index];
            float width = size->x;
            float height = size->y;
            igVec3f pos;
            if (_spriteSizeSpace == 1) {
                getPosition(index, &pos);
                igVec4f clip;
                func_001DD4B0(&clip, &pos, &_modelviewMatrix);
                float w = 1.0f / clip.w;
                pos.x = w * clip.x;
                pos.y = w * clip.y;
                pos.z = -clip.w;
            } else {
                getPosition(index, &pos);
                ig_vec3f_transform_point(&pos, &pos, &_modelviewMatrix);
            }
            int first = index * 6;
            igVec3f v;
            v[0] = pos[0] - width;
            v[1] = pos[1] + height;
            v[2] = pos[2];
            _vertexArray->setPosition(first, &v);
            v[0] = pos[0] - width;
            v[1] = pos[1] - height;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 1, &v);
            v[0] = pos[0] + width;
            v[1] = pos[1] + height;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 2, &v);
            v[0] = pos[0] + width;
            v[1] = pos[1] - height;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 3, &v);
            v[0] = pos[0] + width;
            v[1] = pos[1] + height;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 4, &v);
            v[0] = pos[0] - width;
            v[1] = pos[1] - height;
            v[2] = pos[2];
            _vertexArray->setPosition(first + 5, &v);
        }
    }
    _context->drawPrimitives(3, count * 2, offset * 6);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", drawSprites__16igPointSpriteExtFUiUi);
#endif

extern "C" void func_001DB9E0(const igMatrix44f* m, float* left, float* right, float* bottom, float* top,
                              float* nearPlane, float* farPlane);
extern "C" void ig_matrix44f_make_orthographic(igMatrix44f* matrix, float left, float right, float bottom, float top,
                              float nearZ, float farZ);
extern "C" void func_001DA360(igMatrix44f* matrix, const igVec3f* scale);
extern "C" void ig_matrix44f_multiply(igMatrix44f* out, const igMatrix44f* a, const igMatrix44f* b);

/* Rebuilds the sprite matrices when the render destination's size changed: the frustum of the
   saved projection, an orthographic matrix of the window size, and the frustum matrix scaled
   to pixels; the modelview is then the saved modelview times it. */
extern "C" void func_001A6970(igPointSpriteExt* ext) {
    int width;
    int height;
    ext->_context->getRenderDestinationSize(ext->_context->getRenderDestination(), &width, &height);
    if (ext->_currentWindowWidth != width || ext->_currentWindowHeight != height) {
        ext->_currentWindowWidth = width;
        ext->_currentWindowHeight = height;
        float halfWidth = (float)width / 2.0f;
        float halfHeight = (float)height / 2.0f;
        func_001DB9E0(&ext->_previousProjection, &ext->_frustumLeft, &ext->_frustumRight,
                      &ext->_frustumBottom, &ext->_frustumTop, &ext->_frustumNear,
                      &ext->_frustumFar);
        ig_matrix44f_make_orthographic(&ext->_orthoMatrix, -halfWidth, halfWidth, -halfHeight, halfHeight,
                      ext->_frustumNear, ext->_frustumFar);
        float rl = 1.0f / (ext->_frustumRight - ext->_frustumLeft);
        ext->_modelviewMatrixFrustum.m[0][0] = 2.0f * ext->_frustumNear * rl;
        ext->_modelviewMatrixFrustum.m[1][0] = 0.0f;
        ext->_modelviewMatrixFrustum.m[2][0] = rl * (ext->_frustumRight + ext->_frustumLeft);
        ext->_modelviewMatrixFrustum.m[3][0] = 0.0f;
        float tb = 1.0f / (ext->_frustumTop - ext->_frustumBottom);
        ext->_modelviewMatrixFrustum.m[0][1] = 0.0f;
        ext->_modelviewMatrixFrustum.m[1][1] = 2.0f * ext->_frustumNear * tb;
        ext->_modelviewMatrixFrustum.m[2][1] = tb * (ext->_frustumTop + ext->_frustumBottom);
        ext->_modelviewMatrixFrustum.m[3][1] = 0.0f;
        ext->_modelviewMatrixFrustum.m[0][2] = 0.0f;
        ext->_modelviewMatrixFrustum.m[1][2] = 0.0f;
        ext->_modelviewMatrixFrustum.m[2][2] = 0.0f;
        ext->_modelviewMatrixFrustum.m[3][2] = -1.0f;
        ext->_modelviewMatrixFrustum.m[0][3] = 0.0f;
        ext->_modelviewMatrixFrustum.m[1][3] = 0.0f;
        ext->_modelviewMatrixFrustum.m[2][3] = -1.0f;
        ext->_modelviewMatrixFrustum.m[3][3] = 0.0f;
        igVec3f scale;
        scale.x = 0.5f * width;
        scale.y = 0.5f * height;
        scale.z = 1.0f;
        func_001DA360(&ext->_modelviewMatrixFrustum, &scale);
    }
    ig_matrix44f_multiply(&ext->_modelviewMatrix, &ext->_previousModelview, &ext->_modelviewMatrixFrustum);
}

/* Sets sprite index's centre. */
void igPointSpriteExt::setPosition(int index, const igVec3f* value) {
    igVec3f* positions = (igVec3f*)_vertexArray->_vdata[16];
    igVec3f* entry = positions ? &positions[index] : 0;
    entry->x = value->x;
    entry->y = value->y;
    entry->z = value->z;
}

/* Copies sprite index's centre out. */
void igPointSpriteExt::getPosition(int index, igVec3f* value) {
    igVec3f* positions = (igVec3f*)_vertexArray->_vdata[16];
    igVec3f* entry = positions ? &positions[index] : 0;
    value->x = entry->x;
    value->y = entry->y;
    value->z = entry->z;
}

/* Sets sprite index's colour (packed) on all six of its vertices. */
void igPointSpriteExt::setColor(int index, unsigned int color) {
    for (int i = 0; i < 6; i++) {
        _vertexArray->setColor(index * 6 + i, color);
    }
}

/* Sets sprite index's colour (floats) on all six of its vertices. */
void igPointSpriteExt::setColor(int index, const igVec4f* color) {
    for (int i = 0; i < 6; i++) {
        _vertexArray->setColor(index * 6 + i, color);
    }
}

/* Returns sprite index's colour packed, from its first vertex. */
unsigned int igPointSpriteExt::getColor(int index) {
    return _vertexArray->getColor(index * 6);
}

/* Returns sprite index's colour as floats, from its first vertex. */
void igPointSpriteExt::getColor(int index, igVec4f* color) {
    _vertexArray->getColor(index * 6, color);
}

/* Sets sprite index's texture coordinate for corner 0 (first vertex) or corner 1 (fourth
   vertex), and copies the matching coordinate component into the other four vertices. */
void igPointSpriteExt::setTextureCoord(int corner, int index, const igVec2f* value) {
    igVec2f coord;
    if (corner == 0) {
        _vertexArray->setTextureCoord(0, index * 6, value);
    } else {
        _vertexArray->setTextureCoord(0, index * 6 + 3, value);
    }
    _vertexArray->getTextureCoord(0, index * 6 + 1, &coord);
    coord[corner] = (*value)[corner];
    _vertexArray->setTextureCoord(0, index * 6 + 1, &coord);
    _vertexArray->setTextureCoord(0, index * 6 + 5, &coord);
    _vertexArray->getTextureCoord(0, index * 6 + 2, &coord);
    coord[!corner] = (*value)[!corner];
    _vertexArray->setTextureCoord(0, index * 6 + 2, &coord);
    _vertexArray->setTextureCoord(0, index * 6 + 4, &coord);
}

/* Copies sprite index's texture coordinate for corner 0 or 1 out. */
void igPointSpriteExt::getTextureCoord(int corner, int index, igVec2f* value) {
    if (corner == 0) {
        _vertexArray->getTextureCoord(0, index * 6, value);
    } else {
        _vertexArray->getTextureCoord(0, index * 6 + 3, value);
    }
}

/* Returns a pointer to sprite index's texture coordinate for corner 0 or 1. */
igVec2f* igPointSpriteExt::getTextureCoordPointer(int corner, int index) {
    if (corner == 0) {
        return _vertexArray->getTextureCoordPointer(0, index * 6);
    } else {
        return _vertexArray->getTextureCoordPointer(0, index * 6 + 3);
    }
}

/* Sets sprite index's size (one float) in the extension's vertex array, slot 0xCC. */
extern "C" void func_001A6F80(igPointSpriteExt* ext, int index, float size) {
    ext->_vertexArray->setPointSpriteSize(index, size);
}

/* Sets sprite index's width and height in the extension's vertex array, slot 0xD4. */
extern "C" void func_001A6FA0(igPointSpriteExt* ext, int index, igVec2f size) {
    ext->_vertexArray->setPointSpriteSize(index, size);
}

/* Nothing to convert from older versions. */
void igPrimLengthArray1_1::convertFromAbstractProxy(igMetaObject* meta) {
}

/* Clears the seven words of a 0x1C-byte record and returns it (callers: igGeometryAttr1_5 slots
   0x7C and 0x80, func_00202AD0). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", ig_vertex_array_lock_init);

/* Copies vertex srcIndex of src into vertex dstIndex of dst through the vertex arrays' get and
   set slots, for each component in format: position, normal, colour, the blend weights and
   indices, the texture-coordinate sets and the vectors of bits 0x400000 and 0x800000. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7020);

/* Resets the object, then takes the object's own memory pool for the vertex buffers. */
void igVertexArray1_1::resetFields(bool reset) {
    igObject::resetFields(reset);
    _memPool = func_00160E30(this);
}

/* Registers igVertexArray1_1's blend weight field with a memory pool name (D_00435050), so the
   weights are counted under it. */
extern "C" void func_001A7470() {
    func_001681D0(D_00470910, D_00435050, 0x10);
    func_0015B730(igVertexArray1_1_k_blendWeights, D_00435050);
}

extern "C" unsigned int func_0014F670(void* block);

/* Grows the _vdata table to 19 entries (0x4C bytes) when its block is smaller, zeroing the added
   entries, and gives the array a memory pool when it has none. */
extern "C" void func_001A74B0(igVertexArray1_1* array) {
    if (array->_vdata) {
        int size = func_0014F670(array->_vdata);
        int extra = 0x4C - size;
        if (extra > 0) {
            array->_vdata = (void**)func_00160C80(array, array->_vdata, 0x4C);
            memset((char*)array->_vdata + size, 0, extra);
        }
    }
    if (!array->_memPool) {
        array->_memPool = func_00160E30(array);
    }
}

/* Counts the set bits of bits. */
int func_001A7590(unsigned int bits) {
    int count = 0;
    while (bits) {
        if (bits & 1) {
            count++;
        }
        bits >>= 1;
    }
    return count;
}

/* Turns old vertex-type flags into a 1.1 vertex format word: the position, normal and colour
   bits (0, 1, 2) when any of their flags (0x3, 0xC, 0xF0) are set, and the number of flags set
   in 0xF00, 0xF000 and 0xF0000 as the counts at bits 4-7 (blend weights), 8-11 (blend indices)
   and 16-19 (texture-coordinate sets). */
#ifdef NON_MATCHING
void func_001A75C0(unsigned int* format, unsigned int flags)
{
    unsigned int result = 0;
    unsigned char n;
    if (flags & 0x3) {
        result |= 0x1;
    } else {
        result &= ~0x1;
    }
    if (flags & 0xC) {
        result |= 0x2;
    } else {
        result &= ~0x2;
    }
    if (flags & 0xF0) {
        result |= 0x4;
    } else {
        result &= ~0x4;
    }
    n = func_001A7590(flags & 0xF0000);
    result &= ~0xF0000;
    result |= n << 16;
    n = func_001A7590(flags & 0xF00);
    result &= ~0xF0;
    result |= n << 4;
    n = func_001A7590(flags & 0xF000);
    result &= ~0xF00;
    result |= n << 8;
    *format = result;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A75C0);
#endif

/* Configures the array from component flags: turns them into a vertex format word
   (func_001A75C0) and passes it to slot 0x58. */
void igVertexArray1_1::vfunc54(unsigned int flags, int count, int access, igVisualContext* context) {
    unsigned int format;
    func_001A75C0(&format, flags);
    configure(&format, count, access, context);
}

#ifdef NON_MATCHING
/* Converts an old vertex type to the 1.1 format: the blend weights and indices move from their
   own per-weight arrays (_vdata[3..6], _vdata[7..10]) into one interleaved array each. */
void igVertexArray1_1::convertFromAbstractProxy(igMetaObject* meta) {
    unsigned int format;
    func_001A75C0(&format, _vtype);
    _vertexFormat = format;
    _vtype = 0;
    if (_memPool == NULL) {
        _memPool = func_00160E30(this);
    }
    unsigned char weights = (format & 0xF0) >> 4;
    unsigned int numVerts = _numVerts;
    if (weights) {
        _blendWeights = (float*)_memPool->alloc(numVerts * (weights * sizeof(float)), 0x10);
        for (unsigned int i = 0; i < weights; i++) {
            unsigned int k = i + 3;
            float* src = (float*)_vdata[k];
            for (unsigned int j = 0; j < numVerts; j++) {
                _blendWeights[i + weights * j] = src[j];
            }
            ig_free_block(src);
            _vdata[k] = NULL;
        }
    }
    unsigned char indices = (format & 0xF00) >> 8;
    if (indices) {
        _blendIndices = (unsigned char*)_memPool->alloc(indices * numVerts, 0x10);
        for (unsigned int i = 0; i < indices; i++) {
            unsigned int k = i + 7;
            unsigned char* src = (unsigned char*)_vdata[k];
            for (unsigned int j = 0; j < numVerts; j++) {
                _blendIndices[i + indices * j] = src[j];
            }
            ig_free_block(src);
            _vdata[k] = NULL;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", convertFromAbstractProxy__16igVertexArray1_1FP12igMetaObject);
#endif

/* Empty. */
void igVertexArray1_1::vfuncE4() {
}

/* Allocates igVertexArray1_1's buffers for its format and _numVerts from its memory pool (taking
   the object's pool when it has none): positions and normals as igVec3f (three igVec3f per
   vertex for the normals with format bit 0x400000 or 0x800000), colours as words, the blend
   weights and indices aligned to 16 when missing, a buffer of igVec2f per texture-coordinate set
   at _vdata[11 + i], plus what slots 0xF0 and 0xF4 add. Returns the byte total. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7940);

/* Returns a pointer to the vertex format word. */
unsigned int* igVertexArray1_1::getVertexFormat() {
    return &_vertexFormat;
}

/* Frees igVertexArray1_1's buffers that its format has (positions, normals, colours, every
   texture-coordinate set) and its blend weights and indices, then runs slots 0xE8 and 0xEC. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7C10);

/* Sets blend weight weight of vertex vertex (format bits 4-7 weights per vertex). */
void igVertexArray1_1::setBlendWeight(int weight, int vertex, float value) {
    float* weights = _blendWeights;
    weights[weight + vertex * (unsigned char)((*getVertexFormat() & 0xF0) >> 4)] = value;
}

/* Returns blend weight weight of vertex vertex. */
float igVertexArray1_1::getBlendWeight(int weight, int vertex) {
    float* weights = _blendWeights;
    return weights[weight + vertex * (unsigned char)((*getVertexFormat() & 0xF0) >> 4)];
}

/* Sets each vertex's last blend weight to 1 minus the others, at least 0. */
void igVertexArray1_1::normalizeBlendWeights() {
    unsigned int count = (unsigned char)((*getVertexFormat() & 0xF0) >> 4);
    if (count) {
        float* weights = _blendWeights;
        for (unsigned int v = 0; v < _numVerts; v++) {
            int base = v * count;
            float sum = 0.0f;
            for (unsigned int w = 0; w + 1 < count; w++) {
                sum += weights[w + base];
            }
            float last = 1.0f - sum;
            if (last < 0.0f) {
                last = 0.0f;
            }
            weights[count + base - 1] = last;
        }
    }
}

/* Sets blend matrix index index of vertex vertex (strided by the weight count, format bits 4-7). */
void igVertexArray1_1::setBlendMatrixIndex(int index, int vertex, unsigned char value) {
    unsigned char* indices = _blendIndices;
    indices[index + vertex * (unsigned char)((*getVertexFormat() & 0xF0) >> 4)] = value;
}

/* Returns blend matrix index index of vertex vertex. */
unsigned char igVertexArray1_1::getBlendMatrixIndex(int index, int vertex) {
    unsigned char* indices = _blendIndices;
    return indices[index + vertex * (unsigned char)((*getVertexFormat() & 0xF0) >> 4)];
}

/* Sets the one-float element index of _vdata[15] (format bits 20-21 = 1), stored halved. */
void igVertexArray1_1::setPointSpriteSize(int index, float value) {
    ((float*)_vdata[15])[index] = 0.5f * value;
}

/* Returns the one-float element index of _vdata[15], doubled back. */
float igVertexArray1_1::getPointSpriteSize(int index) {
    return 2.0f * ((float*)_vdata[15])[index];
}

/* Sets the two-float element index of _vdata[15] (format bits 20-21 = 2), stored halved like
   slot 0xCC. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", setPointSpriteSize__16igVertexArray1_1Fi7igVec2f);

/* Copies the two-float element index of _vdata[15] out, doubled back. */
void igVertexArray1_1::getPointSpriteSize(int index, igVec2f* value) {
    igVec2f* in = &((igVec2f*)_vdata[15])[index];
    value->x = in->x;
    value->y = in->y;
    value->x *= 2.0f;
    value->y *= 2.0f;
}

extern "C" void func_001AE0F0(unsigned int* out, const unsigned int* format, const unsigned int* other);
extern "C" void func_001A7020(igVertexArray* dst, int dstIndex, igVertexArray* src, int srcIndex, unsigned int* format);

/* Makes a new array of count vertices in format and copies over the components it shares with
   this one, for the vertices both have. */
int igVertexArray1_1::reconfigure(unsigned int* format, int count, int access, igVisualContext* context) {
    igRef<igVertexArray1_1> array(igVertexArray1_1::instantiateFromPool(func_00160E30(this)), igTakeOver);
    array->_memPool = _memPool;
    int result = array->configure(format, count, access, context);
    unsigned int n = _numVerts < count ? _numVerts : count;
    unsigned int common;
    func_001AE0F0(&common, format, getVertexFormat());
    for (unsigned int i = 0; i < n; i++) {
        func_001A7020(array, i, this, i, &common);
    }
    array->normalizeBlendWeights();
    array->convertToWriteProxy(_Meta);
    convertToWriteProxy(_Meta);
    func_001A7C10(this);
    ig_free_block(_vdata);
    _numVerts = count;
    _vdata = array->_vdata;
    _blendWeights = array->_blendWeights;
    _blendIndices = array->_blendIndices;
    _blendIndex = array->_blendIndex;
    _vertexFormat = array->_vertexFormat;
    _memPool = array->_memPool;
    array->_numVerts = 0;
    array->_vdata = NULL;
    array->_blendWeights = NULL;
    array->_blendIndices = NULL;
    array->_blendIndex = 0;
    array->_vertexFormat = 0;
    convertFromAbstractProxy(_Meta);
    vfuncE4();
    return result;
}

/* Sets element index of the format bit 22 vector set (_vdata[17]) when the format has it. */
void igVertexArray1_1::setBinormal(int index, const igVec3f* value) {
    if (_vertexFormat & 0x400000) {
        igVec3f* out = &((igVec3f*)_vdata[17])[index];
        out->x = value->x;
        out->y = value->y;
        out->z = value->z;
    }
}

/* Copies element index of the format bit 22 vector set out when the format has it. */
void igVertexArray1_1::getBinormal(int index, igVec3f* value) {
    if (_vertexFormat & 0x400000) {
        igVec3f* in = &((igVec3f*)_vdata[17])[index];
        value->x = in->x;
        value->y = in->y;
        value->z = in->z;
    }
}

/* Returns a pointer to element index of the format bit 22 vector set, or NULL without it. */
igVec3f* igVertexArray1_1::getBinormalPointer(int index) {
    if (_vertexFormat & 0x400000) {
        return &((igVec3f*)_vdata[17])[index];
    }
    return NULL;
}

/* Sets element index of the format bit 23 vector set (_vdata[18]) when the format has it. */
void igVertexArray1_1::setTangent(int index, const igVec3f* value) {
    if (_vertexFormat & 0x800000) {
        igVec3f* out = &((igVec3f*)_vdata[18])[index];
        out->x = value->x;
        out->y = value->y;
        out->z = value->z;
    }
}

/* Copies element index of the format bit 23 vector set out when the format has it. */
void igVertexArray1_1::getTangent(int index, igVec3f* value) {
    if (_vertexFormat & 0x800000) {
        igVec3f* in = &((igVec3f*)_vdata[18])[index];
        value->x = in->x;
        value->y = in->y;
        value->z = in->z;
    }
}

/* Returns a pointer to element index of the format bit 23 vector set, or NULL without it. */
igVec3f* igVertexArray1_1::getTangentPointer(int index) {
    if (_vertexFormat & 0x800000) {
        return &((igVec3f*)_vdata[18])[index];
    }
    return NULL;
}

/* Frees the buffers of _vdata[16] and _vdata[15] (the format bits 20-21 data). */
void igVertexArray1_1::vfuncE8() {
    void**& vdata = _vdata;
    if (vdata[16]) {
        ig_free_block(vdata[16]);
        vdata[16] = NULL;
    }
    if (vdata[15]) {
        ig_free_block(vdata[15]);
        vdata[15] = NULL;
    }
}

/* Allocates _vdata[15] with format bits 20..21 words per vertex; returns the bytes allocated. */
int igVertexArray1_1::vfuncF0() {
    unsigned char words = (*getVertexFormat() & 0x300000) >> 20;
    int size = 0;
    if (words) {
        int bytes = _numVerts * (words * 4);
        void*& buffer = _vdata[15];
        buffer = _memPool->allocDefault(bytes);
        size += bytes;
    }
    _vdata[16] = NULL;
    return size;
}

/* Frees the format bit 22 and 23 vector sets (_vdata[17], _vdata[18]). */
void igVertexArray1_1::vfuncEC() {
    void**& vdata = _vdata;
    if (vdata[17]) {
        ig_free_block(vdata[17]);
        vdata[17] = NULL;
    }
    if (vdata[18]) {
        ig_free_block(vdata[18]);
        vdata[18] = NULL;
    }
}

/* Allocates the two extra igVec3f buffers the format asks for, _vdata[17] (bit 0x400000) and
   _vdata[18] (bit 0x800000); returns their bytes. */
#ifdef NON_MATCHING
int igVertexArray1_1::vfuncF4() {
    unsigned int format = *getVertexFormat();
    int size = 0;
    if (format & 0x400000) {
        void*& buffer = _vdata[17];
        int bytes = _numVerts * 12;
        buffer = _memPool->allocDefault(bytes);
        size += bytes;
    }
    if (format & 0x800000) {
        void*& buffer = _vdata[18];
        int bytes = _numVerts * 12;
        buffer = _memPool->allocDefault(bytes);
        size += bytes;
    }
    return size;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfuncF4__16igVertexArray1_1Fv);
#endif

extern "C" {
static int func_001A87E0(igVertexData* data, IG_VERTEX_COMPONENT_TYPE type, unsigned int index, int userID) {
    if (type == data->_componentType && index == data->_componentIndex) {
        return 1;
    }
    return 0;
}

static int func_001A8810(igVertexData* data, IG_VERTEX_COMPONENT_TYPE type, unsigned int index, int userID) {
    if (type == data->_componentType && userID == data->_userID && index == data->_componentIndex) {
        return 1;
    }
    return 0;
}
}

/* The first vertex data in list of component type type and set index (func_001A87E0 decides), or
   NULL. */
extern "C" igVertexData* func_001A8850(igVertexDataList* list, IG_VERTEX_COMPONENT_TYPE type, unsigned int index) {
    igVertexData* found = NULL;
    for (int i = 0; i < list->_count; i++) {
        igVertexData* data = ((igVertexData**)list->_data)[i];
        if (func_001A87E0(data, type, index, 0)) {
            found = data;
            break;
        }
    }
    return found;
}

/* The first vertex data in list of component type type, set index and user id userID
   (func_001A8810 decides), or NULL. */
extern "C" igVertexData* func_001A88C0(igVertexDataList* list, IG_VERTEX_COMPONENT_TYPE type, int userID, unsigned int index) {
    igVertexData* found = NULL;
    for (int i = 0; i < list->_count; i++) {
        igVertexData* data = ((igVertexData**)list->_data)[i];
        if (func_001A8810(data, type, index, userID)) {
            found = data;
            break;
        }
    }
    return found;
}

/* Returns the array's first vertex data of component type kind and set index, or NULL. An entry
   that is not an igVertexData is not skipped but read through a null pointer. */
#ifdef NON_MATCHING
void* func_001A8930(igVertexArray2* array, int kind, int index)
{
    int count = array->_objList->_count;
    igVertexData* result = NULL;
    for (int i = 0; i < count; i++) {
        igObject* item = ((igObject**)array->_objList->_data)[i];
        igVertexData* data;
        if (item && ig_object_is_of_type(item, igVertexData::_Meta)) {
            data = (igVertexData*)item;
        } else {
            data = NULL;
        }
        if (kind == data->_componentType && index == data->_componentIndex) {
            result = data;
            break;
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8930);
#endif

/* Collects the vertex data of an array that func_001ADF00 accepts into list. */
extern "C" void func_001A8A10(igVertexArray2* array, igRef<igVertexDataList> list) {
    func_00161BB0(list, 0);
    for (int i = 0; i < array->_objList->_count; i++) {
        igObject* item = ((igObject**)array->_objList->_data)[i];
        igVertexData* data;
        if (item && ig_object_is_of_type(item, igVertexData::_Meta)) {
            data = (igVertexData*)item;
        } else {
            data = NULL;
        }
        if (data && func_001ADF00(array, data)) {
            list->append(data);
        }
    }
}

/* Returns the vertex count of position set index (an igVec3fList or igVec4fList), 0 otherwise. */
int igVertexArray2::getVertexCount(int index) {
    igVertexData* data = (igVertexData*)func_001A8930(this, 1, index);
    if (data) {
        if (igVec3fList::_Meta == data->_data->getMeta()) {
            return data->_data->_count;
        }
        if (igVec4fList::_Meta == data->_data->getMeta()) {
            return data->_data->_count;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
/* Builds an internal igVertexArray in this array's format through an igVertexArray2Helper and
   copies every data set into it, element by element; 0 when either object can't be made.
   31 diffs: i/j colouring in two nested loops and one format reload (row). */
int igVertexArray2::configure(int prim, igIndexArray* indices, igPrimLengthArray* primLengths, igVisualContext* context) {
    igRef<igVertexArray> array(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
    if (!array) {
        return 0;
    }
    igRef<igVertexArray2Helper> helper(igVertexArray2Helper::instantiateFromPool(func_00160E30(this)), igTakeOver);
    if (!helper) {
        return 0;
    }
    helper->setVertexArray(this);
    unsigned int format = 0;
    helper->vfuncE0(&format);
    unsigned int count = getVertexCount(0);
    array->configure(&format, count, helper->vfunc64(), context);
    unsigned int i;
    unsigned int j;
    if (format & 1) {
        for (i = 0; i < count; i++) {
            array->setPosition(i, helper->vfunc70(i));
        }
    }
    if (format & 2) {
        for (i = 0; i < count; i++) {
            array->setNormal(i, helper->vfunc7C(i));
        }
    }
    if (format & 4) {
        for (i = 0; i < count; i++) {
            array->setColor(i, helper->vfuncA0(i));
        }
    }
    if ((unsigned char)((format & 0xF0) >> 4)) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < (unsigned char)((format & 0xF0) >> 4); j++) {
                array->setBlendWeight(j, i, helper->vfuncAC(j, i));
            }
        }
    }
    if ((unsigned char)((format & 0xF00) >> 8)) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < (unsigned char)((format & 0xF00) >> 8); j++) {
                array->setBlendMatrixIndex(j, i, helper->vfuncB4(j, i));
            }
        }
    }
    if (format & 0x800000) {
        for (i = 0; i < count; i++) {
            array->setTangent(i, helper->vfunc94(i));
        }
    }
    if (format & 0x400000) {
        for (i = 0; i < count; i++) {
            array->setBinormal(i, helper->vfunc88(i));
        }
    }
    unsigned char pointSize = (unsigned char)((format & 0x300000) >> 20);
    if (pointSize) {
        if (pointSize == 1) {
            for (i = 0; i < count; i++) {
                array->setPointSpriteSize(i, helper->vfuncC8(i));
            }
        } else if (pointSize == 2) {
            for (i = 0; i < count; i++) {
                igVec2f value;
                helper->vfuncD0(i, &value);
                array->setPointSpriteSize(i, value);
            }
        }
    }
    if ((unsigned char)((format & 0xF0000) >> 16)) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < (unsigned char)((format & 0xF0000) >> 16); j++) {
                array->setTextureCoord(j, i, helper->vfuncC0(j, i));
            }
        }
    }
    _internalBuffer = array;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", configure__14igVertexArray2FiP12igIndexArrayP17igPrimLengthArrayP15igVisualContext);
#endif

/* Unconfigures the stream and drops its vertex data list. */
void igVertexStream::unconfigure() {
    _isConfigured = false;
    _vertexDataList = NULL;
}

/* Builds the helper's igVertexArray2 for count vertices of the vertex format word, one
   igVertexData per part the format names (handbook 2.7). Returns count, or 0 when the
   array already exists. */
int igVertexArray2Helper::vfunc54(unsigned int* format, int count) {
    if (_vertexArray) {
        return 0;
    }
    igRef<igVertexArray2> array(igVertexArray2::instantiateFromPool(func_00160E30(this)), igTakeOver);
    _vertexArray = array;
    igRef<igVertexData> data(NULL, igTakeOver);
    if (*format & 1) {
        igRef<igVec3fList> list(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
        list->setCount(count, sizeof(igVec3f));
        data.instantiate(func_00160E30(this));
        data->setData(list);
        data->_componentType = (IG_VERTEX_COMPONENT_TYPE)1;
        array->_objList->append(data);
    }
    if (*format & 2) {
        igRef<igVec3fList> list(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
        list->setCount(count, sizeof(igVec3f));
        data.instantiate(func_00160E30(this));
        data->setData(list);
        data->_componentType = (IG_VERTEX_COMPONENT_TYPE)3;
        array->_objList->append(data);
    }
    if (*format & 4) {
        igRef<igVec4ucList> list(igVec4ucList::instantiateFromPool(func_00160E30(this)), igTakeOver);
        list->setCount(count, sizeof(igVec4uc));
        data.instantiate(func_00160E30(this));
        data->setData(list);
        data->_componentType = (IG_VERTEX_COMPONENT_TYPE)2;
        array->_objList->append(data);
    }
    if ((unsigned char)((*format & 0xF0000) >> 16)) {
        for (unsigned int i = 0; i < (unsigned char)((*format & 0xF0000) >> 16); i++) {
            igRef<igVec2fList> list(igVec2fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
            list->setCount(count, sizeof(igVec2f));
            data.instantiate(func_00160E30(this));
            data->setData(list);
            data->_componentType = (IG_VERTEX_COMPONENT_TYPE)4;
            data->_componentIndex = i;
            array->_objList->append(data);
        }
    }
    if ((unsigned char)((*format & 0xF0) >> 4)) {
        igRef<igFloatList> list(igFloatList::instantiateFromPool(func_00160E30(this)), igTakeOver);
        list->setCount(count * (unsigned char)((*format & 0xF0) >> 4), sizeof(float));
        data.instantiate(func_00160E30(this));
        data->setData(list);
        data->_componentType = (IG_VERTEX_COMPONENT_TYPE)5;
        data->_componentSize = (unsigned char)((*format & 0xF0) >> 4);
        array->_objList->append(data);
    }
    if ((unsigned char)((*format & 0xF00) >> 8)) {
        igRef<igUnsignedCharList> list(igUnsignedCharList::instantiateFromPool(func_00160E30(this)), igTakeOver);
        list->setCount(count * (unsigned char)((*format & 0xF00) >> 8), sizeof(unsigned char));
        data.instantiate(func_00160E30(this));
        data->setData(list);
        data->_componentType = (IG_VERTEX_COMPONENT_TYPE)6;
        data->_componentSize = (unsigned char)((*format & 0xF00) >> 8);
        array->_objList->append(data);
    }
    if ((unsigned char)((*format & 0x300000) >> 20)) {
        int kind = (unsigned char)((*format & 0x300000) >> 20);
        data.instantiate(func_00160E30(this));
        data->_componentType = (IG_VERTEX_COMPONENT_TYPE)9;
        if (kind == 1) {
            igRef<igFloatList> list(igFloatList::instantiateFromPool(func_00160E30(this)), igTakeOver);
            list->setCount(count, sizeof(float));
            data->setData(list);
        } else if (kind == 2) {
            igRef<igVec2fList> list(igVec2fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
            list->setCount(count, sizeof(igVec2f));
            data->setData(list);
        }
        array->_objList->append(data);
    }
    if (*format & 0x400000) {
        igRef<igVec3fList> list(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
        list->setCount(count, sizeof(igVec3f));
        data.instantiate(func_00160E30(this));
        data->setData(list);
        data->_componentType = (IG_VERTEX_COMPONENT_TYPE)7;
        array->_objList->append(data);
    }
    if (*format & 0x800000) {
        igRef<igVec3fList> list(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
        list->setCount(count, sizeof(igVec3f));
        data.instantiate(func_00160E30(this));
        data->setData(list);
        data->_componentType = (IG_VERTEX_COMPONENT_TYPE)8;
        array->_objList->append(data);
    }
    return count;
}


/* Sets the vertex stream's access mode (write only with flag 1, else read-write), giving the
   array a stream first when it has none. */
void igVertexArray2Helper::vfunc60(unsigned int flags) {
    IG_VERTEX_ACCESS_MODE mode = IG_VERTEX_ACCESS_READ_WRITE;
    if (flags & 1) {
        mode = IG_VERTEX_ACCESS_WRITE;
    }
    if (_vertexArray) {
        if (_vertexArray->_vertexStream) {
            _vertexArray->_vertexStream->_accessMode = mode;
        } else {
            igRef<igVertexStream> stream(igVertexStream::instantiateFromPool(func_00160E30(this)), igTakeOver);
            if (stream) {
                stream->_accessMode = mode;
                igVertexArray2* array = _vertexArray;
                array->_vertexStream = stream;
            }
        }
    }
}

/* Returns 1 when the array's vertex stream is write-only (IG_VERTEX_ACCESS_WRITE), else 0. */
int igVertexArray2Helper::vfunc64() {
    int result = 0;
    if (_vertexArray && _vertexArray->_vertexStream && _vertexArray->_vertexStream->_accessMode == 2) {
        result = 1;
    }
    return result;
}

/* Sets position index (kind 1); ignored outside the list. */
void igVertexArray2Helper::vfunc68(int index, const igVec3f* value) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 1, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        igVec3f* dst = &((igVec3f*)list->_data)[index];
        dst->x = value->x;
        dst->y = value->y;
        dst->z = value->z;
    }
}

/* Copies position index (kind 1) out. */
void igVertexArray2Helper::vfunc6C(int index, igVec3f* out) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 1, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    igVec3f* src = &((igVec3f*)list->_data)[index];
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
}

/* Returns a pointer to position index (kind 1). */
igVec3f* igVertexArray2Helper::vfunc70(int index) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 1, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    return &((igVec3f*)list->_data)[index];
}

/* Sets normal index (kind 3); ignored outside the list. */
void igVertexArray2Helper::vfunc74(int index, const igVec3f* value) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 3, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        igVec3f* dst = &((igVec3f*)list->_data)[index];
        dst->x = value->x;
        dst->y = value->y;
        dst->z = value->z;
    }
}

/* Copies normal index (kind 3) out. */
void igVertexArray2Helper::vfunc78(int index, igVec3f* out) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 3, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    igVec3f* src = &((igVec3f*)list->_data)[index];
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
}

/* Returns a pointer to normal index (kind 3). */
igVec3f* igVertexArray2Helper::vfunc7C(int index) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 3, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    return &((igVec3f*)list->_data)[index];
}

/* Sets element index of the kind 7 vector set (format bit 22); ignored outside the list. */
void igVertexArray2Helper::vfunc80(int index, const igVec3f* value) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 7, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        igVec3f* dst = &((igVec3f*)list->_data)[index];
        dst->x = value->x;
        dst->y = value->y;
        dst->z = value->z;
    }
}

/* Copies element index of the kind 7 vector set out. */
void igVertexArray2Helper::vfunc84(int index, igVec3f* out) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 7, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    igVec3f* src = &((igVec3f*)list->_data)[index];
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
}

/* Returns a pointer to element index of the kind 7 vector set. */
igVec3f* igVertexArray2Helper::vfunc88(int index) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 7, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    return &((igVec3f*)list->_data)[index];
}

/* Sets element index of the kind 8 vector set (format bit 23); ignored outside the list. */
void igVertexArray2Helper::vfunc8C(int index, const igVec3f* value) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 8, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        igVec3f* dst = &((igVec3f*)list->_data)[index];
        dst->x = value->x;
        dst->y = value->y;
        dst->z = value->z;
    }
}

/* Copies element index of the kind 8 vector set out. */
void igVertexArray2Helper::vfunc90(int index, igVec3f* out) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 8, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    igVec3f* src = &((igVec3f*)list->_data)[index];
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
}

/* Returns a pointer to element index of the kind 8 vector set. */
igVec3f* igVertexArray2Helper::vfunc94(int index) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 8, 0))->_data;
    igVec3fList* list;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        list = (igVec3fList*)data;
    } else {
        list = NULL;
    }
    return &((igVec3f*)list->_data)[index];
}

/* Sets colour index (kind 2) from four bytes, in an igUnsignedIntList or igVec4ucList. */
void igVertexArray2Helper::vfunc98(int index, igVec4uc colour) {
    igVertexData* vertexData = (igVertexData*)func_001A8930(_vertexArray, 2, 0);
    if (igUnsignedIntList::_Meta == vertexData->_data->getMeta()) {
        ((igUnsignedIntList*)vertexData->_data._ptr)->set(index, *(unsigned int*)&colour);
    } else if (igVec4ucList::_Meta == vertexData->_data->getMeta()) {
        ((igVec4ucList*)vertexData->_data._ptr)->set(index, colour);
    }
}

/* Sets colour index (kind 2) from a float colour, packed. */
void igVertexArray2Helper::vfunc9C(int index, const igVec4f* colour) {
    igVertexData* vertexData = (igVertexData*)func_001A8930(_vertexArray, 2, 0);
    if (igUnsignedIntList::_Meta == vertexData->_data->getMeta()) {
        igUnsignedIntList* list = (igUnsignedIntList*)vertexData->_data._ptr;
        list->set(index, ig_vec4f_pack_color(colour, 1));
    } else if (igVec4ucList::_Meta == vertexData->_data->getMeta()) {
        igVec4ucList* list = (igVec4ucList*)vertexData->_data._ptr;
        unsigned int packed = ig_vec4f_pack_color(colour, 1);
        list->set(index, *(igVec4uc*)&packed);
    }
}

/* Returns colour index (kind 2) as a packed word. */
unsigned int igVertexArray2Helper::vfuncA0(int index) {
    igVertexData* vertexData = (igVertexData*)func_001A8930(_vertexArray, 2, 0);
    if (igUnsignedIntList::_Meta == vertexData->_data->getMeta()) {
        return ((unsigned int*)vertexData->_data->_data)[index];
    }
    if (igVec4ucList::_Meta == vertexData->_data->getMeta()) {
        return ((unsigned int*)vertexData->_data->_data)[index];
    }
    return 0;
}

/* Returns colour index (kind 2) as floats. */
void igVertexArray2Helper::vfuncA4(int index, igVec4f* colour) {
    igVertexData* vertexData = (igVertexData*)func_001A8930(_vertexArray, 2, 0);
    if (igUnsignedIntList::_Meta == vertexData->_data->getMeta()) {
        func_001DCC60(colour, 1, ((unsigned int*)vertexData->_data->_data)[index]);
    } else if (igVec4ucList::_Meta == vertexData->_data->getMeta()) {
        func_001DCC60(colour, 1, ((unsigned int*)vertexData->_data->_data)[index]);
    }
}

/* Sets blend weight component of vertex index (kind 5), whichever float list type holds the
   weights; ignored outside the list. */
void igVertexArray2Helper::vfuncA8(int component, int index, float value) {
    igVertexData* data = (igVertexData*)func_001A8930(_vertexArray, 5, 0);
    if (igFloatList::_Meta == data->_data->getMeta()) {
        igDataList* list = data->_data;
        int offset = component + index * data->_componentSize;
        if (list->_count != 0 && offset >= 0 && offset < list->_count) {
            ((float*)list->_data)[offset] = value;
        }
    } else if (igVec2fList::_Meta == data->_data->getMeta()) {
        igDataList* list = data->_data;
        igVec2f* dst = &((igVec2f*)list->_data)[index];
        igVec2f v = *dst;
        v[component] = value;
        if (list->_count != 0 && index >= 0 && index < list->_count) {
            *dst = v;
        }
    } else if (igVec3fList::_Meta == data->_data->getMeta()) {
        igDataList* list = data->_data;
        igVec3f* dst = &((igVec3f*)list->_data)[index];
        igVec3f v = *dst;
        v[component] = value;
        if (list->_count != 0 && index >= 0 && index < list->_count) {
            *dst = v;
        }
    } else if (igVec4fList::_Meta == data->_data->getMeta()) {
        igDataList* list = data->_data;
        igVec4f* dst = &((igVec4f*)list->_data)[index];
        igVec4f v = *dst;
        v[component] = value;
        if (list->_count != 0 && index >= 0 && index < list->_count) {
            *dst = v;
        }
    }
}

/* Returns component of vertex index's blend weight (the first weight data set, a float, igVec2f,
   igVec3f or igVec4f list); 0 for other list types. */
#ifdef NON_MATCHING
float igVertexArray2Helper::vfuncAC(int component, int index) {
    igVertexData* data = (igVertexData*)func_001A8930(_vertexArray, 5, 0);
    if (igFloatList::_Meta == data->_data->getMeta()) {
        float* floats = (float*)data->_data->_data;
        int offset = component + index * data->_componentSize;
        return floats[offset];
    }
    if (igVec2fList::_Meta == data->_data->getMeta()) {
        igVec2f v = ((igVec2f*)data->_data->_data)[index];
        return v[component];
    }
    if (igVec3fList::_Meta == data->_data->getMeta()) {
        igVec3f v = ((igVec3f*)data->_data->_data)[index];
        return v[component];
    }
    if (igVec4fList::_Meta == data->_data->getMeta()) {
        igVec4f v = ((igVec4f*)data->_data->_data)[index];
        return v[component];
    }
    return 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfuncAC__20igVertexArray2HelperFii);
#endif

/* Sets blend index component of vertex index (kind 6); vfuncB4's setter twin. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfuncB0__20igVertexArray2HelperFiiUc);

/* Returns blend index component of vertex index (kind 6), from an igUnsignedCharList or a
   colour-style list; 0 for another list type. */
unsigned char igVertexArray2Helper::vfuncB4(int component, int index) {
    igVertexData* data = (igVertexData*)func_001A8930(_vertexArray, 6, 0);
    if (igUnsignedCharList::_Meta == data->_data->getMeta()) {
        unsigned char* bytes = (unsigned char*)data->_data->_data;
        int offset = component + index * data->_componentSize;
        return bytes[offset];
    }
    if (D_004726F8 == data->_data->getMeta()) {
        unsigned char* src = (unsigned char*)data->_data->_data + index * 3;
        unsigned char colour[3];
        colour[0] = src[0];
        colour[1] = src[1];
        colour[2] = src[2];
        return colour[component];
    }
    if (igVec4ucList::_Meta == data->_data->getMeta()) {
        unsigned char* src = (unsigned char*)data->_data->_data + index * 4;
        unsigned char colour[4];
        colour[0] = src[0];
        colour[1] = src[1];
        colour[2] = src[2];
        colour[3] = src[3];
        return colour[component];
    }
    return 0;
}

/* Sets texture coordinate index of set unit (kind 4); ignored outside the list. */
void igVertexArray2Helper::vfuncB8(int unit, int index, const igVec2f* value) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 4, unit))->_data;
    igVec2fList* list;
    if (data && ig_object_is_of_type(data, igVec2fList::_Meta)) {
        list = (igVec2fList*)data;
    } else {
        list = NULL;
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        igVec2f* dst = &((igVec2f*)list->_data)[index];
        dst->x = value->x;
        dst->y = value->y;
    }
}

/* Copies texture coordinate index of set unit (kind 4) out. */
void igVertexArray2Helper::vfuncBC(int unit, int index, igVec2f* out) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 4, unit))->_data;
    igVec2fList* list;
    if (data && ig_object_is_of_type(data, igVec2fList::_Meta)) {
        list = (igVec2fList*)data;
    } else {
        list = NULL;
    }
    igVec2f* src = &((igVec2f*)list->_data)[index];
    out->x = src->x;
    out->y = src->y;
}

/* Returns a pointer to texture coordinate index of set unit (kind 4). */
igVec2f* igVertexArray2Helper::vfuncC0(int unit, int index) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 4, unit))->_data;
    igVec2fList* list;
    if (data && ig_object_is_of_type(data, igVec2fList::_Meta)) {
        list = (igVec2fList*)data;
    } else {
        list = NULL;
    }
    return &((igVec2f*)list->_data)[index];
}

/* Sets element index of kind 9 when it is an igFloatList; ignored outside the list. */
void igVertexArray2Helper::vfuncC4(int index, float value) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 9, 0))->_data;
    igFloatList* list;
    if (data && ig_object_is_of_type(data, igFloatList::_Meta)) {
        list = (igFloatList*)data;
    } else {
        list = NULL;
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        ((float*)list->_data)[index] = value;
    }
}

/* Returns element index of kind 9 read as an igFloatList. */
float igVertexArray2Helper::vfuncC8(int index) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 9, 0))->_data;
    igFloatList* list;
    if (data && ig_object_is_of_type(data, igFloatList::_Meta)) {
        list = (igFloatList*)data;
    } else {
        list = NULL;
    }
    return ((float*)list->_data)[index];
}

/* Sets element index of kind 9 when it is an igVec2fList; ignored outside the list. */
void igVertexArray2Helper::vfuncCC(int index, const igVec2f* value) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 9, 0))->_data;
    igVec2fList* list;
    if (data && ig_object_is_of_type(data, igVec2fList::_Meta)) {
        list = (igVec2fList*)data;
    } else {
        list = NULL;
    }
    if (list->_count != 0 && index >= 0 && index < list->_count) {
        igVec2f* dst = &((igVec2f*)list->_data)[index];
        dst->x = value->x;
        dst->y = value->y;
    }
}

/* Copies element index of kind 9 read as an igVec2fList out. */
void igVertexArray2Helper::vfuncD0(int index, igVec2f* out) {
    igDataList* data = ((igVertexData*)func_001A8930(_vertexArray, 9, 0))->_data;
    igVec2fList* list;
    if (data && ig_object_is_of_type(data, igVec2fList::_Meta)) {
        list = (igVec2fList*)data;
    } else {
        list = NULL;
    }
    igVec2f* src = &((igVec2f*)list->_data)[index];
    out->x = src->x;
    out->y = src->y;
}

/* Returns the number of blend weights per vertex (kind 5's component count). */
int igVertexArray2Helper::vfunc58() {
    return func_001ABF80(func_001A8930(_vertexArray, 5, 0));
}

/* Returns the number of blend indices per vertex (kind 6's component count). */
int igVertexArray2Helper::vfunc5C() {
    return func_001AC0D0(func_001A8930(_vertexArray, 6, 0));
}

/* Copies the format's components of source's vertex srcIndex into vertex dstIndex of the
   helper's vertex array (header note). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfuncD8__20igVertexArray2HelperFiP13igVertexArrayiPUi);

/* Returns 0. */
int igVertexArray2Helper::vfuncDC() {
    return 0;
}

/* Fills the vertex format word from the vertex data sets the array has: positions (bit 0),
   normals (bit 1), colours (bit 2), the counts from slots 0x58 and 0x5C (bits 4..7 and 8..11),
   sets 8 and 7 (bits 23 and 22), set 9's kind (bits 20..21: 1 for an igFloatList, else 2) and
   the number of texture coordinate sets (bits 16..19). */
void igVertexArray2Helper::vfuncE0(unsigned int* format) {
    igVertexData* positions = (igVertexData*)func_001A8930(_vertexArray, 1, 0);
    igVertexData* normals = (igVertexData*)func_001A8930(_vertexArray, 3, 0);
    igVertexData* colors = (igVertexData*)func_001A8930(_vertexArray, 2, 0);
    igVertexData* weights = (igVertexData*)func_001A8930(_vertexArray, 5, 0);
    igVertexData* indices = (igVertexData*)func_001A8930(_vertexArray, 6, 0);
    igVertexData* set8 = (igVertexData*)func_001A8930(_vertexArray, 8, 0);
    igVertexData* set7 = (igVertexData*)func_001A8930(_vertexArray, 7, 0);
    igVertexData* set9 = (igVertexData*)func_001A8930(_vertexArray, 9, 0);
    if (positions) {
        *format |= 1;
    }
    if (normals) {
        *format |= 2;
    }
    if (colors) {
        *format |= 4;
    }
    if (weights) {
        unsigned char count = vfunc58();
        *format &= ~0xF0;
        *format |= count << 4;
    }
    if (indices) {
        unsigned char count = vfunc5C();
        *format &= ~0xF00;
        *format |= count << 8;
    }
    if (set8) {
        *format |= 0x800000;
    }
    if (set7) {
        *format |= 0x400000;
    }
    if (set9) {
        igDataList* data = set9->_data;
        igFloatList* list;
        if (data && ig_object_is_of_type(data, igFloatList::_Meta)) {
            list = (igFloatList*)data;
        } else {
            list = NULL;
        }
        /* the game computes the kind twice, for this test and for the store */
        if ((unsigned char)(list ? 1 : 2)) {
            *format &= ~0x300000;
            *format |= (unsigned char)(list ? 1 : 2) << 20;
        } else {
            *format &= ~0x300000;
        }
    }
    int sets = 0;
    while (func_001A8930(_vertexArray, 4, sets)) {
        sets++;
    }
    *format &= ~0xF0000;
    *format |= (unsigned char)sets << 16;
}

/* The component count of a position or normal data set. */
extern "C" int func_001ABF80(void* entry) {
    igVertexData* data = (igVertexData*)entry;
    if (igFloatList::_Meta == data->_data->getMeta() || igCharList::_Meta == data->_data->getMeta() ||
        igUnsignedCharList::_Meta == data->_data->getMeta() || igShortList::_Meta == data->_data->getMeta() ||
        igUnsignedShortList::_Meta == data->_data->getMeta()) {
        return data->_componentSize;
    }
    if (igVec2fList::_Meta == data->_data->getMeta()) {
        return 2;
    }
    if (igVec3fList::_Meta == data->_data->getMeta()) {
        return 3;
    }
    if (igVec4fList::_Meta == data->_data->getMeta()) {
        return 4;
    }
    return 0;
}

/* The byte count of a colour data set's components. */
extern "C" int func_001AC0D0(void* entry) {
    igVertexData* data = (igVertexData*)entry;
    if (igUnsignedCharList::_Meta == data->_data->getMeta()) {
        return data->_componentSize;
    }
    if (D_004726F8 == data->_data->getMeta()) {
        return 3;
    }
    if (igVec4ucList::_Meta == data->_data->getMeta()) {
        return 4;
    }
    return 0;
}

/* Stores the smallest component over all elements of vertex data kind (set index) in *result,
   1e23 when the kind has none. */
void igVertexArray2Helper::vfuncE4(int kind, float* result, int index) {
    igVertexData* data = (igVertexData*)func_001A8930(_vertexArray, kind, index);
    *result = 1e23f;
    igDataList* list = data->_data;
    igFloatList* floats;
    if (list && ig_object_is_of_type(list, igFloatList::_Meta)) {
        floats = (igFloatList*)list;
    } else {
        floats = NULL;
    }
    list = data->_data;
    igVec2fList* vec2s;
    if (list && ig_object_is_of_type(list, igVec2fList::_Meta)) {
        vec2s = (igVec2fList*)list;
    } else {
        vec2s = NULL;
    }
    list = data->_data;
    igVec3fList* vec3s;
    if (list && ig_object_is_of_type(list, igVec3fList::_Meta)) {
        vec3s = (igVec3fList*)list;
    } else {
        vec3s = NULL;
    }
    list = data->_data;
    igVec4fList* vec4s;
    float x;
    float y;
    float z;
    if (list && ig_object_is_of_type(list, igVec4fList::_Meta)) {
        vec4s = (igVec4fList*)list;
    } else {
        vec4s = NULL;
    }
    switch (kind) {
    case 1:
    case 3:
    case 7:
    case 8:
        if (vec3s) {
            int i;
            int count = data->_data->_count;
            x = 1e23f;
            y = x;
            z = x;
            for (i = 0; i < count; i++) {
                igVec3f* v = &((igVec3f*)vec3s->_data)[i];
                if (x > v->x) x = v->x;
                if (y > v->y) y = v->y;
                if (z > v->z) z = v->z;
            }
            *result = x < y ? x : y;
            *result = *result < z ? *result : z;
        }
        break;
    case 4:
        if (vec2s) {
            int count = data->_data->_count;
            float x = 1e23f;
            float y = x;
            for (int i = 0; i < count; i++) {
                igVec2f* v = &((igVec2f*)vec2s->_data)[i];
                if (x > v->x) x = v->x;
                if (y > v->y) y = v->y;
            }
            *result = x < y ? x : y;
        }
        break;
    case 5:
    case 9:
        if (floats) {
            int count = data->_data->_count;
            float m = 1e23f;
            for (int i = 0; i < count; i++) {
                float v = ((float*)floats->_data)[i];
                m = m < v ? m : v;
            }
            *result = m;
        } else if (vec2s) {
            int count = data->_data->_count;
            x = 1e23f;
            y = x;
            for (int i = 0; i < count; i++) {
                igVec2f* v = &((igVec2f*)vec2s->_data)[i];
                if (x > v->x) x = v->x;
                if (y > v->y) y = v->y;
            }
            *result = x < y ? x : y;
        } else if (vec3s) {
            int count = data->_data->_count;
            x = 1e23f;
            y = x;
            z = x;
            for (int i = 0; i < count; i++) {
                igVec3f* v = &((igVec3f*)vec3s->_data)[i];
                if (x > v->x) x = v->x;
                if (y > v->y) y = v->y;
                if (z > v->z) z = v->z;
            }
            *result = x < y ? x : y;
            *result = *result < z ? *result : z;
        } else if (vec4s) {
            int count = data->_data->_count;
            float x = 1e23f;
            float y = x;
            float z = x;
            float w = x;
            for (int i = 0; i < count; i++) {
                igVec4f* v = &((igVec4f*)vec4s->_data)[i];
                if (x > v->x) x = v->x;
                if (y > v->y) y = v->y;
                if (z > v->z) z = v->z;
                if (w > v->w) w = v->w;
            }
            *result = x < y ? x : y;
            *result = *result < z ? *result : z;
            *result = *result < w ? *result : w;
        }
        break;
    }
}

/* Stores the largest component over all elements of vertex data kind (set index) in *result,
   -1e23 when the kind has none. */
void igVertexArray2Helper::vfuncE8(int kind, float* result, int index) {
    igVertexData* data = (igVertexData*)func_001A8930(_vertexArray, kind, index);
    *result = -1e23f;
    igDataList* list = data->_data;
    igFloatList* floats;
    if (list && ig_object_is_of_type(list, igFloatList::_Meta)) {
        floats = (igFloatList*)list;
    } else {
        floats = NULL;
    }
    list = data->_data;
    igVec2fList* vec2s;
    if (list && ig_object_is_of_type(list, igVec2fList::_Meta)) {
        vec2s = (igVec2fList*)list;
    } else {
        vec2s = NULL;
    }
    list = data->_data;
    igVec3fList* vec3s;
    if (list && ig_object_is_of_type(list, igVec3fList::_Meta)) {
        vec3s = (igVec3fList*)list;
    } else {
        vec3s = NULL;
    }
    list = data->_data;
    igVec4fList* vec4s;
    float x;
    float y;
    float z;
    if (list && ig_object_is_of_type(list, igVec4fList::_Meta)) {
        vec4s = (igVec4fList*)list;
    } else {
        vec4s = NULL;
    }
    switch (kind) {
    case 1:
    case 3:
    case 7:
    case 8:
        if (vec3s) {
            int i;
            int count = data->_data->_count;
            x = -1e23f;
            y = x;
            z = x;
            for (i = 0; i < count; i++) {
                igVec3f* v = &((igVec3f*)vec3s->_data)[i];
                if (x < v->x) x = v->x;
                if (y < v->y) y = v->y;
                if (z < v->z) z = v->z;
            }
            *result = x > y ? x : y;
            *result = *result > z ? *result : z;
        }
        break;
    case 4:
        if (vec2s) {
            int count = data->_data->_count;
            float x = -1e23f;
            float y = x;
            for (int i = 0; i < count; i++) {
                igVec2f* v = &((igVec2f*)vec2s->_data)[i];
                if (x < v->x) x = v->x;
                if (y < v->y) y = v->y;
            }
            *result = x > y ? x : y;
        }
        break;
    case 5:
    case 9:
        if (floats) {
            int count = data->_data->_count;
            float m = -1e23f;
            for (int i = 0; i < count; i++) {
                float v = ((float*)floats->_data)[i];
                m = m > v ? m : v;
            }
            *result = m;
        } else if (vec2s) {
            int count = data->_data->_count;
            x = -1e23f;
            y = x;
            for (int i = 0; i < count; i++) {
                igVec2f* v = &((igVec2f*)vec2s->_data)[i];
                if (x < v->x) x = v->x;
                if (y < v->y) y = v->y;
            }
            *result = x > y ? x : y;
        } else if (vec3s) {
            int count = data->_data->_count;
            x = -1e23f;
            y = x;
            z = x;
            for (int i = 0; i < count; i++) {
                igVec3f* v = &((igVec3f*)vec3s->_data)[i];
                if (x < v->x) x = v->x;
                if (y < v->y) y = v->y;
                if (z < v->z) z = v->z;
            }
            *result = x > y ? x : y;
            *result = *result > z ? *result : z;
        } else if (vec4s) {
            int count = data->_data->_count;
            float x = -1e23f;
            float y = x;
            float z = x;
            float w = x;
            for (int i = 0; i < count; i++) {
                igVec4f* v = &((igVec4f*)vec4s->_data)[i];
                if (x < v->x) x = v->x;
                if (y < v->y) y = v->y;
                if (z < v->z) z = v->z;
                if (w < v->w) w = v->w;
            }
            *result = x > y ? x : y;
            *result = *result > z ? *result : z;
            *result = *result > w ? *result : w;
        }
        break;
    }
}

#ifdef NON_MATCHING
/* hand. One quantize step of vfuncEC: value scaled to a fixed-point int, appended to the
   one list made for the size and sign, then the rounding error kept when larger. */
#define QUANTIZE(value) \
    { \
        float v_ = (value); \
        int q_ = (int)((float)(1 << shift) * (v_ + (float)(1 << intBits))); \
        if (chars) { \
            chars->append(q_); \
        } else if (uchars) { \
            uchars->append(q_); \
        } else if (shorts) { \
            shorts->igTDataList<short>::append(q_); \
        } else if (ushorts) { \
            ushorts->append(q_); \
        } \
        int b_ = q_ + exponent; \
        float e_ = v_ - (*(float*)&b_ - (float)bias); \
        float m_ = maxError < 0.0f ? -maxError : maxError; \
        float a_ = e_ < 0.0f ? -e_ : e_; \
        if (a_ > m_) { \
            maxError = e_; \
        } \
    }

float igVertexArray2Helper::vfuncEC(int kind, int size, bool isSigned, int shift, int index) {
    igVertexData* data = (igVertexData*)func_001A8930(_vertexArray, kind, index);
    igFloatList* floats = igDynamicCast<igFloatList>(data->_data);
    igVec2fList* vec2s = igDynamicCast<igVec2fList>(data->_data);
    igVec3fList* vec3s = igDynamicCast<igVec3fList>(data->_data);
    igVec4fList* vec4s = igDynamicCast<igVec4fList>(data->_data);
    float maxError = 0.0f;
    igRef<igCharList> chars((igCharList*)NULL);
    igRef<igUnsignedCharList> uchars((igUnsignedCharList*)NULL);
    igRef<igShortList> shorts((igShortList*)NULL);
    igRef<igUnsignedShortList> ushorts((igUnsignedShortList*)NULL);
    if (size == 1 && isSigned) {
        chars.instantiate(NULL, igTakeReference());
    } else if (size == 1 && !isSigned) {
        uchars.instantiate(NULL, igTakeReference());
    } else if (size == 2 && isSigned) {
        shorts.instantiate(NULL, igTakeReference());
    } else if (size == 2 && !isSigned) {
        ushorts.instantiate(NULL, igTakeReference());
    }
    int bits = size * 8;
    if (bits < shift + isSigned) {
        shift = 2;
    }
    int intBits = bits - isSigned - shift;
    int exponent = (150 - shift) << 23;
    unsigned int bias = (1 << (23 - shift)) + (isSigned ? 1 << intBits : 0);
    if (floats) {
        for (int i = 0; i < floats->_count; i++) {
            float value = ((float*)floats->_data)[i];
            int q = (int)((float)(1 << shift) * (value + (float)(1 << intBits)));
            if (chars) {
                chars->append(q);
            } else if (uchars) {
                uchars->append(q);
                q = (unsigned char)q;
            } else if (shorts) {
                shorts->igTDataList<short>::append(q);
            } else if (ushorts) {
                ushorts->append(q);
                q = (unsigned short)q;
            }
            int b = q + exponent;
            float error = value - (*(float*)&b - (float)bias);
            float m = maxError < 0.0f ? -maxError : maxError;
            float a = error < 0.0f ? -error : error;
            if (a > m) {
                maxError = error;
            }
        }
    } else if (vec2s) {
        int k;
        int i;
        for (i = 0; i < vec2s->_count; i++) {
            for (k = 0; k < 2; k++) {
                QUANTIZE(vec2s->get(i)[k]);
            }
        }
        data->_componentSize = 2;
    } else if (vec3s) {
        int k;
        int i;
        for (i = 0; i < vec3s->_count; i++) {
            for (k = 0; k < 3; k++) {
                QUANTIZE(vec3s->get(i)[k]);
            }
        }
        data->_componentSize = 3;
    } else if (vec4s) {
        for (int i = 0; i < vec4s->_count; i++) {
            for (int k = 0; k < 4; k++) {
                QUANTIZE(vec4s->get(i)[k]);
            }
        }
        data->_componentSize = 4;
    }
    if (chars) {
        data->_data = chars;
    } else if (uchars) {
        data->_data = uchars;
    } else if (shorts) {
        data->_data = shorts;
    } else if (ushorts) {
        data->_data = ushorts;
    }
    data->_componentFraction = shift;
    return maxError;
}

#undef QUANTIZE
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfuncEC__20igVertexArray2HelperFiibii);
#endif

/* igRef<igUnsignedShortList>'s destructor: releases the held list and frees the igRef itself
   when the delete flag is set. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADB10);

/* The list classes vertex data kind 1 (positions) may use, NULL-terminated, filled on first use
   (checked by func_001ADF00). */
extern "C" igMetaObject** func_001ADB90() {
    static char initialized;
    static igMetaObject* table[5];
    if (!initialized) {
        initialized = 1;
        table[0] = igVec3fList::_Meta;
        table[1] = igCharList::_Meta;
        table[2] = igUnsignedCharList::_Meta;
        table[3] = igShortList::_Meta;
        table[4] = igUnsignedShortList::_Meta;
    }
    return table;
}

/* The list classes vertex data kind 2 (colours) may use: igUnsignedIntList or igVec4ucList,
   NULL-terminated. */
extern "C" igMetaObject** func_001ADC00() {
    static char initialized;
    static igMetaObject* table[2];
    if (!initialized) {
        initialized = 1;
        table[0] = igUnsignedIntList::_Meta;
        table[1] = igVec4ucList::_Meta;
    }
    return table;
}

/* The list classes vertex data kind 3 (normals) may use, NULL-terminated, filled on first use. */
extern "C" igMetaObject** func_001ADC40() {
    static char initialized;
    static igMetaObject* table[5];
    if (!initialized) {
        initialized = 1;
        table[0] = igVec3fList::_Meta;
        table[1] = igCharList::_Meta;
        table[2] = igUnsignedCharList::_Meta;
        table[3] = igShortList::_Meta;
        table[4] = igUnsignedShortList::_Meta;
    }
    return table;
}

/* The list classes vertex data kind 4 (texture coordinates) may use, NULL-terminated, filled on
   first use. */
extern "C" igMetaObject** func_001ADCB0() {
    static char initialized;
    static igMetaObject* table[5];
    if (!initialized) {
        initialized = 1;
        table[0] = igVec2fList::_Meta;
        table[1] = igCharList::_Meta;
        table[2] = igUnsignedCharList::_Meta;
        table[3] = igShortList::_Meta;
        table[4] = igUnsignedShortList::_Meta;
    }
    return table;
}

/* The list classes vertex data kind 5 (blend weights) may use, NULL-terminated, filled on first
   use. */
extern "C" igMetaObject** func_001ADD20() {
    static char initialized;
    static igMetaObject* table[8];
    if (!initialized) {
        table[0] = igFloatList::_Meta;
        table[1] = igVec2fList::_Meta;
        table[2] = igVec3fList::_Meta;
        table[3] = igVec4fList::_Meta;
        table[4] = igCharList::_Meta;
        table[5] = igUnsignedCharList::_Meta;
        table[6] = igShortList::_Meta;
        table[7] = igUnsignedShortList::_Meta;
        initialized = 1;
    }
    return table;
}

/* The list classes vertex data kind 6 (blend indices) may use, NULL-terminated, filled on first
   use. */
extern "C" igMetaObject** func_001ADDC0() {
    static char initialized;
    static igMetaObject* table[3];
    if (!initialized) {
        table[0] = igUnsignedCharList::_Meta;
        table[1] = D_004726F8;
        table[2] = igVec4ucList::_Meta;
        initialized = 1;
    }
    return table;
}

/* The list classes vertex data kind 7 may use (igVec3fList only), NULL-terminated. */
extern "C" igMetaObject** func_001ADE10() {
    static char initialized;
    static igMetaObject* table[1];
    if (!initialized) {
        table[0] = igVec3fList::_Meta;
        initialized = 1;
    }
    return table;
}

/* The list classes vertex data kind 8 may use (igVec3fList only), NULL-terminated. */
extern "C" igMetaObject** func_001ADE40() {
    static char initialized;
    static igMetaObject* table[1];
    if (!initialized) {
        table[0] = igVec3fList::_Meta;
        initialized = 1;
    }
    return table;
}

/* The list classes vertex data kind 9 may use, NULL-terminated, filled on first use. */
extern "C" igMetaObject** func_001ADE70() {
    static char initialized;
    static igMetaObject* table[6];
    if (!initialized) {
        table[0] = igFloatList::_Meta;
        table[1] = igVec2fList::_Meta;
        table[2] = igCharList::_Meta;
        table[3] = igUnsignedCharList::_Meta;
        table[4] = igShortList::_Meta;
        table[5] = igUnsignedShortList::_Meta;
        initialized = 1;
    }
    return table;
}

/* The list classes vertex data kind 10 may use (the table D_00471DC0). */
extern "C" igMetaObject** func_001ADEF0() {
    return D_00471DC0;
}

/* Whether the vertex data's list class is one of those its component type allows. */
extern "C" bool func_001ADF00(igVertexArray2* array, igVertexData* data) {
    igMetaObject** metas = NULL;
    switch (data->_componentType) {
    case 1:
        metas = func_001ADB90();
        break;
    case 2:
        metas = func_001ADC00();
        break;
    case 3:
        metas = func_001ADC40();
        break;
    case 4:
        metas = func_001ADCB0();
        break;
    case 5:
        metas = func_001ADD20();
        break;
    case 6:
        metas = func_001ADDC0();
        break;
    case 7:
        metas = func_001ADE10();
        break;
    case 8:
        metas = func_001ADE40();
        break;
    case 9:
        metas = func_001ADE70();
        break;
    case 10:
        metas = func_001ADEF0();
        break;
    }
    igMetaObject* meta;
    while ((meta = *metas) != NULL) {
        if (meta == data->_data->getMeta()) {
            return true;
        }
        metas++;
    }
    return false;
}

/* Writes the union of two vertex formats to out: the OR of the flag bits, with the larger of
   each count (blend weights, blend indices, texture-coordinate sets). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AE030);

/* Writes what two vertex formats share to out: the AND of the flag bits, with the smaller of
   each count (blend weights, blend indices, texture-coordinate sets). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AE0F0);

extern igMemoryPool* D_00471DD0; /* driver data pool override */
extern igMemoryPool* D_00471DD8; /* vertex pool override */
extern igMemoryPool* D_00471DE0; /* internal pool override */
extern igMemoryPool* D_00471DE8; /* temporary pool override */
extern igMemoryPool* D_00471DF0; /* image pool override */
extern igMemoryPool* D_00471DF8; /* texture pool override */
extern igMemoryPool* D_00471E00; /* statistics pool override */
extern igMemoryPool* D_00471E08; /* list pool override */
extern "C" igMemoryPool* ig_visual_context_get_internal_memory_pool(igVisualContext* context);
extern "C" igMemoryPool* ig_visual_context_get_list_memory_pool(igVisualContext* context);

/* Sets up the context's memory pools: each takes its global override when set, else the
   numbered system pool when it differs from pool 0, else this object's pool; then makes the
   timer and the custom state lists. */
void igVisualContext::allocateFields(int arg) {
    igObject::allocateFields(arg);
    if (D_00471DD0) {
        _driverDataMemoryPool = D_00471DD0;
    } else if (func_00159600(0x11) != func_00159600(0)) {
        _driverDataMemoryPool = func_00159600(0x11);
    } else {
        _driverDataMemoryPool = func_00160E30(this);
    }
    if (D_00471DD8) {
        _vertexMemoryPool = D_00471DD8;
    } else if (func_00159600(8) != func_00159600(0)) {
        _vertexMemoryPool = func_00159600(8);
    } else {
        _vertexMemoryPool = func_00160E30(this);
    }
    if (D_00471DE0) {
        _internalMemoryPool = D_00471DE0;
    } else {
        _internalMemoryPool = func_00160E30(this);
    }
    if (D_00471DE8) {
        _temporaryMemoryPool = D_00471DE8;
    } else if (func_00159600(7) != func_00159600(0)) {
        _temporaryMemoryPool = func_00159600(7);
    } else {
        _temporaryMemoryPool = func_00160E30(this);
    }
    if (D_00471DF0) {
        _imageMemoryPool = D_00471DF0;
    } else if (func_00159600(0x17) != func_00159600(0)) {
        _imageMemoryPool = func_00159600(0x17);
    } else {
        _imageMemoryPool = func_00160E30(this);
    }
    if (D_00471DF8) {
        _textureMemoryPool = D_00471DF8;
    } else if (func_00159600(10) != func_00159600(0)) {
        _textureMemoryPool = func_00159600(10);
    } else {
        _textureMemoryPool = func_00160E30(this);
    }
    if (D_00471E00) {
        _statisticsMemoryPool = D_00471E00;
    } else {
        _statisticsMemoryPool = func_00160E30(this);
    }
    if (D_00471E08) {
        _listMemoryPool = D_00471E08;
    } else if (func_00159600(6) != func_00159600(0)) {
        _listMemoryPool = func_00159600(6);
    } else {
        _listMemoryPool = func_00160E30(this);
    }
    _timer = igTimer::instantiateFromPool(ig_visual_context_get_internal_memory_pool(this));
    _timer->resetAndStart();
    _customStates.instantiate(ig_visual_context_get_list_memory_pool(this));
    _customFields.instantiate(ig_visual_context_get_list_memory_pool(this));
}

/* Setup after construction: appends the context to the global context list D_00471DC8 (made on
   first use) and records its index there, then reads the frame-rate display flags from the
   registry. */
void igVisualContext::setUp(int arg) {
    igObject::setUp(arg);
    if (D_00471DC8 == NULL) {
        D_00471DC8 = igVisualContextList::instantiateFromPool(func_001523F0());
    }
    _contextIndex = D_00471DC8->_count;
    igVisualContextList* list = D_00471DC8;
    int index = list->getCount();
    if (index < list->getCapacity()) {
        list->_count++;
    } else {
        func_0013A480(list, index + 1, sizeof(igVisualContext*));
    }
    ((igVisualContext**)list->_data)[index] = this;
    igRegistry* registry = D_00470908->_registry;
    bool showFrameRate = _showFrameRate;
    bool commandLineFrameRate = _commandLineFrameRate;
    func_0023DA30(registry, 4, D_004350F0, &showFrameRate, showFrameRate, 1);
    func_0023DA30(registry, 4, D_00435100, &commandLineFrameRate, commandLineFrameRate, 1);
    _showFrameRate = showFrameRate;
    _commandLineFrameRate = commandLineFrameRate;
}

/* Teardown: releases the timer and takes the context out of the global context list, freeing the
   list when it becomes empty. */
void igVisualContext::tearDown() {
    igRef<igTimer>::release(_timer);
    int index = D_00471DC8->find(this);
    if (index >= 0) {
        func_0013AA20(D_00471DC8, index);
    }
    if (D_00471DC8->_count == 0) {
        igObjectRef::release(D_00471DC8);
        D_00471DC8 = NULL;
    }
    igObject::destruct();
}

/* Empty in the base class. */
void igVisualContext::vfunc84() {
}

/* Returns the context's driver data memory pool. */
extern "C" igMemoryPool* ig_visual_context_get_driver_data_memory_pool(igVisualContext* context) {
    return context->_driverDataMemoryPool;
}

/* Returns the context's vertex memory pool. */
extern "C" igMemoryPool* ig_visual_context_get_vertex_memory_pool(igVisualContext* context) {
    return context->_vertexMemoryPool;
}

/* Returns the context's internal memory pool. */
extern "C" igMemoryPool* ig_visual_context_get_internal_memory_pool(igVisualContext* context) {
    return context->_internalMemoryPool;
}

/* Returns the context's image memory pool. */
extern "C" igMemoryPool* ig_visual_context_get_image_memory_pool(igVisualContext* context) {
    return context->_imageMemoryPool;
}

/* Returns the context's statistics memory pool. */
extern "C" igMemoryPool* ig_visual_context_get_statistics_memory_pool(igVisualContext* context) {
    return context->_statisticsMemoryPool;
}

/* Returns the context's list memory pool. */
extern "C" igMemoryPool* ig_visual_context_get_list_memory_pool(igVisualContext* context) {
    return context->_listMemoryPool;
}

extern "C" igResult ig_matrix44f_invert(igMatrix44f* dst, const igMatrix44f* src);
extern "C" void ig_matrix44f_set_translation(igMatrix44f* matrix, const igVec3f* translation);

/* Sets the blend (skinning) matrices, grows the _inverseTranspose buffer to count when needed
   and fills it with each matrix's inverse (ig_matrix44f_invert) with the translation cleared,
   transposed (ig_matrix44f_transpose), then bumps _blendIndex. */
void igVisualContext::setBlendMatrices(unsigned int count, igMatrix44f* matrices) {
    _blendMatricesCount = count;
    _blendMatrices = matrices;
    if (_inverseTransposeCount < count) {
        if (_inverseTranspose) {
            func_00160D80(this, _inverseTranspose);
            _inverseTranspose = NULL;
        }
        _inverseTranspose = (igMatrix44f*)func_00160BE0(this, count * sizeof(igMatrix44f), 0x10);
        _inverseTransposeCount = count;
    }
    igMatrix44f* inverse = _inverseTranspose;
    for (unsigned int i = 0; i < count; i++) {
        ig_matrix44f_invert(inverse, (igMatrix44f*)_blendMatrices + i);
        igVec3f zero;
        zero.set(0.0f, 0.0f, 0.0f);
        ig_matrix44f_set_translation(inverse, &zero);
        ig_matrix44f_transpose(inverse);
        inverse++;
    }
    _blendIndex++;
}

/* Returns the number of blend matrices last set through slot 0x308. */
int igVisualContext::getBlendMatricesCount() {
    return _blendMatricesCount;
}

extern "C" void* operator_new(size_t size);
extern "C" void ig_vec3f_transform_vector(igVec3f* out, const igVec3f* in, igMatrix44f* matrix);

/* Software skinning: returns a new vertex array with source's format minus the weight and index
   fields, its colours and texture coordinates copied, its positions blended by the blend
   matrices and their weights, and its normals blended the same way and renormalised. NULL when
   source is NULL. */
igVertexArray* igVisualContext::vfunc438(igVertexArray* source) {
    if (source) {
        igVertexArray* copy = igVertexArray::instantiateFromPool(ig_visual_context_get_vertex_memory_pool(this));
        igVertexFormat format;
        format._value = *source->getVertexFormat();
        format._value &= ~0xF0;
        format._value &= ~0xF00;
        int count = source->_numVerts;
        copy->configure(&format._value, count, source->_usageFlags, this);
        if (format._value & 4) {
            for (int v = 0; v < count; v++) {
                copy->setColor(v, source->getColor(v));
            }
        }
        for (int unit = 0; unit < (unsigned char)((format._value & 0xF0000) >> 16); unit++) {
            for (int v = 0; v < count; v++) {
                copy->setTextureCoord(unit, v, source->getTextureCoordPointer(unit, v));
            }
        }
        int weights = (unsigned char)((*source->getVertexFormat() & 0xF0) >> 4);
        for (int i = 0; i < count; i++) {
            igVec3f* src = source->getPositionPointer(i);
            igVec3f pos;
            pos[0] = (*src)[0];
            pos[1] = (*src)[1];
            pos[2] = (*src)[2];
            for (int w = 0; w < weights; w++) {
                float weight = source->getBlendWeight(w, i);
                if (weight > 0.0f) {
                    unsigned char index = source->getBlendMatrixIndex(w, i);
                    igVec3f t;
                    ig_vec3f_transform_point(&t, src, (igMatrix44f*)_blendMatrices + index);
                    t[0] -= (*src)[0];
                    t[1] -= (*src)[1];
                    t[2] -= (*src)[2];
                    t[0] *= weight;
                    t[1] *= weight;
                    t[2] *= weight;
                    pos[0] += t[0];
                    pos[1] += t[1];
                    pos[2] += t[2];
                }
            }
            copy->setPosition(i, &pos);
        }
        if (format._value & 2) {
            igMatrix44f* normalMatrices = (igMatrix44f*)operator_new(_blendMatricesCount * sizeof(igMatrix44f));
            for (int m = 0; m < _blendMatricesCount; m++) {
                igMatrix44f* matrix = normalMatrices + m;
                ig_matrix44f_invert(matrix, (igMatrix44f*)_blendMatrices + m);
                ig_matrix44f_transpose(matrix);
            }
            for (int i = 0; i < count; i++) {
                igVec3f* src = source->getNormalPointer(i);
                igVec3f n;
                n[0] = (*src)[0];
                n[1] = (*src)[1];
                n[2] = (*src)[2];
                for (int w = 0; w < weights; w++) {
                    float weight = source->getBlendWeight(w, i);
                    if (weight > 0.0f) {
                        unsigned char index = source->getBlendMatrixIndex(w, i);
                        igVec3f t;
                        ig_vec3f_transform_vector(&t, src, normalMatrices + index);
                        t[0] -= (*src)[0];
                        t[1] -= (*src)[1];
                        t[2] -= (*src)[2];
                        t[0] *= weight;
                        t[1] *= weight;
                        t[2] *= weight;
                        n[0] += t[0];
                        n[1] += t[1];
                        n[2] += t[2];
                    }
                }
                float scale = 1.0f / sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
                n[0] *= scale;
                n[1] *= scale;
                n[2] *= scale;
                copy->setNormal(i, &n);
            }
            ig_free_block(normalMatrices);
        }
        return copy;
    }
    return NULL;
}

extern "C" const char D_00435118[]; /* "shadingMode" */
extern "C" const char D_00435128[]; /* "cullEnable" */
extern "C" const char D_00435138[]; /* "cullMode" */
extern "C" const char D_00435148[];

/* Resets groups of render state to defaults, one group per flag bit: 1 lighting, 2 material, 4
   texture units, 8 blending, 0x80 stencil, 0x10 fog, 0x20 masks, clear values and shading mode,
   0x40 alpha test, culling, depth, dither, scissor and the vertex array 2 slots. Shading and
   cull modes come from the registry. */
void igVisualContext::resetState(int flags) {
    igRegistry* registry = D_00470908->_registry;
    int shadingMode;
    bool cullEnable;
    int cullMode;
    int mode;
    unsigned int mask;
    if (flags & 1) {
        setLightingEnabled(false);
        setNormalizeNormalsState(false);
        igVec4f zero(0.0f, 0.0f, 0.0f, 0.0f);
        setSceneAmbient(&zero);
    }
    if (flags & 2) {
        igVec4f white(1.0f, 1.0f, 1.0f, 1.0f);
        setColor(&white);
        setMaterialShininess(0.0f);
        igVec4f diffuse(1.0f, 1.0f, 1.0f, 1.0f);
        setMaterialDiffuse(diffuse);
        igVec4f emission(0.0f, 0.0f, 0.0f, 1.0f);
        setMaterialEmission(emission);
        igVec4f ambient(0.0f, 0.0f, 0.0f, 1.0f);
        setMaterialAmbient(ambient);
        igVec4f specular(0.0f, 0.0f, 0.0f, 1.0f);
        setMaterialSpecular(specular);
        setMaterialSpecularState(true);
        setMaterialMode(0);
    }
    if (flags & 4) {
        int unit;
        int units = getCapability(8);
        if (units > 0x200) units = 1;
        if (units > 16) units = 16;
        units = units <= 0 ? 1 : units;
        for (unit = 0; unit < units; unit++) {
            setTexEnable(unit, false);
            setTexStageFunc(unit, 1);
            setTexCoordSource(unit, 0, 0);
            setTextureMatrixState(unit, false);
        }
    }
    if (flags & 8) {
        setBlendingEnabled(false);
        setBlendFunction(4, 5);
    }
    if (flags & 0x80) {
        setStencilState(false);
        setStencilRefVal(0);
        setStencilFunc(IG_GFX_STENCIL_FUNCTION_ALWAYS);
        setStencilReadMask(0xFFFFFFFF);
        setStencilWriteMask(0xFFFFFFFF);
        setStencilOperation(IG_GFX_STENCIL_OPERATION_KEEP, IG_GFX_STENCIL_OPERATION_KEEP, IG_GFX_STENCIL_OPERATION_KEEP);
    }
    if (flags & 0x10) {
        setFogEnable(false);
        setFogDensity(0.0f);
        setFogMode(2);
        igVec4f fogColor(0.0f, 0.0f, 0.0f, 1.0f);
        setFogColor(fogColor);
        setFogNear(1.0f);
        setFogFar(1000.0f);
    }
    if (flags & 0x20) {
        func_0023DA10(registry, 4, D_00435118, &shadingMode, 1, 1);
        mask = 0xFFFFFFFF;
        setGeometryMask(&mask);
        igVec4f clearColor(0.0f, 0.0f, 0.0f, 1.0f);
        setClearColor(&clearColor);
        setClearDepth(1.0f);
        setClearStencil(0);
        setVertexBlendingEnabled(false);
        setClippingEnable(true);
        setColorMask(true, true, true, true);
        setShadingMode(shadingMode);
    }
    if (flags & 0x40) {
        func_0023DA30(registry, 4, D_00435128, &cullEnable, false, 1);
        func_0023DA10(registry, 4, D_00435138, &cullMode, 0, 1);
        func_0023DA10(registry, 4, D_00435148, &mode, 0, 1);
        setAlphaEnable(false);
        setAlphaFunc(IG_GFX_ALPHA_FUNCTION_GEQUAL);
        setAlphaVal(0.0f);
        setCullFaceEnable(cullEnable);
        setCullFaceMode((IG_GFX_CULL_FACE_MODE)cullMode);
        setDepthTestEnable(true);
        setDepthTestFunc(3);
        setDepthWrite(true);
        setRenderMode(mode);
        setDitherState(false);
        setScissorType(IG_GFX_SCISSOR_TYPE_EQUALS_VIEWPORT);
        setVertexArray2(NULL, 0);
        for (int i = 1; i < 16; i++) {
            setVertexArray2(NULL, i);
        }
    }
}

/* Sets whether dithering is on. */
void igVisualContext::setDitherState(bool on) {
    _ditherState = on;
}

extern "C" int sprintf(char* buffer, const char* format, ...);
extern "C" void func_00164010(const char* format, ...);
extern "C" void func_00164260();
extern float D_00471E10; /* seconds counted since the last report */
extern float D_00471E18; /* frame time summed since the last report */
extern int D_00471E20; /* frames since the last report */
extern float D_00471E28; /* frames per second at the last report */
extern float D_00471E30; /* mean frame time (ms) at the last report */
extern float D_003F3130; /* shortest frame since the last report */
extern float D_00471EA8; /* longest frame since the last report */
extern char D_00471E40[]; /* the frame-rate line */
extern char D_00435160[];
extern char D_00435180[];

/* Frame-rate counter: adds a frame's time, and every 1.5 seconds formats the slowest, fastest
   and mean rate into D_00471E40 and starts over. Prints the line to the console when the
   command-line flag is set, otherwise draws it through slot 0x70. */
void igVisualContext::vfunc68(float time, float frameTime) {
    D_00471E10 += time;
    D_00471E18 += frameTime;
    D_00471E20++;
    if (time < D_003F3130) {
        D_003F3130 = time;
    }
    if (time > D_00471EA8) {
        D_00471EA8 = time;
    }
    if (D_00471E10 >= 1.5f) {
        D_00471E28 = D_00471E20 / D_00471E10;
        D_00471E30 = 1000.0f * D_00471E18 / D_00471E20;
        sprintf(D_00471E40, D_00435160, 1.0f / D_00471EA8, 1.0f / D_003F3130, D_00471E28);
        D_00471E10 = 0.0f;
        D_00471E18 = 0.0f;
        D_00471E20 = 0;
        D_00471EA8 = 0.0f;
        D_003F3130 = 1000000;
    }
    if (_commandLineFrameRate) {
        if (D_00471E20 == 0) {
            func_00164010(D_00435180, D_00471E40);
            func_00164260();
        }
    } else {
        vfunc70(0, 0, D_00471E40);
    }
}

/* Draws text at x, y; empty in the base class. */
void igVisualContext::vfunc70(int x, int y, const char* text) {
}

/* Empty in the base class. */
void igVisualContext::vfunc6C(float time) {
}

/* Draws count primitives from vertex offset without indices: unbinds the current index array
   around the slot 0x110 draw and binds it again after. */
void igVisualContext::drawUnindexedPrimitives(int prim, unsigned int count, unsigned int offset) {
    igIndexArray* indices = getIndexArray();
    if (indices) {
        setIndexArray(NULL);
    }
    drawPrimitives(prim, count, offset);
    if (indices) {
        setIndexArray(indices);
    }
}

/* Returns the first visual context in D_00471DC8, or NULL. */
extern "C" igVisualContext* func_001AFDC0() {
    igVisualContext* context = NULL;
    if (D_00471DC8) {
        for (int i = 0; i < D_00471DC8->_count; i++) {
            if (ig_object_is_of_type(((igObject**)D_00471DC8->_data)[i], igVisualContext::_Meta)) {
                context = (igVisualContext*)((igObject**)D_00471DC8->_data)[i];
                break;
            }
        }
    }
    return context;
}

extern const char D_004351A0[]; /* "ignoreDriverDatabase" */
extern const char D_004328D0[]; /* "" */
extern "C" bool func_001668A0(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a);
extern "C" int func_00165800();
extern "C" void func_0013D250(igDriverDatabase* database, igContextList* list);
extern "C" bool func_0013D410(igDriverDatabase* database, const char* a, const char* b);
extern "C" void func_0013DC60(igDriverDatabase* database, igRegistry* registry, int section, int a);
extern "C" int func_0013DD80(igDriverDatabase* database, igRegistry* registry, int section, int a);

/* Unless the registry's "ignoreDriverDatabase" is set, passes this context and the registry to
   the driver database (func_0013D250, func_0013DD80). */
#ifdef NON_MATCHING
void igVisualContext::vfunc74() {
    igRegistry* registry = D_00470908->_registry;
    igDriverDatabase* database = D_00470908->_driverDatabase;
    igRef<igContextList> list(igContextList::instantiateFromPool(ig_visual_context_get_internal_memory_pool(this)), igTakeOver);
    bool ignore = false;
    func_001668A0(registry, 4, D_004351A0, &ignore, false, 1);
    if (ignore) {
        return;
    }
    igContextList* contexts = list;
    int index = contexts->getCount();
    if (index < contexts->getCapacity()) {
        contexts->_count++;
    } else {
        func_0013A480(contexts, index + 1, sizeof(igContext*));
    }
    ((igVisualContext**)contexts->_data)[index] = this;
    func_0013D250(database, list);
    if (func_00165800()) {
        if (func_0013D410(database, D_004328D0, D_004328D0)) {
            func_0013DC60(database, registry, 4, 0);
        }
    }
    func_0013DD80(database, registry, 4, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc74__15igVisualContextFv);
#endif

/* Empty in the base class. */
void igVisualContext::vfunc230() {
}

/* Returns 0 in the base class. */
int igVisualContext::vfunc234() {
    return 0;
}

/* Sets the pixel pipeline mode; ignored in the base class. */
void igVisualContext::setPixelPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode) {
}

/* Returns the pixel pipeline mode; always the default in the base class. */
IG_GFX_PIXEL_PIPELINE_MODE igVisualContext::getPixelPipelineMode() {
    return IG_GFX_PIXEL_PIPELINE_MODE_DEFAULT;
}

/* Returns 0 in the base class. */
int igVisualContext::vfunc88() {
    return 0;
}

#ifdef NON_MATCHING
extern "C" igRef<igObject> ig_vertex_array2_get_internal_buffer(igVertexArray2* array);

/* NonMatching: the first temporary's release uses the held s0 where the target re-reads the
   slot (3 instructions); see docs/hard-functions.md. */
void igVisualContext::setVertexArray2(igVertexArray2* array, int index) {
    _vertexArray2[index] = array;
    if (array) {
        if (!ig_vertex_array2_get_internal_buffer(array)) {
            array->configure(0, 0, 0, NULL);
        }
        setVertexArray((igVertexArray*)(igObject*)ig_vertex_array2_get_internal_buffer(array));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", setVertexArray2__15igVisualContextFP14igVertexArray2i);
#endif

/* Returns a counted reference to a vertex array's internal buffer. */
extern "C" igRef<igObject> ig_vertex_array2_get_internal_buffer(igVertexArray2* array) {
    return array->_internalBuffer;
}

/* Returns the vertex array 2 bound to stream index (set by slot 0x408). */
igVertexArray2* igVisualContext::getVertexArray2(int index) {
    return _vertexArray2[index];
}

/* Stores the view matrix hint and marks its cached inverse stale. */
void igVisualContext::setViewMatrixHint(const igMatrix44f& m) {
    _viewMatrixHint = m;
    _viewMatrixDirty = true;
}

/* Copies the view matrix hint into m. */
void igVisualContext::getViewMatrixHint(igMatrix44f& m) {
    m = _viewMatrixHint;
}

/* Copies the view matrix hint's cached inverse into m, recomputing the inverse (ig_matrix44f_invert)
   when the hint changed. */
void igVisualContext::getViewMatrixInverse(igMatrix44f& m) {
    if (_viewMatrixDirty) {
        ig_matrix44f_invert(&_viewMatrixInverse, &_viewMatrixHint);
        _viewMatrixDirty = false;
    }
    m = _viewMatrixInverse;
}

/* Returns the visual context's value for a capability (slot 0x8C), 0 without a context. */
int igVisualContextCapabilityManager::getCapability(int capability) {
    if (_visualContext) {
        return _visualContext->getCapability(capability);
    }
    return 0;
}

/* Sizes the length data for numStrips strips (4 bytes each), reallocating it, or freeing it for
   0. Returns the bytes. */
unsigned int igPrimLengthArray::configure(unsigned int numStrips, unsigned int dataSize, int arg) {
    _dataSize = dataSize;
    _numStrips = numStrips;
    unsigned int size = _numStrips * 4;
    if (size) {
        _lengthData = (unsigned char*)func_00160C80(this, _lengthData, size);
    } else {
        if (_lengthData) {
            func_00160D80(this, _lengthData);
        }
        _lengthData = NULL;
    }
    return size;
}

/* Sets strip index's length. */
void igPrimLengthArray::setLength(unsigned int index, unsigned int length) {
    ((unsigned int*)_lengthData)[index] = length;
}

/* Returns strip index's length. */
unsigned int igPrimLengthArray::getLength(unsigned int index) {
    return ((unsigned int*)_lengthData)[index];
}

/* Lock: returns a pointer to strip index's length (released by slot 0x5C). */
unsigned int* igPrimLengthArray::vfunc58(int mode, unsigned int index) {
    return (unsigned int*)_lengthData + index;
}

/* Unlock; nothing to do in the base class. */
void igPrimLengthArray::vfunc5C() {
}

/* libpng malloc callback of igFileImagePng: allocates size bytes from the pool of the image
   being read (D_00471EB0). */
void* func_001B0390(void* png, unsigned int size) {
    return func_00160BA0(D_00471EB0, size);
}

/* libpng free callback of igFileImagePng: frees data back to the image's pool (D_00471EB0). */
void func_001B03A0(void* png, void* data) {
    func_00160D80(D_00471EB0, data);
}

/* libpng read callback of igFileImagePng: reads length bytes from the igFile set as the PNG's io
   pointer. */
void func_001B03B0(void* png, unsigned char* data, unsigned int length) {
    ((igFile*)png_get_io_ptr(png))->read(data, 1, length);
}

/* libpng error callback of igFileImagePng; empty. */
void func_001B0400() {
}

/* libpng warning callback of igFileImagePng; empty. */
void func_001B0410() {
}

/* libpng read-transform callback of igFileImagePng (set by func_001B1240); does nothing. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0420);

/* Passes to igFileImage's slot 0x2C. */
void igFileImagePng::destruct() {
    igFileImage::destruct();
}

/* Passes to igFileImage's slot 0x54. */
void igFileImagePng::copy(igImage* other, bool flag) {
    igFileImage::copy(other, flag);
    other->getMeta();
}

/* Slot 0x50: returns igImage's meta object. */
igMetaObject* igImage::getMeta() {
    return _Meta;
}

extern "C" void png_destroy_read_struct(void** png, void** info, void** endInfo);
extern "C" void png_destroy_info_struct(void* png, void** info);
extern "C" void png_destroy_write_struct(void** png, void** info);

/* Cleans up after a PNG read or write: frees the two pool blocks, destroys the libpng structs,
   closes and drops the file, and passes result through. */
extern "C" bool func_001B0490(igFileImagePng* image, void* png, void* info, void* endInfo, void* block1,
                              void* block2, bool result, bool reading) {
    if (block1) {
        func_00160D80(image, block1);
    }
    if (block2) {
        func_00160D80(image, block2);
    }
    if (png) {
        if (reading) {
            png_destroy_read_struct(&png, &info, &endInfo);
        } else {
            png_destroy_info_struct(png, &endInfo);
            png_destroy_write_struct(&png, &info);
        }
    }
    if (image->_file) {
        image->_file->fclose();
        igRef<igFile>::release(image->_file);
    }
    image->_file = NULL;
    return result;
}

/* Picks the texture format for a PNG of the given bit depth and colour type: the source pixel
   format goes to *format, the returned format narrows it by the significant bits when the file
   has them (sigBits); -1 for a combination it can't load. */
extern "C" int func_001B05C0(igFileImagePng* image, int bitDepth, int colorType, igPngSigBits* sigBits, int* format) {
    int result = -1;
    *format = result;
    switch (colorType) {
    case 0:
        switch (bitDepth) {
        case 1:
        case 2:
        case 4:
        case 8:
        case 16:
            *format = 0;
            result = *format;
            break;
        }
        break;
    case 2:
        switch (bitDepth) {
        case 8:
        case 16:
            *format = 5;
            result = *format;
            if (sigBits) {
                if (sigBits->red == 3 && sigBits->green == 3 && sigBits->blue == 2) {
                    result = 4;
                } else if (sigBits->red == 5 && sigBits->green == 6 && sigBits->blue == 5) {
                    result = 10;
                } else if (sigBits->red == 8 && sigBits->green == 8 && sigBits->blue == 8) {
                    result = 5;
                }
            }
            break;
        }
        break;
    case 3:
        switch (bitDepth) {
        case 8:
            *format = 0x10000;
            result = *format;
            break;
        case 4:
        case 2:
        case 1:
            *format = 0x10000;
            result = 0x10001;
            break;
        }
        break;
    case 4:
        switch (bitDepth) {
        case 8:
        case 16:
            *format = 3;
            result = *format;
            if (sigBits) {
                if (sigBits->gray == 4 && sigBits->alpha == 4) {
                    result = 2;
                } else if (sigBits->gray == 8 && sigBits->alpha == 8) {
                    result = 3;
                }
            }
            break;
        }
        break;
    case 6:
        switch (bitDepth) {
        case 8:
        case 16:
            *format = 7;
            result = *format;
            if (sigBits) {
                if (sigBits->red == 5 && sigBits->green == 5 && sigBits->blue == 5 && sigBits->alpha == 1) {
                    result = 8;
                } else if (sigBits->red == 2 && sigBits->green == 2 && sigBits->blue == 2 && sigBits->alpha == 2) {
                    result = 6;
                } else if (sigBits->red == 4 && sigBits->green == 4 && sigBits->blue == 4 && sigBits->alpha == 4) {
                    result = 9;
                } else if (sigBits->red == 8 && sigBits->green == 8 && sigBits->blue == 8 && sigBits->alpha == 8) {
                    result = 7;
                }
            }
            break;
        }
        break;
    }
    return result;
}

struct UnkPngColor { unsigned char red; unsigned char green; unsigned char blue; }; /* libpng's png_color (a PLTE entry) */
extern "C" char D_00435310[]; /* "1.0.8" */
extern "C" int png_sig_cmp(unsigned char* sig, unsigned int start, unsigned int num);
extern "C" void* png_create_read_struct_2(const char* version, void* errorPtr, void (*errorFn)(), void (*warnFn)(),
                                          void* memPtr, void* (*mallocFn)(void*, unsigned int),
                                          void (*freeFn)(void*, void*));
extern "C" void png_set_sig_bytes(void* png, int count);
extern "C" void png_set_mem_fn(void* png, void* memPtr, void* (*mallocFn)(void*, unsigned int),
                               void (*freeFn)(void*, void*));
extern "C" void* png_create_info_struct(void* png);
extern "C" void png_set_read_fn(void* png, void* ioPtr, void (*readFn)(void*, unsigned char*, unsigned int));
extern "C" void png_read_info(void* png, void* info);
extern "C" void png_read_update_info(void* png, void* info);
extern "C" unsigned int png_get_IHDR(void* png, void* info, unsigned int* width, unsigned int* height, int* bitDepth, int* colorType, int* interlaceType, int* compressionType, int* filterType);
extern "C" unsigned int png_get_valid(void* png, void* info, unsigned int flag);
extern "C" unsigned int png_get_sBIT(void* png, void* info, igPngSigBits** sigBits);
extern "C" unsigned int png_get_PLTE(void* png, void* info, UnkPngColor** palette, int* numPalette);
extern "C" unsigned int png_get_tRNS(void* png, void* info, unsigned char** trans, int* numTrans, void** transValues);
extern "C" unsigned int png_get_rowbytes(void* png, void* info);
extern "C" void png_read_row(void* png, unsigned char* row, unsigned char* displayRow);
extern "C" void png_read_end(void* png, void* info);
extern "C" bool func_001B0490(igFileImagePng* image, void* png, void* info, void* endInfo, void* block1,
                              void* block2, bool result, bool reading);
extern "C" int func_001B05C0(igFileImagePng* image, int bitDepth, int colorType, igPngSigBits* sigBits, int* format);
extern "C" bool func_001B1240(igFileImagePng* image, void* png, void* info);

/* Reads a PNG file: checks the signature, sets up libpng with the pool allocator, takes the
   palette (at most 16 entries for a low-depth palette image) into the CLUT, picks the texture
   format, then reads the rows bottom up, through an igImageConvert row converter for the
   formats that need one. */
bool igFileImagePng::load(const char* name) {
    unsigned int y;
    bool lowDepth = false;
    void* png;
    void* info;
    void* endInfo;
    unsigned char sig[4];
    unsigned int width;
    unsigned int height;
    int bitDepth;
    int colorType;
    int interlaceType;
    int compressionType;
    int filterType;
    unsigned int outWidth;
    unsigned int outHeight;
    int outBitDepth;
    int outColorType;
    int outInterlaceType;
    int outCompressionType;
    int outFilterType;
    igPngSigBits* sigBits;
    int numPalette;
    UnkPngColor* palette;
    unsigned char* trans;
    int numTrans;
    void* transValues;
    int srcFormat;
    int imageSize;
    int bytesPerRow;
    unsigned int depth;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    int rowImageSize;
    unsigned int rowDepth;
    int rowBufferSize;
    igImageConvertFunc conv;
    if (_pImage && _localImage) {
        ig_free_block(_pImage);
    }
    _pImage = NULL;
    _file = igFile::instantiateFromPool(func_00160E30(this));
    if (!_file->open(name, D_00434710)) {
        return func_001B0490(this, NULL, NULL, NULL, NULL, NULL, false, true);
    }
    _file->read(sig, 1, 4);
    bool isPng = !png_sig_cmp(sig, 0, 4);
    if (!isPng) {
        return func_001B0490(this, NULL, NULL, NULL, NULL, NULL, false, true);
    }
    D_00471EB0 = this;
    png = png_create_read_struct_2(D_00435310, NULL, func_001B0400, func_001B0410, NULL, func_001B0390, func_001B03A0);
    if (!png) {
        return func_001B0490(this, NULL, NULL, NULL, NULL, NULL, false, true);
    }
    png_set_sig_bytes(png, 4);
    D_00471EB0 = this;
    png_set_mem_fn(png, NULL, func_001B0390, func_001B03A0);
    info = png_create_info_struct(png);
    if (!info) {
        return func_001B0490(this, png, NULL, NULL, NULL, NULL, false, true);
    }
    endInfo = png_create_info_struct(png);
    if (!endInfo) {
        return func_001B0490(this, png, info, NULL, NULL, NULL, false, true);
    }
    png_set_read_fn(png, _file, func_001B03B0);
    png_read_info(png, info);
    png_get_IHDR(png, info, &width, &height, &bitDepth, &colorType, &interlaceType, &compressionType, &filterType);
    if (colorType & 1) {
        if (bitDepth < 5) {
            lowDepth = true;
        }
    }
    bool ok = func_001B1240(this, png, info);
    if (!ok) {
        return func_001B0490(this, png, info, endInfo, NULL, NULL, ok, true);
    }
    png_read_update_info(png, info);
    png_get_IHDR(png, info, &outWidth, &outHeight, &outBitDepth, &outColorType, &outInterlaceType, &outCompressionType, &outFilterType);
    sigBits = NULL;
    if (png_get_valid(png, info, 2)) {
        png_get_sBIT(png, info, &sigBits);
    }
    if (outInterlaceType) {
        return func_001B0490(this, png, info, endInfo, NULL, NULL, false, true);
    }
    numPalette = 0;
    palette = NULL;
    png_get_PLTE(png, info, &palette, &numPalette);
    png_get_tRNS(png, info, &trans, &numTrans, &transValues);
    if (numPalette > 0 && outColorType == 3) {
        bool hasAlpha = png_get_valid(png, info, 0x10) != 0;
        if (lowDepth && numPalette > 16) {
            numPalette = 16;
        }
        unsigned char* clut = (unsigned char*)func_00160BE0(this, numPalette * 4, 0x80);
        for (int i = 0, j = 0; i < numPalette; i++, j += 4) {
            clut[j + 0] = palette[i].red;
            clut[j + 1] = palette[i].green;
            clut[j + 2] = palette[i].blue;
            clut[j + 3] = 0xFF;
            if (i < numTrans && hasAlpha) {
                clut[j + 3] = trans[i];
            }
        }
        _pClut.instantiate(func_00160E30(this));
        _pClut->vfunc58(7, numPalette, clut);
        func_00160D80(this, clut);
    }
    _pfmt = (IG_GFX_TEXTURE_FORMAT)func_001B05C0(this, outBitDepth, outColorType, sigBits, &srcFormat);
    if (_pfmt == -1) {
        return func_001B0490(this, png, info, endInfo, NULL, NULL, false, true);
    }
    if (lowDepth && func_001A33F0(_pfmt)) {
        _pfmt = (IG_GFX_TEXTURE_FORMAT)0x10001;
    }
    _px = outWidth;
    _py = outHeight;
    unsigned int rowBytes = png_get_rowbytes(png, info);
    func_001A27B0(this, _pfmt, outWidth, outHeight, &imageSize, &depth, &bytesPerRow);
    _imageSize = imageSize;
    _pz = depth;
    _bytesPerRow = bytesPerRow;
    _pImage = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
    _localImage = true;
    func_001A19A0(this);
    func_001A2F10(_pfmt, &bitsInt, &bitsIdx, &bitsRed, &bitsGrn, &bitsBlu, &bitsAlpha, &bitsDepth);
    conv = NULL;
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    rowBufferSize = rowBytes;
    unsigned char* rowBuffer = NULL;
    if (func_001A3400(_pfmt) || lowDepth) {
        igRef<igImageConvert> convert(igImageConvert::instantiateFromPool(func_00160E30(this)), igTakeOver);
        func_001A27B0(this, (IG_GFX_TEXTURE_FORMAT)srcFormat, outWidth, outHeight, &rowImageSize, &rowDepth, &rowBufferSize);
        rowBuffer = (unsigned char*)func_00160BE0(this, rowBufferSize, 0x80);
        conv = convert->getConverter(_order, _pfmt, false);
    }
    unsigned char** rows = (unsigned char**)func_00160BE0(this, outHeight * 4, 0x80);
    unsigned char* row = _pImage + _imageSize - _bytesPerRow;
    for (unsigned int y = 0; y < outHeight; y++) {
        rows[y] = row;
        row -= _bytesPerRow;
    }
    for (y = 0; y < _py; y++) {
        if (func_001A3400(_pfmt)) {
            png_read_row(png, rowBuffer, NULL);
            if (outColorType & 4) {
                func_001A36D0(rowBuffer, outWidth, (IG_GFX_TEXTURE_FORMAT)srcFormat);
            }
            conv(rows[y], rowBuffer, _px, NULL);
        } else {
            png_read_row(png, rows[y], NULL);
            if (outColorType & 4) {
                func_001A36D0(rows[y], outWidth, _pfmt);
            }
        }
    }
    png_read_end(png, endInfo);
    func_0019FC00(this, igStringRef(name));
    return func_001B0490(this, png, info, endInfo, rows, rowBuffer, true, true);
}

extern "C" unsigned int png_get_IHDR(void* png, void* info, unsigned int* width, unsigned int* height, int* bitDepth, int* colorType, int* interlaceType, int* compressionType, int* filterType);
extern "C" void png_set_strip_16(void* png);
extern "C" void png_set_packing(void* png);
extern "C" void png_set_gray_1_2_4_to_8(void* png);
extern "C" unsigned int png_get_valid(void* png, void* info, unsigned int flag);
extern "C" void png_set_tRNS_to_alpha(void* png);
extern "C" void png_set_read_user_transform_fn(void* png, void (*fn)(void*, void*, unsigned char*));
extern "C" void func_001B0420(void* png, void* rowInfo, unsigned char* data);

/* Sets libpng's read transforms for the PNG header: 16-bit channels cut to 8, palettes and greys
   under 8 bits widened to a byte per pixel, a tRNS chunk turned into alpha for grey and RGB
   images; returns true. */
extern "C" bool func_001B1240(igFileImagePng* image, void* png, void* info) {
    unsigned int width;
    unsigned int height;
    int bitDepth;
    int colorType;
    int interlaceType;
    int compressionType;
    int filterType;
    png_get_IHDR(png, info, &width, &height, &bitDepth, &colorType, &interlaceType, &compressionType, &filterType);
    png_set_strip_16(png);
    if (bitDepth < 8 && colorType == 3) {
        png_set_packing(png);
    }
    if (bitDepth < 8 && colorType == 0) {
        png_set_gray_1_2_4_to_8(png);
    }
    if (png_get_valid(png, info, 0x10) && !(colorType & 4) && !(colorType & 1)) {
        png_set_tRNS_to_alpha(png);
    }
    png_set_read_user_transform_fn(png, func_001B0420);
    return true;
}

/* Returns true. */
bool igFileImagePng::toggleOrder() {
    return 1;
}

/* Passes to igObject's slot 0x2C. */
void igTgaLoader::destruct() {
    igObject::destruct();
}

/* Ends a TGA load: closes the file, frees the palette, the colour-map and row buffers, clears
   the run state and returns result. */
extern "C" bool func_001B1360(igTgaLoader* loader, bool result) {
    if (loader->_file) {
        loader->_file->fclose();
        loader->_file = NULL;
    }
    func_00160D80(loader, loader->_palette);
    loader->_palette = NULL;
    func_00160D80(loader, loader->_tempMap);
    loader->_tempMap = NULL;
    func_00160D80(loader, loader->_tempRow);
    loader->_tempRow = NULL;
    loader->_bCount = 0;
    loader->_bType = 0;
    return result;
}

/* Reads up to 1024 bytes of the file into the row buffer; returns 0 at the end of the file, 1
   otherwise. */
extern "C" int func_001B1420(igTgaLoader* loader) {
    int count = loader->_file->read(loader->_tempRow, 1, 0x400);
    if (count == 0) {
        return 0;
    }
    loader->_limitChar = count;
    loader->_nextChar = 0;
    return 1;
}

/* Returns whether the read buffer is used up. */
extern "C" bool func_001B1480(igTgaLoader* loader) {
    return loader->_nextChar >= loader->_limitChar;
}

/* Returns the next byte of the file through the read buffer, 0xFF at the end of the file. */
extern "C" int func_001B14A0(igTgaLoader* loader) {
    if (func_001B1480(loader) && !func_001B1420(loader)) {
        return 0xFF;
    }
    return loader->_tempRow[loader->_nextChar++];
}

/* Reads the next pixel of run-length encoded TGA data (_psize bytes) into pixel: a packet byte
   with the top bit set repeats one pixel (count in the low seven bits, plus one), otherwise the
   next count pixels are raw. */
extern "C" void func_001B1500(igTgaLoader* loader, unsigned char* pixel) {
    int i;
    if (--loader->_bCount <= 0) {
        loader->_bCount = (char)func_001B14A0(loader);
        if (loader->_bCount & 0x80) {
            loader->_bCount = (loader->_bCount & 0x7F) + 1;
            loader->_bType = 1;
            for (i = 0; i < loader->_psize; i++) {
                pixel[i] = func_001B14A0(loader);
            }
        } else {
            loader->_bCount = loader->_bCount + 1;
            loader->_bType = 0;
        }
    }
    if (!loader->_bType) {
        for (i = 0; i < loader->_psize; i++) {
            pixel[i] = func_001B14A0(loader);
        }
    }
}

extern "C" int func_001B15F0(igTgaLoader* loader, int imageType, int width, int* format, int* rowSize,
                             int* quality, bool* rle) {
    *rowSize = width;
    *rle = false;
    *quality = 100;
    switch (imageType) {
    case 1:
        *format = 0x10000;
        break;
    case 6:
        *format = 0;
        break;
    case 2:
        *format = 0x10000;
        *rowSize = *rowSize * 2;
        break;
    case 3:
        *format = 8;
        *rowSize = *rowSize * 2;
        break;
    case 4:
        *format = 5;
        *rowSize = *rowSize * 3;
        break;
    case 5:
        *format = 7;
        *rowSize = *rowSize * 4;
        break;
    case 7:
        *format = 0x10000;
        *rle = true;
        *rowSize = 0x400;
        break;
    case 8:
        *format = 0x10000;
        *rle = true;
        *rowSize = 0x400;
        break;
    case 12:
        *format = 0;
        *rle = true;
        *rowSize = 0x400;
        break;
    case 9:
        *format = 8;
        *rle = true;
        *rowSize = 0x400;
        break;
    case 10:
        *format = 5;
        *rle = true;
        *rowSize = 0x400;
        break;
    case 11:
        *format = 7;
        *rle = true;
        *rowSize = 0x400;
        break;
    default:
        *format = -1;
        *rowSize = -1;
        *quality = -1;
        break;
    }
    return *format;
}

#ifdef NON_MATCHING
/* The 18-byte TGA file header, read as one block. */
struct UnkTgaHeader {
    unsigned char idLength;
    unsigned char colorMapType;
    unsigned char imageType;
    unsigned char colorMapStart[2];
    unsigned char colorMapLength[2];
    unsigned char colorMapDepth;
    unsigned char xOrigin[2];
    unsigned char yOrigin[2];
    unsigned char width[2];
    unsigned char height[2];
    unsigned char pixelDepth;
    unsigned char descriptor;
};
extern "C" const unsigned char D_003F313F[][4]; /* image kind by TGA type and pixel bytes (from 1) */
extern "C" const unsigned char D_003F3170[];    /* flags by image kind: 1 has a colour map */
extern "C" const unsigned char D_003F3180[];    /* 5-bit to 8-bit channel expansion */
extern "C" void* operator_new(size_t size);

/* Loads a TGA file into image: reads the 18-byte header (rows run bottom-up unless descriptor
   bit 0x20 is set), skips the ID field, reads the colour map into a CLUT of RGBA_8888_32
   entries, picks the image format from the TGA type and pixel size (func_001B15F0), then reads
   the rows raw or run-length decoded (func_001B1500) into the image, with the CLUT for an index
   format. Returns false when the file cannot be opened or its type is not supported. */
bool igTgaLoader::vfunc54(igStringObj* path, igImage* image) {
    int kind;
    unsigned char* line;
    int mapBytes;
    int mapLength;
    int mapStart;
    igClut* clut;
    bool opaque;
    bool bottomUp;
    int flags;
    int row;
    IG_GFX_TEXTURE_FORMAT texFormat;
    UnkTgaHeader header;
    unsigned char pixel[4];
    int imageSize;
    int bytesPerRow;
    unsigned int depth;
    int format;
    int quality;
    int sbpr;
    unsigned short width;
    unsigned short height;
    unsigned short conv;
    bool rle;
    _file = igFile::instantiateFromPool(NULL);
    igRef<igFile>::release(_file);
    clut = NULL;
    opaque = 1;
    if (!_file->open(path->getString(), D_00434710)) {
        return func_001B1360(this, false);
    }
    _file->read(&header, 1, sizeof(UnkTgaHeader));
    ((unsigned char*)&width)[0] = header.width[0];
    ((unsigned char*)&width)[1] = header.width[1];
    ((unsigned char*)&height)[0] = header.height[0];
    ((unsigned char*)&height)[1] = header.height[1];
    bottomUp = (header.descriptor & 0x20) == 0;
    int idLength = header.idLength;
    int mapType = header.colorMapType;
    ((unsigned char*)&conv)[0] = header.colorMapStart[0];
    ((unsigned char*)&conv)[1] = header.colorMapStart[1];
    mapStart = conv;
    ((unsigned char*)&conv)[0] = header.colorMapLength[0];
    ((unsigned char*)&conv)[1] = header.colorMapLength[1];
    mapLength = conv;
    mapBytes = header.colorMapDepth >> 3;
    if (header.pixelDepth == 15) {
        header.pixelDepth++;
    }
    _psize = header.pixelDepth >> 3;
    kind = D_003F313F[header.imageType][_psize];
    if (!kind) {
        return func_001B1360(this, false);
    }
    flags = D_003F3170[kind];
    if (kind > 6) {
        _bCount = 0;
        _bType = 0;
    }
    _file->seek(idLength + 18, 0);
    if (mapType && mapLength > 0) {
        _palette = (unsigned char*)func_00160BE0(this, mapLength * 4, 0x80);
        int mapSize = mapLength * mapBytes;
        _tempMap = (unsigned char*)func_00160BE0(this, mapSize, 0x80);
        if (mapStart > 0) {
            _file->seek(mapStart, 1);
        }
        _file->read(_tempMap, 1, mapSize);
        unsigned char* src = _tempMap;
        unsigned char* dst = _palette;
        if (flags & 1) {
            switch (mapBytes) {
            case 2:
                for (int i = 0; i < mapLength; i++) {
                    int c = *(unsigned short*)src;
                    src += 2;
                    dst[0] = D_003F3180[(c & 0x7C00) >> 10];
                    dst[1] = D_003F3180[(c & 0x3E0) >> 5];
                    dst[2] = D_003F3180[c & 0x1F];
                    dst[3] = 0xFF;
                    dst += 4;
                }
                break;
            case 3:
                for (int i = 0; i < mapLength; i++) {
                    dst[2] = *src++;
                    dst[1] = *src++;
                    dst[0] = *src++;
                    dst[3] = 0xFF;
                    dst += 4;
                }
                break;
            case 4:
                for (int i = 0; i < mapLength; i++) {
                    dst[2] = *src++;
                    dst[1] = *src++;
                    dst[0] = *src++;
                    dst[3] = *src++;
                    dst += 4;
                }
                break;
            default:
                return func_001B1360(this, false);
            }
        }
        func_00160D80(this, _tempMap);
        _tempMap = NULL;
        if (dst != _palette) {
            clut = igClut::instantiateFromPool(NULL);
            clut->vfunc5C(7, mapLength, _palette);
        }
    }
    format = func_001B15F0(this, kind, width, &format, &sbpr, &quality, &rle);
    _sbpr = sbpr;
    texFormat = (IG_GFX_TEXTURE_FORMAT)format;
    if (texFormat < 0) {
        return func_001B1360(this, false);
    }
    _tempRow = (unsigned char*)func_00160BE0(this, _sbpr, 0x80);
    func_001A4270(this, image, texFormat, width, height, &imageSize, &depth, &bytesPerRow);
    unsigned char* data = (unsigned char*)func_00160BE0(this, imageSize, 0x80);
    line = data;
    memset(pixel, 0, 4);
    for (row = 0; row < height; row++, line += bytesPerRow) {
        switch (kind) {
        case 1:
        case 6:
            _file->read(line, 1, width);
            break;
        case 2: {
            int i;
            unsigned char* dst;
            unsigned char* src;
            _file->read(_tempRow, 1, _sbpr);
            src = _tempRow;
            dst = line;
            for (i = 0; i < width; i++) {
                *dst = *src;
                src += 2;
                dst++;
            }
            break;
        }
        case 3: {
            unsigned short* p;
            unsigned int v;
            int i;
            _file->read(line, 1, _sbpr);
            p = (unsigned short*)line;
            for (i = 0; i < width; i++) {
                v = *p;
                if (v & 0x8000) {
                    if (opaque) {
                        opaque = 0;
                    }
                    v &= 0x7FFF;
                } else {
                    v |= 0x8000;
                }
                *p = (v & 0x8000) | ((v & 0x1F) << 10) | ((v & 0x7C00) >> 10) | (v & 0x3E0);
                p++;
            }
            break;
        }
        case 4: {
            _file->read(line, 1, _sbpr);
            unsigned char* p = line;
            for (int i = 0; i < width; i++) {
                unsigned char t = p[0];
                p[0] = p[2];
                p[2] = t;
                p += 3;
            }
            break;
        }
        case 5: {
            unsigned int* p;
            unsigned int v;
            _file->read(line, 1, _sbpr);
            p = (unsigned int*)line;
            for (int i = 0; i < width; i++) {
                v = *p;
                *p = (v & 0xFF000000) | ((v & 0xFF) << 16) | (v & 0xFF00) | ((v & 0xFF0000) >> 16);
                p++;
            }
            break;
        }
        case 7:
        case 8:
        case 12: {
            unsigned char* p = line;
            for (int i = 0; i < width; i++) {
                func_001B1500(this, pixel);
                *p++ = pixel[0];
            }
            break;
        }
        case 9: {
            int i;
            unsigned short* p = (unsigned short*)line;
            for (i = 0; i < width; i++) {
                func_001B1500(this, pixel);
                unsigned short v = *(unsigned short*)pixel;
                if (v & 0x8000) {
                    if (opaque) {
                        opaque = 0;
                    }
                    v &= 0x7FFF;
                } else {
                    v |= 0x8000;
                }
                *p = (v & 0x8000) | ((v & 0x1F) << 10) | ((v & 0x7C00) >> 10) | (v & 0x3E0);
                p++;
            }
            break;
        }
        case 10: {
            unsigned char* p = line;
            for (int i = 0; i < width; i++) {
                func_001B1500(this, pixel);
                p[2] = pixel[0];
                p[1] = pixel[1];
                p[0] = pixel[2];
                p += 3;
            }
            break;
        }
        case 11: {
            unsigned char* p = line;
            for (int i = 0; i < width; i++) {
                func_001B1500(this, pixel);
                p[2] = pixel[0];
                p[1] = pixel[1];
                p[0] = pixel[2];
                p[3] = pixel[3];
                p += 4;
            }
            break;
        }
        }
    }
    if (!bottomUp) {
        unsigned char* tmp = (unsigned char*)operator_new(bytesPerRow);
        unsigned char* top = data;
        unsigned char* bottom = data + (height - 1) * bytesPerRow;
        for (int i = 0; i < height >> 1; i++) {
            memcpy(tmp, top, bytesPerRow);
            memcpy(top, bottom, bytesPerRow);
            memcpy(bottom, tmp, bytesPerRow);
            top += bytesPerRow;
            bottom -= bytesPerRow;
        }
        ig_free_block(tmp);
    }
    func_001A4260(this, image, data);
    func_001A3A70(image, data, texFormat, width, height);
    if (clut) {
        if (func_001A33F0(texFormat)) {
            ig_image_set_clut(image, clut);
        }
        igRef<igClut>::release(clut);
    }
    func_001A3B40(image);
    return func_001B1360(this, true);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc54__11igTgaLoaderFP11igStringObjP7igImage);
#endif

/* Creates the context's buffer list with the number of entries the registry gives (D_004353A0, 4
   by default; at least 1), all of them free, and clears the current buffer. */
extern "C" void func_001B2120(igPsx2VisualContext* context) {
    int count = 4;
    func_0023DA10(D_00470908->_registry, 4, D_004353A0, &count, count, 0);
    IG_REPORT_WARNING(D_0046EA00, D_004353C0, count);
    igPsx2BufList* list = (igPsx2BufList*)func_0014F440(sizeof(igPsx2BufList), ig_visual_context_get_list_memory_pool(context));
    if (list) {
        int n = count;
        if (n == 0) {
            n = 1;
        }
        igMemoryPool* pool = func_0014F6B0(list);
        list->_data = (igPsx2BufEntry*)pool->allocZeroed(n, sizeof(igPsx2BufEntry));
        list->_active = (unsigned short*)pool->allocZeroed(n, sizeof(unsigned short));
        list->_activeCapacity = n;
        list->_count = n;
        list->_activeCount = n;
        for (int i = 0; i < n; i++) {
            list->_active[i] = i;
        }
    }
    context->_pBufList = list;
    context->_currentBuf = -1;
}

#ifdef NON_MATCHING
/* Puts every used render buffer id back on the free list, highest first; unless keep is set, then frees the list itself. No buffer is current afterwards (66 diffs: the target re-reads _count for the free-list range check, hard-functions row). */
extern "C" void func_001B2270(igPsx2VisualContext* context, int keep) {
    int id = ((igPsx2BufList*)context->_pBufList)->_count - 1;
    for (; id >= 0; id--) {
        igPsx2BufList* list = (igPsx2BufList*)context->_pBufList;
        if (list->isUsed(id)) {
            if (id < list->_count && id >= 0) {
                if (list->_activeCount >= list->_activeCapacity) {
                    igMemoryPool* pool = func_0014F6B0(list);
                    list->_activeCapacity += 8;
                    list->_active = (unsigned short*)pool->reallocBlock(list->_active, list->_activeCapacity * 2);
                }
                list->_active[list->_activeCount] = id;
                list->_activeCount++;
            }
        }
    }
    if (!keep) {
        igPsx2BufList* list = (igPsx2BufList*)context->_pBufList;
        if (list) {
            ig_free_block(list->_data);
            ig_free_block(list->_active);
            ig_free(list);
        }
        context->_pBufList = NULL;
    }
    context->_currentBuf = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2270);
#endif

extern "C" bool D_0046EA04;
extern "C" char D_00436A80[];

/* Makes a render buffer from format and makes it current, growing the pool by 4 when no handle
   is free (ig_psx2_visual_context_create_clut's pattern). */
int igPsx2VisualContext::createRenderDestination(igRenderDestinationFormat* format) {
    igPsx2BufList* list = (igPsx2BufList*)_pBufList;
    if (list->_activeCount <= 0) {
        list->_data = (igPsx2BufEntry*)ig_realloc_block(list->_data, (list->_count + 4) * sizeof(igPsx2BufEntry));
        memset(list->at(list->_count), 0, 4 * sizeof(igPsx2BufEntry));
        IG_REPORT_WARNING(D_0046EA04, D_00436A80, D_004353A0, list->_count);
        if (list->_activeCapacity < 4) {
            list->_active = (unsigned short*)func_0014F6B0(list)->reallocBlock(list->_active, 4 * sizeof(unsigned short));
            list->_activeCapacity = 4;
        }
        for (int i = 0; i < 4; i++) {
            list->_active[i] = list->_count + i;
        }
        list->_activeCount = 4;
        list->_count += 4;
    }
    int handle = list->_active[list->_activeCount - 1];
    list->_activeCount--;
    igPsx2BufEntry* entry = ((igPsx2BufList*)_pBufList)->at(handle);
    entry->_1C = format->_type;
    entry->_00 = format->_width;
    entry->_04 = format->_height;
    entry->_08 = format->_bpp;
    entry->_10 = format->_alpha;
    entry->_0C = format->_depth;
    entry->_14 = format->_stencil;
    entry->_18 = format->_scale;
    entry->_28 = NULL;
    entry->_2C = 0;
    entry->_24 = -1;
    _currentBuf = handle;
    return handle;
}

/* Destroys render buffer id: frees its texture, if it has one, and puts the id on the buffer
   list's free list. */
void igPsx2VisualContext::vfuncB4(int id) {
    igPsx2BufEntry* entry = ((igPsx2BufList*)_pBufList)->at(id);
    if (entry->_24 > -1) {
        freeTexture(entry->_24);
    }
    igPsx2BufList* list = (igPsx2BufList*)_pBufList;
    if (id < list->_count && id >= 0) {
        if (list->_activeCount >= list->_activeCapacity) {
            igMemoryPool* pool = func_0014F6B0(list);
            list->_activeCapacity += 8;
            list->_active = (unsigned short*)pool->reallocBlock(list->_active, list->_activeCapacity * 2);
        }
        list->_active[list->_activeCount] = id;
        list->_activeCount++;
    }
}

/* Makes render buffer id the current render destination: a type 2 buffer gets drawing pointed at
   its own VRAM and a viewport of its size, leaving one restores the main buffer and viewport;
   then updates the scissor and turns the depth test on when the buffer has depth bits. */
void igPsx2VisualContext::vfuncB8(int id) {
    igPsx2BufEntry* buffers = ((igPsx2BufList*)_pBufList)->_data;
    igPsx2BufEntry* next = &buffers[id];
    igPsx2BufEntry* cur = &buffers[_currentBuf];
    if (next->_1C != 2 && cur->_1C == 2) {
        func_0025EDC0();
        ig_ps2_viewport_set(_iViewportX, _iViewportY, _iViewportW, _iViewportH, 1.0f - _viewportNear, 1.0f - _viewportFar);
    } else if (next->_1C == 2) {
        func_0025EA10(next->_28, next->_2C);
        ig_ps2_viewport_set(0, 0, next->_00, next->_04, 1.0f - _viewportNear, 1.0f - _viewportFar);
    }
    _currentBuf = id;
    func_001B34C0(this);
    if (next->_0C <= 0) {
        setDepthTestEnable(false);
    } else {
        setDepthTestEnable(true);
    }
}

/* Binds render buffer index to a texture: *handle, or a new texture in the format matching the
   buffer's bit depth when *handle is -1 or has no GS block. */
void igPsx2VisualContext::vfuncBC(int index, int* handle) {
    igPsx2BufEntry* buffer = ((igPsx2BufList*)_pBufList)->at(index);
    igPsx2TexEntry* entry = NULL;
    int texture = *handle;
    bool create = false;
    if (texture == -1) {
        create = true;
    } else {
        entry = ((igPsx2TexList*)_pTexList)->at(texture);
        if (!entry->_48[0]) {
            create = true;
        }
    }
    if (create) {
        int psm;
        int format;
        switch (buffer->_08) {
        case 0x10:
        case 0xF:
            psm = 3;
            format = 8;
            break;
        case 0x18:
            if (buffer->_10 == 0) {
                psm = 1;
                format = 5;
            } else {
                psm = 0;
                format = 7;
            }
            break;
        case 7:
        case 8:
        default:
            psm = 0;
            format = 7;
            break;
        }
        if (texture == -1) {
            *handle = func_001C3100(this, buffer->_00, buffer->_04, format, 3, 0, 1);
            buffer->_24 = *handle;
            entry = ((igPsx2TexList*)_pTexList)->at(*handle);
        }
        if (buffer->_28) {
            unloadTexture(buffer->_24);
        }
        if (buffer->_0C > 0) {
            int depthFormat;
            switch (buffer->_0C) {
            case 0x10:
            default:
                depthFormat = 0xC;
                break;
            case 0x18:
                depthFormat = 0xA;
                break;
            case 0x20:
                depthFormat = 9;
                break;
            }
            buffer->_2C = (int)p2LoadTexture(0, buffer->_00, buffer->_04, depthFormat, 0);
        }
        buffer->_28 = p2LoadTexture(0, buffer->_00, buffer->_04, psm, 0);
        if (buffer->_28) {
            entry->_48[0] = buffer->_28;
            entry->_4C = (Ps2VramBlock*)buffer->_2C;
            entry->_84 = 2;
        } else {
            freeTexture(*handle);
            *handle = -1;
            return;
        }
    }
    func_0025EA10(buffer->_28, buffer->_2C);
    _currentBuf = index;
    ig_ps2_viewport_set(0, 0, buffer->_00, buffer->_04, 1.0f - _viewportNear, 1.0f - _viewportFar);
    func_001B34C0(this);
    if (buffer->_0C <= 0) {
        setDepthTestEnable(false);
    } else {
        setDepthTestEnable(true);
    }
}

/* Width and height of render buffer handle. */
void igPsx2VisualContext::getRenderDestinationSize(int handle, int* width, int* height) {
    *width = ((igPsx2BufList*)_pBufList)->at(handle)->_00;
    *height = ((igPsx2BufList*)_pBufList)->at(handle)->_04;
}

/* Sets render buffer index's width and height. Returns 1. */
int igPsx2VisualContext::vfuncC8(int index, int first, int second) {
    ((igPsx2BufList*)_pBufList)->at(index)->_00 = first;
    ((igPsx2BufList*)_pBufList)->at(index)->_04 = second;
    return 1;
}

/* Returns the current render buffer's index. */
int igPsx2VisualContext::getRenderDestination() {
    return _currentBuf;
}

/* Returns render buffer index's type (entry word 0x1C). */
int igPsx2VisualContext::vfuncC4(int index) {
    return ((igPsx2BufList*)_pBufList)->at(index)->_1C;
}

/* Passes 0x40 to the PS2 layer's func_00240080 for mode 1, 0 for any other mode. */
extern "C" void func_001B2B80(igPsx2VisualContext* context, int mode) {
    if (mode == 1) {
        func_00240080(0x40);
    } else {
        func_00240080(0);
    }
}

/* Clears the buffers whose bits are set in mask (1 and 2 are passed on, probably colour and
   depth) with the stored clear colour and depth. */
void igPsx2VisualContext::clear(int mask) {
    int flags = 0;
    if (mask & 1) {
        flags |= 1;
    }
    if (mask & 2) {
        flags |= 2;
    }
    func_002400B0(flags, _uiClearColor, _uiClearDepth);
}

extern "C" void func_0025DA80(Ps2VramBlock* dst, Ps2VramBlock* src, int a, int b, int c, int d, int e);
extern "C" void func_0025E640(Ps2VramBlock* dst, int a, int b, Ps2VramBlock* src, int c, int d, int e, int f);
extern "C" void func_0025E280(Ps2VramBlock* src, int a, int b, int c, int d, int e, int f, int g);
extern "C" int func_001C2A60(unsigned int value);
extern "C" void func_0025D250(int minFilter, int magFilter);
extern int D_003F3990[];

/* Copies between render buffer `bufferIndex` and texture `textureIndex` (giving the texture its GS
   block first): with textureX or textureY -1 through func_0025DA80 (after the global filter), else
   func_0025E640 for a kind-2 buffer or func_0025E280; marks the texture 3 and returns 1. The
   coordinate names follow the block each pair is passed beside. */
int igPsx2VisualContext::vfunc2A0(int bufferIndex, int textureIndex, int bufferX, int bufferY, int width, int height,
                                  int textureX, int textureY) {
    igPsx2BufEntry* buffer = ((igPsx2BufList*)_pBufList)->at(bufferIndex);
    igPsx2TexEntry* entry = ((igPsx2TexList*)_pTexList)->at(textureIndex);
    if (!entry->_48[0]) {
        entry->_48[0] = p2LoadTexture(0, entry->_20, entry->_24, func_001C2A60(entry->_00), 0);
    }
    if (textureX == -1 || textureY == -1) {
        if (_textureStateFilter) {
            int filter = _textureMagFilter << 16 | _textureMinFilter;
            if (_currentTextureFilter[0] != filter) {
                _currentTextureFilter[0] = filter;
                func_0025D250(D_003F3990[_textureMagFilter], D_003F3990[_textureMinFilter]);
            }
        }
        func_0025DA80(buffer->_28, entry->_48[0], bufferX, bufferY, width, height, 0);
    } else if (buffer->_1C == 2) {
        func_0025E640(buffer->_28, bufferX, bufferY, entry->_48[0], textureX, textureY, width, height);
    } else {
        func_0025E280(entry->_48[0], bufferX, bufferY, textureX, textureY, width, height, 0);
    }
    entry->_84 = 3;
    return 1;
}

/* Reads a width by height region of render buffer index into image (func_001B2DE0). */
void igPsx2VisualContext::vfunc2A4(int index, igImage* image, int c, int d, int width, int height) {
    func_001B2DE0(this, index, image, c, d, width, height, 0);
}

/* Reads a width by height region at (c, d) of render buffer index into image; the body of slot
   0x2A4 (last argument 0). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2DE0);

/* Sets the viewport rectangle and depth range and sends them to the PS2 layer, updating the
   scissor too when it follows the viewport. */
void igPsx2VisualContext::setViewport(int x, int y, int w, int h, float nearZ, float farZ) {
    _iViewportX = x;
    _iViewportY = y;
    _iViewportW = w;
    _iViewportH = h;
    _viewportNear = nearZ;
    _viewportFar = farZ;
    if (_scissorType == IG_GFX_SCISSOR_TYPE_EQUALS_VIEWPORT) {
        func_001B34C0(this);
    }
    ig_ps2_viewport_set(x, y, w, h, 1.0f - _viewportNear, 1.0f - _viewportFar);
}

/* Returns the viewport rectangle. */
void igPsx2VisualContext::getViewport(int* x, int* y, int* w, int* h) {
    *x = _iViewportX;
    *y = _iViewportY;
    *w = _iViewportW;
    *h = _iViewportH;
}

/* Returns the viewport rectangle and depth range. */
void igPsx2VisualContext::getViewport(int* x, int* y, int* w, int* h, float* nearZ, float* farZ) {
    *x = _iViewportX;
    *y = _iViewportY;
    *w = _iViewportW;
    *h = _iViewportH;
    *nearZ = _viewportNear;
    *farZ = _viewportFar;
}

/* Sets the clear colour from a float colour, keeping the packed form with alpha halved for the
   GS in _uiClearColor. */
#ifdef NON_MATCHING
void igPsx2VisualContext::setClearColor(const igVec4f* colour) {
    _clearColor.x = colour->x;
    _clearColor.y = colour->y;
    _clearColor.z = colour->z;
    _clearColor.w = colour->w;
    _uiClearColor = ((unsigned int)(255.0f * _clearColor.y) << 8) + (unsigned int)(255.0f * _clearColor.x) +
                    ((unsigned int)(255.0f * _clearColor.z) << 16) +
                    ((unsigned int)(255.0f * (128.0f * _clearColor.w / 255.0f)) << 24);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", setClearColor__19igPsx2VisualContextFPC7igVec4f);
#endif

/* Sets the clear colour from a packed colour, halving its alpha for the GS. */
void igPsx2VisualContext::setClearColor(unsigned int rgba) {
    _uiClearColor = (rgba & 0xFFFFFF) | (((rgba >> 1) & 0x7F000000) + (rgba & 0x1000000));
}

/* Returns the packed clear colour with its alpha doubled back to 0-0xFF. */
unsigned int igPsx2VisualContext::getClearColor() {
    unsigned int color = _uiClearColor;
    unsigned int high = (color & 0x80000000) >> 7;
    return (color & 0xFFFFFF) | (high + (((color & 0xFF000000) - high) << 1));
}

/* Returns the clear colour as floats. */
void igPsx2VisualContext::getClearColor(igVec4f* colour) {
    func_001DCC60(colour, 1, _uiClearColor);
}

/* Sets the clear depth, keeping its 31-bit GS value (inverted unless the depth test function has
   bit 4 set). */
void igPsx2VisualContext::setClearDepth(float depth) {
    _clearDepth = depth;
    if (_depthTestFunc & 4) {
        _uiClearDepth = (unsigned int)(2147483648.0f * _clearDepth);
    } else {
        _uiClearDepth = (unsigned int)(2147483648.0f * (1.0f - _clearDepth));
    }
}

/* Returns the clear depth. */
float igPsx2VisualContext::getClearDepth() {
    return _clearDepth;
}

/* Sets the clear stencil value. */
void igPsx2VisualContext::setClearStencil(unsigned int arg) {
    _clearStencil = arg;
}

/* Returns the clear stencil value. */
unsigned int igPsx2VisualContext::getClearStencil() {
    return _clearStencil;
}

/* Returns render buffer index's entry word 0x08. */
int igPsx2VisualContext::vfuncD0(int index) {
    return ((igPsx2BufList*)_pBufList)->at(index)->_08;
}

/* Returns render buffer index's entry word 0x10. */
int igPsx2VisualContext::vfuncD4(int index) {
    return ((igPsx2BufList*)_pBufList)->at(index)->_10;
}

/* Returns render buffer index's entry word 0x0C. */
int igPsx2VisualContext::vfuncD8(int index) {
    return ((igPsx2BufList*)_pBufList)->at(index)->_0C;
}

/* Returns render buffer index's entry word 0x14. */
int igPsx2VisualContext::vfuncDC(int index) {
    return ((igPsx2BufList*)_pBufList)->at(index)->_14;
}

/* Returns render buffer index's float at 0x18. */
float igPsx2VisualContext::vfuncE0(int index) {
    return ((igPsx2BufList*)_pBufList)->at(index)->_18;
}

/* Min/max macros: the target evaluates the inner minimum twice, as a macro expansion does. */
#define IG_MIN(a, b) ((a) < (b) ? (a) : (b))
#define IG_MAX(a, b) ((a) > (b) ? (a) : (b))
/* Sets the hardware scissor from the viewport or the scissor box, clamped to the current buffer. */
extern "C" void func_001B34C0(igPsx2VisualContext* context) {
    igPsx2BufEntry* buf = ((igPsx2BufList*)context->_pBufList)->at(context->_currentBuf);
    if (buf) {
        if (context->_scissorType == IG_GFX_SCISSOR_TYPE_EQUALS_VIEWPORT) {
            ig_ps2_gs_set_scissor(IG_MAX(IG_MIN(context->_iViewportX, buf->_00), 0), IG_MAX(IG_MIN(context->_iViewportY, buf->_04), 0),
                          IG_MAX(IG_MIN(context->_iViewportW, buf->_00 - context->_iViewportX), 1),
                          IG_MAX(IG_MIN(context->_iViewportH, buf->_04 - context->_iViewportY), 1));
        } else {
            ig_ps2_gs_set_scissor(IG_MAX(IG_MIN(context->_scissorX, buf->_00), 0), IG_MAX(IG_MIN(context->_scissorY, buf->_04), 0),
                          IG_MAX(IG_MIN(context->_scissorW, buf->_00 - context->_scissorX), 1),
                          IG_MAX(IG_MIN(context->_scissorH, buf->_04 - context->_scissorY), 1));
        }
    }
}

/* Sets the scissor rectangle; it reaches the GS only while the scissor type is INDEPENDENT. */
void igPsx2VisualContext::setScissor(int x, int y, int w, int h) {
    _scissorX = x;
    _scissorY = y;
    _scissorW = w;
    _scissorH = h;
    if (_scissorType == IG_GFX_SCISSOR_TYPE_INDEPENDENT) {
        func_001B34C0(this);
    }
}

/* Returns the scissor rectangle. */
void igPsx2VisualContext::getScissor(int* x, int* y, int* w, int* h) {
    *x = _scissorX;
    *y = _scissorY;
    *w = _scissorW;
    *h = _scissorH;
}

/* Sets the scissor type and updates the GS scissor (func_001B34C0). */
void igPsx2VisualContext::setScissorType(IG_GFX_SCISSOR_TYPE type) {
    _scissorType = type;
    func_001B34C0(this);
}

/* Clears a CLUT entry, dropping its reference. */
extern "C" void func_001B37A0(igPsx2ClutSlot* entry) {
    entry->_04 = NULL;
    entry->_node = NULL;
    entry->_14 = 0;
}

/* Creates the context's CLUT list with IG_GFX_VC_CLUT_ARRAY_SIZE slots from the registry (64 by
   default; at least 1), all of them free, and clears the current CLUT. */
extern "C" void func_001B3800(igPsx2VisualContext* context) {
    int count = 64;
    func_0023DA10(D_00470908->_registry, 4, D_004353F0, &count, count, 0);
    IG_REPORT_WARNING(D_0046EA08, D_00435410, count);
    igPsx2ClutList* list = (igPsx2ClutList*)func_0014F440(sizeof(igPsx2ClutList), ig_visual_context_get_list_memory_pool(context));
    if (list) {
        int n = count;
        if (n == 0) {
            n = 1;
        }
        igMemoryPool* pool = func_0014F6B0(list);
        list->_data = (igPsx2ClutSlot*)pool->allocZeroed(n, sizeof(igPsx2ClutSlot));
        list->_free = (unsigned short*)pool->allocZeroed(n, sizeof(unsigned short));
        list->_freeCapacity = n;
        list->_count = n;
        list->_freeCount = n;
        for (int i = 0; i < n; i++) {
            list->_free[i] = i;
        }
    }
    context->_pClutList = list;
    context->_currentCLUT = -1;
}

/* Frees every CLUT slot in use (ig_psx2_visual_context_free_clut, from the last); when arg is 0 also frees the CLUT
   list itself. */
extern "C" void func_001B3950(igPsx2VisualContext* context, int arg) {
    for (int i = ((igPsx2ClutList*)context->_pClutList)->_count - 1; i > -1; i--) {
        if (((igPsx2ClutList*)context->_pClutList)->isUsed(i)) {
            ig_psx2_visual_context_free_clut(context, i);
        }
    }
    if (arg == 0) {
        igPsx2ClutList* list = (igPsx2ClutList*)context->_pClutList;
        if (list != NULL) {
            ig_free_block(list->_data);
            ig_free_block(list->_free);
            ig_free(list);
        }
        context->_pClutList = NULL;
    }
}

/* Frees a CLUT handle: the GS memory, the image reference, the heap block, then the handle goes back on the free list. */
extern "C" void ig_psx2_visual_context_free_clut(igPsx2VisualContext* context, int handle) {
    igPsx2ClutList* list = (igPsx2ClutList*)context->_pClutList;
    if (list->isUsed(handle)) {
        igPsx2ClutSlot* slot = list->at(handle);
        if (slot->_node != NULL) {
            func_001B40C0(context, handle);
        }
        slot->_04 = NULL;
        if (slot->_10 != NULL) {
            ig_free_block(slot->_10);
        }
        list = (igPsx2ClutList*)context->_pClutList;
        if (handle < list->_count && handle >= 0) {
            if (list->_freeCount >= list->_freeCapacity) {
                igMemoryPool* pool = func_0014F6B0(list);
                list->_freeCapacity += 8;
                list->_free = (unsigned short*)pool->reallocBlock(list->_free, list->_freeCapacity * 2);
            }
            list->_free[list->_freeCount] = handle;
            list->_freeCount++;
        }
    }
}

/* Allocates a CLUT handle (size up to 256 entries), growing the pool by 4 when no handle is free. */
extern "C" int ig_psx2_visual_context_create_clut(igPsx2VisualContext* context, int size, int swizzle) {
    if (size > 0x100) {
        return -1;
    }
    igPsx2ClutList* list = (igPsx2ClutList*)context->_pClutList;
    if (list->_freeCount <= 0) {
        list->_data = (igPsx2ClutSlot*)ig_realloc_block(list->_data, (list->_count + 4) * sizeof(igPsx2ClutSlot));
        memset(list->at(list->_count), 0, 4 * sizeof(igPsx2ClutSlot));
        IG_REPORT_WARNING(D_0046EA0C, D_00436A50, D_004353F0, list->_count);
        if (list->_freeCapacity < 4) {
            list->_free = (unsigned short*)func_0014F6B0(list)->reallocBlock(list->_free, 4 * sizeof(unsigned short));
            list->_freeCapacity = 4;
        }
        for (int i = 0; i < 4; i++) {
            list->_free[i] = list->_count + i;
        }
        list->_freeCount = 4;
        list->_count += 4;
    }
    int index = list->_free[list->_freeCount - 1];
    list->_freeCount--;
    igPsx2ClutSlot* slot = ((igPsx2ClutList*)context->_pClutList)->at(index);
    func_001B37A0(slot);
    slot->_14 = 0;
    slot->_0C = swizzle;
    slot->_00 = size;
    slot->_10 = NULL;
    return index;
}

/* Copies a CLUT: 16 entries for mode 0, 256 entries for mode 1 with bits 3 and 4 of the index swapped. */
extern "C" void func_001B3D90(igPsx2VisualContext* context, int mode, unsigned int* dst, unsigned int* src) {
    switch (mode) {
    case 0:
        for (int i = 0; i < 16; i++) {
            *dst++ = *src++;
        }
        break;
    case 1:
        for (int i = 0; i < 256; i++) {
            *dst++ = src[(i & 0xE7) | (((i >> 1) & 0x8) | ((i & 0x8) << 1))];
        }
        break;
    }
}

/* Binds an igClut to a CLUT handle: sizes its colour block (16 entries for small CLUTs under _clutOptimization, else 256), waits for the old upload and copies the colours. */
extern "C" void ig_psx2_visual_context_load_clut(igPsx2VisualContext* context, int handle, igClut* clut) {
    igPsx2ClutSlot* slot = &((igPsx2ClutList*)context->_pClutList)->_data[handle];
    slot->_04 = clut;
    slot->_14 = 0;
    int count = 256;
    if (context->_clutOptimization && slot->_00 <= 16) {
        slot->_0C = 0;
        count = 16;
    }
    if (slot->_10 && slot->_node) {
        Ps2VramBlock* texture = ig_ps2_clut_get_block(slot->_node);
        ig_ps2_packet_wait_sequence(2, func_0025EEE0(texture));
    } else if (!slot->_10) {
        slot->_10 = ig_visual_context_get_image_memory_pool(context)->alloc(count * 4, 0x80);
    }
    if (slot->_10) {
        clut->_clutDirty = true;
        func_001B3D90(context, slot->_0C, (unsigned int*)slot->_10, (unsigned int*)clut->_pData);
    }
}

/* Uploads a CLUT handle's colours to GS memory when it has no block yet or its igClut is dirty, then binds it unless it is already bound (state 5); the bind's result. */
extern "C" bool ig_psx2_visual_context_bind_clut(igPsx2VisualContext* context, int handle) {
    bool result = true;
    igPsx2ClutSlot* slot = &((igPsx2ClutList*)context->_pClutList)->_data[handle];
    if (slot->_node == NULL || slot->_04->_clutDirty) {
        if (slot->_node != NULL) {
            Ps2VramBlock* texture = ig_ps2_clut_get_block(slot->_node);
            func_002603A0(texture);
            ig_ps2_packet_wait_sequence(2, func_0025EEE0(texture));
            igClut* clut = slot->_04;
            clut->_clutDirty = true;
            func_001B3D90(context, slot->_0C, (unsigned int*)slot->_10, (unsigned int*)clut->_pData);
        } else {
            slot->_node = ig_ps2_clut_create(D_003F31A0[slot->_0C], 0, D_003F31AC, slot->_10);
        }
        slot->_04->_clutDirty = false;
    }
    if (slot->_14 != 5) {
        Ps2VramBlock* texture = ig_ps2_clut_get_block(slot->_node);
        result = func_0025F770(&texture, 0, 0) != 0;
    }
    slot->_14 = 4;
    return result;
}

/* Frees a CLUT handle: its GS texture and memory node (s1/s2 swapped, see hard-functions.md). */
extern "C" void func_001B40C0(igPsx2VisualContext* context, int handle) {
    igPsx2ClutList* list = (igPsx2ClutList*)context->_pClutList;
    if (list->isUsed(handle)) {
        igPsx2ClutSlot* slot = list->at(handle);
        if (slot->_node != NULL) {
            Ps2VramBlock* texture = ig_ps2_clut_get_block(slot->_node);
            ig_ps2_packet_wait_sequence(2, func_0025EEE0(texture));
            ig_ps2_vram_block_free(texture);
            ig_ps2_clut_free(slot->_node);
        }
        slot->_node = NULL;
        context->_currentCLUT = -1;
    }
}

/* Passes to igVisualContext's slot 0x08. */
void igPsx2VisualContext::allocateFields(int arg) {
    igVisualContext::allocateFields(arg);
}

#ifdef NON_MATCHING
extern "C" void func_001C2AB0(igPsx2VisualContext* context);
extern "C" void func_001B3800(igPsx2VisualContext* context);
extern "C" void func_001C1050(igPsx2VisualContext* context);
extern "C" void func_001B8FF0(igPsx2VisualContext* context);
extern "C" bool D_0046EA10;
extern "C" char D_00435470[];
extern "C" char D_004340A0[]; /* "igScissorExt" */
/* Resets the PS2 context: the base reset, the driver lists, one identity matrix on each of the
   twelve stacks, the default video mode and the display-list table (10 diff:
   s1/s2 swapped in the first inlined push only, hard-functions row). */
void igPsx2VisualContext::setUp(int arg) {
    igVisualContext::setUp(arg);
    _iContextOpen = false;
    func_001B2120(this);
    func_001C2AB0(this);
    func_001B3800(this);
    func_001C4EF0(this);
    func_001C1050(this);
    func_001B8FF0(this);
    _pVertexArray = NULL;
    _pIndexArray = NULL;
    _vMask = -1;
    _currentColor = -1;
    _iCLUT_I8 = -1;
    _iCLUT_IA16 = -1;
    _iCLUT_IA8 = -1;
    igMatrixStack* stack;
    igMatrix44f identity;
    ig_matrix44f_make_identity(&identity);
    stack = _projMat._ptr;
    stack->push(&identity);
    stack = _mvMat._ptr;
    stack->push(&identity);
    stack = _texMat._ptr;
    stack->push(&identity);
    stack = _texgenMat._ptr;
    stack->push(&identity);
    stack = _blendMat0._ptr;
    stack->push(&identity);
    stack = _blendMat1._ptr;
    stack->push(&identity);
    stack = _blendMat2._ptr;
    stack->push(&identity);
    stack = _blendMat3._ptr;
    stack->push(&identity);
    stack = _invTransBlendMat0._ptr;
    stack->push(&identity);
    stack = _invTransBlendMat1._ptr;
    stack->push(&identity);
    stack = _invTransBlendMat2._ptr;
    stack->push(&identity);
    stack = _invTransBlendMat3._ptr;
    stack->push(&identity);
    _videoMode._01 = 1;
    _videoMode._04 = 2;
    _videoMode._08 = 1;
    _videoMode._0C = 59.94f; /* NTSC field rate */
    _videoMode._14 = 0;
    if (_showFrameRate) {
        _commandLineFrameRate = true;
    }
    int count = 10;
    func_0023DA10(D_00470908->_registry, 4, D_00435450, &count, count, 0);
    IG_REPORT_WARNING(D_0046EA10, D_00435470, count);
    Ps2DListTable* table = (Ps2DListTable*)func_0014F440(sizeof(Ps2DListTable), ig_visual_context_get_list_memory_pool(this));
    if (table) {
        int n = count;
        if (n == 0) {
            n = 1;
        }
        igMemoryPool* pool = func_0014F6B0(table);
        table->_entries = (Ps2DListEntry**)pool->allocZeroed(n, sizeof(Ps2DListEntry*));
        table->_free = (unsigned short*)pool->allocZeroed(n, sizeof(unsigned short));
        table->_freeCapacity = n;
        table->_count = n;
        table->_freeCount = n;
        for (int i = 0; i < n; i++) {
            table->_free[i] = i;
        }
    }
    _pDLists = table;
    _currentDListHandle = -1;
    _scissoringExt = (igPsx2ScissorExt*)getExtension(D_004340A0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", setUp__19igPsx2VisualContextFi);
#endif

/* Teardown: frees the inverse-transpose matrices and the context's PS2 lists and buffers, closes
   the display when it is open, then runs the base teardown. */
void igPsx2VisualContext::tearDown() {
    if (_inverseTranspose) {
        ig_free_block(_inverseTranspose);
        _inverseTranspose = NULL;
    }
    func_001B2270(this, 0);
    func_001C2CC0(this, 0);
    func_001B3950(this, 0);
    func_001B9200(this, 0);
    func_001B53F0(this, 0);
    func_001C1090(this, 0);
    if (_iContextOpen) {
        ig_ps2_display_close();
    }
    igVisualContext::tearDown();
}

#ifdef NON_MATCHING
extern const char D_004354A8[]; /* "ucodeConfig" */
extern const char D_004354B8[]; /* "ucodeSym" */
extern const char D_00433030[];
extern const char D_00433060[];
extern const char D_00433090[];
extern const char D_004330C0[];
extern const char D_004330F0[];
extern const char D_00433120[];
extern const char D_00433150[];
extern const char D_00433180[];
extern const char D_004331B0[];
extern const char D_004331E0[];
extern const char D_00433210[];
extern const char D_00433240[];
extern const char D_00433270[];
extern const char D_004332A0[];
extern const char D_004313C0[]; /* "IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES" */
extern const char D_004354D0[]; /* "IG_GFX_TEXTURE_SYNC_MODE_PSX2" */
extern const char D_004354F0[]; /* "useWatchdog" */
extern const char D_00435500[]; /* "useSlowSpotLight" */
extern const char D_00435520[]; /* "useEyeLocalLight" */
extern const char D_00435538[]; /* "lockDMAVif1" */
extern const char D_00435548[]; /* "lockDMAGif" */
extern const char D_00435558[]; /* "showGuardBand" */
extern "C" bool func_0023DA20(igRegistry* registry, int section, const char* name, igRef<igStringObj>* value, const char* defaultValue, int a);
extern "C" bool func_00166100(igRegistry* registry, int section, const char* name, int* value, int defaultValue, int a);
extern "C" void ig_ps2_internal_buffer_set_size(int buffer, int size);
extern "C" void func_00241FE0(int mode);
extern "C" void p2SetDisplayFrameCount(int mode);
extern "C" void func_0025B2C0(int enable);
extern "C" void func_00260580(int mode);
extern "C" void func_00243E70(bool enable);
extern "C" void func_00242060(int mode, int colorBits, int depthBits, const char* config, const char* sym);
extern "C" void func_00259550(int channel);
extern "C" void func_00240090(int enable);
extern "C" void func_001BCB80(igPsx2VisualContext* context);
extern "C" void func_001C25B0(igPsx2VisualContext* context);
extern "C" void func_001C2EC0(igPsx2VisualContext* context);
/* Sets the display mode with the microcode names (invented). */
static inline void setDisplayMode(int mode, int colorBits, int depthBits, const igRef<igStringObj>& config,
                                  const igRef<igStringObj>& sym) {
    func_00242060(mode, colorBits, depthBits, config->getString(), sym->getString());
}
/* Opens the PS2 context: runs the driver database step (slot 0x74), picks the first render
   buffer of type 0-2 when the current one is not, reads its registry settings (watchdog, slow
   spot lights, eye-local lights, DMA locking, guard band and the like), sets the display mode
   from the current buffer's colour, stencil and depth bits with the microcode names, and sets up
   the PS2 layer. Fails (D_0042B278) when no render buffer has a usable type. */
igResult igPsx2VisualContext::vfunc78() {
    bool watchdog;
    bool slowSpotLight;
    bool eyeLocalLight;
    bool lockDma;
    bool guardBand;
    int width;
    int height;
    igPsx2BufEntry* buf;
    igRegistry* registry;
    int color;
    int stencil;
    int depth;
    vfunc74();
    igRef<igStringObj> config(igStringObj::instantiateFromPool(ig_visual_context_get_internal_memory_pool(this)), igTakeOver);
    igRef<igStringObj> sym(igStringObj::instantiateFromPool(ig_visual_context_get_internal_memory_pool(this)), igTakeOver);
    int size;
    int syncMode;
    int i;
    igPsx2BufList* list = (igPsx2BufList*)_pBufList;
    buf = &list->_data[_currentBuf];
    if (buf->_1C != 0 && buf->_1C != 1 && buf->_1C != 2) {
        buf = NULL;
        for (i = 0; i < list->_count - list->_activeCount; i++) {
            buf = &list->_data[i];
            if (buf->_1C == 0 || buf->_1C == 1 || buf->_1C == 2) {
                _currentBuf = i;
                break;
            }
        }
    }
    if (buf == NULL) {
        return D_0042B278;
    }
    if (_videoMode._01 == 1) {
        if (_videoMode._08 == 0) {
            func_00241FE0(0);
        } else if (_videoMode._08 == 1) {
            func_00241FE0(1);
        }
        p2SetDisplayFrameCount(_videoMode._04);
    } else {
        func_00241FE0(0);
        p2SetDisplayFrameCount(2);
    }
    if (_videoMode._0C < 40.0f) {
        func_0025B2C0(1);
    }
    int colorBits = vfuncD0(_currentBuf);
    int stencilBits = vfuncD4(_currentBuf);
    int depthBits = vfuncD8(_currentBuf);
    if (colorBits >= 32 || colorBits <= 0) {
        color = 32;
    } else if (colorBits >= 24) {
        color = 24;
    } else {
        color = 16;
    }
    if (stencilBits >= 8) {
        stencil = 8;
    } else if (stencilBits >= 6) {
        stencil = 6;
    } else if (stencilBits >= 4) {
        stencil = 4;
    } else {
        stencil = 0;
    }
    if (depthBits >= 32) {
        depth = 32;
    } else if (depthBits >= 24) {
        depth = 24;
    } else {
        depth = 16;
    }
    buf->_08 = color;
    buf->_10 = stencil;
    buf->_0C = depth;
    buf->_14 = 0;
    registry = D_00470908->_registry;
    func_0023DA20(registry, 4, D_004354A8, &config, D_004328D0, 0);
    func_0023DA20(registry, 4, D_004354B8, &sym, D_004328D0, 0);
    func_0023DA10(registry, 4, D_00433030, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(3, size);
    }
    func_0023DA10(registry, 4, D_00433060, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(7, size);
    }
    func_0023DA10(registry, 4, D_00433090, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(8, size);
    }
    func_0023DA10(registry, 4, D_004330C0, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(9, size);
    }
    func_0023DA10(registry, 4, D_004330F0, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(10, size);
    }
    func_0023DA10(registry, 4, D_004331B0, &size, -1, 0);
    if (size >= 0) {
        ig_ps2_internal_buffer_set_size(4, size);
    }
    func_0023DA10(registry, 4, D_004331E0, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(5, size);
    }
    func_0023DA10(registry, 4, D_00433210, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(6, size);
    }
    func_0023DA10(registry, 4, D_00433120, &size, -1, 0);
    if (size >= 0) {
        ig_ps2_internal_buffer_set_size(0, size);
    }
    func_0023DA10(registry, 4, D_00433150, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(1, size);
    }
    func_0023DA10(registry, 4, D_00433180, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(2, size);
    }
    func_0023DA10(registry, 4, D_00433240, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(11, size);
    }
    func_0023DA10(registry, 4, D_00433270, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(12, size);
    }
    func_0023DA10(registry, 4, D_004332A0, &size, -1, 0);
    if (size > 0) {
        ig_ps2_internal_buffer_set_size(13, size);
    }
    func_00166100(registry, 4, D_004313C0, &_maxStageNum, 1, 0);
    _maxStageNum = _maxStageNum < 16 ? _maxStageNum : 16;
    _maxStageNum = _maxStageNum > 1 ? _maxStageNum : 1;
    syncMode = 0;
    func_00166100(registry, 4, D_004354D0, &syncMode, 1, 0);
    func_00260580(syncMode);
    watchdog = true;
    func_001668A0(registry, 4, D_004354F0, &watchdog, true, 0);
    func_00243E70(watchdog);
    func_001C25B0(this);
    int bits = color + stencil;
    bits = bits < 32 ? bits : 32;
    int mode;
    int videoMode = _videoMode._14;
    if (videoMode != 2 && videoMode != 3) {
        if (videoMode == 0) {
            switch (buf->_00) {
            case 0x100:
                mode = 0;
                break;
            case 0x140:
                mode = 1;
                break;
            case 0x180:
                mode = 2;
                break;
            case 0x200:
                mode = 3;
                break;
            default:
                mode = 4;
                buf->_00 = 0x280;
                buf->_04 = 0x1C0;
                break;
            }
            setDisplayMode(mode, bits, depth, config, sym);
        } else if (videoMode == 1) {
            switch (buf->_00) {
            case 0x100:
                mode = 5;
                break;
            case 0x140:
                mode = 6;
                break;
            case 0x180:
                mode = 7;
                break;
            case 0x200:
                mode = 8;
                break;
            default:
                mode = 9;
                buf->_00 = 0x280;
                buf->_04 = 0x240;
                break;
            }
            setDisplayMode(mode, bits, depth, config, sym);
        }
    }
    func_00243B90(&width, &height, 0, 0);
    _iDisplayWidth = width;
    _iDisplayHeight = height;
    bool found = func_0023DA30(registry, 4, D_00435500, &slowSpotLight, false, 0);
    if (found && slowSpotLight) {
        ig_ps2_state_disable(0x18);
    } else {
        ig_ps2_state_enable(0x18);
    }
    func_0023DA30(registry, 4, D_00435520, &eyeLocalLight, false, 0);
    if (eyeLocalLight) {
        ig_ps2_state_enable(0x14);
    } else {
        ig_ps2_state_disable(0x14);
    }
    func_0023DA30(registry, 4, D_00435538, &lockDma, false, 0);
    if (lockDma) {
        func_00259550(1);
    }
    func_0023DA30(registry, 4, D_00435548, &lockDma, false, 0);
    if (lockDma) {
        func_00259550(2);
    }
    func_0023DA30(registry, 4, D_00435558, &guardBand, false, 0);
    if (guardBand) {
        func_00240090(1);
    }
    func_001BCB80(this);
    _iContextOpen = true;
    func_001C2EC0(this);
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc78__19igPsx2VisualContextFv);
#endif

/* Passes to igVisualContext's slot 0x84. */
void igPsx2VisualContext::vfunc84() {
    igVisualContext::vfunc84();
}

/* Capability values of the PS2 context (0 gives 640, 1 gives 448, and so on through a 29-case
   switch). */
int igPsx2VisualContext::getCapability(int capability) {
    switch (capability) {
    case 0:
        return 0x280;
    case 1:
        return 0x1C0;
    case 2:
        return 0x18;
    case 3:
        return 8;
    case 4:
        return 0x20;
    case 5:
        return 0;
    case 6:
        return 0;
    case 8:
        return 1;
    case 22:
        return _maxStageNum;
    case 7:
        return 0x400;
    case 9:
        return 8;
    case 10:
        return 1;
    case 11:
        return 0;
    case 12:
        return 1;
    case 13:
        return 4;
    case 14:
        return 0;
    case 15:
        return 0;
    case 16:
        return 0;
    case 17:
        return 0;
    case 23:
        return 1;
    case 21:
        return 0;
    case 18:
    case 19:
    case 20:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
        break;
    }
    return 0;
}

/* Deletes every display list (slot 0x2F8, from the last); unless keep is set, frees the display
   list table too and clears _pDLists. */
extern "C" void func_001B53F0(igPsx2VisualContext* context, int keep) {
    for (int i = ((Ps2DListTable*)context->_pDLists)->_count - 1; i > -1; i--) {
        context->deleteRenderList(i);
    }
    if (!keep) {
        Ps2DListTable* table = (Ps2DListTable*)context->_pDLists;
        if (table) {
            ig_free_block(table->_entries);
            ig_free_block(table->_free);
            ig_free(table);
        }
        context->_pDLists = NULL;
    }
}

/* Makes a display list and returns its handle, growing the pool by 4 when no handle is free. */
int igPsx2VisualContext::createRenderList() {
    Ps2DListTable* table = (Ps2DListTable*)_pDLists;
    if (table->_freeCount <= 0) {
        table->_entries = (Ps2DListEntry**)ig_realloc_block(table->_entries, (table->_count + 4) * sizeof(Ps2DListEntry*));
        memset(table->_entries + table->_count, 0, 4 * sizeof(Ps2DListEntry*));
        IG_REPORT_WARNING(D_0046EA14, D_00436A20, D_00435450, table->_count);
        if (table->_freeCapacity < 4) {
            table->_free = (unsigned short*)func_0014F6B0(table)->reallocBlock(table->_free, 4 * sizeof(unsigned short));
            table->_freeCapacity = 4;
        }
        for (int i = 0; i < 4; i++) {
            table->_free[i] = table->_count + i;
        }
        table->_freeCount = 4;
        table->_count += 4;
    }
    int handle = table->_free[table->_freeCount - 1];
    table->_freeCount--;
    Ps2DListEntry* entry = new (ig_visual_context_get_driver_data_memory_pool(this)) Ps2DListEntry;
    Ps2DList* list = (Ps2DList*)igIntList::instantiateFromPool(ig_visual_context_get_driver_data_memory_pool(this));
    ((Ps2DListTable*)_pDLists)->_entries[handle] = entry;
    entry->_list = list;
    _dlistErrors = false;
    return handle;
}

/* Deletes display list handle: frees its render list (func_00244D00), releases its object, frees
   the entry and puts the handle back on the free list. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", deleteRenderList__19igPsx2VisualContextFi);

/* Starts recording display list handle list, loading identity blend matrices when fewer than 16
   are set. */
void igPsx2VisualContext::beginRenderList(int list) {
    _currentDListHandle = list;
    if (_blendMatricesCount < 16) {
        func_0023FE00(0, 16);
    }
}

/* Ends display list recording, loading the current blend matrices. True when the list recorded
   without errors. */
bool igPsx2VisualContext::endRenderList() {
    if (_blendMatricesCount > 0) {
        func_0023FE00(_blendMatrices, _blendMatricesCount);
    }
    _currentDListHandle = -1;
    return _dlistErrors == false;
}

/* Draws display list handle; false when the draw reports result 1 or 3. */
bool igPsx2VisualContext::drawRenderList(int handle) {
    Ps2DList* list = ((Ps2DListTable*)_pDLists)->_entries[handle]->_list;
    if (list->_count > 0) {
        int result = func_001BF7D0(this, 0, 0, list->packets()[0], handle);
        if (result == 1 || result == 3) {
            return false;
        }
        int first = 0;
        if (result == 2) {
            first = func_00244690(list->packets()[0]);
        }
        for (int i = 0; i < list->_count; i++) {
            int id = func_00244690(list->packets()[i]);
            if (result == 2 && first != id) {
                func_0023FD90(id, id);
            }
            func_002446B0(list->packets()[i]);
        }
    }
    return true;
}

/* Sets the render-list mode used for new display-list packets. */
extern "C" void ig_psx2_visual_context_set_renderlist_mode(igPsx2VisualContext* context, int mode) {
    context->_renderlistMode = mode;
}

/* While a display list is recorded, starts a PS2 packet for the render-list mode (func_002441D0
   with D_003F31B0[_renderlistMode]) and appends it to the current list's packets. */
extern "C" void func_001B59A0(igPsx2VisualContext* context) {
    if (context->_currentDListHandle >= 0) {
        Ps2DList* list = ((Ps2DListTable*)context->_pDLists)->_entries[context->_currentDListHandle]->_list;
        short* packet = func_002441D0(D_003F31B0[context->_renderlistMode]);
        int index = list->getCount();
        if (index < list->getCapacity()) {
            list->_count++;
        } else {
            func_0013A480(list, index + 1, sizeof(short*));
        }
        list->packets()[index] = packet;
    }
}

/* While a display list is recorded, calls the PS2 layer's func_00244350. */
extern "C" void func_001B5A50(igPsx2VisualContext* context) {
    if (context->_currentDListHandle >= 0) {
        func_00244350();
    }
}

extern "C" void func_0013C8F0(igDriverDatabase* database, int index, const char* value);
extern "C" char D_004355E8[];
extern "C" char D_004355F0[];
extern "C" char D_004355F8[];
/* Driver database properties 1-5: "psx2", "1.0", "sony", "psx2", "1.0". */
void igPsx2VisualContext::fillDriverDatabase(igDriverDatabase* database) {
    func_0013C8F0(database, 1, D_004355E8);
    func_0013C8F0(database, 2, D_004355F0);
    func_0013C8F0(database, 3, D_004355F8);
    func_0013C8F0(database, 4, D_004355E8);
    func_0013C8F0(database, 5, D_004355F0);
}

/* Passes a and b to the PS2 layer's func_00243B20; the context is unused. */
extern "C" void func_001B5B10(igPsx2VisualContext* context, short a, short b) {
    func_00243B20(a, b);
}

/* Calls the PS2 layer's func_0024D430. */
extern "C" void func_001B5B20() {
    func_0024D430();
}

/* Attaches the extension to its PS2 visual context. */
void igPsx2DisableExt::attachToContext(igContext* context) {
    _context = (igPsx2VisualContext*)context;
}

/* Returns disable switch which, one of the debug-override flags: 0 texturing (D_0046EA54), 1
   lighting, 2 blending, 4 fog, 5 depth test, 6 vertex blending, 7 alpha test, 8 clipping, 9
   culling, 10 D_0046EA48, 11 matrix optimisation (D_0046EA40), 12 particle updates (D_0046EA44);
   -1 for any other value. */
int igPsx2DisableExt::getDisable(int which) {
    int result = -1;
    switch (which) {
    case 0:
        result = D_0046EA54;
        break;
    case 1:
        result = D_0046EA18;
        break;
    case 2:
        result = D_0046EA24;
        break;
    case 4:
        result = D_0046EA3C;
        break;
    case 5:
        result = D_0046EA38;
        break;
    case 6:
        result = D_0046EA28;
        break;
    case 7:
        result = D_0046EA2C;
        break;
    case 8:
        result = D_0046EA30;
        break;
    case 9:
        result = D_0046EA34;
        break;
    case 10:
        result = D_0046EA48;
        break;
    case 11:
        result = D_0046EA40;
        break;
    case 12:
        result = D_0046EA44;
        break;
    }
    return result;
}

/* Sets disable switch which (the numbering of slot 0x70); other values do nothing. */
void igPsx2DisableExt::setDisable(int which, bool value) {
    switch (which) {
    case 0:
        D_0046EA54 = value;
        break;
    case 1:
        D_0046EA18 = value;
        break;
    case 2:
        D_0046EA24 = value;
        break;
    case 4:
        D_0046EA3C = value;
        break;
    case 5:
        D_0046EA38 = value;
        break;
    case 6:
        D_0046EA28 = value;
        break;
    case 7:
        D_0046EA2C = value;
        break;
    case 8:
        D_0046EA30 = value;
        break;
    case 9:
        D_0046EA34 = value;
        break;
    case 10:
        D_0046EA48 = value;
        break;
    case 11:
        D_0046EA40 = value;
        break;
    case 12:
        D_0046EA44 = value;
        break;
    }
}

/* Sets the current vertex colour from a float colour (alpha halved for the GS), counting a
   redundant set in D_00471F10. */
void igPsx2VisualContext::setColor(const igVec4f* color) {
    unsigned int packed = ig_vec4f_pack_color(color, 1);
    if (_currentColor == (packed & 0xFFFFFF) | ((packed >> 1) & 0x7F000000) + (packed & 0x1000000)) {
        D_00471F10++;
    }
    _currentColor = (packed & 0xFFFFFF) | ((packed >> 1) & 0x7F000000) + (packed & 0x1000000);
    func_0024CF30(_currentColor);
}

/* Sets the current vertex colour from a packed colour (alpha halved for the GS) and sends it to
   the PS2 layer. */
void igPsx2VisualContext::setColor(unsigned int color) {
    if (_currentColor == (color & 0xFFFFFF) | ((color >> 1) & 0x7F000000) + (color & 0x1000000)) {
        D_00471F10++;
    }
    _currentColor = (color & 0xFFFFFF) | ((color >> 1) & 0x7F000000) + (color & 0x1000000);
    func_0024CF30(_currentColor);
}

/* Returns the current vertex colour as floats (alpha scaled from the GS's 0-0x80 range). */
void igPsx2VisualContext::getColor(igVec4f* colour) {
    colour->x = 0.0078125f * (float)((_currentColor >> 24) & 0xFF);
    colour->y = 0.003921569f * (float)((_currentColor >> 16) & 0xFF);
    colour->z = 0.003921569f * (float)((_currentColor >> 8) & 0xFF);
    colour->w = 0.003921569f * (float)(_currentColor & 0xFF);
}

/* Returns the current vertex colour packed, alpha doubled back to 0-0xFF. */
unsigned int igPsx2VisualContext::getColor() {
    unsigned int color = _currentColor;
    unsigned int high = (color & 0x80000000) >> 7;
    return (color & 0xFFFFFF) | (high + (((color & 0xFF000000) - high) << 1));
}

/* Sets the visual mask _vMask. */
void igPsx2VisualContext::setGeometryMask(const unsigned int* mask) {
    _vMask = *mask;
}

/* Returns the visual mask (_vMask). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getGeometryMask__19igPsx2VisualContextFv);

/* Binds the vertex array to draw from, counting a redundant bind. */
void igPsx2VisualContext::setVertexArray(igVertexArray* array) {
    if (_pVertexArray == array) {
        D_00471F30[0]++;
    }
    _pVertexArray = (igPsx2VertexArray1_1*)array;
    if (array) {
        setVertexArray2(NULL, 0);
    }
}

/* Returns the bound vertex array. */
igVertexArray* igPsx2VisualContext::getVertexArray() {
    return _pVertexArray;
}

/* Binds the strip length array, counting a redundant bind. */
void igPsx2VisualContext::setStripLengthArray(igPrimLengthArray* array) {
    if (_pStripLengthArray == array) {
        D_00471F30[1]++;
    }
    _pStripLengthArray = array;
}

/* Binds the index array, counting a redundant bind. */
void igPsx2VisualContext::setIndexArray(igIndexArray* array) {
    if (_pIndexArray == array) {
        D_00471F30[2]++;
    }
    _pIndexArray = array;
}

/* Returns the bound index array. */
igIndexArray* igPsx2VisualContext::getIndexArray() {
    return _pIndexArray;
}

extern "C" void ig_ps2_draw_points(int count);
extern "C" void ig_ps2_draw_lines(int count);
extern "C" void ig_ps2_draw_line_strip(int count);
extern "C" void ig_ps2_draw_triangles(int count);
extern "C" void ig_ps2_draw_indexed_triangles(int count, unsigned short* indices);
extern "C" void ig_ps2_draw_triangle_strip(int count);
extern "C" void ig_ps2_draw_indexed_triangle_strip(int count, unsigned short* indices);
extern "C" void ig_ps2_draw_triangle_fan(int count);
extern "C" void ig_ps2_draw_indexed_triangle_fan(int count, unsigned short* indices);
extern "C" void ig_ps2_draw_sprites(int count);
extern "C" void ig_ps2_draw_indexed_sprites(int count, unsigned short* indices);
extern "C" void func_001B6630(igPsx2VisualContext* context, int count, int first, char* positions, char* normals,
                              void (*draw)(int), void (*drawIndexed)(int, unsigned short*));
extern "C" void func_001C7750(igPsx2VisualContext* context, int prim, int count, int offset, int lengthIndex);
extern "C" void func_001B6E70(igPsx2VertexArray1_1* array, int sequence);
/* Draws count primitives of type prim from offset: points, lines, line strips, triangles,
   strips and fans through the PS2 layer's draw functions, 0x1000 (sprites) with the second
   texture-coordinate set and component 15 in place of the normals. */
void igPsx2VisualContext::drawPrimitives(int prim, unsigned int count, unsigned int offset) {
    if (_pVertexArray) {
        char* positions = NULL;
        char* normals = NULL;
        int result = func_001BF7D0(this, &positions, &normals, (short*)-1, -1);
        func_001B59A0(this);
        switch (prim) {
        case 0:
            func_001B6630(this, count, offset, positions, normals, ig_ps2_draw_points, NULL);
            break;
        case 1:
            func_001B6630(this, count * 2, offset, positions, normals, ig_ps2_draw_lines, NULL);
            break;
        case 2:
            func_001B6630(this, count + 1, offset, positions, normals, ig_ps2_draw_line_strip, NULL);
            break;
        case 3:
            func_001B6630(this, count * 3, offset, positions, normals, ig_ps2_draw_triangles, ig_ps2_draw_indexed_triangles);
            break;
        case 4:
            func_001B6630(this, count + 2, offset, positions, normals, ig_ps2_draw_triangle_strip, ig_ps2_draw_indexed_triangle_strip);
            break;
        case 5:
            func_001B6630(this, count + 2, offset, positions, normals, ig_ps2_draw_triangle_fan, ig_ps2_draw_indexed_triangle_fan);
            break;
        default:
            if (prim == 0x1000) {
                char* p = (char*)_pVertexArray->_vdata[15];
                char* sizes = p ? p : NULL; /* the game tests p and selects it or NULL */
                unsigned int start = _pIndexArray ? 0 : offset;
                p = (char*)_pVertexArray->_vdata[12];
                char* texCoords = NULL;
                if (p) {
                    texCoords = p + start * 8;
                }
                func_00246FF0(1, texCoords);
                func_001B6630(this, count, offset, positions, sizes, ig_ps2_draw_sprites, ig_ps2_draw_indexed_sprites);
            }
            break;
        }
        if (result == 1) {
            func_001B6E70(_pVertexArray, func_00246520());
        }
        func_001B5A50(this);
        if (_pVertexArray->_usageFlags & 4) {
            _pVertexArray->_lSequence = func_00246520();
        }
    } else {
        func_001C7750(this, prim, count, offset, 0);
    }
}

extern "C" void func_001B6630(igPsx2VisualContext* context, int count, int first, char* positions, char* normals,
                              void (*draw)(int), void (*drawIndexed)(int, unsigned short*));
extern "C" void func_001B6840(igPsx2VisualContext* context, int first);
extern "C" void func_001C7750(igPsx2VisualContext* context, int prim, int count, int offset, int lengthIndex);
extern "C" void ig_ps2_draw_line_strip(int count);
extern "C" void ig_ps2_draw_triangle_fan(int count);
extern "C" void ig_ps2_draw_indexed_triangle_fan(int count, unsigned short* indices);
extern "C" void ig_ps2_draw_triangle_strip(int count);
extern "C" void ig_ps2_draw_indexed_triangle_strip(int count, unsigned short* indices);
extern "C" void ig_ps2_draw_strips(int count, unsigned int* lengths);
extern "C" void func_001B6E70(igPsx2VertexArray1_1* array, int sequence);

/* Draws count strips from the bound vertex array, their lengths taken from the strip length
   array from entry lengthIndex and their vertices from offset. */
void igPsx2VisualContext::drawPrimitives(int mode, int count, int offset, int lengthIndex) {
    if (_pVertexArray) {
        char* positions = NULL;
        char* normals = NULL;
        int result = func_001BF7D0(this, &positions, &normals, (short*)-1, -1);
        func_001B59A0(this);
        unsigned int* lengths = (unsigned int*)_pStripLengthArray->_lengthData + lengthIndex;
        switch (mode) {
        case 0:
            for (int i = 0; i < count; i++) {
                func_001B6630(this, *lengths, offset, positions, normals, ig_ps2_draw_line_strip, NULL);
                offset += *lengths;
                lengths++;
            }
            break;
        case 2:
            for (int i = 0; i < count; i++) {
                func_001B6630(this, *lengths, offset, positions, normals, ig_ps2_draw_triangle_fan, ig_ps2_draw_indexed_triangle_fan);
                offset += *lengths;
                lengths++;
            }
            break;
        case 1:
            if (_pIndexArray) {
                for (int i = 0; i < count; i++) {
                    func_001B6630(this, *lengths, offset, positions, normals, ig_ps2_draw_triangle_strip, ig_ps2_draw_indexed_triangle_strip);
                    offset += *lengths;
                    lengths++;
                }
            } else {
                unsigned int component = _texCoordIndex[0] + 11;
                char* p = (char*)_pVertexArray->_vdata[component];
                char* texCoords = NULL;
                if (p) {
                    texCoords = p + offset * 8;
                }
                p = (char*)_pVertexArray->_vdata[2];
                char* colors = NULL;
                if (p) {
                    colors = p + offset * 4;
                }
                func_001B6840(this, offset);
                func_00247010(positions + offset * 12, normals + offset * 12, colors, texCoords);
                ig_ps2_draw_strips(count, lengths);
            }
            break;
        }
        func_001B5A50(this);
        if (result == 1) {
            func_001B6E70(_pVertexArray, func_00246520());
        }
        if (_pVertexArray->_usageFlags & 4) {
            _pVertexArray->_lSequence = func_00246520();
        }
    } else {
        func_001C7750(this, mode + 0x2000, count, offset, lengthIndex);
    }
}

/* Draws count vertices from first of the bound vertex array with draw, or with drawIndexed and
   the index array when one is bound; in multistage mode it first hands over the further passes'
   texture coordinates (func_001B6840). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6630);

/* In multistage pixel pipeline mode with more than one pass, hands the PS2 layer (func_00246FF0)
   the texture coordinates of each further pass: the bound vertex array's set
   _texCoordIndex[pass] from vertex first, or from vertex 0 when an index array is bound. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6840);

/* Begins a frame: notes the start time for the frame-rate display and counts down the active
   context nodes, starting (func_0024CC30) each one whose count reaches 0. Returns true. */
bool igPsx2VisualContext::vfunc2A8() {
    igPsx2ContextNode* node;
    if (_showFrameRate) {
        _frameStartTime = _timer->getElapsedTime();
    }
    node = _unknown610;
    if (node != NULL) {
        for (; node != NULL; node = node->_next) {
            if (node->_10) {
                if (node->_08 == 0) {
                    func_0024CC30(node->_18);
                    node->_3A8 = _timer->getElapsedTime();
                }
                node->_08--;
            }
        }
    }
    return true;
}

extern "C" void func_001C1120(igPsx2VisualContext* context, igPsx2ContextNode* node);

/* Ends a frame: requests the flip and ends the PS2 frame, feeds the frame-rate counter (slot
   0x68) from the timer, and finishes the context nodes whose count has run out. */
void igPsx2VisualContext::vfunc2AC() {
    float time = 0.0f;
    igPsx2ContextNode* node;
    if (_showFrameRate) {
        time = _timer->getElapsedSeconds();
        _timer->reset();
    }
    ig_ps2_flip_request();
    ig_ps2_frame_end();
    if (_showFrameRate) {
        vfunc68(time, time - _frameStartTime);
        vfunc6C(time);
        _primitiveCount = 0;
    }
    node = _unknown610;
    if (node != NULL) {
        for (; node != NULL; node = node->_next) {
            if (node->_10 && node->_08 == -node->_04) {
                func_0024CC30(node->_1E0);
                node->_3A8 = _timer->getElapsedTime();
                func_001C1120(this, node);
                node->_10 = false;
            }
        }
    }
}

/* Passes on to the PS2 layer's func_0025B2B0; the context is unused. */
extern "C" void func_001B6AF0(igPsx2VisualContext* context, bool on) {
    func_0025B2B0(on);
}

/* Issues a GS signal and waits for it, so everything sent before has been drawn, then calls
   func_0025B2A0. */
void igPsx2VisualContext::vfunc2B0() {
    ig_ps2_gs_signal_wait(ig_ps2_gs_signal_issue(1));
    func_0025B2A0();
}

/* Makes a new igVertexArray in source's format (slot 0x58) and copies source's vertex components
   into it through the get and set slots; returns it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc438__19igPsx2VisualContextFP13igVertexArray);

/* Records sequence as the PS2 packet sequence the array's last used vertex buffer waits for
   (_pWaitSeqList[_lastArrayUsed]). */
extern "C" void func_001B6E70(igPsx2VertexArray1_1* array, int sequence) {
    long value = sequence;
    int index = array->_lastArrayUsed;
    igPsx2LongList* list = array->_pWaitSeqList;
    if (list->_count && index >= 0 && index < list->_count) {
        ((long*)list->_data)[index] = value;
    }
}

/* Attaches the extension to its PS2 visual context, the first time only. */
void igPsx2BlendEquationExt::attachToContext(igContext* context) {
    if (context != NULL && _context == NULL) {
        _context = (igPsx2VisualContext*)context;
    }
}

extern "C" void ig_ps2_gs_set_alpha(int a, int b, int c, int d, int fix);

/* Sends the GS alpha-blend setting for the blend equation: 1 subtracts the frame buffer from the
   source, 2 subtracts the source from the frame buffer (scaled by destination alpha when the
   blend functions are DESTINATION_ALPHA and ONE); 0 (add) leaves the normal setting. */
void igPsx2BlendEquationExt::applyEquation() {
    if (_equation == 2) {
        IG_GFX_BLENDING_FUNCTION src = _context->getBlendSrcMode();
        IG_GFX_BLENDING_FUNCTION dst = _context->getBlendDestMode();
        if (src == IG_GFX_BLENDING_FUNCTION_DESTINATION_ALPHA && dst == IG_GFX_BLENDING_FUNCTION_ONE) {
            ig_ps2_gs_set_alpha(2, 0, 1, 1, 0);
        } else {
            ig_ps2_gs_set_alpha(1, 0, 2, 2, 0x80);
        }
    } else if (_equation == 1) {
        ig_ps2_gs_set_alpha(0, 1, 2, 2, 0x80);
    }
}

/* Attaches the extension to its PS2 visual context. */
void igPsx2DecalExt::attachToContext(igContext* context) {
    _context = (igPsx2VisualContext*)context;
}

/* Stores the decal offset and sends offset times _offsetUnits to the PS2 layer (func_002614B0). */
void igPsx2DecalExt::vfunc70(unsigned int offset) {
    _decalOffset = offset;
    func_002614B0(offset * _offsetUnits);
}

/* Undoes the GS-side changes of slot 0x4C: the alpha scaling (func_001A37D0) and, for channel
   order 0x66, the channel swap (slot 0x80). */
void igPsx2Image::convertToWriteProxy(igMetaObject* meta) {
    func_001A37D0(this);
    if (_order == 0x66) {
        swapOrder();
    }
}

/* Prepares the image for the GS: an image in channel order 100 (or 0, taken as 100) has its
   channels swapped through slot 0x80, then its alpha is scaled (func_001A3B40). Slot 0x48 is the
   reverse. */
void igPsx2Image::convertFromAbstractProxy(igMetaObject* meta) {
    if (_order == 0x64 || _order == 0) {
        _order = 0x64;
        swapOrder();
    }
    func_001A3B40(this);
}

/* Passes to igObject's slot 0x28. */
void igPsx2Image::construct() {
    igObject::construct();
}

/* Passes to igMemoryImage's slot 0x2C. */
void igPsx2Image::destruct() {
    igMemoryImage::destruct();
}

/* Copies other through igMemoryImage's slot 0x54. */
void igPsx2Image::copy(igImage* other, bool flag) {
    igMemoryImage::copy(other, flag);
    other->getMeta();
}

/* Converts source to format in place where the PS2 can: the luminance, alpha and 4-bit pairs to
   each other and to the 8-bit index format X_8 (only the bit counts change). */
bool igPsx2Image::vfuncA0(IG_GFX_TEXTURE_FORMAT format, igImage* source) {
    bool ok = false;
    switch (source->_pfmt) {
    case IG_GFX_TEXTURE_FORMAT_L_8:
        switch (format) {
        case IG_GFX_TEXTURE_FORMAT_X_8:
            ok = true;
            break;
        case IG_GFX_TEXTURE_FORMAT_A_8:
        case IG_GFX_TEXTURE_FORMAT_L_8:
            ok = true;
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
        switch (format) {
        case IG_GFX_TEXTURE_FORMAT_X_8:
            ok = true;
            break;
        case IG_GFX_TEXTURE_FORMAT_L_8:
        case IG_GFX_TEXTURE_FORMAT_A_8:
            ok = true;
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        switch (format) {
        case IG_GFX_TEXTURE_FORMAT_X_8:
            ok = true;
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8:
            break;
        }
        break;
    }
    if (ok) {
        if (this != source || !_localImage) {
            copy(source, true);
        }
        switch (source->_pfmt) {
        case IG_GFX_TEXTURE_FORMAT_L_8:
            switch (format) {
            case IG_GFX_TEXTURE_FORMAT_X_8:
                setFormat(IG_GFX_TEXTURE_FORMAT_X_8);
                _bitsInt = 0;
                _bitsIdx = 8;
                ok = true;
                break;
            case IG_GFX_TEXTURE_FORMAT_A_8:
                setFormat(IG_GFX_TEXTURE_FORMAT_A_8);
                _bitsInt = 0;
                _bitsAlpha = 8;
                break;
            case IG_GFX_TEXTURE_FORMAT_L_8:
                break;
            }
            break;
        case IG_GFX_TEXTURE_FORMAT_A_8:
            switch (format) {
            case IG_GFX_TEXTURE_FORMAT_X_8:
                setFormat(IG_GFX_TEXTURE_FORMAT_X_8);
                _bitsAlpha = 0;
                _bitsIdx = 8;
                ok = true;
                break;
            case IG_GFX_TEXTURE_FORMAT_L_8:
                setFormat(IG_GFX_TEXTURE_FORMAT_L_8);
                _bitsAlpha = 0;
                _bitsInt = 8;
                break;
            case IG_GFX_TEXTURE_FORMAT_A_8:
                break;
            }
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_88_16:
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8:
            switch (format) {
            case IG_GFX_TEXTURE_FORMAT_X_8:
                setFormat(IG_GFX_TEXTURE_FORMAT_X_8);
                _bitsInt = 0;
                _bitsAlpha = 0;
                _bitsIdx = 8;
                ok = true;
                _pz = 1;
                break;
            case IG_GFX_TEXTURE_FORMAT_LA_44_8:
                break;
            }
            break;
        }
    }
    return ok;
}

extern const char D_00435698[];
extern const char D_004356A0[];
extern const char D_004356A8[];
extern const char D_004356B0[];
extern "C" void func_0016ACE0(igStringObj* string, const char* value);

/* Loads by file extension: ".tga" or ".TGA" through igTgaLoader (taking name as the image's
   name), ".png" through igFileImagePng (copying the result in). False for any other extension. */
bool igPsx2Image::loadFile(const char* name) {
    bool result = false;
    const char* extension = func_001A4290(name);
    if (extension && (!strcmp(extension, D_00435698) || !strcmp(extension, D_004356A0))) {
        igRef<igStringObj> path(igStringObj::instantiateFromPool(func_00160E30(this)), igTakeOver);
        func_0016ACE0(path, name);
        igRef<igTgaLoader> loader(igTgaLoader::instantiateFromPool(func_00160E30(this)), igTakeOver);
        result = loader->vfunc54(path, this);
        func_0019FC00(this, name);
        return result;
    }
    if (extension && (!strcmp(extension, D_004356A8) || !strcmp(extension, D_004356B0))) {
        igRef<igFileImagePng> png(igFileImagePng::instantiateFromPool(func_00160E30(this)), igTakeOver);
        result = png->load(name);
        if (result) {
            copy(png, true);
        }
    }
    return result;
}

/* Reads the body of an image in Alchemy's raw format (after the magic word): size, width,
   height, depth, a word, the packed channel bits and the pixels. */
bool igPsx2Image::readRaw(igFile* file) {
    int skipped;
    unsigned int bits;
    file->read(&_imageSize, 4, 1);
    file->read(&_px, 4, 1);
    file->read(&_py, 4, 1);
    file->read(&_pz, 4, 1);
    file->read(&_ps, 4, 1);
    file->read(&bits, 4, 1);
    _bitsRed = bits >> 24 & 0xFF;
    _bitsGrn = bits >> 16 & 0xFF;
    _bitsBlu = bits >> 8 & 0xFF;
    _bitsAlpha = bits & 0xFF;
    _bitsIdx = 0;
    _bitsInt = 0;
    _bitsDepth = 0;
    file->read(&skipped, 4, 1);
    file->read(&skipped, 4, 1);
    _pImage = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
    _localImage = true;
    file->read(_pImage, 1, _imageSize);
    file->fclose();
    _pfmt = func_001A3380(_pz);
    _order = 0x66;
    func_001A3B40(this);
    return true;
}

/* Writes the image in Alchemy's raw format (magic 0x312A57F2), from a copy whose GS alpha
   scaling is undone. */
int igPsx2Image::writeRaw(igFile* file) {
    igRef<igImage> image(igImage::instantiateFromPool(func_00160E30(this)), igTakeOver);
    image->copy(this, true);
    func_001A37D0(image);
    int word = 0x312A57F2;
    unsigned int bits;
    file->write(&word, 4, 1);
    file->write(&_imageSize, 4, 1);
    file->write(&_px, 4, 1);
    file->write(&_py, 4, 1);
    file->write(&_pz, 4, 1);
    file->write(&_ps, 4, 1);
    bits = _bitsRed << 24 | _bitsGrn << 16 | _bitsBlu << 8 | _bitsAlpha;
    file->write(&bits, 4, 1);
    word = 0;
    file->write(&word, 4, 1);
    file->write(&word, 4, 1);
    file->write(image->_pImage, 1, _imageSize);
    file->fclose();
    igRef<igFile>::release(file);
    return 1;
}

/* Reads an image in Alchemy's native format from an open file, then derives the format from the
   depth and scales the alpha for the GS. */
bool igPsx2Image::vfuncA8(igFile* file) {
    int imageSize;
    unsigned int depth;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    file->read(&_imageSize, 4, 1);
    file->read(&_pz, 4, 1);
    file->read(&_px, 4, 1);
    file->read(&_py, 4, 1);
    _ps = 1;
    _pImage = (unsigned char*)func_00160BE0(this, _imageSize, 0x80);
    _localImage = true;
    file->read(_pImage, 1, _imageSize);
    file->fclose();
    _pfmt = func_001A3380(_pz);
    func_001A3B40(this);
    IG_GFX_TEXTURE_FORMAT format = _pfmt;
    func_001A27B0(this, format, _px, _py, &imageSize, &depth, &bytesPerRow);
    _bytesPerRow = bytesPerRow;
    func_001A2F10(format, &bitsInt, &bitsIdx, &bitsRed, &bitsGrn, &bitsBlu, &bitsAlpha, &bitsDepth);
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    _order = 0x66;
    igObjectRef::release(file);
    return 1;
}

/* Sets format, width, height and channel order, allocates fresh pixels and copies pixels in. */
void igPsx2Image::vfunc8C(unsigned char* pixels, IG_GFX_TEXTURE_FORMAT format, unsigned int order, unsigned short x, unsigned short y) {
    setFormat(format);
    setPx(x);
    setPy(y);
    setOrder(order);
    allocImage();
    memcpy(_pImage, pixels, _imageSize);
}

/* Channel swap for RGBA_8888_32 pixels; nothing to do on the PS2. */
void igPsx2ImageConvert::swapOrderRGBA_8888_32(unsigned char* data, int count, const int* order) {
}

/* Channel swap for a row of RGB_888_24 pixels; nothing to do on the PS2. */
void igPsx2ImageConvert::swapOrderRGB_888_24(unsigned char* data, int count, const int* order) {
}

/* Swaps red and blue of count RGBA_5551_16 pixels and moves the one-bit alpha between the low
   and high bit, in the direction *format (channel order 100 or not) gives. */
void igPsx2ImageConvert::swapOrderRGBA_5551_16(unsigned char* data, int count, const int* format) {
    if (*format == 100) {
        for (int i = 0; i < count; i++) {
            unsigned int pixel = data[0];
            pixel |= data[1] << 8;
            unsigned int swapped = ((pixel & 0xF800) >> 11) | ((pixel & 0x7C0) >> 1) | ((pixel & 0x3E) << 9) | ((pixel & 0x1) ? 0x8000 : 0);
            data[0] = swapped;
            data[1] = (swapped & 0xFF00) >> 8;
            data += 2;
        }
    } else {
        unsigned int pixel;
        unsigned int swapped;
        int i;
        for (i = 0; i < count; i++) {
            pixel = data[0];
            pixel |= data[1] << 8;
            swapped = ((pixel & 0x7C00) >> 9) | ((pixel & 0x3E0) << 1) | ((pixel & 0x1F) << 11) | ((pixel & 0x8000) ? 1 : 0);
            data[0] = swapped;
            data[1] = (swapped & 0xFF00) >> 8;
            data += 2;
        }
    }
}

/* Reverses the four 4-bit channels of count RGBA_4444_16 pixels (channel order 100 only). */
void igPsx2ImageConvert::swapOrderRGBA_4444_16(unsigned char* data, int count, const int* format) {
    if (*format == 100) {
        for (int i = 0; i < count; i++) {
            unsigned int pixel = data[0];
            pixel |= data[1] << 8;
            unsigned int swapped = ((pixel & 0xF) << 12) | ((pixel & 0xF0) << 4) | ((pixel & 0xF00) >> 4) | ((pixel & 0xF000) >> 12);
            data[0] = swapped;
            data[1] = (swapped & 0xFF00) >> 8;
            data += 2;
        }
    } else {
        unsigned int pixel;
        unsigned int swapped;
        int i;
        for (i = 0; i < count; i++) {
            pixel = data[0];
            pixel |= data[1] << 8;
            swapped = ((pixel & 0xF000) >> 12) | ((pixel & 0xF00) >> 4) | ((pixel & 0xF0) << 4) | ((pixel & 0xF) << 12);
            data[0] = swapped;
            data[1] = (swapped & 0xFF00) >> 8;
            data += 2;
        }
    }
}

/* Swaps red and blue of count RGB_565_16 pixels. */
void igPsx2ImageConvert::swapOrderRGB_565_16(unsigned char* data, int count, const int* order) {
    for (int i = 0; i < count; i++) {
        unsigned int pixel = data[0];
        pixel |= data[1] << 8;
        unsigned int swapped = ((pixel & 0xF800) >> 11) | (pixel & 0x7E0) | ((pixel & 0x1F) << 11);
        data[0] = swapped;
        data[1] = (swapped & 0xFF00) >> 8;
        data += 2;
    }
}

/* Channel swap for RGB_332_8 pixels; nothing to do on the PS2. */
void igPsx2ImageConvert::swapOrderRGB_332_8(unsigned char* data, int count, const int* order) {
}

/* Channel swap for LA_88_16 pixels; nothing to do on the PS2. */
void igPsx2ImageConvert::swapOrderLA_88_16(unsigned char* data, int count, const int* order) {
}

/* Channel swap for RGBA_2222_8 pixels; nothing to do on the PS2. */
void igPsx2ImageConvert::swapOrderRGBA_2222_8(unsigned char* data, int count, const int* order) {
}

/* Swaps the two 4-bit halves of count LA_44_8 pixels. */
void igPsx2ImageConvert::swapOrderLA_44_8(unsigned char* data, int count, const int* order) {
    for (int i = 0; i < count; i++) {
        *data = ((*data & 0xF0) >> 4) | ((*data & 0xF) << 4);
        data++;
    }
}

/* Channel swap for RGBA_3328_16 pixels; nothing to do on the PS2. */
void igPsx2ImageConvert::swapOrderRGBA_3328_16(unsigned char* data, int count, const int* order) {
}

/* Flips the channel order between 100 and 102; false for any other order. */
bool igPsx2Image::toggleOrder() {
    bool result = true;
    if (_order == 100) {
        _order = 102;
    } else if (_order == 102) {
        _order = 100;
    } else {
        result = false;
    }
    return result;
}

extern "C" void func_001B8840(unsigned short* dst, const unsigned char* src, int count);
extern "C" void func_001B88B0(unsigned char* dst, const unsigned short* src, int count);
extern "C" void func_001B83E0(unsigned int* dst, const unsigned short* src, int count);
extern "C" void func_001B8740(unsigned short* dst, const unsigned int* src, int count);
extern "C" void func_001B8460(unsigned char* dst, const unsigned short* src, int count);
extern "C" void func_001B8690(unsigned short* dst, const unsigned char* src, int count);
extern "C" void func_001B84D0(unsigned int* dst, const unsigned short* src, int count);
extern "C" void func_001B87C0(unsigned short* dst, const unsigned int* src, int count);
extern "C" void func_001A40D0(unsigned char* dst, unsigned char* src, int count);
extern "C" void func_001B8370(unsigned int* dst, const unsigned char* src, int count, igClut* clut);
extern "C" void func_001B8580(unsigned int* dst, const unsigned char* src, int count, const unsigned char* alphaSrc);
extern "C" void func_001B8610(unsigned short* dst, const unsigned char* src, int count, const unsigned char* alphaSrc);
extern "C" void func_001B86F0(unsigned char* dst, const unsigned int* src, int count);
extern "C" void func_001B8900(unsigned int* dst, const unsigned short* src, int count);
extern "C" void func_001B8960(unsigned char* dst, const unsigned short* src, int count);
extern "C" void func_001B89B0(unsigned char* dst, const unsigned short* src, int count);
extern "C" void func_001B8A20(void* dst, const void* src, int size);
extern "C" void func_001B8A30(unsigned char* dst, const unsigned char* src, int count);
extern "C" void func_001B8A90(unsigned char* dst, const unsigned char* src, int count);
extern "C" void func_001B8AE0(void* dst, const void* src, int size);
extern "C" void func_001B8B00(void* dst, const void* src, int size);

/* The converter from one texture format to another, or NULL when there is none (the same format
   included); order, width and height are not used here. */
igImageConvertFunc igPsx2ImageConvert::getConverter(unsigned int order, IG_GFX_TEXTURE_FORMAT from, IG_GFX_TEXTURE_FORMAT to, unsigned int width, unsigned int height) {
    switch (from) {
    case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8:
            return (igImageConvertFunc)func_001A40D0;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4:
            return (igImageConvertFunc)func_001A4030;
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
            return (igImageConvertFunc)func_001B8370;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
            return (igImageConvertFunc)func_001B83E0;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
            return (igImageConvertFunc)func_001B8460;
        case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
            return (igImageConvertFunc)func_001B84D0;
        case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
            return (igImageConvertFunc)func_001B8580;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
            return (igImageConvertFunc)func_001B8610;
        case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
            return (igImageConvertFunc)func_001B8690;
        case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
            return (igImageConvertFunc)func_001B86F0;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
            return (igImageConvertFunc)func_001B8740;
        case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
            return (igImageConvertFunc)func_001B87C0;
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_L_8:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_A_8:
            return (igImageConvertFunc)func_001A40B0;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8:
            return (igImageConvertFunc)func_001B8AE0;
        case IG_GFX_TEXTURE_FORMAT_L_8:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_L_8:
            return (igImageConvertFunc)func_001A4090;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8:
            return (igImageConvertFunc)func_001B8B00;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4:
            return (igImageConvertFunc)func_001B8A90;
        case IG_GFX_TEXTURE_FORMAT_A_8:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
            return (igImageConvertFunc)func_001B8900;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8:
            return (igImageConvertFunc)func_001B88B0;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8:
            return (igImageConvertFunc)func_001B8960;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4:
            return (igImageConvertFunc)func_001B89B0;
        case IG_GFX_TEXTURE_FORMAT_LA_88_16:
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        switch (to) {
        case IG_GFX_TEXTURE_FORMAT_LA_88_16:
            return (igImageConvertFunc)func_001B8840;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX8:
            return (igImageConvertFunc)func_001B8A20;
        case IG_GFX_TEXTURE_FORMAT_CLUT_INDEX4:
            return (igImageConvertFunc)func_001B8A30;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8:
            break;
        }
        break;
    }
    return NULL;
}

/* Returns the PS2 row converter for the packed formats LA_44_8, RGBA_5551_16, RGB_565_16,
   RGBA_4444_16 and X_4: with reverse the one that widens format to 32-bit pixels, otherwise the
   one that packs 32-bit pixels into format; NULL for other formats. */
igImageConvertFunc igPsx2ImageConvert::getConverter(unsigned int order, IG_GFX_TEXTURE_FORMAT format, bool reverse) {
    igImageConvertFunc result;
    switch (format) {
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        result = reverse ? (igImageConvertFunc)func_001B8840 : (igImageConvertFunc)func_001B88B0;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        result = reverse ? (igImageConvertFunc)func_001B83E0 : (igImageConvertFunc)func_001B8740;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        result = reverse ? (igImageConvertFunc)func_001B8460 : (igImageConvertFunc)func_001B8690;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        result = reverse ? (igImageConvertFunc)func_001B84D0 : (igImageConvertFunc)func_001B87C0;
        break;
    case IG_GFX_TEXTURE_FORMAT_X_4:
        result = reverse ? (igImageConvertFunc)func_001A40D0 : (igImageConvertFunc)func_001A4030;
        break;
    default:
        result = NULL;
        break;
    }
    return result;
}

/* Expands count 8-bit CLUT indices to 32-bit colours through clut's entries (back to front, so
   dst may overlap src) and marks the CLUT dirty. An index at or past the entry count reads entry
   _numEntries, one past the last. */
extern "C" void func_001B8370(unsigned int* dst, const unsigned char* src, int count, igClut* clut) {
    unsigned int* table;
    int max;
    const unsigned char* s;
    unsigned int* d;
    s = src + count - 1;
    clut->_clutDirty = true;
    table = (unsigned int*)clut->_pData;
    max = clut->_numEntries;
    d = dst + count - 1;
    for (int i = 0; i < count; i++, s--, d--) {
        int index = *s;
        *d = table[index >= max ? max : index];
    }
}

/* Row converter RGBA_5551_16 to 32 bits (igPsx2ImageConvert slot 0x54, unpacking): the alpha bit
   becomes the GS's 0x80, back to front. */
extern "C" void func_001B83E0(unsigned int* dst, const unsigned short* src, int count) {
    unsigned int* d = dst + count - 1;
    const unsigned short* s = src + count - 1;
    for (int i = 0; i < count; i++) {
        unsigned int pixel = *s;
        *d = ((pixel & 0x8000) >> 8) << 24 | (pixel & 0x7C00) << 9 | (pixel & 0x3E0) << 6 | (pixel & 0x1F) << 3;
        s--;
        d--;
    }
}

/* Row converter RGB_565_16 to RGB_888_24 (unpacking), back to front. */
extern "C" void func_001B8460(unsigned char* dst, const unsigned short* src, int count) {
    unsigned char* d;
    const unsigned short* s;
    d = dst + count * 3 - 3;
    s = src + count - 1;
    for (int i = 0; i < count; i++) {
        unsigned int pixel = *s;
        d[0] = (pixel & 0x1F) << 3;
        d[1] = (pixel >> 3) & 0xFC;
        d[2] = (pixel >> 8) & 0xF8;
        s--;
        d -= 3;
    }
}

/* Widens count 16-bit 4444 pixels from src into 32-bit pixels at dst: each nibble repeated to a
   byte, the top nibble's alpha halved with rounding for the GS. It works from the last pixel
   back, so dst may overlap src. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B84D0);

/* Widens count RGB_888_24 pixels to 32 bits, all with one alpha: *alphaSrc halved for the GS, or
   0x80 without it; back to front. */
extern "C" void func_001B8580(unsigned int* dst, const unsigned char* src, int count, const unsigned char* alphaSrc) {
    unsigned int* d = dst + count - 1;
    const unsigned char* s = src + count * 3 - 3;
    unsigned int alpha = 0x80000000;
    if (alphaSrc) {
        unsigned int a = *alphaSrc;
        alpha = (a >> 1) + (a & 1);
        alpha <<= 24;
    }
    for (int i = 0; i < count; i++) {
        *d = alpha | s[2] << 16 | s[1] << 8 | s[0];
        s -= 3;
        d--;
    }
}

/* Packs count RGB_888_24 pixels to 5551, all with one alpha bit: the top bit of *alphaSrc, or
   set without it. */
extern "C" void func_001B8610(unsigned short* dst, const unsigned char* src, int count, const unsigned char* alphaSrc) {
    unsigned int alpha = 0x8000;
    if (alphaSrc) {
        alpha = (*alphaSrc & 0x80) << 8;
        alpha &= 0x8000;
    }
    for (int i = 0; i < count; i++) {
        *dst = alpha | (src[2] & 0xF8) << 7 | (src[1] & 0xF8) << 2 | (src[0] & 0xF8u) >> 3;
        src += 3;
        dst++;
    }
}

/* Row converter RGB_888_24 to RGB_565_16 (packing). */
extern "C" void func_001B8690(unsigned short* dst, const unsigned char* src, int count) {
    for (int i = 0; i < count; i++) {
        *dst = ((src[2] & 0xF8) << 8 | (src[1] & 0xFC) << 3) | (src[0] & 0xF8u) >> 3;
        src += 3;
        dst++;
    }
}

/* Narrows count 32-bit pixels to 24 bits, dropping alpha. */
extern "C" void func_001B86F0(unsigned char* dst, const unsigned int* src, int count) {
    for (int i = 0; i < count; i++) {
        unsigned int pixel = *src;
        dst[0] = pixel;
        dst[1] = (pixel & 0xFF00) >> 8;
        dst[2] = (pixel & 0xFF0000) >> 16;
        src++;
        dst += 3;
    }
}

/* Row converter 32 bits to RGBA_5551_16 (packing), alpha taken from the GS scale. */
extern "C" void func_001B8740(unsigned short* dst, const unsigned int* src, int count) {
    for (int i = 0; i < count; i++, src++, dst++) {
        unsigned int pixel = *src;
        unsigned int a = pixel >> 24;
        unsigned int alpha = (a & 0x80) ? ~(unsigned char)a << 1 : a << 1;
        *dst = (alpha & 0x80) << 8 | (pixel & 0xF80000) >> 9 | (pixel & 0xF800) >> 6 | (pixel & 0xF8) >> 3;
    }
}

/* Row converter 32 bits to RGBA_4444_16 (packing), alpha taken from the GS scale. */
extern "C" void func_001B87C0(unsigned short* dst, const unsigned int* src, int count) {
    for (int i = 0; i < count; i++, src++, dst++) {
        unsigned int pixel = *src;
        unsigned int a = pixel >> 24;
        unsigned int alpha = (a & 0x80) ? ~(unsigned char)a << 1 : a << 1;
        *dst = (alpha & 0xF0) << 8 | (pixel & 0xF00000) >> 12 | (pixel & 0xF000) >> 8 | (pixel & 0xF0) >> 4;
    }
}

/* Row converter LA_44_8 to 16 bits (unpacking), back to front. */
extern "C" void func_001B8840(unsigned short* dst, const unsigned char* src, int count) {
    unsigned short* d;
    const unsigned char* s;
    s = src + count - 1;
    d = dst + count - 1;
    for (int i = 0; i < count; i++) {
        unsigned int lo;
        unsigned int hi;
        unsigned int pixel = *s;
        hi = pixel & 0xF0;
        lo = pixel & 0xF;
        hi |= hi >> 4;
        lo |= lo << 4;
        *d = hi << 8 | lo;
        s--;
        d--;
    }
}

/* Row converter 16 bits to LA_44_8 (packing). */
extern "C" void func_001B88B0(unsigned char* dst, const unsigned short* src, int count) {
    for (int i = 0; i < count; i++) {
        unsigned int pixel = *src;
        *dst = ((pixel >> 8) & 0xF0) | ((pixel & 0xF0) >> 4);
        src++;
        dst++;
    }
}

/* Expands count LA_88_16 pixels to grey 32-bit colours, alpha halved for the GS. */
extern "C" void func_001B8900(unsigned int* dst, const unsigned short* src, int count) {
    for (int i = 0; i < count; i++) {
        unsigned int pixel = *src;
        unsigned int l = pixel & 0xFF;
        unsigned int a = pixel & 0xFF00;
        unsigned int alpha = (a >> 9) + ((a >> 8) & 1);
        *dst = alpha << 24 | l << 16 | l << 8 | l;
        src++;
        dst++;
    }
}

/* Packs count LA_88_16 pixels to LA_44_8 (the top four bits of each). */
extern "C" void func_001B8960(unsigned char* dst, const unsigned short* src, int count) {
    for (int i = 0; i < count; i++) {
        unsigned int pixel = *src;
        *dst = ((pixel >> 4) & 0xF) | ((pixel >> 8) & 0xF0);
        src++;
        dst++;
    }
}

/* Packs pairs of 16-bit two-channel pixels into one byte, two bits a channel. */
extern "C" void func_001B89B0(unsigned char* dst, const unsigned short* src, int count) {
    for (int i = 0; i < count; i += 2) {
        unsigned int first = src[0];
        unsigned int second = src[1];
        *dst = ((first & 0xC0) >> 2) | ((first >> 8) & 0xC0) | ((second & 0xC0) >> 6) |
               (((second >> 8) & 0xC0) >> 4);
        src += 2;
        dst++;
    }
}

/* Copies size bytes (memcpy). */
extern "C" void func_001B8A20(void* dst, const void* src, int size) {
    memcpy(dst, src, size);
}

/* Packs pairs of bytes into one, keeping bits 6-7 and 2-3 of each. */
extern "C" void func_001B8A30(unsigned char* dst, const unsigned char* src, int count) {
    for (int i = 0; i < count; i += 2) {
        unsigned char a = src[0];
        unsigned char b = src[1];
        *dst = (a & 0xC0) | ((a & 0xC) << 2) | ((b & 0xC0u) >> 4) | ((b & 0xCu) >> 2);
        src += 2;
        dst++;
    }
}

/* Packs pairs of bytes into one, keeping the top four bits of each. */
extern "C" void func_001B8A90(unsigned char* dst, const unsigned char* src, int count) {
    for (int i = 0; i < count; i += 2) {
        *dst = (src[0] & 0xF0) | ((src[1] & 0xF0u) >> 4);
        src += 2;
        dst++;
    }
}

/* Moves size bytes unless dst is src (memmove). */
extern "C" void func_001B8AE0(void* dst, const void* src, int size) {
    if (dst != src) {
        memmove(dst, src, size);
    }
}

/* Moves size bytes unless dst is src (memmove); a second copy of func_001B8AE0. */
extern "C" void func_001B8B00(void* dst, const void* src, int size) {
    if (dst != src) {
        memmove(dst, src, size);
    }
}

/* Attaches the extension to its PS2 visual context (called after the extension is added). */
void igPsx2MultiTextureExt::attachToContext(igContext* context) {
    _context = (igPsx2VisualContext*)context;
}

/* Sets texture unit unitID's texture function on the context (slot 0x244) to the function for
   stageType from the table D_004356C0; functionType is unused. */
void igPsx2MultiTextureExt::setTexStageType(int unitID, int functionType, unsigned int stageType) {
    _context->setTexStageFunc(unitID, D_004356C0[stageType]);
}

/* Stores mode as the stage's blend function and sends the GS alpha-blend setting for unitID
   (func_001B8BD0); functionType is unused. */
void igPsx2MultiTextureExt::setTexStageFunc(int unitID, int functionType, int mode) {
    _blendFunction = (TEXTURE_FUNCTION_PSX2)mode;
    func_001B8BD0(this, unitID);
}

/* Empty on the PS2. */
void igPsx2MultiTextureExt::vfunc78() {
}

/* Turns the explicit GS blend factors (_blendA.._blendFIX) on or off and sends the blend setting
   for unit 1. */
extern "C" void ig_psx2_multi_texture_ext_set_blending_state(igPsx2MultiTextureExt* ext, bool state) {
    ext->_blendingState = state;
    func_001B8BD0(ext, 1);
}

/* Stores explicit GS alpha-blend factors ((A - B) * C + D, with FIX for C = 2) and sends them
   for unitID when the explicit factors are on. */
extern "C" void ig_psx2_multi_texture_ext_set_blending_function(igPsx2MultiTextureExt* ext, int a, int b, int c, int d, unsigned char fix, int unitID) {
    ext->_blendA = (igPsx2MultiTextureExt::BLENDING_FUNCTION_COLOR_PSX2)a;
    ext->_blendB = (igPsx2MultiTextureExt::BLENDING_FUNCTION_COLOR_PSX2)b;
    ext->_blendC = (igPsx2MultiTextureExt::BLENDING_FUNCTION_ALPHA_PSX2)c;
    ext->_blendD = (igPsx2MultiTextureExt::BLENDING_FUNCTION_COLOR_PSX2)d;
    ext->_blendFIX = fix;
    if (ext->_blendingState) {
        func_001B8BD0(ext, unitID);
    }
}

/* Sends unitID's GS alpha-blend setting: the explicit factors when they are on, else the setting
   for the stage's blend function (replace, add, subtract, destination minus source, each
   optionally weighted by source or destination alpha). The PS2 layer's current unit (D_0047A9D0,
   D_0047C420) points at the stage only for the call, then goes back to unit 0. */
extern "C" void func_001B8BD0(igPsx2MultiTextureExt* ext, int unitID) {
    int stage = unitID > 1 ? unitID - 1 : 0;
    D_0047A9D0 = unitID;
    D_0047C420 = &D_0047A9E0[stage];
    if (ext->_blendingState) {
        ig_ps2_gs_set_alpha(ext->_blendA, ext->_blendB, ext->_blendC, ext->_blendD, ext->_blendFIX);
    } else {
        switch (ext->_blendFunction) {
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE:
            ig_ps2_gs_set_alpha(0, 2, 2, 2, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_ADD:
            ig_ps2_gs_set_alpha(0, 2, 2, 1, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_SUBTRACT:
            ig_ps2_gs_set_alpha(0, 1, 2, 2, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_DESTINATION_MINUS_SOURCE:
            ig_ps2_gs_set_alpha(1, 0, 2, 2, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA:
            ig_ps2_gs_set_alpha(0, 2, 0, 2, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_ADD_COLOR:
            ig_ps2_gs_set_alpha(0, 2, 0, 1, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_SUBTRACT:
            ig_ps2_gs_set_alpha(0, 1, 0, 2, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_DESTINATION_MINUS_SOURCE:
            ig_ps2_gs_set_alpha(1, 0, 0, 2, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA:
            ig_ps2_gs_set_alpha(0, 2, 1, 2, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_ADD_COLOR:
            ig_ps2_gs_set_alpha(0, 2, 1, 1, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_SUBTRACT:
            ig_ps2_gs_set_alpha(0, 1, 1, 2, 0x80);
            break;
        case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_DESTINATION_MINUS_SOURCE:
            ig_ps2_gs_set_alpha(1, 0, 1, 2, 0x80);
            break;
        }
    }
    D_0047A9D0 = 0;
    D_0047C420 = D_0047A9E0;
}

/* Attaches the extension to its PS2 visual context. */
void igPsx2ScissorExt::attachToContext(igContext* context) {
    _context = (igPsx2VisualContext*)context;
}

/* Turns the scissor on or off: on, it sends the stored rectangle again; off, it sends the
   context's whole viewport (slot 0x2DC, 640 x 448 by default). */
void igPsx2ScissorExt::setScissorEnable(bool enable) {
    _scissorEnable = enable;
    if (enable) {
        vfunc78(_scissorOrgX, _scissorOrgY, _scissorWidth, _scissorHeight);
    } else {
        int x = 0;
        int y = 0;
        int w = 640;
        int h = 448;
        _context->getViewport(&x, &y, &w, &h);
        vfunc78(x, y, w, h);
    }
}

/* Returns whether the scissor is on. */
bool igPsx2ScissorExt::getScissorEnable() {
    return _scissorEnable;
}

/* Stores the scissor rectangle and sends it to the GS layer (ig_ps2_gs_set_scissor). */
void igPsx2ScissorExt::vfunc78(int x, int y, int w, int h) {
    _scissorOrgX = x;
    _scissorOrgY = y;
    _scissorWidth = w;
    _scissorHeight = h;
    ig_ps2_gs_set_scissor(x, y, w, h);
}

/* Returns the stored scissor rectangle. */
void igPsx2ScissorExt::vfunc7C(int* x, int* y, int* w, int* h) {
    *x = _scissorOrgX;
    *y = _scissorOrgY;
    *w = _scissorWidth;
    *h = _scissorHeight;
}

/* Gives a light entry its defaults: hardware slot 0, position at the origin, _18 1, _4C (0, 0,
   1), colour 0x2C white, colour 0x1C 0.6 grey, colour 0x3C black, spot cutoff 180 (no spot),
   switched off. */
extern "C" void func_001B8F40(igPsx2LightEntry* light) {
    light->_00 = 0;
    light->_0C.set(0.0f, 0.0f, 0.0f);
    light->_18 = 1.0f;
    light->_4C.set(0.0f, 0.0f, 1.0f);
    light->_2C.set(1.0f, 1.0f, 1.0f, 1.0f);
    light->_1C.x = 0.6f;
    light->_1C.y = 0.6f;
    light->_1C.z = 0.6f;
    light->_1C.w = 1.0f;
    light->_3C.set(0.0f, 0.0f, 0.0f, 1.0f);
    light->_5C = 180.0f;
    light->_60.set(1.0f, 0.0f, 0.0f);
    light->_58 = 0.0f;
    light->_enabled = false;
    light->_08 = 0;
    light->_6C = 0;
    light->_70.set(0.0f, 0.0f, 0.0f);
    light->_7C.set(0.0f, 0.0f, 0.0f);
    light->_88 = 8;
}

extern "C" void func_001BA280(igPsx2Material* material);
extern "C" char D_00435710[]; /* the light list's registry key, also its name in vfunc128's report */
extern "C" bool D_0046EA1C;
extern "C" char D_00435730[];
extern igMatrix44f D_00471ED0;

/* Makes the light list (IG_GFX_VC_LIGHT_ARRAY_SIZE entries from the registry, default 32), the
   current material, and the hardware light slot table (capability 9 slots, all free). */
extern "C" void func_001B8FF0(igPsx2VisualContext* context) {
    int count = 32;
    func_0023DA10(D_00470908->_registry, 4, D_00435710, &count, count, 0);
    IG_REPORT_WARNING(D_0046EA1C, D_00435730, count);
    igPsx2LightList* list = (igPsx2LightList*)func_0014F440(sizeof(igPsx2LightList), ig_visual_context_get_list_memory_pool(context));
    if (list) {
        int n = count;
        if (n == 0) {
            n = 1;
        }
        igMemoryPool* pool = func_0014F6B0(list);
        list->_data = (igPsx2LightEntry*)pool->allocZeroed(n, sizeof(igPsx2LightEntry));
        list->_active = (unsigned short*)pool->allocZeroed(n, sizeof(unsigned short));
        list->_activeCapacity = n;
        list->_count = n;
        list->_activeCount = n;
        for (int i = 0; i < n; i++) {
            list->_active[i] = i;
        }
    }
    context->_pLightList = list;
    igPsx2Material* material = (igPsx2Material*)func_0014F440(sizeof(igPsx2Material), ig_visual_context_get_internal_memory_pool(context));
    if (material) {
        func_001BA280(material);
    }
    context->_currentMaterial = material;
    func_001BA280((igPsx2Material*)context->_currentMaterial);
    D_00471EC0 = context->getCapability(9);
    D_00471EC8 = (int*)ig_visual_context_get_internal_memory_pool(context)->allocDefault(D_00471EC0 * sizeof(int));
    for (int i = 0; i < D_00471EC0; i++) {
        D_00471EC8[i] = -1;
    }
    ig_matrix44f_make_identity(&D_00471ED0);
}

/* Releases every light in use (slot 0x12C, from the last); unless keep is set, frees the light
   list too. */
extern "C" void func_001B9200(igPsx2VisualContext* context, int keep) {
    for (int i = ((igPsx2LightList*)context->_pLightList)->_count - 1; i > -1; i--) {
        if (((igPsx2LightList*)context->_pLightList)->isUsed(i)) {
            context->deleteLight(i);
        }
    }
    if (!keep) {
        igPsx2LightList* list = (igPsx2LightList*)context->_pLightList;
        if (list) {
            ig_free_block(list->_data);
            ig_free_block(list->_active);
            ig_free(list);
        }
        context->_pLightList = NULL;
        ig_free_block(D_00471EC8);
        if (context->_currentMaterial) {
            ig_free(context->_currentMaterial);
        }
    }
}

/* Turns lighting on or off (always off while the debug override D_0046EA18 is set). */
void igPsx2VisualContext::setLightingEnabled(bool enabled) {
    if (_bLightingEnabled == enabled) {
        D_00471EB8++;
    }
    if (D_0046EA18) {
        enabled = false;
    }
    _bLightingEnabled = enabled;
    if (_bLightingEnabled == true) {
        ig_ps2_state_enable(8);
    } else {
        ig_ps2_state_disable(8);
    }
}

/* Returns whether lighting is on. */
bool igPsx2VisualContext::getLightingEnabled() {
    return _bLightingEnabled;
}

extern "C" char D_004369F0[];
extern "C" char D_00435710[];
extern "C" bool D_0046EA20;

/* Creates a light of type and returns its id, growing the light list by four entries (with a
   warning) when no entry is free. */
int igPsx2VisualContext::createLight(IG_GFX_LIGHT_TYPE type) {
    igPsx2LightList* list = (igPsx2LightList*)_pLightList;
    if (list->_activeCount <= 0) {
        list->_data = (igPsx2LightEntry*)ig_realloc_block(list->_data, (list->_count + 4) * sizeof(igPsx2LightEntry));
        memset(list->at(list->_count), 0, 4 * sizeof(igPsx2LightEntry));
        IG_REPORT_WARNING(D_0046EA20, D_004369F0, D_00435710, list->_count);
        if (list->_activeCapacity < 4) {
            list->_active = (unsigned short*)func_0014F6B0(list)->reallocBlock(list->_active, 4 * sizeof(unsigned short));
            list->_activeCapacity = 4;
        }
        for (int i = 0; i < 4; i++) {
            list->_active[i] = list->_count + i;
        }
        list->_activeCount = 4;
        list->_count += 4;
    }
    int index = list->_active[list->_activeCount - 1];
    list->_activeCount--;
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(index);
    func_001B8F40(light);
    light->_08 = type;
    switch (type) {
    case 0:
        light->_6C = 0;
        break;
    case 1:
        light->_6C = 1;
        break;
    case 2:
        light->_6C = 2;
        break;
    }
    return index;
}

/* Marks a light id free again (pushes it on the list's free ids), first switching the light off if it is on. The two light tests are both kept by the target. */
void igPsx2VisualContext::deleteLight(int lightId) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        if (light) {
            if (light->_enabled) {
                setLightEnabled(lightId, false);
            }
            igPsx2LightList* list = (igPsx2LightList*)_pLightList;
            if (lightId < list->_count && lightId >= 0) {
                if (list->_activeCount >= list->_activeCapacity) {
                    igMemoryPool* pool = func_0014F6B0(list);
                    list->_activeCapacity += 8;
                    list->_active = (unsigned short*)pool->reallocBlock(list->_active, list->_activeCapacity * 2);
                }
                list->_active[list->_activeCount] = lightId;
                list->_activeCount++;
            }
        }
    }
}

/* Turns light lightId on or off: turning on takes a free hardware light slot (of D_00471EC0),
   sends the light and enables the slot; turning off frees the slot. True when the light ends in
   the wanted state, false when no slot is free. */
bool igPsx2VisualContext::setLightEnabled(int lightId, bool enabled) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (!light) {
        return false;
    }
    if (light->_enabled == enabled) {
        D_00471F3C++;
    }
    if (light->_enabled == enabled) {
        return true;
    }
    if (enabled) {
        for (int i = 0; i < D_00471EC0; i++) {
            if (D_00471EC8[i] < 0) {
                light->_00 = i;
                D_00471EC8[i] = (int)light;
                light->_enabled = true;
                func_001BA250(this, light);
                ig_ps2_light_enable(i);
                return true;
            }
        }
        return false;
    }
    ig_ps2_light_disable(light->_00);
    light->_enabled = false;
    D_00471EC8[light->_00] = -1;
    return true;
}

/* Returns whether light lightId is on. */
bool igPsx2VisualContext::getLightEnabled(int lightId) {
    return ((igPsx2LightList*)_pLightList)->at(lightId)->_enabled;
}

/* Returns light lightId's type. */
int igPsx2VisualContext::getLightType(int lightId) {
    return ((igPsx2LightList*)_pLightList)->at(lightId)->_08;
}

/* Sets the colour at light entry 0x2C of light lightId (read back by slot 0x140). */
void igPsx2VisualContext::setLightDiffuse(int lightId, const igVec4f& color) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        if (light->_2C == color) {
            D_00471F40++;
        }
        light->_2C.x = color.x;
        light->_2C.y = color.y;
        light->_2C.z = color.z;
        light->_2C.w = color.w;
        func_001BA250(this, light);
    }
}

/* Sets the colour at light entry 0x3C of light lightId (read back by slot 0x150). */
void igPsx2VisualContext::setLightSpecular(int lightId, const igVec4f& color) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        if (light->_3C == color) {
            D_00471F44++;
        }
        light->_3C.x = color.x;
        light->_3C.y = color.y;
        light->_3C.z = color.z;
        light->_3C.w = color.w;
        int flags = light->_88;
        if (0.0f != color.x || 0.0f != color.y || 0.0f != color.z) {
            light->_88 |= 1;
        } else {
            light->_88 &= ~1;
        }
        if (flags != light->_88) {
            light->_88 |= 8;
        }
        func_001BA250(this, light);
    }
}

/* Sets the colour at light entry 0x1C of light lightId (read back by slot 0x148). */
void igPsx2VisualContext::setLightAmbient(int lightId, const igVec4f& color) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        if (light->_1C == color) {
            D_00472038++;
        }
        light->_1C.x = color.x;
        light->_1C.y = color.y;
        light->_1C.z = color.z;
        light->_1C.w = color.w;
        func_001BA250(this, light);
    }
}

extern "C" void ig_vec3f_transform_vector(igVec3f* out, const igVec3f* in, igMatrix44f* matrix);
extern int D_00471F50;

/* Sets light lightId's direction. */
void igPsx2VisualContext::setLightDirection(int lightId, const igVec3f& direction) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        if (light->_4C == direction) {
            D_00471F50++;
        }
        light->_4C.x = direction.x;
        light->_4C.y = direction.y;
        light->_4C.z = direction.z;
        if (light->_08 == 0) {
            light->_70[0] = -direction[0];
            light->_70[1] = -direction[1];
            light->_70[2] = -direction[2];
            float matrix[4][4];
            getMatrix(1, *(igMatrix44f*)matrix);
            ig_vec3f_transform_vector(&light->_70, &light->_70, (igMatrix44f*)matrix);
            float scale = 1.0f / sqrtf(light->_70.dot(light->_70));
            light->_70[0] *= scale;
            light->_70[1] *= scale;
            light->_70[2] *= scale;
        } else if (light->_08 == 2) {
            float matrix[4][4];
            getMatrix(1, *(igMatrix44f*)matrix);
            ig_vec3f_transform_vector(&light->_70, &direction, (igMatrix44f*)matrix);
            float scale = 1.0f / sqrtf(light->_70.dot(light->_70));
            light->_70.x *= scale;
            light->_70.y *= scale;
            light->_70.z *= scale;
        }
        func_001BA250(this, light);
    }
}

/* Sets light lightId's position. */
void igPsx2VisualContext::setLightPosition(int lightId, const igVec3f& position) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        if (light->_0C == position) {
            D_00471F4C++;
        }
        light->_0C.x = position.x;
        light->_0C.y = position.y;
        light->_0C.z = position.z;
        if (light->_08) {
            float matrix[4][4];
            getMatrix(1, *(igMatrix44f*)matrix);
            ig_vec3f_transform_point(&light->_7C, &position, (igMatrix44f*)matrix);
        }
        func_001BA250(this, light);
    }
}

/* Sets light lightId's spot cutoff. */
void igPsx2VisualContext::setLightCutoff(int lightId, float cutoff) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        int flags = light->_88;
        if (light->_5C == cutoff) {
            D_00471F54++;
        }
        light->_5C = cutoff;
        if (light->_08 == 2 && cutoff != 180.0f) {
            light->_88 |= 4;
        } else {
            light->_88 &= ~4;
        }
        if (flags != light->_88) {
            light->_88 |= 8;
        }
        func_001BA250(this, light);
    }
}

/* Sets light lightId's spot exponent, stored times 128. */
void igPsx2VisualContext::setLightFalloff(int lightId, float value) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        float scaled = 128.0f * value;
        if (light->_58 == scaled) {
            D_00471F58++;
        }
        light->_58 = scaled;
        func_001BA250(this, light);
    }
}

#ifdef NON_MATCHING
extern int D_00471F5C; /* counts redundant constant attenuation sets */
extern int D_00471F60; /* counts redundant linear attenuation sets */
extern int D_00471F64; /* counts redundant quadratic attenuation sets */

/* Sets light lightId's attenuation factors. */
void igPsx2VisualContext::setLightAttenuation(int lightId, const igVec3f& attenuation) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    if (light) {
        if (light->_60.x == attenuation.x) {
            D_00471F5C++;
        }
        if (light->_60.y == attenuation.y) {
            D_00471F60++;
        }
        if (light->_60.z == attenuation.z) {
            D_00471F64++;
        }
        light->_60.x = attenuation.x;
        light->_60.y = attenuation.y;
        light->_60.z = attenuation.z;
        int flags = light->_88;
        if (1.0f != attenuation.x || 0.0f != attenuation.y || 0.0f != attenuation.z) {
            light->_88 |= 2;
        } else {
            light->_88 &= ~2;
        }
        if (flags != light->_88) {
            light->_88 |= 8;
        }
        func_001BA250(this, light);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", setLightAttenuation__19igPsx2VisualContextFiRC7igVec3f);
#endif

/* Returns the colour at light entry 0x2C of light lightId. */
void igPsx2VisualContext::getLightDiffuse(int lightId, igVec4f& color) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    color.x = light->_2C.x;
    color.y = light->_2C.y;
    color.z = light->_2C.z;
    color.w = light->_2C.w;
}

/* Returns the colour at light entry 0x1C of light lightId. */
void igPsx2VisualContext::getLightAmbient(int lightId, igVec4f& color) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    color.x = light->_1C.x;
    color.y = light->_1C.y;
    color.z = light->_1C.z;
    color.w = light->_1C.w;
}

/* Returns the colour at light entry 0x3C of light lightId. */
void igPsx2VisualContext::getLightSpecular(int lightId, igVec4f& color) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    color.x = light->_3C.x;
    color.y = light->_3C.y;
    color.z = light->_3C.z;
    color.w = light->_3C.w;
}

/* Returns light lightId's position. */
void igPsx2VisualContext::getLightPosition(int lightId, igVec3f& position) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    position.x = light->_0C.x;
    position.y = light->_0C.y;
    position.z = light->_0C.z;
}

/* Returns light lightId's direction. */
void igPsx2VisualContext::getLightDirection(int lightId, igVec3f& direction) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    direction.x = light->_4C.x;
    direction.y = light->_4C.y;
    direction.z = light->_4C.z;
}

/* Returns 0. */
float igPsx2VisualContext::vfunc170() {
    return 0.0f;
}

/* Returns light lightId's attenuation factors. */
void igPsx2VisualContext::getLightAttenuation(int lightId, igVec3f& attenuation) {
    igPsx2LightEntry* light = ((igPsx2LightList*)_pLightList)->at(lightId);
    attenuation.set(light->_60.x, light->_60.y, light->_60.z);
}

/* Returns light lightId's spot cutoff. */
float igPsx2VisualContext::getLightCutoff(int lightId) {
    return ((igPsx2LightList*)_pLightList)->at(lightId)->_5C;
}

/* Sends the light's parameters (from _0C) to its hardware slot when it is switched on. */
extern "C" void func_001BA250(igPsx2VisualContext* context, igPsx2LightEntry* light) {
    if (light->_enabled) {
        ig_ps2_light_set(light->_00, &light->_0C);
    }
}

extern const float D_004373E0[4]; /* zeroes */

/* Resets a material record: zero colours, _48 = 2. */
extern "C" void func_001BA280(igPsx2Material* material) {
    material->_14.x = D_004373E0[0];
    material->_14.y = D_004373E0[1];
    material->_14.z = D_004373E0[2];
    material->_14.w = D_004373E0[3];
    material->_04.x = D_004373E0[0];
    material->_04.y = D_004373E0[1];
    material->_04.z = D_004373E0[2];
    material->_04.w = D_004373E0[3];
    material->_34.x = D_004373E0[0];
    material->_34.y = D_004373E0[1];
    material->_34.z = D_004373E0[2];
    material->_34.w = D_004373E0[3];
    material->_24.x = D_004373E0[0];
    material->_24.y = D_004373E0[1];
    material->_24.z = D_004373E0[2];
    material->_24.w = D_004373E0[3];
    material->_44 = 0.0f;
    material->_48 = 2;
    material->_4C = IG_GFX_MATERIAL_COMPONENT_NONE;
    material->_00 = 0;
}

/* Sets the current material's diffuse colour. */
void igPsx2VisualContext::setMaterialDiffuse(const igVec4f& color) {
    if (((igPsx2Material*)_currentMaterial)->_14 == color) {
        D_00471F68++;
    }
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    material->_14.x = color.x;
    material->_14.y = color.y;
    material->_14.z = color.z;
    material->_14.w = color.w;
    func_001BAE20(this, _currentMaterial);
}

/* Returns the current material's diffuse colour. */
void igPsx2VisualContext::getMaterialDiffuse(igVec4f& color) {
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    color.x = material->_14.x;
    color.y = material->_14.y;
    color.z = material->_14.z;
    color.w = material->_14.w;
}

/* Sets the current material's ambient colour. */
void igPsx2VisualContext::setMaterialAmbient(const igVec4f& color) {
    if (((igPsx2Material*)_currentMaterial)->_04 == color) {
        D_00471F6C++;
    }
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    material->_04.x = color.x;
    material->_04.y = color.y;
    material->_04.z = color.z;
    material->_04.w = color.w;
    func_001BAE20(this, _currentMaterial);
}

/* Returns the current material's ambient colour. */
void igPsx2VisualContext::getMaterialAmbient(igVec4f& color) {
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    color.x = material->_04.x;
    color.y = material->_04.y;
    color.z = material->_04.z;
    color.w = material->_04.w;
}

/* Sets the current material's emission colour. */
void igPsx2VisualContext::setMaterialEmission(const igVec4f& color) {
    if (((igPsx2Material*)_currentMaterial)->_34 == color) {
        D_00471F70++;
    }
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    material->_34.x = color.x;
    material->_34.y = color.y;
    material->_34.z = color.z;
    material->_34.w = color.w;
    func_001BAE20(this, _currentMaterial);
}

/* Returns the current material's emission colour. */
void igPsx2VisualContext::getMaterialEmission(igVec4f& color) {
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    color.x = material->_34.x;
    color.y = material->_34.y;
    color.z = material->_34.z;
    color.w = material->_34.w;
}

/* Sets the current material's specular colour. */
void igPsx2VisualContext::setMaterialSpecular(const igVec4f& color) {
    if (((igPsx2Material*)_currentMaterial)->_24 == color) {
        D_00471F74++;
    }
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    material->_24.x = color.x;
    material->_24.y = color.y;
    material->_24.z = color.z;
    material->_24.w = color.w;
    int* flags = &((igPsx2Material*)_currentMaterial)->_48;
    int old = *flags;
    if (0.0f != color.x || 0.0f != color.y || 0.0f != color.z) {
        *flags |= 1;
    } else {
        *flags = old & ~1;
    }
    flags = &((igPsx2Material*)_currentMaterial)->_48;
    if (old != *flags) {
        *flags |= 2;
    }
    func_001BAE20(this, _currentMaterial);
}

/* Returns the current material's specular colour. */
void igPsx2VisualContext::getMaterialSpecular(igVec4f& color) {
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    color.x = material->_24.x;
    color.y = material->_24.y;
    color.z = material->_24.z;
    color.w = material->_24.w;
}

/* Sets the current material's shininess and sends the material to the PS2 layer. */
void igPsx2VisualContext::setMaterialShininess(float value) {
    if (((igPsx2Material*)_currentMaterial)->_44 == value) {
        D_00471F78++;
    }
    ((igPsx2Material*)_currentMaterial)->_44 = value;
    func_001BAE20(this, _currentMaterial);
}

/* Returns the current material's shininess. */
float igPsx2VisualContext::getMaterialShininess() {
    return ((igPsx2Material*)_currentMaterial)->_44;
}

/* Sets the whole current material at once (ambient, diffuse, specular, emission, shininess) and
   sends it to the PS2 layer. */
void igPsx2VisualContext::setMaterial(const igVec4f& ambient, const igVec4f& diffuse, const igVec4f& specular, const igVec4f& emission, float shininess) {
    if (((igPsx2Material*)_currentMaterial)->_14 == diffuse) {
        D_00471F68++;
    }
    if (((igPsx2Material*)_currentMaterial)->_04 == ambient) {
        D_00471F6C++;
    }
    if (((igPsx2Material*)_currentMaterial)->_34 == emission) {
        D_00471F70++;
    }
    if (((igPsx2Material*)_currentMaterial)->_24 == specular) {
        D_00471F74++;
    }
    if (((igPsx2Material*)_currentMaterial)->_44 == shininess) {
        D_00471F78++;
    }
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    material->_14.x = diffuse.x;
    material->_14.y = diffuse.y;
    material->_14.z = diffuse.z;
    material->_14.w = diffuse.w;
    material = (igPsx2Material*)_currentMaterial;
    material->_04.x = ambient.x;
    material->_04.y = ambient.y;
    material->_04.z = ambient.z;
    material->_04.w = ambient.w;
    material = (igPsx2Material*)_currentMaterial;
    material->_34.x = emission.x;
    material->_34.y = emission.y;
    material->_34.z = emission.z;
    material->_34.w = emission.w;
    material = (igPsx2Material*)_currentMaterial;
    material->_24.x = specular.x;
    material->_24.y = specular.y;
    material->_24.z = specular.z;
    material->_24.w = specular.w;
    ((igPsx2Material*)_currentMaterial)->_44 = shininess;
    int* flags = &((igPsx2Material*)_currentMaterial)->_48;
    int old = *flags;
    if (0.0f != specular.x || 0.0f != specular.y || 0.0f != specular.z) {
        *flags |= 1;
    } else {
        *flags = old & ~1;
    }
    flags = &((igPsx2Material*)_currentMaterial)->_48;
    if (old != *flags) {
        *flags |= 2;
    }
    func_001BAE20(this, _currentMaterial);
}

/* Sets the current material's id (_00); an unchanged id bumps the counter D_00471F7C. */
extern "C" void func_001BABC0(igPsx2VisualContext* context, int id) {
    if (((igPsx2Material*)context->_currentMaterial)->_00 == id) {
        D_00471F7C++;
    }
    ((igPsx2Material*)context->_currentMaterial)->_00 = id;
}

/* Turns material specular on or off. */
void igPsx2VisualContext::setMaterialSpecularState(bool on) {
    if (_materialSpecularState == on) {
        D_00471F80++;
    }
    _materialSpecularState = on;
    func_0024E440(on);
}

/* Sets which material component follows the vertex colour (IG_GFX_MATERIAL_COMPONENT). */
void igPsx2VisualContext::setMaterialMode(unsigned int mode) {
    if (((igPsx2Material*)_currentMaterial)->_4C == mode) {
        D_00471F84++;
    }
    ((igPsx2Material*)_currentMaterial)->_4C = (IG_GFX_MATERIAL_COMPONENT)mode;
    switch (mode) {
    case 0:
        ig_ps2_state_disable(0xC);
        func_00250B00(0);
        break;
    case 1:
        ig_ps2_state_enable(0xC);
        func_00250B00(1);
        break;
    case 2:
        ig_ps2_state_enable(0xC);
        func_00250B00(4);
        break;
    case 3:
        ig_ps2_state_enable(0xC);
        func_00250B00(5);
        break;
    case 4:
        ig_ps2_state_enable(0xC);
        func_00250B00(3);
        break;
    case 5:
        ig_ps2_state_enable(0xC);
        func_00250B00(2);
        break;
    }
}

/* Returns which material component follows the vertex colour. */
IG_GFX_MATERIAL_COMPONENT igPsx2VisualContext::getMaterialMode() {
    return ((igPsx2Material*)_currentMaterial)->_4C;
}

/* Sets the colour at material word 0x50, reset with the lighting group by slot 0x354 (probably
   the global ambient colour). */
void igPsx2VisualContext::setSceneAmbient(void* arg) {
    const igVec4f& color = *(const igVec4f*)arg;
    if (((igPsx2Material*)_currentMaterial)->_50 == color) {
        D_00471F88++;
    }
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    material->_50.x = color.x;
    material->_50.y = color.y;
    material->_50.z = color.z;
    material->_50.w = color.w;
    func_0024E740((igVec4f*)arg);
}

/* Returns the colour at material word 0x50 (set by slot 0x1C0). */
void igPsx2VisualContext::getSceneAmbient(igVec4f& color) {
    igPsx2Material* material = (igPsx2Material*)_currentMaterial;
    color.x = material->_50.x;
    color.y = material->_50.y;
    color.z = material->_50.z;
    color.w = material->_50.w;
}

/* Sends a material's id and colours (from _04) to the PS2 layer, then the current material's
   colour at 0x50. */
extern "C" void func_001BAE20(igPsx2VisualContext* context, void* material) {
    igPsx2Material* source = (igPsx2Material*)material;
    func_0024E780(source->_00, &source->_04);
    func_0024E740(&((igPsx2Material*)context->_currentMaterial)->_50);
}

/* Grows matrix stack matrix (0 projection, 1 model view, and so on) to hold depth entries. */
void igPsx2VisualContext::setMatrixStackDepth(int matrix, int depth) {
    switch (matrix) {
    case 0:
        if (depth >= _projMat->_count) {
            func_0013A370(_projMat, depth, sizeof(igMatrix44f));
        }
        break;
    case 1:
        if (depth >= _mvMat->_count) {
            func_0013A370(_mvMat, depth, sizeof(igMatrix44f));
        }
        break;
    case 2:
        if (depth >= _texMat->_count) {
            func_0013A370(_texMat, depth, sizeof(igMatrix44f));
        }
        break;
    case 10:
        if (depth >= _blendMat0->_count) {
            func_0013A370(_blendMat0, depth, sizeof(igMatrix44f));
        }
        if (depth >= _invTransBlendMat0->_count) {
            func_0013A370(_invTransBlendMat0, depth, sizeof(igMatrix44f));
        }
        break;
    case 11:
        if (depth >= _blendMat1->_count) {
            func_0013A370(_blendMat1, depth, sizeof(igMatrix44f));
        }
        if (depth >= _invTransBlendMat1->_count) {
            func_0013A370(_invTransBlendMat1, depth, sizeof(igMatrix44f));
        }
        break;
    case 12:
        if (depth >= _blendMat2->_count) {
            func_0013A370(_blendMat2, depth, sizeof(igMatrix44f));
        }
        if (depth >= _invTransBlendMat2->_count) {
            func_0013A370(_invTransBlendMat2, depth, sizeof(igMatrix44f));
        }
        break;
    case 13:
        if (depth >= _blendMat3->_count) {
            func_0013A370(_blendMat3, depth, sizeof(igMatrix44f));
        }
        if (depth >= _invTransBlendMat3->_count) {
            func_0013A370(_invTransBlendMat3, depth, sizeof(igMatrix44f));
        }
        break;
    }
}

/* Returns the capacity of matrix stack matrix. */
int igPsx2VisualContext::getMatrixStackDepth(int matrix) {
    switch (matrix) {
    case 0:
        return _projMat->_capacity;
    case 1:
        return _mvMat->_capacity;
    case 2:
        return _texMat->_capacity;
    case 10:
        return _blendMat0->_capacity;
    case 11:
        return _blendMat1->_capacity;
    case 12:
        return _blendMat2->_capacity;
    case 13:
        return _blendMat3->_capacity;
    }
    return 0;
}

/* Pushes matrix stack matrix, duplicating its top. */
#ifdef NON_MATCHING
void igPsx2VisualContext::pushMatrix(int matrix) {
    igMatrixStack* stack;
    switch (matrix) {
    case 0:
        stack = _projMat._ptr;
        stack->pushTop();
        break;
    case 1:
        stack = _mvMat._ptr;
        stack->pushTop();
        break;
    case 2:
        stack = _texMat._ptr;
        stack->pushTop();
        break;
    case 10:
        stack = _blendMat0._ptr;
        stack->pushTop();
        break;
    case 11:
        stack = _blendMat1._ptr;
        stack->pushTop();
        break;
    case 12:
        stack = _blendMat2._ptr;
        stack->pushTop();
        break;
    case 13:
        stack = _blendMat3._ptr;
        stack->pushTop();
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", pushMatrix__19igPsx2VisualContextFi);
#endif

/* Pops matrix stack matrix and sends its new top to the PS2 layer. */
void igPsx2VisualContext::popMatrix(int matrix) {
    switch (matrix) {
    case 0:
        _projMat->_count--;
        func_002515F0(3, _projMat->getTop());
        break;
    case 1:
        _mvMat->_count--;
        func_002515F0(0, _mvMat->getTop());
        break;
    case 2:
        _texMat->pop();
        func_002515F0(4, _texMat->getTop());
        break;
    case 10:
        _blendMat0->pop();
        break;
    case 11:
        _blendMat1->pop();
        break;
    case 12:
        _blendMat2->pop();
        break;
    case 13:
        _blendMat3->pop();
        break;
    }
}

/* Replaces the top of matrix stack index with matrix and sends it to the PS2 layer. */
void igPsx2VisualContext::setMatrix(int index, const igMatrix44f* matrix) {
    igMatrixStack* stack;
    switch (index) {
    case 0:
        stack = _projMat._ptr;
        if (stack->getCount() == 0) {
            stack->push(matrix);
        } else {
            ig_matrix44f_copy(stack->getTop(), matrix);
        }
        func_002515F0(3, _projMat._ptr->getTop());
        break;
    case 1:
        stack = _mvMat._ptr;
        if (stack->getCount() == 0) {
            stack->push(matrix);
        } else {
            ig_matrix44f_copy(stack->getTop(), matrix);
        }
        func_002515F0(0, _mvMat._ptr->getTop());
        break;
    case 2:
        stack = _texMat._ptr;
        if (stack->getCount() == 0) {
            stack->push(matrix);
        } else {
            ig_matrix44f_copy(stack->getTop(), matrix);
        }
        func_002515F0(4, _texMat._ptr->getTop());
        break;
    case 10: {
        igMatrix44f invTrans;
        stack = _blendMat0._ptr;
        if (stack->getCount() == 0) {
            stack->push(matrix);
        } else {
            ig_matrix44f_copy(stack->getTop(), matrix);
        }
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        stack = _invTransBlendMat0._ptr;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 11: {
        igMatrix44f invTrans;
        stack = _blendMat1._ptr;
        if (stack->getCount() == 0) {
            stack->push(matrix);
        } else {
            ig_matrix44f_copy(stack->getTop(), matrix);
        }
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        stack = _invTransBlendMat1._ptr;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 12: {
        igMatrix44f invTrans;
        stack = _blendMat2._ptr;
        if (stack->getCount() == 0) {
            stack->push(matrix);
        } else {
            ig_matrix44f_copy(stack->getTop(), matrix);
        }
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        stack = _invTransBlendMat2._ptr;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 13: {
        igMatrix44f invTrans;
        stack = _blendMat3._ptr;
        if (stack->getCount() == 0) {
            stack->push(matrix);
        } else {
            ig_matrix44f_copy(stack->getTop(), matrix);
        }
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        stack = _invTransBlendMat3._ptr;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    }
}

/* Pushes matrix stack index with its top pre-multiplied by matrix, and sends the new top. */
void igPsx2VisualContext::pushPreMultiplyMatrix(int index, igMatrix44f* matrix) {
    switch (index) {
    case 0:
        _projMat->pushPreMultiply(matrix);
        func_002515F0(3, _projMat->getTop());
        break;
    case 1:
        _mvMat->pushPreMultiply(matrix);
        func_002515F0(0, _mvMat->getTop());
        break;
    case 2:
        _texMat->pushPreMultiply(matrix);
        func_002515F0(4, _texMat->getTop());
        break;
    case 10: {
        igMatrix44f invTrans;
        _blendMat0->pushPreMultiply(matrix);
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        igMatrixStack* stack = _invTransBlendMat0;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 11: {
        igMatrix44f invTrans;
        _blendMat1->pushPreMultiply(matrix);
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        igMatrixStack* stack = _invTransBlendMat1;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 12: {
        igMatrix44f invTrans;
        _blendMat2->pushPreMultiply(matrix);
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        igMatrixStack* stack = _invTransBlendMat2;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 13: {
        igMatrix44f invTrans;
        _blendMat3->pushPreMultiply(matrix);
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        igMatrixStack* stack = _invTransBlendMat3;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    }
}

/* Pushes matrix stack index with its top post-multiplied by matrix, and sends the new top. */
void igPsx2VisualContext::pushPostMultiplyMatrix(int index, igMatrix44f* matrix) {
    switch (index) {
    case 0:
        _projMat->pushPostMultiply(matrix);
        func_002515F0(3, _projMat->getTop());
        break;
    case 1:
        _mvMat->pushPostMultiply(matrix);
        func_002515F0(0, _mvMat->getTop());
        break;
    case 2:
        _texMat->pushPostMultiply(matrix);
        func_002515F0(4, _texMat->getTop());
        break;
    case 10: {
        igMatrix44f invTrans;
        _blendMat0->pushPostMultiply(matrix);
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        igMatrixStack* stack = _invTransBlendMat0;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 11: {
        igMatrix44f invTrans;
        _blendMat1->pushPostMultiply(matrix);
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        igMatrixStack* stack = _invTransBlendMat1;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 12: {
        igMatrix44f invTrans;
        _blendMat2->pushPostMultiply(matrix);
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        igMatrixStack* stack = _invTransBlendMat2;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    case 13: {
        igMatrix44f invTrans;
        _blendMat3->pushPostMultiply(matrix);
        ig_matrix44f_invert(&invTrans, matrix);
        ig_matrix44f_transpose(&invTrans);
        igMatrixStack* stack = _invTransBlendMat3;
        if (stack->getCount() == 0) {
            stack->push(&invTrans);
        } else {
            ig_matrix44f_copy(stack->getTop(), &invTrans);
        }
        break;
    }
    }
}

/* Pre-multiplies the top of matrix stack index by matrix in place, then loads it through slot
   0x320. */
void igPsx2VisualContext::preMultiplyMatrix(int index, const igMatrix44f* matrix) {
    switch (index) {
    case 0:
        _projMat->preMultiplyTop(matrix);
        setMatrix(index, _projMat->getTop());
        break;
    case 1:
        _mvMat->preMultiplyTop(matrix);
        setMatrix(index, _mvMat->getTop());
        break;
    case 2:
        _texMat->preMultiplyTop(matrix);
        setMatrix(index, _texMat->getTop());
        break;
    case 10:
        _blendMat0->preMultiplyTop(matrix);
        setMatrix(index, _blendMat0->getTop());
        break;
    case 11:
        _blendMat1->preMultiplyTop(matrix);
        setMatrix(index, _blendMat1->getTop());
        break;
    case 12:
        _blendMat2->preMultiplyTop(matrix);
        setMatrix(index, _blendMat2->getTop());
        break;
    case 13:
        _blendMat3->preMultiplyTop(matrix);
        setMatrix(index, _blendMat3->getTop());
        break;
    }
}

/* Post-multiplies the top of matrix stack index by matrix in place, then loads it through slot
   0x320. */
void igPsx2VisualContext::postMultiplyMatrix(int index, const igMatrix44f* matrix) {
    switch (index) {
    case 0:
        _projMat->postMultiplyTop(matrix);
        setMatrix(index, _projMat->getTop());
        break;
    case 1:
        _mvMat->postMultiplyTop(matrix);
        setMatrix(index, _mvMat->getTop());
        break;
    case 2:
        _texMat->postMultiplyTop(matrix);
        setMatrix(index, _texMat->getTop());
        break;
    case 10:
        _blendMat0->postMultiplyTop(matrix);
        setMatrix(index, _blendMat0->getTop());
        break;
    case 11:
        _blendMat1->postMultiplyTop(matrix);
        setMatrix(index, _blendMat1->getTop());
        break;
    case 12:
        _blendMat2->postMultiplyTop(matrix);
        setMatrix(index, _blendMat2->getTop());
        break;
    case 13:
        _blendMat3->postMultiplyTop(matrix);
        setMatrix(index, _blendMat3->getTop());
        break;
    }
}

/* Returns the top of matrix stack index. */
void igPsx2VisualContext::getMatrix(int index, igMatrix44f& matrix) {
    switch (index) {
    case 0:
        matrix = *_projMat->getTop();
        break;
    case 1:
        matrix = *_mvMat->getTop();
        break;
    case 2:
        matrix = *_texMat->getTop();
        break;
    case 10:
        matrix = *_blendMat0->getTop();
        break;
    case 11:
        matrix = *_blendMat1->getTop();
        break;
    case 12:
        matrix = *_blendMat2->getTop();
        break;
    case 13:
        matrix = *_blendMat3->getTop();
        break;
    }
}

/* Sets a matrix: the texgen matrix (14) on top of its stack (pushed when the stack is empty) and
   sent to the PS2 layer as matrix 5; the others through slot 0x320. */
extern "C" void func_001BC9C0(igPsx2VisualContext* context, int matrix, igMatrix44f* m) {
    switch (matrix) {
    case 14: {
        igMatrixStack* stack = context->_texgenMat;
        if (stack->getCount() == 0) {
            stack->push(m);
        } else {
            ig_matrix44f_copy(stack->getTop(), m);
        }
        func_002515F0(5, context->_texgenMat->getTop());
        break;
    }
    default:
        context->setMatrix(matrix, m);
        break;
    }
}

/* Reads a matrix: the texgen matrix from its stack, the others through slot 0x334. */
extern "C" void func_001BCAC0(igPsx2VisualContext* context, int index, igMatrix44f* matrix) {
    switch (index) {
    case 14:
        ig_matrix44f_copy(matrix, context->_texgenMat->getTop());
        break;
    default:
        context->getMatrix(index, *matrix);
        break;
    }
}

/* Turns the texture matrix on or off (PS2 state 0xD). */
void igPsx2VisualContext::setTextureMatrixState(int unitID, bool enabled) {
    if (_textureMatrixState == enabled) {
        D_00471F8C++;
    }
    _textureMatrixState = enabled;
    if (enabled) {
        ig_ps2_state_enable(0xD);
    } else {
        ig_ps2_state_disable(0xD);
    }
}

/* Puts the context in its start state: stack depth 4 for matrices 0 to 2 (slot 0x310), a
   viewport over the whole display with depth 0 to 1, every state group back to its default (slot
   0x354 with -1) and matrix optimisation on. */
extern "C" void func_001BCB80(igPsx2VisualContext* context) {
    context->setMatrixStackDepth(0, 4);
    context->setMatrixStackDepth(1, 4);
    context->setMatrixStackDepth(2, 4);
    context->setViewport(0, 0, context->_iDisplayWidth, context->_iDisplayHeight, 0.0f, 1.0f);
    context->resetState(-1);
    ig_psx2_visual_context_set_matrix_optimization_enable(context, true);
}

extern "C" void func_001C5090(igPsx2VisualContext* context, int a, bool b);
extern "C" void ig_psx2_visual_context_set_render_sides(igPsx2VisualContext* context, int sides);
extern "C" int ig_psx2_visual_context_set_color_scaler_value(igPsx2VisualContext* context, const igVec4f& value);
extern "C" bool ig_psx2_visual_context_set_color_scaler_state(igPsx2VisualContext* context, int state);
extern "C" void ig_psx2_visual_context_set_color_clamp_state(igPsx2VisualContext* context, bool on);
extern "C" void ig_psx2_visual_context_set_multi_pass_num(igVisualContext* visualContext, int numPasses);
extern "C" void ig_psx2_visual_context_set_alpha_blending_control(igPsx2VisualContext* context, bool on);
extern "C" void ig_psx2_visual_context_set_alpha_blending_correction(igPsx2VisualContext* context, bool on);
extern "C" void ig_psx2_visual_context_set_current_texture_projective_state(igVisualContext* visualContext, int unitID, bool projective);
extern "C" void ig_psx2_visual_context_set_dither_matrix(igPsx2VisualContext* context, unsigned long matrix);
extern "C" void func_001BD440(igPsx2VisualContext* context, int on);

/* The base reset, then the PS2 groups in mask (texture unit 4, decal 0x40, 2, face 0x20) and the
   fixed state: identity matrix 0xE, the half-grey colour, the dither matrix, then slot 0x2AC. */
void igPsx2VisualContext::resetState(int mask) {
    igVisualContext::resetState(mask);
    if (mask & 4) {
        func_001C5090(this, getTexStageFunc(0), true);
    }
    if (mask & 0x40) {
        igDecalExt* decal = (igDecalExt*)getExtension("igDecalExt");
        if (decal) {
            decal->vfunc70(0);
        }
    }
    if (mask & 2) {
        func_001BABC0(this, 0);
    }
    if (mask & 0x20) {
        ig_psx2_visual_context_set_render_sides(this, 2);
    }
    igMatrix44f m;
    ig_matrix44f_make_identity(&m);
    func_001BC9C0(this, 0xE, &m);
    ig_psx2_visual_context_set_renderlist_mode(this, 0);
    igVec4f color(0.50196075f, 0.50196075f, 0.50196075f, 1.0f);
    ig_psx2_visual_context_set_color_scaler_value(this, color);
    ig_psx2_visual_context_set_color_scaler_state(this, 1);
    ig_psx2_visual_context_set_color_clamp_state(this, true);
    ig_psx2_visual_context_set_multi_pass_num(this, 0);
    ig_ps2_state_disable(0x17);
    ig_psx2_visual_context_set_alpha_blending_control(this, false);
    ig_psx2_visual_context_set_alpha_blending_correction(this, false);
    ig_psx2_visual_context_set_current_texture_projective_state(this, 0, false);
    ig_psx2_visual_context_set_dither_matrix(this, 0x4071263571603524);
    func_001BD440(this, 0);
    func_001B2B80(this, 1);
    vfunc2AC();
}

/* Turns normal renormalisation on or off. */
void igPsx2VisualContext::setNormalizeNormalsState(bool enabled) {
    if (_bNormalizeNormalsState == enabled) {
        D_00471F90++;
    }
    _bNormalizeNormalsState = enabled;
    if (enabled == true) {
        ig_ps2_state_enable(0x12);
    } else {
        ig_ps2_state_disable(0x12);
    }
}

/* Returns whether normals are renormalised. */
bool igPsx2VisualContext::getNormalizeNormalsState() {
    return _bNormalizeNormalsState;
}

/* Turns vertex blending (skinning) on or off; always off while the debug override D_0046EA28 is
   set. */
void igPsx2VisualContext::setVertexBlendingEnabled(bool begin) {
    if (D_0046EA28) {
        begin = false;
    }
    if (_bVertexBlendingEnabled == begin) {
        D_00471F18++;
    }
    _bVertexBlendingEnabled = begin;
}

/* Returns whether vertex blending is on. */
bool igPsx2VisualContext::getVertexBlendingEnabled() {
    return _bVertexBlendingEnabled;
}

/* Turns alpha blending on or off; always off while the debug override D_0046EA24 is set. */
void igPsx2VisualContext::setBlendingEnabled(bool enabled) {
    if (D_0046EA24) {
        enabled = false;
    }
    if (_bBlendingEnabled == enabled) {
        D_00471F94++;
    }
    _bBlendingEnabled = enabled;
    if (_bBlendingEnabled) {
        ig_ps2_state_enable(2);
    } else {
        ig_ps2_state_disable(2);
    }
}

/* Returns whether alpha blending is on. */
bool igPsx2VisualContext::getBlendingEnabled() {
    return _bBlendingEnabled;
}

/* Sets the blend source factor and updates the GS alpha blend (func_001BD130). */
void igPsx2VisualContext::setBlendSrcMode(int arg) {
    if (_blendSrcMode[0] == arg) {
        D_00471F98[0]++;
    }
    _blendSrcMode[0] = arg;
    func_001BD130(this, 0);
}

/* Sets the blend destination factor and updates the GS alpha blend. */
void igPsx2VisualContext::setBlendDestMode(int arg) {
    if (_blendDestMode[0] == arg) {
        D_00471FD8[0]++;
    }
    _blendDestMode[0] = arg;
    func_001BD130(this, 0);
}

/* Returns the blend source factor. */
IG_GFX_BLENDING_FUNCTION igPsx2VisualContext::getBlendSrcMode() {
    return (IG_GFX_BLENDING_FUNCTION)_blendSrcMode[0];
}

/* Returns the blend destination factor. */
IG_GFX_BLENDING_FUNCTION igPsx2VisualContext::getBlendDestMode() {
    return (IG_GFX_BLENDING_FUNCTION)_blendDestMode[0];
}

/* Sets both blend factors and updates the GS alpha blend. */
void igPsx2VisualContext::setBlendFunction(int src, int dest) {
    if (_blendSrcMode[0] == src) {
        D_00471F98[0]++;
    }
    if (_blendDestMode[0] == dest) {
        D_00471FD8[0]++;
    }
    _blendSrcMode[0] = src;
    _blendDestMode[0] = dest;
    func_001BD130(this, 0);
}

void func_001BD000(igVisualContext* context, unsigned int src, unsigned int dst,
                   unsigned char blendConstant, int blendStage) {
    igPsx2VisualContext* ctx = (igPsx2VisualContext*)context;
    blendStage = blendStage < 15 ? blendStage : 15;
    if (blendStage < 8) {
        if (ctx->_blendSrcMode[blendStage] == src) {
            D_00471F98[blendStage]++;
        }
        if (ctx->_blendDestMode[blendStage] == dst) {
            D_00471FD8[blendStage]++;
        }
        if (ctx->_blendConst[blendStage] == blendConstant) {
            D_00471FB8[blendStage]++;
        }
    }
    ctx->_blendSrcMode[blendStage] = src;
    ctx->_blendDestMode[blendStage] = dst;
    ctx->_blendConst[blendStage] = blendConstant;
    int stage = blendStage > 1 ? blendStage - 1 : 0;
    D_0047A9D0 = blendStage;
    D_0047C420 = &D_0047A9E0[stage];
    func_001BD130(ctx, blendStage);
    D_0047A9D0 = 0;
    D_0047C420 = D_0047A9E0;
}

/* Sends unit's blend source and destination modes to the GS as an alpha-blend setting from the
   table D_003F38C0 (a, b, c, d, fix); without a table entry the source colour passes unchanged. */
extern "C" void func_001BD130(igPsx2VisualContext* context, int unit) {
    int a = 2;
    int b = 2;
    int c = 2;
    int d = 0;
    int fix = -1;
    int (*table)[5] = D_003F38C0[context->_blendSrcMode[unit]];
    if (table) {
        int* entry = table[context->_blendDestMode[unit]];
        a = entry[0];
        b = entry[1];
        c = entry[2];
        d = entry[3];
        fix = entry[4];
        if (fix == -2) {
            fix = context->_blendConst[unit];
        }
    }
    if (fix == -1) {
        a = 2;
        b = 2;
        c = 2;
        d = 0;
        fix = 0x80;
    }
    ig_ps2_gs_set_alpha(a, b, c, d, fix);
}

/* Turns the alpha test on or off; always off while the debug override D_0046EA2C is set. */
void igPsx2VisualContext::setAlphaEnable(bool enabled) {
    if (D_0046EA2C) {
        enabled = false;
    }
    if (_alphaEnable == enabled) {
        D_00471FFC++;
    }
    _alphaEnable = enabled;
    if (enabled) {
        ig_ps2_state_enable(3);
        func_001BD2E0(this);
    } else {
        ig_ps2_state_disable(3);
    }
}

/* Returns whether the alpha test is on. */
bool igPsx2VisualContext::getAlphaEnable() {
    return _alphaEnable;
}

/* Sets the alpha test function and updates the GS test register (func_001BD2E0). */
void igPsx2VisualContext::setAlphaFunc(IG_GFX_ALPHA_FUNCTION func) {
    if (_alphaFunc == func) {
        D_00472008++;
    }
    _alphaFunc = func;
    func_001BD2E0(this);
}

/* Returns the alpha test function. */
IG_GFX_ALPHA_FUNCTION igPsx2VisualContext::getAlphaFunc() {
    return _alphaFunc;
}

/* Sets the alpha test reference value and updates the GS test register. */
void igPsx2VisualContext::setAlphaVal(float arg) {
    if (_alphaVal == arg) {
        D_0047200C++;
    }
    _alphaVal = arg;
    func_001BD2E0(this);
}

/* Returns the alpha test reference value. */
float igPsx2VisualContext::getAlphaVal() {
    return _alphaVal;
}

/* When the alpha test is on, sends it to the GS: the GS test for _alphaFunc (D_003F31C0) with
   the reference _alphaVal times 128. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD2E0);

/* Turns matrix optimisation on or off (always off while the debug override D_0046EA40 is set);
   on disables PS2 state 0x13, off enables it. An unchanged value bumps D_00472010. */
extern "C" void ig_psx2_visual_context_set_matrix_optimization_enable(igVisualContext* visualContext, bool enabled) {
    igPsx2VisualContext* context = (igPsx2VisualContext*)visualContext;
    if (D_0046EA40) {
        enabled = false;
    }
    if (context->_matrixOptimizationEnable == enabled) {
        D_00472010++;
    }
    context->_matrixOptimizationEnable = enabled;
    if (enabled == true) {
        ig_ps2_state_disable(0x13);
    } else {
        ig_ps2_state_enable(0x13);
    }
}

/* Returns whether matrix optimisation is on. */
extern "C" bool ig_psx2_visual_context_get_matrix_optimization_enable(igVisualContext* context) {
    igPsx2VisualContext* psx2 = (igPsx2VisualContext*)context;
    return psx2->_matrixOptimizationEnable;
}

/* Turns clipping on or off; always off while the debug override D_0046EA30 is set. */
void igPsx2VisualContext::setClippingEnable(bool enabled) {
    if (D_0046EA30) {
        enabled = false;
    }
    if (_clippingEnable == enabled) {
        D_00471F28++;
    }
    _clippingEnable = enabled;
    if (enabled == true) {
        ig_ps2_state_enable(6);
    } else {
        ig_ps2_state_disable(6);
    }
}

/* Returns whether clipping is on. */
bool igPsx2VisualContext::getClippingEnable() {
    return _clippingEnable;
}

/* Enables PS2 state 0x19 when on is 1, disables it otherwise. */
extern "C" void func_001BD440(igPsx2VisualContext* context, int on) {
    if (on == 1) {
        ig_ps2_state_enable(0x19);
    } else {
        ig_ps2_state_disable(0x19);
    }
}

/* Sets the colour write mask per channel and sends it to the PS2 layer. */
void igPsx2VisualContext::setColorMask(bool red, bool green, bool blue, bool alpha) {
    _colorMaskR = red;
    _colorMaskG = green;
    _colorMaskB = blue;
    _colorMaskA = alpha;
    func_00243C20(red, green, blue, alpha);
}

/* Returns the colour write mask. */
void igPsx2VisualContext::getColorMask(bool* red, bool* green, bool* blue, bool* alpha) {
    *red = _colorMaskR;
    *green = _colorMaskG;
    *blue = _colorMaskB;
    *alpha = _colorMaskA;
}

/* Sets the shading mode (IG_GFX_SHADING_MODE) and the GS shading state it maps to. */
void igPsx2VisualContext::setShadingMode(unsigned int mode) {
    if (_shadingMode == mode) {
        D_00471F20++;
    }
    _shadingMode = (IG_GFX_SHADING_MODE)mode;
    if (D_003F31F0[mode] == 1) {
        ig_ps2_state_disable(0x11);
    } else {
        ig_ps2_state_enable(0x11);
    }
}

/* Returns the shading mode. */
IG_GFX_SHADING_MODE igPsx2VisualContext::getShadingMode() {
    return _shadingMode;
}

/* Turns face culling on or off; always off while the debug override D_0046EA34 is set. */
void igPsx2VisualContext::setCullFaceEnable(bool enabled) {
    if (D_0046EA34) {
        enabled = false;
    }
    if (_cullFaceEnable == enabled) {
        D_00472014++;
    }
    _cullFaceEnable = enabled;
    if (enabled) {
        ig_ps2_state_enable(D_003F31F8[_cullFaceMode]);
    } else {
        ig_ps2_state_disable(D_003F31F8[_cullFaceMode]);
    }
}

/* Returns whether face culling is on. */
bool igPsx2VisualContext::getCullFaceEnable() {
    return _cullFaceEnable;
}

/* Sets which faces are culled, swapping the PS2 layer's cull state while culling is on. */
void igPsx2VisualContext::setCullFaceMode(IG_GFX_CULL_FACE_MODE mode) {
    if (_cullFaceMode != mode && _cullFaceEnable) {
        ig_ps2_state_disable(D_003F31F8[_cullFaceMode]);
        ig_ps2_state_enable(D_003F31F8[mode]);
    }
    if (_cullFaceMode == mode) {
        D_00472018++;
    }
    _cullFaceMode = mode;
}

/* Returns which faces are culled. */
IG_GFX_CULL_FACE_MODE igPsx2VisualContext::getCullFaceMode() {
    return _cullFaceMode;
}

/* Turns the depth test on or off; always off while the debug override D_0046EA38 is set. */
void igPsx2VisualContext::setDepthTestEnable(bool enabled) {
    if (D_0046EA38) {
        enabled = false;
    }
    if (_depthTestEnable == enabled) {
        D_0047201C++;
    }
    if (_depthTestEnable != enabled) {
        _depthTestEnable = enabled;
        if (enabled) {
            ig_ps2_state_enable(0);
            func_001BD8A0(this);
        } else {
            ig_ps2_state_disable(0);
        }
    }
}

/* Returns whether the depth test is on. */
bool igPsx2VisualContext::getDepthTestEnable() {
    return _depthTestEnable;
}

extern int D_00472020; /* counts redundant depth-function sets */

/* Sets the depth test function and updates the GS depth state (func_001BD8A0). */
void igPsx2VisualContext::setDepthTestFunc(int func) {
    if (_depthTestFunc == func) {
        D_00472020++;
    }
    _depthTestFunc = func;
    func_001BD8A0(this);
    if (_depthTestFunc & 4) {
        _uiClearDepth = (unsigned int)(2147483648.0f * _clearDepth);
    } else {
        _uiClearDepth = (unsigned int)(2147483648.0f * (1.0f - _clearDepth));
    }
}

/* Returns the depth test function. */
int igPsx2VisualContext::getDepthTestFunc() {
    return _depthTestFunc;
}

/* Turns depth writes on or off and updates the GS depth state. */
void igPsx2VisualContext::setDepthWrite(bool on) {
    if (_bDepthWrite == on) {
        D_00472024++;
    }
    _bDepthWrite = on;
    func_001BD8A0(this);
}

/* Returns whether depth writes are on. */
bool igPsx2VisualContext::getDepthWrite() {
    return _bDepthWrite;
}

extern "C" void ig_ps2_gs_set_ztst_zmsk(int a, int b);
extern int D_003F3200[];
/* Sends the depth test function, with depth writes masked off when they are disabled. */
extern "C" void func_001BD8A0(igPsx2VisualContext* context) {
    if (context->_bDepthWrite == true) {
        ig_ps2_gs_set_ztst_zmsk(D_003F3200[context->_depthTestFunc], 0);
    } else {
        ig_ps2_gs_set_ztst_zmsk(D_003F3200[context->_depthTestFunc], 1);
    }
}

/* Turns the stencil test on or off (PS2 state 4, left off while the function is 7). */
void igPsx2VisualContext::setStencilState(bool enabled) {
    if (_stencilState == enabled) {
        D_00472028++;
    }
    _stencilState = enabled;
    if (enabled && _stencilFunc != 7) {
        ig_ps2_state_enable(4);
    } else {
        ig_ps2_state_disable(4);
    }
}

/* Returns whether the stencil test is on. */
bool igPsx2VisualContext::getStencilState() {
    return _stencilState != 0;
}

/* Sets the stencil reference value; its low bit goes to the GS destination alpha test (DATM). */
void igPsx2VisualContext::setStencilRefVal(int value) {
    if (_stencilRefVal == value) {
        D_0047202C++;
    }
    _stencilRefVal = value;
    ig_ps2_gs_set_datm(_stencilRefVal & 1);
}

/* Returns the stencil reference value. */
unsigned int igPsx2VisualContext::getStencilRefVal() {
    return _stencilRefVal;
}

/* Sets the stencil function: ALWAYS turns PS2 state 4 off, any other turns it on while the
   stencil test is on. */
void igPsx2VisualContext::setStencilFunc(IG_GFX_STENCIL_FUNCTION func) {
    switch (func) {
    case IG_GFX_STENCIL_FUNCTION_NEVER:
    case IG_GFX_STENCIL_FUNCTION_LESS:
    case IG_GFX_STENCIL_FUNCTION_EQUAL:
    case IG_GFX_STENCIL_FUNCTION_LEQUAL:
    case IG_GFX_STENCIL_FUNCTION_GREATER:
    case IG_GFX_STENCIL_FUNCTION_NOTEQUAL:
    case IG_GFX_STENCIL_FUNCTION_GEQUAL:
        if (_stencilState && !ig_ps2_state_is_enabled(4)) {
            ig_ps2_state_enable(4);
        }
        break;
    case IG_GFX_STENCIL_FUNCTION_ALWAYS:
        ig_ps2_state_disable(4);
        break;
    }
    if (_stencilFunc == func) {
        D_00472030++;
    }
    _stencilFunc = func;
}

/* Returns the stencil function. */
IG_GFX_STENCIL_FUNCTION igPsx2VisualContext::getStencilFunc() {
    return _stencilFunc;
}

/* Stencil operations; ignored on the PS2. */
void igPsx2VisualContext::setStencilOperation(IG_GFX_STENCIL_OPERATION stenFail, IG_GFX_STENCIL_OPERATION passZPass, IG_GFX_STENCIL_OPERATION passZFail) {
}

/* Empty on the PS2. */
void igPsx2VisualContext::vfunc28C() {
}

/* Stencil read mask; ignored on the PS2. */
void igPsx2VisualContext::setStencilReadMask(unsigned int readMask) {
}

/* Returns -1 (no stencil read mask on the PS2). */
int igPsx2VisualContext::getStencilReadMask() {
    return -1;
}

/* Stencil write mask; ignored on the PS2. */
void igPsx2VisualContext::setStencilWriteMask(unsigned int writeMask) {
}

/* Returns -1 (no stencil write mask on the PS2). */
int igPsx2VisualContext::getStencilWriteMask() {
    return -1;
}

/* Sets the render mode (0, 1 or 2) and passes the PS2 layer's matching value (2, 1 or 0) to
   func_0024D150. */
void igPsx2VisualContext::setRenderMode(int mode) {
    if (_renderMode == mode) {
        D_00472034++;
    }
    _renderMode = mode;
    if (mode == 0) {
        func_0024D150(2);
    } else if (mode == 1) {
        func_0024D150(1);
    } else if (mode == 2) {
        func_0024D150(0);
    }
}

/* Returns the render mode. */
int igPsx2VisualContext::getRenderMode() {
    return _renderMode;
}

/* Sets the render sides; an unchanged value bumps D_00472038. */
extern "C" void ig_psx2_visual_context_set_render_sides(igPsx2VisualContext* context, int sides) {
    if (context->_renderSides == sides) {
        D_00472038++;
    }
    context->_renderSides = sides;
}

/* Turns fog on or off; always off while the debug override D_0046EA3C is set. */
void igPsx2VisualContext::setFogEnable(bool enabled) {
    if (D_0046EA3C) {
        enabled = false;
    }
    if (_fogEnable == enabled) {
        D_0047203C++;
    }
    _fogEnable = enabled;
    if (enabled) {
        ig_ps2_state_enable(7);
    } else {
        ig_ps2_state_disable(7);
    }
}

/* Returns whether fog is on. */
bool igPsx2VisualContext::getFogEnable() {
    return _fogEnable;
}

/* Sets the fog density and sends the fog mode, near, far and density to the PS2 layer. */
void igPsx2VisualContext::setFogDensity(float density) {
    if (_fogDensity == density) {
        D_00472040++;
    }
    _fogDensity = density;
    ig_ps2_fog_set_mode(D_003F3220[_fogMode], _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

/* Returns the fog density. */
float igPsx2VisualContext::getFogDensity() {
    return _fogDensity;
}

/* Sets the fog mode (IG_GFX_FOG_MODE, mapped through D_003F3220) and sends the fog settings to
   the PS2 layer. */
void igPsx2VisualContext::setFogMode(unsigned int mode) {
    if (_fogMode == mode) {
        D_00472044++;
    }
    _fogMode = (IG_GFX_FOG_MODE)mode;
    ig_ps2_fog_set_mode(D_003F3220[_fogMode], _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

/* Returns the fog mode. */
IG_GFX_FOG_MODE igPsx2VisualContext::getFogMode() {
    return _fogMode;
}

/* Sets the fog colour. */
void igPsx2VisualContext::setFogColor(const igVec4f& color) {
    if (_fogColor == color) {
        D_00472048++;
    }
    _fogColor.x = color.x;
    _fogColor.y = color.y;
    _fogColor.z = color.z;
    _fogColor.w = color.w;
    ig_ps2_gs_set_fog_color(color.x, color.y, color.z);
}

/* Returns the fog colour. */
void igPsx2VisualContext::getFogColor(igVec4f& color) {
    color.x = _fogColor.x;
    color.y = _fogColor.y;
    color.z = _fogColor.z;
    color.w = _fogColor.w;
}

/* Sets the fog start distance and sends the fog settings to the PS2 layer. */
void igPsx2VisualContext::setFogNear(float nearVal) {
    if (_fogNear == nearVal) {
        D_0047204C++;
    }
    _fogNear = nearVal;
    ig_ps2_fog_set_mode(D_003F3220[_fogMode], _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

/* Returns the fog start distance. */
float igPsx2VisualContext::getFogNear() {
    return _fogNear;
}

/* Sets the fog end distance and sends the fog settings to the PS2 layer. */
void igPsx2VisualContext::setFogFar(float farVal) {
    if (_fogFar == farVal) {
        D_00472050++;
    }
    _fogFar = farVal;
    ig_ps2_fog_set_mode(D_003F3220[_fogMode], _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

/* Returns the fog end distance. */
float igPsx2VisualContext::getFogFar() {
    return _fogFar;
}

/* Sets the video mode to open the display with. Fails (D_0042B278) once the context is open or
   for a NULL mode. */
igResult igPsx2VisualContext::vfunc3E8(const igPsx2VideoMode* mode) {
    if (_iContextOpen == true) {
        return D_0042B278;
    }
    if (mode == NULL) {
        return D_0042B278;
    }
    igPsx2VideoMode* videoMode = &_videoMode;
    videoMode->_00 = mode->_00;
    videoMode->_01 = mode->_01;
    videoMode->_04 = mode->_04;
    videoMode->_08 = mode->_08;
    videoMode->_0C = mode->_0C;
    videoMode->_10 = mode->_10;
    videoMode->_14 = mode->_14;
    return D_0042B270;
}

/* Copies the video mode out. */
void igPsx2VisualContext::vfunc3EC(igPsx2VideoMode* out) {
    igPsx2VideoMode* mode = &_videoMode;
    out->_00 = mode->_00;
    out->_01 = mode->_01;
    out->_04 = mode->_04;
    out->_08 = mode->_08;
    out->_0C = mode->_0C;
    out->_10 = mode->_10;
    out->_14 = mode->_14;
}

/* Sets the colour scaler state and sends it with the scaler value to the GS layer
   (func_0023F310); returns its result. */
extern "C" bool ig_psx2_visual_context_set_color_scaler_state(igPsx2VisualContext* context, int state) {
    if (context->_colorScalerState == state) {
        D_00472054++;
    }
    context->_colorScalerState = state;
    return func_0023F310(D_003F31E0[state], &context->_colorScalerValue);
}

/* Sets the colour scaler value and sends it with the scaler state to the GS layer
   (func_0023F310); returns its result. */
extern "C" int ig_psx2_visual_context_set_color_scaler_value(igPsx2VisualContext* context, const igVec4f& value) {
    if (context->_colorScalerValue == value) {
        D_00472058++;
    }
    context->_colorScalerValue.x = value.x;
    context->_colorScalerValue.y = value.y;
    context->_colorScalerValue.z = value.z;
    context->_colorScalerValue.w = value.w;
    return func_0023F310(D_003F31E0[context->_colorScalerState], &context->_colorScalerValue);
}

/* Turns the GS colour clamp (COLCLAMP) on or off. */
extern "C" void ig_psx2_visual_context_set_color_clamp_state(igPsx2VisualContext* context, bool on) {
    if (context->_colorClampState == on) {
        D_0047205C++;
    }
    context->_colorClampState = on;
    if (on) {
        ig_ps2_gs_set_colclamp(1);
    } else {
        ig_ps2_gs_set_colclamp(0);
    }
}

/* Turns the GS per-pixel alpha blending control (PABE) on or off. */
extern "C" void ig_psx2_visual_context_set_alpha_blending_control(igPsx2VisualContext* context, bool on) {
    if (context->_alphaBlendingControl == on) {
        D_00472060++;
    }
    context->_alphaBlendingControl = on;
    ig_ps2_gs_set_pabe(on);
}

/* Turns the GS alpha correction (FBA) on or off. */
extern "C" void ig_psx2_visual_context_set_alpha_blending_correction(igPsx2VisualContext* context, bool on) {
    if (context->_alphaBlendingCorrection == on) {
        D_00472064++;
    }
    context->_alphaBlendingCorrection = on;
    ig_ps2_gs_set_fba(on);
}

/* Sets the pixel pipeline mode; mode 3 with more than one pass turns PS2 state 0x17 on, any
   other turns it off. */
void igPsx2VisualContext::setPixelPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode) {
    if (_pixelPipelineMode == mode) {
        D_00472068++;
    }
    _pixelPipelineMode = mode;
    if (_bMultiPassNum > 1 && _pixelPipelineMode == 3) {
        if (!ig_ps2_state_is_enabled(0x17)) {
            ig_ps2_state_enable(0x17);
        }
    } else {
        if (ig_ps2_state_is_enabled(0x17)) {
            ig_ps2_state_disable(0x17);
        }
    }
}

/* Turns dithering on or off (PS2 state 0xB). */
void igPsx2VisualContext::setDitherState(bool on) {
    if (_ditherState == on) {
        D_0047206C++;
    }
    _ditherState = on;
    if (on) {
        ig_ps2_state_enable(0xB);
    } else {
        ig_ps2_state_disable(0xB);
    }
}

/* Sets the GS dither matrix (DIMX). */
extern "C" void ig_psx2_visual_context_set_dither_matrix(igPsx2VisualContext* context, unsigned long matrix) {
    if (context->_ditherMatrix == matrix) {
        D_00472070++;
    }
    context->_ditherMatrix = matrix;
    ig_ps2_gs_set_dimx(matrix);
}

/* Sets the multi-pass count and sends it to the PS2 layer; the pixel pipeline state (0x17) is on
   only with more than one pass in multistage mode. */
extern "C" void ig_psx2_visual_context_set_multi_pass_num(igVisualContext* visualContext, int numPasses) {
    igPsx2VisualContext* context = (igPsx2VisualContext*)visualContext;
    if (context->_bMultiPassNum == numPasses) {
        D_00472074++;
    }
    context->_bMultiPassNum = numPasses;
    func_00251DD0(context->_bMultiPassNum);
    if (context->_bMultiPassNum > 1 && context->_pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        if (!ig_ps2_state_is_enabled(0x17)) {
            ig_ps2_state_enable(0x17);
        }
    } else {
        if (ig_ps2_state_is_enabled(0x17)) {
            ig_ps2_state_disable(0x17);
        }
    }
}

#ifdef NON_MATCHING
/* Hardware particle set-up, or the base's for formats the PS2 path does not draw (registers differ: docs/hard-functions.md). */
extern "C" void func_00160A30(igObject* dst, igObject* src, int deep);
extern "C" int func_001BEC20(igPsx2ParticleArray* array);
int igPsx2ParticleArray::vfunc54(igParticleFormat* format, unsigned int maxNum, igVisualContext* context, float start, float end) {
    if (_particleFormat == NULL) {
        _particleFormat = igRef<igParticleFormat>(igParticleFormat::instantiateFromPool(func_00160E30(this)), igTakeOver);
    }
    func_00160A30(_particleFormat, format, 1);
    if ((_particleFormat->_textureCoord && _particleFormat->_spriteType) || (_particleFormat->_spriteSpace == 1 && _particleFormat->_spriteType)
        || (_particleFormat->_primType == 4 && !_particleFormat->_spriteType && _primLengthArrayNum > 1)) {
        return igParticleArray::vfunc54(format, maxNum, context, start, end);
    }
    _particleLifeStart = start;
    _particleLifeEnd = end;
    _currentTime = 0.0f;
    _context = context;
    _maxNum = maxNum;
    _hardwareSupport = true;
    if (_particleDataSize == 0) {
        _particleDataSize = 0x7C;
    }
    return func_001BEC20(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc54__19igPsx2ParticleArrayFP16igParticleFormatUiP15igVisualContextff);
#endif

extern long D_00471CD8; /* counts hardware particle updates */

/* Updates particles offset..offset+num at time. Without hardware support the base class does it;
   with it only the time and range are kept, the array is set up on the first visual context when
   it has none, and *status is 1 or 2 outside the life span (also 1 while the debug override
   D_0046EA44 is set). */
int igPsx2ParticleArray::update(unsigned int num, unsigned int offset, int* status, float time) {
    if (!_hardwareSupport) {
        return igParticleArray::update(num, offset, status, time);
    }
    _currentTime = time;
    if (time > _particleLifeEnd) {
        *status = 1;
        return 1;
    }
    if (time < _particleLifeStart) {
        *status = 2;
        return 1;
    }
    D_00471CD8++;
    _particleNum = num;
    _particleOffset = offset;
    if (!_context) {
        igVisualContext* context = func_001AFDC0();
        if (context) {
            vfunc54(_particleFormat, _maxNum, context, _particleLifeStart, _particleLifeEnd);
            *status = 0;
        } else {
            *status = 1;
            return 0;
        }
    } else {
        *status = 0;
    }
    if (D_0046EA44) {
        *status = 1;
        _currentTime = 1.0f + _particleLifeEnd;
    }
    return 1;
}

/* Draws the particles through the PS2 layer's particle microcode (ig_ps2_particle_draw), or the
   base class's way without hardware support; nothing outside the life span. */
void igPsx2ParticleArray::vfunc6C() {
    if (!_hardwareSupport) {
        igParticleArray::vfunc6C();
        return;
    }
    if (_currentTime > _particleLifeEnd || _currentTime < _particleLifeStart) {
        return;
    }
    D_00471CD0 += _particleNum;
    if (ig_ps2_state_is_enabled(0x17)) {
        ig_ps2_state_disable(0x17);
    }
    ig_ps2_particle_draw(_ps2ParticleFormat, _particleNum, _particleOffset, _currentTime);
    if (_bSynchronize) {
        _lSequence = func_00246520();
    }
}

/* Appends a particle copied from data after the last one (slot 0x5C); returns its index. */
unsigned int igPsx2ParticleArray::vfunc58(void* data) {
    vfunc5C(data, _arrayIndex);
    return _arrayIndex - 1;
}

extern igPsx2Particle D_00472130; /* the record vfunc60 fills and returns */
extern "C" void ig_ps2_particle_get_positions(void* format, int index, float* v0, float* v1, float* v2);
extern "C" void ig_ps2_particle_get_colors(void* format, int index, float* v0, float* v1, float* v2);
extern "C" void ig_ps2_particle_get_size(void* format, int index, float* v0, float* v1, float* v2);
extern "C" void ig_ps2_particle_get_texcoords(void* format, int index, float* v);

/* Returns particle index's data: with hardware support read back from the PS2 particle format
   into the shared record D_00472130, which slot 0x64 writes back; NULL past the used count. */
float* igPsx2ParticleArray::vfunc60(unsigned int index) {
    if (!_hardwareSupport) {
        return igParticleArray::vfunc60(index);
    }
    if (index >= _arrayIndex) {
        return NULL;
    }
    func_001A4720(&D_00472130);
    _currentEditIndex = index;
    void* format = _ps2ParticleFormat;
    ig_ps2_particle_get_positions(format, index, &D_00472130._00.x, &D_00472130._0C.x, &D_00472130._18.x);
    ig_ps2_particle_get_colors(format, index, &D_00472130._24, &D_00472130._34, &D_00472130._44);
    ig_ps2_particle_get_size(format, index, &D_00472130._54, &D_00472130._5C, &D_00472130._64);
    ig_ps2_particle_get_texcoords(format, index, &D_00472130._6C);
    return &D_00472130._00.x;
}

/* Writes particle back to the particle last read through slot 0x60. */
void igPsx2ParticleArray::vfunc64(const igParticle& particle) {
    igParticle copy(particle);
    vfunc5C(&copy, _currentEditIndex);
}

extern const float D_004373F0[4];
struct Ps2ParticleFormat;
extern "C" void ig_ps2_particle_set_positions(Ps2ParticleFormat* format, unsigned int index, const float* position, const float* velocity, const float* acceleration);
extern "C" void ig_ps2_particle_set_colors(Ps2ParticleFormat* format, unsigned int index, const float* color, const float* colorDelta, const float* colorDelta2);
extern "C" void ig_ps2_particle_set_size(Ps2ParticleFormat* format, unsigned int index, const float* size, const float* sizeDelta, const float* sizeDelta2);
extern "C" void ig_ps2_particle_set_texcoords(Ps2ParticleFormat* format, unsigned int index, const float* texCoord);
#ifdef NON_MATCHING
void igPsx2ParticleArray::vfunc5C(void* data, unsigned int count) {
    if (!_hardwareSupport) {
        igParticleArray::vfunc5C(data, count);
        return;
    }
    if (_bSynchronize) {
        ig_ps2_packet_wait_sequence(1, _lSequence);
    }
    igPsx2Particle* particle = (igPsx2Particle*)data;
    Ps2ParticleFormat* format = (Ps2ParticleFormat*)_ps2ParticleFormat;
    ig_ps2_particle_set_positions(format, count, &particle->_00.x, &particle->_0C.x, &particle->_18.x);
    if (_particleFormat->_color) {
        if (_particleFormat->_color == 1) {
            igVec4f color;
            color.x = particle->_24;
            color.y = particle->_28;
            color.z = particle->_2C;
            color.w = particle->_30;
            if (color.x > D_004373E0[0]) color.x = D_004373E0[0];
            if (color.y > D_004373E0[1]) color.y = D_004373E0[1];
            if (color.z > D_004373E0[2]) color.z = D_004373E0[2];
            if (color.w > D_004373E0[3]) color.w = D_004373E0[3];
            if (color.x < D_004373F0[0]) color.x = D_004373F0[0];
            if (color.y < D_004373F0[1]) color.y = D_004373F0[1];
            if (color.z < D_004373F0[2]) color.z = D_004373F0[2];
            if (color.w < D_004373F0[3]) color.w = D_004373F0[3];
            ig_ps2_particle_set_colors(format, count, &color.x, NULL, NULL);
        } else {
            ig_ps2_particle_set_colors(format, count, &particle->_24, &particle->_34, &particle->_44);
        }
    }
    if (_particleFormat->_height || _particleFormat->_width) {
        ig_ps2_particle_set_size(format, count, &particle->_54, &particle->_5C, &particle->_64);
    }
    if (_particleFormat->_textureCoord) {
        ig_ps2_particle_set_texcoords(format, count, &particle->_6C);
    }
    if (_arrayIndex <= count) {
        _arrayIndex = count + 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", vfunc5C__19igPsx2ParticleArrayFPvUi);
#endif

#ifdef NON_MATCHING
/* PS2 particle buffer set-up (v0/v1 swapped on the two igParticleFormat two-field tests: docs/hard-functions.md). */
/* The PS2 layer's particle buffer description (0x3C bytes, filled here; the layer sizes and fills the buffer). */
struct Ps2ParticleFormat {
    unsigned int _maxNum; /* 0x00 */
    int _primType; /* 0x04 0-5 the igParticleFormat draw type, 6 sprites */
    unsigned char _position; /* 0x08 */
    unsigned char _color; /* 0x09 */
    unsigned char _width; /* 0x0A */
    unsigned char _height; /* 0x0B */
    unsigned char _textureCoord; /* 0x0C */
    unsigned char _pad0D[3]; /* 0x0D */
    void* _data; /* 0x10 */
    unsigned char _pad14[0x28]; /* 0x14 */
};
extern "C" int func_002526D0(Ps2ParticleFormat* format);
extern "C" void func_00252B70(Ps2ParticleFormat* format);
extern "C" void ig_ps2_particle_set_positions(Ps2ParticleFormat* format, unsigned int index, const float* position, const float* velocity, const float* acceleration);
extern "C" void ig_ps2_particle_set_colors(Ps2ParticleFormat* format, unsigned int index, const float* color, const float* colorDelta, const float* colorDelta2);
extern "C" void ig_ps2_particle_set_size(Ps2ParticleFormat* format, unsigned int index, const float* size, const float* sizeDelta, const float* sizeDelta2);
extern "C" void ig_ps2_particle_set_texcoords(Ps2ParticleFormat* format, unsigned int index, const float* texCoord);
/* Builds the PS2 particle format of the array: copies the particle format's component flags and
   the maximum count, picks the primitive (6 for sprites, else the format's), allocates the PS2
   layer's particle data and moves the CPU particles' positions, colours, sizes and texture
   coordinates into it, then frees the CPU particle array. */
extern "C" int func_001BEC20(igPsx2ParticleArray* array) {
    array->_ps2ParticleFormat = func_00160E30(array)->allocDefault(0x3C);
    Ps2ParticleFormat* format = (Ps2ParticleFormat*)array->_ps2ParticleFormat;
    format->_position = array->_particleFormat->_position;
    format->_color = array->_particleFormat->_color;
    format->_width = array->_particleFormat->_width;
    format->_height = array->_particleFormat->_height;
    format->_textureCoord = array->_particleFormat->_textureCoord;
    format->_maxNum = array->_maxNum;
    if (array->_particleFormat->_spriteType) {
        format->_primType = 6;
    } else {
        switch (array->_particleFormat->_primType) {
        case 0:
            format->_primType = 0;
            break;
        case 1:
            format->_primType = 1;
            break;
        case 2:
            format->_primType = 2;
            break;
        case 3:
            format->_primType = 3;
            break;
        case 4:
            format->_primType = 4;
            break;
        case 5:
            format->_primType = 5;
            break;
        }
    }
    int size = func_002526D0(format);
    void* data = func_00160E30(array)->alloc(size, 0x10);
    format->_data = data;
    func_00252B70(format);
    if (array->_particleArray) {
        for (unsigned int i = 0; i < array->_maxNum; i++) {
            float* particle = (float*)((char*)array->_particleArray + i * array->_particleDataSize);
            ig_ps2_particle_set_positions(format, i, particle, particle + 3, particle + 6);
            if (array->_particleFormat->_color) {
                ig_ps2_particle_set_colors(format, i, particle + 9, particle + 13, particle + 17);
            }
            if (array->_particleFormat->_height || array->_particleFormat->_width) {
                ig_ps2_particle_set_size(format, i, particle + 21, particle + 23, particle + 25);
            }
            if (array->_particleFormat->_textureCoord) {
                ig_ps2_particle_set_texcoords(format, i, particle + 27);
            }
        }
        ig_free_block(array->_particleArray);
    }
    array->_particleArray = (float*)data;
    return size;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BEC20);
#endif

/* Copies the hardware particles back into a software array. */
void igPsx2ParticleArray::convertToWriteProxy(igMetaObject* meta) {
    if (_hardwareSupport) {
        float* array = (float*)func_00160E30(this)->allocDefault(_particleDataSize * _maxNum);
        for (unsigned int i = 0; i < _maxNum; i++) {
            igParticle* src = (igParticle*)vfunc60(i);
            igParticle* dst = (igParticle*)((char*)array + i * _particleDataSize);
            *dst = *src;
        }
        if (_particleArray) {
            ig_free_block(_particleArray);
        }
        _particleArray = array;
    }
}

/* Frees the PS2 particle format, waiting for the packet sequence drawing it first when
   synchronised, then the base class's data. */
void igPsx2ParticleArray::destruct() {
    if (_ps2ParticleFormat) {
        if (_bSynchronize && _lSequence) {
            ig_ps2_packet_wait_sequence(1, _lSequence);
        }
        ig_free_block(_ps2ParticleFormat);
    }
    igParticleArray::destruct();
}

/* Attaches the extension to a PS2 visual context. */
void igPsx2PointSpriteExt::attachToContext(igContext* context) {
    igPointSpriteExt::attachToContext(context);
    _context = (igPsx2VisualContext*)context;
}

/* Draws count sprites from offset: through the base class's six-vertex path unless the array has
   usage flag 0x10 (one vertex per sprite, expanded on the PS2). */
void igPsx2PointSpriteExt::drawSprites(unsigned int count, unsigned int offset) {
    if (!(_vertexArray->_usageFlags & 0x10)) {
        igPointSpriteExt::drawSprites(count, offset);
        return;
    }
    unsigned char colorFormat = (*_vertexArray->getVertexFormat() & 0xF0000) >> 16;
    unsigned char texCoords = (*_vertexArray->getVertexFormat() & 0x300000) >> 20;
    int program = D_004357D0[texCoords | (colorFormat == 2) << 2];
    if (func_0024D040() != program) {
        func_0024D020(program);
    }
    _context->drawPrimitives(0x1000, count, offset);
}

/* Sets the sprite size and sends half of it to the PS2 layer. */
void igPsx2PointSpriteExt::setSpriteSize(float arg) {
    _spriteSize = arg;
    func_0024D050(arg * 0.5f);
}

/* Begins sprite drawing; the base class's path unless the array has usage flag 0x10. */
void igPsx2PointSpriteExt::beginSpriteMode() {
    _vertexArray = _context->getVertexArray();
    if (!(_vertexArray->_usageFlags & 0x10)) {
        igPointSpriteExt::beginSpriteMode();
        return;
    }
    if (_spriteSizeSpace == 1) {
        igPointSpriteExt::beginSpriteMode();
    }
    _inSpriteMode = true;
}

/* Ends sprite drawing; the base class's path unless the array has usage flag 0x10. */
void igPsx2PointSpriteExt::endSpriteMode() {
    if (!(_vertexArray->_usageFlags & 0x10)) {
        igPointSpriteExt::endSpriteMode();
        return;
    }
    if (_spriteSizeSpace == 1) {
        igPointSpriteExt::endSpriteMode();
    }
    _inSpriteMode = false;
}

/* Sets vertexArray up for count sprites: one vertex per sprite with usage flag 0x10 when slot
   0xAC accepts the format, else the base class's six-vertex layout. */
int igPsx2PointSpriteExt::configureVertexArray(igVertexArray* vertexArray, unsigned int* format, int count, int access) {
    _vertexArray = vertexArray;
    if (!vfuncAC(format)) {
        return igPointSpriteExt::configureVertexArray(vertexArray, format, count, (access & ~0x10) | 4);
    }
    unsigned int spriteFormat = *format;
    if ((unsigned char)((*format & 0xF0000) >> 16) == 1) {
        spriteFormat &= 0xFFF0FFFF;
        spriteFormat |= 0x20000;
    }
    return vertexArray->configure(&spriteFormat, count, access | 0x10, _context);
}

bool igPsx2PointSpriteExt::vfuncAC(unsigned int* format) {
    return _spriteSizeSpace != 1;
}

/* Sets sprite index's centre (the vertex itself with usage flag 0x10). */
void igPsx2PointSpriteExt::setPosition(int index, const igVec3f* value) {
    if (_vertexArray->_usageFlags & 0x10) {
        _vertexArray->setPosition(index, value);
    } else {
        igPointSpriteExt::setPosition(index, value);
    }
}

/* Copies sprite index's centre out (the vertex itself with usage flag 0x10). */
void igPsx2PointSpriteExt::getPosition(int index, igVec3f* value) {
    if (_vertexArray->_usageFlags & 0x10) {
        _vertexArray->getPosition(index, value);
    } else {
        igPointSpriteExt::getPosition(index, value);
    }
}

/* Sets sprite index's colour (packed); one vertex with usage flag 0x10. */
void igPsx2PointSpriteExt::setColor(int index, unsigned int color) {
    if (_vertexArray->_usageFlags & 0x10) {
        _vertexArray->setColor(index, color);
    } else {
        igPointSpriteExt::setColor(index, color);
    }
}

/* Sets sprite index's colour (floats); one vertex with usage flag 0x10. */
void igPsx2PointSpriteExt::setColor(int index, const igVec4f* color) {
    if (_vertexArray->_usageFlags & 0x10) {
        _vertexArray->setColor(index, color);
    } else {
        igPointSpriteExt::setColor(index, color);
    }
}

/* Returns sprite index's colour packed. */
unsigned int igPsx2PointSpriteExt::getColor(int index) {
    if (_vertexArray->_usageFlags & 0x10) {
        return _vertexArray->getColor(index);
    } else {
        return igPointSpriteExt::getColor(index);
    }
}

/* Returns sprite index's colour as floats. */
void igPsx2PointSpriteExt::getColor(int index, igVec4f* color) {
    if (_vertexArray->_usageFlags & 0x10) {
        _vertexArray->getColor(index, color);
    } else {
        igPointSpriteExt::getColor(index, color);
    }
}

/* Sets sprite index's texture coordinate for corner 0 or 1; with usage flag 0x10 the two corners
   are texture coordinate sets 0 and 1 of the vertex. */
void igPsx2PointSpriteExt::setTextureCoord(int corner, int index, const igVec2f* value) {
    if (_vertexArray->_usageFlags & 0x10) {
        igVec2f coord0;
        igVec2f coord1;
        _vertexArray->getTextureCoord(0, index, &coord0);
        _vertexArray->getTextureCoord(1, index, &coord1);
        if (corner == 0) {
            coord1.y = value->y;
            coord0.x = value->x;
            _vertexArray->setTextureCoord(0, index, &coord0);
            _vertexArray->setTextureCoord(1, index, &coord1);
        } else {
            coord0.y = value->y;
            coord1.x = value->x;
            _vertexArray->setTextureCoord(0, index, &coord0);
            _vertexArray->setTextureCoord(1, index, &coord1);
        }
    } else {
        igPointSpriteExt::setTextureCoord(corner, index, value);
    }
}

/* Copies sprite index's texture coordinate for corner 0 or 1 out. */
void igPsx2PointSpriteExt::getTextureCoord(int corner, int index, igVec2f* value) {
    if (_vertexArray->_usageFlags & 0x10) {
        _vertexArray->getTextureCoord(corner, index, value);
    } else {
        igPointSpriteExt::getTextureCoord(corner, index, value);
    }
}

/* Returns a pointer to sprite index's texture coordinate for corner 0 or 1. */
igVec2f* igPsx2PointSpriteExt::getTextureCoordPointer(int corner, int index) {
    if (_vertexArray->_usageFlags & 0x10) {
        return _vertexArray->getTextureCoordPointer(corner, index);
    } else {
        return igPointSpriteExt::getTextureCoordPointer(corner, index);
    }
}

/* Gets the PS2 layer ready to draw the bound vertex array, or a display list's packet when
   packet is not -1: sends the vertex format (func_0023FD90, func_0023FDE0, func_0023FDF0), sets
   or clears the PS2 states it needs and skins blended arrays on the CPU (func_001C8700,
   func_001C8800). Returns the positions and normals to draw from and a state code; slot 0x304
   skips the draw on 1 and 3. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF7D0);

/* The vertex stream's counterpart of func_001BF7D0: finds the stream's vertex data, sends each
   component's list type to the PS2 layer (func_00241A10) and the vertex format, sets or clears
   the PS2 states and returns a state code and flag. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BFC20);

/* Returns slot 0x3F8's answer for format. */
bool igPsx2VisualContext::vfunc3F4(int format) {
    return vfunc3F8(format);
}

/* Whether the PS2 context supports state or format number format (a fixed list of cases). */
bool igPsx2VisualContext::vfunc3F8(int format) {
    bool result = false;
    switch (format) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 16: case 17: case 20: case 23: case 24: case 30: case 31:
    case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
    case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
    case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
    case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63:
    case 64: case 65: case 66: case 67: case 68: case 69: case 70: case 71:
    case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79:
    case 80: case 81: case 82: case 83: case 84: case 85: case 86: case 87:
    case 88: case 89: case 90: case 91: case 92: case 93: case 94: case 95:
    case 96: case 97: case 98: case 99: case 100: case 101: case 102: case 103:
    case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
    case 112: case 113: case 114: case 115: case 116: case 117: case 118: case 119:
    case 120: case 121: case 122: case 123: case 124: case 125: case 126: case 127:
    case 128: case 129: case 130: case 131: case 132: case 133: case 134: case 135:
    case 136: case 137: case 138: case 139: case 140: case 141: case 142: case 143:
    case 144: case 145: case 146: case 147: case 148: case 149: case 150: case 151:
    case 152: case 153: case 154: case 155: case 156: case 157: case 158: case 159:
    case 160: case 161: case 162: case 163: case 164: case 165: case 166: case 167:
    case 168: case 169: case 170: case 171: case 172: case 173: case 174: case 175:
    case 176: case 177: case 178: case 179: case 180: case 181: case 182: case 183:
    case 184: case 185: case 186: case 187: case 188: case 190:
        result = true;
        break;
    }
    return result;
}

extern bool D_0046EA4C; /* state 0x1F enabled */
extern bool D_0046EA50; /* state 0x22 enabled */

/* Turns a PS2 extension state on or off when slot 0x3F8 supports it: 0x1F and 0x22 share PS2
   state 0x15 (off only when both are off), 0x39 restarts every context node. Returns whether the
   state is supported. */
bool igPsx2VisualContext::vfunc3F0(int state, bool enable) {
    bool supported = vfunc3F8(state);
    if (supported) {
        if (state == 0x1F) {
            D_0046EA4C = enable;
        }
        if (state == 0x22) {
            D_0046EA50 = enable;
        }
        if (state == 0x1F || state == 0x22) {
            if (enable) {
                ig_ps2_state_enable(0x15);
            } else if (!D_0046EA4C && !D_0046EA50) {
                ig_ps2_state_disable(0x15);
            }
        } else if (state == 0x39) {
            for (igPsx2ContextNode* node = _unknown610; node != NULL; node = node->_next) {
                node->_10 = true;
                node->_08 = 0;
            }
        }
    }
    return supported;
}

struct UnkPsx2Counters {
    long long _counts[57];
};
extern "C" int D_003F38F0;
extern "C" UnkPsx2Counters D_004721B0;
extern "C" UnkPsx2Counters D_00472380;
extern "C" long long D_00472548;
extern "C" long long D_00472550;

/* Resets the statistics counters when a reset is pending (D_003F38F0). */
void igPsx2VisualContext::vfunc3FC() {
    if (D_003F38F0) {
        memset(&D_00472380, 0, sizeof(UnkPsx2Counters));
        D_00472548 = 0;
        D_003F38F0 = 0;
    }
    D_00472550 = D_00472548;
    D_004721B0._counts[0] = D_00472380._counts[0];
    D_004721B0._counts[1] = D_00472380._counts[1];
    D_004721B0._counts[2] = D_00472380._counts[2];
    D_004721B0._counts[3] = D_00472380._counts[3];
    D_004721B0._counts[4] = D_00472380._counts[4];
    D_004721B0._counts[5] = D_00472380._counts[5];
    D_004721B0._counts[6] = D_00472380._counts[6];
    D_004721B0._counts[7] = D_00472380._counts[7];
    D_004721B0._counts[8] = D_00472380._counts[8];
    D_004721B0._counts[9] = D_00472380._counts[9];
    D_004721B0._counts[10] = D_00472380._counts[10];
    D_004721B0._counts[11] = D_00472380._counts[11];
    D_004721B0._counts[12] = D_00472380._counts[12];
    D_004721B0._counts[13] = D_00472380._counts[13];
    D_004721B0._counts[14] = D_00472380._counts[14];
    D_004721B0._counts[15] = D_00472380._counts[15];
    D_004721B0._counts[16] = D_00472380._counts[16];
    D_004721B0._counts[17] = D_00472380._counts[17];
    D_004721B0._counts[18] = D_00472380._counts[18];
    D_004721B0._counts[19] = D_00472380._counts[19];
    D_004721B0._counts[20] = D_00472380._counts[20];
    D_004721B0._counts[21] = D_00472380._counts[21];
    D_004721B0._counts[22] = D_00472380._counts[22];
    D_004721B0._counts[23] = D_00472380._counts[23];
    D_004721B0._counts[24] = D_00472380._counts[24];
    D_004721B0._counts[25] = D_00472380._counts[25];
    D_004721B0._counts[26] = D_00472380._counts[26];
    D_004721B0._counts[27] = D_00472380._counts[27];
    D_004721B0._counts[28] = D_00472380._counts[28];
    D_004721B0._counts[29] = D_00472380._counts[29];
    D_004721B0._counts[30] = D_00472380._counts[30];
    D_004721B0._counts[31] = D_00472380._counts[31];
    D_004721B0._counts[32] = D_00472380._counts[32];
    D_004721B0._counts[33] = D_00472380._counts[33];
    D_004721B0._counts[34] = D_00472380._counts[34];
    D_004721B0._counts[35] = D_00472380._counts[35];
    D_004721B0._counts[36] = D_00472380._counts[36];
    D_004721B0._counts[37] = D_00472380._counts[37];
    D_004721B0._counts[38] = D_00472380._counts[38];
    D_004721B0._counts[39] = D_00472380._counts[39];
    D_004721B0._counts[40] = D_00472380._counts[40];
    D_004721B0._counts[41] = D_00472380._counts[41];
    D_004721B0._counts[42] = D_00472380._counts[42];
    D_004721B0._counts[43] = D_00472380._counts[43];
    D_004721B0._counts[44] = D_00472380._counts[44];
    D_004721B0._counts[45] = D_00472380._counts[45];
    D_004721B0._counts[46] = D_00472380._counts[46];
    D_004721B0._counts[47] = D_00472380._counts[47];
    D_004721B0._counts[48] = D_00472380._counts[48];
    D_004721B0._counts[49] = D_00472380._counts[49];
    D_004721B0._counts[50] = D_00472380._counts[50];
    D_004721B0._counts[51] = D_00472380._counts[51];
    D_004721B0._counts[52] = D_00472380._counts[52];
    D_004721B0._counts[53] = D_00472380._counts[53];
    D_004721B0._counts[54] = D_00472380._counts[54];
    D_004721B0._counts[55] = D_00472380._counts[55];
    D_004721B0._counts[56] = D_00472380._counts[56];
    func_0024CC30(&D_00472380);
}

extern "C" long long D_00472558;
extern "C" int func_00259480(int index);

static inline float counterDelta(int i) {
    return (float)(D_00472380._counts[i] - D_004721B0._counts[i]);
}

static inline float toMilliseconds(float ticks) {
    return 1000.0f * (ticks / 9216000);
}

/* Statistics read-out: statistic which over the counting period, mostly a counter difference per
   frame (4 is the frame count, 6-8 times in milliseconds); -1 when no frames were counted. */
float igPsx2VisualContext::vfunc400(int which) {
    float result = -1.0f;
    float frames = counterDelta(5);
    if (frames > 0.0f) {
        switch (which) {
        case 4:
            result = frames;
            break;
        case 5:
            result = counterDelta(6);
            break;
        case 0:
            result = counterDelta(0) / frames;
            break;
        case 1:
            result = counterDelta(1) / frames;
            break;
        case 6:
            result = toMilliseconds(counterDelta(36)) / frames;
            break;
        case 7:
            result = toMilliseconds((float)D_00472380._counts[37]);
            break;
        case 8:
            result = toMilliseconds((float)D_00472380._counts[38]);
            break;
        case 2:
            result = counterDelta(2) / frames;
            break;
        case 0x24:
            result = counterDelta(26) / frames;
            break;
        case 0x25:
            result = counterDelta(25) / frames;
            break;
        case 3:
            result = (float)D_00472558;
            break;
        case 0x1E:
            result = toMilliseconds(counterDelta(30)) / frames;
            break;
        case 0x1F:
            result = 16.0f * counterDelta(29) / frames;
            break;
        case 0x20:
            result = counterDelta(27) / frames;
            break;
        case 0x21:
            result = toMilliseconds(counterDelta(34)) / frames;
            break;
        case 0x22:
            result = 16.0f * counterDelta(33) / frames;
            break;
        case 0x23:
            result = counterDelta(31) / frames;
            break;
        case 0x27:
            result = toMilliseconds(counterDelta(43) / frames);
            break;
        case 0x26:
            result = counterDelta(39) / frames;
            result += counterDelta(40) / frames;
            result += counterDelta(41) / frames;
            result += counterDelta(42) / frames;
            result += counterDelta(44) / frames;
            result += counterDelta(45) / frames;
            result += counterDelta(46) / frames;
            result = toMilliseconds(result);
            break;
        case 0x28:
            result = counterDelta(24) / frames;
            break;
        case 0x29:
            result = counterDelta(7) / frames;
            break;
        case 0x2C:
            result = func_00259480(3);
            break;
        case 0x2D:
            result = func_00259480(7);
            break;
        case 0x2E:
            result = func_00259480(8);
            break;
        case 0x2F:
            result = func_00259480(9);
            break;
        case 0x30:
            result = func_00259480(10);
            break;
        case 0x31:
            result = func_00259480(0);
            break;
        case 0x32:
            result = func_00259480(1);
            break;
        case 0x33:
            result = func_00259480(2);
            break;
        case 0x34:
            result = func_00259480(4);
            break;
        case 0x35:
            result = func_00259480(5);
            break;
        case 0x36:
            result = func_00259480(6);
            break;
        case 0x37:
            result = func_00259480(11);
            break;
        case 0x38:
            result = func_00259480(12);
            break;
        case 0x3A:
            result = (float)D_00471CD8 / frames;
            D_00471CD8 = 0;
            break;
        case 0x3B:
            result = (float)D_00471CD0 / frames;
            D_00471CD0 = 0;
            break;
        case 0x10:
            result = (float)D_00471F10 / frames;
            D_00471F10 = 0;
            break;
        case 0x11:
            result = (float)D_00471F10 / frames;
            D_00471F10 = 0;
            break;
        case 0x14:
            result = (float)D_00471F10 / frames;
            D_00471F10 = 0;
            break;
        case 0x18:
            result = (float)D_00471F10 / frames;
            D_00471F10 = 0;
            break;
        case 0xBB:
            result = counterDelta(48) / frames;
            break;
        case 0xBC:
            result = counterDelta(49) / frames;
            break;
        case 0xBE:
            result = counterDelta(56) / frames;
            break;
        }
        if (which >= 0x3C && which < 0xBB) {
            result = (float)D_00471F30[which - 0x3C] / frames;
            D_00471F30[which - 0x3C] = 0;
        }
    }
    if (result == -1.0f) {
        if (which == 0x2A) {
            UnkPsx2Counters counters;
            func_0024CC30(&counters);
            result = (float)counters._counts[3];
        } else if (which == 0x2B) {
            UnkPsx2Counters counters;
            func_0024CC30(&counters);
            result = (float)counters._counts[4];
        }
    }
    return result;
}

/* Clears _unknown610 and the 126 redundant-set counters (D_00471F30). */
extern "C" void func_001C1050(igPsx2VisualContext* context) {
    context->_unknown610 = 0;
    for (int i = 0; i < 126; i++) {
        D_00471F30[i] = 0;
    }
}

/* Frees the node chain at 0x610: releases each node's object and frees the node from the
   statistics memory pool. The loop never moves on to the next node, so a chain of more than one
   node frees its first node again. */
extern "C" void func_001C1090(igPsx2VisualContext* context, int arg) {
    igPsx2ContextNode* node = context->_unknown610;
    if (node != NULL) {
        igPsx2ContextNode* next;
        do {
            next = node->_next;
            igRef<igObject>::release(node->_object);
            ig_visual_context_get_statistics_memory_pool(context)->freeBlock(node);
        } while (next != NULL);
    }
    context->_unknown610 = NULL;
}

/* Writes a statistics node's report at the end of a frame: about 90 values from the counter
   snapshots, the GS layer (func_00259480) and the heap (mallinfo), appended as text through
   func_00164010 and func_00164260. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C1120);

extern "C" void func_0016B000(igStringObj* string, int value, const char* format);
extern "C" void func_0016AD80(igStringObj* string, const char* value, int at, int count);
extern "C" int func_00165E70(igRegistry* registry, const char* name, int a);
extern "C" bool func_0023DA20(igRegistry* registry, int section, const char* name, igRef<igStringObj>* value, const char* defaultValue, int a);
extern "C" char D_004368D0[];
extern "C" char D_004346F8[];
extern "C" char D_004368E8[];
extern "C" char D_004368F8[];
extern "C" char D_00436908[];
/* func_0016AD80 with a null buffer read as "" (the target tests the buffer after loading all four arguments). */
static inline void insertString(igStringObj* string, const char* value, int at, int count) {
    if (!value) {
        value = D_003F0408;
    }
    func_0016AD80(string, value, at, count);
}
/* Builds the context's node list from the registry: one node per section named D_004368D0 + n. */
extern "C" void func_001C25B0(igPsx2VisualContext* context) {
    igRef<igStringObj> name(igStringObj::instantiateFromPool(ig_visual_context_get_statistics_memory_pool(context)), igTakeOver);
    igRef<igStringObj> number(igStringObj::instantiateFromPool(ig_visual_context_get_statistics_memory_pool(context)), igTakeOver);
    igRegistry* registry = D_00470908->_registry;
    int index = 0;
    int section;
    func_0016ACE0(name, D_004368D0);
    func_0016B000(number, 0, D_004346F8);
    insertString(name, number->_buffer, name->_length, number->_length);
    while ((section = func_00165E70(registry, name->_buffer ? name->_buffer : D_003F0408, 0)) != -1) {
        igPsx2ContextNode* node = (igPsx2ContextNode*)ig_visual_context_get_statistics_memory_pool(context)->allocDefault(0x3C0);
        if (!node) {
            break;
        }
        node->_10 = true;
        *(int*)node->_pad00 = index;
        func_0023DA10(registry, section, D_004368E8, &node->_04, 1, 0);
        func_0023DA10(registry, section, D_004368F8, &node->_08, -1 - node->_04, 0);
        node->_object = igStringObj::instantiateFromPool(ig_visual_context_get_statistics_memory_pool(context));
        func_0023DA20(registry, section, D_00436908, (igRef<igStringObj>*)&node->_object, D_004328D0, 0);
        node->_next = context->_unknown610;
        context->_unknown610 = node;
        index++;
        func_0016B000(number, index, D_004346F8);
        func_0016ACE0(name, D_004368D0);
        insertString(name, number->_buffer, name->_length, number->_length);
    }
}

/* Fills a texture entry with its defaults: no image, mipmaps or texture blocks, width and height
   -1, both dirty flags (_50, _51) set. */
extern "C" void func_001C2820(igPsx2TexEntry* entry) {
    entry->_00 = 7;
    entry->_04 = 1;
    entry->_08 = 1;
    entry->_0C = 1;
    entry->_10 = 1;
    entry->_54 = 0;
    entry->_58 = 0x20;
    entry->_5C = 0;
    entry->_60 = 0x20;
    entry->_14 = 0;
    entry->_20 = -1;
    entry->_24 = -1;
    entry->_28 = -1;
    entry->_30 = NULL;
    entry->_34 = NULL;
    entry->_38 = NULL;
    entry->_3C = 0;
    entry->_64 = -1;
    entry->_6C = 0;
    entry->_68 = -1;
    entry->_48 = NULL;
    entry->_4C = NULL;
    entry->_84 = 0;
    entry->_50 = true;
    entry->_51 = true;
    entry->_1C = -1;
}

/* Drops a texture entry's images: clears the image (_34) and _30, clears and frees the mipmap
   image table (_38), frees the per-level texture block table (_48, left dangling) and zeroes the
   mipmap count. */
extern "C" void func_001C2930(igPsx2TexEntry* entry) {
    entry->_34 = NULL;
    entry->_30 = NULL;
    if (entry->_38) {
        for (unsigned int i = 0; i < entry->_3C; i++) {
            entry->_38[i] = NULL;
        }
        ig_free_block(entry->_38);
    }
    if (entry->_48) {
        ig_free_block(entry->_48);
    }
    entry->_3C = 0;
}

/* Maps a value to the PS2 layer's code through D_003F3900, or through D_003F3970 with the low 16
   bits when bit 16 is set. */
extern "C" int func_001C2A60(unsigned int value) {
    if (value & 0x10000) {
        return D_003F3970[value & 0xFFFF];
    }
    return D_003F3900[value];
}

extern "C" char D_00436920[];
extern "C" char D_00436940[];
extern "C" bool D_0046EA58;

/* Makes the texture list (registry count, default 64), no texture current, the next free id 1,
   every texture stage off, and an empty loaded-texture list. */
extern "C" void func_001C2AB0(igPsx2VisualContext* context) {
    int count = 64;
    func_0023DA10(D_00470908->_registry, 4, D_00436920, &count, count, 0);
    IG_REPORT_WARNING(D_0046EA58, D_00436940, count);
    igPsx2TexList* list = (igPsx2TexList*)func_0014F440(sizeof(igPsx2TexList), ig_visual_context_get_list_memory_pool(context));
    if (list) {
        int n = count;
        if (n == 0) {
            n = 1;
        }
        igMemoryPool* pool = func_0014F6B0(list);
        list->_data = (igPsx2TexEntry*)pool->allocZeroed(n, sizeof(igPsx2TexEntry));
        list->_free = (unsigned short*)pool->allocZeroed(n, sizeof(unsigned short));
        list->_freeCapacity = n;
        list->_count = n;
        list->_freeCount = n;
        for (int i = 0; i < n; i++) {
            list->_free[i] = i;
        }
    }
    context->_pTexList = list;
    context->_currentTex = -1;
    context->_iNextFreeTexID = 1;
    for (int i = 0; i < 16; i++) {
        context->_texEnable[i] = false;
    }
    context->_pTexLoadedList = igIntList::instantiateFromPool(ig_visual_context_get_list_memory_pool(context));
    igRef<igIntList>::release(context->_pTexLoadedList);
}

/* Frees every texture in use (from the last); with keep it only empties the loaded-texture list,
   otherwise it frees the texture list too. Then frees the three CLUTs the context keeps for A8,
   I8 and IA16 images. */
extern "C" void func_001C2CC0(igPsx2VisualContext* context, int keep) {
    for (int i = ((igPsx2TexList*)context->_pTexList)->_count - 1; i > -1; i--) {
        if (((igPsx2TexList*)context->_pTexList)->isUsed(i)) {
            context->freeTexture(i);
        }
    }
    if (keep) {
        context->_pTexLoadedList->_count = 0;
        context->_pTexLoadedList->setCapacity(0, 4);
    } else {
        igPsx2TexList* list = (igPsx2TexList*)context->_pTexList;
        if (list) {
            ig_free_block(list->_data);
            ig_free_block(list->_free);
            ig_free(list);
        }
        context->_pTexList = NULL;
        context->_pTexLoadedList = NULL;
    }
    if (context->_iCLUT_A8 != -1) {
        ig_psx2_visual_context_free_clut(context, context->_iCLUT_A8);
    }
    if (context->_iCLUT_I8 != -1) {
        ig_psx2_visual_context_free_clut(context, context->_iCLUT_I8);
    }
    if (context->_iCLUT_IA16 != -1) {
        ig_psx2_visual_context_free_clut(context, context->_iCLUT_IA16);
    }
    if (context->_pCLUT_I8) {
        ig_free_block(context->_pCLUT_I8);
        context->_pCLUT_I8 = NULL;
    }
    if (context->_pCLUT_A8) {
        ig_free_block(context->_pCLUT_A8);
        context->_pCLUT_A8 = NULL;
    }
    if (context->_pCLUT_IA16) {
        ig_free_block(context->_pCLUT_IA16);
        context->_pCLUT_IA16 = NULL;
    }
    func_001C2F50(context, keep);
}

/* Allocates the three frame-buffer textures in VRAM for the display size (after freeing the old
   ones). */
extern "C" void func_001C2EC0(igPsx2VisualContext* context) {
    int w;
    int h;
    int x;
    int y;
    func_001C2F50(context, 0);
    func_00243B90(&w, &h, &x, &y);
    context->_frameBufferTexture[0] = p2LoadTexture(0, w, h, x, 1);
    context->_frameBufferTexture[1] = p2LoadTexture(0, w, h, x, 2);
    context->_frameBufferTexture[2] = p2LoadTexture(0, w, h, y, 3);
}

/* Unless keep is set, frees the three frame-buffer textures' VRAM blocks. */
extern "C" void func_001C2F50(igPsx2VisualContext* context, int keep) {
    if (!keep) {
        if (context->_frameBufferTexture[0]) {
            ig_ps2_vram_block_free(context->_frameBufferTexture[0]);
            context->_frameBufferTexture[0] = 0;
        }
        if (context->_frameBufferTexture[1]) {
            ig_ps2_vram_block_free(context->_frameBufferTexture[1]);
            context->_frameBufferTexture[1] = 0;
        }
        if (context->_frameBufferTexture[2]) {
            ig_ps2_vram_block_free(context->_frameBufferTexture[2]);
            context->_frameBufferTexture[2] = 0;
        }
    }
}

/* Returns 0. */
int igPsx2VisualContext::vfunc22C() {
    return 0;
}

/* Turns texturing on or off for texture unit unitID (clamped to 15; only units 0-7 are stored). */
void igPsx2VisualContext::setTexEnable(int unitID, bool enabled) {
    unitID = unitID < 15 ? unitID : 15;
    if (unitID < 8) {
        if (_texEnable[unitID] == enabled) {
            D_00472078[unitID]++;
        }
    }
    _texEnable[unitID] = enabled;
    int stage = unitID > 1 ? unitID - 1 : 0;
    D_0047A9D0 = unitID;
    D_0047C420 = &D_0047A9E0[stage];
    if (enabled) {
        ig_ps2_state_enable(1);
    } else {
        ig_ps2_state_disable(1);
    }
    D_0047A9D0 = 0;
    D_0047C420 = D_0047A9E0;
}

/* Returns whether texturing is on for texture unit unitID. */
bool igPsx2VisualContext::getTexEnable(int unitID) {
    unitID = unitID < 15 ? unitID : 15;
    return _texEnable[unitID];
}

/* Creates a texture slot of the size and format through func_001C3100 (last argument 1) and
   returns its handle. */
int igPsx2VisualContext::createTexture(unsigned int width, unsigned int height, int format, int kind, int flags) {
    return func_001C3100(this, width, height, format, kind, flags, 1);
}

/* Like createTexture with the last func_001C3100 argument given; returns the handle. */
int igPsx2VisualContext::vfunc1D0(unsigned int width, unsigned int height, int format, int kind, int flags, int count) {
    return func_001C3100(this, width, height, format, kind, flags, count);
}

/* Creates a texture slot of width by height in format and returns its handle; the body of
   createTexture and slot 0x1D0. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3100);

/* Returns 0. */
int igPsx2VisualContext::vfunc1E4() {
    return 0;
}

/* The bit count of the first colour channel that has any. */
static inline int firstChannel(int red, int green, int blue) {
    if (red != 0) {
        return red;
    }
    if (green != 0) {
        return green;
    }
    return blue;
}

/* Stores a texture's channel bit counts and classifies the layout: alpha only (0x10), colour
   without alpha (2 for three channels, 4 for one), colour with alpha (1 for three, 8 for one).
   The kind and the bit total select the entry's pixel format; false for an unknown layout. */
bool igPsx2VisualContext::setTextureChannelBits(int texture, int red, int green, int blue, int alpha) {
    igPsx2TexEntry* entry = ((igPsx2TexList*)_pTexList)->at(texture);
    int kind;
    unsigned int bits;
    entry->_74 = red;
    entry->_78 = green;
    entry->_7C = blue;
    entry->_80 = alpha;
    if (red == 0 && green == 0 && blue == 0 && alpha != 0) {
        kind = 0x10;
        bits = alpha;
    } else if (alpha == 0) {
        if (red == 0 || green == 0 || blue == 0) {
            kind = 4;
            bits = firstChannel(red, green, blue);
        } else {
            kind = 2;
            bits = red + green + blue;
        }
    } else {
        if (red == 0 || green == 0 || blue == 0) {
            kind = 8;
            bits = firstChannel(red, green, blue);
            bits += alpha;
        } else {
            kind = 1;
            bits = red + green + blue + alpha;
        }
    }
    switch (kind) {
    case 1:
        if (bits < 9) {
            entry->_70 = 6;
        } else if (bits < 17 && (unsigned int)alpha < 2) {
            entry->_70 = 7;
        }
        break;
    case 2:
        if (bits == 8) {
            entry->_70 = 5;
        } else if (bits == 32) {
            entry->_70 = 8;
        }
        break;
    case 8:
        if (bits == 8) {
            if (alpha == 4) {
                entry->_70 = 2;
            } else if (alpha == 2) {
                entry->_70 = 3;
            } else if (alpha == 1) {
                entry->_70 = 4;
            }
        }
        break;
    case 4:
        if (bits == 8) {
            entry->_70 = 1;
        } else if (bits == 4) {
            entry->_70 = 0;
        }
        break;
    case 0x10:
        if (bits == 8) {
            entry->_70 = 10;
        } else if (bits == 4) {
            entry->_70 = 9;
        }
        break;
    default:
        return false;
    }
    return true;
}

/* Empty on the PS2. */
void igPsx2VisualContext::vfunc1EC() {
}

/* Returns words 0x74-0x80 of texture's entry and one flag. */
void igPsx2VisualContext::getTextureChannelBits(int texture, int* a, int* b, int* c, int* d, bool* e) {
    igPsx2TexEntry* entry = ((igPsx2TexList*)_pTexList)->at(texture);
    *a = entry->_74;
    *b = entry->_78;
    *c = entry->_7C;
    *d = entry->_80;
    *e = false;
}

/* Binds texture through slot 0x1F0 with second argument 0. */
void igPsx2VisualContext::bindTexture(int texture) {
    bindTexture(texture, 0);
}

extern "C" void func_00260420(int bit);
extern "C" void func_002603E0(Ps2VramBlock* block, int value);
extern "C" void func_001C3E40(igPsx2VisualContext* context, igPsx2TexEntry* entry);
extern "C" bool func_001C3C50(igPsx2VisualContext* context, void* texture, int unitID, void* clut, int handle);

/* Binds texture slot texture to unit unitID (-1 unbinds the unit; returns true at once while
   textures are disabled through igPsx2DisableExt): uploads the entry's GS block first when it is
   missing, finds its CLUT handle (word 0x68, else 0x64), re-uploads a kind-2 entry's image when
   flagged, and rebinds (func_001C3C50, func_0025F770) only when the texture, unit, CLUT or image
   changed. */
bool igPsx2VisualContext::bindTexture(int texture, int unitID) {
    if (texture == -1) {
        func_00260420(unitID);
        return false;
    }
    igPsx2TexEntry* entry = ((igPsx2TexList*)_pTexList)->at(texture);
    bool result = true;
    bool clutDirty = false;
    igPsx2ClutSlot* slot = NULL;
    int handle = -1;
    bool enabled = true;
    if (D_0046EA54) {
        enabled = false;
    }
    if (!enabled) {
        return true;
    }
    if (entry->_48[0] == NULL) {
        func_001C3E40(this, entry);
    }
    if (entry->_68 >= 0 || entry->_64 >= 0) {
        if (entry->_68 >= 0) {
            slot = &((igPsx2ClutList*)_pClutList)->_data[entry->_68];
            handle = entry->_68;
        } else if (entry->_64 >= 0) {
            slot = &((igPsx2ClutList*)_pClutList)->_data[entry->_64];
            handle = entry->_64;
        }
        if (slot->_04->_clutDirty) {
            clutDirty = true;
        }
    }
    bool upload = false;
    bool isTarget = entry != NULL && entry->_14 == 2;
    if (isTarget && entry->_51) {
        upload = true;
    }
    if (_currentTex != texture || entry->_1C != unitID || clutDirty || upload) {
        if (upload) {
            entry->_51 = false;
            func_002603E0(entry->_48[0], (int)entry->_34->_pImage);
        }
        func_001C3C50(this, entry, unitID, slot, handle);
        entry->_1C = unitID;
        _currentTex = texture;
        result = func_0025F770(entry->_48, unitID, !_texPageEnable) != 0;
    }
    return result;
}

/* Binds frame buffer texture index to texture unit `unit` through func_0025F770 (an 8-byte
   local of which only the first word is set) and forgets the current texture. */
extern "C" bool func_001C3BE0(igPsx2VisualContext* context, int index, int unit) {
    Ps2VramBlock* blocks[2];
    new (blocks) Ps2VramBlock*[2]();
    blocks[0] = context->_frameBufferTexture[index];
    context->_currentTex = -1;
    return func_0025F770(blocks, unit, 1) != 0;
}

extern int D_003F3980[];
extern int D_003F3990[];
extern "C" void ig_ps2_gs_set_clamp(int wrapS, int wrapT, int minU, int minV, int maxU, int maxV, int colorComponent);
extern "C" void func_0025D250(int minFilter, int magFilter);

/* Binds texture entry state to unit unitID: clamp modes and filters when they changed, then the
   CLUT handle's GS block when slot is given (false when the CLUT could not be loaded). The
   untyped parameters cast to typed locals give the target's register order (typed
   parameters put entry and slot in s4/s3, the target has them in s2/s1, after handle and result). */
extern "C" bool func_001C3C50(igPsx2VisualContext* context, void* texture, int unitID, void* clut, int handle) {
    bool result = true;
    igPsx2TexEntry* entry = (igPsx2TexEntry*)texture;
    igPsx2ClutSlot* slot = (igPsx2ClutSlot*)clut;
    int stage = unitID > 1 ? unitID - 1 : 0;
    D_0047A9D0 = unitID;
    D_0047C420 = &D_0047A9E0[stage];
    if (context->_currentTextureClampU[unitID] != entry->_0C || context->_currentTextureClampV[unitID] != entry->_10) {
        context->_currentTextureClampU[unitID] = entry->_0C;
        context->_currentTextureClampV[unitID] = entry->_10;
        if (!context->_globalWrapState) {
            ig_ps2_gs_set_clamp(D_003F3980[entry->_0C], D_003F3980[entry->_10], entry->_54, entry->_58, entry->_5C, entry->_60, context->_bTextureColorComponent);
        }
    }
    if (!context->_textureStateFilter) {
        int filter = entry->_08 << 16 | entry->_04;
        if (context->_currentTextureFilter[unitID] != filter) {
            context->_currentTextureFilter[unitID] = filter;
            func_0025D250(D_003F3990[entry->_08], D_003F3990[entry->_04]);
        }
    }
    if (slot) {
        slot->_14 = 5;
        result = ig_psx2_visual_context_bind_clut(context, handle);
        if (result) {
            entry->_48[entry->_6C] = ig_ps2_clut_get_block(slot->_node);
            func_00260390(entry->_48[0], entry->_48[entry->_6C]);
        }
    }
    D_0047A9D0 = 0;
    D_0047C420 = D_0047A9E0;
    return result;
}

#ifdef NON_MATCHING
extern "C" void func_00260350(Ps2VramBlock* base, Ps2VramBlock* level);

static inline int texturePsm(igPsx2TexEntry* entry) {
    if (func_001A33F0((IG_GFX_TEXTURE_FORMAT)entry->_00)) {
        return D_003F3970[entry->_00 - 0x10000];
    }
    return D_003F3900[entry->_00];
}

/* Loads a texture entry's image into VRAM (p2LoadTexture in the entry's pixel format), then its
   mipmap levels. */
extern "C" void func_001C3E40(igPsx2VisualContext* context, igPsx2TexEntry* entry) {
    int level = 0;
    int psm = texturePsm(entry);
    entry->_48[level] = p2LoadTexture(entry->_34 ? (int)entry->_34->_pImage : 0, entry->_20, entry->_24, psm, 0);
    level++;
    int count = entry->_3C;
    if (count) {
        if (entry->_18 & 1) {
            int width = entry->_20;
            int height = entry->_24;
            igRef<igImage> source = entry->_34;
            for (int i = 0; i < count; i++) {
                igRef<igImage> image(igImage::instantiateFromPool(ig_visual_context_get_image_memory_pool(context)), igTakeOver);
                image->vfunc60(source);
                entry->_38[i] = image;
                psm = texturePsm(entry);
                entry->_48[level] = p2LoadTexture((int)image->_pImage, image->_px, image->_py, psm, 0);
                func_00260350(entry->_48[0], entry->_48[level]);
                level++;
                width >>= 1;
                height >>= 1;
                source = image;
                if (width <= 0) {
                    width = 1;
                }
                if (height <= 0) {
                    height = 1;
                }
            }
            entry->_18 &= ~1;
        } else {
            for (unsigned int i = 0; i < entry->_3C; i++) {
                psm = texturePsm(entry);
                entry->_48[level] = p2LoadTexture((int)entry->_38[i]->_pImage, entry->_38[i]->_px, entry->_38[i]->_py, psm, 0);
                func_00260350(entry->_48[0], entry->_48[level]);
                level++;
            }
        }
    }
    if (entry->_68 >= 0 || entry->_64 >= 0) {
        entry->_6C = level;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3E40);
#endif

/* Returns the bound texture's handle. */
int igPsx2VisualContext::getCurrentTex() {
    return _currentTex;
}

/* Unloads texture texId from VRAM: unbinds it, frees its CLUT block and its VRAM blocks (all mip
   levels). */
void igPsx2VisualContext::unloadTexture(int texId) {
    igPsx2TexEntry* entry = ((igPsx2TexList*)_pTexList)->at(texId);
    _currentTex = -1;
    if (entry->_68 >= 0) {
        if (entry->_34->_pClut) {
            func_001B40C0(this, entry->_68);
        }
        entry->_48[entry->_6C] = 0;
    } else if (entry->_64 >= 0) {
        func_001B40C0(this, entry->_64);
        entry->_48[entry->_6C] = 0;
    }
    if (entry->_14 == 3) {
        if (entry->_48[0]) {
            func_00260450(entry->_48[0]);
            if (entry->_4C) {
                func_00260450(entry->_4C);
            }
        }
    } else if (entry->_48) {
        for (int i = 0; i < 8; i++) {
            if (entry->_48[i]) {
                ig_ps2_packet_wait_sequence(2, func_0025EEE0(entry->_48[i]));
                ig_ps2_vram_block_free(entry->_48[i]);
                entry->_48[i] = 0;
            }
        }
    }
}

extern long long D_00472558; /* texture memory in use, bytes (freeTexture subtracts each entry's size) */
extern int D_003F3960[]; /* the factor for formats 0x10000-0x10003, after D_003F3930 */

/* Frees texture slot texture: slot 0x1FC first, its CLUT handle when the image's igPsx2Clut is
   unreferenced, its GS blocks for kind 3, its size from the in-use count, its references, then
   puts the slot on the free list. */
void igPsx2VisualContext::freeTexture(int texture) {
    igPsx2TexEntry* entry = ((igPsx2TexList*)_pTexList)->at(texture);
    unloadTexture(texture);
    if (entry->_68 >= 0) {
        igPsx2Clut* clut = (igPsx2Clut*)(igClut*)entry->_34->_pClut;
        if (clut != NULL && clut->_refCount == 0) {
            ig_psx2_visual_context_free_clut(this, entry->_68);
            clut->_id = -1;
        }
    }
    if (entry->_14 == 3 && entry->_48[0] != NULL) {
        ig_ps2_vram_block_free(entry->_48[0]);
        if (entry->_4C != NULL) {
            ig_ps2_vram_block_free(entry->_4C);
        }
    }
    if (entry->_00 < 0x10000) {
        int size = D_003F3930[entry->_00] * (entry->_20 * entry->_24);
        D_00472558 += -size;
    }
    if (entry->_00 >= 0x10000) {
        int size = (D_003F3960[entry->_00 - 0x10000] * (entry->_20 * entry->_24)) >> 1;
        D_00472558 += -size;
    }
    func_001C2930(entry);
    igPsx2TexList* list = (igPsx2TexList*)_pTexList;
    if (texture < list->_count && texture >= 0) {
        if (list->_freeCount >= list->_freeCapacity) {
            igMemoryPool* pool = func_0014F6B0(list);
            list->_freeCapacity += 8;
            list->_free = (unsigned short*)pool->reallocBlock(list->_free, list->_freeCapacity * 2);
        }
        list->_free[list->_freeCount] = texture;
        list->_freeCount++;
    }
}

/* Loads image into texture as its base level (slot 0x208, level 0); returns its success. */
bool igPsx2VisualContext::loadTexture(int texture, igImage* image) {
    return loadTexture(texture, image, 0);
}

/* Points a type 2 texture's image at caller pixels and marks it for upload. Returns 1, or 0 for
   another type or a texture with no VRAM. */
int igPsx2VisualContext::vfunc404(int texture, unsigned char* image) {
    igPsx2TexEntry* entry = ((igPsx2TexList*)_pTexList)->at(texture);
    if (entry->_14 != 2 || entry->_48 == 0) {
        return 0;
    }
    entry->_34->setImage(image, entry->_20 * entry->_24 * D_003F3930[entry->_00]);
    entry->_51 = true;
    return 1;
}

/* Loads image into texture slot texture at mip level (0 the base image, 1..6 the levels):
   converts a copy to the slot's format, resamples it to the slot's size (false for a size
   that is not a power of two), keeps the references, and gets a CLUT handle for a paletted
   image. */
bool igPsx2VisualContext::loadTexture(int texture, igImage* image, int level) {
    igPsx2TexEntry* entry = ((igPsx2TexList*)_pTexList)->at(texture);
    igRef<igImage> temp((igImage*)NULL);
    if ((unsigned int)level > 6) {
        return false;
    }
    if (entry->_48[0]) {
        unloadTexture(texture);
    }
    if (level == 0) {
        entry->_34 = image;
    }
    if ((int)entry->_20 < 0) {
        entry->_20 = image->_px;
    }
    if ((int)entry->_24 < 0) {
        entry->_24 = image->_py;
    }
    if (entry->_28 < 0) {
        entry->_28 = image->_pz;
    }
    if (image->_order != 0x66) {
        temp.instantiate(NULL, igTakeReference());
        temp->copy(image, true);
        temp->swapOrder();
    }
    bool resize;
    if (entry->_00 != image->_pfmt) {
        if (temp == NULL) {
            temp.instantiate(ig_visual_context_get_image_memory_pool(this));
            temp->copy(image, true);
        }
        if (image->_pfmt == 10) {
            func_001A0950(temp, 5, temp);
        }
        func_001A0950(temp, entry->_00, temp);
    }
    resize = false;
    if (level == 0) {
        if (entry->_20 != image->_px || entry->_24 != image->_py) {
            resize = true;
        }
    }
    if ((entry->_20 & (entry->_20 - 1)) || (entry->_24 & (entry->_24 - 1))) {
        return false;
    }
    if (resize) {
        if (temp == NULL) {
            temp.instantiate(ig_visual_context_get_image_memory_pool(this));
            temp->copy(image, true);
        }
        temp->resample(entry->_20, entry->_24, temp);
    }
    if (level != 0) {
        if (temp) {
            entry->_38[level - 1] = temp;
        } else {
            entry->_38[level - 1] = image;
        }
    } else {
        if (temp) {
            entry->_34 = temp;
        }
        entry->_30 = image;
    }
    entry->_84 = 0;
    igClut* clut = entry->_34->_pClut;
    if (clut) {
        igPsx2Clut* psx2Clut = (igPsx2Clut*)clut;
        if (psx2Clut->_id == -1) {
            unsigned int size = clut->_numEntries;
            int swizzle = 1;
            if (entry->_00 == 0x10001) {
                swizzle = 0;
            }
            entry->_68 = ig_psx2_visual_context_create_clut(this, size, swizzle);
            psx2Clut->_id = entry->_68;
        } else if (entry->_68 == -1) {
            entry->_68 = psx2Clut->_id;
        }
        if (entry->_68 == -1) {
            return false;
        }
        ig_psx2_visual_context_load_clut(this, entry->_68, clut);
    } else if (entry->_64 == -1) {
        entry->_68 = -1;
    }
    return true;
}

/* Returns texture's image (entry 0x30). */
igImage* igPsx2VisualContext::getTextureImage(int texture) {
    return ((igPsx2TexList*)_pTexList)->at(texture)->_30;
}

/* Returns 0. */
int igPsx2VisualContext::vfunc20C() {
    return 0;
}

/* Sets texture entry word 0x04 (read back by slot 0x220) and marks the entry's state changed. */
void igPsx2VisualContext::setTextureMinFilter(int texture, int on) {
    if (((igPsx2TexList*)_pTexList)->at(texture)->_04 == on) {
        D_00472098++;
    }
    ((igPsx2TexList*)_pTexList)->at(texture)->_04 = on;
    ((igPsx2TexList*)_pTexList)->at(texture)->_50 = true;
}

/* Sets texture entry word 0x08 (read back by slot 0x228) and marks the entry's state changed. */
void igPsx2VisualContext::setTextureMagFilter(int texture, int on) {
    if (((igPsx2TexList*)_pTexList)->at(texture)->_08 == on) {
        D_0047209C++;
    }
    ((igPsx2TexList*)_pTexList)->at(texture)->_08 = on;
    ((igPsx2TexList*)_pTexList)->at(texture)->_50 = true;
}

/* Returns texture entry word 0x04 (set by slot 0x21C). */
int igPsx2VisualContext::getTextureMinFilter(int texture) {
    return ((igPsx2TexList*)_pTexList)->at(texture)->_04;
}

/* Returns texture entry word 0x08 (set by slot 0x224). */
int igPsx2VisualContext::getTextureMagFilter(int texture) {
    return ((igPsx2TexList*)_pTexList)->at(texture)->_08;
}

/* Sets texture entry words 0x0C and 0x10 (read back by slot 0x218) and marks the entry's state
   changed. */
void igPsx2VisualContext::setTextureWrap(int texture, int wrapS, int wrapT) {
    if (((igPsx2TexList*)_pTexList)->at(texture)->_0C == wrapS) {
        D_004720A4++;
    }
    if (((igPsx2TexList*)_pTexList)->at(texture)->_10 == wrapT) {
        D_004720A8++;
    }
    ((igPsx2TexList*)_pTexList)->at(texture)->_0C = wrapS;
    ((igPsx2TexList*)_pTexList)->at(texture)->_10 = wrapT;
    ((igPsx2TexList*)_pTexList)->at(texture)->_50 = true;
}

/* Returns texture entry words 0x0C and 0x10 (set by slot 0x214). */
void igPsx2VisualContext::getTextureWrap(int texture, int* a, int* b) {
    *a = ((igPsx2TexList*)_pTexList)->at(texture)->_0C;
    *b = ((igPsx2TexList*)_pTexList)->at(texture)->_10;
}

/* Gives all 16 texture units function 1 and texture-coordinate source 0. */
extern "C" void func_001C4EF0(igPsx2VisualContext* context) {
    int i;
    for (i = 0; i < 16; i++) {
        context->_texStageFunc[i] = 1;
        context->_texCoordSource[i] = 0;
    }
}

/* Turns projective texturing on or off for a unit; for unit 0 it also sets PS2 state 0x1A. Units
   0 to 7 count unchanged sets. */
extern "C" void ig_psx2_visual_context_set_current_texture_projective_state(igVisualContext* visualContext, int unitID, bool projective) {
    igPsx2VisualContext* context = (igPsx2VisualContext*)visualContext;
    if (unitID < 8) {
        if (context->_currentTextureProjectiveState[unitID] == projective) {
            D_004720AC[unitID]++;
        }
    }
    context->_currentTextureProjectiveState[unitID] = projective;
    if (unitID == 0) {
        if (projective) {
            ig_ps2_state_enable(0x1A);
        } else {
            ig_ps2_state_disable(0x1A);
        }
    }
}

/* Returns whether projective texturing is on for a unit. */
extern "C" bool ig_psx2_visual_context_get_current_texture_projective_state(igVisualContext* visualContext, int unitID) {
    igPsx2VisualContext* context = (igPsx2VisualContext*)visualContext;
    return context->_currentTextureProjectiveState[unitID];
}

/* Sets the texture function of texture unit unitID. */
void igPsx2VisualContext::setTexStageFunc(int unitID, int function) {
    unitID = unitID < 15 ? unitID : 15;
    if (unitID < 8) {
        if (_texStageFunc[unitID] == function) {
            D_004720CC[unitID]++;
        }
    }
    _texStageFunc[unitID] = function;
    int stage = unitID > 1 ? unitID - 1 : 0;
    D_0047A9D0 = unitID;
    D_0047C420 = &D_0047A9E0[stage];
    ig_ps2_gs_set_tfx(D_003F39B0[function]);
    D_0047A9D0 = 0;
    D_0047C420 = D_0047A9E0;
}

/* Sets texture unit 0's function a and colour-component flag b (func_001C50B0). */
extern "C" void func_001C5090(igPsx2VisualContext* context, int a, bool b) {
    func_001C50B0(context, 0, a, b);
}

extern "C" void ig_ps2_gs_set_tfx_tcc(int mode, int flag);
extern "C" void func_001C50B0(igPsx2VisualContext* context, int unitID, int function, bool colorComponent) {
    unitID = unitID < 15 ? unitID : 15;
    if (unitID < 8) {
        if (context->_texStageFunc[unitID] == function) {
            D_004720CC[unitID]++;
        }
    }
    context->_texStageFunc[unitID] = function;
    int stage = unitID > 1 ? unitID - 1 : 0;
    D_0047A9D0 = unitID;
    D_0047C420 = &D_0047A9E0[stage];
    context->_bTextureColorComponent = colorComponent;
    ig_ps2_gs_set_tfx_tcc(D_003F39B0[function], colorComponent);
    D_0047A9D0 = 0;
    D_0047C420 = D_0047A9E0;
}

/* Returns the texture function of texture unit unitID. */
int igPsx2VisualContext::getTexStageFunc(int unitID) {
    unitID = unitID < 15 ? unitID : 15;
    return _texStageFunc[unitID];
}

/* Sets texture unit unitID's texture coordinate source and coordinate set. */
void igPsx2VisualContext::setTexCoordSource(int unitID, unsigned int mode, int texCoordIndex) {
    unitID = unitID < 15 ? unitID : 15;
    if (unitID < 8) {
        if (_texCoordSource[unitID] == mode) {
            D_004720EC[unitID]++;
        }
        if (_texCoordIndex[unitID] == texCoordIndex) {
            D_0047210C[unitID]++;
        }
    }
    _texCoordSource[unitID] = mode;
    _texCoordIndex[unitID] = texCoordIndex;
    int stage = unitID > 1 ? unitID - 1 : 0;
    D_0047A9D0 = unitID;
    D_0047C420 = &D_0047A9E0[stage];
    switch (mode) {
    case 0:
        ig_ps2_state_disable(10);
        break;
    case 2:
        ig_ps2_state_enable(10);
        func_0025BED0(1);
        break;
    case 1:
        ig_ps2_state_enable(10);
        func_0025BED0(0);
        break;
    case 3:
        ig_ps2_state_enable(10);
        func_0025BED0(3);
        break;
    case 5:
        ig_ps2_state_enable(10);
        func_0025BED0(2);
        break;
    }
    D_0047A9D0 = 0;
    D_0047C420 = D_0047A9E0;
}

/* Returns texture unit unitID's texture coordinate source and coordinate set. */
void igPsx2VisualContext::getTexCoordSource(int unitID, IG_GFX_TEXTURE_COORD_SOURCE* mode, int* texCoordIndex) {
    unitID = unitID < 15 ? unitID : 15;
    *mode = (IG_GFX_TEXTURE_COORD_SOURCE)_texCoordSource[unitID];
    *texCoordIndex = _texCoordIndex[unitID];
}

extern "C" int func_001C54C0(igPsx2VisualContext* context, int alphaBits, int intensityBits, int** data);

/* The CLUT handle for a palette-less format (made on first use), or -1 with only the flags set. */
extern "C" int func_001C5390(igPsx2VisualContext* context, int format, unsigned int* flags) {
    int result = -1;
    int* data = NULL;
    switch (format) {
    case 0:
        if (context->_iCLUT_I8 == -1) {
            context->_iCLUT_I8 = func_001C54C0(context, 0, 8, &data);
            context->_pCLUT_I8 = data;
        }
        result = context->_iCLUT_I8;
        *flags = 0x10000;
        break;
    case 1:
        if (context->_iCLUT_A8 == -1) {
            context->_iCLUT_A8 = func_001C54C0(context, 8, 0, &data);
            context->_pCLUT_A8 = data;
        }
        result = context->_iCLUT_A8;
        *flags = 0x10000;
        break;
    case 3:
    case 2:
        if (context->_iCLUT_IA16 == -1) {
            context->_iCLUT_IA16 = func_001C54C0(context, 4, 4, &data);
            context->_pCLUT_IA16 = data;
        }
        *flags = 0x10000;
        result = context->_iCLUT_IA16;
        break;
    case 9:
        *flags = 7;
        break;
    case 10:
        *flags = 8;
        break;
    }
    return result;
}

/* Creates a CLUT slot and returns its handle, with the CLUT data through the last argument; the
   context's own I8, A8 and IA16 CLUTs come from it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C54C0);

/* Empty on the PS2. */
void igPsx2VisualContext::vfunc1DC() {
}

/* Attaches the extension to its PS2 visual context and finds the context's _pDLists and
   _currentDListHandle meta fields by name. */
void igPsx2UserUCodeExt::attachToContext(igContext* context) {
    _context = (igPsx2VisualContext*)context;
    _pDLists = (igRawRefMetaField*)ig_meta_object_find_meta_field(_context->getMeta(), "_pDLists");
    _currentDListHandle = (igIntMetaField*)ig_meta_object_find_meta_field(_context->getMeta(), "_currentDListHandle");
}

/* Slot 0x50: returns igPsx2VisualContext's meta object. */
igMetaObject* igPsx2VisualContext::getMeta() {
    return _Meta;
}

/* Passes to igObject's slot 0x28. */
void igPsx2VertexArray1_1::construct() {
    igObject::construct();
}

/* Frees the vertex data: waits for the DMA packet sequence still using it (usage flag 4), then
   frees the buffers (func_001A7C10) and the _vdata table. */
void igPsx2VertexArray1_1::destruct() {
    if (_usageFlags & 4) {
        ig_ps2_packet_wait_sequence(1, _lSequence);
    }
    if (_vdata) {
        func_001A7C10(this);
        func_00160D80(this, _vdata);
        _vdata = NULL;
        _numVerts = 0;
    }
    func_001C5AC0(this);
    igObject::destruct();
}

/* Empty on the PS2. */
void igPsx2VertexArray1_1::vfuncDC() {
}

extern "C" int func_001A7940(igVertexArray1_1* array);

/* Configures the array once for count vertices of format: stores the format and usage flags,
   allocates the 19-entry _vdata table and the buffers (func_001A7940), and the blend lists when
   the format has blend weights. Returns the bytes allocated, 0 when already configured. */
int igPsx2VertexArray1_1::configure(unsigned int* format, int count, int access, igVisualContext* context) {
    if (_numVerts) {
        return 0;
    }
    _numVerts = count;
    int size = 0;
    _vertexFormat = *format;
    _vtype = 0;
    _usageFlags = access;
    _vdata = (void**)func_00160E30(this)->allocZeroed(0x13, 4);
    size += 0x13 * 4;
    size += func_001A7940(this);
    unsigned char units = (*format & 0xF0) >> 4;
    if (units > 0) {
        func_001C5980(this);
    }
    return size;
}

/* Creates a skinned vertex array's blend lists: the wait sequences and blended positions when it has blend units, the blended normals when the format has normals. */
extern "C" void func_001C5980(igPsx2VertexArray1_1* array) {
    unsigned int* format = array->getVertexFormat();
    unsigned char units = (*format & 0xF0) >> 4;
    if (units > 0) {
        array->_pWaitSeqList.instantiate(func_00160E30(array));
        array->_pBlendedVertsList.instantiate(func_00160E30(array));
        if (*format & 2) {
            array->_pBlendedNormsList.instantiate(func_00160E30(array));
        }
    }
}

/* Frees a skinned vertex array's blend lists: drops the wait sequences, frees each blended position and normal block, then drops both lists. */
extern "C" void func_001C5AC0(igPsx2VertexArray1_1* array) {
    array->_pWaitSeqList = NULL;
    if (array->_pBlendedVertsList) {
        for (int i = 0; i < array->_pBlendedVertsList->_count; i++) {
            ig_free_block(((void**)array->_pBlendedVertsList->_data)[i]);
        }
    }
    if (array->_pBlendedNormsList) {
        for (int i = 0; i < array->_pBlendedNormsList->_count; i++) {
            ig_free_block(((void**)array->_pBlendedNormsList->_data)[i]);
        }
    }
    array->_pBlendedVertsList = NULL;
    array->_pBlendedNormsList = NULL;
}

/* Sets position index. */
void igPsx2VertexArray1_1::setPosition(int index, const igVec3f* value) {
    igVec3f* entry = &((igVec3f*)_vdata[0])[index];
    entry->x = value->x;
    entry->y = value->y;
    entry->z = value->z;
}

/* Copies position index out. */
void igPsx2VertexArray1_1::getPosition(int index, igVec3f* value) {
    igVec3f* entry = &((igVec3f*)_vdata[0])[index];
    value->x = entry->x;
    value->y = entry->y;
    value->z = entry->z;
}

/* Returns a pointer to position index. */
igVec3f* igPsx2VertexArray1_1::getPositionPointer(int index) {
    return &((igVec3f*)_vdata[0])[index];
}

/* Sets normal index. */
void igPsx2VertexArray1_1::setNormal(int index, const igVec3f* value) {
    igVec3f* out = &((igVec3f*)_vdata[1])[index];
    out->x = value->x;
    out->y = value->y;
    out->z = value->z;
}

/* Copies normal index out. */
void igPsx2VertexArray1_1::getNormal(int index, igVec3f* value) {
    igVec3f* in = &((igVec3f*)_vdata[1])[index];
    value->x = in->x;
    value->y = in->y;
    value->z = in->z;
}

/* Returns a pointer to normal index. */
igVec3f* igPsx2VertexArray1_1::getNormalPointer(int index) {
    return &((igVec3f*)_vdata[1])[index];
}

/* Sets colour index from a packed colour, alpha halved for the GS. */
void igPsx2VertexArray1_1::setColor(int index, unsigned int color) {
    ((unsigned int*)_vdata[2])[index] = (color & 0xFFFFFF) | (((color >> 1) & 0x7F000000) + (color & 0x1000000));
}

/* Sets colour index from a float colour, packed with alpha on the GS's 0-0x80 scale. */
void igPsx2VertexArray1_1::setColor(int index, const igVec4f* color) {
    float scale = 128.0f;
    float b;
    float g;
    float a;
    float r;
    r = color->x;
    g = color->y;
    b = color->z;
    a = color->w;
    if (a > 1.0f) {
        scale = 127.9f;
    }
    unsigned int alpha = (unsigned int)(scale * a);
    unsigned int blue = (unsigned int)(255.0f * b);
    unsigned int green = (unsigned int)(255.0f * g);
    unsigned int red = (unsigned int)(255.0f * r);
    ((unsigned int*)_vdata[2])[index] = (alpha << 24) | (blue << 16) | (green << 8) | red;
}

/* Returns colour index packed, alpha doubled back to 0-0xFF. */
unsigned int igPsx2VertexArray1_1::getColor(int index) {
    unsigned int color = ((unsigned int*)_vdata[2])[index];
    unsigned int high = (color & 0x80000000) >> 7;
    return (color & 0xFFFFFF) | (high + (((color & 0xFF000000) - high) << 1));
}

/* Returns colour index as floats, alpha read on the GS scale. */
void igPsx2VertexArray1_1::getColor(int index, igVec4f* color) {
    unsigned int packed = ((unsigned int*)_vdata[2])[index];
    float scale = ((packed >> 24) > 128) ? 0.007843138f : 0.0078125f;
    color->w = (float)((packed >> 24) & 0xFF) * scale;
    color->z = 0.003921568f * (float)((packed >> 16) & 0xFF);
    color->y = 0.003921568f * (float)((packed >> 8) & 0xFF);
    color->x = 0.003921568f * (float)(packed & 0xFF);
}

/* Sets texture coordinate index of set unit (_vdata[11 + unit]). */
void igPsx2VertexArray1_1::setTextureCoord(int unit, int index, const igVec2f* value) {
    int slot = unit + 11;
    igVec2f* entry = &((igVec2f*)_vdata[slot])[index];
    entry->x = value->x;
    entry->y = value->y;
}

/* Copies texture coordinate index of set unit out. */
void igPsx2VertexArray1_1::getTextureCoord(int unit, int index, igVec2f* value) {
    getVertexFormat();
    getVertexFormat();
    int slot = unit + 11;
    igVec2f* entry = &((igVec2f*)_vdata[slot])[index];
    value->x = entry->x;
    value->y = entry->y;
}

/* Returns a pointer to texture coordinate index of set unit. */
igVec2f* igPsx2VertexArray1_1::getTextureCoordPointer(int unit, int index) {
    int slot = unit + 11;
    return &((igVec2f*)_vdata[slot])[index];
}

/* Slot 0x64 (lock): fills lock from the array's format and waits for the PS2 packet sequence the
   array was last drawn with (ig_ps2_packet_wait_sequence). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", lock__20igPsx2VertexArray1_1FP17igVertexArrayLocki);

/* Takes a vertex array lock (like slot 0x64); empty on the PS2. */
void igPsx2VertexArray1_1::unlock(igVertexArrayLock* lock, int arg) {
}

/* Waits for the DMA packet sequence still using the data (usage flag 4), frees the blend lists
   and doubles the colours' alpha back to 0-0xFF. */
void igPsx2VertexArray1_1::convertToWriteProxy(igMetaObject* meta) {
    if (_usageFlags & 4) {
        ig_ps2_packet_wait_sequence(1, _lSequence);
    }
    func_001C5AC0(this);
    if (_vertexFormat & 4) {
        unsigned int i;
        unsigned int* colour = (unsigned int*)_vdata[2];
        for (i = 0; i < _numVerts; i++) {
            unsigned int c = *colour;
            unsigned int high = (c & 0x80000000) >> 7;
            *colour = (c & 0xFFFFFF) | (high + (((c & 0xFF000000) - high) << 1));
            colour++;
        }
    }
}

/* Runs the base slot 0x4C for igVertexArray's meta, makes the blend lists again and halves the
   colours' alpha for the GS: the reverse of slot 0x48. */
void igPsx2VertexArray1_1::convertFromAbstractProxy(igMetaObject* meta) {
    func_001A74B0(this);
    if (igVertexArray::_Meta == meta) {
        igVertexArray1_1::convertFromAbstractProxy(meta);
    }
    func_001C5980(this);
    if (_vertexFormat & 4) {
        unsigned int i;
        unsigned int* colors = (unsigned int*)_vdata[2];
        for (i = 0; i < _numVerts; i++) {
            unsigned int color = *colors;
            *colors++ = (color & 0xFFFFFF) | (((color >> 1) & 0x7F000000) + (color & 0x1000000));
        }
    }
}

/* Binds vertex array 2 array to stream index, unbinding the plain vertex array. */
void igPsx2VisualContext::setVertexArray2(igVertexArray2* array, int index) {
    _vertexArray2[index] = array;
    if (array) {
        setVertexArray(NULL);
    }
}

extern "C" void func_00241A10(int i, int lo, int mant, int exp);
/* True when object is exactly of class meta (the meta first, as the target loads it). */
static inline bool isMeta(igObject* object, igMetaObject* meta) {
    return meta == object->getMeta();
}
/* The position, normal, colour and first-unit texture coordinate arrays of a vertex list for the
   PS2 layer, with the fixed-point format of integer lists (moved to vertex `first` unless an
   index array is bound); true when an integer list was found. */
extern "C" bool func_001C6610(igPsx2VisualContext* context, igVertexDataList* list, int first, char** positions, char** normals, char** colors, char** coords) {
    bool result = false;
    igVertexData* vdata;
    vdata = func_001A8850(list, IG_VERTEX_COMPONENT_POSITION, 0);
    igDataList* data = vdata->_data;
    igVec3fList* vectors;
    if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
        vectors = (igVec3fList*)data;
    } else {
        vectors = NULL;
    }
    if (vectors) {
        *positions = (char*)vectors->_data;
        func_00241A10(0, 0, 0, 0);
    } else {
        data = vdata->_data;
        if (isMeta(data, igCharList::_Meta)) {
            func_00241A10(0, 1, 7 - vdata->_componentFraction, vdata->_componentFraction);
            result = true;
            *positions = (char*)data->_data;
        } else if (isMeta(data, igUnsignedCharList::_Meta)) {
            func_00241A10(0, 0, 8 - vdata->_componentFraction, vdata->_componentFraction);
            result = true;
            *positions = (char*)data->_data;
        } else if (isMeta(data, igShortList::_Meta)) {
            func_00241A10(0, 1, 15 - vdata->_componentFraction, vdata->_componentFraction);
            result = true;
            *positions = (char*)data->_data;
        } else if (isMeta(data, igUnsignedShortList::_Meta)) {
            func_00241A10(0, 0, 16 - vdata->_componentFraction, vdata->_componentFraction);
            result = true;
            *positions = (char*)data->_data;
        }
    }
    vdata = func_001A8850(list, IG_VERTEX_COMPONENT_NORMAL, 0);
    if (vdata) {
        data = vdata->_data;
        if (data && ig_object_is_of_type(data, igVec3fList::_Meta)) {
            vectors = (igVec3fList*)data;
        } else {
            vectors = NULL;
        }
        if (vectors) {
            *normals = (char*)vectors->_data;
            func_00241A10(1, 0, 0, 0);
        } else {
            data = vdata->_data;
            if (isMeta(data, igCharList::_Meta)) {
                func_00241A10(1, 1, 7 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *normals = (char*)data->_data;
            } else if (isMeta(data, igUnsignedCharList::_Meta)) {
                func_00241A10(1, 0, 8 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *normals = (char*)data->_data;
            } else if (isMeta(data, igShortList::_Meta)) {
                func_00241A10(1, 1, 15 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *normals = (char*)data->_data;
            } else if (isMeta(data, igUnsignedShortList::_Meta)) {
                func_00241A10(1, 0, 16 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *normals = (char*)data->_data;
            }
        }
    } else {
        *normals = NULL;
    }
    vdata = func_001A8850(list, IG_VERTEX_COMPONENT_COLOR, 0);
    if (vdata) {
        if (isMeta(vdata->_data, igUnsignedIntList::_Meta)) {
            *colors = (char*)vdata->_data->_data;
        } else if (isMeta(vdata->_data, igVec4ucList::_Meta)) {
            *colors = (char*)vdata->_data->_data;
        }
    } else {
        *colors = NULL;
    }
    vdata = func_001A8850(list, IG_VERTEX_COMPONENT_TEXCOORD, context->_texCoordIndex[0]);
    if (vdata) {
        data = vdata->_data;
        igVec2fList* floats;
        if (data && ig_object_is_of_type(data, igVec2fList::_Meta)) {
            floats = (igVec2fList*)data;
        } else {
            floats = NULL;
        }
        if (floats) {
            *coords = (char*)floats->_data;
            func_00241A10(2, 0, 0, 0);
        } else {
            data = vdata->_data;
            if (isMeta(data, igCharList::_Meta)) {
                func_00241A10(2, 1, 7 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *coords = (char*)data->_data;
            } else if (isMeta(data, igUnsignedCharList::_Meta)) {
                func_00241A10(2, 0, 8 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *coords = (char*)data->_data;
            } else if (isMeta(data, igShortList::_Meta)) {
                func_00241A10(2, 1, 15 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *coords = (char*)data->_data;
            } else if (isMeta(data, igUnsignedShortList::_Meta)) {
                func_00241A10(2, 0, 16 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *coords = (char*)data->_data;
            }
        }
    } else {
        *coords = NULL;
    }
    if (!context->_pIndexArray) {
        *positions += first * 12;
        if (*normals) {
            *normals += first * 12;
        }
        if (*colors) {
            *colors += first * 4;
        }
        if (*coords) {
            *coords += first * 8;
        }
    }
    return result;
}

extern "C" void func_00241A10(int i, int lo, int mant, int exp);

/* Point sprites: the size and first texture coordinate arrays of a vertex list for the PS2
   layer, with the fixed-point format of integer lists; true when the sizes are signed bytes. */
extern "C" bool func_001C6C60(igPsx2VisualContext* context, igVertexDataList* list, int first, char** sizes, char** coords) {
    bool result = false;
    igVertexData* vdata = func_001A8850(list, IG_VERTEX_COMPONENT_SIZE, 0);
    if (vdata) {
        if (igFloatList::_Meta == vdata->_data->getMeta()) {
            *sizes = (char*)vdata->_data->_data;
            func_00241A10(4, 0, 0, 0);
        } else if (igVec2fList::_Meta == vdata->_data->getMeta()) {
            *sizes = (char*)vdata->_data->_data;
            func_00241A10(4, 0, 0, 0);
        } else {
            igDataList* data = vdata->_data;
            if (igCharList::_Meta == data->getMeta()) {
                func_00241A10(4, 1, 7 - vdata->_componentFraction, vdata->_componentFraction);
                result = true;
                *sizes = (char*)data->_data;
            } else if (igUnsignedCharList::_Meta == data->getMeta()) {
                func_00241A10(4, 0, 8 - vdata->_componentFraction, vdata->_componentFraction);
                *sizes = (char*)data->_data;
            } else if (igShortList::_Meta == data->getMeta()) {
                func_00241A10(4, 1, 15 - vdata->_componentFraction, vdata->_componentFraction);
                *sizes = (char*)data->_data;
            } else if (igUnsignedShortList::_Meta == data->getMeta()) {
                func_00241A10(4, 0, 16 - vdata->_componentFraction, vdata->_componentFraction);
                *sizes = (char*)data->_data;
            }
        }
    } else {
        *sizes = NULL;
    }
    igVertexData* coordData = func_001A8850(list, IG_VERTEX_COMPONENT_TEXCOORD, 1);
    if (coordData) {
        igDataList* data = coordData->_data;
        igVec2fList* floats;
        if (data && ig_object_is_of_type(data, igVec2fList::_Meta)) {
            floats = (igVec2fList*)data;
        } else {
            floats = NULL;
        }
        if (floats) {
            *coords = (char*)floats->_data;
        } else {
            data = coordData->_data;
            if (igCharList::_Meta == data->getMeta()) {
                func_00241A10(2, 1, 7 - coordData->_componentFraction, coordData->_componentFraction);
                *coords = (char*)data->_data;
            } else if (igUnsignedCharList::_Meta == data->getMeta()) {
                func_00241A10(2, 0, 8 - coordData->_componentFraction, coordData->_componentFraction);
                *coords = (char*)data->_data;
            } else if (igShortList::_Meta == data->getMeta()) {
                func_00241A10(2, 1, 15 - coordData->_componentFraction, coordData->_componentFraction);
                *coords = (char*)data->_data;
            } else if (igUnsignedShortList::_Meta == data->getMeta()) {
                func_00241A10(2, 0, 16 - coordData->_componentFraction, coordData->_componentFraction);
                *coords = (char*)data->_data;
            }
        }
    } else {
        *coords = NULL;
    }
    if (!context->_pIndexArray) {
        if (*sizes) {
            *sizes += first * 4;
        }
        if (*coords) {
            *coords += first * 8;
        }
    }
    return result;
}

/* Multi-pass texturing: for each pass after the first, hands the PS2 layer the texture
   coordinates of the pass's unit (from `first` unless an index array is bound), with the
   fixed-point format of integer coordinate lists. */
extern "C" void func_001C7050(igPsx2VisualContext* context, igVertexDataList* list, int first) {
    if (context->_bMultiPassNum > 1 && context->_pixelPipelineMode == 3) {
        for (int i = 1; i < context->_bMultiPassNum; i++) {
            igVertexData* vdata = func_001A8850(list, IG_VERTEX_COMPONENT_TEXCOORD, context->_texCoordIndex[i]);
            char* coords = NULL;
            if (vdata) {
                igDataList* data = vdata->_data;
                igVec2fList* floats;
                if (data && ig_object_is_of_type(data, igVec2fList::_Meta)) {
                    floats = (igVec2fList*)data;
                } else {
                    floats = NULL;
                }
                if (floats) {
                    coords = (char*)floats->_data;
                } else {
                    data = vdata->_data;
                    if (igCharList::_Meta == data->getMeta()) {
                        func_00241A10(2, 1, 7 - vdata->_componentFraction, vdata->_componentFraction);
                        coords = (char*)data->_data;
                    } else if (igUnsignedCharList::_Meta == data->getMeta()) {
                        func_00241A10(2, 0, 8 - vdata->_componentFraction, vdata->_componentFraction);
                        coords = (char*)data->_data;
                    } else if (igShortList::_Meta == data->getMeta()) {
                        func_00241A10(2, 1, 15 - vdata->_componentFraction, vdata->_componentFraction);
                        coords = (char*)data->_data;
                    } else if (igUnsignedShortList::_Meta == data->getMeta()) {
                        func_00241A10(2, 0, 16 - vdata->_componentFraction, vdata->_componentFraction);
                        coords = (char*)data->_data;
                    }
                }
                if (!context->_pIndexArray) {
                    coords += first * 8;
                }
            }
            func_00246FF0(i, coords);
        }
    }
}

/* Draws count primitives of type prim from a vertex data list through the PS2 layer's draw
   functions, indexed when an index array is bound, sprites with their texture coordinates; the
   stream counterpart of slot 0x110. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7260);

#ifdef NON_MATCHING
extern "C" int func_001BFC20(igPsx2VisualContext* context, igPsx2VertexStream* stream, bool* flag);
extern "C" void func_001C7260(igPsx2VisualContext* context, igVertexDataList* list, int prim, int count, int offset, int lengthIndex, bool flag);
extern "C" void func_001C8C30(igPsx2VisualContext* context, igPsx2VertexStream* stream, int count);
/* Draws prim from the context's first vertex array: replays the stream's render list when it is
   still valid, else rebuilds it (func_001C7260). */
extern "C" void func_001C7750(igPsx2VisualContext* context, int prim, int count, int offset, int lengthIndex) {
    igRef<igVertexArray2> array = context->_vertexArray2[0];
    if (!array->_vertexStream || !array->_vertexStream->_isConfigured) {
        array->configure(prim, context->_pIndexArray, context->_pStripLengthArray, context);
    }
    igPsx2VertexStream* stream = (igPsx2VertexStream*)(igVertexStream*)array->_vertexStream;
    bool cached = stream->_renderListHandle != 0;
    bool flag = false;
    int state = func_001BFC20(context, stream, &flag);
    switch (prim) {
    case 0x1000:
    case 0:
        break;
    case 1:
        count = count * 2;
        break;
    case 2:
        count = count + 1;
        break;
    case 3:
        count = count * 3;
        break;
    case 4:
    case 5:
        count = count + 2;
        break;
    case 0x2000:
    case 0x2002:
    case 0x2001:
        break;
    default:
        count = 0;
        break;
    }
    bool sync = stream->_accessMode == IG_VERTEX_ACCESS_READ_WRITE || stream->_accessMode == IG_VERTEX_ACCESS_READ;
    if (state == 3 || state == 1 || (cached && (offset || lengthIndex || count != stream->_vertexCountCompiled))) {
        if (state == 1) {
            func_001C8C30(context, stream, count);
            sync = true;
        }
        cached = false;
    }
    if (cached) {
        func_002446B0((short*)stream->_renderListHandle);
    } else {
        func_001C7260(context, stream->_vertexDataList, prim, count, offset, lengthIndex, flag);
    }
    if (sync) {
        stream->_syncSequence = func_00246520();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7750);
#endif

/* Configures the array for drawing: creates its vertex stream on first use and, when the stream
   is not configured yet, collects the vertex data into a new list (func_001A8A10), binds the
   array in the context and builds the stream from the list (stream slot 0x60). Returns 1 when
   the stream was already configured. */
int igPsx2VertexArray2::configure(int prim, igIndexArray* indices, igPrimLengthArray* primLengths, igVisualContext* context) {
    if (_vertexStream == NULL) {
        igRef<igVertexStream> created(igVertexStream::instantiateFromPool(func_00160E30(this)), igTakeOver);
        _vertexStream = created;
    }
    igVertexStream* stream = _vertexStream;
    if (stream->_isConfigured) {
        return 1;
    }
    igRef<igVertexDataList> list(igVertexDataList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    func_001A8A10(this, list);
    stream->_primitive = (IG_GFX_DRAW)prim;
    context->setVertexArray2(this, 0);
    int result = stream->configure(list, indices, primLengths, context);
    return result;
}

/* Releases the vertex stream's PS2 data (slot 0x58). */
void igPsx2VertexArray2::destruct() {
    unconfigure();
}

/* Releases the vertex stream's render list and buffers (the stream's slot 0x64) when there is a
   stream. */
void igPsx2VertexArray2::unconfigure() {
    if (_vertexStream) {
        _vertexStream->unconfigure();
    }
}

extern const char D_004369A8[]; /* "DMABuffer_PS2" */
extern const char D_00433F78[]; /* "_dmaBuffer" */
/* Registers the IGB alignment name DMABuffer_PS2 (16 bytes) and gives it to igPsx2VertexStream's
   _dmaBuffer field as its alignment type. */
extern "C" void func_001C7C60() {
    func_001681D0(D_00470910, D_004369A8, 0x10);
    igMetaField* field = ig_meta_object_find_meta_field(igPsx2VertexStream::_Meta, D_00433F78);
    igMemoryRefMetaField* memoryField;
    if (field && ig_object_is_of_type(field, igMemoryRefMetaField::_Meta)) {
        memoryField = (igMemoryRefMetaField*)field;
    } else {
        memoryField = NULL;
    }
    func_0015B730(memoryField, D_004369A8);
}

/* Before saving: copies a configured stream's render list into a new 16-aligned DMA buffer (for
   write or write-once access) and keeps the buffer's header. */
void igPsx2VertexStream::writeFilePreProcess() {
    if (_isConfigured && _renderListHandle) {
        if ((_accessMode == 3 || _accessMode == 2) && !_dmaBuffer) {
            _dmaBuffer = (unsigned char*)ig_malloc_aligned(func_00244D50(_renderListHandle), 0x10);
            func_00244DA0(_renderListHandle, _dmaBuffer);
            _dmaBufferStruct = func_00244E30(_renderListHandle);
        }
    }
}

/* After loading: rebuilds the render list from the saved DMA buffer and its header and marks the
   stream configured. */
void igPsx2VertexStream::readFilePostProcess() {
    igObject::readFilePostProcess();
    if (_dmaBuffer && _dmaBufferStruct) {
        _isConfigured = true;
        _renderListHandle = func_00244E80(_dmaBuffer, _dmaBufferStruct);
        _stream = func_00244D90(_renderListHandle);
    }
}

/* igPsx2VertexStream's slot 0x60: builds the stream from a vertex data list (colour alphas
   converted for the GS by func_001C8420, extra vertex data added where needed), then records the
   draw into a render list (func_002441D0, func_001C7260, func_00244350) and keeps the list's
   stream. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7DE0);

/* Returns the pixel pipeline mode. */
IG_GFX_PIXEL_PIPELINE_MODE igPsx2VisualContext::getPixelPipelineMode() {
    return _pixelPipelineMode;
}

#ifdef NON_MATCHING
/* Converts the alpha byte of each colour in src into dst for a GS range: 0x80 halves it with
   rounding, 0xFF doubles it. The caller passes both lists by value (addRef, release
   after). */
extern "C" void func_001C8420(igRef<igUnsignedIntList> src, igRef<igUnsignedIntList> dst, int range) {
    for (unsigned int i = 0; i < src->getCount(); i++) {
        unsigned int c = ((unsigned int*)src->_data)[i];
        if (range == 0x80) {
            c = (c & 0xFFFFFF) | (((c >> 1) & 0x7F000000) + (c & 0x1000000));
        } else if (range == 0xFF) {
            unsigned int high = (c & 0x80000000) >> 7;
            c = (c & 0xFFFFFF) | (high + (((c & 0xFF000000) - high) << 1));
        }
        if (dst->getCount() != 0 && (int)i >= 0 && (int)i < dst->getCount()) {
            ((unsigned int*)dst->_data)[i] = c;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C8420);
#endif

extern "C" void func_001C86C0(igPsx2VertexStream* stream);

/* Opens the stream for access: waits for the GS to finish with it when it is read-write, then,
   unless the access is write-only, points access at the data of the requested component from its
   first element (data, stride, count) and marks it ready. */
void igPsx2VertexStream::vfunc58(igVertexStreamAccess* access) {
    if (_accessMode == IG_VERTEX_ACCESS_READ_WRITE) {
        func_001C86C0(this);
    }
    if (!(_accessMode == IG_VERTEX_ACCESS_WRITE || _accessMode == IG_VERTEX_ACCESS_WRITE_ONCE)) {
        igRef<igVertexData> vdata(func_001A8850(_vertexDataList, access->_componentType, access->_componentIndex));
        int elementSize;
        unsigned int size = vdata->_componentSize;
        elementSize = vdata->_data->getElementSize();
        int stride = elementSize * size;
        access->_data = vdata->_data->_data + access->_first * stride;
        access->_stride = stride;
        access->_count = vdata->_data->_count - access->_first;
    }
    access->_ready = 1;
}

/* Releases the stream's PS2 data: frees the render list (or waits for its last draw), the DMA
   buffer and its header, then runs igVertexStream's slot 0x64. */
void igPsx2VertexStream::unconfigure() {
    if (_isConfigured && getStream()) {
        func_00244D00(_renderListHandle);
    } else if (_syncSequence) {
        func_001C86C0(this);
    }
    _stream = NULL;
    _renderListHandle = 0;
    if (_dmaBuffer) {
        ig_free_block(_dmaBuffer);
        _dmaBuffer = NULL;
    }
    if (_dmaBufferStruct) {
        ig_free_block(_dmaBufferStruct);
        _dmaBufferStruct = NULL;
    }
    igVertexStream::unconfigure();
}

void* igVertexStream::getStream() {
    return _stream;
}

/* Waits until the PS2 packet sequence the stream was last drawn with is done. */
extern "C" void func_001C86C0(igPsx2VertexStream* stream) {
    ig_ps2_packet_wait_sequence(1, stream->_syncSequence);
}

/* Sets the blend matrices, marks their inverse transposes for rebuilding, and loads the matrices
   into the PS2 layer. */
void igPsx2VisualContext::setBlendMatrices(unsigned int count, igMatrix44f* matrices) {
    _blendMatricesCount = count;
    _blendMatrices = matrices;
    _inverseTransposeNeedValidation = true;
    _blendIndex++;
    func_0023FE00(_blendMatrices, _blendMatricesCount);
}

/* Recomputes the inverse transposes of the blend matrices (for normals), growing their array
   when there are more matrices than before. */
extern "C" void func_001C8700(igPsx2VisualContext* context) {
    if (context->_blendMatrices != NULL) {
        if (context->_inverseTransposeCount < context->_blendMatricesCount) {
            if (context->_inverseTranspose != NULL) {
                func_00160D80(context, context->_inverseTranspose);
                context->_inverseTranspose = NULL;
            }
            context->_inverseTranspose = (igMatrix44f*)ig_visual_context_get_driver_data_memory_pool(context)->alloc(context->_blendMatricesCount * sizeof(igMatrix44f), 0x10);
            context->_inverseTransposeCount = context->_blendMatricesCount;
        }
        for (unsigned int i = 0; i < context->_blendMatricesCount; i++) {
            igMatrix44f* inverse = context->_inverseTranspose + i;
            ig_matrix44f_invert(inverse, (igMatrix44f*)context->_blendMatrices + i);
            igVec3f zero;
            zero.set(0.0f, 0.0f, 0.0f);
            ig_matrix44f_set_translation(inverse, &zero);
            ig_matrix44f_transpose(inverse);
        }
    }
    context->_inverseTransposeNeedValidation = false;
}

/* Returns in verts and norms the array's skinned positions and normals for the blend matrices of
   blendIndex. With the same blendIndex as last time it returns the last buffers; otherwise it
   takes a buffer pair whose packet sequence the GS is done with (freeing other done pairs) or
   allocates a new pair, then blends the positions, and the normals with normalMatrices, through
   the PS2 layer (func_0023F750, func_0023FCC0). */
#ifdef NON_MATCHING
extern "C" void func_001C8800(igPsx2VertexArray1_1* array, unsigned int blendIndex, void* matrices, void* normalMatrices, void** verts, void** norms, int matrixCount) {
    int i;
    int found;
    int count;
    unsigned int* format;
    long sequence;
    *verts = 0;
    *norms = 0;
    format = array->getVertexFormat();
    if (blendIndex == array->_blendIndex) {
        *verts = ((void**)array->_pBlendedVertsList->_data)[array->_lastArrayUsed];
        if (*format & 2) {
            *norms = ((void**)array->_pBlendedNormsList->_data)[array->_lastArrayUsed];
        }
        return;
    }
    array->_blendIndex = blendIndex;
    i = 0;
    count = array->_pWaitSeqList->getCount();
    found = -1;
    for (; i < count; i++) {
        sequence = ((long*)array->_pWaitSeqList->_data)[i];
        if (found > -1 && func_002466C0(1, sequence) > 0) {
            func_0013A690(array->_pWaitSeqList, i, 8);
            ig_free_block(((void**)array->_pBlendedVertsList->_data)[i]);
            func_0013AA20(array->_pBlendedVertsList, i);
            if (*format & 2) {
                ig_free_block(((void**)array->_pBlendedNormsList->_data)[i]);
                func_0013AA20(array->_pBlendedNormsList, i);
            }
            i--;
            count--;
        } else if (func_002466C0(1, sequence) > 0) {
            *verts = ((void**)array->_pBlendedVertsList->_data)[i];
            found = i;
            if (*format & 2) {
                *norms = ((void**)array->_pBlendedNormsList->_data)[i];
            }
        }
    }
    if (found < 0) {
        igPsx2LongList* seqList = array->_pWaitSeqList;
        found = seqList->getCount();
        if (found < seqList->getCapacity()) {
            seqList->_count++;
        } else {
            func_0013A480(seqList, found + 1, 8);
        }
        ((long*)seqList->_data)[found] = D_003F39C0;
        *verts = func_00160E30(array)->allocDefault(array->_numVerts * sizeof(igVec3f));
        igPointerList* list = array->_pBlendedVertsList;
        int index = list->getCount();
        if (index < list->getCapacity()) {
            list->_count++;
        } else {
            func_0013A480(list, index + 1, 4);
        }
        ((void**)list->_data)[index] = *verts;
        if (*format & 2) {
            *norms = func_00160E30(array)->allocDefault(array->_numVerts * sizeof(igVec3f));
            igPointerList* normList = array->_pBlendedNormsList;
            int normIndex = normList->getCount();
            if (normIndex < normList->getCapacity()) {
                normList->_count++;
            } else {
                func_0013A480(normList, normIndex + 1, 4);
            }
            ((void**)normList->_data)[normIndex] = *norms;
        }
    }
    array->_lastArrayUsed = found;
    void* positions = array->_vdata[0] ? array->_vdata[0] : 0;
    void* normals = array->_vdata[1] ? array->_vdata[1] : 0;
    float* weights = array->_blendWeights;
    if (array->_blendIndices) {
        func_0023F750(positions, matrices, weights, array->_blendIndices, (unsigned char)((*format & 0xF0) >> 4));
        func_0023FCC0(array->_numVerts, (unsigned char)((*format & 0xF0) >> 4), *verts, matrixCount);
        if ((*format & 2) && normalMatrices) {
            func_0023F750(normals, normalMatrices, weights, array->_blendIndices, (unsigned char)((*format & 0xF0) >> 4));
            func_0023FCC0(array->_numVerts, 1, *norms, matrixCount);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C8800);
#endif

/* Skins a vertex stream on the CPU: adds a blended copy of the positions (user ID 0x7734, drawn
   as set 0, while the original moves to set index 0x7734) and, when lighting is on or unit 0
   takes texture coordinates from source 2, of the normals, waits for the stream's last draw,
   then blends them with the context's blend matrices (func_001C9140). */
extern "C" void func_001C8C30(igPsx2VisualContext* context, igPsx2VertexStream* stream, int count) {
    igVertexDataList* list = stream->_vertexDataList;
    igVertexData* normals = NULL;
    igRef<igVertexData> blendedPositions = NULL;
    igRef<igVertexData> normalData = NULL;
    igVertexData* weights = func_001A8850(list, (IG_VERTEX_COMPONENT_TYPE)5, 0);
    igVertexData* indices = func_001A8850(list, (IG_VERTEX_COMPONENT_TYPE)6, 0);
    if (context->_bLightingEnabled || context->_texCoordSource[0] == 2) {
        if (context->_inverseTransposeNeedValidation) {
            func_001C8700(context);
        }
        normalData = func_001A88C0(list, (IG_VERTEX_COMPONENT_TYPE)3, 0, 0x7734);
        if (!normalData) {
            igRef<igVec3fList> data(igVec3fList::instantiateFromPool(NULL), igTakeReference());
            data->setCount(count, sizeof(igVec3f));
            normalData.instantiate(NULL, igTakeReference());
            normalData->setData(data);
            normalData->_componentType = (IG_VERTEX_COMPONENT_TYPE)3;
            normalData->_userID = 0x7734;
            list->append(normalData);
            normals = func_001A8850(list, (IG_VERTEX_COMPONENT_TYPE)3, 0);
            normals->_componentIndex = 0x7734;
        } else {
            normals = func_001A8850(list, (IG_VERTEX_COMPONENT_TYPE)3, 0x7734);
        }
    }
    igVertexData* positions;
    blendedPositions = func_001A88C0(list, (IG_VERTEX_COMPONENT_TYPE)1, 0, 0x7734);
    if (!blendedPositions) {
        igRef<igVec3fList> data(igVec3fList::instantiateFromPool(NULL), igTakeReference());
        data->setCount(count, sizeof(igVec3f));
        blendedPositions.instantiate(NULL, igTakeReference());
        blendedPositions->setData(data);
        blendedPositions->_componentType = (IG_VERTEX_COMPONENT_TYPE)1;
        blendedPositions->_userID = 0x7734;
        list->append(blendedPositions);
        positions = func_001A8850(list, (IG_VERTEX_COMPONENT_TYPE)1, 0);
        positions->_componentIndex = 0x7734;
    } else {
        positions = func_001A8850(list, (IG_VERTEX_COMPONENT_TYPE)1, 0x7734);
    }
    func_001C86C0(stream);
    int indexCount = func_001AC0D0(indices);
    func_001C9140(context, positions, blendedPositions, normals, normalData, weights, indices, indexCount);
}

/* Blends the positions into blendedPositions with the context's blend matrices, weights and
   indices (indexCount per vertex), and the normals into normalData with the inverse transposes. */
#ifdef NON_MATCHING
extern "C" void func_001C9140(igPsx2VisualContext* context, igVertexData* positions, igVertexData* blendedPositions, igVertexData* normals, igVertexData* normalData, igVertexData* weights, igVertexData* indices, int indexCount) {
    void* source = positions->_data->_data;
    void* dest = blendedPositions->_data->_data;
    int count;
    float* weightData;
    unsigned char* indexData;
    if (weights) {
        weightData = (float*)weights->_data->_data;
    } else {
        weightData = NULL;
    }
    indexData = indices->_data->_data;
    count = positions->_data->_count;
    func_0023F750(source, context->_blendMatrices, weightData, indexData, indexCount);
    func_0023FCC0(count, indexCount, dest, context->_blendMatricesCount);
    if (normals) {
        void* normalDest = normalData->_data->_data;
        func_0023F750(normals->_data->_data, context->_inverseTranspose, weightData, indexData, indexCount);
        func_0023FCC0(count, 1, normalDest, context->_blendMatricesCount);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9140);
#endif

/* Slot 0x50: returns igPsx2VertexStream's meta object. */
igMetaObject* igPsx2VertexStream::getMeta() {
    return _Meta;
}

/* Empty in the base class. */
void igVertexStream::vfunc5C() {
}

/* Slot 0x50: returns igPsx2VertexArray2's meta object. */
igMetaObject* igPsx2VertexArray2::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2VertexArray1_1's meta object. */
igMetaObject* igPsx2VertexArray1_1::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2UserUCodeExt's meta object. */
igMetaObject* igPsx2UserUCodeExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2PointSpriteExt's meta object. */
igMetaObject* igPsx2PointSpriteExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2ParticleArray's meta object. */
igMetaObject* igPsx2ParticleArray::getMeta() {
    return _Meta;
}

/* Returns the current particle time. */
float igParticleArray::getCurrentTime() {
    return _currentTime;
}

/* Sets the time the particles start being drawn. */
void igParticleArray::setParticleLifeStart(float arg) {
    _particleLifeStart = arg;
}

/* Sets the time the particles stop being drawn. */
void igParticleArray::setParticleLifeEnd(float arg) {
    _particleLifeEnd = arg;
}

/* Returns the time the particles start being drawn. */
float igParticleArray::getParticleLifeStart() {
    return _particleLifeStart;
}

/* Slot 0x50: returns igPsx2ScissorExt's meta object. */
igMetaObject* igPsx2ScissorExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2MultiTextureExt's meta object. */
igMetaObject* igPsx2MultiTextureExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2ImageConvert's meta object. */
igMetaObject* igPsx2ImageConvert::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2Image's meta object. */
igMetaObject* igPsx2Image::getMeta() {
    return _Meta;
}

/* Sets the depth (component count). */
void igImage::setPz(unsigned short z) {
    _pz = z;
}

/* Slot 0x50: returns igPsx2DecalExt's meta object. */
igMetaObject* igPsx2DecalExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2BlendEquationExt's meta object. */
igMetaObject* igPsx2BlendEquationExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2DisableExt's meta object. */
igMetaObject* igPsx2DisableExt::getMeta() {
    return _Meta;
}

/* Empty on the PS2. */
void igPsx2VisualContext::vfunc90() {
}

/* Returns 0. */
int igPsx2VisualContext::vfunc94() {
    return 0;
}

/* Empty on the PS2. */
void igPsx2VisualContext::vfunc98() {
}

/* Returns 0. */
int igPsx2VisualContext::vfunc9C() {
    return 0;
}

/* Empty on the PS2. */
void igPsx2VisualContext::vfuncA0() {
}

/* Returns 0. */
int igPsx2VisualContext::vfuncA4() {
    return 0;
}

/* Empty on the PS2. */
void igPsx2VisualContext::vfuncA8() {
}

/* Returns 0. */
int igPsx2VisualContext::vfuncAC() {
    return 0;
}

/* Returns whether material specular is on. */
bool igPsx2VisualContext::getMaterialSpecularState() {
    return _materialSpecularState;
}

/* Empty on the PS2. */
void igPsx2VisualContext::vfunc1D8() {
}

/* Returns whether the texture matrix is on (one state for all units). */
bool igPsx2VisualContext::getTextureMatrixState(int unitID) {
    return _textureMatrixState != 0;
}

/* Capability query; passes to igContext's. */
bool igVisualContext::vfunc54(int capability) {
    return igContext::vfunc54(capability);
}

/* Passes to igContext's slot 0x58. */
int igVisualContext::vfunc58() {
    return igContext::vfunc58();
}

/* Empty in the base class. */
void igVisualContext::vfunc7C() {
}

/* Empty in the base class. */
void igVisualContext::vfunc80() {
}

/* Draws count primitives from vertex offset through slot 0x110. */
void igVisualContext::vfunc114(int prim, unsigned int count, unsigned int offset) {
    drawPrimitives(prim, count, offset);
}

/* Slot 0x50: returns igTgaLoader's meta object. */
igMetaObject* igTgaLoader::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igFileImagePng's meta object. */
igMetaObject* igFileImagePng::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPrimLengthArray's meta object. */
igMetaObject* igPrimLengthArray::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVisualContextCapabilityManager's meta object. */
igMetaObject* igVisualContextCapabilityManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVisualContext's meta object. */
igMetaObject* igVisualContext::getMeta() {
    return _Meta;
}

/* Returns 0 in the base class. */
int igVisualContext::vfunc404(int texture, unsigned char* image) {
    return 0;
}

/* Slot 0x50: returns igVertexArray2Helper's meta object. */
igMetaObject* igVertexArray2Helper::getMeta() {
    return _Meta;
}

/* Forgets the vertex array (no release). */
void igVertexArray2Helper::vfuncD4() {
    _vertexArray = NULL;
}

/* Slot 0x50: returns igVertexStream's meta object. */
igMetaObject* igVertexStream::getMeta() {
    return _Meta;
}

/* Empty in the base class. */
void igVertexStream::vfunc58(igVertexStreamAccess* access) {
}

/* Configures the stream for a vertex data list, index array and prim length array; false in the
   base class. */
bool igVertexStream::configure(igRef<igVertexDataList> list, igIndexArray* indices, igPrimLengthArray* primLengths, igVisualContext* context) {
    return false;
}

/* Slot 0x50: returns igVertexArray2's meta object. */
igMetaObject* igVertexArray2::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVertexArray1_1's meta object. */
igMetaObject* igVertexArray1_1::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPrimLengthArray1_1's meta object. */
igMetaObject* igPrimLengthArray1_1::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPointSpriteExt's meta object. */
igMetaObject* igPointSpriteExt::getMeta() {
    return _Meta;
}

/* Whether the format can be drawn as hardware sprites; false in the base class. */
bool igPointSpriteExt::vfuncAC(unsigned int* format) {
    return false;
}

/* Slot 0x50: returns igParticleArray's meta object. */
igMetaObject* igParticleArray::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igIndexArray's meta object. */
igMetaObject* igIndexArray::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGenericCapabilityManager's meta object. */
igMetaObject* igGenericCapabilityManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igExternalImageEntry's meta object. */
igMetaObject* igExternalImageEntry::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igClut's meta object. */
igMetaObject* igClut::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCapabilityManager's meta object. */
igMetaObject* igCapabilityManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBlendEquationExt's meta object. */
igMetaObject* igBlendEquationExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2Clut's meta object. */
igMetaObject* igPsx2Clut::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDecalExt's meta object. */
igMetaObject* igDecalExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDisableExt's meta object. */
igMetaObject* igDisableExt::getMeta() {
    return _Meta;
}

/* The base class has no disable switches: returns -1. */
int igDisableExt::getDisable(int which) {
    return -1;
}

/* Slot 0x50: returns igMemoryImage's meta object. */
igMetaObject* igMemoryImage::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igImageConvert's meta object. */
igMetaObject* igImageConvert::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2IndexArray's meta object. */
igMetaObject* igPsx2IndexArray::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMultiTextureExt's meta object. */
igMetaObject* igMultiTextureExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igScissorExt's meta object. */
igMetaObject* igScissorExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igUserUCodeExt's meta object. */
igMetaObject* igUserUCodeExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2LongList's meta object. */
igMetaObject* igPsx2LongList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVertexArray's meta object. */
igMetaObject* igVertexArray::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igFileImage's meta object. */
igMetaObject* igFileImage::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igImageLoader's meta object. */
igMetaObject* igImageLoader::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igImageUtils's meta object. */
igMetaObject* igImageUtils::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCustomStateCollection's meta object. */
igMetaObject* igCustomStateCollection::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCustomStateCollectionList's meta object. */
igMetaObject* igCustomStateCollectionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCustomStateField's meta object. */
igMetaObject* igCustomStateField::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCustomStateFieldList's meta object. */
igMetaObject* igCustomStateFieldList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTrackedElementMetaField's meta object. */
igMetaObject* igTrackedElementMetaField::getMeta() {
    return _Meta;
}

/* Returns the field's type field D_004714D8 (the file's igTrackedElementMetaField instance,
   func_00196B20). */
igMetaField* igTrackedElementMetaField::getTypeField() {
    return D_004714D8;
}

/* Slot 0x50: returns igParticleFormat's meta object. */
igMetaObject* igParticleFormat::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igContextExt's meta object. */
igMetaObject* igContextExt::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVertexData's meta object. */
igMetaObject* igVertexData::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVertexDataList's meta object. */
igMetaObject* igVertexDataList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVisualContextList's meta object. */
igMetaObject* igVisualContextList::getMeta() {
    return _Meta;
}





