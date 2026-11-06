#include "common.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/igBoolObject.h"
#include "alchemy/igDataList.h"
#include "alchemy/igDataPump.h"
#include "alchemy/igDataPumpFloatLinearInterface.h"
#include "alchemy/igDataPumpFloatSource.h"
#include "alchemy/igDataPumpInfo.h"
#include "alchemy/igDataPumpInterface.h"
#include "alchemy/igDataPumpList.h"
#include "alchemy/igDataPumpManager.h"
#include "alchemy/igDataPumpSource.h"
#include "alchemy/igDataPumpVec3fLinearInterface.h"
#include "alchemy/igDataPumpVec3fSource.h"
#include "alchemy/igDataPumpVec4fBezierInterface.h"
#include "alchemy/igDataPumpVec4fLinearInterface.h"
#include "alchemy/igDataPumpVec4fSource.h"
#include "alchemy/igFloatList.h"
#include "alchemy/igFloatObject.h"
#include "alchemy/igInfo.h"
#include "alchemy/igIntObject.h"
#include "alchemy/igLongList.h"
#include "alchemy/igLongStack.h"
#include "alchemy/igMatrixObject.h"
#include "alchemy/igMatrixObjectList.h"
#include "alchemy/igMatrixStack.h"
#include "alchemy/igNonRefCountedMatrixObjectList.h"
#include "alchemy/igNonRefCountedObjectList.h"
#include "alchemy/igNonRefCountedObjectStack.h"
#include "alchemy/igObject.h"
#include "alchemy/igVec3fList.h"
#include "alchemy/igVec4fList.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* func_00103700();
extern "C" igMetaObject* func_00107F30();
extern "C" igObjectRef func_0011F6F0();
extern "C" igObjectRef func_0015F280();
extern "C" void func_00238790();
/* tools/alchemy_twins.py: end */

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_00238790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__11igLongStackFv);

void igLongStack::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLongStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igLongStack", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__11igLongStackFv);
#endif

igMetaObject* igLongStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__11igLongStackFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__26igNonRefCountedObjectStackFv);

void igNonRefCountedObjectStack::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNonRefCountedObjectStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedObjectStack", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__26igNonRefCountedObjectStackFv);
#endif

igMetaObject* igNonRefCountedObjectStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__26igNonRefCountedObjectStackFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__13igMatrixStackFv);

void igMatrixStack::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMatrixStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igMatrixStack",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__13igMatrixStackFv);
#endif

igMetaObject* igMatrixStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__13igMatrixStackFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__31igNonRefCountedMatrixObjectListFv);

void igNonRefCountedMatrixObjectList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNonRefCountedMatrixObjectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObject::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedMatrixObjectList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__31igNonRefCountedMatrixObjectListFv);
#endif

igMetaObject* igNonRefCountedMatrixObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igMatrixObjectList::instantiateVtable() {
    igMatrixObjectList* object = new (NULL) igMatrixObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrixObjectList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMatrixObjectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObject::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMatrixObjectList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__18igMatrixObjectListFv);
#endif

igMetaObject* igMatrixObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMatrixObject* igMatrixObject::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMatrixObject*)func_0015D620(_Meta, pool);
}

void* igMatrixObject::instantiateVtable() {
    igMatrixObject* object = new (NULL) igMatrixObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrixObject::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMatrixObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMatrixObject", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__14igMatrixObjectFv);
#endif

igMetaObject* igMatrixObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__14igMatrixObjectFv);

void* igIntObject::instantiateVtable() {
    igIntObject* object = new (NULL) igIntObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntObject::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIntObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igIntObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__11igIntObjectFv);
#endif

igMetaObject* igIntObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__11igIntObjectFv);

void* igFloatObject::instantiateVtable() {
    igFloatObject* object = new (NULL) igFloatObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFloatObject::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFloatObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igFloatObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__13igFloatObjectFv);
#endif

igMetaObject* igFloatObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__13igFloatObjectFv);

void* igDataPumpVec4fSource::instantiateVtable() {
    igDataPumpVec4fSource* object = new (NULL) igDataPumpVec4fSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec4fSource::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpVec4fSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec4fList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__21igDataPumpVec4fSourceFv);
#endif

igMetaObject* igDataPumpVec4fSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDataPumpSource::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__21igDataPumpVec4fSourceFv);

igDataPumpVec4fLinearInterface* igDataPumpVec4fLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec4fLinearInterface*)func_0015D620(_Meta, pool);
}

void* igDataPumpVec4fLinearInterface::instantiateVtable() {
    igDataPumpVec4fLinearInterface* object = new (NULL) igDataPumpVec4fLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec4fLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpVec4fLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec4fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fLinearInterface", 0x1C, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__30igDataPumpVec4fLinearInterfaceFv);
#endif

igMetaObject* igDataPumpVec4fLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDataPumpInterface::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__30igDataPumpVec4fLinearInterfaceFv);

igDataPumpVec4fBezierInterface* igDataPumpVec4fBezierInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec4fBezierInterface*)func_0015D620(_Meta, pool);
}

void* igDataPumpVec4fBezierInterface::instantiateVtable() {
    igDataPumpVec4fBezierInterface* object = new (NULL) igDataPumpVec4fBezierInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec4fBezierInterface::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpVec4fBezierInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec4fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fBezierInterface", 0x1C, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__30igDataPumpVec4fBezierInterfaceFv);
#endif

igMetaObject* igDataPumpVec4fBezierInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__30igDataPumpVec4fBezierInterfaceFv);

void* igDataPumpVec3fSource::instantiateVtable() {
    igDataPumpVec3fSource* object = new (NULL) igDataPumpVec3fSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec3fSource::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpVec3fSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec3fList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpVec3fSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__21igDataPumpVec3fSourceFv);
#endif

igMetaObject* igDataPumpVec3fSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__21igDataPumpVec3fSourceFv);

igDataPumpVec3fLinearInterface* igDataPumpVec3fLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec3fLinearInterface*)func_0015D620(_Meta, pool);
}

void* igDataPumpVec3fLinearInterface::instantiateVtable() {
    igDataPumpVec3fLinearInterface* object = new (NULL) igDataPumpVec3fLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec3fLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpVec3fLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec3fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec3fLinearInterface", 0x18, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__30igDataPumpVec3fLinearInterfaceFv);
#endif

igMetaObject* igDataPumpVec3fLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__30igDataPumpVec3fLinearInterfaceFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023A980);

void* igDataPumpSource::instantiateVtable() {
    igDataPumpSource* object = new (NULL) igDataPumpSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpSource::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLongList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataPumpSource", 0x30, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__16igDataPumpSourceFv);
#endif

igMetaObject* igDataPumpSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__16igDataPumpSourceFv);

igDataPumpManager* igDataPumpManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpManager*)func_0015D620(_Meta, pool);
}

void* igDataPumpManager::instantiateVtable() {
    igDataPumpManager* object = new (NULL) igDataPumpManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataPumpManager", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__17igDataPumpManagerFv);
#endif

igMetaObject* igDataPumpManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__17igDataPumpManagerFv);

void* igDataPumpList::instantiateVtable() {
    igDataPumpList* object = new (NULL) igDataPumpList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPump::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igDataPumpList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__14igDataPumpListFv);
#endif

igMetaObject* igDataPumpList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igDataPumpInterface::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpInterface::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataPumpInterface", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__19igDataPumpInterfaceFv);
#endif

igMetaObject* igDataPumpInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igDataPumpInfo* igDataPumpInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpInfo*)func_0015D620(_Meta, pool);
}

void* igDataPumpInfo::instantiateVtable() {
    igDataPumpInfo* object = new (NULL) igDataPumpInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igDataPumpInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__14igDataPumpInfoFv);
#endif

igMetaObject* igDataPumpInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__14igDataPumpInfoFv);

void* igDataPumpFloatSource::instantiateVtable() {
    igDataPumpFloatSource* object = new (NULL) igDataPumpFloatSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpFloatSource::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpFloatSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFloatList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpFloatSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__21igDataPumpFloatSourceFv);
#endif

igMetaObject* igDataPumpFloatSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__21igDataPumpFloatSourceFv);

igDataPumpFloatLinearInterface* igDataPumpFloatLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpFloatLinearInterface*)func_0015D620(_Meta, pool);
}

void* igDataPumpFloatLinearInterface::instantiateVtable() {
    igDataPumpFloatLinearInterface* object = new (NULL) igDataPumpFloatLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpFloatLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPumpFloatLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpFloatSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpFloatLinearInterface", 0x10, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__30igDataPumpFloatLinearInterfaceFv);
#endif

igMetaObject* igDataPumpFloatLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__30igDataPumpFloatLinearInterfaceFv);

igDataPump* igDataPump::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPump*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__10igDataPumpFv);

void igDataPump::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataPump::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpInterface::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataPump", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__10igDataPumpFv);
#endif

igMetaObject* igDataPump::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__10igDataPumpFv);

void* igBoolObject::instantiateVtable() {
    igBoolObject* object = new (NULL) igBoolObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBoolObject::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBoolObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igBoolObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegister__12igBoolObjectFv);
#endif

igMetaObject* igBoolObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__12igBoolObjectFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C4B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C7A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C820);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C8F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023C940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023CA30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023CAB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023CB30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023CBB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023CBF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D0D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D0E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D2A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D2F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D7B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D8D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D9D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023D9F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DA30);

#ifdef NON_MATCHING
igMetaObject* igDataPumpVec4fLinearInterface::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__30igDataPumpVec4fLinearInterfaceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpVec4fBezierInterface::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__30igDataPumpVec4fBezierInterfaceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpVec3fLinearInterface::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__30igDataPumpVec3fLinearInterfaceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpFloatLinearInterface::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__30igDataPumpFloatLinearInterfaceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPump::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__10igDataPumpFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBoolObject::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__12igBoolObjectFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpFloatSource::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__21igDataPumpFloatSourceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__14igDataPumpInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__14igDataPumpListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__17igDataPumpManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpVec3fSource::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__21igDataPumpVec3fSourceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpInterface::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__19igDataPumpInterfaceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpVec4fSource::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__21igDataPumpVec4fSourceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataPumpSource::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__16igDataPumpSourceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igFloatObject::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__13igFloatObjectFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIntObject::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__11igIntObjectFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMatrixObject::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__14igMatrixObjectFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMatrixObjectList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__18igMatrixObjectListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNonRefCountedMatrixObjectList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__31igNonRefCountedMatrixObjectListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMatrixStack::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__13igMatrixStackFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLongStack::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getMeta__11igLongStackFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DBA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DBB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DBC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DBF0);
