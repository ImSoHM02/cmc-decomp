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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001911B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001912D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191330);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001913F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001914B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001915D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001916F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001917B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001918D0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__32igVisualContextCapabilityManagerFv);

igVisualContextList* igVisualContextList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVisualContextList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", instantiateVtable__19igVisualContextListFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191E80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00191EC0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__20igVertexArray2HelperFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00192C20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00192C80);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00193370);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00193B00);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igUserUCodeExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__12igScissorExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001945D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00194630);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00195230);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00195660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001956C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00195720);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__17igMultiTextureExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igLineWidthExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__14igImageConvertFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00196850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00196860);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00196B20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00196BB0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__18igCustomStateFieldFv);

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

void* igCustomStateCollection::instantiateVtable() {
    igCustomStateCollection* object = new (NULL) igCustomStateCollection;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__23igCustomStateCollectionFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__12igDisableExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__10igDecalExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__18igBlendEquationExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00199210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_00199270);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001999F0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019AF70);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__18igPsx2VertexArray2Fv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__20igPsx2PointSpriteExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019C990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__19igPsx2ParticleArrayFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019CA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019CAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019CB40);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__16igPsx2IndexArrayFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__18igPsx2ImageConvertFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__11igPsx2ImageFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__16igPsx2DisableExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__10igPsx2ClutFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", arkRegisterFields__22igPsx2BlendEquationExtFv);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019EC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019EC30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019ED80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019EEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F4C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019F970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019FB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_0019FB80);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A2F00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A2F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A33F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A34B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A36C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A36D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A37D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A3C90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A40B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A40D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A42F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A43E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A45A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A45C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A45E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A46E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A46F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A4710);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001A7930);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEEF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AEF00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AF480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFAF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFCF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFD00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFDC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001AFE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B01B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B01E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B01F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B02C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0330);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B0380);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B1340);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2B50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2BC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2BF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2DE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B2FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B30A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B30D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B32A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B32D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B33F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B34A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B34C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B3790);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B5F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B60D0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B6FA0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7C40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7D60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7E50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B7F20);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8AE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8E20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8F40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B8FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001B9390);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCE50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCEA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCF20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCF60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCF90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCFA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BCFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD1D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD2A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD2D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD3B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD4B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD4E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD6A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD6B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD8A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD9C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BD9D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDA90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDAF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDB80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDBB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDC30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDC90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDCA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDD00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDE00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDE70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001BDED0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C39B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C39D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C3E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C4240);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C56F0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C58C0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C63F0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C8410);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9250);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C92B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C92C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C92D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C92E0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C93F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9450);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9550);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1911B0", func_001C9660);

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
