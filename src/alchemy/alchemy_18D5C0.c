#include "common.h"
#include "alchemy/igArkCore.h"
#include "alchemy/igObjectRefMetaField.h"
#include "alchemy/igMemoryRefMetaField.h"
#include "alchemy/igPsx2Window.h"
#include "alchemy/igDefaultInterfaceManager.h"
#include "alchemy/igEventProducerList.h"
#include "alchemy/igControllerList.h"
#include "alchemy/igPsx2ControllerManager.h"
#include "alchemy/igController.h"
#include "alchemy/igNonRefCountedObjectStack.h"
#include "alchemy/igPsx2Controller.h"

/* Registration functions of classes defined in other files (names unknown yet). */
extern "C" igObjectRef func_0015F280(); /* igObject */
extern "C" igMetaObject* func_00107F30(); /* igObject: returns its _Meta */
extern "C" igObjectRef func_0011F6F0(); /* igObjectList */
extern "C" igMetaObject* func_00103700(); /* igObjectList: returns its _Meta */
extern "C" igMetaField* func_0011EDB0(); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_0011D500(); /* makes the meta-field of a raw function pointer */
extern "C" igMetaField* func_00121250(); /* makes an igMemoryRefMetaField */
extern "C" igMetaField* func_0012FF10(); /* makes an igBoolMetaField */
extern "C" void func_00191EC0(); /* registerClass of igVisualContext (alchemy_1911B0) */
/* igIntMetaField's prototype field, set up by func_001254C0 (igIntMetaField::registerClass?). */
extern "C" igMetaField* D_0046FCC8;
extern "C" void func_001254C0();

#ifdef NON_MATCHING
/* The file's module-init flag (0x46E9D0). */
static bool sModuleInitialised;

extern "C" void func_0018D5C0() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018D5C0);
#endif

igWindow* igWindow::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igWindow*)func_0015D620(_Meta, pool);
}

void igWindow::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igWindow::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, igEventProducer::arkRegister,
                                     igEventProducer::getStaticMeta, getClassMeta, "igWindow", 8,
                                     NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__8igWindowFv);
#endif

igMetaObject* igWindow::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igEventProducer::getStaticMeta() {
    return _Meta;
}

void igWindow::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2Window::getClassMeta;
}

igMetaObject* igPsx2Window::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igInterfaceManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igInterfaceManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventProducerList::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igInterfaceManager", 0xC, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__18igInterfaceManagerFv);
#endif

igMetaObject* igInterfaceManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
int igInterfaceManager_k_devices;

void igInterfaceManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_devices"};
    static int* slots[] = {&igInterfaceManager_k_devices};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igEventProducerList::_Meta) {
        igEventProducerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igEventProducerList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igDefaultInterfaceManager::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__18igInterfaceManagerFv);
#endif

igMetaObject* igDefaultInterfaceManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", instantiateVtable__19igEventProducerListFv);

void igEventProducerList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igEventProducerList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventProducer::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igEventProducerList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__19igEventProducerListFv);
#endif

igMetaObject* igEventProducerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igEventProducer::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igEventProducer::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igEventProducer", 8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__15igEventProducerFv);
#endif

igMetaObject* igEventProducer::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igNonRefCountedObjectStack::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", instantiateVtable__16igControllerListFv);

void igControllerList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igControllerList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igController::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igControllerList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__16igControllerListFv);
#endif

igMetaObject* igControllerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igDefaultInterfaceManager* igDefaultInterfaceManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDefaultInterfaceManager*)func_0015D620(_Meta, pool);
}

void* igDefaultInterfaceManager::instantiateVtable() {
    igDefaultInterfaceManager* object = new (NULL) igDefaultInterfaceManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDefaultInterfaceManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDefaultInterfaceManager::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, igInterfaceManager::arkRegister,
                                     igInterfaceManager::getStaticMeta, getClassMeta,
                                     "igDefaultInterfaceManager", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__25igDefaultInterfaceManagerFv);
#endif

igMetaObject* igInterfaceManager::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
int igDefaultInterfaceManager_k_mouseMotionFunction;
int igDefaultInterfaceManager_k_mouseButtonDownFunction;
int igDefaultInterfaceManager_k_mouseButtonUpFunction;
int igDefaultInterfaceManager_k_windowMoveFunction;
int igDefaultInterfaceManager_k_windowResizeFunction;
int igDefaultInterfaceManager_k_windowCloseFunction;
int igDefaultInterfaceManager_k_controllerJoystickMotionFunction;
int igDefaultInterfaceManager_k_controllerButtonDownFunction;
int igDefaultInterfaceManager_k_controllerButtonUpFunction;
int igDefaultInterfaceManager_k_controllerButtonPressureFunction;
int igDefaultInterfaceManager_k_controllerConnectionFunction;
int igDefaultInterfaceManager_k_controllerDisconnectionFunction;
int igDefaultInterfaceManager_k_controllerSliderFunction;
int igDefaultInterfaceManager_k_controllerPointOfViewFunction;
int igDefaultInterfaceManager_k_keyDownFunction;
int igDefaultInterfaceManager_k_keyUpFunction;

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
    static int* slots[] = {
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
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 16);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__25igDefaultInterfaceManagerFv);
#endif

igControllerManager* igControllerManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igControllerManager*)func_0015D620(_Meta, pool);
}

void igControllerManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igControllerManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igControllerList::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, igEventProducer::arkRegister,
                                     igEventProducer::getStaticMeta, getClassMeta,
                                     "igControllerManager", 0xC, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__19igControllerManagerFv);
#endif

igMetaObject* igControllerManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
int igControllerManager_k_controllers;

void igControllerManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_controllers"};
    static int* slots[] = {&igControllerManager_k_controllers};
    static int offsets[] = {8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igControllerList::_Meta) {
        igControllerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igControllerList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2ControllerManager::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__19igControllerManagerFv);
#endif

igMetaObject* igPsx2ControllerManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igController::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igController::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(true, &_Meta, igEventProducer::arkRegister,
                                     igEventProducer::getStaticMeta, getClassMeta, "igController",
                                     0x10, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__12igControllerFv);
#endif

igMetaObject* igController::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
int igController_k_buttonMap;
int igController_k_isMapped;

void igController::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_0012FF10};
    static const char* names[] = {"_buttonMap", "_isMapped"};
    static int* slots[] = {&igController_k_buttonMap, &igController_k_isMapped};
    static int offsets[] = {8, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first);
    if (!D_0046FCC8) {
        func_001254C0();
    }
    field->_memType = D_0046FCC8;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2Controller::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__12igControllerFv);
#endif

igMetaObject* igPsx2Controller::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", instantiateVtable__12igPsx2WindowFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", registerClass__12igPsx2WindowFv);

#ifdef NON_MATCHING
igObjectRef igPsx2Window::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, igWindow::arkRegister,
                                     igWindow::getStaticMeta, getClassMeta, "igPsx2Window", 0x38,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__12igPsx2WindowFv);
#endif

igMetaObject* igWindow::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__12igPsx2WindowFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018EA70);

#ifdef NON_MATCHING
void* igPsx2ControllerManager::instantiateVtable() {
    igPsx2ControllerManager* object = new (NULL) igPsx2ControllerManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", instantiateVtable__23igPsx2ControllerManagerFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", registerClass__23igPsx2ControllerManagerFv);

#ifdef NON_MATCHING
igObjectRef igPsx2ControllerManager::arkRegister() {
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, igControllerManager::arkRegister,
                                     igControllerManager::getStaticMeta, getClassMeta,
                                     "igPsx2ControllerManager", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__23igPsx2ControllerManagerFv);
#endif

igMetaObject* igControllerManager::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__23igPsx2ControllerManagerFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018ED80);

igPsx2Controller* igPsx2Controller::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2Controller*)func_0015D620(_Meta, pool);
}

#ifdef NON_MATCHING
void* igPsx2Controller::instantiateVtable() {
    igPsx2Controller* object = new (NULL) igPsx2Controller;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", instantiateVtable__16igPsx2ControllerFv);
#endif

void igPsx2Controller::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2Controller::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igWindow::registerClass, NULL};
    func_0018D5C0();
    igObjectRef list = func_0015E830(false, &_Meta, igController::arkRegister,
                                     igController::getStaticMeta, getClassMeta,
                                     "igPsx2Controller", 0x6C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegister__16igPsx2ControllerFv);
#endif

igMetaObject* igController::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__16igPsx2ControllerFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F330);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F4A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F5C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F6A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F7C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018F7F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018FC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018FC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018FC70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018FCC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018FD20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018FDB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018FE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_0018FF20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_001907C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_001907E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_001908C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190D10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190D30);

#ifdef NON_MATCHING
igMetaObject* igPsx2Window::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__12igPsx2WindowFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190DB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190DC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190DE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190DF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190E00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190E20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190E50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190E60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190E70);

#ifdef NON_MATCHING
igMetaObject* igPsx2ControllerManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__23igPsx2ControllerManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2Controller::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__16igPsx2ControllerFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190FD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00190FF0);

#ifdef NON_MATCHING
igMetaObject* igInterfaceManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__18igInterfaceManagerFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00191010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00191020);

#ifdef NON_MATCHING
igMetaObject* igDefaultInterfaceManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__25igDefaultInterfaceManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igControllerManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__19igControllerManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igController::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__12igControllerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igWindow::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__8igWindowFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igControllerList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__16igControllerListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNonRefCountedObjectStack::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__26igNonRefCountedObjectStackFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igEventProducerList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__19igEventProducerListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igEventProducer::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__15igEventProducerFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00191160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00191170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00191180);
