/* Windows, interface managers and controllers (handbook 2.3): Alchemy's input layer. A window
   (igWindow, on the PS2 igPsx2Window) and a controller manager (igPsx2ControllerManager, which
   opens the pads and keeps one igPsx2Controller per port and slot) are devices of an interface
   manager. igInterfaceManager::update updates each device, the controllers read their pads with
   libpad and send what changed to the manager, and igDefaultInterfaceManager hands each event to
   an optional callback. The meta boilerplate of the eleven classes comes first. */
#include "common.h"
#include "alchemy/igArkCore.h"
#include "alchemy/igIntMetaField.h" /* hand */
#include "alchemy/igObjectRefMetaField.h"
#include "alchemy/igMemoryRefMetaField.h"
#include "alchemy/igEnumMetaField.h"
#include "alchemy/igFloatArrayMetaField.h"
#include "alchemy/igUnsignedCharArrayMetaField.h"
#include "alchemy/igMetaEnum.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igPsx2Window.h"
#include "alchemy/igDefaultInterfaceManager.h"
#include "alchemy/igEventProducerList.h"
#include "alchemy/igControllerList.h"
#include "alchemy/igPsx2ControllerManager.h"
#include "alchemy/igController.h"
#include "alchemy/igNonRefCountedObjectStack.h"
#include "alchemy/igPsx2Controller.h"
#include "alchemy/igStringObj.h"
#include "string.h"

/* Registration functions of classes defined in other files (names unknown yet). */
extern "C" igObjectRef func_0015F280(); /* igObject */
extern "C" igMetaObject* ig_object_get_static_meta(); /* igObject: returns its _Meta */
extern "C" igObjectRef ig_object_list_ark_register(); /* igObjectList */
extern "C" igMetaObject* ig_object_list_get_static_meta(); /* igObjectList: returns its _Meta */
extern "C" igMetaField* func_0011EDB0(igMemoryPool* pool); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_0011D500(igMemoryPool* pool); /* makes the meta-field of a raw function pointer */
extern "C" igMetaField* func_00121250(igMemoryPool* pool); /* makes an igMemoryRefMetaField */
extern "C" igMetaField* func_0012FF10(igMemoryPool* pool); /* makes an igBoolMetaField */
extern "C" void ig_visual_context_register_class(); /* registerClass of igVisualContext (alchemy_1911B0) */
extern "C" igMetaField* func_001252B0(igMemoryPool* pool); /* makes an igIntMetaField */
extern "C" igMetaField* func_0011AAF0(igMemoryPool* pool); /* makes an igStringMetaField */
extern "C" igMetaField* func_00128E30(igMemoryPool* pool); /* makes an igEnumMetaField */
extern "C" igMetaField* func_00116CD0(igMemoryPool* pool); /* makes an igUnsignedShortMetaField */
extern "C" igMetaField* ig_float_array_meta_field_instantiate_from_pool(igMemoryPool* pool); /* makes an igFloatArrayMetaField */
extern "C" igMetaField* ig_unsigned_char_array_meta_field_instantiate_from_pool(igMemoryPool* pool); /* makes an igUnsignedCharArrayMetaField */
/* Default values of meta-fields (int, bool, string, unsigned short, enum). */
extern "C" void ig_int_meta_field_set_default_value(igMetaField* field, int value);
extern "C" void ig_bool_meta_field_set_default_value(igMetaField* field, bool value);
extern "C" void ig_string_meta_field_set_default_value(igMetaField* field, const char* value);
extern "C" void ig_unsigned_short_meta_field_set_default_value(igMetaField* field, unsigned short value);
extern "C" void ig_enum_meta_field_set_default_value(igMetaField* field, int* value);
/* Builds an igMetaEnum from its name, member names and values (0x15BF90). */
extern "C" igMetaEnum* ig_meta_enum_create(const char* name, const char** names, int* values,
                                     int count);
extern "C" igMetaEnum* func_00134EA0(); /* the igMetaEnum of igPsx2Controller::_type */
/* Sony libpad. */
extern "C" int padSetActDirect(int port, int slot, const unsigned char* data);
extern "C" int padRead(int port, int slot, unsigned char* data);
/* igIntMetaField's prototype field, set up by igIntMetaField::registerClass. */
extern "C" igMetaField* D_0046FCC8;
/* Sony libpad and libmtap (the func_ names are not identified yet). */
extern "C" int padInit(int mode);
extern "C" int padPortOpen(int port, int slot, void* buffer);
extern "C" int padPortClose(int port, int slot);
extern "C" int padGetState(int port, int slot);
extern "C" int padGetReqState(int port, int slot);
extern "C" int padSetMainMode(int port, int slot, int mode, int lock);
extern "C" int padSetActAlign(int port, int slot, const unsigned char* data);
extern "C" int padInfoPressMode(int port, int slot);
extern "C" int padEnterPressMode(int port, int slot);
extern "C" int padExitPressMode(int port, int slot);
extern "C" int func_0028EBE8(int port, int slot, int term, int offset); /* padInfoMode */
extern "C" int func_0028E9A8(int port, int slot, int actuator, int term); /* padInfoAct */
extern "C" int sceMtapPortOpen(int port);
extern "C" int func_00291070(); /* sceMtapInit? */
/* Memory: an aligned block and its release. */
extern "C" void* ig_malloc_aligned(int size, int align);
extern "C" void ig_free_block(void* block);
/* Loads an IRX module (name, then three words: 1, 0, 0 here). */
extern "C" igResult func_00188C40(const char* name, int a, int b, int c);
/* The registry's string lookup (0x1661C0). */
extern "C" bool func_001661C0(igRegistry* registry, int section, const char* name,
                              igRef<igStringObj>* value, const char* defaultValue, int a);
extern "C" const char* D_003F0408; /* the string used when the value has no buffer */
/* Appends an object to an igObjectList (0x161B00). */
/* The memory pool of an object (0x160E30) and igVisualContext::instantiateFromPool (0x191E80). */
extern "C" igMemoryPool* func_00160E30(igObject* object);
extern "C" igVisualContext* ig_visual_context_instantiate_from_pool(igMemoryPool* pool);
/* include/stdio.h has no extern "C" guard. */
extern "C" int printf(const char* format, ...);

/* The file's module-init flag (0x46E9D0). */
static bool sModuleInitialised;

/* The file's module init, which every arkRegister in the file runs first. All that is left of it
   is the flag that makes it run once. */
extern "C" void func_0018D5C0() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}

/* Registers igWindow when needed and returns a new instance made in the given memory pool. */
igWindow* igWindow::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igWindow*)func_0015D620(_Meta, pool);
}

/* Registers igWindow by handing its arkRegister to the meta system (0x15E780). */
void igWindow::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igWindow's meta object (base
   igEventProducer, instance size 8, abstract). */
igObjectRef igWindow::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, igEventProducer::arkRegister,
                                     igEventProducer::getStaticMeta, getClassMeta, "igWindow", 8,
                                     NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igWindow's meta object, registering the class first when it is not registered yet. */
igMetaObject* igWindow::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igEventProducer's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igEventProducer::getStaticMeta() {
    return _Meta;
}

/* Sets the abstract proxy, so that instantiating igWindow makes an igPsx2Window. */
void igWindow::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2Window::getClassMeta;
}

/* Returns igPsx2Window's meta object, registering the class first when it is not registered yet. */
igMetaObject* igPsx2Window::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igInterfaceManager by handing its arkRegister to the meta system (0x15E780). */
void igInterfaceManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igInterfaceManager's meta object (base
   igObject, instance size 0xC, abstract; depends on igEventProducerList). */
igObjectRef igInterfaceManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventProducerList::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igInterfaceManager", 0xC, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

/* Returns igInterfaceManager's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igInterfaceManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igInterfaceManager_k_devices;

/* Adds igInterfaceManager's own meta-fields after the inherited ones: `_devices` (object
   references of igEventProducerList). Sets the abstract proxy, so that instantiating
   igInterfaceManager makes an igDefaultInterfaceManager. */
void igInterfaceManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_devices"};
    static igMetaField** slots[] = {&igInterfaceManager_k_devices};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igEventProducerList::_Meta) {
        igEventProducerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igEventProducerList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igDefaultInterfaceManager::getClassMeta;
}

/* Returns igDefaultInterfaceManager's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igDefaultInterfaceManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igEventProducerList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igEventProducerList::instantiateVtable() {
    igEventProducerList* object = new (0) igEventProducerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igEventProducerList by handing its arkRegister to the meta system (0x15E780). */
void igEventProducerList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igEventProducerList's meta object (base
   igObjectList, instance size 0x14; depends on igEventProducer). */
igObjectRef igEventProducerList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventProducer::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igEventProducerList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igEventProducerList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igEventProducerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igEventProducer by handing its arkRegister to the meta system (0x15E780). */
void igEventProducer::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igEventProducer's meta object (base
   igObject, instance size 8, abstract). */
igObjectRef igEventProducer::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igEventProducer", 8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igEventProducer's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igEventProducer::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igNonRefCountedObjectStack's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igNonRefCountedObjectStack::getStaticMeta() {
    return _Meta;
}

/* Builds a throwaway igControllerList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igControllerList::instantiateVtable() {
    igControllerList* object = new (0) igControllerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igControllerList by handing its arkRegister to the meta system (0x15E780). */
void igControllerList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igControllerList's meta object (base
   igObjectList, instance size 0x14; depends on igController). */
igObjectRef igControllerList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igController::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igControllerList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igControllerList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igControllerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igDefaultInterfaceManager when needed and returns a new instance made in the given
   memory pool. */
igDefaultInterfaceManager* igDefaultInterfaceManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDefaultInterfaceManager*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDefaultInterfaceManager (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDefaultInterfaceManager::instantiateVtable() {
    igDefaultInterfaceManager* object = new (0) igDefaultInterfaceManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDefaultInterfaceManager by handing its arkRegister to the meta system (0x15E780). */
void igDefaultInterfaceManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDefaultInterfaceManager's meta object
   (base igInterfaceManager, instance size 0x4C). */
igObjectRef igDefaultInterfaceManager::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, igInterfaceManager::arkRegister,
                                     igInterfaceManager::getStaticMeta, getClassMeta,
                                     "igDefaultInterfaceManager", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igInterfaceManager's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igInterfaceManager::getStaticMeta() {
    return _Meta;
}

igMetaField* igDefaultInterfaceManager_k_mouseMotionFunction;
igMetaField* igDefaultInterfaceManager_k_mouseButtonDownFunction;
igMetaField* igDefaultInterfaceManager_k_mouseButtonUpFunction;
igMetaField* igDefaultInterfaceManager_k_windowMoveFunction;
igMetaField* igDefaultInterfaceManager_k_windowResizeFunction;
igMetaField* igDefaultInterfaceManager_k_windowCloseFunction;
igMetaField* igDefaultInterfaceManager_k_controllerJoystickMotionFunction;
igMetaField* igDefaultInterfaceManager_k_controllerButtonDownFunction;
igMetaField* igDefaultInterfaceManager_k_controllerButtonUpFunction;
igMetaField* igDefaultInterfaceManager_k_controllerButtonPressureFunction;
igMetaField* igDefaultInterfaceManager_k_controllerConnectionFunction;
igMetaField* igDefaultInterfaceManager_k_controllerDisconnectionFunction;
igMetaField* igDefaultInterfaceManager_k_controllerSliderFunction;
igMetaField* igDefaultInterfaceManager_k_controllerPointOfViewFunction;
igMetaField* igDefaultInterfaceManager_k_keyDownFunction;
igMetaField* igDefaultInterfaceManager_k_keyUpFunction;

/* Adds igDefaultInterfaceManager's own meta-fields after the inherited ones, in order:
   `_mouseMotionFunction` (raw pointer), `_mouseButtonDownFunction` (raw pointer),
   `_mouseButtonUpFunction` (raw pointer), `_windowMoveFunction` (raw pointer),
   `_windowResizeFunction` (raw pointer), `_windowCloseFunction` (raw pointer),
   `_controllerJoystickMotionFunction` (raw pointer), `_controllerButtonDownFunction` (raw
   pointer), `_controllerButtonUpFunction` (raw pointer), `_controllerButtonPressureFunction` (raw
   pointer), `_controllerConnectionFunction` (raw pointer), `_controllerDisconnectionFunction`
   (raw pointer), `_controllerSliderFunction` (raw pointer), `_controllerPointOfViewFunction` (raw
   pointer), `_keyDownFunction` (raw pointer), `_keyUpFunction` (raw pointer). */
void igDefaultInterfaceManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        func_0011D500, func_0011D500, func_0011D500, func_0011D500,
        func_0011D500, func_0011D500, func_0011D500, func_0011D500,
        func_0011D500, func_0011D500, func_0011D500, func_0011D500,
        func_0011D500, func_0011D500, func_0011D500, func_0011D500,
    };
    static const char* names[] = {
        "_mouseMotionFunction",
        "_mouseButtonDownFunction",
        "_mouseButtonUpFunction",
        "_windowMoveFunction",
        "_windowResizeFunction",
        "_windowCloseFunction",
        "_controllerJoystickMotionFunction",
        "_controllerButtonDownFunction",
        "_controllerButtonUpFunction",
        "_controllerButtonPressureFunction",
        "_controllerConnectionFunction",
        "_controllerDisconnectionFunction",
        "_controllerSliderFunction",
        "_controllerPointOfViewFunction",
        "_keyDownFunction",
        "_keyUpFunction",
    };
    static igMetaField** slots[] = {
        &igDefaultInterfaceManager_k_mouseMotionFunction,
        &igDefaultInterfaceManager_k_mouseButtonDownFunction,
        &igDefaultInterfaceManager_k_mouseButtonUpFunction,
        &igDefaultInterfaceManager_k_windowMoveFunction,
        &igDefaultInterfaceManager_k_windowResizeFunction,
        &igDefaultInterfaceManager_k_windowCloseFunction,
        &igDefaultInterfaceManager_k_controllerJoystickMotionFunction,
        &igDefaultInterfaceManager_k_controllerButtonDownFunction,
        &igDefaultInterfaceManager_k_controllerButtonUpFunction,
        &igDefaultInterfaceManager_k_controllerButtonPressureFunction,
        &igDefaultInterfaceManager_k_controllerConnectionFunction,
        &igDefaultInterfaceManager_k_controllerDisconnectionFunction,
        &igDefaultInterfaceManager_k_controllerSliderFunction,
        &igDefaultInterfaceManager_k_controllerPointOfViewFunction,
        &igDefaultInterfaceManager_k_keyDownFunction,
        &igDefaultInterfaceManager_k_keyUpFunction,
    };
    static int offsets[] = {
        0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28,
        0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48,
    };
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 16);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igControllerManager when needed and returns a new instance made in the given memory
   pool. */
igControllerManager* igControllerManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igControllerManager*)func_0015D620(_Meta, pool);
}

/* Registers igControllerManager by handing its arkRegister to the meta system (0x15E780). */
void igControllerManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igControllerManager's meta object (base
   igEventProducer, instance size 0xC, abstract; depends on igControllerList). */
igObjectRef igControllerManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igControllerList::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, igEventProducer::arkRegister,
                                     igEventProducer::getStaticMeta, getClassMeta,
                                     "igControllerManager", 0xC, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

/* Returns igControllerManager's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igControllerManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igControllerManager_k_controllers;

/* Adds igControllerManager's own meta-fields after the inherited ones: `_controllers` (object
   references of igControllerList). Sets the abstract proxy, so that instantiating
   igControllerManager makes an igPsx2ControllerManager. */
void igControllerManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_controllers"};
    static igMetaField** slots[] = {&igControllerManager_k_controllers};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igControllerList::_Meta) {
        igControllerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igControllerList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2ControllerManager::getClassMeta;
}

/* Returns igPsx2ControllerManager's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPsx2ControllerManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igController by handing its arkRegister to the meta system (0x15E780). */
void igController::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igController's meta object (base
   igEventProducer, instance size 0x10, abstract). */
igObjectRef igController::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, igEventProducer::arkRegister,
                                     igEventProducer::getStaticMeta, getClassMeta, "igController",
                                     0x10, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igController's meta object, registering the class first when it is not registered yet. */
igMetaObject* igController::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igController_k_buttonMap;
igMetaField* igController_k_isMapped;

/* Adds igController's own meta-fields after the inherited ones: `_buttonMap`, `_isMapped`. Sets
   the abstract proxy, so that instantiating igController makes an igPsx2Controller. */
void igController::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_0012FF10};
    static const char* names[] = {"_buttonMap", "_isMapped"};
    static igMetaField** slots[] = {&igController_k_buttonMap, &igController_k_isMapped};
    static int offsets[] = {8, 0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMemoryRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!D_0046FCC8) {
        igIntMetaField::registerClass();
    }
    field->_memType = D_0046FCC8;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2Controller::getClassMeta;
}

/* Returns igPsx2Controller's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPsx2Controller::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igPsx2Window (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2Window::instantiateVtable() {
    igPsx2Window* object = new (0) igPsx2Window;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2Window by handing its arkRegister to the meta system (0x15E780). */
void igPsx2Window::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2Window's meta object (base
   igWindow, instance size 0x38). */
igObjectRef igPsx2Window::arkRegister() {
    static igRegisterClassFunction dependencies[] = {ig_visual_context_register_class, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, igWindow::arkRegister,
                                     igWindow::getStaticMeta, getClassMeta, "igPsx2Window", 0x38,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igWindow's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igWindow::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2Window_k_width;
igMetaField* igPsx2Window_k_height;
igMetaField* igPsx2Window_k_originX;
igMetaField* igPsx2Window_k_originY;
igMetaField* igPsx2Window_k_vc;
igMetaField* igPsx2Window_k_controllerEnabled;
igMetaField* igPsx2Window_k_winName;
igMetaField* igPsx2Window_k_renderDestinationHandle;
igMetaField* igPsx2Window_k_open;
igMetaField* igPsx2Window_k_bpp;
igMetaField* igPsx2Window_k_alpha;
igMetaField* igPsx2Window_k_bppDepth;

/* Adds igPsx2Window's own meta-fields after the inherited ones, in order: `_width` (int),
   `_height` (int), `_originX` (int), `_originY` (int), `_vc` (igVisualContext reference),
   `_controllerEnabled` (bool), `_winName` (string), `_renderDestinationHandle` (int), `_open`
   (bool), `_bpp` (int), `_alpha` (int), `_bppDepth` (int). */
void igPsx2Window::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_0011EDB0, func_0012FF10,
        func_0011AAF0, func_001252B0, func_0012FF10, func_001252B0, func_001252B0, func_001252B0,
    };
    static const char* names[] = {
        "_width", "_height", "_originX", "_originY", "_vc", "_controllerEnabled",
        "_winName", "_renderDestinationHandle", "_open", "_bpp", "_alpha", "_bppDepth",
    };
    static igMetaField** slots[] = {
        &igPsx2Window_k_width, &igPsx2Window_k_height, &igPsx2Window_k_originX,
        &igPsx2Window_k_originY, &igPsx2Window_k_vc, &igPsx2Window_k_controllerEnabled,
        &igPsx2Window_k_winName, &igPsx2Window_k_renderDestinationHandle, &igPsx2Window_k_open,
        &igPsx2Window_k_bpp, &igPsx2Window_k_alpha, &igPsx2Window_k_bppDepth,
    };
    static int offsets[] = {
        0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34,
    };
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 12);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), 640);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 1), 448);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 5), true);
    ig_string_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 6), NULL);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 7), -1);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 9), 24);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 10), 8);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 11), 32);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igWindow::getClassMeta;
}

static igMetaEnum* sMultitapPortMetaEnum;

/* Returns the MultitapPort enum (NONE, PORT0, PORT1, ALL) that describes `_multitap`, building it
   on the first call. */
igMetaEnum* igPsx2ControllerManager::getMultitapPortMetaEnum() {
    static const char* names[] = {"NONE", "PORT0", "PORT1", "ALL"};
    static int values[] = {NONE, PORT0, PORT1, ALL};
    if (!sMultitapPortMetaEnum) {
        sMultitapPortMetaEnum = ig_meta_enum_create("MultitapPort", names, values, 4);
    }
    return sMultitapPortMetaEnum;
}

/* Builds a throwaway igPsx2ControllerManager (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2ControllerManager::instantiateVtable() {
    igPsx2ControllerManager* object = new (0) igPsx2ControllerManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2ControllerManager by handing its arkRegister to the meta system (0x15E780). */
void igPsx2ControllerManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2ControllerManager's meta object
   (base igControllerManager, instance size 0x14). */
igObjectRef igPsx2ControllerManager::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, igControllerManager::arkRegister,
                                     igControllerManager::getStaticMeta, getClassMeta,
                                     "igPsx2ControllerManager", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igControllerManager's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igControllerManager::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2ControllerManager_k_multitap;
igMetaField* igPsx2ControllerManager_k_validControllerManager;
igMetaField* igPsx2ControllerManager_k_loadIRXs;

/* Adds igPsx2ControllerManager's own meta-fields after the inherited ones, in order: `_multitap`
   (enum), `_validControllerManager` (bool), `_loadIRXs` (bool). */
void igPsx2ControllerManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_0012FF10, func_0012FF10};
    static const char* names[] = {"_multitap", "_validControllerManager", "_loadIRXs"};
    static igMetaField** slots[] = {
        &igPsx2ControllerManager_k_multitap,
        &igPsx2ControllerManager_k_validControllerManager,
        &igPsx2ControllerManager_k_loadIRXs,
    };
    static int offsets[] = {0x0C, 0x10, 0x11};
    static int multitapDefault = NONE;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    ig_enum_meta_field_set_default_value(field, &multitapDefault);
    field->_getMetaEnumFunction = getMultitapPortMetaEnum;
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 2), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

static igMetaEnum* sControllerPhaseMetaEnum;

/* Returns the ControllerPhase enum (SET_TYPE to GET_DATA, the steps of update) that describes
   `_phase`, building it on the first call. */
igMetaEnum* igPsx2Controller::getControllerPhaseMetaEnum() {
    static const char* names[] = {
        "SET_TYPE", "SET_ANALOG_SWITCH", "WAIT_SET_ANALOG_SWITCH", "SET_ACTUATORS",
        "WAIT_SET_ACTUATORS", "SET_PRESSURE_BUTTONS", "WAIT_SET_PRESSURE_BUTTONS", "GET_DATA",
    };
    static int values[] = {
        SET_TYPE, SET_ANALOG_SWITCH, WAIT_SET_ANALOG_SWITCH, SET_ACTUATORS,
        WAIT_SET_ACTUATORS, SET_PRESSURE_BUTTONS, WAIT_SET_PRESSURE_BUTTONS, GET_DATA,
    };
    if (!sControllerPhaseMetaEnum) {
        sControllerPhaseMetaEnum = ig_meta_enum_create("ControllerPhase", names, values, 8);
    }
    return sControllerPhaseMetaEnum;
}

/* Registers igPsx2Controller when needed and returns a new instance made in the given memory
   pool. */
igPsx2Controller* igPsx2Controller::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2Controller*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igPsx2Controller (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2Controller::instantiateVtable() {
    igPsx2Controller* object = new (0) igPsx2Controller;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2Controller by handing its arkRegister to the meta system (0x15E780). */
void igPsx2Controller::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2Controller's meta object (base
   igController, instance size 0x6C; depends on igWindow). */
igObjectRef igPsx2Controller::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igWindow::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, igController::arkRegister,
                                     igController::getStaticMeta, getClassMeta,
                                     "igPsx2Controller", 0x6C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igController's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igController::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2Controller_k_id;
igMetaField* igPsx2Controller_k_curr_id;
igMetaField* igPsx2Controller_k_term_id;
igMetaField* igPsx2Controller_k_buttonCount;
igMetaField* igPsx2Controller_k_joyCount;
igMetaField* igPsx2Controller_k_attachedWindow;
igMetaField* igPsx2Controller_k_x;
igMetaField* igPsx2Controller_k_y;
igMetaField* igPsx2Controller_k_connected;
igMetaField* igPsx2Controller_k_type;
igMetaField* igPsx2Controller_k_slot;
igMetaField* igPsx2Controller_k_port;
igMetaField* igPsx2Controller_k_buttonState;
igMetaField* igPsx2Controller_k_dmaBuffer;
igMetaField* igPsx2Controller_k_oldJoyX;
igMetaField* igPsx2Controller_k_oldJoyY;
igMetaField* igPsx2Controller_k_analogState;
igMetaField* igPsx2Controller_k_lockState;
igMetaField* igPsx2Controller_k_usePressure;
igMetaField* igPsx2Controller_k_hasPressure;
igMetaField* igPsx2Controller_k_phase;
igMetaField* igPsx2Controller_k_reseting;

/* Adds igPsx2Controller's own meta-fields after the inherited ones, in order: `_id` (unsigned
   short), `_curr_id` (unsigned short), `_term_id` (unsigned short), `_buttonCount` (int),
   `_joyCount` (unsigned short), `_attachedWindow` (igWindow reference), `_x` (float array), `_y`
   (float array), `_connected` (bool), `_type` (enum), `_slot` (int), `_port` (int),
   `_buttonState` (unsigned short), `_dmaBuffer` (raw pointer), `_oldJoyX` (unsigned char array),
   `_oldJoyY` (unsigned char array), `_analogState` (bool), `_lockState` (bool), `_usePressure`
   (bool), `_hasPressure` (bool), `_phase` (enum), `_reseting` (bool). */
void igPsx2Controller::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        func_00116CD0, func_00116CD0, func_00116CD0, func_001252B0, func_00116CD0, func_0011EDB0,
        ig_float_array_meta_field_instantiate_from_pool, ig_float_array_meta_field_instantiate_from_pool, func_0012FF10, func_00128E30, func_001252B0, func_001252B0,
        func_00116CD0, func_0011D500, ig_unsigned_char_array_meta_field_instantiate_from_pool, ig_unsigned_char_array_meta_field_instantiate_from_pool, func_0012FF10, func_0012FF10,
        func_0012FF10, func_0012FF10, func_00128E30, func_0012FF10,
    };
    static const char* names[] = {
        "_id", "_curr_id", "_term_id", "_buttonCount", "_joyCount", "_attachedWindow",
        "_x", "_y", "_connected", "_type", "_slot", "_port",
        "_buttonState", "_dmaBuffer", "_oldJoyX", "_oldJoyY", "_analogState", "_lockState",
        "_usePressure", "_hasPressure", "_phase", "_reseting",
    };
    static igMetaField** slots[] = {
        &igPsx2Controller_k_id, &igPsx2Controller_k_curr_id, &igPsx2Controller_k_term_id,
        &igPsx2Controller_k_buttonCount, &igPsx2Controller_k_joyCount,
        &igPsx2Controller_k_attachedWindow, &igPsx2Controller_k_x, &igPsx2Controller_k_y,
        &igPsx2Controller_k_connected, &igPsx2Controller_k_type, &igPsx2Controller_k_slot,
        &igPsx2Controller_k_port, &igPsx2Controller_k_buttonState, &igPsx2Controller_k_dmaBuffer,
        &igPsx2Controller_k_oldJoyX, &igPsx2Controller_k_oldJoyY,
        &igPsx2Controller_k_analogState, &igPsx2Controller_k_lockState,
        &igPsx2Controller_k_usePressure, &igPsx2Controller_k_hasPressure,
        &igPsx2Controller_k_phase, &igPsx2Controller_k_reseting,
    };
    static int offsets[] = {
        0x10, 0x12, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x2C, 0x34, 0x38, 0x3C,
        0x40, 0x44, 0x48, 0x4C, 0x4E, 0x50, 0x51, 0x52, 0x53, 0x54, 0x58,
    };
    static int typeDefault = 1;
    static int phaseDefault = SET_TYPE;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 22);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 3), 16);
    ig_unsigned_short_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 4), 2);
    field = ig_meta_object_get_meta_field(meta, first + 5);
    if (!igWindow::_Meta) {
        igWindow::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    ((igObjectRefMetaField*)field)->_metaObject = igWindow::_Meta;
    field = ig_meta_object_get_meta_field(meta, first + 6);
    ((igFloatArrayMetaField*)field)->_num = 2;
    field = ig_meta_object_get_meta_field(meta, first + 7);
    ((igFloatArrayMetaField*)field)->_num = 2;
    field = ig_meta_object_get_meta_field(meta, first + 9);
    ig_enum_meta_field_set_default_value(field, &typeDefault);
    ((igEnumMetaField*)field)->_getMetaEnumFunction = func_00134EA0;
    ig_unsigned_short_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 12), 0xFFFF);
    field = ig_meta_object_get_meta_field(meta, first + 14);
    ((igUnsignedCharArrayMetaField*)field)->_num = 2;
    field = ig_meta_object_get_meta_field(meta, first + 15);
    ((igUnsignedCharArrayMetaField*)field)->_num = 2;
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 16), true);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 17), true);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 18), true);
    field = ig_meta_object_get_meta_field(meta, first + 20);
    ig_enum_meta_field_set_default_value(field, &phaseDefault);
    ((igEnumMetaField*)field)->_getMetaEnumFunction = getControllerPhaseMetaEnum;
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 21), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Returns the button a raw pad bit is mapped to (`_buttonMap[button]`). */
int igController::getButtonMapping(int button) {
    return _buttonMap[button];
}

/* The reverse of getButtonMapping: returns the raw pad bit whose mapping is `mapped`, or -1 when
   none of the 32 is. */
int igController::findButtonMapping(int mapped) {
    for (int i = 0; i < 32; i++) {
        if (mapped == _buttonMap[i]) {
            return i;
        }
    }
    return -1;
}

/* Slot 0x54: updates every controller in the list, passing on the interface manager that receives
   their events. */
void igControllerManager::update(igInterfaceManager* manager) {
    int count = _controllers->_count;
    for (int i = 0; i < count; i++) {
        ((igController**)_controllers->_data)[i]->update(manager);
    }
}

/* Mouse motion event: calls the `_mouseMotionFunction` callback when one is set. The game's
   mouse callbacks (app_on_mouse_*) read `event` as a pointer to an event record with the
   position and the window; the parameter names in this group follow those callbacks. */
void igDefaultInterfaceManager::mouseMotion(igWindow* source, int event) {
    if (_mouseMotionFunction) {
        _mouseMotionFunction(source, event);
    }
}

/* Mouse button press: calls the `_mouseButtonDownFunction` callback when one is set. */
void igDefaultInterfaceManager::mouseButtonDown(igWindow* source, int event, int button) {
    if (_mouseButtonDownFunction) {
        _mouseButtonDownFunction(source, event, button);
    }
}

/* Mouse button release: calls the `_mouseButtonUpFunction` callback when one is set. */
void igDefaultInterfaceManager::mouseButtonUp(igWindow* source, int event, int button) {
    if (_mouseButtonUpFunction) {
        _mouseButtonUpFunction(source, event, button);
    }
}

/* Window move event: calls the `_windowMoveFunction` callback when one is set. */
void igDefaultInterfaceManager::windowMove(igWindow* source, int a, int b) {
    if (_windowMoveFunction) {
        _windowMoveFunction(source, a, b);
    }
}

/* Window resize event: calls the `_windowResizeFunction` callback when one is set. */
void igDefaultInterfaceManager::windowResize(igWindow* source, int width, int height) {
    if (_windowResizeFunction) {
        _windowResizeFunction(source, width, height);
    }
}

/* Window close event: asks the `_windowCloseFunction` callback when one is set, and closes the
   window unless it returned false. */
void igDefaultInterfaceManager::windowClose(igWindow* source) {
    bool close = true;
    if (_windowCloseFunction) {
        close = _windowCloseFunction(source);
    }
    if (close) {
        source->close();
    }
}

/* Key press: calls the `_keyDownFunction` callback when one is set. */
void igDefaultInterfaceManager::keyDown(igWindow* source, int key) {
    if (_keyDownFunction) {
        _keyDownFunction(source, key);
    }
}

/* Key release: calls the `_keyUpFunction` callback when one is set. */
void igDefaultInterfaceManager::keyUp(igWindow* source, int key) {
    if (_keyUpFunction) {
        _keyUpFunction(source, key);
    }
}

/* A stick of a controller moved (stick 0 left, 1 right; x and y in -1..1): calls the
   `_controllerJoystickMotionFunction` callback when one is set. */
void igDefaultInterfaceManager::controllerJoystickMotion(igWindow* window, igController* controller, int stick, float x, float y) {
    if (_controllerJoystickMotionFunction) {
        _controllerJoystickMotionFunction(window, controller, stick, x, y);
    }
}

/* A controller button went down: calls the `_controllerButtonDownFunction` callback when one is
   set. */
void igDefaultInterfaceManager::controllerButtonDown(igWindow* window, igController* controller, int button) {
    if (_controllerButtonDownFunction) {
        _controllerButtonDownFunction(window, controller, button);
    }
}

/* A controller button came up: calls the `_controllerButtonUpFunction` callback when one is set. */
void igDefaultInterfaceManager::controllerButtonUp(igWindow* window, igController* controller, int button) {
    if (_controllerButtonUpFunction) {
        _controllerButtonUpFunction(window, controller, button);
    }
}

/* The pressure of an analog button changed (0..1): calls the `_controllerButtonPressureFunction`
   callback when one is set. */
void igDefaultInterfaceManager::controllerButtonPressure(igWindow* window, igController* controller, int button, float pressure) {
    if (_controllerButtonPressureFunction) {
        _controllerButtonPressureFunction(window, controller, button, pressure);
    }
}

/* A controller was plugged in: calls the `_controllerConnectionFunction` callback when one is
   set. */
void igDefaultInterfaceManager::controllerConnection(igWindow* window, igController* controller) {
    if (_controllerConnectionFunction) {
        _controllerConnectionFunction(window, controller);
    }
}

/* A controller was pulled out: calls the `_controllerDisconnectionFunction` callback when one is
   set. */
void igDefaultInterfaceManager::controllerDisconnection(igWindow* window, igController* controller) {
    if (_controllerDisconnectionFunction) {
        _controllerDisconnectionFunction(window, controller);
    }
}

/* Slider event (no PS2 pad sends it): calls the `_controllerSliderFunction` callback when one is
   set. */
void igDefaultInterfaceManager::controllerSlider(igWindow* window, igController* controller, int a) {
    if (_controllerSliderFunction) {
        _controllerSliderFunction(window, controller, a);
    }
}

/* Point-of-view hat event (no PS2 pad sends it): calls the `_controllerPointOfViewFunction`
   callback when one is set. */
void igDefaultInterfaceManager::controllerPointOfView(igWindow* window, igController* controller, int a) {
    if (_controllerPointOfViewFunction) {
        _controllerPointOfViewFunction(window, controller, a);
    }
}

/* Updates every device in `_devices` (windows and controller managers), passing itself as the
   manager that receives their events. */
void igInterfaceManager::update() {
    int count = _devices->_count;
    for (int i = 0; i < count; i++) {
        ((igEventProducer**)_devices->_data)[i]->update(this);
    }
}

/* Clears the controller to its unplugged state: actuators, pressures, sticks and the old stick
   bytes to zero, all buttons up (0xFFFF), not connected, phase SET_TYPE, analog and locked on. */
void igPsx2Controller::resetState() {
    int i;
    for (i = 0; i < 6; i++) {
        _actuators[i] = 0;
    }
    for (i = 0; i < 12; i++) {
        _pressure[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        _x[i] = 0.0f;
        _y[i] = 0.0f;
        _oldJoyX[i] = 0;
        _oldJoyY[i] = 0;
    }
    _connected = false;
    _buttonState = 0xFFFF;
    _hasPressure = false;
    _phase = SET_TYPE;
    _term_id = 0;
    _lockState = true;
    _analogState = true;
}

/* igObject's slot 0x28: runs igController's, then resets the pad state. */
void igPsx2Controller::construct() {
    igController::construct();
    resetState();
}

/* igObject's slot 0x2C: closes the pad port, frees the DMA buffer, then runs igController's. */
void igPsx2Controller::destruct() {
    padPortClose(_port, _slot);
    if (_dmaBuffer) {
        ig_free_block(_dmaBuffer);
    }
    igController::destruct();
}

/* Slot 0x74: copies stick `index`'s position (-1..1) to x and y; leaves them alone for a stick
   the pad does not have. */
void igPsx2Controller::getJoystick(unsigned short index, float* x, float* y) {
    if (index < _joyCount) {
        *x = _x[index];
        *y = _y[index];
    }
}

/* Slot 0x54, run once a frame: steps the libpad set-up state machine (`_phase`: find the pad
   type, set the analog mode, the actuators and pressure mode, each followed by a wait for the
   request), then in GET_DATA reads the pad. Sends connection and disconnection events to the
   manager, and goes back to SET_TYPE when the pad's type changes. */
void igPsx2Controller::update(igInterfaceManager* manager) {
    int state = padGetState(_port, _slot);
    if (state == 0) {
        if (_connected) {
            bool analog = _analogState;
            bool locked = _lockState;
            resetState();
            _analogState = analog;
            _lockState = locked;
            if (manager) {
                manager->controllerDisconnection(_attachedWindow, this);
            }
        }
        return;
    }
    switch (_phase) {
    case SET_TYPE:
        if (state == 6 || state == 2) {
            _curr_id = func_0028EBE8(_port, _slot, 1, 0);
            if (_curr_id == 0) {
                return;
            }
            int exId = func_0028EBE8(_port, _slot, 2, 0);
            if (exId > 0) {
                _curr_id = exId;
            }
            bool connecting = !_connected;
            _connected = true;
            if (connecting && manager) {
                manager->controllerConnection(_attachedWindow, this);
                _reseting = true;
            }
            if (_curr_id == 4 || _curr_id == 7) {
                if (_reseting) {
                    _type = 1;
                    _phase = SET_ANALOG_SWITCH;
                } else if (_curr_id == 4) {
                    _phase = GET_DATA;
                } else {
                    _type = 6;
                    _phase = SET_ACTUATORS;
                }
            } else {
                _reseting = false;
                _type = 7;
                _phase = GET_DATA;
            }
        }
        break;
    case SET_ANALOG_SWITCH:
        _reseting = false;
        if (func_0028EBE8(_port, _slot, 2, 0) == 0) {
            _analogState = false;
        } else {
            padSetMainMode(_port, _slot, _analogState, _lockState ? 3 : 2);
        }
        _phase = WAIT_SET_ANALOG_SWITCH;
        break;
    case WAIT_SET_ANALOG_SWITCH:
        if (padGetReqState(_port, _slot) == 1) {
            _phase = SET_ANALOG_SWITCH;
        }
        if (padGetReqState(_port, _slot) == 0) {
            _phase = SET_TYPE;
        }
        break;
    case SET_ACTUATORS:
        if (func_0028E9A8(_port, _slot, -1, 0) == 0) {
            _phase = GET_DATA;
        } else {
            unsigned char align[6] = {0, 1, 0xFF, 0xFF, 0xFF, 0xFF};
            padSetActAlign(_port, _slot, align);
            _phase = WAIT_SET_ACTUATORS;
        }
        break;
    case WAIT_SET_ACTUATORS:
        if (padGetReqState(_port, _slot) == 1) {
            _phase = SET_ACTUATORS;
        }
        if (padGetReqState(_port, _slot) == 0) {
            _phase = SET_PRESSURE_BUTTONS;
        }
        break;
    case SET_PRESSURE_BUTTONS:
        if (padInfoPressMode(_port, _slot) == 0) {
            _hasPressure = false;
            _phase = GET_DATA;
        } else {
            _hasPressure = true;
            if (_usePressure) {
                padEnterPressMode(_port, _slot);
            } else {
                padExitPressMode(_port, _slot);
            }
            _phase = WAIT_SET_PRESSURE_BUTTONS;
        }
        break;
    case WAIT_SET_PRESSURE_BUTTONS:
        if (padGetReqState(_port, _slot) == 1) {
            _phase = SET_PRESSURE_BUTTONS;
        }
        if (padGetReqState(_port, _slot) == 0) {
            _phase = GET_DATA;
        }
        break;
    default:
        if (state == 6 || state == 2) {
            readPad(manager);
            if (_term_id != _curr_id) {
                if (_term_id == 7) {
                    _analogState = true;
                    _phase = SET_TYPE;
                } else if (_term_id == 4) {
                    _curr_id = _term_id;
                    _analogState = false;
                }
            }
        }
        break;
    }
}

/* Asks for the analog mode to be switched on or off; update applies it from SET_TYPE. */
void igPsx2Controller::setAnalogState(bool analog) {
    _reseting = true;
    _phase = SET_TYPE;
    _analogState = analog;
}

/* Writes whether the pad is in analog mode and returns true; returns false while a mode change is
   under way. */
bool igPsx2Controller::getAnalogState(bool* analog) {
    if (_reseting || _phase == WAIT_SET_ANALOG_SWITCH || !analog) {
        return false;
    }
    *analog = _analogState;
    return true;
}

/* Writes whether the analog mode is locked (the pad's mode button disabled) and returns true;
   returns false while a mode change is under way. */
bool igPsx2Controller::getLockState(bool* locked) {
    if (_reseting || _phase == WAIT_SET_ANALOG_SWITCH || !locked) {
        return false;
    }
    *locked = _lockState;
    return true;
}

/* Sets vibration motor `index` to a raw value and sends all six to the pad; returns success when
   libpad took them. */
igResult igPsx2Controller::setActuator(int index, unsigned char value) {
    _actuators[index] = value;
    if (padSetActDirect(_port, _slot, _actuators) == 1) {
        return D_0042B270;
    }
    return D_0042B278;
}

/* Slot 0x8C: sets vibration motor `index` (0..5) to a level from 0 to 1 and sends them to the
   pad. */
void igPsx2Controller::setActuatorLevel(int index, float level) {
    if (index >= 0 && index < 6) {
        _actuators[index] = level * 255.0f;
        padSetActDirect(_port, _slot, _actuators);
    }
}

/* Returns the button (mapped when the controller is) whose pressure is at `index` in the pad's 12
   pressure bytes. */
int igPsx2Controller::getPressureButton(int index) {
    int button;
    switch (index) {
    case 0:
        button = 5;
        break;
    case 1:
        button = 7;
        break;
    case 2:
        button = 4;
        break;
    case 3:
        button = 6;
        break;
    case 4:
        button = 12;
        break;
    case 5:
        button = 13;
        break;
    case 6:
        button = 14;
        break;
    case 7:
        button = 15;
        break;
    case 8:
        button = 10;
        break;
    case 9:
        button = 11;
        break;
    case 10:
        button = 8;
        break;
    default:
        button = 9;
        break;
    }
    return _isMapped ? getButtonMapping(button) : button;
}

/* The reverse of getPressureButton: returns the pressure byte of a button, or -1 for a button
   without pressure. */
int igPsx2Controller::getPressureIndex(int button) {
    switch (_isMapped ? findButtonMapping(button) : button) {
    case 5:
        return 0;
    case 7:
        return 1;
    case 4:
        return 2;
    case 6:
        return 3;
    case 12:
        return 4;
    case 13:
        return 5;
    case 14:
        return 6;
    case 15:
        return 7;
    case 10:
        return 8;
    case 11:
        return 9;
    case 8:
        return 10;
    case 9:
        return 11;
    }
    return -1;
}

/* libpad's read buffer (scePadRead). */
struct igPsx2PadData {
    unsigned char _status;
    unsigned char _mode; /* the controller type in the high nibble */
    short _buttons; /* one bit per button, 0 while pressed */
    unsigned char _rightX;
    unsigned char _rightY;
    unsigned char _leftX;
    unsigned char _leftY;
    unsigned char _pressure[12];
    unsigned char _unused[12];
};

/* Reads the pad with libpad and turns the changes since the last frame into the manager's events:
   stick motion (analog types), button down and up for each changed bit, and pressure changes when
   pressure mode is on (types 2, 4 and 6; type 1 sends buttons only, the others nothing). */
#ifdef NON_MATCHING
void igPsx2Controller::readPad(igInterfaceManager* manager) {
    unsigned char buffer[32];
    igPsx2PadData* pad;
    unsigned int pressure;
    int i;
    unsigned short changed;

    if (padRead(_port, _slot, buffer) == 0) {
        return;
    }
    _term_id = buffer[1] >> 4;
    switch (_type) {
    case 2:
    case 4:
    case 6:
        pad = (igPsx2PadData*)buffer;
        _x[0] = (pad->_leftX - 128) / 128.0f;
        _y[0] = -((pad->_leftY - 128) / 128.0f);
        if (pad->_leftX != _oldJoyX[0] || pad->_leftY != _oldJoyY[0]) {
            _oldJoyX[0] = pad->_leftX;
            _oldJoyY[0] = pad->_leftY;
            if (manager) {
                manager->controllerJoystickMotion(_attachedWindow, this, 0, _x[0], _y[0]);
            }
        }
        _x[1] = (pad->_rightX - 128) / 128.0f;
        _y[1] = -((pad->_rightY - 128) / 128.0f);
        if (pad->_rightX != _oldJoyX[1] || pad->_rightY != _oldJoyY[1]) {
            _oldJoyX[1] = pad->_rightX;
            _oldJoyY[1] = pad->_rightY;
            if (manager) {
                manager->controllerJoystickMotion(_attachedWindow, this, 1, _x[1], _y[1]);
            }
        }
        changed = pad->_buttons ^ _buttonState;
        if (manager) {
            for (i = 0; changed; i++, changed >>= 1) {
                if (changed & 1) {
                    if ((pad->_buttons >> i) & 1) {
                        manager->controllerButtonUp(_attachedWindow, this,
                                                    _isMapped ? getButtonMapping(i) : i);
                    } else {
                        manager->controllerButtonDown(_attachedWindow, this,
                                                      _isMapped ? getButtonMapping(i) : i);
                    }
                }
            }
        }
        _buttonState = pad->_buttons;
        if (_hasPressure && _usePressure) {
            for (i = 0; i < 12; i++) {
                unsigned char* p = &pad->_pressure[i];
                pressure = *p;
                if (pressure != _pressure[i]) {
                    if (manager) {
                        manager->controllerButtonPressure(_attachedWindow, this,
                                                          getPressureButton(i),
                                                          pressure / 255.0f);
                    }
                    _pressure[i] = *p;
                }
            }
        }
        break;
    case 3:
        break;
    case 1:
        pad = (igPsx2PadData*)buffer;
        if (manager) {
            changed = pad->_buttons ^ _buttonState;
            for (i = 0; changed; i++, changed >>= 1) {
                if (changed & 1) {
                    if ((pad->_buttons >> i) & 1) {
                        manager->controllerButtonUp(_attachedWindow, this,
                                                    _isMapped ? getButtonMapping(i) : i);
                    } else {
                        manager->controllerButtonDown(_attachedWindow, this,
                                                      _isMapped ? getButtonMapping(i) : i);
                    }
                }
            }
        }
        _buttonState = pad->_buttons;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", readPad__16igPsx2ControllerFP18igInterfaceManager);
#endif

/* Set once the pads are opened (0x46E9D4). */
static bool sControllersInitialised;

/* hand (`_multitap` read into a loop local). Opens the pads once: loads the
   IOP modules, reads the "supportMultitap" registry value, opens the multitap ports, then makes
   one igPsx2Controller per open slot. */
void igPsx2ControllerManager::init(igWindow* window) {
    if (sControllersInitialised) {
        return;
    }
    sControllersInitialised = true;
    _validControllerManager = true;
    if (_loadIRXs) {
        func_00188C40("sio2man.irx", 1, 0, 0);
        func_00188C40("padman.irx", 1, 0, 0);
    }
    padInit(0);
    igNewRef<igStringObj> value(NULL);
    if (func_001661C0(D_00470908->_registry, 3, "supportMultitap", &value, "", 0)) {
        const char* text = value->_buffer;
        const char* string = text == NULL ? D_003F0408 : text;
        if (strcmp(string, "ALL") == 0) {
            _multitap = ALL;
        } else if (strcmp(string, "NONE") == 0) {
            _multitap = NONE;
        } else if (strncmp(string, "PORT", 4) == 0) {
            if (string[4] == '0') {
                _multitap = PORT0;
            } else {
                _multitap = PORT1;
            }
        }
    }
    value = NULL;
    int port;
    if (_multitap) {
        if (_loadIRXs) {
            if (func_00188C40("mtapman.irx", 1, 0, 0) == D_0042B270) {
                func_00291070();
                if (_multitap & 1) {
                    sceMtapPortOpen(0);
                }
                if (_multitap & 2) {
                    sceMtapPortOpen(1);
                }
            }
        }
    }
    for (port = 0; port < 2; port++) {
        int multitap = _multitap;
        int slots = (multitap & (1 << port)) ? 4 : 1;
        int slot;
        for (slot = 0; slot < slots; slot++) {
            void* buffer = ig_malloc_aligned(0x100, 0x40);
            if (padPortOpen(port, slot, buffer) != 1) {
                ig_free_block(buffer);
                continue;
            }
            igNewRef<igPsx2Controller> controller(NULL);
            controller->_port = port;
            controller->_slot = slot;
            controller->setId(port | (slot << 1));
            controller->_dmaBuffer = buffer;
            controller->setAttachedWindow(window);
            _controllers->append(controller);
        }
    }
}

/* Slot 0x88: sets the window the controller's events are sent for. */
void igPsx2Controller::setAttachedWindow(igWindow* window) {
    _attachedWindow = window;
}

/* Slot 0x7C: sets the controller's id (init gives port | slot << 1). */
void igPsx2Controller::setId(unsigned short id) {
    _id = id;
}

/* Slot 0x5C: the most controllers there can be: 2 without a multitap, 8 with one on each port, 5
   with one. */
int igPsx2ControllerManager::getMaxControllers() {
    switch (_multitap) {
    case NONE:
        return 2;
    case ALL:
        return 8;
    default:
        return 5;
    }
}

/* igObject's slot 0x24: when this manager opened the pads, clears the flag so that the next init
   opens them again. */
void igPsx2ControllerManager::tearDown() {
    if (_validControllerManager) {
        sControllersInitialised = false;
    }
}

/* Slot 0x60: forgets the render destination, the visual context and the name, and marks the
   window closed. */
void igPsx2Window::close() {
    _renderDestinationHandle = -1;
    _vc = NULL;
    _winName = NULL;
    _open = false;
}

/* Slot 0x94: sets the visual context the window draws through; returns false for NULL. */
bool igPsx2Window::setVisualContext(igVisualContext* vc) {
    if (vc) {
        _vc = vc;
        return true;
    }
    return false;
}

/* Slot 0x5C: opens the window with its stored name and size. */
bool igPsx2Window::open() {
    return open(_winName._string, _width, _height);
}

/* Slot 0x58: opens the window: names it ("Alchemy" without a name), makes a visual context when
   it has none, makes or reuses the render destination of that size and reads the size back.
   Returns false only when no visual context can be made. */
bool igPsx2Window::open(const char* name, int width, int height) {
    if (!name) {
        _winName = "Alchemy";
    } else {
        _winName = name;
    }
    _width = width;
    _height = height;
    if (_vc) {
        _renderDestinationHandle = _vc->getRenderDestination();
        if (_renderDestinationHandle == -1) {
            igRenderDestinationFormat format;
            format._type = 1;
            format._width = width;
            format._height = height;
            format._bpp = _bpp;
            format._alpha = _alpha;
            format._depth = _bppDepth;
            format._stencil = 0;
            format._scale = 1.0f;
            _renderDestinationHandle = _vc->createRenderDestination(&format);
        }
        int w;
        int h;
        _vc->getRenderDestinationSize(_renderDestinationHandle, &w, &h);
        _width = w;
        _height = h;
    } else {
        _vc = ig_visual_context_instantiate_from_pool(func_00160E30(this));
        if (!_vc) {
            printf("error creating visual context\n");
            return false;
        }
        igObjectRef::release(_vc);
        igRenderDestinationFormat format;
        format._type = 1;
        format._width = width;
        format._height = height;
        format._bpp = _bpp;
        format._alpha = _alpha;
        format._depth = _bppDepth;
        format._stencil = 0;
        format._scale = 1.0f;
        _renderDestinationHandle = _vc->createRenderDestination(&format);
    }
    _vc->vfunc78();
    _open = true;
    return true;
}

/* Slot 0x64: renames the window, ignoring NULL and empty names. */
void igPsx2Window::setName(const char* name) {
    if (name && *name) {
        _winName = name;
    }
}

/* Slot 0x80: stores the width, height and bit depth for the next open (the first argument is
   unused); returns true. */
bool igPsx2Window::vfunc80(int a, int width, int height, int bpp) {
    _width = width;
    _height = height;
    _bpp = bpp;
    return true;
}

/* Slot 0x84: reads back what slot 0x80 stores; the flag is always true, and NULL pointers are
   skipped. */
void igPsx2Window::vfunc84(bool* a, int* width, int* height, int* bpp) {
    *a = true;
    if (width) {
        *width = _width;
    }
    if (height) {
        *height = _height;
    }
    if (bpp) {
        *bpp = _bpp;
    }
}

/* Slot 0x50: returns igPsx2Window's meta object. */
igMetaObject* igPsx2Window::getMeta() {
    return _Meta;
}

/* Slot 0x68: returns the window's name. */
const char* igPsx2Window::getName() {
    return _winName._string;
}

/* Slot 0x6C: does nothing on the PS2. */
void igPsx2Window::vfunc6C() {
}

/* Slot 0x70: the window is always at 0, 0. */
void igPsx2Window::getPosition(int* x, int* y) {
    *x = 0;
    *y = 0;
}

/* Slot 0x74: does nothing on the PS2. */
void igPsx2Window::vfunc74() {
}

/* Slot 0x78: returns 640 by 448, the PS2 screen. The game's mouse handlers read the event
   window's size through this slot (game_2A7270, scaleEvent), so it is probably the window size. */
void igPsx2Window::getSize(int* width, int* height) {
    *width = 640;
    *height = 448;
}

/* Slot 0x88: does nothing on the PS2. */
void igPsx2Window::vfunc88() {
}

/* Slot 0x8C: returns true. */
bool igPsx2Window::vfunc8C() {
    return true;
}

/* Slot 0x90: returns the window's visual context. */
igVisualContext* igPsx2Window::getVisualContext() {
    return _vc;
}

/* Slot 0xA0: returns 0. app_init calls it with 0 before it installs the mouse callbacks and with
   1 before the key callbacks, so it tells whether the window has that input device (the
   declaration still lacks the int argument); a PS2 window has neither. */
int igPsx2Window::vfuncA0() {
    return 0;
}

/* Slot 0x7C: returns 640 by 448, the same as slot 0x78. */
void igPsx2Window::vfunc7C(int* width, int* height) {
    *width = 640;
    *height = 448;
}

/* Slot 0x98: not supported on the PS2; returns failure. */
igResult igPsx2Window::vfunc98() {
    return D_0042B278;
}

/* Slot 0x9C: returns 0. */
int igPsx2Window::vfunc9C() {
    return 0;
}

/* Slot 0x54: a PS2 window has no events to send, so this does nothing. */
void igPsx2Window::update(igInterfaceManager* manager) {
}

/* Slot 0xA4: whether open has run since the last close. */
bool igPsx2Window::isOpen() {
    return _open;
}

/* Slot 0x50: returns igPsx2ControllerManager's meta object. */
igMetaObject* igPsx2ControllerManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPsx2Controller's meta object. */
igMetaObject* igPsx2Controller::getMeta() {
    return _Meta;
}

/* Slot 0x58: returns `_buttonCount`. */
int igPsx2Controller::getButtonCount() {
    return _buttonCount;
}

/* Slot 0x5C: sets `_buttonCount`. */
void igPsx2Controller::setButtonCount(int count) {
    _buttonCount = count;
}

/* Slot 0x60: returns the number of sticks. */
unsigned short igPsx2Controller::getJoystickCount() {
    return _joyCount;
}

/* Slot 0x64: sets the number of sticks. */
void igPsx2Controller::setJoystickCount(unsigned short count) {
    _joyCount = count;
}

/* Slot 0x78: returns the controller's id. */
unsigned short igPsx2Controller::getId() {
    return _id;
}

/* Slot 0x68: whether raw button bit `button` is held (libpad's bits are 0 while pressed). */
bool igPsx2Controller::getButton(int button) {
    unsigned int state = _buttonState;
    return ((state >> button) & 1) == 0;
}

/* Slot 0x6C: the button's pressure from 0 to 1; for a button without pressure, 1 when held and 0
   when not. */
float igPsx2Controller::getButtonPressure(int button) {
    int index = getPressureIndex(button);
    if (index >= 0) {
        unsigned int pressure = _pressure[index];
        return pressure / 255.0f;
    }
    return getButton(button) ? 1.0 : 0.0;
}

/* Slot 0x70: all buttons as one mask, a 1 bit for each held button. */
unsigned short igPsx2Controller::getButtons() {
    return ~_buttonState;
}

/* Slot 0x80: whether a pad is plugged in and was found. */
bool igPsx2Controller::isConnected() {
    return _connected;
}

/* Slot 0x84: returns the window the controller's events are sent for. */
igWindow* igPsx2Controller::getAttachedWindow() {
    return _attachedWindow;
}

/* Slot 0x50: returns igInterfaceManager's meta object. */
igMetaObject* igInterfaceManager::getMeta() {
    return _Meta;
}

/* Adds a device (a window or a controller manager) to the list that update runs. */
void igInterfaceManager::addDevice(igEventProducer* device) {
    _devices->append(device);
}

/* Releases every device in the list and empties it. */
void igInterfaceManager::removeAllDevices() {
    igEventProducerList* list = _devices;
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
}

/* Slot 0x50: returns igDefaultInterfaceManager's meta object. */
igMetaObject* igDefaultInterfaceManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igControllerManager's meta object. */
igMetaObject* igControllerManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igController's meta object. */
igMetaObject* igController::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igWindow's meta object. */
igMetaObject* igWindow::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igControllerList's meta object. */
igMetaObject* igControllerList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNonRefCountedObjectStack's meta object. */
igMetaObject* igNonRefCountedObjectStack::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igEventProducerList's meta object. */
igMetaObject* igEventProducerList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igEventProducer's meta object. */
igMetaObject* igEventProducer::getMeta() {
    return _Meta;
}

/* 0x191160 igTObjectList<igController>::getElementMeta, 0x191170 <igEventProducer>::vfunc58
   (include/alchemy/igObjectList.h) and 0x191180 igTDataStack<igObject*>::clean: MWCC emits
   these template members after the file's functions, in this order. */
