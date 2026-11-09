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
class igRegistry;
class igStringObj;
extern "C" bool func_00166100(igRegistry* registry, int section, const char* name, int* value, int defaultValue, int a);
extern "C" bool func_001661C0(igRegistry* registry, int section, const char* name, igRef<igStringObj>* value, const char* defaultValue, int a);
extern "C" bool func_001668A0(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a);

/* Meta-field factories of other files (names unknown yet; alchemy_18D5C0 names the same). */
extern "C" igMetaField* func_0011EDB0(igMemoryPool* pool); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_001252B0(igMemoryPool* pool); /* makes an igIntMetaField */
extern "C" igMetaField* func_00127010(igMemoryPool* pool); /* makes an igFloatMetaField */
extern "C" igMetaField* func_00128E30(igMemoryPool* pool); /* makes an igEnumMetaField */
extern "C" igMetaField* func_0011AAF0(igMemoryPool* pool); /* makes an igStringMetaField */
extern "C" igMetaField* func_0012FF10(igMemoryPool* pool); /* makes an igBoolMetaField */
/* Default values of meta-fields (int, string, enum). */
extern "C" void func_0014CB20(igMetaField* field, int value);
extern "C" void func_0016A420(igMetaField* field, const char* value);
extern "C" void func_0013F9F0(igMetaField* field, int* value);
/* A class's meta-field by name (0x15DB50), a copy of a meta-field (0x160A90, the flag is 1 at
   every call) and the replacement of a class's field index by another (0x15DAA0). */
extern "C" igMetaField* func_0015DB50(igMetaObject* meta, const char* name);
extern "C" igMetaField* func_00160A90(igMetaField* field, int mode);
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

/* The file's module-init flag (0x46EA88). */
static bool sModuleInitialised;

extern "C" void func_00238790() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}

void* igLongStack::instantiateVtable() {
    igLongStack* object = new (0) igLongStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLongStack::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLongStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igLongStack", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igLongStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igNonRefCountedObjectStack::instantiateVtable() {
    igNonRefCountedObjectStack* object = new (0) igNonRefCountedObjectStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedObjectStack::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igNonRefCountedObjectStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedObjectStack", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igNonRefCountedObjectStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igMatrixStack::instantiateVtable() {
    igMatrixStack* object = new (0) igMatrixStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrixStack::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMatrixStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igMatrixStack",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMatrixStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igNonRefCountedMatrixObjectList::instantiateVtable() {
    igNonRefCountedMatrixObjectList* object = new (0) igNonRefCountedMatrixObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedMatrixObjectList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igNonRefCountedMatrixObjectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObject::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedMatrixObjectList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}

igMetaObject* igNonRefCountedMatrixObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igMatrixObjectList::instantiateVtable() {
    igMatrixObjectList* object = new (0) igMatrixObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrixObjectList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMatrixObjectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObject::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMatrixObjectList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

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
    igMatrixObject* object = new (0) igMatrixObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrixObject::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMatrixObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMatrixObject", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMatrixObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igIntObject::instantiateVtable() {
    igIntObject* object = new (0) igIntObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntObject::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igIntObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igIntObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igIntObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igFloatObject::instantiateVtable() {
    igFloatObject* object = new (0) igFloatObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFloatObject::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igFloatObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igFloatObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igFloatObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igDataPumpVec4fSource::instantiateVtable() {
    igDataPumpVec4fSource* object = new (0) igDataPumpVec4fSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec4fSource::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpVec4fSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec4fList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpVec4fSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDataPumpSource::getStaticMeta() {
    return _Meta;
}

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

igDataPumpVec4fLinearInterface* igDataPumpVec4fLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec4fLinearInterface*)func_0015D620(_Meta, pool);
}

void* igDataPumpVec4fLinearInterface::instantiateVtable() {
    igDataPumpVec4fLinearInterface* object = new (0) igDataPumpVec4fLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec4fLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpVec4fLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec4fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fLinearInterface", 0x1C, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpVec4fLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDataPumpInterface::getStaticMeta() {
    return _Meta;
}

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

igDataPumpVec4fBezierInterface* igDataPumpVec4fBezierInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec4fBezierInterface*)func_0015D620(_Meta, pool);
}

void* igDataPumpVec4fBezierInterface::instantiateVtable() {
    igDataPumpVec4fBezierInterface* object = new (0) igDataPumpVec4fBezierInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec4fBezierInterface::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpVec4fBezierInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec4fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fBezierInterface", 0x1C, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpVec4fBezierInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igDataPumpVec3fSource::instantiateVtable() {
    igDataPumpVec3fSource* object = new (0) igDataPumpVec3fSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec3fSource::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpVec3fSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec3fList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpVec3fSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpVec3fSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igDataPumpVec3fLinearInterface* igDataPumpVec3fLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec3fLinearInterface*)func_0015D620(_Meta, pool);
}

void* igDataPumpVec3fLinearInterface::instantiateVtable() {
    igDataPumpVec3fLinearInterface* object = new (0) igDataPumpVec3fLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpVec3fLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpVec3fLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec3fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec3fLinearInterface", 0x18, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpVec3fLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igDataPumpSource::instantiateVtable() {
    igDataPumpSource* object = new (0) igDataPumpSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpSource::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLongList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataPumpSource", 0x30, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igDataPumpManager* igDataPumpManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpManager*)func_0015D620(_Meta, pool);
}

void* igDataPumpManager::instantiateVtable() {
    igDataPumpManager* object = new (0) igDataPumpManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpManager::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataPumpManager", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igDataPumpList::instantiateVtable() {
    igDataPumpList* object = new (0) igDataPumpList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPump::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igDataPumpList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igDataPumpList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igDataPumpInterface::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpInterface::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataPumpInterface", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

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
    igDataPumpInfo* object = new (0) igDataPumpInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpInfo::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igDataPumpInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igDataPumpFloatSource::instantiateVtable() {
    igDataPumpFloatSource* object = new (0) igDataPumpFloatSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpFloatSource::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpFloatSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFloatList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpFloatSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpFloatSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igDataPumpFloatLinearInterface* igDataPumpFloatLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpFloatLinearInterface*)func_0015D620(_Meta, pool);
}

void* igDataPumpFloatLinearInterface::instantiateVtable() {
    igDataPumpFloatLinearInterface* object = new (0) igDataPumpFloatLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataPumpFloatLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPumpFloatLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpFloatSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpFloatLinearInterface", 0x10, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPumpFloatLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igDataPump* igDataPump::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPump*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__10igDataPumpFv);

void igDataPump::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataPump::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpInterface::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataPump", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDataPump::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igBoolObject::instantiateVtable() {
    igBoolObject* object = new (0) igBoolObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBoolObject::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igBoolObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igBoolObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igBoolObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    igMetaObject* destMeta = _destMeta->getMeta();
    bool mismatch = !func_0015DE80(field->getMeta(), destMeta);
    if (mismatch) {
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

bool igDataPumpInfo::removeDataPump(igDataPump* pump) {
    igDataPumpList* list = _dataPumpList;
    int index = list->find(pump);
    if (index != -1) {
        _dataPumpList->removeAt(index);
        return true;
    }
    return false;
}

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

int igMatrixStack::pushPreMultiply(const igMatrix44f* m) {
    if (getCount() == 0) {
        return push(m);
    }
    int index = pushTop();
    func_001D9D70(getTop(), m);
    return index;
}

int igMatrixStack::pushPostMultiply(const igMatrix44f* m) {
    if (getCount() == 0) {
        return push(m);
    }
    int index = pushTop();
    func_001D9B90(getTop(), getTop(), m);
    return index;
}

void igMatrixStack::preMultiplyTop(const igMatrix44f* m) {
    func_001D9D70(getTop(), m);
}

void igMatrixStack::postMultiplyTop(const igMatrix44f* m) {
    func_001D9B90(getTop(), getTop(), m);
}

#ifdef NON_MATCHING
extern "C" bool func_0023DA10(igRegistry* registry, int section, const char* name, int* value, int defaultValue, int a) {
    return func_00166100(registry, section, name, value, defaultValue, a);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DA10);
#endif

#ifdef NON_MATCHING
extern "C" bool func_0023DA20(igRegistry* registry, int section, const char* name, igRef<igStringObj>* value, const char* defaultValue, int a) {
    return func_001661C0(registry, section, name, value, defaultValue, a);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DA20);
#endif

#ifdef NON_MATCHING
extern "C" bool func_0023DA30(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a) {
    return func_001668A0(registry, section, name, value, defaultValue, a);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DA30);
#endif

igMetaObject* igDataPumpVec4fLinearInterface::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpVec4fBezierInterface::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpVec3fLinearInterface::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpFloatLinearInterface::getMeta() {
    return _Meta;
}

igMetaObject* igDataPump::getMeta() {
    return _Meta;
}

igMetaObject* igBoolObject::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpFloatSource::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpInfo::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpList::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpManager::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpVec3fSource::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpInterface::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpVec4fSource::getMeta() {
    return _Meta;
}

igMetaObject* igDataPumpSource::getMeta() {
    return _Meta;
}

igMetaObject* igFloatObject::getMeta() {
    return _Meta;
}

igMetaObject* igIntObject::getMeta() {
    return _Meta;
}

igMetaObject* igMatrixObject::getMeta() {
    return _Meta;
}

igMetaObject* igMatrixObjectList::getMeta() {
    return _Meta;
}

igMetaObject* igNonRefCountedMatrixObjectList::getMeta() {
    return _Meta;
}

igMetaObject* igMatrixStack::getMeta() {
    return _Meta;
}

igMetaObject* igLongStack::getMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DBA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DBB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DBC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", func_0023DBF0);
