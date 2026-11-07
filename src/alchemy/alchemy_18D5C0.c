#include "common.h"
#include "alchemy/igArkCore.h"
#include "alchemy/igIntMetaField.h" /* hand: alch17 */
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
extern "C" igMetaObject* func_00107F30(); /* igObject: returns its _Meta */
extern "C" igObjectRef func_0011F6F0(); /* igObjectList */
extern "C" igMetaObject* func_00103700(); /* igObjectList: returns its _Meta */
extern "C" igMetaField* func_0011EDB0(); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_0011D500(); /* makes the meta-field of a raw function pointer */
extern "C" igMetaField* func_00121250(); /* makes an igMemoryRefMetaField */
extern "C" igMetaField* func_0012FF10(); /* makes an igBoolMetaField */
extern "C" void func_00191EC0(); /* registerClass of igVisualContext (alchemy_1911B0) */
extern "C" igMetaField* func_001252B0(); /* makes an igIntMetaField */
extern "C" igMetaField* func_0011AAF0(); /* makes an igStringMetaField */
extern "C" igMetaField* func_00128E30(); /* makes an igEnumMetaField */
extern "C" igMetaField* func_00116CD0(); /* makes an igUnsignedShortMetaField */
extern "C" igMetaField* func_001272E0(); /* makes an igFloatArrayMetaField */
extern "C" igMetaField* func_00118480(); /* makes an igUnsignedCharArrayMetaField */
/* Default values of meta-fields (int, bool, string, unsigned short, enum). */
extern "C" void func_0014CB20(igMetaField* field, int value);
extern "C" void func_001375E0(igMetaField* field, bool value);
extern "C" void func_0016A420(igMetaField* field, const char* value);
extern "C" void func_0016E2D0(igMetaField* field, unsigned short value);
extern "C" void func_0013F9F0(igMetaField* field, int* value);
/* Builds an igMetaEnum from its name, member names and values (0x15BF90). */
extern "C" igMetaEnum* func_0015BF90(const char* name, const char** names, int* values,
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
extern "C" void* func_0014F460(int size, int align);
extern "C" void func_0014F610(void* block);
/* Loads an IRX module (name, then three words: 1, 0, 0 here). */
extern "C" igResult func_00188C40(const char* name, int a, int b, int c);
/* igStringObj::instantiateFromPool (0x11A840) and the registry's string lookup (0x1661C0). */
extern "C" igStringObj* func_0011A840(igMemoryPool* pool);
extern "C" bool func_001661C0(igRegistry* registry, int section, const char* name,
                              igRef<igStringObj>* value, const char* defaultValue, int a);
extern "C" const char* D_003F0408; /* the string used when the value has no buffer */
/* Appends an object to an igObjectList (0x161B00). */
extern "C" void func_00161B00(igObjectList* list, igObject* object);
/* The memory pool of an object (0x160E30) and igVisualContext::instantiateFromPool (0x191E80). */
extern "C" igMemoryPool* func_00160E30(igObject* object);
extern "C" igVisualContext* func_00191E80(igMemoryPool* pool);
/* include/stdio.h has no extern "C" guard. */
extern "C" int printf(const char* format, ...);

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
igMetaField* igInterfaceManager_k_devices;

void igInterfaceManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_devices"};
    static igMetaField** slots[] = {&igInterfaceManager_k_devices};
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

void* igEventProducerList::instantiateVtable() {
    igEventProducerList* object = new (NULL) igEventProducerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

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

void* igControllerList::instantiateVtable() {
    igControllerList* object = new (NULL) igControllerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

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
igMetaField* igControllerManager_k_controllers;

void igControllerManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_controllers"};
    static igMetaField** slots[] = {&igControllerManager_k_controllers};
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
igMetaField* igController_k_buttonMap;
igMetaField* igController_k_isMapped;

void igController::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_0012FF10};
    static const char* names[] = {"_buttonMap", "_isMapped"};
    static igMetaField** slots[] = {&igController_k_buttonMap, &igController_k_isMapped};
    static int offsets[] = {8, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first);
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__12igControllerFv);
#endif

igMetaObject* igPsx2Controller::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igPsx2Window::instantiateVtable() {
    igPsx2Window* object = new (NULL) igPsx2Window;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Window::registerClass() {
    func_0015E780(arkRegister);
}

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

#ifdef NON_MATCHING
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
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 12);
    func_0014CB20(func_0015DB30(meta, first), 640);
    func_0014CB20(func_0015DB30(meta, first + 1), 448);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    func_001375E0(func_0015DB30(meta, first + 5), true);
    func_0016A420(func_0015DB30(meta, first + 6), NULL);
    func_0014CB20(func_0015DB30(meta, first + 7), -1);
    func_0014CB20(func_0015DB30(meta, first + 9), 24);
    func_0014CB20(func_0015DB30(meta, first + 10), 8);
    func_0014CB20(func_0015DB30(meta, first + 11), 32);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igWindow::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__12igPsx2WindowFv);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sMultitapPortMetaEnum;

igMetaEnum* igPsx2ControllerManager::getMultitapPortMetaEnum() {
    static const char* names[] = {"NONE", "PORT0", "PORT1", "ALL"};
    static int values[] = {NONE, PORT0, PORT1, ALL};
    if (!sMultitapPortMetaEnum) {
        sMultitapPortMetaEnum = func_0015BF90("MultitapPort", names, values, 4);
    }
    return sMultitapPortMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMultitapPortMetaEnum__23igPsx2ControllerManagerFv);
#endif

void* igPsx2ControllerManager::instantiateVtable() {
    igPsx2ControllerManager* object = new (NULL) igPsx2ControllerManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2ControllerManager::registerClass() {
    func_0015E780(arkRegister);
}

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

#ifdef NON_MATCHING
igMetaField* igPsx2ControllerManager_k_multitap;
igMetaField* igPsx2ControllerManager_k_validControllerManager;
igMetaField* igPsx2ControllerManager_k_loadIRXs;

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
    int first = func_0015E070(meta);
    igEnumMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igEnumMetaField*)func_0015DB30(meta, first);
    func_0013F9F0(field, &multitapDefault);
    field->_getMetaEnumFunction = getMultitapPortMetaEnum;
    func_001375E0(func_0015DB30(meta, first + 2), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__23igPsx2ControllerManagerFv);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sControllerPhaseMetaEnum;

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
        sControllerPhaseMetaEnum = func_0015BF90("ControllerPhase", names, values, 8);
    }
    return sControllerPhaseMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getControllerPhaseMetaEnum__16igPsx2ControllerFv);
#endif

igPsx2Controller* igPsx2Controller::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2Controller*)func_0015D620(_Meta, pool);
}

void* igPsx2Controller::instantiateVtable() {
    igPsx2Controller* object = new (NULL) igPsx2Controller;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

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

#ifdef NON_MATCHING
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

void igPsx2Controller::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {
        func_00116CD0, func_00116CD0, func_00116CD0, func_001252B0, func_00116CD0, func_0011EDB0,
        func_001272E0, func_001272E0, func_0012FF10, func_00128E30, func_001252B0, func_001252B0,
        func_00116CD0, func_0011D500, func_00118480, func_00118480, func_0012FF10, func_0012FF10,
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
    int first = func_0015E070(meta);
    igMetaField* field;

    func_0015DB70(meta, factories, 22);
    func_0014CB20(func_0015DB30(meta, first + 3), 16);
    func_0016E2D0(func_0015DB30(meta, first + 4), 2);
    field = func_0015DB30(meta, first + 5);
    if (!igWindow::_Meta) {
        igWindow::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    ((igObjectRefMetaField*)field)->_metaObject = igWindow::_Meta;
    field = func_0015DB30(meta, first + 6);
    ((igFloatArrayMetaField*)field)->_num = 2;
    field = func_0015DB30(meta, first + 7);
    ((igFloatArrayMetaField*)field)->_num = 2;
    field = func_0015DB30(meta, first + 9);
    func_0013F9F0(field, &typeDefault);
    ((igEnumMetaField*)field)->_getMetaEnumFunction = func_00134EA0;
    func_0016E2D0(func_0015DB30(meta, first + 12), 0xFFFF);
    field = func_0015DB30(meta, first + 14);
    ((igUnsignedCharArrayMetaField*)field)->_num = 2;
    field = func_0015DB30(meta, first + 15);
    ((igUnsignedCharArrayMetaField*)field)->_num = 2;
    func_001375E0(func_0015DB30(meta, first + 16), true);
    func_001375E0(func_0015DB30(meta, first + 17), true);
    func_001375E0(func_0015DB30(meta, first + 18), true);
    field = func_0015DB30(meta, first + 20);
    func_0013F9F0(field, &phaseDefault);
    ((igEnumMetaField*)field)->_getMetaEnumFunction = getControllerPhaseMetaEnum;
    func_001375E0(func_0015DB30(meta, first + 21), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", arkRegisterFields__16igPsx2ControllerFv);
#endif

int igController::getButtonMapping(int button) {
    return _buttonMap[button];
}

int igController::findButtonMapping(int mapped) {
    for (int i = 0; i < 32; i++) {
        if (mapped == _buttonMap[i]) {
            return i;
        }
    }
    return -1;
}

void igControllerManager::update(igInterfaceManager* manager) {
    int count = _controllers->_count;
    for (int i = 0; i < count; i++) {
        ((igController**)_controllers->_data)[i]->update(manager);
    }
}

void igDefaultInterfaceManager::mouseMotion(igWindow* source, int a) {
    if (_mouseMotionFunction) {
        _mouseMotionFunction(source, a);
    }
}

void igDefaultInterfaceManager::mouseButtonDown(igWindow* source, int a, int b) {
    if (_mouseButtonDownFunction) {
        _mouseButtonDownFunction(source, a, b);
    }
}

void igDefaultInterfaceManager::mouseButtonUp(igWindow* source, int a, int b) {
    if (_mouseButtonUpFunction) {
        _mouseButtonUpFunction(source, a, b);
    }
}

void igDefaultInterfaceManager::windowMove(igWindow* source, int a, int b) {
    if (_windowMoveFunction) {
        _windowMoveFunction(source, a, b);
    }
}

void igDefaultInterfaceManager::windowResize(igWindow* source, int a, int b) {
    if (_windowResizeFunction) {
        _windowResizeFunction(source, a, b);
    }
}

void igDefaultInterfaceManager::windowClose(igWindow* source) {
    bool close = true;
    if (_windowCloseFunction) {
        close = _windowCloseFunction(source);
    }
    if (close) {
        source->close();
    }
}

void igDefaultInterfaceManager::keyDown(igWindow* source, int a) {
    if (_keyDownFunction) {
        _keyDownFunction(source, a);
    }
}

void igDefaultInterfaceManager::keyUp(igWindow* source, int a) {
    if (_keyUpFunction) {
        _keyUpFunction(source, a);
    }
}

void igDefaultInterfaceManager::controllerJoystickMotion(igWindow* window, igController* controller, int stick, float x, float y) {
    if (_controllerJoystickMotionFunction) {
        _controllerJoystickMotionFunction(window, controller, stick, x, y);
    }
}

void igDefaultInterfaceManager::controllerButtonDown(igWindow* window, igController* controller, int button) {
    if (_controllerButtonDownFunction) {
        _controllerButtonDownFunction(window, controller, button);
    }
}

void igDefaultInterfaceManager::controllerButtonUp(igWindow* window, igController* controller, int button) {
    if (_controllerButtonUpFunction) {
        _controllerButtonUpFunction(window, controller, button);
    }
}

void igDefaultInterfaceManager::controllerButtonPressure(igWindow* window, igController* controller, int button, float pressure) {
    if (_controllerButtonPressureFunction) {
        _controllerButtonPressureFunction(window, controller, button, pressure);
    }
}

void igDefaultInterfaceManager::controllerConnection(igWindow* window, igController* controller) {
    if (_controllerConnectionFunction) {
        _controllerConnectionFunction(window, controller);
    }
}

void igDefaultInterfaceManager::controllerDisconnection(igWindow* window, igController* controller) {
    if (_controllerDisconnectionFunction) {
        _controllerDisconnectionFunction(window, controller);
    }
}

void igDefaultInterfaceManager::controllerSlider(igWindow* window, igController* controller, int a) {
    if (_controllerSliderFunction) {
        _controllerSliderFunction(window, controller, a);
    }
}

void igDefaultInterfaceManager::controllerPointOfView(igWindow* window, igController* controller, int a) {
    if (_controllerPointOfViewFunction) {
        _controllerPointOfViewFunction(window, controller, a);
    }
}

void igInterfaceManager::update() {
    int count = _devices->_count;
    for (int i = 0; i < count; i++) {
        ((igEventProducer**)_devices->_data)[i]->update(this);
    }
}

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

void igPsx2Controller::vfunc28() {
    igController::vfunc28();
    resetState();
}

void igPsx2Controller::vfunc2C() {
    padPortClose(_port, _slot);
    if (_dmaBuffer) {
        func_0014F610(_dmaBuffer);
    }
    igController::vfunc2C();
}

void igPsx2Controller::getJoystick(unsigned short index, float* x, float* y) {
    if (index < _joyCount) {
        *x = _x[index];
        *y = _y[index];
    }
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", update__16igPsx2ControllerFP18igInterfaceManager);
#endif

void igPsx2Controller::setAnalogState(bool analog) {
    _reseting = true;
    _phase = SET_TYPE;
    _analogState = analog;
}

bool igPsx2Controller::getAnalogState(bool* analog) {
    if (_reseting || _phase == WAIT_SET_ANALOG_SWITCH || !analog) {
        return false;
    }
    *analog = _analogState;
    return true;
}

bool igPsx2Controller::getLockState(bool* locked) {
    if (_reseting || _phase == WAIT_SET_ANALOG_SWITCH || !locked) {
        return false;
    }
    *locked = _lockState;
    return true;
}

igResult igPsx2Controller::setActuator(int index, unsigned char value) {
    _actuators[index] = value;
    if (padSetActDirect(_port, _slot, _actuators) == 1) {
        return D_0042B270;
    }
    return D_0042B278;
}

void igPsx2Controller::setActuatorLevel(int index, float level) {
    if (index >= 0 && index < 6) {
        _actuators[index] = level * 255.0f;
        padSetActDirect(_port, _slot, _actuators);
    }
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getPressureButton__16igPsx2ControllerFi);
#endif

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getPressureIndex__16igPsx2ControllerFi);
#endif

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

#ifdef NON_MATCHING
/* Set once the pads are opened (0x46E9D4). */
static bool sControllersInitialised;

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
    igRef<igStringObj> value(func_0011A840(NULL), igTakeReference());
    if (func_001661C0(D_00470908->_registry, 3, "supportMultitap", &value, "", 0)) {
        const char* string = value->_buffer;
        if (!string) {
            string = D_003F0408;
        }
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
        int slots = (_multitap & (1 << port)) ? 4 : 1;
        int slot;
        for (slot = 0; slot < slots; slot++) {
            void* buffer = func_0014F460(0x100, 0x40);
            if (padPortOpen(port, slot, buffer) != 1) {
                func_0014F610(buffer);
                continue;
            }
            igRef<igPsx2Controller> controller(igPsx2Controller::instantiateFromPool(NULL),
                                               igTakeReference());
            controller->_port = port;
            controller->_slot = slot;
            controller->setId(port | (slot << 1));
            controller->_dmaBuffer = buffer;
            controller->setAttachedWindow(window);
            func_00161B00(_controllers, controller);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", init__23igPsx2ControllerManagerFP8igWindow);
#endif

void igPsx2Controller::setAttachedWindow(igWindow* window) {
    _attachedWindow = window;
}

void igPsx2Controller::setId(unsigned short id) {
    _id = id;
}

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

#ifdef NON_MATCHING
void igPsx2ControllerManager::vfunc24() {
    if (_validControllerManager) {
        sControllersInitialised = false;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", vfunc24__23igPsx2ControllerManagerFv);
#endif

void igPsx2Window::close() {
    _renderDestinationHandle = -1;
    _vc = NULL;
    _winName = NULL;
    _open = false;
}

bool igPsx2Window::setVisualContext(igVisualContext* vc) {
    if (vc) {
        _vc = vc;
        return true;
    }
    return false;
}

bool igPsx2Window::open() {
    return open(_winName._string, _width, _height);
}

#ifdef NON_MATCHING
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
        _vc = func_00191E80(func_00160E30(this));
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", open__12igPsx2WindowFPCcii);
#endif

void igPsx2Window::setName(const char* name) {
    if (name && *name) {
        _winName = name;
    }
}

bool igPsx2Window::vfunc80(int a, int width, int height, int bpp) {
    _width = width;
    _height = height;
    _bpp = bpp;
    return true;
}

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

#ifdef NON_MATCHING
igMetaObject* igPsx2Window::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__12igPsx2WindowFv);
#endif

const char* igPsx2Window::getName() {
    return _winName._string;
}

void igPsx2Window::vfunc6C() {
}

void igPsx2Window::getPosition(int* x, int* y) {
    *x = 0;
    *y = 0;
}

void igPsx2Window::vfunc74() {
}

void igPsx2Window::vfunc78(int* width, int* height) {
    *width = 640;
    *height = 448;
}

void igPsx2Window::vfunc88() {
}

bool igPsx2Window::vfunc8C() {
    return true;
}

igVisualContext* igPsx2Window::getVisualContext() {
    return _vc;
}

int igPsx2Window::vfuncA0() {
    return 0;
}

void igPsx2Window::vfunc7C(int* width, int* height) {
    *width = 640;
    *height = 448;
}

igResult igPsx2Window::vfunc98() {
    return D_0042B278;
}

int igPsx2Window::vfunc9C() {
    return 0;
}

void igPsx2Window::update(igInterfaceManager* manager) {
}

bool igPsx2Window::isOpen() {
    return _open;
}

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

int igPsx2Controller::getButtonCount() {
    return _buttonCount;
}

void igPsx2Controller::setButtonCount(int count) {
    _buttonCount = count;
}

unsigned short igPsx2Controller::getJoystickCount() {
    return _joyCount;
}

void igPsx2Controller::setJoystickCount(unsigned short count) {
    _joyCount = count;
}

unsigned short igPsx2Controller::getId() {
    return _id;
}

bool igPsx2Controller::getButton(int button) {
    unsigned int state = _buttonState;
    return ((state >> button) & 1) == 0;
}

float igPsx2Controller::getButtonPressure(int button) {
    int index = getPressureIndex(button);
    if (index >= 0) {
        unsigned int pressure = _pressure[index];
        return pressure / 255.0f;
    }
    return getButton(button) ? 1.0 : 0.0;
}

unsigned short igPsx2Controller::getButtons() {
    return ~_buttonState;
}

bool igPsx2Controller::isConnected() {
    return _connected;
}

igWindow* igPsx2Controller::getAttachedWindow() {
    return _attachedWindow;
}

#ifdef NON_MATCHING
igMetaObject* igInterfaceManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", getMeta__18igInterfaceManagerFv);
#endif

void igInterfaceManager::addDevice(igEventProducer* device) {
    func_00161B00(_devices, device);
}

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

/* igTObjectList<igController>::vfunc58, <igEventProducer>::vfunc58 (include/alchemy/igObjectList.h)
   and 0x191180 (a stack template's vfunc44): the C emits the first two at the end of the file, but
   in the original order only with 0x191180 from C as well, which needs igNonRefCountedObjectStack's
   vtable (its getMeta is behind NON_MATCHING): asm until the unit's data moves. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00191160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00191170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_18D5C0", func_00191180);
