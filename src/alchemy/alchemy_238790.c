/* Data pumps, value objects and typed stacks (handbook 2.4). A data pump (igDataPump) writes a
   value into a named field of another object at a given time; its interface (linear for float,
   igVec3f and igVec4f, Bezier for igVec4f) computes the value from a source's keys
   (igDataPumpSource: key times and a time mode; the typed sources add the values), and
   igDataPumpManager updates a list of pumps. The file also holds the one-value objects
   (igIntObject, igFloatObject, igBoolObject, igMatrixObject), the matrix-object lists, the long,
   object and matrix stacks, and three registry thunks. Most functions are the classes' meta
   registration: instantiateVtable, registerClass, arkRegister, getClassMeta, arkRegisterFields
   and getMeta. */
#include "common.h"
/* First, so that their template bases are instantiated before igDataPumpList's and igLongStack's:
   MWCC 3.0b52 emits a template's members at the file's end, in reverse order of instantiation, and the original
   has igTObjectList<igDataPump> before igTObjectList<igMatrixObject>,
   igTDataStack<long> before igTDataStack<igMatrix44f> (0x23DBA0-0x23DBF0). */
#include "alchemy/igMatrixObjectList.h"
#include "alchemy/igMatrixStack.h"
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
#include "alchemy/igNonRefCountedMatrixObjectList.h"
#include "alchemy/igNonRefCountedObjectList.h"
#include "alchemy/igNonRefCountedObjectStack.h"
#include "alchemy/igObject.h"
#include "alchemy/igVec3fList.h"
#include "alchemy/igVec4fList.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* ig_object_list_get_static_meta();
extern "C" igMetaObject* ig_object_get_static_meta();
extern "C" igObjectRef ig_object_list_ark_register();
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
extern "C" igMetaField* ig_float_meta_field_instantiate_from_pool(igMemoryPool* pool); /* makes an igFloatMetaField */
extern "C" igMetaField* func_00128E30(igMemoryPool* pool); /* makes an igEnumMetaField */
extern "C" igMetaField* func_0011AAF0(igMemoryPool* pool); /* makes an igStringMetaField */
extern "C" igMetaField* func_0012FF10(igMemoryPool* pool); /* makes an igBoolMetaField */
/* Default values of meta-fields (int, string, enum). */
extern "C" void ig_int_meta_field_set_default_value(igMetaField* field, int value);
extern "C" void ig_string_meta_field_set_default_value(igMetaField* field, const char* value);
extern "C" void ig_enum_meta_field_set_default_value(igMetaField* field, int* value);
/* A class's meta-field by name (0x15DB50), a copy of a meta-field (0x160A90, the flag is 1 at
   every call) and the replacement of a class's field index by another (0x15DAA0). */
extern "C" igMetaField* ig_meta_object_find_meta_field(igMetaObject* meta, const char* name);
extern "C" igObject* func_00160A90(igObject* object, int mode); /* clones object into its own pool (mode as func_00160A30) */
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
/* The interfaces' _tmp field slots (set by func_0015DBF0, read by vfunc54). */
extern igMetaField* igDataPumpVec4fLinearInterface_k_tmp;
extern igMetaField* igDataPumpVec4fBezierInterface_k_tmp;
extern igMetaField* igDataPumpVec3fLinearInterface_k_tmp;
extern igMetaField* igDataPumpFloatLinearInterface_k_tmp;
/* Builds an igMetaEnum from its name, member names and values (0x15BF90). */
extern "C" igMetaEnum* ig_meta_enum_create(const char* name, const char** names, int* values,
                                     int count);

/* The file's module-init flag (0x46EA88). */
static bool sModuleInitialised;

/* The file's module init, which every arkRegister in the file runs first. All that is left of it
   in this build is setting its flag on the first call. */
extern "C" void func_00238790() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}

/* Builds a throwaway igLongStack (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igLongStack::instantiateVtable() {
    igLongStack* object = new (0) igLongStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLongStack by handing its arkRegister to the meta system (0x15E780). */
void igLongStack::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLongStack's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igLongStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igLongStack", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igLongStack's meta object, registering the class first when it is not registered yet. */
igMetaObject* igLongStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLongStack_k_data;

/* Replaces the inherited `_data` field (igDataList's igMemoryRefMetaField) with a copy whose
   element type is the long meta-field, so the stack's block is described as 64-bit longs. */
void igLongStack::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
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

/* Builds a throwaway igNonRefCountedObjectStack (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igNonRefCountedObjectStack::instantiateVtable() {
    igNonRefCountedObjectStack* object = new (0) igNonRefCountedObjectStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNonRefCountedObjectStack by handing its arkRegister to the meta system (0x15E780). */
void igNonRefCountedObjectStack::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNonRefCountedObjectStack's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igNonRefCountedObjectStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedObjectStack", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igNonRefCountedObjectStack's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igNonRefCountedObjectStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igNonRefCountedObjectStack_k_data;

/* Replaces the inherited `_data` field with a copy whose element type is the object-reference
   meta-field: the block holds igObject pointers, which the stack does not count. */
void igNonRefCountedObjectStack::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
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

/* Builds a throwaway igMatrixStack (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMatrixStack::instantiateVtable() {
    igMatrixStack* object = new (0) igMatrixStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMatrixStack by handing its arkRegister to the meta system (0x15E780). */
void igMatrixStack::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMatrixStack's meta object (base
   igDataList, instance size 0x14). */
igObjectRef igMatrixStack::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igMatrixStack",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igMatrixStack's meta object, registering the class first when it is not registered yet. */
igMetaObject* igMatrixStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMatrixStack_k_data;

/* Replaces the inherited `_data` field with a copy whose element type is igMatrix44fMetaField:
   the block holds whole 4x4 matrices. */
void igMatrixStack::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)ig_meta_object_find_meta_field(meta, "_data");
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

/* Builds a throwaway igNonRefCountedMatrixObjectList (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igNonRefCountedMatrixObjectList::instantiateVtable() {
    igNonRefCountedMatrixObjectList* object = new (0) igNonRefCountedMatrixObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNonRefCountedMatrixObjectList by handing its arkRegister to the meta system
   (0x15E780). */
void igNonRefCountedMatrixObjectList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNonRefCountedMatrixObjectList's meta
   object (base igNonRefCountedObjectList, instance size 0x14; depends on igMatrixObject). */
igObjectRef igNonRefCountedMatrixObjectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObject::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedMatrixObjectList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igNonRefCountedMatrixObjectList's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igNonRefCountedMatrixObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igMatrixObjectList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMatrixObjectList::instantiateVtable() {
    igMatrixObjectList* object = new (0) igMatrixObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMatrixObjectList by handing its arkRegister to the meta system (0x15E780). */
void igMatrixObjectList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMatrixObjectList's meta object (base
   igObjectList, instance size 0x14; depends on igMatrixObject). */
igObjectRef igMatrixObjectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObject::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igMatrixObjectList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igMatrixObjectList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igMatrixObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igMatrixObject when needed and returns a new instance made in the given memory pool. */
igMatrixObject* igMatrixObject::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMatrixObject*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igMatrixObject (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMatrixObject::instantiateVtable() {
    igMatrixObject* object = new (0) igMatrixObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMatrixObject by handing its arkRegister to the meta system (0x15E780). */
void igMatrixObject::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMatrixObject's meta object (base
   igObject, instance size 0x48). */
igObjectRef igMatrixObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igMatrixObject", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igMatrixObject's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igMatrixObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMatrixObject_k_m;

/* Adds igMatrixObject's own meta-fields after the inherited ones, in order: `_m` (igMatrix44f). */
void igMatrixObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool};
    static const char* names[] = {"_m"};
    static igMetaField** slots[] = {&igMatrixObject_k_m};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igIntObject (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igIntObject::instantiateVtable() {
    igIntObject* object = new (0) igIntObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igIntObject by handing its arkRegister to the meta system (0x15E780). */
void igIntObject::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igIntObject's meta object (base igObject,
   instance size 0xC). */
igObjectRef igIntObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igIntObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igIntObject's meta object, registering the class first when it is not registered yet. */
igMetaObject* igIntObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igIntObject_k_value;

/* Adds igIntObject's own meta-fields after the inherited ones, in order: `_value` (int). */
void igIntObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_value"};
    static igMetaField** slots[] = {&igIntObject_k_value};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igFloatObject (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igFloatObject::instantiateVtable() {
    igFloatObject* object = new (0) igFloatObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igFloatObject by handing its arkRegister to the meta system (0x15E780). */
void igFloatObject::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igFloatObject's meta object (base
   igObject, instance size 0xC). */
igObjectRef igFloatObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igFloatObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igFloatObject's meta object, registering the class first when it is not registered yet. */
igMetaObject* igFloatObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igFloatObject_k_value;

/* Adds igFloatObject's own meta-fields after the inherited ones, in order: `_value` (float). */
void igFloatObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_value"};
    static igMetaField** slots[] = {&igFloatObject_k_value};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igDataPumpVec4fSource (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpVec4fSource::instantiateVtable() {
    igDataPumpVec4fSource* object = new (0) igDataPumpVec4fSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpVec4fSource by handing its arkRegister to the meta system (0x15E780). */
void igDataPumpVec4fSource::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpVec4fSource's meta object (base
   igDataPumpSource, instance size 0x38; depends on igVec4fList). */
igObjectRef igDataPumpVec4fSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec4fList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpVec4fSource's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igDataPumpVec4fSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igDataPumpSource's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igDataPumpSource::getStaticMeta() {
    return _Meta;
}

igMetaField* igDataPumpVec4fSource_k_v4fList;

/* Adds igDataPumpVec4fSource's own meta-fields after the inherited ones, in order: `_v4fList`
   (igVec4fList reference). */
void igDataPumpVec4fSource::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_v4fList"};
    static igMetaField** slots[] = {&igDataPumpVec4fSource_k_v4fList};
    static int offsets[] = {0x30};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igVec4fList::_Meta) {
        igVec4fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec4fList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igDataPumpVec4fLinearInterface when needed and returns a new instance made in the
   given memory pool. */
igDataPumpVec4fLinearInterface* igDataPumpVec4fLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec4fLinearInterface*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDataPumpVec4fLinearInterface (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpVec4fLinearInterface::instantiateVtable() {
    igDataPumpVec4fLinearInterface* object = new (0) igDataPumpVec4fLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpVec4fLinearInterface by handing its arkRegister to the meta system
   (0x15E780). */
void igDataPumpVec4fLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpVec4fLinearInterface's meta
   object (base igDataPumpInterface, instance size 0x1C; depends on igDataPumpVec4fSource). */
igObjectRef igDataPumpVec4fLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec4fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fLinearInterface", 0x1C, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpVec4fLinearInterface's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igDataPumpVec4fLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igDataPumpInterface's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igDataPumpInterface::getStaticMeta() {
    return _Meta;
}

igMetaField* igDataPumpVec4fLinearInterface_k_tmp;
igMetaField* igDataPumpVec4fLinearInterface_k_source;

/* Adds igDataPumpVec4fLinearInterface's own meta-fields after the inherited ones, in order:
   `_tmp` (igVec4f), `_source` (igDataPumpVec4fSource reference). */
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
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igDataPumpVec4fSource::_Meta) {
        igDataPumpVec4fSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpVec4fSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igDataPumpVec4fBezierInterface when needed and returns a new instance made in the
   given memory pool. */
igDataPumpVec4fBezierInterface* igDataPumpVec4fBezierInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec4fBezierInterface*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDataPumpVec4fBezierInterface (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpVec4fBezierInterface::instantiateVtable() {
    igDataPumpVec4fBezierInterface* object = new (0) igDataPumpVec4fBezierInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpVec4fBezierInterface by handing its arkRegister to the meta system
   (0x15E780). */
void igDataPumpVec4fBezierInterface::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpVec4fBezierInterface's meta
   object (base igDataPumpInterface, instance size 0x1C; depends on igDataPumpVec4fSource). */
igObjectRef igDataPumpVec4fBezierInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec4fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec4fBezierInterface", 0x1C, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpVec4fBezierInterface's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igDataPumpVec4fBezierInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDataPumpVec4fBezierInterface_k_tmp;
igMetaField* igDataPumpVec4fBezierInterface_k_source;

/* Adds igDataPumpVec4fBezierInterface's own meta-fields after the inherited ones, in order:
   `_tmp` (igVec4f), `_source` (igDataPumpVec4fSource reference). */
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
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igDataPumpVec4fSource::_Meta) {
        igDataPumpVec4fSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpVec4fSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igDataPumpVec3fSource (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpVec3fSource::instantiateVtable() {
    igDataPumpVec3fSource* object = new (0) igDataPumpVec3fSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpVec3fSource by handing its arkRegister to the meta system (0x15E780). */
void igDataPumpVec3fSource::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpVec3fSource's meta object (base
   igDataPumpSource, instance size 0x38; depends on igVec3fList). */
igObjectRef igDataPumpVec3fSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec3fList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpVec3fSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpVec3fSource's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igDataPumpVec3fSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDataPumpVec3fSource_k_v3fList;

/* Adds igDataPumpVec3fSource's own meta-fields after the inherited ones, in order: `_v3fList`
   (igVec3fList reference). */
void igDataPumpVec3fSource::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_v3fList"};
    static igMetaField** slots[] = {&igDataPumpVec3fSource_k_v3fList};
    static int offsets[] = {0x30};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igDataPumpVec3fLinearInterface when needed and returns a new instance made in the
   given memory pool. */
igDataPumpVec3fLinearInterface* igDataPumpVec3fLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpVec3fLinearInterface*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDataPumpVec3fLinearInterface (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpVec3fLinearInterface::instantiateVtable() {
    igDataPumpVec3fLinearInterface* object = new (0) igDataPumpVec3fLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpVec3fLinearInterface by handing its arkRegister to the meta system
   (0x15E780). */
void igDataPumpVec3fLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpVec3fLinearInterface's meta
   object (base igDataPumpInterface, instance size 0x18; depends on igDataPumpVec3fSource). */
igObjectRef igDataPumpVec3fLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpVec3fSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpVec3fLinearInterface", 0x18, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpVec3fLinearInterface's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igDataPumpVec3fLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDataPumpVec3fLinearInterface_k_tmp;
igMetaField* igDataPumpVec3fLinearInterface_k_source;

/* Adds igDataPumpVec3fLinearInterface's own meta-fields after the inherited ones, in order:
   `_tmp` (igVec3f), `_source` (igDataPumpVec3fSource reference). */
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
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igDataPumpVec3fSource::_Meta) {
        igDataPumpVec3fSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpVec3fSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

static igMetaEnum* sTimeModeMetaEnum;

/* Returns the TIME_MODE meta enum (REPEAT, CLAMP, BOUNCE, LOOP) that `_timeMode`'s field uses,
   building it on the first call. */
igMetaEnum* igDataPumpSource::getTimeModeMetaEnum() {
    static const char* names[] = {
        "TIME_MODE_REPEAT", "TIME_MODE_CLAMP", "TIME_MODE_BOUNCE", "TIME_MODE_LOOP"};
    static int values[] = {TIME_MODE_REPEAT, TIME_MODE_CLAMP, TIME_MODE_BOUNCE, TIME_MODE_LOOP};
    if (!sTimeModeMetaEnum) {
        sTimeModeMetaEnum = ig_meta_enum_create("TIME_MODE", names, values, 4);
    }
    return sTimeModeMetaEnum;
}

/* Builds a throwaway igDataPumpSource (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpSource::instantiateVtable() {
    igDataPumpSource* object = new (0) igDataPumpSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpSource by handing its arkRegister to the meta system (0x15E780). */
void igDataPumpSource::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpSource's meta object (base
   igObject, instance size 0x30; depends on igLongList). */
igObjectRef igDataPumpSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLongList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igDataPumpSource", 0x30, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpSource's meta object, registering the class first when it is not registered
   yet. */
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

/* Adds igDataPumpSource's own meta-fields after the inherited ones, in order: `_timeList`
   (igLongList reference), `_timeDuration` (long), `_timeMode` (enum), `_timeStart` (long),
   `_sourceCount` (int). */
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
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* listField;
    igEnumMetaField* modeField;

    ig_meta_object_append_meta_fields(meta, factories, 5);
    listField = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igLongList::_Meta) {
        igLongList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    listField->_metaObject = igLongList::_Meta;
    modeField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    ig_enum_meta_field_set_default_value(modeField, &timeModeDefault);
    modeField->_getMetaEnumFunction = getTimeModeMetaEnum;
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 4), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igDataPumpManager when needed and returns a new instance made in the given memory
   pool. */
igDataPumpManager* igDataPumpManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpManager*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDataPumpManager (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpManager::instantiateVtable() {
    igDataPumpManager* object = new (0) igDataPumpManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpManager by handing its arkRegister to the meta system (0x15E780). */
void igDataPumpManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpManager's meta object (base
   igObject, instance size 0xC; depends on igDataPumpList). */
igObjectRef igDataPumpManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igDataPumpManager", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpManager's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igDataPumpManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDataPumpManager_k_dataPumpList;

/* Adds igDataPumpManager's own meta-fields after the inherited ones, in order: `_dataPumpList`
   (igDataPumpList reference). */
void igDataPumpManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_dataPumpList"};
    static igMetaField** slots[] = {&igDataPumpManager_k_dataPumpList};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igDataPumpList::_Meta) {
        igDataPumpList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igDataPumpList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpList::instantiateVtable() {
    igDataPumpList* object = new (0) igDataPumpList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpList by handing its arkRegister to the meta system (0x15E780). */
void igDataPumpList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpList's meta object (base
   igObjectList, instance size 0x14; depends on igDataPump). */
igObjectRef igDataPumpList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPump::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igDataPumpList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igDataPumpList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igDataPumpList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igDataPumpInterface by handing its arkRegister to the meta system (0x15E780). */
void igDataPumpInterface::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns the meta object of the abstract
   igDataPumpInterface (base igObject, instance size 0x8, no fields of its own). */
igObjectRef igDataPumpInterface::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igDataPumpInterface", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igDataPumpInterface's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igDataPumpInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igDataPumpInfo when needed and returns a new instance made in the given memory pool. */
igDataPumpInfo* igDataPumpInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpInfo*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDataPumpInfo (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpInfo::instantiateVtable() {
    igDataPumpInfo* object = new (0) igDataPumpInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpInfo by handing its arkRegister to the meta system (0x15E780). */
void igDataPumpInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpInfo's meta object (base
   igInfo, instance size 0x18; depends on igDataPumpList). */
igObjectRef igDataPumpInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igDataPumpInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpInfo's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igDataPumpInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDataPumpInfo_k_dataPumpList;

/* Adds igDataPumpInfo's own meta-fields after the inherited ones, in order: `_dataPumpList`
   (igDataPumpList reference). */
void igDataPumpInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_dataPumpList"};
    static igMetaField** slots[] = {&igDataPumpInfo_k_dataPumpList};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igDataPumpList::_Meta) {
        igDataPumpList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igDataPumpFloatSource (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpFloatSource::instantiateVtable() {
    igDataPumpFloatSource* object = new (0) igDataPumpFloatSource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpFloatSource by handing its arkRegister to the meta system (0x15E780). */
void igDataPumpFloatSource::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpFloatSource's meta object (base
   igDataPumpSource, instance size 0x38; depends on igFloatList). */
igObjectRef igDataPumpFloatSource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFloatList::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpSource::arkRegister,
                                     igDataPumpSource::getStaticMeta, getClassMeta,
                                     "igDataPumpFloatSource", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpFloatSource's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igDataPumpFloatSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDataPumpFloatSource_k_floatList;

/* Adds igDataPumpFloatSource's own meta-fields after the inherited ones, in order: `_floatList`
   (igFloatList reference). */
void igDataPumpFloatSource::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_floatList"};
    static igMetaField** slots[] = {&igDataPumpFloatSource_k_floatList};
    static int offsets[] = {0x30};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igFloatList::_Meta) {
        igFloatList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igFloatList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igDataPumpFloatLinearInterface when needed and returns a new instance made in the
   given memory pool. */
igDataPumpFloatLinearInterface* igDataPumpFloatLinearInterface::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPumpFloatLinearInterface*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDataPumpFloatLinearInterface (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igDataPumpFloatLinearInterface::instantiateVtable() {
    igDataPumpFloatLinearInterface* object = new (0) igDataPumpFloatLinearInterface;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDataPumpFloatLinearInterface by handing its arkRegister to the meta system
   (0x15E780). */
void igDataPumpFloatLinearInterface::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPumpFloatLinearInterface's meta
   object (base igDataPumpInterface, instance size 0x10; depends on igDataPumpFloatSource). */
igObjectRef igDataPumpFloatLinearInterface::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpFloatSource::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, igDataPumpInterface::arkRegister,
                                     igDataPumpInterface::getStaticMeta, getClassMeta,
                                     "igDataPumpFloatLinearInterface", 0x10, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPumpFloatLinearInterface's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igDataPumpFloatLinearInterface::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDataPumpFloatLinearInterface_k_tmp;
igMetaField* igDataPumpFloatLinearInterface_k_source;

/* Adds igDataPumpFloatLinearInterface's own meta-fields after the inherited ones, in order:
   `_tmp` (float), `_source` (igDataPumpFloatSource reference). */
void igDataPumpFloatLinearInterface::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {ig_float_meta_field_instantiate_from_pool, func_0011EDB0};
    static const char* names[] = {"_tmp", "_source"};
    static igMetaField** slots[] = {
        &igDataPumpFloatLinearInterface_k_tmp,
        &igDataPumpFloatLinearInterface_k_source,
    };
    static int offsets[] = {8, 0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igDataPumpFloatSource::_Meta) {
        igDataPumpFloatSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpFloatSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igDataPump when needed and returns a new instance made in the given memory pool. */
igDataPump* igDataPump::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataPump*)func_0015D620(_Meta, pool);
}

/* As the other instantiateVtable functions, for igDataPump: a throwaway instance gives the
   vtable. Still assembly: the destructors of its counted fields are out of line (hard-functions
   row). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_238790", instantiateVtable__10igDataPumpFv);

/* Registers igDataPump by handing its arkRegister to the meta system (0x15E780). */
void igDataPump::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDataPump's meta object (base igObject,
   instance size 0x1C; depends on igDataPumpInterface). */
igObjectRef igDataPump::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDataPumpInterface::registerClass, NULL};
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igDataPump", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDataPump's meta object, registering the class first when it is not registered yet. */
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

/* Adds igDataPump's own meta-fields after the inherited ones, in order: `_destObj` (igObject
   reference), `_destMeta` (igMetaField reference), `_destMetaClassName` (string),
   `_destMetaFieldName` (string), `_dpi` (igDataPumpInterface reference). */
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
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* objectField;
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 5);
    objectField = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    objectField->_metaObject = igObject::_Meta;
    objectField->_construct = true;
    objectField = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    objectField->_metaObject = igMetaField::_Meta;
    objectField->_persistent = false;
    ig_string_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 2), NULL);
    ig_string_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 3), NULL);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    if (!igDataPumpInterface::_Meta) {
        igDataPumpInterface::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpInterface::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igBoolObject (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBoolObject::instantiateVtable() {
    igBoolObject* object = new (0) igBoolObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBoolObject by handing its arkRegister to the meta system (0x15E780). */
void igBoolObject::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBoolObject's meta object (base
   igObject, instance size 0xC). */
igObjectRef igBoolObject::arkRegister() {
    func_00238790();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igBoolObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igBoolObject's meta object, registering the class first when it is not registered yet. */
igMetaObject* igBoolObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBoolObject_k_value;

/* Adds igBoolObject's own meta-fields after the inherited ones, in order: `_value` (bool). */
void igBoolObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_value"};
    static igMetaField** slots[] = {&igBoolObject_k_value};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Points the pump at an object's field: keeps the object, looks the field up by name in the
   object's meta, and keeps the field's class and field names so slot 0x40 can find it again. */
void igDataPump::setDestination(const igObjectRef& object, const char* fieldName) {
    _destObj = object;
    _destMeta = ig_meta_object_find_meta_field(object->getMeta(), fieldName);
    _destMetaClassName = _destMeta->_parentMetaObject->_name._string;
    _destMetaFieldName = _destMeta->_fieldName._string;
}

/* Sets the interface (`_dpi`) that computes the pumped value. */
void igDataPump::setInterface(const igRef<igDataPumpInterface>& dpi) {
    _dpi = dpi;
}

/* Pumps one value: when the interface's output field fits the destination field's type, the
   interface computes its value at `time`, the value is stored into the destination object's field
   and the field's invariance function, if any, runs on the object. False on a type mismatch. */
#ifdef NON_MATCHING
static igMetaField* sInvarianceField;

bool igDataPump::update(long time) {
    igRef<igMetaField> field = _dpi->getValueMetaField();
    igMetaObject* destMeta = _destMeta->getMeta();
    bool mismatch = !func_0015DE80(field->getMeta(), destMeta);
    if (mismatch) {
        return false;
    }
    _dpi->update(time);
    _destMeta->fieldFromValue(_destObj, (char*)(igDataPumpInterface*)_dpi + field->_offset);
    if (!sInvarianceField) {
        sInvarianceField = ig_meta_object_find_meta_field(igMetaField::_Meta, "_invarianceFunction");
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

/* Slot 0x40: finds `_destMeta` again from the saved class and field names (the field pointer is
   not persistent, so a loaded pump rebuilds it). Leaves it unchanged when the class is unknown. */
void igDataPump::readFilePostProcess() {
    igRef<igMetaObject> meta;
    meta = func_0015E060(_destMetaClassName._string);
    if (meta) {
        _destMeta = ig_meta_object_find_meta_field(meta, _destMetaFieldName._string);
    }
}

/* Slot 0x34: empty. */
void igDataPump::writeObjectPreProcess() {
}

/* Slot 0x54: returns the meta-field of `_tmp`, the float this interface computes. */
igMetaField* igDataPumpFloatLinearInterface::getValueMetaField() {
    return igDataPumpFloatLinearInterface_k_tmp;
}

/* Sets the float source whose keys the interface interpolates. */
void igDataPumpFloatLinearInterface::setSource(const igRef<igDataPumpFloatSource>& source) {
    _source = source;
}

/* Slot 0x58: sets `_tmp` to the linear blend of the two float keys around `time`. False without a
   source. */
bool igDataPumpFloatLinearInterface::update(long time) {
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

/* Returns the float value of key `index`. */
float igDataPumpFloatSource::getValue(int index) {
    return ((float*)_floatList->_data)[index];
}

/* Returns the info's pump list. */
igDataPumpList* igDataPumpInfo::getDataPumpList() {
    return _dataPumpList;
}

/* Appends a pump to the info's list. Always true. */
bool igDataPumpInfo::addDataPump(igDataPump* pump) {
    _dataPumpList->append(pump);
    return true;
}

/* Removes a pump from the info's list; false when it is not there. */
bool igDataPumpInfo::removeDataPump(igDataPump* pump) {
    igDataPumpList* list = _dataPumpList;
    int index = list->find(pump);
    if (index != -1) {
        _dataPumpList->removeAt(index);
        return true;
    }
    return false;
}

/* Appends every pump of another list to the info's list. Always true. */
bool igDataPumpInfo::addDataPumps(igDataPumpList* list) {
    int i;
    int count = list->_count;
    for (i = 0; i < count; i++) {
        _dataPumpList->append(((igObject**)list->_data)[i]);
    }
    return true;
}

/* Updates every pump in the manager's list to `time` (each result is ignored). Always true. */
bool igDataPumpManager::update(long time) {
    int i;
    int count = _dataPumpList->_count;
    for (i = 0; i < count; i++) {
        ((igDataPump**)_dataPumpList->_data)[i]->update(time);
    }
    return true;
}

/* Appends every pump of a list to the manager's list. Always true. */
bool igDataPumpManager::addDataPumps(igDataPumpList* list) {
    int i;
    int count = list->_count;
    for (i = 0; i < count; i++) {
        _dataPumpList->append(((igObject**)list->_data)[i]);
    }
    return true;
}

/* Takes over the pumps of a loaded igDataPumpInfo (adds its list). Always true. */
bool igDataPumpManager::addInfo(igDataPumpInfo* info) {
    addDataPumps(info->getDataPumpList());
    return true;
}

/* Maps `time` into the source's range by `_timeMode` (into `*t`), binary-searches the key times
   and returns the two keys to blend between: indices `*i0`, `*i1` and their times `*t0`, `*t1`
   (the same key twice on an exact hit in REPEAT and BOUNCE). In CLAMP the original loses the upper
   clamp to `_timeDuration` (the next test overwrites it), so only `_timeStart` clamps. */
#ifdef NON_MATCHING
void igDataPumpSource::getKeys(long time, long* t, int* i0, long* t0, int* i1, long* t1) {
    bool exact = false;
    igLongList* list = _timeList;
    bool backward = false;
    long range;
    int count = list->_count;
    int index = 0;
    long key = ((long*)list->_data)[0];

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
        range = _timeDuration - _timeStart;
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
        range = _timeDuration - _timeStart;
        *t = time - _timeStart;
        *t = *t % range;
        if (*t < 0) {
            *t = *t + range;
        }
        *t = *t + _timeStart;
    } else {
        range = _timeDuration - _timeStart + 1;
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

/* Slot 0x54: returns the meta-field of `_tmp`, the igVec3f this interface computes. */
igMetaField* igDataPumpVec3fLinearInterface::getValueMetaField() {
    return igDataPumpVec3fLinearInterface_k_tmp;
}

/* Sets the igVec3f source whose keys the interface interpolates. */
void igDataPumpVec3fLinearInterface::setSource(const igRef<igDataPumpVec3fSource>& source) {
    _source = source;
}

/* Slot 0x58: sets `_tmp` to the linear blend of the two igVec3f keys around `time` (the first key
   when both have the same time). False without a source. */
bool igDataPumpVec3fLinearInterface::update(long time) {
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

/* Returns the igVec3f value of key `index`. */
igVec3f igDataPumpVec3fSource::getValue(int index) {
    return ((igVec3f*)_v3fList->_data)[index];
}

/* Slot 0x54: returns the meta-field of `_tmp`, the igVec4f this interface computes. */
igMetaField* igDataPumpVec4fBezierInterface::getValueMetaField() {
    return igDataPumpVec4fBezierInterface_k_tmp;
}

/* Sets the igVec4f source whose control points the interface evaluates. */
void igDataPumpVec4fBezierInterface::setSource(const igRef<igDataPumpVec4fSource>& source) {
    _source = source;
}

/* Slot 0x58: sets `_tmp` to the cubic Bezier curve through key `i0`'s four control points at the
   key fraction of `time` (1 when both keys share a time), printing two debug lines. False without
   a source. */
bool igDataPumpVec4fBezierInterface::update(long time) {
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

/* Slot 0x54: returns the meta-field of `_tmp`, the igVec4f this interface computes. */
igMetaField* igDataPumpVec4fLinearInterface::getValueMetaField() {
    return igDataPumpVec4fLinearInterface_k_tmp;
}

/* Sets the igVec4f source whose keys the interface interpolates. */
void igDataPumpVec4fLinearInterface::setSource(const igRef<igDataPumpVec4fSource>& source) {
    _source = source;
}

/* Slot 0x58: sets `_tmp` to the linear blend of the two igVec4f keys around `time` (the first key
   when both have the same time). False without a source. */
bool igDataPumpVec4fLinearInterface::update(long time) {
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

/* Returns the igVec4f value of key `index`. */
igVec4f igDataPumpVec4fSource::getValue(int index) {
    return ((igVec4f*)_v4fList->_data)[index];
}

/* Returns key `index`'s run of `_sourceCount` igVec4f values (the Bezier interface's four control
   points). */
igVec4f* igDataPumpVec4fSource::getValues(int index) {
    return &((igVec4f*)_v4fList->_data)[_sourceCount * index];
}

/* Pushes a copy of the top pre-multiplied by `m` (0x1D9D70), or `m` itself on an empty stack.
   Returns the new element's index. */
int igMatrixStack::pushPreMultiply(const igMatrix44f* m) {
    if (getCount() == 0) {
        return push(m);
    }
    int index = pushTop();
    ig_matrix44f_pre_multiply(getTop(), m);
    return index;
}

/* Pushes a copy of the top post-multiplied by `m` (0x1D9B90), or `m` itself on an empty stack.
   Returns the new element's index. */
int igMatrixStack::pushPostMultiply(const igMatrix44f* m) {
    if (getCount() == 0) {
        return push(m);
    }
    int index = pushTop();
    ig_matrix44f_multiply(getTop(), getTop(), m);
    return index;
}

/* Pre-multiplies the top matrix by `m` in place (0x1D9D70). */
void igMatrixStack::preMultiplyTop(const igMatrix44f* m) {
    ig_matrix44f_pre_multiply(getTop(), m);
}

/* Post-multiplies the top matrix by `m` in place (0x1D9B90). */
void igMatrixStack::postMultiplyTop(const igMatrix44f* m) {
    ig_matrix44f_multiply(getTop(), getTop(), m);
}

/* Reads an int setting from the registry (0x166100, arguments passed on unchanged); the PS2
   visual context reads its sizes through it. Class and name unknown. */
extern "C" bool func_0023DA10(igRegistry* registry, int section, const char* name, int* value, int defaultValue, int a) {
    return func_00166100(registry, section, name, value, defaultValue, a);
}

/* Reads a string setting from the registry (0x1661C0, arguments passed on unchanged). */
extern "C" bool func_0023DA20(igRegistry* registry, int section, const char* name, igRef<igStringObj>* value, const char* defaultValue, int a) {
    return func_001661C0(registry, section, name, value, defaultValue, a);
}

/* Reads a bool setting from the registry (0x1668A0, arguments passed on unchanged). */
extern "C" bool func_0023DA30(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a) {
    return func_001668A0(registry, section, name, value, defaultValue, a);
}

/* Slot 0x50: returns igDataPumpVec4fLinearInterface's meta object. */
igMetaObject* igDataPumpVec4fLinearInterface::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpVec4fBezierInterface's meta object. */
igMetaObject* igDataPumpVec4fBezierInterface::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpVec3fLinearInterface's meta object. */
igMetaObject* igDataPumpVec3fLinearInterface::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpFloatLinearInterface's meta object. */
igMetaObject* igDataPumpFloatLinearInterface::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPump's meta object. */
igMetaObject* igDataPump::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBoolObject's meta object. */
igMetaObject* igBoolObject::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpFloatSource's meta object. */
igMetaObject* igDataPumpFloatSource::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpInfo's meta object. */
igMetaObject* igDataPumpInfo::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpList's meta object. */
igMetaObject* igDataPumpList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpManager's meta object. */
igMetaObject* igDataPumpManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpVec3fSource's meta object. */
igMetaObject* igDataPumpVec3fSource::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpInterface's meta object. */
igMetaObject* igDataPumpInterface::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpVec4fSource's meta object. */
igMetaObject* igDataPumpVec4fSource::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataPumpSource's meta object. */
igMetaObject* igDataPumpSource::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igFloatObject's meta object. */
igMetaObject* igFloatObject::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igIntObject's meta object. */
igMetaObject* igIntObject::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMatrixObject's meta object. */
igMetaObject* igMatrixObject::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMatrixObjectList's meta object. */
igMetaObject* igMatrixObjectList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNonRefCountedMatrixObjectList's meta object. */
igMetaObject* igNonRefCountedMatrixObjectList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMatrixStack's meta object. */
igMetaObject* igMatrixStack::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igLongStack's meta object. */
igMetaObject* igLongStack::getMeta() {
    return _Meta;
}





