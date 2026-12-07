/* Hand-written: the ark core is not a registered class. Its fields are named from
   their uses; the rest of the layout is unknown. */
#ifndef ALCHEMY_IGARKCORE_H
#define ALCHEMY_IGARKCORE_H

#include "alchemy/igMetaObject.h"

class igRegistry; /* hand */
class igDriverDatabase; /* hand */
class igSymbolTable; /* hand */
class igEventTracker; /* hand */
class igResource; /* hand */
class igStackMemoryPool; /* hand */
class igPluginHelper; /* hand */
class igStringTable; /* hand */

class igArkCore {
public:
    igArkCore(); /* 0x134F50 clears the fields */ /* hand */
    static void* operator new(size_t size); /* 0x137310 malloc */ /* hand */
    static void operator delete(void* block); /* 0x137320 free */ /* hand */
    bool _poolsReady; /* 0x00 set: func_00159510/func_00159550 go through igObject's operator new/delete, else malloc/free */ /* hand */
    unsigned char _unknown01[0x04 - 0x01]; /* hand */
    int _metaObjectCount; /* 0x04 func_00135060 stores _metaObjectList's count after the core registrations */ /* hand */
    int _metaFieldCount; /* 0x08 func_00135060 stores D_00470AE8's (the meta-field type list's) count */ /* hand */
    int _unknown0C; /* 0x0C func_00135790 stores _metaObjectList's count after the system classes */ /* hand */
    int _unknown10; /* 0x10 func_00135790 stores D_00470AE8's count */ /* hand */
    bool _unknown14; /* 0x14 cleared by func_00134F50 */ /* hand */
    bool _unknown15; /* 0x15 set by func_00135F90 (before the event tracker's "exitPre"); ig_ark_shutdown calls that when it is clear */ /* hand */
    bool _unknown16; /* 0x16 cleared by func_00134F50 */ /* hand */
    unsigned char _unknown17; /* hand */
    __internalObjectList* _metaObjectList; /* 0x18 func_00136F70 appends to it, func_00136F80 finds a meta object in it by name */ /* hand */
    unsigned char _unknown1C[0x20 - 0x1C]; /* 0x1C not cleared by func_00134F50 */ /* hand */
    void* _unknown20; /* 0x20 cleared by func_00134F50 */ /* hand */
    __internalObjectList* _unknown24; /* 0x24 func_00136FC0 appends to it (called from ig_meta_enum_create, the enum meta maker) */ /* hand */
    __internalObjectList* _unknown28; /* 0x28 func_00136FD0 appends function pointers to it (func_0015E080, called from arkRegisterFields bodies) */ /* hand */
    __internalObjectList* _unknown2C; /* 0x2C a list of function pointers: func_00136FE0 appends to it after calling one on every meta object, func_00137060 calls them all with one argument */ /* hand */
    igMemoryPool* _unknown30; /* 0x30 an igArenaMemoryPool made by func_00155C00; func_0015AB70/func_0015AB90 allocate and free through it */ /* hand */
    igMemoryPool* _metaObjectPool; /* 0x34 func_00120590 makes placeholder metas in it */
    igRegistry* _registry; /* 0x38 read with func_001661C0 (igPsx2ControllerManager::init: "supportMultitap") */ /* hand */
    igDriverDatabase* _driverDatabase; /* 0x3C igVisualContext::vfunc74 hands it the context list and the registry (hand) */
    igResource* _unknown40; /* 0x40 read by func_001691E0; func_00135790 makes it and stores it in D_00470910 too */ /* hand */
    igStackMemoryPool* _unknown44; /* 0x44 cleared by func_00134F50; func_00135790 makes it over a block of _unknown48 bytes and hands it to _unknown40 (resource field 0x34) */ /* hand */
    unsigned int _unknown48; /* 0x48 cleared by func_00134F50; registry "resourceTempMemoryPoolSize" (func_00135790, which widens it with lwu) */ /* hand */
    igPluginHelper* _unknown4C; /* 0x4C cleared by func_00134F50; func_00135790 makes it ("Alchemy", "plugins") */ /* hand */
    igSymbolTable* _symbolTable; /* 0x50 func_00157810 builds it from the executable's ELF file (igElfFile slot 0x68); igCallStackTracer::hasSymbols tests it */ /* hand */
    igEventTracker* _eventTracker; /* 0x54 func_00135F90 calls its slot 0xB0, then func_0013FE10(tracker, "exitPre") */ /* hand */
    igMemoryPool* _unknown58; /* 0x58 cleared by func_00134F50; func_00135FF0 calls its pool slots 0x74 and 0x78, then releases it */ /* hand */
    bool _unknown5C; /* 0x5C cleared by func_00134F50 */ /* hand */
    unsigned char _unknown5D[0x60 - 0x5D]; /* hand */
    igMemoryPool* _unknown60; /* 0x60 cleared by func_00134F50; func_00135FF0 calls its pool slots 0x74 and 0x78, then releases it */ /* hand */
    int _unknown64; /* 0x64 cleared by func_00134F50; registry "moveVTablesToScratchPad" (func_00135790) */ /* hand */
    igStringTable* _unknown68; /* 0x68 cleared by func_00134F50; func_00135790 fills it with the CLASSES_TO_VTABLE_CACHE class names */ /* hand */
    void* _unknown6C; /* 0x6C cleared by func_00134F50 */ /* hand */
    bool _unknown70; /* 0x70..0x74, 0x76: flags cleared by func_00134F50 */ /* hand */
    bool _unknown71; /* hand */
    bool _unknown72; /* hand */
    bool _unknown73; /* hand */
    bool _unknown74; /* hand */
    bool _failOnDllVersionMismatch; /* 0x75 func_00134EF0 reports a header version other than 3000 only when set (message names the alchemy.ini CORE key) */ /* hand */
    bool _unknown76; /* hand */
    unsigned char _unknown77; /* hand */
    int _unknown78; /* 0x78 set to 0x80000 by func_00134F50 */ /* hand */
    int _unknown7C; /* 0x7C..0x88 set to -1 by func_00134F50 */ /* hand */
    int _unknown80; /* hand */
    int _unknown84; /* hand */
    int _unknown88; /* hand */
    char _unknown8C[0x80]; /* 0x8C a format string, set by func_001370E0, which points D_003F0018 (igEventTracker::formatEventRecord's first format) at it */ /* hand */
    char _unknown10C[0x80]; /* 0x10C a format string, set by func_00137150 (D_003F0020) */ /* hand */
    char _unknown18C[0x80]; /* 0x18C a format string, set by func_001371C0 (D_003F0028) */ /* hand */
    char _eventTrackerFileName[0x80]; /* 0x20C registry "eventTrackerFileName" (func_00157810), set by ig_ark_core_set_event_tracker_file_name */ /* hand */
    char _systemPoolEventTrackerFileName[0x80]; /* 0x28C registry "systemPoolEventTrackerFileName", set by ig_ark_core_set_system_pool_event_tracker_file_name */ /* hand */
    char _symbolsFileName[0x80]; /* 0x30C registry "symbolsFileName", set by ig_ark_core_set_symbols_file_name */ /* hand */
    int _unknown38C; /* 0x38C registry "stringPoolStatisticsLevel" (func_00135790) */ /* hand */
    int _vTablePointerOffset; /* 0x390 where an instance keeps its vtable pointer */
    igStringRef _unknown394; /* 0x394 a counted string: read by func_00135570, set lazily by func_00135590, cleared by func_00134F50, emptied by func_00135FF0 */ /* hand */
    igStringRef _unknown398; /* 0x398 a counted string: read by func_00135580, set lazily by func_00135590, cleared by func_00134F50, emptied by func_00135FF0 */ /* hand */
};

/* The ark core (0x470908, in alchemy_1169E0's .bss). */
extern "C" igArkCore* D_00470908;

/* Makes a placeholder igMetaObject for a class not registered yet (0x120590). */
extern "C" igMetaObject* func_00120590(igMemoryPool* pool);

#endif
