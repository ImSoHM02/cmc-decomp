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

#include "alchemy/__internalObjectList.h"
#include "alchemy/igEnumMetaField.h"
#include "alchemy/igMemoryRefMetaField.h"
#include "alchemy/igLongMetaField.h"
#include "alchemy/igMatrix44fMetaField.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igObjectRefMetaField.h"
#include "alchemy/igVec3fMetaField.h"
#include "alchemy/igVec4fMetaField.h"

/* Meta-field factories of other files (names unknown yet; alchemy_18D5C0 names the same). */
extern "C" igMetaField* func_0011EDB0(); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_001252B0(); /* makes an igIntMetaField */
extern "C" igMetaField* func_00127010(); /* makes an igFloatMetaField */
extern "C" igMetaField* func_00128E30(); /* makes an igEnumMetaField */
extern "C" igMetaField* func_0011AAF0(); /* makes an igStringMetaField */
extern "C" igMetaField* func_0012FF10(); /* makes an igBoolMetaField */
/* Default values of meta-fields (int, string, enum). */
extern "C" void func_0014CB20(igMetaField* field, int value);
extern "C" void func_0016A420(igMetaField* field, const char* value);
extern "C" void func_0013F9F0(igMetaField* field, int* value);
/* A class's meta-field by name (0x15DB50), a copy of a meta-field (0x160A90, the flag is 1 at
   every call) and the replacement of a class's field index by another (0x15DAA0). */
extern "C" igMetaField* func_0015DB50(igMetaObject* meta, const char* name);
extern "C" igMetaField* func_00160A90(igMetaField* field, bool deep);
extern "C" void func_0015DAA0(igMetaObject* meta, int index, igMetaField* field);
/* The prototype fields of igLongMetaField, igObjectRefMetaField and igMatrix44fMetaField, set up
   by their registerClass (the word after each class's _Meta). */
extern "C" igMetaField* D_0046FC30;
extern "C" igMetaField* D_0046F798;
extern "C" igMetaField* D_00472648;
/* Whether a meta derives from another (0x15DE80, name unknown). */
extern "C" bool func_0015DE80(igMetaObject* meta, igMetaObject* base);
/* include/stdio.h has no extern "C" guard. */
extern "C" int printf(const char* format, ...);
/* A registered class's meta by name (0x15E060). */
extern "C" igMetaObject* func_0015E060(const char* name);
/* Appends an object to an igObjectList (0x161B00). */
extern "C" void func_00161B00(igObjectList* list, igObject* object);
/* The interfaces' _tmp field slots (set by func_0015DBF0, read by vfunc54). */
extern igMetaField* igDataPumpVec4fLinearInterface_k_tmp;
extern igMetaField* igDataPumpVec4fBezierInterface_k_tmp;
extern igMetaField* igDataPumpVec3fLinearInterface_k_tmp;
extern igMetaField* igDataPumpFloatLinearInterface_k_tmp;
/* Builds an igMetaEnum from its name, member names and values (0x15BF90). */
extern "C" igMetaEnum* func_0015BF90(const char* name, const char** names, int* values,
                                     int count);

#ifdef NON_MATCHING
/* The file's module-init flag (0x46EA88). */
static bool sModuleInitialised;

extern "C" void func_00238790() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_00238790);
#endif

#ifdef NON_MATCHING
void* igLongStack::instantiateVtable() {
    igLongStack* object = new (NULL) igLongStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__11igLongStackFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igLongStack_k_data;

void igLongStack::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046FC30) {
        igLongMetaField::registerClass();
    }
    field->_memType = D_0046FC30;
    field->_memSize = 0;
    field->_externalEnumStorage = &igLongStack_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__11igLongStackFv);
#endif

#ifdef NON_MATCHING
void* igNonRefCountedObjectStack::instantiateVtable() {
    igNonRefCountedObjectStack* object = new (NULL) igNonRefCountedObjectStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__26igNonRefCountedObjectStackFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igNonRefCountedObjectStack_k_data;

void igNonRefCountedObjectStack::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F798) {
        igObjectRefMetaField::registerClass();
    }
    field->_memType = D_0046F798;
    field->_memSize = 0;
    field->_refCounted = false;
    field->_externalEnumStorage = &igNonRefCountedObjectStack_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__26igNonRefCountedObjectStackFv);
#endif

#ifdef NON_MATCHING
void* igMatrixStack::instantiateVtable() {
    igMatrixStack* object = new (NULL) igMatrixStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__13igMatrixStackFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMatrixStack_k_data;

void igMatrixStack::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    field->_memType = D_00472648;
    field->_memSize = 0;
    field->_externalEnumStorage = &igMatrixStack_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__13igMatrixStackFv);
#endif

#ifdef NON_MATCHING
void* igNonRefCountedMatrixObjectList::instantiateVtable() {
    igNonRefCountedMatrixObjectList* object = new (NULL) igNonRefCountedMatrixObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__31igNonRefCountedMatrixObjectListFv);
#endif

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

#ifdef NON_MATCHING
void* igMatrixObjectList::instantiateVtable() {
    igMatrixObjectList* object = new (NULL) igMatrixObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__18igMatrixObjectListFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMatrixObject_k_m;

void igMatrixObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool};
    static const char* names[] = {"_m"};
    static igMetaField** slots[] = {&igMatrixObject_k_m};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__14igMatrixObjectFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igIntObject_k_value;

void igIntObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_value"};
    static igMetaField** slots[] = {&igIntObject_k_value};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__11igIntObjectFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igFloatObject_k_value;

void igFloatObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00127010};
    static const char* names[] = {"_value"};
    static igMetaField** slots[] = {&igFloatObject_k_value};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__13igFloatObjectFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpVec4fSource_k_v4fList;

void igDataPumpVec4fSource::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_v4fList"};
    static igMetaField** slots[] = {&igDataPumpVec4fSource_k_v4fList};
    static int offsets[] = {0x30};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVec4fList::_Meta) {
        igVec4fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec4fList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__21igDataPumpVec4fSourceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpVec4fLinearInterface_k_tmp;
igMetaField* igDataPumpVec4fLinearInterface_k_source;

void igDataPumpVec4fLinearInterface::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, func_0011EDB0};
    static const char* names[] = {"_tmp", "_source"};
    static igMetaField** slots[] = {
        &igDataPumpVec4fLinearInterface_k_tmp,
        &igDataPumpVec4fLinearInterface_k_source,
    };
    static int offsets[] = {8, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igDataPumpVec4fSource::_Meta) {
        igDataPumpVec4fSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpVec4fSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__30igDataPumpVec4fLinearInterfaceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpVec4fBezierInterface_k_tmp;
igMetaField* igDataPumpVec4fBezierInterface_k_source;

void igDataPumpVec4fBezierInterface::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, func_0011EDB0};
    static const char* names[] = {"_tmp", "_source"};
    static igMetaField** slots[] = {
        &igDataPumpVec4fBezierInterface_k_tmp,
        &igDataPumpVec4fBezierInterface_k_source,
    };
    static int offsets[] = {8, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igDataPumpVec4fSource::_Meta) {
        igDataPumpVec4fSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpVec4fSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__30igDataPumpVec4fBezierInterfaceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpVec3fSource_k_v3fList;

void igDataPumpVec3fSource::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_v3fList"};
    static igMetaField** slots[] = {&igDataPumpVec3fSource_k_v3fList};
    static int offsets[] = {0x30};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__21igDataPumpVec3fSourceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpVec3fLinearInterface_k_tmp;
igMetaField* igDataPumpVec3fLinearInterface_k_source;

void igDataPumpVec3fLinearInterface::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_0011EDB0};
    static const char* names[] = {"_tmp", "_source"};
    static igMetaField** slots[] = {
        &igDataPumpVec3fLinearInterface_k_tmp,
        &igDataPumpVec3fLinearInterface_k_source,
    };
    static int offsets[] = {8, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igDataPumpVec3fSource::_Meta) {
        igDataPumpVec3fSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpVec3fSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__30igDataPumpVec3fLinearInterfaceFv);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sTimeModeMetaEnum;

igMetaEnum* igDataPumpSource::getTimeModeMetaEnum() {
    static const char* names[] = {
        "TIME_MODE_REPEAT", "TIME_MODE_CLAMP", "TIME_MODE_BOUNCE", "TIME_MODE_LOOP"};
    static int values[] = {TIME_MODE_REPEAT, TIME_MODE_CLAMP, TIME_MODE_BOUNCE, TIME_MODE_LOOP};
    if (!sTimeModeMetaEnum) {
        sTimeModeMetaEnum = func_0015BF90("TIME_MODE", names, values, 4);
    }
    return sTimeModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getTimeModeMetaEnum__16igDataPumpSourceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpSource_k_timeList;
igMetaField* igDataPumpSource_k_timeDuration;
igMetaField* igDataPumpSource_k_timeMode;
igMetaField* igDataPumpSource_k_timeStart;
igMetaField* igDataPumpSource_k_sourceCount;

void igDataPumpSource::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        func_0011EDB0, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_00128E30,
        (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_001252B0,
    };
    static const char* names[] = {
        "_timeList", "_timeDuration", "_timeMode", "_timeStart", "_sourceCount",
    };
    static igMetaField** slots[] = {
        &igDataPumpSource_k_timeList,  &igDataPumpSource_k_timeDuration,
        &igDataPumpSource_k_timeMode,  &igDataPumpSource_k_timeStart,
        &igDataPumpSource_k_sourceCount,
    };
    static int offsets[] = {8, 0x10, 0x18, 0x20, 0x28};
    static int timeModeDefault = TIME_MODE_REPEAT;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* listField;
    igEnumMetaField* modeField;

    func_0015DB70(meta, factories, 5);
    listField = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igLongList::_Meta) {
        igLongList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    listField->_metaObject = igLongList::_Meta;
    modeField = (igEnumMetaField*)func_0015DB30(meta, first + 2);
    func_0013F9F0(modeField, &timeModeDefault);
    modeField->_getMetaEnumFunction = getTimeModeMetaEnum;
    func_0014CB20(func_0015DB30(meta, first + 4), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__16igDataPumpSourceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpManager_k_dataPumpList;

void igDataPumpManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_dataPumpList"};
    static igMetaField** slots[] = {&igDataPumpManager_k_dataPumpList};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igDataPumpList::_Meta) {
        igDataPumpList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__17igDataPumpManagerFv);
#endif

#ifdef NON_MATCHING
void* igDataPumpList::instantiateVtable() {
    igDataPumpList* object = new (NULL) igDataPumpList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__14igDataPumpListFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpInfo_k_dataPumpList;

void igDataPumpInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_dataPumpList"};
    static igMetaField** slots[] = {&igDataPumpInfo_k_dataPumpList};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igDataPumpList::_Meta) {
        igDataPumpList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__14igDataPumpInfoFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpFloatSource_k_floatList;

void igDataPumpFloatSource::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_floatList"};
    static igMetaField** slots[] = {&igDataPumpFloatSource_k_floatList};
    static int offsets[] = {0x30};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igFloatList::_Meta) {
        igFloatList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igFloatList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__21igDataPumpFloatSourceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPumpFloatLinearInterface_k_tmp;
igMetaField* igDataPumpFloatLinearInterface_k_source;

void igDataPumpFloatLinearInterface::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00127010, func_0011EDB0};
    static const char* names[] = {"_tmp", "_source"};
    static igMetaField** slots[] = {
        &igDataPumpFloatLinearInterface_k_tmp,
        &igDataPumpFloatLinearInterface_k_source,
    };
    static int offsets[] = {8, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igDataPumpFloatSource::_Meta) {
        igDataPumpFloatSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpFloatSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__30igDataPumpFloatLinearInterfaceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataPump_k_destObj;
igMetaField* igDataPump_k_destMeta;
igMetaField* igDataPump_k_destMetaClassName;
igMetaField* igDataPump_k_destMetaFieldName;
igMetaField* igDataPump_k_dpi;

void igDataPump::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        func_0011EDB0, func_0011EDB0, func_0011AAF0, func_0011AAF0, func_0011EDB0,
    };
    static const char* names[] = {
        "_destObj", "_destMeta", "_destMetaClassName", "_destMetaFieldName", "_dpi",
    };
    static igMetaField** slots[] = {
        &igDataPump_k_destObj,           &igDataPump_k_destMeta,
        &igDataPump_k_destMetaClassName, &igDataPump_k_destMetaFieldName,
        &igDataPump_k_dpi,
    };
    static int offsets[] = {8, 0xC, 0x10, 0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* objectField;
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 5);
    objectField = (igObjectRefMetaField*)func_0015DB30(meta, first);
    objectField->_metaObject = igObject::_Meta;
    objectField->_construct = true;
    objectField = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    objectField->_metaObject = igMetaField::_Meta;
    objectField->_persistent = false;
    func_0016A420(func_0015DB30(meta, first + 2), NULL);
    func_0016A420(func_0015DB30(meta, first + 3), NULL);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igDataPumpInterface::_Meta) {
        igDataPumpInterface::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpInterface::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__10igDataPumpFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igBoolObject_k_value;

void igBoolObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_value"};
    static igMetaField** slots[] = {&igBoolObject_k_value};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", arkRegisterFields__12igBoolObjectFv);
#endif

void igDataPump::setDestination(const igObjectRef& object, const char* fieldName) {
    _destObj = object;
    _destMeta = func_0015DB50(object->getMeta(), fieldName);
    _destMetaClassName = _destMeta->_parentMetaObject->_name._string;
    _destMetaFieldName = _destMeta->_fieldName._string;
}

void igDataPump::setInterface(const igRef<igDataPumpInterface>& dpi) {
    _dpi = dpi;
}

#ifdef NON_MATCHING
static igMetaField* sInvarianceField;

bool igDataPump::update(long time) {
    igRef<igMetaField> field = _dpi->vfunc54();
    if (field) {
        igRef<igMetaField>::addRef(field);
    }
    igMetaObject* destMeta = _destMeta->getMeta();
    if (func_0015DE80(field->getMeta(), destMeta) == false) {
        return false;
    }
    _dpi->vfunc58(time);
    _destMeta->vfunc58(_destObj, (char*)(igDataPumpInterface*)_dpi + field->_offset);
    if (!sInvarianceField) {
        sInvarianceField = func_0015DB50(igMetaField::_Meta, "_invarianceFunction");
    }
    void (*invariance)(igObject*) =
        *(void (**)(igObject*))((char*)(igMetaField*)_destMeta + sInvarianceField->_offset);
    if (invariance) {
        invariance(_destObj);
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", update__10igDataPumpFl);
#endif

void igDataPump::vfunc40() {
    igRef<igMetaObject> meta;
    meta = func_0015E060(_destMetaClassName._string);
    if (meta) {
        _destMeta = func_0015DB50(meta, _destMetaFieldName._string);
    }
}

void igDataPump::vfunc34() {
}

igMetaField* igDataPumpFloatLinearInterface::vfunc54() {
    return igDataPumpFloatLinearInterface_k_tmp;
}

void igDataPumpFloatLinearInterface::setSource(const igRef<igDataPumpFloatSource>& source) {
    _source = source;
}

bool igDataPumpFloatLinearInterface::vfunc58(long time) {
    long t0;
    long t1;
    long t;
    int i0;
    int i1;

    if (!_source) {
        return false;
    }
    _source->getKeys(time, &t, &i0, &t0, &i1, &t1);
    float v0 = _source->getValue(i0);
    float v1 = _source->getValue(i1);
    float f = (float)(t - t0) / (float)(t1 - t0);
    _tmp = v0 + f * (v1 - v0);
    return true;
}

float igDataPumpFloatSource::getValue(int index) {
    return ((float*)_floatList->_data)[index];
}

igDataPumpList* igDataPumpInfo::getDataPumpList() {
    return _dataPumpList;
}

bool igDataPumpInfo::addDataPump(igDataPump* pump) {
    func_00161B00(_dataPumpList, pump);
    return true;
}

#ifdef NON_MATCHING
bool igDataPumpInfo::removeDataPump(igDataPump* pump) {
    int index = _dataPumpList->find(pump);
    if (index != -1) {
        _dataPumpList->removeAt(index);
        return true;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", removeDataPump__14igDataPumpInfoFP10igDataPump);
#endif

bool igDataPumpInfo::addDataPumps(igDataPumpList* list) {
    int i;
    int count = list->_count;
    for (i = 0; i < count; i++) {
        func_00161B00(_dataPumpList, ((igObject**)list->_data)[i]);
    }
    return true;
}

bool igDataPumpManager::update(long time) {
    int i;
    int count = _dataPumpList->_count;
    for (i = 0; i < count; i++) {
        ((igDataPump**)_dataPumpList->_data)[i]->update(time);
    }
    return true;
}

bool igDataPumpManager::addDataPumps(igDataPumpList* list) {
    int i;
    int count = list->_count;
    for (i = 0; i < count; i++) {
        func_00161B00(_dataPumpList, ((igObject**)list->_data)[i]);
    }
    return true;
}

bool igDataPumpManager::addInfo(igDataPumpInfo* info) {
    addDataPumps(info->getDataPumpList());
    return true;
}

#ifdef NON_MATCHING
void igDataPumpSource::getKeys(long time, long* t, int* i0, long* t0, int* i1, long* t1) {
    bool exact = false;
    igLongList* list = _timeList;
    bool backward = false;
    int count = list->_count;
    long key = ((long*)list->_data)[0];
    int index = 0;

    if (_timeMode == TIME_MODE_CLAMP) {
        if (_timeDuration < time) {
            *t = _timeDuration;
        }
        if (time < _timeStart) {
            *t = _timeStart;
        } else {
            *t = time;
        }
    } else if (_timeMode == TIME_MODE_BOUNCE) {
        long range = _timeDuration - _timeStart;
        *t = time - _timeStart;
        if (*t < 0) {
            *t = -*t;
        }
        backward = ((*t / range) & 1) == 1;
        *t = *t % range;
        if (backward) {
            *t = _timeStart + (range - *t);
        } else {
            *t = *t + _timeStart;
        }
    } else if (_timeMode == TIME_MODE_LOOP) {
        long range = _timeDuration - _timeStart;
        *t = time - _timeStart;
        *t = *t % range;
        if (*t < 0) {
            *t = *t + range;
        }
        *t = *t + _timeStart;
    } else {
        long range = _timeDuration - _timeStart + 1;
        *t = time - _timeStart;
        *t = *t % range;
        if (*t < 0) {
            *t = *t + range;
        }
        *t = *t + _timeStart;
    }

    bool found = false;
    long target = *t;
    int low = 0;
    int high = count - 1;
    while (!found && low < high) {
        index = (high + low) / 2;
        key = ((long*)_timeList->_data)[index];
        if (target == key) {
            exact = found = true;
        } else if (target < key) {
            high = index - 1;
        } else if (key < target) {
            low = index + 1;
        }
    }
    if (!found) {
        long* data = (long*)_timeList->_data;
        key = data[high];
        index = high;
        if (target == key) {
            exact = true;
        } else {
            exact = false;
            if (target < key && high > 0) {
                index = high - 1;
                key = data[index];
            }
        }
    }

    switch (_timeMode) {
    case TIME_MODE_REPEAT:
        *i0 = index;
        *t0 = key;
        if (exact) {
            *i1 = index;
            *t1 = key;
        } else {
            *i1 = (index + 1) % count;
            *t1 = ((long*)_timeList->_data)[*i1];
        }
        break;
    case TIME_MODE_CLAMP:
        *i0 = index;
        *t0 = key;
        if (index + 1 < count) {
            index++;
        }
        *i1 = index;
        *t1 = ((long*)_timeList->_data)[*i1];
        break;
    case TIME_MODE_BOUNCE:
        if (exact) {
            *i0 = index;
            *t0 = key;
            *i1 = index;
            *t1 = key;
        } else if (backward) {
            *i0 = index;
            *t0 = key;
            if (index + 1 < count) {
                *i1 = index + 1;
                *t1 = ((long*)_timeList->_data)[*i1];
            } else {
                *i1 = index;
                *t1 = _timeDuration;
            }
        } else {
            *i0 = index;
            *t0 = key;
            int next = index + 1;
            if (next >= count) {
                next = index - 1;
            }
            *i1 = next;
            *t1 = ((long*)_timeList->_data)[*i1];
        }
        break;
    case TIME_MODE_LOOP:
        *i0 = index;
        *t0 = key;
        if (exact) {
            *i1 = index;
            *t1 = key;
        } else if (index == count - 1) {
            *i1 = 0;
            *t1 = _timeDuration;
        } else {
            *i1 = index + 1;
            *t1 = ((long*)_timeList->_data)[*i1];
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", getKeys__16igDataPumpSourceFlPlPiPlPiPl);
#endif

igMetaField* igDataPumpVec3fLinearInterface::vfunc54() {
    return igDataPumpVec3fLinearInterface_k_tmp;
}

void igDataPumpVec3fLinearInterface::setSource(const igRef<igDataPumpVec3fSource>& source) {
    _source = source;
}

bool igDataPumpVec3fLinearInterface::vfunc58(long time) {
    long t0;
    long t1;
    long t;
    int i0;
    int i1;

    if (!_source) {
        return false;
    }
    _source->getKeys(time, &t, &i0, &t0, &i1, &t1);
    igVec3f v0;
    igVec3f v1;
    v0 = _source->getValue(i0);
    v1 = _source->getValue(i1);
    if (t0 == t1) {
        _tmp.x = v0.x;
        _tmp.y = v0.y;
        _tmp.z = v0.z;
    } else {
        float f = (float)(t - t0) / (float)(t1 - t0);
        _tmp.x = v0.x + f * (v1.x - v0.x);
        _tmp.y = v0.y + f * (v1.y - v0.y);
        _tmp.z = v0.z + f * (v1.z - v0.z);
    }
    return true;
}

igVec3f igDataPumpVec3fSource::getValue(int index) {
    return ((igVec3f*)_v3fList->_data)[index];
}

igMetaField* igDataPumpVec4fBezierInterface::vfunc54() {
    return igDataPumpVec4fBezierInterface_k_tmp;
}

void igDataPumpVec4fBezierInterface::setSource(const igRef<igDataPumpVec4fSource>& source) {
    _source = source;
}

#ifdef NON_MATCHING
bool igDataPumpVec4fBezierInterface::vfunc58(long time) {
    long t0;
    long t1;
    long t;
    int i0;
    int i1;
    float u;

    if (!_source) {
        return false;
    }
    _source->getKeys(time, &t, &i0, &t0, &i1, &t1);
    printf("time %ld: at %ld, i0 %d, at0 %ld, i1 %d, at1 %ld\n", time, t, i0, t0, i1, t1);
    if (t1 != t0) {
        u = (float)(t - t0) / (float)(t1 - t0);
    } else {
        u = 1.0f;
    }
    printf("t %f\n", u);
    float u2 = u * u;
    float u3 = u * u2;
    float v = 1.0f - u;
    float v2 = v * v;
    float v3 = v2 * v;
    igVec4f* p = _source->getValues(i0);
    float a = 3.0f * u * v2;
    float b = 3.0f * u2 * v;
    _tmp.x = v3 * p[0].x + p[1].x * a + p[2].x * b + u3 * p[3].x;
    _tmp.y = v3 * p[0].y + p[1].y * a + p[2].y * b + u3 * p[3].y;
    _tmp.z = v3 * p[0].z + p[1].z * a + p[2].z * b + u3 * p[3].z;
    _tmp.w = v3 * p[0].w + p[1].w * a + p[2].w * b + u3 * p[3].w;
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", vfunc58__30igDataPumpVec4fBezierInterfaceFl);
#endif

igMetaField* igDataPumpVec4fLinearInterface::vfunc54() {
    return igDataPumpVec4fLinearInterface_k_tmp;
}

void igDataPumpVec4fLinearInterface::setSource(const igRef<igDataPumpVec4fSource>& source) {
    _source = source;
}

bool igDataPumpVec4fLinearInterface::vfunc58(long time) {
    long t0;
    long t1;
    long t;
    int i0;
    int i1;

    if (!_source) {
        return false;
    }
    _source->getKeys(time, &t, &i0, &t0, &i1, &t1);
    igVec4f v0;
    igVec4f v1;
    v0 = _source->getValue(i0);
    v1 = _source->getValue(i1);
    if (t0 == t1) {
        _tmp.x = v0.x;
        _tmp.y = v0.y;
        _tmp.z = v0.z;
        _tmp.w = v0.w;
    } else {
        float f = (float)(t - t0) / (float)(t1 - t0);
        _tmp.x = v0.x + f * (v1.x - v0.x);
        _tmp.y = v0.y + f * (v1.y - v0.y);
        _tmp.z = v0.z + f * (v1.z - v0.z);
        _tmp.w = v0.w + f * (v1.w - v0.w);
    }
    return true;
}

igVec4f igDataPumpVec4fSource::getValue(int index) {
    return ((igVec4f*)_v4fList->_data)[index];
}

igVec4f* igDataPumpVec4fSource::getValues(int index) {
    return &((igVec4f*)_v4fList->_data)[_sourceCount * index];
}

#ifdef NON_MATCHING
int igMatrixStack::pushPreMultiply(const igMatrix44f* m) {
    if (_count == 0) {
        return push(m);
    }
    int index = pushTop();
    func_001D9D70(getTop(), m);
    return index;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", pushPreMultiply__13igMatrixStackFPC11igMatrix44f);
#endif

#ifdef NON_MATCHING
int igMatrixStack::pushPostMultiply(const igMatrix44f* m) {
    if (_count == 0) {
        return push(m);
    }
    int index = pushTop();
    func_001D9B90(getTop(), getTop(), m);
    return index;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", pushPostMultiply__13igMatrixStackFPC11igMatrix44f);
#endif

void igMatrixStack::preMultiplyTop(const igMatrix44f* m) {
    func_001D9D70(getTop(), m);
}

void igMatrixStack::postMultiplyTop(const igMatrix44f* m) {
    func_001D9B90(getTop(), getTop(), m);
}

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
