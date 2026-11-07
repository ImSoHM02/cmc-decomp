#include "common.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/igBlendEquationExt.h"
#include "alchemy/igCapabilityManager.h"
#include "alchemy/igClut.h"
#include "alchemy/igCompoundMetaField.h"
#include "alchemy/igContext.h"
#include "alchemy/igContextExt.h"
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
#include "alchemy/igUserUCodeExt.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igVertexArray1_1.h"
#include "alchemy/igVertexArray2.h"
#include "alchemy/igVertexArray2Helper.h"
#include "alchemy/igVertexData.h"
#include "alchemy/igVertexDataList.h"
#include "alchemy/igVertexStream.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igVisualContextCapabilityManager.h"
#include "alchemy/igVisualContextList.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* func_00103700();
extern "C" igMetaObject* func_00107F30();
extern "C" igObjectRef func_0011F6F0();
extern "C" igObjectRef func_0015F280();
extern "C" void func_001918D0();
extern "C" void func_00191EC0();
extern "C" void func_00193B00();
extern "C" igObjectRef func_00194E30();
extern "C" void func_00196B20();
extern "C" void func_0019AF70();
extern "C" igMetaObject* func_0019C990();
/* tools/alchemy_twins.py: end */
#include "alchemy/igTextureFunctionAttr.h" /* hand: alch8 (its enums' meta getters are here) */
#include "alchemy/igObjectRefMetaField.h" /* hand: alch8 */
#include "alchemy/igEnumMetaField.h" /* hand: alch8 */
#include "alchemy/__internalObjectList.h" /* hand: alch8 */
#include <string.h>

class igMetaEnum;
/* Builds an igMetaEnum from its name, member names and values (0x15BF90). */
extern "C" igMetaEnum* func_0015BF90(const char* name, const char** names, int* values,
                                     int count);
extern "C" igMetaField* func_0011EDB0(); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_00117A90(); /* makes an igUnsignedIntMetaField */
extern "C" igMetaField* func_00127010(); /* makes an igFloatMetaField */
extern "C" igMetaField* func_0011AAF0(); /* makes an igStringMetaField */
extern "C" igMetaField* func_001252B0(); /* makes an igIntMetaField */
extern "C" igMetaField* func_00128E30(); /* makes an igEnumMetaField */
/* Field defaults: int (0x14CB20), enum (0x13F9F0), float (0x1465F0) and string (0x16A420). */
extern "C" void func_0014CB20(igMetaField* field, int value);
extern "C" void func_0013F9F0(igMetaField* field, int* value);
extern "C" void func_001465F0(igMetaField* field, float value);
extern "C" void func_0016A420(igMetaField* field, const char* value);
/* The meta-field type list (created in func_00135060) and its append (0x14CFB0). */
extern __internalObjectList* D_00470AE8;
extern "C" void func_0014CFB0(__internalObjectList* list, igObject* object);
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
extern "C" void func_0023F440(int x, int y, int w, int h);
/* Sets the decal depth offset (0x2614B0). */
extern "C" void func_002614B0(unsigned int offset);

#ifdef NON_MATCHING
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
        sIndexDataSizeMetaEnum = func_0015BF90("IG_GFX_INDEX_DATA_SIZE", names, values, 2);
    }
    return sIndexDataSizeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001911B0);
#endif

#ifdef NON_MATCHING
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
        sScissorTypeMetaEnum = func_0015BF90("IG_GFX_SCISSOR_TYPE", names, values, 2);
    }
    return sScissorTypeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191210);
#endif

#ifdef NON_MATCHING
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
        sStencilOperationMetaEnum = func_0015BF90("IG_GFX_STENCIL_OPERATION", names, values, 8);
    }
    return sStencilOperationMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191270);
#endif

#ifdef NON_MATCHING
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
        sStencilFunctionMetaEnum = func_0015BF90("IG_GFX_STENCIL_FUNCTION", names, values, 8);
    }
    return sStencilFunctionMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001912D0);
#endif

#ifdef NON_MATCHING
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
        sFogModeMetaEnum = func_0015BF90("IG_GFX_FOG_MODE", names, values, 3);
    }
    return sFogModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191330);
#endif

#ifdef NON_MATCHING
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
        sCullFaceModeMetaEnum = func_0015BF90("IG_GFX_CULL_FACE_MODE", names, values, 2);
    }
    return sCullFaceModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191390);
#endif

#ifdef NON_MATCHING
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
        sShadingModeMetaEnum = func_0015BF90("IG_GFX_SHADING_MODE", names, values, 2);
    }
    return sShadingModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001913F0);
#endif

#ifdef NON_MATCHING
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
        sAlphaFunctionMetaEnum = func_0015BF90("IG_GFX_ALPHA_FUNCTION", names, values, 8);
    }
    return sAlphaFunctionMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191450);
#endif

#ifdef NON_MATCHING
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
        sBlendingFunctionMetaEnum = func_0015BF90("IG_GFX_BLENDING_FUNCTION", names, values, 11);
    }
    return sBlendingFunctionMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001914B0);
#endif

#ifdef NON_MATCHING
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
        sTextureCoordSourceMetaEnum = func_0015BF90("IG_GFX_TEXTURE_COORD_SOURCE", names, values, 6);
    }
    return sTextureCoordSourceMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191510);
#endif

#ifdef NON_MATCHING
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
        sPixelPipelineModeMetaEnum = func_0015BF90("IG_GFX_PIXEL_PIPELINE_MODE", names, values, 5);
    }
    return sPixelPipelineModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191570);
#endif

#ifdef NON_MATCHING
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
        sTextureModeMetaEnum = func_0015BF90("IG_GFX_TEXTURE_MODE", names, values, 4);
    }
    return sTextureModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001915D0);
#endif

#ifdef NON_MATCHING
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
        sTextureSourceMetaEnum = func_0015BF90("IG_GFX_TEXTURE_SOURCE", names, values, 5);
    }
    return sTextureSourceMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191630);
#endif

#ifdef NON_MATCHING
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
        sTextureWrapMetaEnum = func_0015BF90("IG_GFX_TEXTURE_WRAP", names, values, 4);
    }
    return sTextureWrapMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191690);
#endif

#ifdef NON_MATCHING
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
        sTextureFilterMetaEnum = func_0015BF90("IG_GFX_TEXTURE_FILTER", names, values, 6);
    }
    return sTextureFilterMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001916F0);
#endif

#ifdef NON_MATCHING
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
        sTextureFormatMetaEnum = func_0015BF90("IG_GFX_TEXTURE_FORMAT", names, values, 58);
    }
    return sTextureFormatMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191750);
#endif

#ifdef NON_MATCHING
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
        sMaterialComponentMetaEnum = func_0015BF90("IG_GFX_MATERIAL_COMPONENT", names, values, 6);
    }
    return sMaterialComponentMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001917B0);
#endif

#ifdef NON_MATCHING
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
        sLightTypeMetaEnum = func_0015BF90("IG_GFX_LIGHT_TYPE", names, values, 3);
    }
    return sLightTypeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191810);
#endif

#ifdef NON_MATCHING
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
        sDrawMetaEnum = func_0015BF90("IG_GFX_DRAW", names, values, 6);
    }
    return sDrawMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191870);
#endif

#ifdef NON_MATCHING
/* The file's module-init flag (0x46E9D8). */
static bool sModuleInitialised;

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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001918D0);
#endif

igVisualContextCapabilityManager* igVisualContextCapabilityManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVisualContextCapabilityManager*)func_0015D620(_Meta, pool);
}

void* igVisualContextCapabilityManager::instantiateVtable() {
    igVisualContextCapabilityManager* object = new (NULL) igVisualContextCapabilityManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVisualContextCapabilityManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVisualContextCapabilityManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igCapabilityManager::arkRegister,
                                     igCapabilityManager::getStaticMeta, getClassMeta,
                                     "igVisualContextCapabilityManager", 0xC, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__32igVisualContextCapabilityManagerFv);
#endif

igMetaObject* igVisualContextCapabilityManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igCapabilityManager::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igVisualContextCapabilityManager_k_visualContext;

void igVisualContextCapabilityManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_visualContext"};
    static igMetaField** slots[] = {&igVisualContextCapabilityManager_k_visualContext};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__32igVisualContextCapabilityManagerFv);
#endif

igVisualContextList* igVisualContextList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVisualContextList*)func_0015D620(_Meta, pool);
}

void* igVisualContextList::instantiateVtable() {
    igVisualContextList* object = new (NULL) igVisualContextList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVisualContextList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVisualContextList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igVisualContextList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__19igVisualContextListFv);
#endif

igMetaObject* igVisualContextList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* igVisualContext's instantiateFromPool (other files call it by address). */
extern "C" igVisualContext* func_00191E80(igMemoryPool* pool) {
    func_00191EC0();
    return (igVisualContext*)func_0015D620(igVisualContext::_Meta, pool);
}

/* igVisualContext's registerClass (other files call it by address). */
extern "C" void func_00191EC0() {
    func_0015E780(igVisualContext::arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVisualContext::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTimer::registerClass, igVertexArray2::registerClass, igCustomStateCollectionList::registerClass, igCustomStateFieldList::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContext::arkRegister,
                                     igContext::getStaticMeta, getClassMeta, "igVisualContext",
                                     0x140, NULL, NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__15igVisualContextFv);
#endif

igMetaObject* igVisualContext::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        func_00191EC0();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__15igVisualContextFv);

igMetaObject* igPsx2VisualContext::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igVertexArray2Helper* igVertexArray2Helper::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArray2Helper*)func_0015D620(_Meta, pool);
}

void* igVertexArray2Helper::instantiateVtable() {
    igVertexArray2Helper* object = new (NULL) igVertexArray2Helper;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexArray2Helper::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexArray2Helper::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexArray2::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igVertexArray2Helper", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__20igVertexArray2HelperFv);
#endif

igMetaObject* igVertexArray2Helper::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igVertexArray2Helper_k_vertexArray;

void igVertexArray2Helper::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_vertexArray"};
    static igMetaField** slots[] = {&igVertexArray2Helper_k_vertexArray};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVertexArray2::_Meta) {
        igVertexArray2::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexArray2::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__20igVertexArray2HelperFv);
#endif

igVertexArray2* igVertexArray2::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArray2*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__14igVertexArray2Fv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001928D0);

void igVertexArray2::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexArray2::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igObjectList::registerClass, igVertexStream::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igVertexArray2",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__14igVertexArray2Fv);
#endif

igMetaObject* igVertexArray2::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igVertexArray2Fv);

igMetaObject* igPsx2VertexArray2::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
        sVertexStreamCompileModeMetaEnum = func_0015BF90("IG_VERTEX_STREAM_COMPILE_MODE", names, values, 2);
    }
    return sVertexStreamCompileModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00192C20);
#endif

#ifdef NON_MATCHING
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
        sVertexAccessModeMetaEnum = func_0015BF90("IG_VERTEX_ACCESS_MODE", names, values, 4);
    }
    return sVertexAccessModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00192C80);
#endif

igVertexStream* igVertexStream::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexStream*)func_0015D620(_Meta, pool);
}

void* igVertexStream::instantiateVtable() {
    igVertexStream* object = new (NULL) igVertexStream;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexStream::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexStream::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexDataList::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igVertexStream",
                                     0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__14igVertexStreamFv);
#endif

igMetaObject* igVertexStream::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igVertexStreamFv);

igMetaObject* igPsx2VertexStream::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igVertexDataList* igVertexDataList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexDataList*)func_0015D620(_Meta, pool);
}

void* igVertexDataList::instantiateVtable() {
    igVertexDataList* object = new (NULL) igVertexDataList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexDataList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexDataList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexData::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igVertexDataList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__16igVertexDataListFv);
#endif

igMetaObject* igVertexDataList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
        sVertexComponentTypeMetaEnum = func_0015BF90("IG_VERTEX_COMPONENT_TYPE", names, values, 11);
    }
    return sVertexComponentTypeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00193370);
#endif

igVertexData* igVertexData::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexData*)func_0015D620(_Meta, pool);
}

void* igVertexData::instantiateVtable() {
    igVertexData* object = new (NULL) igVertexData;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexData::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataList::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igVertexData",
                                     0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__12igVertexDataFv);
#endif

igMetaObject* igVertexData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__12igVertexDataFv);

igVertexArray1_1* igVertexArray1_1::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArray1_1*)func_0015D620(_Meta, pool);
}

void igVertexArray1_1::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexArray1_1::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igVertexArray::arkRegister,
                                     igVertexArray::getStaticMeta, getClassMeta,
                                     "igVertexArray1_1", 0x30, NULL, NULL, arkRegisterFields,
                                     func_00193B00, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__16igVertexArray1_1Fv);
#endif

igMetaObject* igVertexArray1_1::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igVertexArray::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__16igVertexArray1_1Fv);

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

igVertexArray* igVertexArray::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArray*)func_0015D620(_Meta, pool);
}

void igVertexArray::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igVertexArray", 0x18, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__13igVertexArrayFv);
#endif

igMetaObject* igVertexArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__13igVertexArrayFv);

void igUserUCodeExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUserUCodeExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igUserUCodeExt",
                                     0x14, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__14igUserUCodeExtFv);
#endif

igMetaObject* igUserUCodeExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igContextExt::getStaticMeta() {
    return _Meta;
}

void igUserUCodeExt::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2UserUCodeExt::getClassMeta;
}

igMetaObject* igPsx2UserUCodeExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igScissorExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igScissorExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igScissorExt",
                                     0x14, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__12igScissorExtFv);
#endif

igMetaObject* igScissorExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igScissorExt::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2ScissorExt::getClassMeta;
}

igMetaObject* igPsx2ScissorExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igPrimLengthArray1_1::instantiateVtable() {
    igPrimLengthArray1_1* object = new (NULL) igPrimLengthArray1_1;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPrimLengthArray1_1::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPrimLengthArray1_1::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igPrimLengthArray::arkRegister,
                                     igPrimLengthArray::getStaticMeta, getClassMeta,
                                     "igPrimLengthArray1_1", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__20igPrimLengthArray1_1Fv);
#endif

igMetaObject* igPrimLengthArray1_1::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igPrimLengthArray::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__20igPrimLengthArray1_1Fv);

igPrimLengthArray* igPrimLengthArray::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPrimLengthArray*)func_0015D620(_Meta, pool);
}

void igPrimLengthArray::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPrimLengthArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igPrimLengthArray", 0x14, NULL, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__17igPrimLengthArrayFv);
#endif

igMetaObject* igPrimLengthArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__17igPrimLengthArrayFv);

#ifdef NON_MATCHING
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
        sSpriteTypeMetaEnum = func_0015BF90("IG_GFX_SPRITE_TYPE", names, values, 2);
    }
    return sSpriteTypeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001945D0);
#endif

#ifdef NON_MATCHING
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
        sSpriteSizeSpaceMetaEnum = func_0015BF90("IG_GFX_SPRITE_SIZE_SPACE", names, values, 2);
    }
    return sSpriteSizeSpaceMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00194630);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__16igPointSpriteExtFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00194770);

void igPointSpriteExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPointSpriteExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, igVertexArray::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igPointSpriteExt",
                                     0x188, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__16igPointSpriteExtFv);
#endif

igMetaObject* igPointSpriteExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__16igPointSpriteExtFv);

igMetaObject* igPsx2PointSpriteExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__15igParticleArrayFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00194D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00194DA0);

void igParticleArray::registerClass() {
    func_0015E780(func_00194E30);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00194E30);

igMetaObject* igParticleArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__15igParticleArrayFv);

igMetaObject* igPsx2ParticleArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
        sParticleCoordMetaEnum = func_0015BF90("IG_GFX_PARTICLE_COORD", names, values, 4);
    }
    return sParticleCoordMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00195230);
#endif

igParticleFormat* igParticleFormat::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igParticleFormat*)func_0015D620(_Meta, pool);
}

void* igParticleFormat::instantiateVtable() {
    igParticleFormat* object = new (NULL) igParticleFormat;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igParticleFormat::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igParticleFormat::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igParticleFormat", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__16igParticleFormatFv);
#endif

igMetaObject* igParticleFormat::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__16igParticleFormatFv);

#ifdef NON_MATCHING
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
        sTextureArgumentMetaEnum = func_0015BF90("TEXTURE_ARGUMENT", names, values, 4);
    }
    return sTextureArgumentMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00195660);
#endif

#ifdef NON_MATCHING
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
        sTextureStageTypeMetaEnum = func_0015BF90("TEXTURE_STAGE_TYPE", names, values, 3);
    }
    return sTextureStageTypeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001956C0);
#endif

#ifdef NON_MATCHING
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
        sTextureFunctionTypeMetaEnum = func_0015BF90("TEXTURE_FUNCTION_TYPE", names, values, 3);
    }
    return sTextureFunctionTypeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00195720);
#endif

void igMultiTextureExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMultiTextureExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta,
                                     "igMultiTextureExt", 0x14, NULL, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__17igMultiTextureExtFv);
#endif

igMetaObject* igMultiTextureExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igMultiTextureExt::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2MultiTextureExt::getClassMeta;
}

igMetaObject* igPsx2MultiTextureExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igLineWidthExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLineWidthExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igLineWidthExt",
                                     0x18, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__14igLineWidthExtFv);
#endif

igMetaObject* igLineWidthExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igLineWidthExt_k_fWidth;

void igLineWidthExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00127010};
    static const char* names[] = {"_fWidth"};
    static igMetaField** slots[] = {&igLineWidthExt_k_fWidth};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_001465F0(func_0015DB30(meta, first), 1.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igLineWidthExtFv);
#endif

igIndexArray* igIndexArray::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIndexArray*)func_0015D620(_Meta, pool);
}

void igIndexArray::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIndexArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igIndexArray", 0x1C, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__12igIndexArrayFv);
#endif

igMetaObject* igIndexArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__12igIndexArrayFv);

igMetaObject* igPsx2IndexArray::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igImageLoader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igImageLoader::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igImageUtils::arkRegister,
                                     igImageUtils::getStaticMeta, getClassMeta, "igImageLoader",
                                     0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__13igImageLoaderFv);
#endif

igMetaObject* igImageLoader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igImageUtils::getStaticMeta() {
    return _Meta;
}

igImageConvert* igImageConvert::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igImageConvert*)func_0015D620(_Meta, pool);
}

void igImageConvert::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igImageConvert::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igImageUtils::arkRegister,
                                     igImageUtils::getStaticMeta, getClassMeta, "igImageConvert",
                                     0x8, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__14igImageConvertFv);
#endif

igMetaObject* igImageConvert::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igImageConvert::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2ImageConvert::getClassMeta;
}

igMetaObject* igPsx2ImageConvert::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igImageUtils::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igImageUtils::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igImageUtils", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__12igImageUtilsFv);
#endif

igMetaObject* igImageUtils::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igMemoryImage::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryImage::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igImage::arkRegister, igImage::getStaticMeta,
                                     getClassMeta, "igMemoryImage", 0x5C, NULL, NULL, NULL, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__13igMemoryImageFv);
#endif

igMetaObject* igMemoryImage::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getStaticMeta__7igImageFv);

void igFileImage::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFileImage::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igImage::arkRegister, igImage::getStaticMeta,
                                     getClassMeta, "igFileImage", 0x5C, NULL, NULL, NULL, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__11igFileImageFv);
#endif

igMetaObject* igFileImage::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateFromPool__7igImageFP12igMemoryPool);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", registerClass__7igImageFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__7igImageFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getClassMeta__7igImageFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__7igImageFv);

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

#ifdef NON_MATCHING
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
        sContextTrackableMetaEnum = func_0015BF90("CONTEXT_TRACKABLE", names, values, 22);
    }
    return sContextTrackableMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00196860);
#endif

void* igTrackedElementMetaField::instantiateVtable() {
    igTrackedElementMetaField* object = new (NULL) igTrackedElementMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTrackedElementMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTrackedElementMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00196B20, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igCompoundMetaField::arkRegister,
                                     igCompoundMetaField::getStaticMeta, getClassMeta,
                                     "igTrackedElementMetaField", 0x38, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__25igTrackedElementMetaFieldFv);
#endif

igMetaObject* igTrackedElementMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00196B20);
#endif

unsigned short igTrackedElementMetaField::vfunc5C() {
    return 12;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00196BC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00196BD0);

igCustomStateFieldList* igCustomStateFieldList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCustomStateFieldList*)func_0015D620(_Meta, pool);
}

void* igCustomStateFieldList::instantiateVtable() {
    igCustomStateFieldList* object = new (NULL) igCustomStateFieldList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCustomStateFieldList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCustomStateFieldList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCustomStateField::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igCustomStateFieldList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__22igCustomStateFieldListFv);
#endif

igMetaObject* igCustomStateFieldList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igCustomStateField* igCustomStateField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCustomStateField*)func_0015D620(_Meta, pool);
}

void* igCustomStateField::instantiateVtable() {
    igCustomStateField* object = new (NULL) igCustomStateField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCustomStateField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCustomStateField::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igCustomStateField", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__18igCustomStateFieldFv);
#endif

igMetaObject* igCustomStateField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCustomStateField_k_stateCollectionHandle;
igMetaField* igCustomStateField_k_stateField;

void igCustomStateField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, func_0011EDB0};
    static const char* names[] = {"_stateCollectionHandle", "_stateField"};
    static igMetaField** slots[] = {&igCustomStateField_k_stateCollectionHandle,
                                    &igCustomStateField_k_stateField};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    field->_metaObject = igMetaField::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__18igCustomStateFieldFv);
#endif

igCustomStateCollectionList* igCustomStateCollectionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCustomStateCollectionList*)func_0015D620(_Meta, pool);
}

void* igCustomStateCollectionList::instantiateVtable() {
    igCustomStateCollectionList* object = new (NULL) igCustomStateCollectionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCustomStateCollectionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCustomStateCollectionList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCustomStateCollection::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igCustomStateCollectionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__27igCustomStateCollectionListFv);
#endif

igMetaObject* igCustomStateCollectionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igCustomStateCollection* igCustomStateCollection::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCustomStateCollection*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__23igCustomStateCollectionFv);

void igCustomStateCollection::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCustomStateCollection::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCustomState::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igCustomStateCollection", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__23igCustomStateCollectionFv);
#endif

igMetaObject* igCustomStateCollection::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCustomStateCollection_k_name;
igMetaField* igCustomStateCollection_k_flags;

void igCustomStateCollection::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_00117A90};
    static const char* names[] = {"_name", "_flags"};
    static igMetaField** slots[] = {&igCustomStateCollection_k_name, &igCustomStateCollection_k_flags};
    static int offsets[] = {0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_0016A420(func_0015DB30(meta, first), "");
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__23igCustomStateCollectionFv);
#endif

void igCustomState::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCustomState::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igCustomState",
                                     0xC, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__13igCustomStateFv);
#endif

igMetaObject* igCustomState::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igGenericCapabilityManager* igGenericCapabilityManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGenericCapabilityManager*)func_0015D620(_Meta, pool);
}

void* igGenericCapabilityManager::instantiateVtable() {
    igGenericCapabilityManager* object = new (NULL) igGenericCapabilityManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGenericCapabilityManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGenericCapabilityManager::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igCapabilityManager::arkRegister,
                                     igCapabilityManager::getStaticMeta, getClassMeta,
                                     "igGenericCapabilityManager", 0x8, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__26igGenericCapabilityManagerFv);
#endif

igMetaObject* igGenericCapabilityManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__20igExternalImageEntryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00197D10);

void igExternalImageEntry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igExternalImageEntry::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igExternalDirEntry::arkRegister,
                                     igExternalDirEntry::getStaticMeta, getClassMeta,
                                     "igExternalImageEntry", 0x2C, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__20igExternalImageEntryFv);
#endif

igMetaObject* igExternalImageEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igExternalDirEntry::getStaticMeta() {
    return _Meta;
}

void igDisableExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDisableExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igDisableExt",
                                     0x14, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__12igDisableExtFv);
#endif

igMetaObject* igDisableExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igDisableExt::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2DisableExt::getClassMeta;
}

igMetaObject* igPsx2DisableExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igDecalExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDecalExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta, "igDecalExt", 0x18,
                                     NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__10igDecalExtFv);
#endif

igMetaObject* igDecalExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igDecalExt_k_decalOffset;

void igDecalExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90};
    static const char* names[] = {"_decalOffset"};
    static igMetaField** slots[] = {&igDecalExt_k_decalOffset};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2DecalExt::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__10igDecalExtFv);
#endif

igMetaObject* igPsx2DecalExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igClut* igClut::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igClut*)func_0015D620(_Meta, pool);
}

void* igClut::instantiateVtable() {
    igClut* object = new (NULL) igClut;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igClut::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igClut::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igClut", 0x20, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__6igClutFv);
#endif

igMetaObject* igClut::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__6igClutFv);

igMetaObject* igPsx2Clut::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igCapabilityManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCapabilityManager::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igCapabilityManager", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__19igCapabilityManagerFv);
#endif

igMetaObject* igCapabilityManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igBlendEquationExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendEquationExt::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(true, &_Meta, igContextExt::arkRegister,
                                     igContextExt::getStaticMeta, getClassMeta,
                                     "igBlendEquationExt", 0x18, NULL, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__18igBlendEquationExtFv);
#endif

igMetaObject* igBlendEquationExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igBlendEquationExt_k_equation;

void igBlendEquationExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30};
    static const char* names[] = {"_equation"};
    static igMetaField** slots[] = {&igBlendEquationExt_k_equation};
    static int offsets[] = {0x14};
    static int equationDefault = 0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igEnumMetaField*)func_0015DB30(meta, first);
    func_0013F9F0(field, &equationDefault);
    field->_getMetaEnumFunction = func_00134EA0;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2BlendEquationExt::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__18igBlendEquationExtFv);
#endif

igMetaObject* igPsx2BlendEquationExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igTgaLoader* igTgaLoader::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTgaLoader*)func_0015D620(_Meta, pool);
}

void* igTgaLoader::instantiateVtable() {
    igTgaLoader* object = new (NULL) igTgaLoader;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTgaLoader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTgaLoader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFile::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igImageLoader::arkRegister,
                                     igImageLoader::getStaticMeta, getClassMeta, "igTgaLoader",
                                     0x30, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__11igTgaLoaderFv);
#endif

igMetaObject* igTgaLoader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igImageLoader::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__11igTgaLoaderFv);

igFileImagePng* igFileImagePng::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFileImagePng*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__14igFileImagePngFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00198F20);

void igFileImagePng::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFileImagePng::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFile::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igFileImage::arkRegister,
                                     igFileImage::getStaticMeta, getClassMeta, "igFileImagePng",
                                     0x60, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__14igFileImagePngFv);
#endif

igMetaObject* igFileImagePng::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igFileImage::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igFileImagePngFv);

#ifdef NON_MATCHING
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
        sClearrenderdestinationTypePsx2MetaEnum = func_0015BF90("IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2", names, values, 2);
    }
    return sClearrenderdestinationTypePsx2MetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00199210);
#endif

#ifdef NON_MATCHING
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
        sClippingTypePsx2MetaEnum = func_0015BF90("IG_GFX_CLIPPING_TYPE_PSX2", names, values, 2);
    }
    return sClippingTypePsx2MetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00199270);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__19igPsx2VisualContextFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001994C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00199880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00199900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00199980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001999A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001999B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001999C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001999D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001999E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", __ct__11igMatrix44fFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", __ct__15igVisualContextFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00199AD0);

void igPsx2VisualContext::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2VisualContext::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igIntList::registerClass, igPsx2VertexArray1_1::registerClass, igIndexArray::registerClass, igPrimLengthArray::registerClass, igMatrixStack::registerClass, igPsx2ScissorExt::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualContext::arkRegister,
                                     igVisualContext::getStaticMeta, getClassMeta,
                                     "igPsx2VisualContext", 0x618, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__19igPsx2VisualContextFv);
#endif

igMetaObject* igVisualContext::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__19igPsx2VisualContextFv);

void* igPsx2VertexStream::instantiateVtable() {
    igPsx2VertexStream* object = new (NULL) igPsx2VertexStream;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2VertexStream::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2VertexStream::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVertexStream::arkRegister,
                                     igVertexStream::getStaticMeta, getClassMeta,
                                     "igPsx2VertexStream", 0x90, instantiateVtable, NULL,
                                     arkRegisterFields, func_0019AF70, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__18igPsx2VertexStreamFv);
#endif

igMetaObject* igVertexStream::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__18igPsx2VertexStreamFv);

/* igPsx2VertexStream's setup function. */
extern "C" void func_0019AF70() {
    func_001C7C60();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__18igPsx2VertexArray2Fv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019B030);

void igPsx2VertexArray2::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2VertexArray2::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVertexArray2::arkRegister,
                                     igVertexArray2::getStaticMeta, getClassMeta,
                                     "igPsx2VertexArray2", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__18igPsx2VertexArray2Fv);
#endif

igMetaObject* igVertexArray2::getStaticMeta() {
    return _Meta;
}

void igPsx2VertexArray2::arkRegisterFields() {
    _Meta->_writeProxy = igVertexArray2::getClassMeta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__20igPsx2VertexArray1_1Fv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019B390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019B430);

void igPsx2VertexArray1_1::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2VertexArray1_1::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPointerList::registerClass, igPsx2LongList::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVertexArray1_1::arkRegister,
                                     igVertexArray1_1::getStaticMeta, getClassMeta,
                                     "igPsx2VertexArray1_1", 0x90, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__20igPsx2VertexArray1_1Fv);
#endif

igMetaObject* igVertexArray1_1::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__20igPsx2VertexArray1_1Fv);

igPsx2LongList* igPsx2LongList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2LongList*)func_0015D620(_Meta, pool);
}

void* igPsx2LongList::instantiateVtable() {
    igPsx2LongList* object = new (NULL) igPsx2LongList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2LongList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2LongList::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igPsx2LongList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__14igPsx2LongListFv);
#endif

igMetaObject* igPsx2LongList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igPsx2LongListFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__18igPsx2UserUCodeExtFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019BB30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019BC30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019BCB0);

void igPsx2UserUCodeExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2UserUCodeExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igUserUCodeExt::arkRegister,
                                     igUserUCodeExt::getStaticMeta, getClassMeta,
                                     "igPsx2UserUCodeExt", 0x24, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__18igPsx2UserUCodeExtFv);
#endif

igMetaObject* igUserUCodeExt::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__18igPsx2UserUCodeExtFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__16igPsx2ScissorExtFv);

void igPsx2ScissorExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2ScissorExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igScissorExt::arkRegister,
                                     igScissorExt::getStaticMeta, getClassMeta, "igPsx2ScissorExt",
                                     0x2C, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__16igPsx2ScissorExtFv);
#endif

igMetaObject* igScissorExt::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__16igPsx2ScissorExtFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__20igPsx2PointSpriteExtFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019C350);

void igPsx2PointSpriteExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2PointSpriteExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igPointSpriteExt::arkRegister,
                                     igPointSpriteExt::getStaticMeta, getClassMeta,
                                     "igPsx2PointSpriteExt", 0x18C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__20igPsx2PointSpriteExtFv);
#endif

igMetaObject* igPointSpriteExt::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igPsx2PointSpriteExt_k_context;

void igPsx2PointSpriteExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_context"};
    static igMetaField** slots[] = {&igPsx2PointSpriteExt_k_context};
    static int offsets[] = {0x188};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__20igPsx2PointSpriteExtFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__19igPsx2ParticleArrayFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019C700);

void igPsx2ParticleArray::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2ParticleArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_00194E30, func_0019C990, getClassMeta,
                                     "igPsx2ParticleArray", 0x68, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__19igPsx2ParticleArrayFv);
#endif

/* igParticleArray's getStaticMeta (other files call it by address). */
extern "C" igMetaObject* func_0019C990() {
    return igParticleArray::_Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__19igPsx2ParticleArrayFv);

#ifdef NON_MATCHING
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
        sBlendingFunctionAlphaPsx2MetaEnum = func_0015BF90("BLENDING_FUNCTION_ALPHA_PSX2", names, values, 3);
    }
    return sBlendingFunctionAlphaPsx2MetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019CA80);
#endif

#ifdef NON_MATCHING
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
        sBlendingFunctionColorPsx2MetaEnum = func_0015BF90("BLENDING_FUNCTION_COLOR_PSX2", names, values, 3);
    }
    return sBlendingFunctionColorPsx2MetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019CAE0);
#endif

#ifdef NON_MATCHING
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
        sTextureFunctionPsx2MetaEnum = func_0015BF90("TEXTURE_FUNCTION_PSX2", names, values, 12);
    }
    return sTextureFunctionPsx2MetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019CB40);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__21igPsx2MultiTextureExtFv);

void igPsx2MultiTextureExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2MultiTextureExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igMultiTextureExt::arkRegister,
                                     igMultiTextureExt::getStaticMeta, getClassMeta,
                                     "igPsx2MultiTextureExt", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__21igPsx2MultiTextureExtFv);
#endif

igMetaObject* igMultiTextureExt::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__21igPsx2MultiTextureExtFv);

void* igPsx2IndexArray::instantiateVtable() {
    igPsx2IndexArray* object = new (NULL) igPsx2IndexArray;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2IndexArray::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2IndexArray::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igIndexArray::arkRegister,
                                     igIndexArray::getStaticMeta, getClassMeta, "igPsx2IndexArray",
                                     0x1C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__16igPsx2IndexArrayFv);
#endif

igMetaObject* igIndexArray::getStaticMeta() {
    return _Meta;
}

void igPsx2IndexArray::arkRegisterFields() {
    _Meta->_writeProxy = igIndexArray::getClassMeta;
}

void* igPsx2ImageConvert::instantiateVtable() {
    igPsx2ImageConvert* object = new (NULL) igPsx2ImageConvert;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2ImageConvert::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2ImageConvert::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igImageConvert::arkRegister,
                                     igImageConvert::getStaticMeta, getClassMeta,
                                     "igPsx2ImageConvert", 0x8, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__18igPsx2ImageConvertFv);
#endif

igMetaObject* igImageConvert::getStaticMeta() {
    return _Meta;
}

void igPsx2ImageConvert::arkRegisterFields() {
    _Meta->_writeProxy = igImageConvert::getClassMeta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__11igPsx2ImageFv);

void igPsx2Image::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2Image::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryImage::arkRegister,
                                     igMemoryImage::getStaticMeta, getClassMeta, "igPsx2Image",
                                     0x5C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__11igPsx2ImageFv);
#endif

igMetaObject* igMemoryImage::getStaticMeta() {
    return _Meta;
}

void igPsx2Image::arkRegisterFields() {
    _Meta->_writeProxy = igImage::getClassMeta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__16igPsx2DisableExtFv);

void igPsx2DisableExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2DisableExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igDisableExt::arkRegister,
                                     igDisableExt::getStaticMeta, getClassMeta, "igPsx2DisableExt",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__16igPsx2DisableExtFv);
#endif

igMetaObject* igDisableExt::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igPsx2DisableExt_k_context;

void igPsx2DisableExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_context"};
    static igMetaField** slots[] = {&igPsx2DisableExt_k_context};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__16igPsx2DisableExtFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__14igPsx2DecalExtFv);

void igPsx2DecalExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2DecalExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igDecalExt::arkRegister,
                                     igDecalExt::getStaticMeta, getClassMeta, "igPsx2DecalExt",
                                     0x20, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__14igPsx2DecalExtFv);
#endif

igMetaObject* igDecalExt::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igPsx2DecalExtFv);

void* igPsx2Clut::instantiateVtable() {
    igPsx2Clut* object = new (NULL) igPsx2Clut;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Clut::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2Clut::arkRegister() {
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igClut::arkRegister, igClut::getStaticMeta,
                                     getClassMeta, "igPsx2Clut", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__10igPsx2ClutFv);
#endif

igMetaObject* igClut::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igPsx2Clut_k_id;
igMetaField* igPsx2Clut_k_refCount;

void igPsx2Clut::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0};
    static const char* names[] = {"_id", "_refCount"};
    static igMetaField** slots[] = {&igPsx2Clut_k_id, &igPsx2Clut_k_refCount};
    static int offsets[] = {0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = func_0015DB30(meta, first);
    func_0014CB20(field, -1);
    field->_persistent = false;
    func_0015DB30(meta, first + 1)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igClut::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__10igPsx2ClutFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__22igPsx2BlendEquationExtFv);

void igPsx2BlendEquationExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2BlendEquationExt::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2VisualContext::registerClass, NULL};
    func_001918D0();
    igObjectRef list = func_0015E830(false, &_Meta, igBlendEquationExt::arkRegister,
                                     igBlendEquationExt::getStaticMeta, getClassMeta,
                                     "igPsx2BlendEquationExt", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegister__22igPsx2BlendEquationExtFv);
#endif

igMetaObject* igBlendEquationExt::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igPsx2BlendEquationExt_k_context;

void igPsx2BlendEquationExt::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_context"};
    static igMetaField** slots[] = {&igPsx2BlendEquationExt_k_context};
    static int offsets[] = {0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igPsx2VisualContext::_Meta) {
        igPsx2VisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPsx2VisualContext::_Meta;
    field->_refCounted = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__22igPsx2BlendEquationExtFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E5A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E6A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E7B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019E840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019EA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019EAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019EBE0);

int igGenericCapabilityManager::vfunc54() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019EC30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019ED80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019EEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F4C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F970);

int igPsx2VisualContext::vfunc414() {
    return -1;
}

int igPsx2VisualContext::vfunc418() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019FB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019FBC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019FC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019FC70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019FF20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A0310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A0350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A03D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A0890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A0950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A1060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A1070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A1130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A11B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A1930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A19A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A19B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A1B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A1B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A1BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A1FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A2180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A23D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A23E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A2730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A2740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A2750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A27B0);

void igImage::vfuncA4() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A2F10);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3400);

extern "C" bool func_001A3490(IG_GFX_TEXTURE_FORMAT format) {
    return format == IG_GFX_TEXTURE_FORMAT_X_4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A34B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3680);

extern "C" bool func_001A36C0(IG_GFX_TEXTURE_FORMAT format) {
    return format == IG_GFX_TEXTURE_FORMAT_UNINTERPRETED;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A36D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A37D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3870);

void igImage::vfunc78(unsigned int arg) {
    _order = arg;
}

void igImage::vfunc6C(unsigned short y) {
    _py = y;
}

void igImage::vfunc68(unsigned short x) {
    _px = x;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3C90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4030);

/* Image conversion entries for formats that are copied as they are (func_001B7F70's table). */
extern "C" void func_001A4090(void* dst, const void* src, int size) {
    if (dst != src) {
        memmove(dst, src, size);
    }
}

extern "C" void func_001A40B0(void* dst, const void* src, int size) {
    if (dst != src) {
        memmove(dst, src, size);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A40D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4270);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A42F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A43E0);

void igIndexArray::vfunc88() {
}

void igIndexArray::vfunc6C(unsigned int index, unsigned short value) {
    ((unsigned short*)_indexData)[index] = value;
}

void igIndexArray::vfunc70(unsigned int index, unsigned int value) {
    ((unsigned int*)_indexData)[index] = value;
}

void igIndexArray::vfunc74(unsigned int index, unsigned int value) {
    switch (_dataSize) {
    case IG_GFX_INDEX_SIZE_32_BIT:
        vfunc70(index, value);
        break;
    case IG_GFX_INDEX_SIZE_16_BIT:
        vfunc6C((unsigned short)index, value);
        break;
    }
}

unsigned short igIndexArray::vfunc78(unsigned int index) {
    return ((unsigned short*)_indexData)[index];
}

unsigned int igIndexArray::vfunc7C(unsigned int index) {
    return ((unsigned int*)_indexData)[index];
}

unsigned int igIndexArray::vfunc80(unsigned int index) {
    switch (_dataSize) {
    case IG_GFX_INDEX_SIZE_32_BIT:
        return vfunc7C(index);
    case IG_GFX_INDEX_SIZE_16_BIT:
        return vfunc78((unsigned short)index);
    }
    return 0;
}

unsigned short* igIndexArray::vfunc5C(int mode, unsigned int index) {
    return (unsigned short*)_indexData + index;
}

unsigned int* igIndexArray::vfunc60(int mode, unsigned int index) {
    return (unsigned int*)_indexData + index;
}

void igIndexArray::vfunc64() {
}

void igIndexArray::vfunc68() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A47B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4D70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A59D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5A80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5B30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5D70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A5D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A61F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6CE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A6FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A73E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A74B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A75C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A76A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7710);

void igPsx2VertexArray1_1::vfuncE4() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7C00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7C10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7E20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7F50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A80D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A83E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A84C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A85A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A86A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A87E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A88C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8AE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A8B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A9260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A92C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA0E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA1F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA2F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA6B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AA9B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AAAC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AABF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AACB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AAD90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AAFF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB1A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB7A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB8E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AB940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ABCA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ABCB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ABF80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AC0D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AC180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AC690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ACBA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADC40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADCB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADD20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADDC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADE10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADE40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADE70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADEF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001ADF00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AE030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AE0F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AE1B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEC90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AED90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEDA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEDB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEDC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEDE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEDF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEE00);

int igPsx2VisualContext::vfunc30C() {
    return _blendMatricesCount;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEF00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AF480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFAF0);

void igVisualContext::vfunc70() {
}

void igVisualContext::vfunc6C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFDC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFE60);

void igPsx2VisualContext::vfunc230() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B01B0);

igVertexArray2* igPsx2VisualContext::vfunc40C(int index) {
    return _vertexArray2[index];
}

void igPsx2VisualContext::vfunc348(const igMatrix44f& m) {
    _viewMatrixHint = m;
    _viewMatrixDirty = true;
}

void igPsx2VisualContext::vfunc34C(igMatrix44f& m) {
    m = _viewMatrixHint;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B02C0);

void igPrimLengthArray::vfunc60(unsigned int index, unsigned int length) {
    ((unsigned int*)_lengthData)[index] = length;
}

unsigned int igPrimLengthArray::vfunc64(unsigned int index) {
    return ((unsigned int*)_lengthData)[index];
}

unsigned int* igPrimLengthArray::vfunc58(int mode, unsigned int index) {
    return (unsigned int*)_lengthData + index;
}

void igPrimLengthArray::vfunc5C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B03A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B03B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__7igImageFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B05C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B08E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B1240);

int igFileImagePng::vfuncAC() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B1350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B1360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B1420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B1480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B14A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B1500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B15F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B1760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B23F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B25B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B26A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B27E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2AD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2B10);

int igPsx2VisualContext::getRenderDestination() {
    return _currentBuf;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2BC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2BF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2DE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2FF0);

void igPsx2VisualContext::vfunc2DC(int* x, int* y, int* w, int* h) {
    *x = _iViewportX;
    *y = _iViewportY;
    *w = _iViewportW;
    *h = _iViewportH;
}

void igPsx2VisualContext::vfunc2E0(int* x, int* y, int* w, int* h, float* nearZ, float* farZ) {
    *x = _iViewportX;
    *y = _iViewportY;
    *w = _iViewportW;
    *h = _iViewportH;
    *nearZ = _viewportNear;
    *farZ = _viewportFar;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B32A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B32D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3320);

float igPsx2VisualContext::vfunc2CC() {
    return _clearDepth;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3400);

unsigned int igPsx2VisualContext::vfunc2D4() {
    return _clearStencil;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B34A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B34C0);

void igPsx2VisualContext::vfunc2E4(int x, int y, int w, int h) {
    _scissorX = x;
    _scissorY = y;
    _scissorW = w;
    _scissorH = h;
    if (_scissorType == IG_GFX_SCISSOR_TYPE_INDEPENDENT) {
        func_001B34C0(this);
    }
}

void igPsx2VisualContext::vfunc2E8(int* x, int* y, int* w, int* h) {
    *x = _scissorX;
    *y = _scissorY;
    *w = _scissorW;
    *h = _scissorH;
}

void igPsx2VisualContext::vfunc2EC(IG_GFX_SCISSOR_TYPE type) {
    _scissorType = type;
    func_001B34C0(this);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B37A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3E20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B40C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B41C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B41D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B47A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B4840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B53F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B57F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B59A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5A50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5A80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5B10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5B20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5B30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5D50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5ED0);

igVertexArray* igPsx2VisualContext::vfuncEC() {
    return _pVertexArray;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6030);

igIndexArray* igPsx2VisualContext::vfuncF0() {
    return _pIndexArray;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B60E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B69C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6AF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6B30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6F90);

void igPsx2DecalExt::vfunc70(unsigned int offset) {
    _decalOffset = offset;
    func_002614B0(offset * _offsetUnits);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6FB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7080);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B70C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B75D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B79C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7B80);

void igPsx2ImageConvert::vfunc5C() {
}

void igPsx2ImageConvert::vfunc60() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7D60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7E50);

void igPsx2ImageConvert::vfunc70() {
}

void igPsx2ImageConvert::vfunc74() {
}

void igPsx2ImageConvert::vfunc78() {
}

void igPsx2ImageConvert::vfunc7C(unsigned char* data, int count) {
    for (int i = 0; i < count; i++) {
        *data = ((*data & 0xF0) >> 4) | ((*data & 0xF) << 4);
        data++;
    }
}

void igPsx2ImageConvert::vfunc80() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7F30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B83E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B84D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B86F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B87C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B88B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B89B0);

extern "C" void func_001B8A20(void* dst, const void* src, int size) {
    memcpy(dst, src, size);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8A90);

extern "C" void func_001B8AE0(void* dst, const void* src, int size) {
    if (dst != src) {
        memmove(dst, src, size);
    }
}

extern "C" void func_001B8B00(void* dst, const void* src, int size) {
    if (dst != src) {
        memmove(dst, src, size);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B60);

void igPsx2MultiTextureExt::vfunc78() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8E20);

bool igPsx2ScissorExt::vfunc74() {
    return _scissorEnable;
}

void igPsx2ScissorExt::vfunc78(int x, int y, int w, int h) {
    _scissorOrgX = x;
    _scissorOrgY = y;
    _scissorWidth = w;
    _scissorHeight = h;
    func_0023F440(x, y, w, h);
}

void igPsx2ScissorExt::vfunc7C(int* x, int* y, int* w, int* h) {
    *x = _scissorOrgX;
    *y = _scissorOrgY;
    *w = _scissorWidth;
    *h = _scissorHeight;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8F40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9320);

bool igPsx2VisualContext::vfunc124() {
    return _bLightingEnabled;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B93A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B97A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B97C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B98B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9A00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9AF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9F00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA0A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA0E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA1A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA1F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA7A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BA820);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BABC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BABF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BAC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BAD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BAD20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BADF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BAE20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BAE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BB040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BB0F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BB400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BB5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BBC90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BC040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BC3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BC620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BC850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BC9C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCAC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCB20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCB80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCC30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCDF0);

bool igPsx2VisualContext::vfunc1BC() {
    return _bNormalizeNormalsState;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCE60);

bool igPsx2VisualContext::vfunc344() {
    return _bVertexBlendingEnabled;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCEB0);

bool igPsx2VisualContext::vfunc258() {
    return _bBlendingEnabled;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCF60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCF90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCFA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD1D0);

bool igPsx2VisualContext::vfunc35C() {
    return _alphaEnable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD260);

IG_GFX_ALPHA_FUNCTION igPsx2VisualContext::vfunc364() {
    return _alphaFunc;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD2A0);

float igPsx2VisualContext::vfunc36C() {
    return _alphaVal;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD3B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD3C0);

bool igPsx2VisualContext::vfunc374() {
    return _clippingEnable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD4B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD4E0);

IG_GFX_SHADING_MODE igPsx2VisualContext::vfunc384() {
    return _shadingMode;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD560);

bool igPsx2VisualContext::vfunc38C() {
    return _cullFaceEnable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD600);

IG_GFX_CULL_FACE_MODE igPsx2VisualContext::vfunc394() {
    return _cullFaceMode;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD6B0);

bool igPsx2VisualContext::vfunc39C() {
    return _depthTestEnable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD740);

int igPsx2VisualContext::vfunc3A4() {
    return _depthTestFunc;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD860);

bool igPsx2VisualContext::vfunc3AC() {
    return _bDepthWrite;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD8A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD990);

unsigned int igPsx2VisualContext::vfunc27C() {
    return _stencilRefVal;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD9D0);

IG_GFX_STENCIL_FUNCTION igPsx2VisualContext::vfunc284() {
    return _stencilFunc;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDA90);

void igPsx2VisualContext::vfunc28C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAB0);

int igPsx2VisualContext::vfunc294() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAD0);

int igPsx2VisualContext::vfunc29C() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAF0);

int igPsx2VisualContext::vfunc3B4() {
    return _renderMode;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDB80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDBB0);

bool igPsx2VisualContext::vfunc3BC() {
    return _fogEnable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDC30);

float igPsx2VisualContext::vfunc3C4() {
    return _fogDensity;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDCA0);

IG_GFX_FOG_MODE igPsx2VisualContext::vfunc3CC() {
    return _fogMode;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDE00);

float igPsx2VisualContext::vfunc3DC() {
    return _fogNear;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDE70);

float igPsx2VisualContext::vfunc3E4() {
    return _fogFar;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDEE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDF60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDFA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE0D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE9B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BE9D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BEC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BEE70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BEFC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF4B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF5A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BF7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BFC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C0040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C0050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C0090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C0190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C0590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C1050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C1090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C1120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C25B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2820);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2A60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2F50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C2FD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C30B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C30E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C30F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3730);

void igPsx2VisualContext::vfunc1EC() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C39B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C39D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3E40);

int igPsx2VisualContext::vfunc1F8() {
    return _currentTex;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C43B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C45D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C45F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4CE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4D10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4D70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4DF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4FB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C50B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C51C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C54C0);

void igPsx2VisualContext::vfunc1DC() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5700);

#ifdef NON_MATCHING
igMetaObject* igPsx2VisualContext::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__19igPsx2VisualContextFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5840);

void igPsx2VertexArray1_1::vfuncDC() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C58D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5AC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5C10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5C90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5CB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5D30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5D50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C5F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C60A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C60D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C6160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C6180);

void igPsx2VertexArray1_1::vfunc68() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C6400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C64B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C6570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C6610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C6C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C79D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7C20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7C30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C7DE0);

IG_GFX_PIXEL_PIPELINE_MODE igPsx2VisualContext::vfunc240() {
    return _pixelPipelineMode;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C8420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C84F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C8600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C86B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C86C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C86D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C8700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C8800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C8C30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9140);

#ifdef NON_MATCHING
igMetaObject* igPsx2VertexStream::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__18igPsx2VertexStreamFv);
#endif

void igVertexStream::vfunc5C() {
}

#ifdef NON_MATCHING
igMetaObject* igPsx2VertexArray2::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__18igPsx2VertexArray2Fv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2VertexArray1_1::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__20igPsx2VertexArray1_1Fv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2UserUCodeExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__18igPsx2UserUCodeExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2PointSpriteExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__20igPsx2PointSpriteExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2ParticleArray::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__19igPsx2ParticleArrayFv);
#endif

float igParticleArray::vfunc7C() {
    return _currentTime;
}

void igParticleArray::vfunc80(float arg) {
    _particleLifeStart = arg;
}

void igParticleArray::vfunc84(float arg) {
    _particleLifeEnd = arg;
}

float igParticleArray::vfunc88() {
    return _particleLifeStart;
}

#ifdef NON_MATCHING
igMetaObject* igPsx2ScissorExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__16igPsx2ScissorExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2MultiTextureExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__21igPsx2MultiTextureExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2ImageConvert::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__18igPsx2ImageConvertFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2Image::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__11igPsx2ImageFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9330);

#ifdef NON_MATCHING
igMetaObject* igPsx2DecalExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__14igPsx2DecalExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2BlendEquationExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__22igPsx2BlendEquationExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2DisableExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__16igPsx2DisableExtFv);
#endif

void igPsx2VisualContext::vfunc90() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9380);

void igPsx2VisualContext::vfunc98() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93A0);

void igPsx2VisualContext::vfuncA0() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93C0);

void igPsx2VisualContext::vfuncA8() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93E0);

bool igPsx2VisualContext::vfunc1B0() {
    return _materialSpecularState;
}

void igPsx2VisualContext::vfunc1D8() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9430);

void igPsx2VisualContext::vfunc7C() {
}

void igPsx2VisualContext::vfunc80() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9460);

#ifdef NON_MATCHING
igMetaObject* igTgaLoader::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__11igTgaLoaderFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igFileImagePng::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__14igFileImagePngFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPrimLengthArray::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__17igPrimLengthArrayFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVisualContextCapabilityManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__32igVisualContextCapabilityManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVisualContext::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__15igVisualContextFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C94C0);

#ifdef NON_MATCHING
igMetaObject* igVertexArray2Helper::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__20igVertexArray2HelperFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C94E0);

#ifdef NON_MATCHING
igMetaObject* igVertexStream::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__14igVertexStreamFv);
#endif

void igVertexStream::vfunc58() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9560);

#ifdef NON_MATCHING
igMetaObject* igVertexArray2::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__14igVertexArray2Fv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVertexArray1_1::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__16igVertexArray1_1Fv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPrimLengthArray1_1::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__20igPrimLengthArray1_1Fv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPointSpriteExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__16igPointSpriteExtFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C95B0);

#ifdef NON_MATCHING
igMetaObject* igParticleArray::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__15igParticleArrayFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIndexArray::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__12igIndexArrayFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGenericCapabilityManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__26igGenericCapabilityManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igExternalImageEntry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__20igExternalImageEntryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igClut::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__6igClutFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCapabilityManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__19igCapabilityManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendEquationExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__18igBlendEquationExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2Clut::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__10igPsx2ClutFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDecalExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__10igDecalExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDisableExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__12igDisableExtFv);
#endif

int igDisableExt::vfunc70() {
    return -1;
}

#ifdef NON_MATCHING
igMetaObject* igMemoryImage::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__13igMemoryImageFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igImageConvert::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__14igImageConvertFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2IndexArray::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__16igPsx2IndexArrayFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMultiTextureExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__17igMultiTextureExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igScissorExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__12igScissorExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igUserUCodeExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__14igUserUCodeExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2LongList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__14igPsx2LongListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVertexArray::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__13igVertexArrayFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igFileImage::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__11igFileImageFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igImageLoader::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__13igImageLoaderFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igImageUtils::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__12igImageUtilsFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCustomStateCollection::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__23igCustomStateCollectionFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCustomStateCollectionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__27igCustomStateCollectionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCustomStateField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__18igCustomStateFieldFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCustomStateFieldList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__22igCustomStateFieldListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTrackedElementMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__25igTrackedElementMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9770);

#ifdef NON_MATCHING
igMetaObject* igParticleFormat::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__16igParticleFormatFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igContextExt::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__12igContextExtFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVertexData::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__12igVertexDataFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVertexDataList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__16igVertexDataListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVisualContextList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", getMeta__19igVisualContextListFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C97D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C97E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C97F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9810);
