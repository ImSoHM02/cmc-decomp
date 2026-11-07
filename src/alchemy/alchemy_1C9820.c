#include "common.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/igAABox.h"
#include "alchemy/igContainsFunctionList.h"
#include "alchemy/igContainsRayFunctionList.h"
#include "alchemy/igContainsVecFunctionList.h"
#include "alchemy/igDataList.h"
#include "alchemy/igEmptyFunctionList.h"
#include "alchemy/igExtendByFunctionList.h"
#include "alchemy/igExtendByRayFunctionList.h"
#include "alchemy/igExtendByVecFunctionList.h"
#include "alchemy/igGetCenterFunctionList.h"
#include "alchemy/igIntersectionFunctionList.h"
#include "alchemy/igIsEmptyFunctionList.h"
#include "alchemy/igMatrix44fList.h"
#include "alchemy/igMatrix44fMetaField.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igObject.h"
#include "alchemy/igPlane.h"
#include "alchemy/igQuaternionfList.h"
#include "alchemy/igRay.h"
#include "alchemy/igRayIntersectionFunctionList.h"
#include "alchemy/igRayList.h"
#include "alchemy/igSphere.h"
#include "alchemy/igTransformFunctionList.h"
#include "alchemy/igVec2fList.h"
#include "alchemy/igVec2fMetaField.h"
#include "alchemy/igVec3fList.h"
#include "alchemy/igVec3fListList.h"
#include "alchemy/igVec3fMetaField.h"
#include "alchemy/igVec4fArrayMetaField.h"
#include "alchemy/igVec4fList.h"
#include "alchemy/igVec4fMetaField.h"
#include "alchemy/igVec4ucList.h"
#include "alchemy/igVec4ucMetaField.h"
#include "alchemy/igVectorBlending.h"
#include "alchemy/igVectorMorphing.h"
#include "alchemy/igVolume.h"
#include "alchemy/igVolumeList.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* func_00103700();
extern "C" igMetaObject* func_00107F30();
extern "C" igObjectRef func_0011F6F0();
extern "C" igObjectRef func_0015F280();
extern "C" void func_001CF120();
extern "C" void func_001CF2B0();
extern "C" void func_001CF6C0();
extern "C" void func_001CF880();
extern "C" void func_001CFA90();
extern "C" void func_001CFD60();
extern "C" void func_001D00B0();
extern "C" void func_001D0380();
extern "C" void func_001D0610();
extern "C" void func_001D0930();
extern "C" void func_001D1020();
extern "C" void func_001D1270();
extern "C" void func_001D3FA0();
/* tools/alchemy_twins.py: end */

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9820);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9C90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9F30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9F40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001C9FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA240);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA7E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CA7F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CAB00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CAB20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CABA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CABB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CAEE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CB1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CB500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CB790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CBAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CBDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CC100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CC450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CC640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CC6A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CC6B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CC920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CCBB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CCE50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CD110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CD3A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CD6D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CDA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CDD50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CE0A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CE360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CE690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CE9E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CED40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CF0C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CF120);

void igVolume::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVolume::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igVolume", 0x8, NULL, NULL, arkRegisterFields, func_001CF2B0,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__8igVolumeFv);
#endif

igMetaObject* igVolume::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__8igVolumeFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CF2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CF2E0);

igVolumeList* igVolumeList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVolumeList*)func_0015D620(_Meta, pool);
}

void* igVolumeList::instantiateVtable() {
    igVolumeList* object = new (NULL) igVolumeList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVolumeList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVolumeList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVolume::registerClass, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igVolumeList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__12igVolumeListFv);
#endif

igMetaObject* igVolumeList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igVectorMorphing::instantiateVtable() {
    igVectorMorphing* object = new (NULL) igVectorMorphing;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVectorMorphing::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVectorMorphing::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igVectorMorphing", 0x8, instantiateVtable, NULL, NULL,
                                     func_001CF6C0, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__16igVectorMorphingFv);
#endif

igMetaObject* igVectorMorphing::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CF6C0);

void* igVectorBlending::instantiateVtable() {
    igVectorBlending* object = new (NULL) igVectorBlending;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVectorBlending::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVectorBlending::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igVectorBlending", 0x8, instantiateVtable, NULL, NULL,
                                     func_001CF880, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__16igVectorBlendingFv);
#endif

igMetaObject* igVectorBlending::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CF880);

void* igVec4ucMetaField::instantiateVtable() {
    igVec4ucMetaField* object = new (NULL) igVec4ucMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec4ucMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec4ucMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001CFA90, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igVec4ucMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__17igVec4ucMetaFieldFv);
#endif

igMetaObject* igVec4ucMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CFA90);

igVec4fMetaField* igVec4fMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec4fMetaField*)func_0015D620(_Meta, pool);
}

void* igVec4fMetaField::instantiateVtable() {
    igVec4fMetaField* object = new (NULL) igVec4fMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec4fMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec4fMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001CFD60, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igVec4fMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__16igVec4fMetaFieldFv);
#endif

igMetaObject* igVec4fMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001CFD60);

void* igVec4fArrayMetaField::instantiateVtable() {
    igVec4fArrayMetaField* object = new (NULL) igVec4fArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec4fArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec4fArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001D00B0, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igVec4fMetaField::arkRegister,
                                     igVec4fMetaField::getStaticMeta, getClassMeta,
                                     "igVec4fArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__21igVec4fArrayMetaFieldFv);
#endif

igMetaObject* igVec4fArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igVec4fMetaField::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__21igVec4fArrayMetaFieldFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D00B0);

igVec3fMetaField* igVec3fMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec3fMetaField*)func_0015D620(_Meta, pool);
}

void* igVec3fMetaField::instantiateVtable() {
    igVec3fMetaField* object = new (NULL) igVec3fMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec3fMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec3fMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001D0380, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igVec3fMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__16igVec3fMetaFieldFv);
#endif

igMetaObject* igVec3fMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D0380);

void* igVec2fMetaField::instantiateVtable() {
    igVec2fMetaField* object = new (NULL) igVec2fMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec2fMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec2fMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001D0610, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igVec2fMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__16igVec2fMetaFieldFv);
#endif

igMetaObject* igVec2fMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D0610);

void* igSphere::instantiateVtable() {
    igSphere* object = new (NULL) igSphere;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igSphere::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSphere::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igVolume::arkRegister, igVolume::getStaticMeta,
                                     getClassMeta, "igSphere", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, func_001D0930, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__8igSphereFv);
#endif

igMetaObject* igSphere::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igVolume::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__8igSphereFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D0930);

void* igRayList::instantiateVtable() {
    igRayList* object = new (NULL) igRayList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRayList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRayList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRay::registerClass, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igRayList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__9igRayListFv);
#endif

igMetaObject* igRayList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igRay* igRay::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRay*)func_0015D620(_Meta, pool);
}

void* igRay::instantiateVtable() {
    igRay* object = new (NULL) igRay;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRay::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRay::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igRay", 0x24, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__5igRayFv);
#endif

igMetaObject* igRay::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__5igRayFv);

void* igPlane::instantiateVtable() {
    igPlane* object = new (NULL) igPlane;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPlane::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPlane::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igVolume::arkRegister, igVolume::getStaticMeta,
                                     getClassMeta, "igPlane", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, func_001D1020, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__7igPlaneFv);
#endif

igMetaObject* igPlane::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__7igPlaneFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D1020);

igMatrix44fMetaField* igMatrix44fMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMatrix44fMetaField*)func_0015D620(_Meta, pool);
}

void* igMatrix44fMetaField::instantiateVtable() {
    igMatrix44fMetaField* object = new (NULL) igMatrix44fMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrix44fMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMatrix44fMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001D1270, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igMatrix44fMetaField", 0x34, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__20igMatrix44fMetaFieldFv);
#endif

igMetaObject* igMatrix44fMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D1270);

igGetCenterFunctionList* igGetCenterFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGetCenterFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__23igGetCenterFunctionListFv);

void igGetCenterFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGetCenterFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igGetCenterFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__23igGetCenterFunctionListFv);
#endif

igMetaObject* igGetCenterFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igIsEmptyFunctionList* igIsEmptyFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIsEmptyFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__21igIsEmptyFunctionListFv);

void igIsEmptyFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIsEmptyFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igIsEmptyFunctionList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__21igIsEmptyFunctionListFv);
#endif

igMetaObject* igIsEmptyFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igEmptyFunctionList* igEmptyFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igEmptyFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__19igEmptyFunctionListFv);

void igEmptyFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igEmptyFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igEmptyFunctionList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__19igEmptyFunctionListFv);
#endif

igMetaObject* igEmptyFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igTransformFunctionList* igTransformFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTransformFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__23igTransformFunctionListFv);

void igTransformFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTransformFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igTransformFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__23igTransformFunctionListFv);
#endif

igMetaObject* igTransformFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igContainsVecFunctionList* igContainsVecFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContainsVecFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__25igContainsVecFunctionListFv);

void igContainsVecFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContainsVecFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igContainsVecFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__25igContainsVecFunctionListFv);
#endif

igMetaObject* igContainsVecFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igExtendByVecFunctionList* igExtendByVecFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igExtendByVecFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__25igExtendByVecFunctionListFv);

void igExtendByVecFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igExtendByVecFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igExtendByVecFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__25igExtendByVecFunctionListFv);
#endif

igMetaObject* igExtendByVecFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igContainsRayFunctionList* igContainsRayFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContainsRayFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__25igContainsRayFunctionListFv);

void igContainsRayFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContainsRayFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igContainsRayFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__25igContainsRayFunctionListFv);
#endif

igMetaObject* igContainsRayFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igExtendByRayFunctionList* igExtendByRayFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igExtendByRayFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__25igExtendByRayFunctionListFv);

void igExtendByRayFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igExtendByRayFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igExtendByRayFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__25igExtendByRayFunctionListFv);
#endif

igMetaObject* igExtendByRayFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igRayIntersectionFunctionList* igRayIntersectionFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRayIntersectionFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__29igRayIntersectionFunctionListFv);

void igRayIntersectionFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRayIntersectionFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igRayIntersectionFunctionList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__29igRayIntersectionFunctionListFv);
#endif

igMetaObject* igRayIntersectionFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igContainsFunctionList* igContainsFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContainsFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__22igContainsFunctionListFv);

void igContainsFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContainsFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igContainsFunctionList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__22igContainsFunctionListFv);
#endif

igMetaObject* igContainsFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igExtendByFunctionList* igExtendByFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igExtendByFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__22igExtendByFunctionListFv);

void igExtendByFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igExtendByFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igExtendByFunctionList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__22igExtendByFunctionListFv);
#endif

igMetaObject* igExtendByFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igIntersectionFunctionList* igIntersectionFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntersectionFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", instantiateVtable__26igIntersectionFunctionListFv);

void igIntersectionFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIntersectionFunctionList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igIntersectionFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__26igIntersectionFunctionListFv);
#endif

igMetaObject* igIntersectionFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igMatrix44fList::instantiateVtable() {
    igMatrix44fList* object = new (NULL) igMatrix44fList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrix44fList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMatrix44fList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igMatrix44fList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__15igMatrix44fListFv);
#endif

igMetaObject* igMatrix44fList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__15igMatrix44fListFv);

igQuaternionfList* igQuaternionfList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igQuaternionfList*)func_0015D620(_Meta, pool);
}

void* igQuaternionfList::instantiateVtable() {
    igQuaternionfList* object = new (NULL) igQuaternionfList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igQuaternionfList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igQuaternionfList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igQuaternionfList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__17igQuaternionfListFv);
#endif

igMetaObject* igQuaternionfList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__17igQuaternionfListFv);

igVec4ucList* igVec4ucList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec4ucList*)func_0015D620(_Meta, pool);
}

void* igVec4ucList::instantiateVtable() {
    igVec4ucList* object = new (NULL) igVec4ucList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec4ucList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec4ucList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igVec4ucList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__12igVec4ucListFv);
#endif

igMetaObject* igVec4ucList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__12igVec4ucListFv);

void* igVec4fList::instantiateVtable() {
    igVec4fList* object = new (NULL) igVec4fList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec4fList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec4fList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igVec4fList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__11igVec4fListFv);
#endif

igMetaObject* igVec4fList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__11igVec4fListFv);

void* igVec3fListList::instantiateVtable() {
    igVec3fListList* object = new (NULL) igVec3fListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec3fListList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec3fListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec3fList::registerClass, NULL};
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igVec3fListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__15igVec3fListListFv);
#endif

igMetaObject* igVec3fListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igVec3fList* igVec3fList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec3fList*)func_0015D620(_Meta, pool);
}

void* igVec3fList::instantiateVtable() {
    igVec3fList* object = new (NULL) igVec3fList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec3fList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec3fList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igVec3fList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__11igVec3fListFv);
#endif

igMetaObject* igVec3fList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__11igVec3fListFv);

igVec2fList* igVec2fList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVec2fList*)func_0015D620(_Meta, pool);
}

void* igVec2fList::instantiateVtable() {
    igVec2fList* object = new (NULL) igVec2fList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVec2fList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVec2fList::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igVec2fList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__11igVec2fListFv);
#endif

igMetaObject* igVec2fList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__11igVec2fListFv);

igAABox* igAABox::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAABox*)func_0015D620(_Meta, pool);
}

void* igAABox::instantiateVtable() {
    igAABox* object = new (NULL) igAABox;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAABox::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAABox::arkRegister() {
    func_001CF120();
    igObjectRef list = func_0015E830(false, &_Meta, igVolume::arkRegister, igVolume::getStaticMeta,
                                     getClassMeta, "igAABox", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, func_001D3FA0, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegister__7igAABoxFv);
#endif

igMetaObject* igAABox::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", arkRegisterFields__7igAABoxFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D3FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D3FB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D41C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D43A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D46C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4D50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4E50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D4FB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D50B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D55A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5AE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5B50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5D60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5D70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D5FB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D60B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D62A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D63A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D66B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D67F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D68A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D68F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D69E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D69F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6A00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6AF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6C10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6E20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D6FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D70A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D71A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D71F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D73B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D74A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D77B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D79A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7AE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7AF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7C70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7C80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7C90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7D10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7E80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D7F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D80B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D81A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D83D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8B50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8BB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8BC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8BF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8C00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D8EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D90E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D91E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D92A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D92C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D92E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D94B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D94F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D95B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D95F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9670);

#ifdef NON_MATCHING
igMetaObject* igVolume::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__8igVolumeFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D96C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D97D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D99C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9B10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9D70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001D9F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA0B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA0D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA0F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA4B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA6A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DA910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DAA00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DAAB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DAB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DACB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DAFD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DB2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DB3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DB640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DB710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DB7E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DB8C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DB9E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DBAC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DBCE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DBE00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DBED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DBF80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC0A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC4A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC4E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC520);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC5D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC7C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DC8D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DCC60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD4B0);

#ifdef NON_MATCHING
igMetaObject* igVec4ucMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__17igVec4ucMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD570);

#ifdef NON_MATCHING
igMetaObject* igVec4fMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__16igVec4fMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD590);

#ifdef NON_MATCHING
igMetaObject* igVec4fArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__21igVec4fArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD5B0);

#ifdef NON_MATCHING
igMetaObject* igVec3fMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__16igVec3fMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD5D0);

#ifdef NON_MATCHING
igMetaObject* igVec2fMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__16igVec2fMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD5F0);

#ifdef NON_MATCHING
igMetaObject* igMatrix44fMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__20igMatrix44fMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD610);

#ifdef NON_MATCHING
igMetaObject* igAABox::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__7igAABoxFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVec2fList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__11igVec2fListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVec3fListList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__15igVec3fListListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVec4fList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__11igVec4fListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVec4ucList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__12igVec4ucListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igQuaternionfList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__17igQuaternionfListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMatrix44fList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__15igMatrix44fListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIntersectionFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__26igIntersectionFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igExtendByFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__22igExtendByFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igContainsFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__22igContainsFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRayIntersectionFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__29igRayIntersectionFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igExtendByRayFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__25igExtendByRayFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igContainsRayFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__25igContainsRayFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igExtendByVecFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__25igExtendByVecFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igContainsVecFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__25igContainsVecFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTransformFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__23igTransformFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igEmptyFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__19igEmptyFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIsEmptyFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__21igIsEmptyFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGetCenterFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__23igGetCenterFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPlane::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__7igPlaneFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRay::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__5igRayFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRayList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__9igRayListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igSphere::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__8igSphereFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVectorBlending::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__16igVectorBlendingFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVectorMorphing::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__16igVectorMorphingFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVolumeList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", getMeta__12igVolumeListFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD7C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD7E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD7F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD820);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD8A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD8B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD8C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD8D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD8E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD8F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD9C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DD9F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDA50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDAB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDB40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDBA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDBD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1C9820", func_001DDC00);
