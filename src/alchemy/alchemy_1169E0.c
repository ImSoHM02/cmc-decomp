#include "common.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/__internalObjectList.h"
#include "alchemy/igAliasMemoryPool.h"
#include "alchemy/igArenaMemoryPool.h"
#include "alchemy/igBoolArrayMetaField.h"
#include "alchemy/igBoolMetaField.h"
#include "alchemy/igCallStackTable.h"
#include "alchemy/igCallStackTracer.h"
#include "alchemy/igCharArrayMetaField.h"
#include "alchemy/igCharList.h"
#include "alchemy/igCharListNoClean.h"
#include "alchemy/igCharMetaField.h"
#include "alchemy/igCompoundMetaField.h"
#include "alchemy/igContext.h"
#include "alchemy/igContextExt.h"
#include "alchemy/igContextExtInfo.h"
#include "alchemy/igContextExtInfoList.h"
#include "alchemy/igContextExtList.h"
#include "alchemy/igContextList.h"
#include "alchemy/igDataList.h"
#include "alchemy/igDependencyMetaField.h"
#include "alchemy/igDirEntry.h"
#include "alchemy/igDirectory.h"
#include "alchemy/igDirectoryList.h"
#include "alchemy/igDoubleArrayMetaField.h"
#include "alchemy/igDoubleList.h"
#include "alchemy/igDoubleMetaField.h"
#include "alchemy/igDriverDatabase.h"
#include "alchemy/igElfFile.h"
#include "alchemy/igEnumArrayMetaField.h"
#include "alchemy/igEnumMetaField.h"
#include "alchemy/igErrorHandler.h"
#include "alchemy/igEventTracker.h"
#include "alchemy/igExternalDirEntry.h"
#include "alchemy/igExternalIndexedEntry.h"
#include "alchemy/igExternalInfoEntry.h"
#include "alchemy/igFile.h"
#include "alchemy/igFloatArrayMetaField.h"
#include "alchemy/igFloatList.h"
#include "alchemy/igFloatMetaField.h"
#include "alchemy/igFolder.h"
#include "alchemy/igIGBFile.h"
#include "alchemy/igInfo.h"
#include "alchemy/igInfoList.h"
#include "alchemy/igIntArrayMetaField.h"
#include "alchemy/igIntList.h"
#include "alchemy/igIntListList.h"
#include "alchemy/igIntListNoClean.h"
#include "alchemy/igIntMetaField.h"
#include "alchemy/igLibrary.h"
#include "alchemy/igLibraryList.h"
#include "alchemy/igLibraryLoader.h"
#include "alchemy/igLocationTable.h"
#include "alchemy/igLongArrayMetaField.h"
#include "alchemy/igLongList.h"
#include "alchemy/igLongMetaField.h"
#include "alchemy/igLongTimer.h"
#include "alchemy/igMallocMemoryPool.h"
#include "alchemy/igMedia.h"
#include "alchemy/igMediaFile.h"
#include "alchemy/igMediaList.h"
#include "alchemy/igMemoryDescriptorMetaField.h"
#include "alchemy/igMemoryDictionary.h"
#include "alchemy/igMemoryDirEntry.h"
#include "alchemy/igMemoryFileEntry.h"
#include "alchemy/igMemoryFileEntryList.h"
#include "alchemy/igMemoryPool.h"
#include "alchemy/igMemoryPoolContextInfo.h"
#include "alchemy/igMemoryPoolInfo.h"
#include "alchemy/igMemoryPoolInfoList.h"
#include "alchemy/igMemoryRefArrayMetaField.h"
#include "alchemy/igMemoryRefMetaField.h"
#include "alchemy/igMetaEnum.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igMetaFieldList.h"
#include "alchemy/igMetaObject.h"
#include "alchemy/igMetaObjectList.h"
#include "alchemy/igNamedObject.h"
#include "alchemy/igNamedObjectList.h"
#include "alchemy/igNonRefCountedObjectList.h"
#include "alchemy/igNonRefCountedThreadList.h"
#include "alchemy/igObject.h"
#include "alchemy/igObjectDirEntry.h"
#include "alchemy/igObjectList.h"
#include "alchemy/igObjectRefArrayMetaField.h"
#include "alchemy/igObjectRefMetaField.h"
#include "alchemy/igObjectStringMap.h"
#include "alchemy/igPluginHelper.h"
#include "alchemy/igPluginRepository.h"
#include "alchemy/igPluginRepositoryList.h"
#include "alchemy/igPointerList.h"
#include "alchemy/igProgramFile.h"
#include "alchemy/igPsx2CallStackTracer.h"
#include "alchemy/igPsx2File.h"
#include "alchemy/igPsx2Folder.h"
#include "alchemy/igPsx2IopRpcConnection.h"
#include "alchemy/igPsx2LongTimer.h"
#include "alchemy/igPsx2Media.h"
#include "alchemy/igPsx2Semaphore.h"
#include "alchemy/igPsx2Thread.h"
#include "alchemy/igPsx2ThreadManager.h"
#include "alchemy/igQueue.h"
#include "alchemy/igRawRefArrayMetaField.h"
#include "alchemy/igRawRefMetaField.h"
#include "alchemy/igRefMetaField.h"
#include "alchemy/igRegistry.h"
#include "alchemy/igRegistryValue.h"
#include "alchemy/igRegistryValueList.h"
#include "alchemy/igResource.h"
#include "alchemy/igSemaphore.h"
#include "alchemy/igShortArrayMetaField.h"
#include "alchemy/igShortList.h"
#include "alchemy/igShortListList.h"
#include "alchemy/igShortMetaField.h"
#include "alchemy/igStackMemoryPool.h"
#include "alchemy/igStandardQueue.h"
#include "alchemy/igStringArrayMetaField.h"
#include "alchemy/igStringMetaField.h"
#include "alchemy/igStringObj.h"
#include "alchemy/igStringObjList.h"
#include "alchemy/igStringRefList.h"
#include "alchemy/igStringRefListList.h"
#include "alchemy/igStringTable.h"
#include "alchemy/igStructMetaField.h"
#include "alchemy/igSymbolTable.h"
#include "alchemy/igThread.h"
#include "alchemy/igThreadList.h"
#include "alchemy/igThreadManager.h"
#include "alchemy/igTimer.h"
#include "alchemy/igUnsignedCharArrayMetaField.h"
#include "alchemy/igUnsignedCharList.h"
#include "alchemy/igUnsignedCharMetaField.h"
#include "alchemy/igUnsignedIntArrayMetaField.h"
#include "alchemy/igUnsignedIntList.h"
#include "alchemy/igUnsignedIntListNoClean.h"
#include "alchemy/igUnsignedIntMetaField.h"
#include "alchemy/igUnsignedLongArrayMetaField.h"
#include "alchemy/igUnsignedLongMetaField.h"
#include "alchemy/igUnsignedShortArrayMetaField.h"
#include "alchemy/igUnsignedShortList.h"
#include "alchemy/igUnsignedShortMetaField.h"
#include "alchemy/igVirtualCFuncMetaField.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* func_00103700();
extern "C" igMetaObject* func_00107F30();
extern "C" void func_001169E0();
extern "C" void func_00116C40();
extern "C" igObject* func_00116D70(igMemoryPool* pool);
extern "C" void func_00116FE0();
extern "C" void func_00117320();
extern "C" igObject* func_00117450(igMemoryPool* pool);
extern "C" void func_001176C0();
extern "C" void func_00117A00();
extern "C" igObject* func_00117B30(igMemoryPool* pool);
extern "C" void func_00117DA0();
extern "C" void func_00118120();
extern "C" void func_001183F0();
extern "C" void func_00118780();
extern "C" void func_00118D00();
extern "C" void func_00119E90();
extern "C" igObject* func_0011AC30(igMemoryPool* pool);
extern "C" void func_0011B080();
extern "C" void func_0011B3D0();
extern "C" igObject* func_0011B500(igMemoryPool* pool);
extern "C" void func_0011B770();
extern "C" void func_0011BAB0();
extern "C" void func_0011D470();
extern "C" igObject* func_0011D5A0(igMemoryPool* pool);
extern "C" void func_0011D820();
extern "C" void func_0011DB70();
extern "C" igObject* func_0011EE50(igMemoryPool* pool);
extern "C" void func_0011F1C0();
extern "C" void func_0011F590();
extern "C" igObjectRef func_0011F6F0();
extern "C" igObject* func_00120630(igMemoryPool* pool);
extern "C" igObject* func_00121370(igMemoryPool* pool);
extern "C" void func_00121840();
extern "C" void func_00121C60();
extern "C" void func_00123E70();
extern "C" void func_001242F0();
extern "C" void func_00124640();
extern "C" igObject* func_00124FD0(igMemoryPool* pool);
extern "C" igObject* func_00125350(igMemoryPool* pool);
extern "C" void func_001255C0();
extern "C" void func_00125940();
extern "C" void func_00126CE0();
extern "C" void func_00127250();
extern "C" void func_001275E0();
extern "C" void func_00128E10();
extern "C" igObject* func_00128ED0(igMemoryPool* pool);
extern "C" void func_001291D0();
extern "C" void func_00129550();
extern "C" void func_00129F30();
extern "C" void func_0012A280();
extern "C" void func_0012AA20();
extern "C" void func_0012B0C0();
extern "C" void func_0012F170();
extern "C" igObject* func_0012F2D0(igMemoryPool* pool);
extern "C" void func_0012F540();
extern "C" void func_0012F8C0();
extern "C" igObject* func_0012FFB0(igMemoryPool* pool);
extern "C" void func_00130220();
extern "C" void func_001305A0();
extern "C" void func_00132100();
extern "C" void func_00133540();
extern "C" void func_00133C00();
extern "C" igObjectRef func_0015F280();
/* tools/alchemy_twins.py: end */
/* alch13: declarations for the generated field setups. */
extern "C" igMetaField* D_0046F378;
extern "C" igMetaField* D_0046F3C8;
extern "C" igMetaField* D_0046F3F0;
extern "C" igMetaField* D_0046F588;
extern "C" igMetaField* D_0046F5C8;
extern "C" igMetaField* D_0046F6F8;
extern "C" igMetaField* D_0046F798;
extern "C" igMetaField* D_0046FC30;
extern "C" igMetaField* D_0046FF28;
extern "C" igMetaField* D_004701E0;
extern "C" igMetaField* D_00470450;
extern "C" igMetaField* func_0015DB50(igMetaObject* meta, const char* name);
extern "C" igMetaField* func_00160A90(igMetaField* field, bool deep);
extern "C" void func_0015DAA0(igMetaObject* meta, int index, igMetaField* field);
extern "C" void func_00128E20();
extern "C" void func_0016A420(igMetaField* field, const char* value);
extern "C" void func_001375E0(igMetaField* field, bool value);
extern "C" void func_00123E80();
extern "C" void func_0015E080(void (*function)());
extern "C" igObject* func_00116CD0(igMemoryPool* pool);
extern "C" igObject* func_001173B0(igMemoryPool* pool);
extern "C" igObject* func_00117A90(igMemoryPool* pool);
extern "C" igObject* func_0011AAF0(igMemoryPool* pool);
extern "C" igObject* func_0011B460(igMemoryPool* pool);
extern "C" igObject* func_0011D500(igMemoryPool* pool);
extern "C" igObject* func_0011EDB0(igMemoryPool* pool);
extern "C" igObject* func_00121250(igMemoryPool* pool);
extern "C" igObject* func_00124F30(igMemoryPool* pool);
extern "C" igObject* func_001252B0(igMemoryPool* pool);
extern "C" igObject* func_00128E30(igMemoryPool* pool);
extern "C" igObject* func_0012F230(igMemoryPool* pool);
extern "C" igObject* func_0012FF10(igMemoryPool* pool);
extern "C" void func_0015EF40(igObject* object, igMetaObject* meta);
extern "C" igObject* func_0016E300(igObject* object, igMetaObject* meta, int flag);
extern "C" void func_0014CB20(igMetaField* field, int value);

extern __internalObjectList* D_00470AE8;
extern "C" void func_0014CFB0(__internalObjectList* list, igObject* object);
extern "C" igMemoryPool* func_001523F0();
extern "C" void func_0015C6B0(igMetaField* field);
#include "alchemy/igMemoryFile.h" /* hand: alch10 (its slots are here) */

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001169E0);

void* igVirtualCFuncMetaField::instantiateVtable() {
    igVirtualCFuncMetaField* object = new (NULL) igVirtualCFuncMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVirtualCFuncMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVirtualCFuncMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00116C40, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igVirtualCFuncMetaField", 0x34, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__23igVirtualCFuncMetaFieldFv);
#endif

igMetaObject* igVirtualCFuncMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046F368;

/* Creates the file's igVirtualCFuncMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00116C40() {
    if (!D_0046F368) {
        D_0046F368 = (igMetaField*)func_0015D620(igVirtualCFuncMetaField::_Meta, func_001523F0());
        if (D_0046F368) {
            func_0014CFB0(D_00470AE8, D_0046F368);
            D_0046F368->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F368);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00116C40);
#endif

/* The factory of igUnsignedShortMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_00116CD0(igMemoryPool* pool) {
    if (igUnsignedShortMetaField::_Meta && igUnsignedShortMetaField::_Meta->isRegistered()) {
        return func_0015D620(igUnsignedShortMetaField::_Meta, pool);
    } else {
        return func_00116D70(pool);
    }
}

igUnsignedShortMetaField::igUnsignedShortMetaField() {
}

/* A igUnsignedShortMetaField before its meta object is registered: placed, then given its vtable by func_0016E300. */
extern "C" igObject* func_00116D70(igMemoryPool* pool) {
    igUnsignedShortMetaField* object;

    if (igUnsignedShortMetaField::_Meta && igUnsignedShortMetaField::_Meta->isRegistered()) {
        object = new (igUnsignedShortMetaField::_Meta->_runTimeSize, pool) igUnsignedShortMetaField;
        func_0015EF40(object, igUnsignedShortMetaField::_Meta);
    } else {
        object = new (0, pool) igUnsignedShortMetaField(igUnsignedShortMetaField::_Meta, 1);
    }
    return object;
}

void* igUnsignedShortMetaField::instantiateVtable() {
    igUnsignedShortMetaField* object = new (NULL) igUnsignedShortMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedShortMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedShortMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00116FE0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedShortMetaField", 0x34, instantiateVtable,
                                     func_00116D70, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__24igUnsignedShortMetaFieldFv);
#endif

igMetaObject* igUnsignedShortMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046F378;

/* Creates the file's igUnsignedShortMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00116FE0() {
    if (!D_0046F378) {
        D_0046F378 = (igMetaField*)func_0015D620(igUnsignedShortMetaField::_Meta, func_001523F0());
        if (D_0046F378) {
            func_0014CFB0(D_00470AE8, D_0046F378);
            D_0046F378->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F378);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00116FE0);
#endif

void* igUnsignedShortArrayMetaField::instantiateVtable() {
    igUnsignedShortArrayMetaField* object = new (NULL) igUnsignedShortArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedShortArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedShortArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00117320, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedShortMetaField::arkRegister,
                                     igUnsignedShortMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedShortArrayMetaField", 0x38, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__29igUnsignedShortArrayMetaFieldFv);
#endif

igMetaObject* igUnsignedShortArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedShortMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igUnsignedShortArrayMetaField_k_num;

void igUnsignedShortArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igUnsignedShortArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__29igUnsignedShortArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F388;

/* Creates the file's igUnsignedShortArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00117320() {
    if (!D_0046F388) {
        D_0046F388 = (igMetaField*)func_0015D620(igUnsignedShortArrayMetaField::_Meta, func_001523F0());
        if (D_0046F388) {
            func_0014CFB0(D_00470AE8, D_0046F388);
            D_0046F388->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F388);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00117320);
#endif

/* The factory of igUnsignedLongMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_001173B0(igMemoryPool* pool) {
    if (igUnsignedLongMetaField::_Meta && igUnsignedLongMetaField::_Meta->isRegistered()) {
        return func_0015D620(igUnsignedLongMetaField::_Meta, pool);
    } else {
        return func_00117450(pool);
    }
}

igUnsignedLongMetaField::igUnsignedLongMetaField() {
}

/* A igUnsignedLongMetaField before its meta object is registered: placed, then given its vtable by func_0016E300. */
extern "C" igObject* func_00117450(igMemoryPool* pool) {
    igUnsignedLongMetaField* object;

    if (igUnsignedLongMetaField::_Meta && igUnsignedLongMetaField::_Meta->isRegistered()) {
        object = new (igUnsignedLongMetaField::_Meta->_runTimeSize, pool) igUnsignedLongMetaField;
        func_0015EF40(object, igUnsignedLongMetaField::_Meta);
    } else {
        object = new (0, pool) igUnsignedLongMetaField(igUnsignedLongMetaField::_Meta, 1);
    }
    return object;
}

void* igUnsignedLongMetaField::instantiateVtable() {
    igUnsignedLongMetaField* object = new (NULL) igUnsignedLongMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedLongMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedLongMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001176C0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedLongMetaField", 0x34, instantiateVtable,
                                     func_00117450, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__23igUnsignedLongMetaFieldFv);
#endif

igMetaObject* igUnsignedLongMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046F3A0;

/* Creates the file's igUnsignedLongMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001176C0() {
    if (!D_0046F3A0) {
        D_0046F3A0 = (igMetaField*)func_0015D620(igUnsignedLongMetaField::_Meta, func_001523F0());
        if (D_0046F3A0) {
            func_0014CFB0(D_00470AE8, D_0046F3A0);
            D_0046F3A0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F3A0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001176C0);
#endif

void* igUnsignedLongArrayMetaField::instantiateVtable() {
    igUnsignedLongArrayMetaField* object = new (NULL) igUnsignedLongArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedLongArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedLongArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00117A00, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedLongMetaField::arkRegister,
                                     igUnsignedLongMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedLongArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__28igUnsignedLongArrayMetaFieldFv);
#endif

igMetaObject* igUnsignedLongArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedLongMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igUnsignedLongArrayMetaField_k_num;

void igUnsignedLongArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igUnsignedLongArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__28igUnsignedLongArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F3B0;

/* Creates the file's igUnsignedLongArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00117A00() {
    if (!D_0046F3B0) {
        D_0046F3B0 = (igMetaField*)func_0015D620(igUnsignedLongArrayMetaField::_Meta, func_001523F0());
        if (D_0046F3B0) {
            func_0014CFB0(D_00470AE8, D_0046F3B0);
            D_0046F3B0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F3B0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00117A00);
#endif

/* The factory of igUnsignedIntMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_00117A90(igMemoryPool* pool) {
    if (igUnsignedIntMetaField::_Meta && igUnsignedIntMetaField::_Meta->isRegistered()) {
        return func_0015D620(igUnsignedIntMetaField::_Meta, pool);
    } else {
        return func_00117B30(pool);
    }
}

igUnsignedIntMetaField::igUnsignedIntMetaField() {
}

/* A igUnsignedIntMetaField before its meta object is registered: placed, then given its vtable by func_0016E300. */
extern "C" igObject* func_00117B30(igMemoryPool* pool) {
    igUnsignedIntMetaField* object;

    if (igUnsignedIntMetaField::_Meta && igUnsignedIntMetaField::_Meta->isRegistered()) {
        object = new (igUnsignedIntMetaField::_Meta->_runTimeSize, pool) igUnsignedIntMetaField;
        func_0015EF40(object, igUnsignedIntMetaField::_Meta);
    } else {
        object = new (0, pool) igUnsignedIntMetaField(igUnsignedIntMetaField::_Meta, 1);
    }
    return object;
}

void* igUnsignedIntMetaField::instantiateVtable() {
    igUnsignedIntMetaField* object = new (NULL) igUnsignedIntMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedIntMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedIntMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00117DA0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedIntMetaField", 0x34, instantiateVtable,
                                     func_00117B30, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__22igUnsignedIntMetaFieldFv);
#endif

igMetaObject* igUnsignedIntMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046F3C8;

/* Creates the file's igUnsignedIntMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00117DA0() {
    if (!D_0046F3C8) {
        D_0046F3C8 = (igMetaField*)func_0015D620(igUnsignedIntMetaField::_Meta, func_001523F0());
        if (D_0046F3C8) {
            func_0014CFB0(D_00470AE8, D_0046F3C8);
            D_0046F3C8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F3C8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00117DA0);
#endif

igUnsignedIntArrayMetaField* igUnsignedIntArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedIntArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igUnsignedIntArrayMetaField::instantiateVtable() {
    igUnsignedIntArrayMetaField* object = new (NULL) igUnsignedIntArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedIntArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedIntArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00118120, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedIntMetaField::arkRegister,
                                     igUnsignedIntMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedIntArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__27igUnsignedIntArrayMetaFieldFv);
#endif

igMetaObject* igUnsignedIntArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedIntMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igUnsignedIntArrayMetaField_k_num;

void igUnsignedIntArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igUnsignedIntArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__27igUnsignedIntArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F3D8;

/* Creates the file's igUnsignedIntArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00118120() {
    if (!D_0046F3D8) {
        D_0046F3D8 = (igMetaField*)func_0015D620(igUnsignedIntArrayMetaField::_Meta, func_001523F0());
        if (D_0046F3D8) {
            func_0014CFB0(D_00470AE8, D_0046F3D8);
            D_0046F3D8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F3D8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118120);
#endif

igUnsignedCharMetaField* igUnsignedCharMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedCharMetaField*)func_0015D620(_Meta, pool);
}

void* igUnsignedCharMetaField::instantiateVtable() {
    igUnsignedCharMetaField* object = new (NULL) igUnsignedCharMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedCharMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedCharMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001183F0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedCharMetaField", 0x34, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__23igUnsignedCharMetaFieldFv);
#endif

igMetaObject* igUnsignedCharMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046F3F0;

/* Creates the file's igUnsignedCharMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001183F0() {
    if (!D_0046F3F0) {
        D_0046F3F0 = (igMetaField*)func_0015D620(igUnsignedCharMetaField::_Meta, func_001523F0());
        if (D_0046F3F0) {
            func_0014CFB0(D_00470AE8, D_0046F3F0);
            D_0046F3F0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F3F0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001183F0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118480);

void* igUnsignedCharArrayMetaField::instantiateVtable() {
    igUnsignedCharArrayMetaField* object = new (NULL) igUnsignedCharArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedCharArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedCharArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00118780, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedCharMetaField::arkRegister,
                                     igUnsignedCharMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedCharArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__28igUnsignedCharArrayMetaFieldFv);
#endif

igMetaObject* igUnsignedCharArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedCharMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igUnsignedCharArrayMetaField_k_num;

void igUnsignedCharArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igUnsignedCharArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__28igUnsignedCharArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F400;

/* Creates the file's igUnsignedCharArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00118780() {
    if (!D_0046F400) {
        D_0046F400 = (igMetaField*)func_0015D620(igUnsignedCharArrayMetaField::_Meta, func_001523F0());
        if (D_0046F400) {
            func_0014CFB0(D_00470AE8, D_0046F400);
            D_0046F400->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F400);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118780);
#endif

igTimer* igTimer::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTimer*)func_0015D620(_Meta, pool);
}

void igTimer::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTimer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igTimer", 0x8, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__7igTimerFv);
#endif

igMetaObject* igTimer::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igTimer::arkRegisterFields() {
    _Meta->_abstractProxy = igLongTimer::getClassMeta;
}

igMetaObject* igLongTimer::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igThreadManager* igThreadManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igThreadManager*)func_0015D620(_Meta, pool);
}

void igThreadManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igThreadManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedThreadList::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igThreadManager", 0x10, NULL, NULL, arkRegisterFields,
                                     func_00118D00, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igThreadManagerFv);
#endif

igMetaObject* igThreadManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igThreadManagerFv);

igMetaObject* igPsx2ThreadManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118D10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118DE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00118E40);

igThread* igThread::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igThread*)func_0015D620(_Meta, pool);
}

void igThread::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igThread::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igThread", 0x30,
                                     NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__8igThreadFv);
#endif

igMetaObject* igThread::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igNamedObject::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__8igThreadFv);

igMetaObject* igPsx2Thread::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igNonRefCountedThreadList::instantiateVtable() {
    igNonRefCountedThreadList* object = new (NULL) igNonRefCountedThreadList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedThreadList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNonRefCountedThreadList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igThread::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedThreadList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__25igNonRefCountedThreadListFv);
#endif

igMetaObject* igNonRefCountedThreadList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igThreadList::instantiateVtable() {
    igThreadList* object = new (NULL) igThreadList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igThreadList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igThreadList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igThread::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igThreadList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igThreadListFv);
#endif

igMetaObject* igThreadList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igSymbolTable* igSymbolTable::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igSymbolTable*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__13igSymbolTableFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00119690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00119710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00119790);

void igSymbolTable::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSymbolTable::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntListNoClean::registerClass, igIntListNoClean::registerClass, igStringTable::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igSymbolTable", 0x2C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__13igSymbolTableFv);
#endif

igMetaObject* igSymbolTable::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__13igSymbolTableFv);

igStructMetaField* igStructMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStructMetaField*)func_0015D620(_Meta, pool);
}

void* igStructMetaField::instantiateVtable() {
    igStructMetaField* object = new (NULL) igStructMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStructMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStructMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00119E90, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igStructMetaField",
                                     0x38, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igStructMetaFieldFv);
#endif

igMetaObject* igStructMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igStructMetaFieldFv);

#ifdef NON_MATCHING
igMetaField* D_0046F510;

/* Creates the file's igStructMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00119E90() {
    if (!D_0046F510) {
        D_0046F510 = (igMetaField*)func_0015D620(igStructMetaField::_Meta, func_001523F0());
        if (D_0046F510) {
            func_0014CFB0(D_00470AE8, D_0046F510);
            D_0046F510->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F510);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00119E90);
#endif

igStringTable* igStringTable::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStringTable*)func_0015D620(_Meta, pool);
}

void* igStringTable::instantiateVtable() {
    igStringTable* object = new (NULL) igStringTable;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011A070);

void igStringTable::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringTable::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCharListNoClean::registerClass, igIntListNoClean::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igStringTable", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__13igStringTableFv);
#endif

igMetaObject* igStringTable::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__13igStringTableFv);

igStringRefList* igStringRefList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStringRefList*)func_0015D620(_Meta, pool);
}

void* igStringRefList::instantiateVtable() {
    igStringRefList* object = new (NULL) igStringRefList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringRefList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringRefList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igStringRefList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igStringRefListFv);
#endif

igMetaObject* igStringRefList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igStringRefList_k_data;

void igStringRefList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F588) {
        igStringMetaField::registerClass();
    }
    field->_memType = D_0046F588;
    field->_memSize = 0;
    field->_externalEnumStorage = &igStringRefList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igStringRefListFv);
#endif

igStringObjList* igStringObjList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStringObjList*)func_0015D620(_Meta, pool);
}

void* igStringObjList::instantiateVtable() {
    igStringObjList* object = new (NULL) igStringObjList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringObjList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringObjList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringObj::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igStringObjList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igStringObjListFv);
#endif

igMetaObject* igStringObjList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011A840);

void* igStringObj::instantiateVtable() {
    igStringObj* object = new (NULL) igStringObj;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringObj::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringObj::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igStringObj", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igStringObjFv);
#endif

igMetaObject* igStringObj::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igStringObjFv);

/* The factory of igStringMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_0011AAF0(igMemoryPool* pool) {
    if (igStringMetaField::_Meta && igStringMetaField::_Meta->isRegistered()) {
        return func_0015D620(igStringMetaField::_Meta, pool);
    } else {
        return func_0011AC30(pool);
    }
}

igStringMetaField::igStringMetaField() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011AB90);

/* A igStringMetaField before its meta object is registered: placed, then given its vtable by the two-argument constructor. */
extern "C" igObject* func_0011AC30(igMemoryPool* pool) {
    igStringMetaField* object;

    if (igStringMetaField::_Meta && igStringMetaField::_Meta->isRegistered()) {
        object = new (igStringMetaField::_Meta->_runTimeSize, pool) igStringMetaField;
        func_0015EF40(object, igStringMetaField::_Meta);
    } else {
        object = new (0, pool) igStringMetaField(igStringMetaField::_Meta, 1);
    }
    return object;
}

void* igStringMetaField::instantiateVtable() {
    igStringMetaField* object = new (NULL) igStringMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011B080, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igRefMetaField::arkRegister,
                                     igRefMetaField::getStaticMeta, getClassMeta,
                                     "igStringMetaField", 0x3C, instantiateVtable, func_0011AC30,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igStringMetaFieldFv);
#endif

igMetaObject* igStringMetaField::getClassMeta() {
    return _Meta;
}

igMetaObject* igRefMetaField::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igStringMetaFieldFv);

#ifdef NON_MATCHING
igMetaField* D_0046F588;

/* Creates the file's igStringMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011B080() {
    if (!D_0046F588) {
        D_0046F588 = (igMetaField*)func_0015D620(igStringMetaField::_Meta, func_001523F0());
        if (D_0046F588) {
            func_0014CFB0(D_00470AE8, D_0046F588);
            D_0046F588->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F588);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011B080);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__22igStringArrayMetaFieldFv);

void igStringArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011B3D0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igStringMetaField::arkRegister,
                                     igStringMetaField::getStaticMeta, getClassMeta,
                                     "igStringArrayMetaField", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__22igStringArrayMetaFieldFv);
#endif

igMetaObject* igStringArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igStringMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igStringArrayMetaField_k_num;

void igStringArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igStringArrayMetaField_k_num};
    static int offsets[] = {0x3C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__22igStringArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F5B0;

/* Creates the file's igStringArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011B3D0() {
    if (!D_0046F5B0) {
        D_0046F5B0 = (igMetaField*)func_0015D620(igStringArrayMetaField::_Meta, func_001523F0());
        if (D_0046F5B0) {
            func_0014CFB0(D_00470AE8, D_0046F5B0);
            D_0046F5B0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F5B0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011B3D0);
#endif

/* The factory of igShortMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_0011B460(igMemoryPool* pool) {
    if (igShortMetaField::_Meta && igShortMetaField::_Meta->isRegistered()) {
        return func_0015D620(igShortMetaField::_Meta, pool);
    } else {
        return func_0011B500(pool);
    }
}

igShortMetaField::igShortMetaField() {
}

/* A igShortMetaField before its meta object is registered: placed, then given its vtable by func_0016E300. */
extern "C" igObject* func_0011B500(igMemoryPool* pool) {
    igShortMetaField* object;

    if (igShortMetaField::_Meta && igShortMetaField::_Meta->isRegistered()) {
        object = new (igShortMetaField::_Meta->_runTimeSize, pool) igShortMetaField;
        func_0015EF40(object, igShortMetaField::_Meta);
    } else {
        object = new (0, pool) igShortMetaField(igShortMetaField::_Meta, 1);
    }
    return object;
}

void* igShortMetaField::instantiateVtable() {
    igShortMetaField* object = new (NULL) igShortMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShortMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShortMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011B770, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igShortMetaField",
                                     0x34, instantiateVtable, func_0011B500, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igShortMetaFieldFv);
#endif

igMetaObject* igShortMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046F5C8;

/* Creates the file's igShortMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011B770() {
    if (!D_0046F5C8) {
        D_0046F5C8 = (igMetaField*)func_0015D620(igShortMetaField::_Meta, func_001523F0());
        if (D_0046F5C8) {
            func_0014CFB0(D_00470AE8, D_0046F5C8);
            D_0046F5C8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F5C8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011B770);
#endif

void* igShortArrayMetaField::instantiateVtable() {
    igShortArrayMetaField* object = new (NULL) igShortArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShortArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShortArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011BAB0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igShortMetaField::arkRegister,
                                     igShortMetaField::getStaticMeta, getClassMeta,
                                     "igShortArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__21igShortArrayMetaFieldFv);
#endif

igMetaObject* igShortArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igShortMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igShortArrayMetaField_k_num;

void igShortArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igShortArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__21igShortArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F5D8;

/* Creates the file's igShortArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011BAB0() {
    if (!D_0046F5D8) {
        D_0046F5D8 = (igMetaField*)func_0015D620(igShortArrayMetaField::_Meta, func_001523F0());
        if (D_0046F5D8) {
            func_0014CFB0(D_00470AE8, D_0046F5D8);
            D_0046F5D8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F5D8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011BAB0);
#endif

igSemaphore* igSemaphore::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igSemaphore*)func_0015D620(_Meta, pool);
}

void igSemaphore::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSemaphore::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igSemaphore",
                                     0xC, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igSemaphoreFv);
#endif

igMetaObject* igSemaphore::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igSemaphore::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2Semaphore::getClassMeta;
}

igMetaObject* igPsx2Semaphore::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011BD20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011BDA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011BE20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011BEA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011BF20);

igResource* igResource::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igResource*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__10igResourceFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011C110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011C190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011C210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011C290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011C310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011C390);

void igResource::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igResource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDirectory::registerClass, igDirectoryList::registerClass, igQueue::registerClass, igThread::registerClass, igStringObjList::registerClass, igIntList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igResource", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igResourceFv);
#endif

igMetaObject* igResource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igResourceFv);

igRegistry* igRegistry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRegistry*)func_0015D620(_Meta, pool);
}

void* igRegistry::instantiateVtable() {
    igRegistry* object = new (NULL) igRegistry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011C9E0);

void igRegistry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRegistry::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRegistryValueList::registerClass, igFile::registerClass, igStringObjList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igRegistry", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igRegistryFv);
#endif

igMetaObject* igRegistry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igRegistryFv);

void* igRegistryValueList::instantiateVtable() {
    igRegistryValueList* object = new (NULL) igRegistryValueList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRegistryValueList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRegistryValueList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRegistryValue::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igRegistryValueList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__19igRegistryValueListFv);
#endif

igMetaObject* igRegistryValueList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igRegistryValue* igRegistryValue::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRegistryValue*)func_0015D620(_Meta, pool);
}

void* igRegistryValue::instantiateVtable() {
    igRegistryValue* object = new (NULL) igRegistryValue;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRegistryValue::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRegistryValue::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringObj::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igRegistryValue", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igRegistryValueFv);
#endif

igMetaObject* igRegistryValue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igRegistryValueFv);

igRefMetaField::igRefMetaField() {
}

void igRefMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRefMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011D470, NULL};
    igObjectRef list = func_0015E830(true, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igRefMetaField",
                                     0x38, NULL, NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__14igRefMetaFieldFv);
#endif

igMetaObject* igRefMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igRefMetaField_k_construct;
igMetaField* igRefMetaField_k_destruct;

void igRefMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_construct", "_destruct"};
    static igMetaField** slots[] = {&igRefMetaField_k_construct, &igRefMetaField_k_destruct};
    static int offsets[] = {0x34, 0x35};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__14igRefMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F6D8;

/* Creates the file's igRefMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011D470() {
    if (!D_0046F6D8) {
        D_0046F6D8 = (igMetaField*)func_0015D620(igRefMetaField::_Meta, func_001523F0());
        if (D_0046F6D8) {
            func_0014CFB0(D_00470AE8, D_0046F6D8);
            D_0046F6D8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F6D8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011D470);
#endif

/* The factory of igRawRefMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_0011D500(igMemoryPool* pool) {
    if (igRawRefMetaField::_Meta && igRawRefMetaField::_Meta->isRegistered()) {
        return func_0015D620(igRawRefMetaField::_Meta, pool);
    } else {
        return func_0011D5A0(pool);
    }
}

igRawRefMetaField::igRawRefMetaField() {
}

/* A igRawRefMetaField before its meta object is registered: placed, then given its vtable by the two-argument constructor. */
extern "C" igObject* func_0011D5A0(igMemoryPool* pool) {
    igRawRefMetaField* object;

    if (igRawRefMetaField::_Meta && igRawRefMetaField::_Meta->isRegistered()) {
        object = new (igRawRefMetaField::_Meta->_runTimeSize, pool) igRawRefMetaField;
        func_0015EF40(object, igRawRefMetaField::_Meta);
    } else {
        object = new (0, pool) igRawRefMetaField(igRawRefMetaField::_Meta, 1);
    }
    return object;
}

void* igRawRefMetaField::instantiateVtable() {
    igRawRefMetaField* object = new (NULL) igRawRefMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRawRefMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRawRefMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011D820, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igRefMetaField::arkRegister,
                                     igRefMetaField::getStaticMeta, getClassMeta,
                                     "igRawRefMetaField", 0x38, instantiateVtable, func_0011D5A0,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igRawRefMetaFieldFv);
#endif

igMetaObject* igRawRefMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046F6F8;

/* Creates the file's igRawRefMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011D820() {
    if (!D_0046F6F8) {
        D_0046F6F8 = (igMetaField*)func_0015D620(igRawRefMetaField::_Meta, func_001523F0());
        if (D_0046F6F8) {
            func_0014CFB0(D_00470AE8, D_0046F6F8);
            D_0046F6F8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F6F8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011D820);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__22igRawRefArrayMetaFieldFv);

void igRawRefArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRawRefArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011DB70, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igRawRefMetaField::arkRegister,
                                     igRawRefMetaField::getStaticMeta, getClassMeta,
                                     "igRawRefArrayMetaField", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__22igRawRefArrayMetaFieldFv);
#endif

igMetaObject* igRawRefArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igRawRefMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igRawRefArrayMetaField_k_num;

void igRawRefArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igRawRefArrayMetaField_k_num};
    static int offsets[] = {0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__22igRawRefArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F708;

/* Creates the file's igRawRefArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011DB70() {
    if (!D_0046F708) {
        D_0046F708 = (igMetaField*)func_0015D620(igRawRefArrayMetaField::_Meta, func_001523F0());
        if (D_0046F708) {
            func_0014CFB0(D_00470AE8, D_0046F708);
            D_0046F708->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F708);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011DB70);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011DC00);

void igQueue::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igQueue::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igThreadList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igQueue", 0xC, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__7igQueueFv);
#endif

igMetaObject* igQueue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__7igQueueFv);

igMetaObject* igStandardQueue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igPluginHelper* igPluginHelper::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPluginHelper*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__14igPluginHelperFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011DFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011E030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011E0B0);

void igPluginHelper::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPluginHelper::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPluginRepositoryList::registerClass, igLibraryLoader::registerClass, igLibraryList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igPluginHelper", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__14igPluginHelperFv);
#endif

igMetaObject* igPluginHelper::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__14igPluginHelperFv);

void* igPluginRepositoryList::instantiateVtable() {
    igPluginRepositoryList* object = new (NULL) igPluginRepositoryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPluginRepositoryList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPluginRepositoryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPluginRepository::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igPluginRepositoryList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__22igPluginRepositoryListFv);
#endif

igMetaObject* igPluginRepositoryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011E5D0);

igPluginRepository* igPluginRepository::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPluginRepository*)func_0015D620(_Meta, pool);
}

void* igPluginRepository::instantiateVtable() {
    igPluginRepository* object = new (NULL) igPluginRepository;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPluginRepository::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPluginRepository::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igPluginRepository", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__18igPluginRepositoryFv);
#endif

igMetaObject* igPluginRepository::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igPluginRepositoryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011E950);

void* igObjectStringMap::instantiateVtable() {
    igObjectStringMap* object = new (NULL) igObjectStringMap;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011EAE0);

void igObjectStringMap::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igObjectStringMap::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNamedObjectList::registerClass, igObjectList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igObjectStringMap", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igObjectStringMapFv);
#endif

igMetaObject* igObjectStringMap::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igObjectStringMapFv);

/* The factory of igObjectRefMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_0011EDB0(igMemoryPool* pool) {
    if (igObjectRefMetaField::_Meta && igObjectRefMetaField::_Meta->isRegistered()) {
        return func_0015D620(igObjectRefMetaField::_Meta, pool);
    } else {
        return func_0011EE50(pool);
    }
}

igObjectRefMetaField::igObjectRefMetaField() {
}

/* A igObjectRefMetaField before its meta object is registered: placed, then given its vtable by the two-argument constructor. */
extern "C" igObject* func_0011EE50(igMemoryPool* pool) {
    igObjectRefMetaField* object;

    if (igObjectRefMetaField::_Meta && igObjectRefMetaField::_Meta->isRegistered()) {
        object = new (igObjectRefMetaField::_Meta->_runTimeSize, pool) igObjectRefMetaField;
        func_0015EF40(object, igObjectRefMetaField::_Meta);
    } else {
        object = new (0, pool) igObjectRefMetaField(igObjectRefMetaField::_Meta, 1);
    }
    return object;
}

void* igObjectRefMetaField::instantiateVtable() {
    igObjectRefMetaField* object = new (NULL) igObjectRefMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igObjectRefMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igObjectRefMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011F1C0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igRefMetaField::arkRegister,
                                     igRefMetaField::getStaticMeta, getClassMeta,
                                     "igObjectRefMetaField", 0x44, instantiateVtable,
                                     func_0011EE50, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20igObjectRefMetaFieldFv);
#endif

igMetaObject* igObjectRefMetaField::getClassMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20igObjectRefMetaFieldFv);

#ifdef NON_MATCHING
igMetaField* D_0046F798;

/* Creates the file's igObjectRefMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011F1C0() {
    if (!D_0046F798) {
        D_0046F798 = (igMetaField*)func_0015D620(igObjectRefMetaField::_Meta, func_001523F0());
        if (D_0046F798) {
            func_0014CFB0(D_00470AE8, D_0046F798);
            D_0046F798->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F798);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011F1C0);
#endif

igObjectRefArrayMetaField* igObjectRefArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igObjectRefArrayMetaField*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__25igObjectRefArrayMetaFieldFv);

void igObjectRefArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igObjectRefArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011F590, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectRefMetaField::arkRegister,
                                     igObjectRefMetaField::getStaticMeta, getClassMeta,
                                     "igObjectRefArrayMetaField", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__25igObjectRefArrayMetaFieldFv);
#endif

igMetaObject* igObjectRefArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igObjectRefMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igObjectRefArrayMetaField_k_num;

void igObjectRefArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igObjectRefArrayMetaField_k_num};
    static int offsets[] = {0x44};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__25igObjectRefArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046F7C0;

/* Creates the file's igObjectRefArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0011F590() {
    if (!D_0046F7C0) {
        D_0046F7C0 = (igMetaField*)func_0015D620(igObjectRefArrayMetaField::_Meta, func_001523F0());
        if (D_0046F7C0) {
            func_0014CFB0(D_00470AE8, D_0046F7C0);
            D_0046F7C0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F7C0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011F590);
#endif

igObjectList* igObjectList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igObjectList*)func_0015D620(_Meta, pool);
}

void* igObjectList::instantiateVtable() {
    igObjectList* object = new (NULL) igObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igObjectList::registerClass() {
    func_0015E780(func_0011F6F0);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011F6F0);

igMetaObject* igObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igObjectList_k_data;

void igObjectList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F798) {
        igObjectRefMetaField::registerClass();
    }
    field->_memType = D_0046F798;
    field->_memSize = 0;
    field->_externalEnumStorage = &igObjectList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__12igObjectListFv);
#endif

igObjectDirEntry* igObjectDirEntry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igObjectDirEntry*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__16igObjectDirEntryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011FA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011FAB0);

void igObjectDirEntry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igObjectDirEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta, "igObjectDirEntry",
                                     0x30, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igObjectDirEntryFv);
#endif

igMetaObject* igObjectDirEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDirEntry::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igObjectDirEntryFv);

void* igNonRefCountedObjectList::instantiateVtable() {
    igNonRefCountedObjectList* object = new (NULL) igNonRefCountedObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedObjectList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNonRefCountedObjectList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedObjectList", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__25igNonRefCountedObjectListFv);
#endif

igMetaObject* igNonRefCountedObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igNonRefCountedObjectList_k_data;

void igNonRefCountedObjectList::arkRegisterFields() {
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
    field->_externalEnumStorage = &igNonRefCountedObjectList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__25igNonRefCountedObjectListFv);
#endif

void* igNamedObjectList::instantiateVtable() {
    igNamedObjectList* object = new (NULL) igNamedObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNamedObjectList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNamedObjectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNamedObject::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igNamedObjectList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igNamedObjectListFv);
#endif

igMetaObject* igNamedObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igNamedObject* igNamedObject::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igNamedObject*)func_0015D620(_Meta, pool);
}

void* igNamedObject::instantiateVtable() {
    igNamedObject* object = new (NULL) igNamedObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNamedObject::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNamedObject::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igNamedObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__13igNamedObjectFv);
#endif

igMetaObject* igNamedObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igNamedObject_k_name;

void igNamedObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_name"};
    static igMetaField** slots[] = {&igNamedObject_k_name};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0016A420(func_0015DB30(meta, first), 0);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__13igNamedObjectFv);
#endif

/* The factory of igMetaObject: through its meta object once that is registered, else directly. */
extern "C" igMetaObject* func_00120590(igMemoryPool* pool) {
    if (igMetaObject::_Meta && igMetaObject::_Meta->isRegistered()) {
        return (igMetaObject*)func_0015D620(igMetaObject::_Meta, pool);
    } else {
        return (igMetaObject*)func_00120630(pool);
    }
}

igMetaObject::igMetaObject() {
}

/* A igMetaObject before its meta object is registered: placed, then given its vtable by the two-argument constructor. */
extern "C" igObject* func_00120630(igMemoryPool* pool) {
    igMetaObject* object;

    if (igMetaObject::_Meta && igMetaObject::_Meta->isRegistered()) {
        object = new (igMetaObject::_Meta->_runTimeSize, pool) igMetaObject;
        func_0015EF40(object, igMetaObject::_Meta);
    } else {
        object = new (0, pool) igMetaObject(igMetaObject::_Meta, 1);
    }
    return object;
}

void* igMetaObject::instantiateVtable() {
    igMetaObject* object = new (NULL) igMetaObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMetaObject::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMetaObject::arkRegister() {
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMetaObject", 0x68, instantiateVtable, func_00120630,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igMetaObjectFv);
#endif

igMetaObject* igMetaObject::getClassMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__12igMetaObjectFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00120B30);

igMetaField::igMetaField() {
}

void igMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMetaField::arkRegister() {
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMetaField", 0x34, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igMetaFieldFv);
#endif

igMetaObject* igMetaField::getClassMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igMetaFieldFv);

igMetaEnum* igMetaEnum::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMetaEnum*)func_0015D620(_Meta, pool);
}

void* igMetaEnum::instantiateVtable() {
    igMetaEnum* object = new (NULL) igMetaEnum;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMetaEnum::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMetaEnum::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringRefList::registerClass, igIntList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMetaEnum", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igMetaEnumFv);
#endif

igMetaObject* igMetaEnum::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igMetaEnumFv);

/* The factory of igMemoryRefMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_00121250(igMemoryPool* pool) {
    if (igMemoryRefMetaField::_Meta && igMemoryRefMetaField::_Meta->isRegistered()) {
        return func_0015D620(igMemoryRefMetaField::_Meta, pool);
    } else {
        return func_00121370(pool);
    }
}

igMemoryRefMetaField::igMemoryRefMetaField() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001212F0);

/* A igMemoryRefMetaField before its meta object is registered: placed, then given its vtable by the two-argument constructor. */
extern "C" igObject* func_00121370(igMemoryPool* pool) {
    igMemoryRefMetaField* object;

    if (igMemoryRefMetaField::_Meta && igMemoryRefMetaField::_Meta->isRegistered()) {
        object = new (igMemoryRefMetaField::_Meta->_runTimeSize, pool) igMemoryRefMetaField;
        func_0015EF40(object, igMemoryRefMetaField::_Meta);
    } else {
        object = new (0, pool) igMemoryRefMetaField(igMemoryRefMetaField::_Meta, 1);
    }
    return object;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__20igMemoryRefMetaFieldFv);

void igMemoryRefMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryRefMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00121840, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igRefMetaField::arkRegister,
                                     igRefMetaField::getStaticMeta, getClassMeta,
                                     "igMemoryRefMetaField", 0x50, instantiateVtable,
                                     func_00121370, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20igMemoryRefMetaFieldFv);
#endif

igMetaObject* igMemoryRefMetaField::getClassMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20igMemoryRefMetaFieldFv);

#ifdef NON_MATCHING
igMetaField* D_0046F9E0;

/* Creates the file's igMemoryRefMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00121840() {
    if (!D_0046F9E0) {
        D_0046F9E0 = (igMetaField*)func_0015D620(igMemoryRefMetaField::_Meta, func_001523F0());
        if (D_0046F9E0) {
            func_0014CFB0(D_00470AE8, D_0046F9E0);
            D_0046F9E0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046F9E0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00121840);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__25igMemoryRefArrayMetaFieldFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00121960);

void igMemoryRefArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryRefArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00121C60, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryRefMetaField::arkRegister,
                                     igMemoryRefMetaField::getStaticMeta, getClassMeta,
                                     "igMemoryRefArrayMetaField", 0x54, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__25igMemoryRefArrayMetaFieldFv);
#endif

igMetaObject* igMemoryRefArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igMemoryRefMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMemoryRefArrayMetaField_k_num;

void igMemoryRefArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igMemoryRefArrayMetaField_k_num};
    static int offsets[] = {0x50};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__25igMemoryRefArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046FA40;

/* Creates the file's igMemoryRefArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00121C60() {
    if (!D_0046FA40) {
        D_0046FA40 = (igMetaField*)func_0015D620(igMemoryRefArrayMetaField::_Meta, func_001523F0());
        if (D_0046FA40) {
            func_0014CFB0(D_00470AE8, D_0046FA40);
            D_0046FA40->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046FA40);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00121C60);
#endif

void* igMemoryPoolInfoList::instantiateVtable() {
    igMemoryPoolInfoList* object = new (NULL) igMemoryPoolInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryPoolInfoList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryPoolInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMemoryPoolInfo::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMemoryPoolInfoList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20igMemoryPoolInfoListFv);
#endif

igMetaObject* igMemoryPoolInfoList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMemoryPoolInfo* igMemoryPoolInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryPoolInfo*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__16igMemoryPoolInfoFv);

void igMemoryPoolInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryPoolInfo::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igMemoryPoolInfo", 0x50, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igMemoryPoolInfoFv);
#endif

igMetaObject* igMemoryPoolInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMemoryPoolInfo_k_handleName;
igMetaField* igMemoryPoolInfo_k_aliasedTo;
igMetaField* igMemoryPoolInfo_k_size;
igMetaField* igMemoryPoolInfo_k_maxSize;
igMetaField* igMemoryPoolInfo_k_address;
igMetaField* igMemoryPoolInfo_k_class;
igMetaField* igMemoryPoolInfo_k_arenaType;
igMetaField* igMemoryPoolInfo_k_source;
igMetaField* igMemoryPoolInfo_k_scope;
igMetaField* igMemoryPoolInfo_k_debugOptions;
igMetaField* igMemoryPoolInfo_k_releaseOptions;
igMetaField* igMemoryPoolInfo_k_debugChecking;
igMetaField* igMemoryPoolInfo_k_releaseChecking;
igMetaField* igMemoryPoolInfo_k_debugMessages;
igMetaField* igMemoryPoolInfo_k_releaseMessages;

void igMemoryPoolInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_handleName", "_aliasedTo", "_size", "_maxSize", "_address", "_class", "_arenaType", "_source", "_scope", "_debugOptions", "_releaseOptions", "_debugChecking", "_releaseChecking", "_debugMessages", "_releaseMessages"};
    static igMetaField** slots[] = {&igMemoryPoolInfo_k_handleName, &igMemoryPoolInfo_k_aliasedTo, &igMemoryPoolInfo_k_size, &igMemoryPoolInfo_k_maxSize, &igMemoryPoolInfo_k_address, &igMemoryPoolInfo_k_class, &igMemoryPoolInfo_k_arenaType, &igMemoryPoolInfo_k_source, &igMemoryPoolInfo_k_scope, &igMemoryPoolInfo_k_debugOptions, &igMemoryPoolInfo_k_releaseOptions, &igMemoryPoolInfo_k_debugChecking, &igMemoryPoolInfo_k_releaseChecking, &igMemoryPoolInfo_k_debugMessages, &igMemoryPoolInfo_k_releaseMessages};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 15);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igMemoryPoolInfoFv);
#endif

igMemoryPoolContextInfo* igMemoryPoolContextInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryPoolContextInfo*)func_0015D620(_Meta, pool);
}

void* igMemoryPoolContextInfo::instantiateVtable() {
    igMemoryPoolContextInfo* object = new (NULL) igMemoryPoolContextInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryPoolContextInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryPoolContextInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMemoryPoolInfoList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igMemoryPoolContextInfo", 0x18,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__23igMemoryPoolContextInfoFv);
#endif

igMetaObject* igMemoryPoolContextInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__23igMemoryPoolContextInfoFv);

igMemoryPool::igMemoryPool() {
}

void igMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryPool::arkRegister() {
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMemoryPool", 0x8, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igMemoryPoolFv);
#endif

igMetaObject* igMemoryPool::getClassMeta() {
    return _Meta;
}

void igMemoryPool::arkRegisterFields() {
    _Meta->_abstractProxy = igArenaMemoryPool::getClassMeta;
}

igMetaObject* igArenaMemoryPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateFromPool__12igMemoryFileFP12igMemoryPool);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__12igMemoryFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00122840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", registerClass__12igMemoryFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igMemoryFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getClassMeta__12igMemoryFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getStaticMeta__6igFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__12igMemoryFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getClassMeta__6igFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00122B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00122B80);

igMemoryFileEntryList* igMemoryFileEntryList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryFileEntryList*)func_0015D620(_Meta, pool);
}

void* igMemoryFileEntryList::instantiateVtable() {
    igMemoryFileEntryList* object = new (NULL) igMemoryFileEntryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryFileEntryList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryFileEntryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMemoryFileEntry::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMemoryFileEntryList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__21igMemoryFileEntryListFv);
#endif

igMetaObject* igMemoryFileEntryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMemoryFileEntry* igMemoryFileEntry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryFileEntry*)func_0015D620(_Meta, pool);
}

void* igMemoryFileEntry::instantiateVtable() {
    igMemoryFileEntry* object = new (NULL) igMemoryFileEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryFileEntry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryFileEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igMemoryFileEntry", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igMemoryFileEntryFv);
#endif

igMetaObject* igMemoryFileEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMemoryFileEntry_k_buffer;
igMetaField* igMemoryFileEntry_k_size;

void igMemoryFileEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_00117A90};
    static const char* names[] = {"_buffer", "_size"};
    static igMetaField** slots[] = {&igMemoryFileEntry_k_buffer, &igMemoryFileEntry_k_size};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igMemoryFileEntryFv);
#endif

igMemoryDirEntry* igMemoryDirEntry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryDirEntry*)func_0015D620(_Meta, pool);
}

void* igMemoryDirEntry::instantiateVtable() {
    igMemoryDirEntry* object = new (NULL) igMemoryDirEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryDirEntry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryDirEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta, "igMemoryDirEntry",
                                     0x34, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igMemoryDirEntryFv);
#endif

igMetaObject* igMemoryDirEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igMemoryDirEntryFv);

igMemoryDictionary* igMemoryDictionary::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryDictionary*)func_0015D620(_Meta, pool);
}

void* igMemoryDictionary::instantiateVtable() {
    igMemoryDictionary* object = new (NULL) igMemoryDictionary;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryDictionary::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryDictionary::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntListNoClean::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMemoryDictionary", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__18igMemoryDictionaryFv);
#endif

igMetaObject* igMemoryDictionary::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igMemoryDictionaryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__11igMediaFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001237F0);

void igMediaFile::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMediaFile::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMedia::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFile::arkRegister, igFile::getStaticMeta,
                                     getClassMeta, "igMediaFile", 0x44, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igMediaFileFv);
#endif

igMetaObject* igMediaFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igMediaFileFv);

igMediaList* igMediaList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMediaList*)func_0015D620(_Meta, pool);
}

void* igMediaList::instantiateVtable() {
    igMediaList* object = new (NULL) igMediaList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMediaList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMediaList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMedia::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMediaList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igMediaListFv);
#endif

igMetaObject* igMediaList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igMedia::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMedia::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMedia", 0x8, NULL, NULL, arkRegisterFields, func_00123E70,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__7igMediaFv);
#endif

igMetaObject* igMedia::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igMedia::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2Media::getClassMeta;
    func_0015E080(func_00123E80);
}

igMetaObject* igPsx2Media::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00123E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00123E80);

igLongTimer* igLongTimer::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLongTimer*)func_0015D620(_Meta, pool);
}

void igLongTimer::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLongTimer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igTimer::arkRegister, igTimer::getStaticMeta,
                                     getClassMeta, "igLongTimer", 0x28, NULL, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igLongTimerFv);
#endif

igMetaObject* igTimer::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igLongTimer_k_startTime;
igMetaField* igLongTimer_k_additionalTime;
igMetaField* igLongTimer_k_resetTime;
igMetaField* igLongTimer_k_isStopped;

void igLongTimer::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_startTime", "_additionalTime", "_resetTime", "_isStopped"};
    static igMetaField** slots[] = {&igLongTimer_k_startTime, &igLongTimer_k_additionalTime, &igLongTimer_k_resetTime, &igLongTimer_k_isStopped};
    static int offsets[] = {0x8, 0x10, 0x18, 0x20};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 4);
    func_001375E0(func_0015DB30(meta, first + 3), true);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2LongTimer::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igLongTimerFv);
#endif

igMetaObject* igPsx2LongTimer::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igLongMetaField* igLongMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLongMetaField*)func_0015D620(_Meta, pool);
}

void* igLongMetaField::instantiateVtable() {
    igLongMetaField* object = new (NULL) igLongMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLongMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLongMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001242F0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igLongMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igLongMetaFieldFv);
#endif

igMetaObject* igLongMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046FC30;

/* Creates the file's igLongMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001242F0() {
    if (!D_0046FC30) {
        D_0046FC30 = (igMetaField*)func_0015D620(igLongMetaField::_Meta, func_001523F0());
        if (D_0046FC30) {
            func_0014CFB0(D_00470AE8, D_0046FC30);
            D_0046FC30->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046FC30);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001242F0);
#endif

void* igLongArrayMetaField::instantiateVtable() {
    igLongArrayMetaField* object = new (NULL) igLongArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLongArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLongArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00124640, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igLongMetaField::arkRegister,
                                     igLongMetaField::getStaticMeta, getClassMeta,
                                     "igLongArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20igLongArrayMetaFieldFv);
#endif

igMetaObject* igLongArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igLongMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igLongArrayMetaField_k_num;

void igLongArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igLongArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20igLongArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046FC40;

/* Creates the file's igLongArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00124640() {
    if (!D_0046FC40) {
        D_0046FC40 = (igMetaField*)func_0015D620(igLongArrayMetaField::_Meta, func_001523F0());
        if (D_0046FC40) {
            func_0014CFB0(D_00470AE8, D_0046FC40);
            D_0046FC40->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046FC40);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00124640);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__15igLocationTableFv);

void igLocationTable::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLocationTable::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntListNoClean::registerClass, igIntListNoClean::registerClass, igStringTable::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igLocationTable", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igLocationTableFv);
#endif

igMetaObject* igLocationTable::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igLocationTableFv);

void igLibraryLoader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLibraryLoader::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igLibraryLoader", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igLibraryLoaderFv);
#endif

igMetaObject* igLibraryLoader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igLibraryList::instantiateVtable() {
    igLibraryList* object = new (NULL) igLibraryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLibraryList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLibraryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLibrary::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igLibraryList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__13igLibraryListFv);
#endif

igMetaObject* igLibraryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igLibrary::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLibrary::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igLibrary", 0xC, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__9igLibraryFv);
#endif

igMetaObject* igLibrary::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igLibrary_k_registerFunction;

void igLibrary::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011D500};
    static const char* names[] = {"_registerFunction"};
    static igMetaField** slots[] = {&igLibrary_k_registerFunction};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igLibraryFv);
#endif

/* The factory of __internalObjectList: through its meta object once that is registered, else directly. */
extern "C" igObject* func_00124F30(igMemoryPool* pool) {
    if (__internalObjectList::_Meta && __internalObjectList::_Meta->isRegistered()) {
        return func_0015D620(__internalObjectList::_Meta, pool);
    } else {
        return func_00124FD0(pool);
    }
}

__internalObjectList::__internalObjectList() {
}

/* A __internalObjectList before its meta object is registered: placed, then given its vtable by the two-argument constructor. */
extern "C" igObject* func_00124FD0(igMemoryPool* pool) {
    __internalObjectList* object;

    if (__internalObjectList::_Meta && __internalObjectList::_Meta->isRegistered()) {
        object = new (__internalObjectList::_Meta->_runTimeSize, pool) __internalObjectList;
        func_0015EF40(object, __internalObjectList::_Meta);
    } else {
        object = new (0, pool) __internalObjectList(__internalObjectList::_Meta, 1);
    }
    return object;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__20__internalObjectListFv);

void __internalObjectList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef __internalObjectList::arkRegister() {
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "__internalObjectList", 0x10, instantiateVtable,
                                     func_00124FD0, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20__internalObjectListFv);
#endif

igMetaObject* __internalObjectList::getClassMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20__internalObjectListFv);

/* The factory of igIntMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_001252B0(igMemoryPool* pool) {
    if (igIntMetaField::_Meta && igIntMetaField::_Meta->isRegistered()) {
        return func_0015D620(igIntMetaField::_Meta, pool);
    } else {
        return func_00125350(pool);
    }
}

igIntMetaField::igIntMetaField() {
}

/* A igIntMetaField before its meta object is registered: placed, then given its vtable by func_0016E300. */
extern "C" igObject* func_00125350(igMemoryPool* pool) {
    igIntMetaField* object;

    if (igIntMetaField::_Meta && igIntMetaField::_Meta->isRegistered()) {
        object = new (igIntMetaField::_Meta->_runTimeSize, pool) igIntMetaField;
        func_0015EF40(object, igIntMetaField::_Meta);
    } else {
        object = new (0, pool) igIntMetaField(igIntMetaField::_Meta, 1);
    }
    return object;
}

void* igIntMetaField::instantiateVtable() {
    igIntMetaField* object = new (NULL) igIntMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001254C0);

#ifdef NON_MATCHING
igObjectRef igIntMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001255C0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igIntMetaField",
                                     0x34, instantiateVtable, func_00125350, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__14igIntMetaFieldFv);
#endif

igMetaObject* igIntMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046FCC8;

/* Creates the file's igIntMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001255C0() {
    if (!D_0046FCC8) {
        D_0046FCC8 = (igMetaField*)func_0015D620(igIntMetaField::_Meta, func_001523F0());
        if (D_0046FCC8) {
            func_0014CFB0(D_00470AE8, D_0046FCC8);
            D_0046FCC8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046FCC8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001255C0);
#endif

igIntArrayMetaField* igIntArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igIntArrayMetaField::instantiateVtable() {
    igIntArrayMetaField* object = new (NULL) igIntArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIntArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00125940, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igIntMetaField::arkRegister,
                                     igIntMetaField::getStaticMeta, getClassMeta,
                                     "igIntArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__19igIntArrayMetaFieldFv);
#endif

igMetaObject* igIntArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igIntMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igIntArrayMetaField_k_num;

void igIntArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igIntArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__19igIntArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046FCD8;

/* Creates the file's igIntArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00125940() {
    if (!D_0046FCD8) {
        D_0046FCD8 = (igMetaField*)func_0015D620(igIntArrayMetaField::_Meta, func_001523F0());
        if (D_0046FCD8) {
            func_0014CFB0(D_00470AE8, D_0046FCD8);
            D_0046FCD8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046FCD8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00125940);
#endif

void* igInfoList::instantiateVtable() {
    igInfoList* object = new (NULL) igInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igInfoList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igInfo::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igInfoList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igInfoListFv);
#endif

igMetaObject* igInfoList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igInfo::instantiateVtable() {
    igInfo* object = new (NULL) igInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDirectory::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igInfo", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__6igInfoFv);
#endif

igMetaObject* igInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__6igInfoFv);

igIGBFile* igIGBFile::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIGBFile*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__9igIGBFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00126050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00126220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001262A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001262B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001262C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001262D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001262E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001262F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00126300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00126310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00126320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001263A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00126420);

void igIGBFile::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIGBFile::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFile::registerClass, igMetaFieldList::registerClass, igMetaObjectList::registerClass, igIntList::registerClass, igObjectList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirectory::arkRegister,
                                     igDirectory::getStaticMeta, getClassMeta, "igIGBFile", 0x120,
                                     instantiateVtable, NULL, arkRegisterFields, func_00126CE0,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__9igIGBFileFv);
#endif

igMetaObject* igIGBFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDirectory::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igIGBFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00126CE0);

igFolder* igFolder::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFolder*)func_0015D620(_Meta, pool);
}

void* igFolder::instantiateVtable() {
    igFolder* object = new (NULL) igFolder;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFolder::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFolder::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igFolder", 0xC, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__8igFolderFv);
#endif

igMetaObject* igFolder::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igFolder_k_folderName;

void igFolder::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_folderName"};
    static igMetaField** slots[] = {&igFolder_k_folderName};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2Folder::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__8igFolderFv);
#endif

igMetaObject* igPsx2Folder::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00127010);

void* igFloatMetaField::instantiateVtable() {
    igFloatMetaField* object = new (NULL) igFloatMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFloatMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFloatMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00127250, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igFloatMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igFloatMetaFieldFv);
#endif

igMetaObject* igFloatMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_0046FF28;

/* Creates the file's igFloatMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00127250() {
    if (!D_0046FF28) {
        D_0046FF28 = (igMetaField*)func_0015D620(igFloatMetaField::_Meta, func_001523F0());
        if (D_0046FF28) {
            func_0014CFB0(D_00470AE8, D_0046FF28);
            D_0046FF28->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046FF28);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00127250);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001272E0);

void* igFloatArrayMetaField::instantiateVtable() {
    igFloatArrayMetaField* object = new (NULL) igFloatArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFloatArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFloatArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001275E0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFloatMetaField::arkRegister,
                                     igFloatMetaField::getStaticMeta, getClassMeta,
                                     "igFloatArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__21igFloatArrayMetaFieldFv);
#endif

igMetaObject* igFloatArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igFloatMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igFloatArrayMetaField_k_num;

void igFloatArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igFloatArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__21igFloatArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_0046FF38;

/* Creates the file's igFloatArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001275E0() {
    if (!D_0046FF38) {
        D_0046FF38 = (igMetaField*)func_0015D620(igFloatArrayMetaField::_Meta, func_001523F0());
        if (D_0046FF38) {
            func_0014CFB0(D_00470AE8, D_0046FF38);
            D_0046FF38->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_0046FF38);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001275E0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00127670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001276D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateFromPool__6igFileFP12igMemoryPool);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", registerClass__6igFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__6igFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__6igFileFv);

igMetaObject* igPsx2File::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igExternalInfoEntry* igExternalInfoEntry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igExternalInfoEntry*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__19igExternalInfoEntryFv);

void igExternalInfoEntry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igExternalInfoEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta,
                                     "igExternalInfoEntry", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__19igExternalInfoEntryFv);
#endif

igMetaObject* igExternalInfoEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__19igExternalInfoEntryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__22igExternalIndexedEntryFv);

void igExternalIndexedEntry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igExternalIndexedEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta,
                                     "igExternalIndexedEntry", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__22igExternalIndexedEntryFv);
#endif

igMetaObject* igExternalIndexedEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__22igExternalIndexedEntryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__18igExternalDirEntryFv);

void igExternalDirEntry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igExternalDirEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta, "igExternalDirEntry",
                                     0x2C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__18igExternalDirEntryFv);
#endif

igMetaObject* igExternalDirEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igExternalDirEntryFv);

igEventTracker* igEventTracker::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igEventTracker*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__14igEventTrackerFv);

void igEventTracker::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igEventTracker::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringTable::registerClass, igCallStackTable::registerClass, igLocationTable::registerClass, igCharListNoClean::registerClass, igIntListNoClean::registerClass, igCallStackTracer::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igEventTracker", 0x252C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__14igEventTrackerFv);
#endif

igMetaObject* igEventTracker::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__14igEventTrackerFv);

igErrorHandler* igErrorHandler::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igErrorHandler*)func_0015D620(_Meta, pool);
}

void* igErrorHandler::instantiateVtable() {
    igErrorHandler* object = new (NULL) igErrorHandler;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igErrorHandler::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igErrorHandler::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igErrorHandler", 0x8, instantiateVtable, NULL,
                                     arkRegisterFields, func_00128E10, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__14igErrorHandlerFv);
#endif

igMetaObject* igErrorHandler::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igErrorHandler::arkRegisterFields() {
    func_0015E080(func_00128E20);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00128E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00128E20);

/* The factory of igEnumMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_00128E30(igMemoryPool* pool) {
    if (igEnumMetaField::_Meta && igEnumMetaField::_Meta->isRegistered()) {
        return func_0015D620(igEnumMetaField::_Meta, pool);
    } else {
        return func_00128ED0(pool);
    }
}

igEnumMetaField::igEnumMetaField() {
}

/* A igEnumMetaField before its meta object is registered: placed, then given its vtable by the two-argument constructor. */
extern "C" igObject* func_00128ED0(igMemoryPool* pool) {
    igEnumMetaField* object;

    if (igEnumMetaField::_Meta && igEnumMetaField::_Meta->isRegistered()) {
        object = new (igEnumMetaField::_Meta->_runTimeSize, pool) igEnumMetaField;
        func_0015EF40(object, igEnumMetaField::_Meta);
    } else {
        object = new (0, pool) igEnumMetaField(igEnumMetaField::_Meta, 1);
    }
    return object;
}

void* igEnumMetaField::instantiateVtable() {
    igEnumMetaField* object = new (NULL) igEnumMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igEnumMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igEnumMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001291D0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igEnumMetaField",
                                     0x38, instantiateVtable, func_00128ED0, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igEnumMetaFieldFv);
#endif

igMetaObject* igEnumMetaField::getClassMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igEnumMetaFieldFv);

#ifdef NON_MATCHING
igMetaField* D_00470140;

/* Creates the file's igEnumMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001291D0() {
    if (!D_00470140) {
        D_00470140 = (igMetaField*)func_0015D620(igEnumMetaField::_Meta, func_001523F0());
        if (D_00470140) {
            func_0014CFB0(D_00470AE8, D_00470140);
            D_00470140->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_00470140);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001291D0);
#endif

igEnumArrayMetaField* igEnumArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igEnumArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igEnumArrayMetaField::instantiateVtable() {
    igEnumArrayMetaField* object = new (NULL) igEnumArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igEnumArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igEnumArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00129550, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igEnumMetaField::arkRegister,
                                     igEnumMetaField::getStaticMeta, getClassMeta,
                                     "igEnumArrayMetaField", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20igEnumArrayMetaFieldFv);
#endif

igMetaObject* igEnumArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igEnumMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igEnumArrayMetaField_k_num;

void igEnumArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igEnumArrayMetaField_k_num};
    static int offsets[] = {0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20igEnumArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_00470158;

/* Creates the file's igEnumArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00129550() {
    if (!D_00470158) {
        D_00470158 = (igMetaField*)func_0015D620(igEnumArrayMetaField::_Meta, func_001523F0());
        if (D_00470158) {
            func_0014CFB0(D_00470AE8, D_00470158);
            D_00470158->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_00470158);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00129550);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001295E0);

igDriverDatabase* igDriverDatabase::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDriverDatabase*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__16igDriverDatabaseFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00129770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001297F0);

void igDriverDatabase::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDriverDatabase::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringObjList::registerClass, igStringRefListList::registerClass, igRegistry::registerClass, igFile::registerClass, igStringObj::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDriverDatabase", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igDriverDatabaseFv);
#endif

igMetaObject* igDriverDatabase::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igDriverDatabaseFv);

igDoubleMetaField* igDoubleMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDoubleMetaField*)func_0015D620(_Meta, pool);
}

void* igDoubleMetaField::instantiateVtable() {
    igDoubleMetaField* object = new (NULL) igDoubleMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDoubleMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDoubleMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00129F30, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igDoubleMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igDoubleMetaFieldFv);
#endif

igMetaObject* igDoubleMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_004701E0;

/* Creates the file's igDoubleMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00129F30() {
    if (!D_004701E0) {
        D_004701E0 = (igMetaField*)func_0015D620(igDoubleMetaField::_Meta, func_001523F0());
        if (D_004701E0) {
            func_0014CFB0(D_00470AE8, D_004701E0);
            D_004701E0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004701E0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00129F30);
#endif

void* igDoubleArrayMetaField::instantiateVtable() {
    igDoubleArrayMetaField* object = new (NULL) igDoubleArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDoubleArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDoubleArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0012A280, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDoubleMetaField::arkRegister,
                                     igDoubleMetaField::getStaticMeta, getClassMeta,
                                     "igDoubleArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__22igDoubleArrayMetaFieldFv);
#endif

igMetaObject* igDoubleArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDoubleMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igDoubleArrayMetaField_k_num;

void igDoubleArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igDoubleArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__22igDoubleArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_004701F0;

/* Creates the file's igDoubleArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0012A280() {
    if (!D_004701F0) {
        D_004701F0 = (igMetaField*)func_0015D620(igDoubleArrayMetaField::_Meta, func_001523F0());
        if (D_004701F0) {
            func_0014CFB0(D_00470AE8, D_004701F0);
            D_004701F0->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004701F0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012A280);
#endif

void* igDirectoryList::instantiateVtable() {
    igDirectoryList* object = new (NULL) igDirectoryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDirectoryList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDirectoryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDirectory::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igDirectoryList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igDirectoryListFv);
#endif

igMetaObject* igDirectoryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igDirectory* igDirectory::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDirectory*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__11igDirectoryFv);

void igDirectory::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDirectory::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDirEntry::registerClass, igDirectoryList::registerClass, igInfoList::registerClass, igResource::registerClass, igShortListList::registerClass, igPointerList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igDirectory", 0x44, instantiateVtable, NULL,
                                     arkRegisterFields, func_0012AA20, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igDirectoryFv);
#endif

igMetaObject* igDirectory::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igDirectoryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012AA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012AA30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012AA90);

igDirEntry* igDirEntry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDirEntry*)func_0015D620(_Meta, pool);
}

void* igDirEntry::instantiateVtable() {
    igDirEntry* object = new (NULL) igDirEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDirEntry::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDirEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igDirEntry",
                                     0x1C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igDirEntryFv);
#endif

igMetaObject* igDirEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igDirEntryFv);

void* igDependencyMetaField::instantiateVtable() {
    igDependencyMetaField* object = new (NULL) igDependencyMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDependencyMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDependencyMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0012B0C0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCompoundMetaField::arkRegister,
                                     igCompoundMetaField::getStaticMeta, getClassMeta,
                                     "igDependencyMetaField", 0x38, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__21igDependencyMetaFieldFv);
#endif

igMetaObject* igDependencyMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igCompoundMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_004702C8;

/* Creates the file's igDependencyMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0012B0C0() {
    if (!D_004702C8) {
        D_004702C8 = (igMetaField*)func_0015D620(igDependencyMetaField::_Meta, func_001523F0());
        if (D_004702C8) {
            func_0014CFB0(D_00470AE8, D_004702C8);
            D_004702C8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004702C8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012B0C0);
#endif

unsigned short igDependencyMetaField::vfunc5C() {
    return 8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012B160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012B170);

igDataList* igDataList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataList*)func_0015D620(_Meta, pool);
}

void* igDataList::instantiateVtable() {
    igDataList* object = new (NULL) igDataList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDataList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataList", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igDataListFv);
#endif

igMetaObject* igDataList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igDataListFv);

void* igStringRefListList::instantiateVtable() {
    igStringRefListList* object = new (NULL) igStringRefListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringRefListList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringRefListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringRefList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igStringRefListList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__19igStringRefListListFv);
#endif

igMetaObject* igStringRefListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igIntListList::instantiateVtable() {
    igIntListList* object = new (NULL) igIntListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntListList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIntListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igIntList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igIntListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__13igIntListListFv);
#endif

igMetaObject* igIntListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaFieldList* igMetaFieldList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMetaFieldList*)func_0015D620(_Meta, pool);
}

void* igMetaFieldList::instantiateVtable() {
    igMetaFieldList* object = new (NULL) igMetaFieldList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMetaFieldList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMetaFieldList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMetaFieldList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igMetaFieldListFv);
#endif

igMetaObject* igMetaFieldList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObjectList* igMetaObjectList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMetaObjectList*)func_0015D620(_Meta, pool);
}

void* igMetaObjectList::instantiateVtable() {
    igMetaObjectList* object = new (NULL) igMetaObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMetaObjectList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMetaObjectList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMetaObjectList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igMetaObjectListFv);
#endif

igMetaObject* igMetaObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igPointerList* igPointerList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPointerList*)func_0015D620(_Meta, pool);
}

void* igPointerList::instantiateVtable() {
    igPointerList* object = new (NULL) igPointerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPointerList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPointerList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igPointerList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__13igPointerListFv);
#endif

igMetaObject* igPointerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igPointerList_k_data;

void igPointerList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F6F8) {
        igRawRefMetaField::registerClass();
    }
    field->_memType = D_0046F6F8;
    field->_memSize = 0;
    field->_externalEnumStorage = &igPointerList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__13igPointerListFv);
#endif

void* igDoubleList::instantiateVtable() {
    igDoubleList* object = new (NULL) igDoubleList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDoubleList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDoubleList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igDoubleList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igDoubleListFv);
#endif

igMetaObject* igDoubleList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igDoubleList_k_data;

void igDoubleList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_004701E0) {
        igDoubleMetaField::registerClass();
    }
    field->_memType = D_004701E0;
    field->_memSize = 0;
    field->_externalEnumStorage = &igDoubleList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__12igDoubleListFv);
#endif

igFloatList* igFloatList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFloatList*)func_0015D620(_Meta, pool);
}

void* igFloatList::instantiateVtable() {
    igFloatList* object = new (NULL) igFloatList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFloatList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFloatList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igFloatList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igFloatListFv);
#endif

igMetaObject* igFloatList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igFloatList_k_data;

void igFloatList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    field->_memType = D_0046FF28;
    field->_memSize = 0;
    field->_externalEnumStorage = &igFloatList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igFloatListFv);
#endif

igUnsignedCharList* igUnsignedCharList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedCharList*)func_0015D620(_Meta, pool);
}

void* igUnsignedCharList::instantiateVtable() {
    igUnsignedCharList* object = new (NULL) igUnsignedCharList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedCharList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedCharList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igUnsignedCharList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__18igUnsignedCharListFv);
#endif

igMetaObject* igUnsignedCharList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igUnsignedCharList_k_data;

void igUnsignedCharList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    field->_memType = D_0046F3F0;
    field->_memSize = 0;
    field->_externalEnumStorage = &igUnsignedCharList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igUnsignedCharListFv);
#endif

igShortListList* igShortListList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShortListList*)func_0015D620(_Meta, pool);
}

void* igShortListList::instantiateVtable() {
    igShortListList* object = new (NULL) igShortListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShortListList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShortListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShortList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igShortListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igShortListListFv);
#endif

igMetaObject* igShortListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igShortList* igShortList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShortList*)func_0015D620(_Meta, pool);
}

void* igShortList::instantiateVtable() {
    igShortList* object = new (NULL) igShortList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShortList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShortList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igShortList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igShortListFv);
#endif

igMetaObject* igShortList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igShortList_k_data;

void igShortList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F5C8) {
        igShortMetaField::registerClass();
    }
    field->_memType = D_0046F5C8;
    field->_memSize = 0;
    field->_externalEnumStorage = &igShortList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igShortListFv);
#endif

igUnsignedShortList* igUnsignedShortList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedShortList*)func_0015D620(_Meta, pool);
}

void* igUnsignedShortList::instantiateVtable() {
    igUnsignedShortList* object = new (NULL) igUnsignedShortList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedShortList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedShortList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igUnsignedShortList", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__19igUnsignedShortListFv);
#endif

igMetaObject* igUnsignedShortList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igUnsignedShortList_k_data;

void igUnsignedShortList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F378) {
        igUnsignedShortMetaField::registerClass();
    }
    field->_memType = D_0046F378;
    field->_memSize = 0;
    field->_externalEnumStorage = &igUnsignedShortList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__19igUnsignedShortListFv);
#endif

igUnsignedIntListNoClean* igUnsignedIntListNoClean::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedIntListNoClean*)func_0015D620(_Meta, pool);
}

void* igUnsignedIntListNoClean::instantiateVtable() {
    igUnsignedIntListNoClean* object = new (NULL) igUnsignedIntListNoClean;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedIntListNoClean::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedIntListNoClean::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedIntList::arkRegister,
                                     igUnsignedIntList::getStaticMeta, getClassMeta,
                                     "igUnsignedIntListNoClean", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__24igUnsignedIntListNoCleanFv);
#endif

igMetaObject* igUnsignedIntListNoClean::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedIntList::getStaticMeta() {
    return _Meta;
}

igUnsignedIntList* igUnsignedIntList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedIntList*)func_0015D620(_Meta, pool);
}

void* igUnsignedIntList::instantiateVtable() {
    igUnsignedIntList* object = new (NULL) igUnsignedIntList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedIntList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUnsignedIntList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igUnsignedIntList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igUnsignedIntListFv);
#endif

igMetaObject* igUnsignedIntList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igUnsignedIntList_k_data;

void igUnsignedIntList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F3C8) {
        igUnsignedIntMetaField::registerClass();
    }
    field->_memType = D_0046F3C8;
    field->_memSize = 0;
    field->_externalEnumStorage = &igUnsignedIntList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igUnsignedIntListFv);
#endif

void* igLongList::instantiateVtable() {
    igLongList* object = new (NULL) igLongList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLongList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLongList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igLongList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igLongListFv);
#endif

igMetaObject* igLongList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igLongList_k_data;

void igLongList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046FC30) {
        igLongMetaField::registerClass();
    }
    field->_memType = D_0046FC30;
    field->_memSize = 0;
    field->_externalEnumStorage = &igLongList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igLongListFv);
#endif

igIntListNoClean* igIntListNoClean::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntListNoClean*)func_0015D620(_Meta, pool);
}

void* igIntListNoClean::instantiateVtable() {
    igIntListNoClean* object = new (NULL) igIntListNoClean;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntListNoClean::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIntListNoClean::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igIntList::arkRegister,
                                     igIntList::getStaticMeta, getClassMeta, "igIntListNoClean",
                                     0x14, instantiateVtable, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igIntListNoCleanFv);
#endif

igMetaObject* igIntListNoClean::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igIntList::getStaticMeta() {
    return _Meta;
}

igIntList* igIntList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntList*)func_0015D620(_Meta, pool);
}

void* igIntList::instantiateVtable() {
    igIntList* object = new (NULL) igIntList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIntList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igIntList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__9igIntListFv);
#endif

igMetaObject* igIntList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igIntListFv);

void* igCharListNoClean::instantiateVtable() {
    igCharListNoClean* object = new (NULL) igCharListNoClean;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCharListNoClean::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCharListNoClean::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCharList::arkRegister,
                                     igCharList::getStaticMeta, getClassMeta, "igCharListNoClean",
                                     0x14, instantiateVtable, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igCharListNoCleanFv);
#endif

igMetaObject* igCharListNoClean::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igCharList::getStaticMeta() {
    return _Meta;
}

igCharList* igCharList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCharList*)func_0015D620(_Meta, pool);
}

void* igCharList::instantiateVtable() {
    igCharList* object = new (NULL) igCharList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCharList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCharList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igCharList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igCharListFv);
#endif

igMetaObject* igCharList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCharList_k_data;

void igCharList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    int index = meta->_metaFields->indexOf(field);

    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field->_memSize = 0;
    field->_externalEnumStorage = &igCharList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igCharListFv);
#endif

void* igContextExtList::instantiateVtable() {
    igContextExtList* object = new (NULL) igContextExtList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igContextExtList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContextExtList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igContextExt::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igContextExtList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igContextExtListFv);
#endif

igMetaObject* igContextExtList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igContextExtInfoList* igContextExtInfoList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContextExtInfoList*)func_0015D620(_Meta, pool);
}

void* igContextExtInfoList::instantiateVtable() {
    igContextExtInfoList* object = new (NULL) igContextExtInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igContextExtInfoList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContextExtInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igContextExtInfo::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igContextExtInfoList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20igContextExtInfoListFv);
#endif

igMetaObject* igContextExtInfoList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igContextExtInfo* igContextExtInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContextExtInfo*)func_0015D620(_Meta, pool);
}

void* igContextExtInfo::instantiateVtable() {
    igContextExtInfo* object = new (NULL) igContextExtInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igContextExtInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContextExtInfo::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igContextExtInfo", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igContextExtInfoFv);
#endif

igMetaObject* igContextExtInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igContextExtInfoFv);

void igContextExt::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContextExt::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igContext::arkRegister,
                                     igContext::getStaticMeta, getClassMeta, "igContextExt", 0x14,
                                     NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igContextExtFv);
#endif

igMetaObject* igContextExt::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igContext::getStaticMeta() {
    return _Meta;
}

igContextList* igContextList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igContextList*)func_0015D620(_Meta, pool);
}

void* igContextList::instantiateVtable() {
    igContextList* object = new (NULL) igContextList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igContextList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContextList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igContext::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igContextList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__13igContextListFv);
#endif

igMetaObject* igContextList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igContext::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igContext::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igContextExtInfoList::registerClass, igContextExtList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igContext", 0x14, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__9igContextFv);
#endif

igMetaObject* igContext::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igContextFv);

void igCompoundMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCompoundMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMetaFieldList::registerClass, func_0012F170, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igCompoundMetaField", 0x38, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__19igCompoundMetaFieldFv);
#endif

igMetaObject* igCompoundMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__19igCompoundMetaFieldFv);

#ifdef NON_MATCHING
igMetaField* D_00470438;

/* Creates the file's igCompoundMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0012F170() {
    if (!D_00470438) {
        D_00470438 = (igMetaField*)func_0015D620(igCompoundMetaField::_Meta, func_001523F0());
        if (D_00470438) {
            func_0014CFB0(D_00470AE8, D_00470438);
            D_00470438->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_00470438);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012F170);
#endif

unsigned short igCompoundMetaField::vfunc5C() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012F210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012F220);

/* The factory of igCharMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_0012F230(igMemoryPool* pool) {
    if (igCharMetaField::_Meta && igCharMetaField::_Meta->isRegistered()) {
        return func_0015D620(igCharMetaField::_Meta, pool);
    } else {
        return func_0012F2D0(pool);
    }
}

igCharMetaField::igCharMetaField() {
}

/* A igCharMetaField before its meta object is registered: placed, then given its vtable by func_0016E300. */
extern "C" igObject* func_0012F2D0(igMemoryPool* pool) {
    igCharMetaField* object;

    if (igCharMetaField::_Meta && igCharMetaField::_Meta->isRegistered()) {
        object = new (igCharMetaField::_Meta->_runTimeSize, pool) igCharMetaField;
        func_0015EF40(object, igCharMetaField::_Meta);
    } else {
        object = new (0, pool) igCharMetaField(igCharMetaField::_Meta, 1);
    }
    return object;
}

void* igCharMetaField::instantiateVtable() {
    igCharMetaField* object = new (NULL) igCharMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCharMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCharMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0012F540, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igCharMetaField",
                                     0x34, instantiateVtable, func_0012F2D0, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igCharMetaFieldFv);
#endif

igMetaObject* igCharMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_00470450;

/* Creates the file's igCharMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0012F540() {
    if (!D_00470450) {
        D_00470450 = (igMetaField*)func_0015D620(igCharMetaField::_Meta, func_001523F0());
        if (D_00470450) {
            func_0014CFB0(D_00470AE8, D_00470450);
            D_00470450->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_00470450);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012F540);
#endif

igCharArrayMetaField* igCharArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCharArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igCharArrayMetaField::instantiateVtable() {
    igCharArrayMetaField* object = new (NULL) igCharArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCharArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCharArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0012F8C0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCharMetaField::arkRegister,
                                     igCharMetaField::getStaticMeta, getClassMeta,
                                     "igCharArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20igCharArrayMetaFieldFv);
#endif

igMetaObject* igCharArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igCharMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCharArrayMetaField_k_num;

void igCharArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igCharArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20igCharArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_00470460;

/* Creates the file's igCharArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_0012F8C0() {
    if (!D_00470460) {
        D_00470460 = (igMetaField*)func_0015D620(igCharArrayMetaField::_Meta, func_001523F0());
        if (D_00470460) {
            func_0014CFB0(D_00470AE8, D_00470460);
            D_00470460->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_00470460);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012F8C0);
#endif

void* igCallStackTracer::instantiateVtable() {
    igCallStackTracer* object = new (NULL) igCallStackTracer;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCallStackTracer::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCallStackTracer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedIntListNoClean::arkRegister,
                                     igUnsignedIntListNoClean::getStaticMeta, getClassMeta,
                                     "igCallStackTracer", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igCallStackTracerFv);
#endif

igMetaObject* igCallStackTracer::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedIntListNoClean::getStaticMeta() {
    return _Meta;
}

void igCallStackTracer::arkRegisterFields() {
    _Meta->_abstractProxy = igPsx2CallStackTracer::getClassMeta;
}

igMetaObject* igPsx2CallStackTracer::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igCallStackTable::instantiateVtable() {
    igCallStackTable* object = new (NULL) igCallStackTable;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCallStackTable::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCallStackTable::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntListNoClean::registerClass, igIntListNoClean::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igCallStackTable", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__16igCallStackTableFv);
#endif

igMetaObject* igCallStackTable::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igCallStackTableFv);

/* The factory of igBoolMetaField: through its meta object once that is registered, else directly. */
extern "C" igObject* func_0012FF10(igMemoryPool* pool) {
    if (igBoolMetaField::_Meta && igBoolMetaField::_Meta->isRegistered()) {
        return func_0015D620(igBoolMetaField::_Meta, pool);
    } else {
        return func_0012FFB0(pool);
    }
}

igBoolMetaField::igBoolMetaField() {
}

/* A igBoolMetaField before its meta object is registered: placed, then given its vtable by func_0016E300. */
extern "C" igObject* func_0012FFB0(igMemoryPool* pool) {
    igBoolMetaField* object;

    if (igBoolMetaField::_Meta && igBoolMetaField::_Meta->isRegistered()) {
        object = new (igBoolMetaField::_Meta->_runTimeSize, pool) igBoolMetaField;
        func_0015EF40(object, igBoolMetaField::_Meta);
    } else {
        object = new (0, pool) igBoolMetaField(igBoolMetaField::_Meta, 1);
    }
    return object;
}

void* igBoolMetaField::instantiateVtable() {
    igBoolMetaField* object = new (NULL) igBoolMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBoolMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBoolMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00130220, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igBoolMetaField",
                                     0x34, instantiateVtable, func_0012FFB0, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igBoolMetaFieldFv);
#endif

igMetaObject* igBoolMetaField::getClassMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_004704A8;

/* Creates the file's igBoolMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00130220() {
    if (!D_004704A8) {
        D_004704A8 = (igMetaField*)func_0015D620(igBoolMetaField::_Meta, func_001523F0());
        if (D_004704A8) {
            func_0014CFB0(D_00470AE8, D_004704A8);
            D_004704A8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004704A8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00130220);
#endif

igBoolArrayMetaField* igBoolArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBoolArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igBoolArrayMetaField::instantiateVtable() {
    igBoolArrayMetaField* object = new (NULL) igBoolArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBoolArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBoolArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001305A0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igBoolMetaField::arkRegister,
                                     igBoolMetaField::getStaticMeta, getClassMeta,
                                     "igBoolArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__20igBoolArrayMetaFieldFv);
#endif

igMetaObject* igBoolArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igBoolMetaField::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igBoolArrayMetaField_k_num;

void igBoolArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igBoolArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20igBoolArrayMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaField* D_004704B8;

/* Creates the file's igBoolArrayMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_001305A0() {
    if (!D_004704B8) {
        D_004704B8 = (igMetaField*)func_0015D620(igBoolArrayMetaField::_Meta, func_001523F0());
        if (D_004704B8) {
            func_0014CFB0(D_00470AE8, D_004704B8);
            D_004704B8->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_004704B8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001305A0);
#endif

igAliasMemoryPool* igAliasMemoryPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAliasMemoryPool*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__17igAliasMemoryPoolFv);

void igAliasMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAliasMemoryPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventTracker::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryPool::arkRegister,
                                     igMemoryPool::getStaticMeta, getClassMeta,
                                     "igAliasMemoryPool", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igAliasMemoryPoolFv);
#endif

igMetaObject* igAliasMemoryPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igMemoryPool::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igAliasMemoryPoolFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00130A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00130AF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00130B50);

igArenaMemoryPool* igArenaMemoryPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igArenaMemoryPool*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__17igArenaMemoryPoolFv);

void igArenaMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igArenaMemoryPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventTracker::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryPool::arkRegister,
                                     igMemoryPool::getStaticMeta, getClassMeta,
                                     "igArenaMemoryPool", 0x90, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igArenaMemoryPoolFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igArenaMemoryPoolFv);

igStackMemoryPool* igStackMemoryPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStackMemoryPool*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__17igStackMemoryPoolFv);

void igStackMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStackMemoryPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventTracker::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryPool::arkRegister,
                                     igMemoryPool::getStaticMeta, getClassMeta,
                                     "igStackMemoryPool", 0x30, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__17igStackMemoryPoolFv);
#endif

igMetaObject* igStackMemoryPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igStackMemoryPoolFv);

void* igProgramFile::instantiateVtable() {
    igProgramFile* object = new (NULL) igProgramFile;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igProgramFile::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igProgramFile::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFile::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igProgramFile", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__13igProgramFileFv);
#endif

igMetaObject* igProgramFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__13igProgramFileFv);

igMetaObject* igElfFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igElfFile* igElfFile::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igElfFile*)func_0015D620(_Meta, pool);
}

void* igElfFile::instantiateVtable() {
    igElfFile* object = new (NULL) igElfFile;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igElfFile::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igElfFile::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igProgramFile::arkRegister,
                                     igProgramFile::getStaticMeta, getClassMeta, "igElfFile", 0x64,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__9igElfFileFv);
#endif

igMetaObject* igProgramFile::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igElfFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00131A60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__18igMallocMemoryPoolFv);

void igMallocMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMallocMemoryPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventTracker::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryPool::arkRegister,
                                     igMemoryPool::getStaticMeta, getClassMeta,
                                     "igMallocMemoryPool", 0x70, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__18igMallocMemoryPoolFv);
#endif

igMetaObject* igMallocMemoryPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igMallocMemoryPoolFv);

void* igMemoryDescriptorMetaField::instantiateVtable() {
    igMemoryDescriptorMetaField* object = new (NULL) igMemoryDescriptorMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryDescriptorMetaField::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMemoryDescriptorMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00132100, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCompoundMetaField::arkRegister,
                                     igCompoundMetaField::getStaticMeta, getClassMeta,
                                     "igMemoryDescriptorMetaField", 0x38, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__27igMemoryDescriptorMetaFieldFv);
#endif

igMetaObject* igMemoryDescriptorMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_00470788;

/* Creates the file's igMemoryDescriptorMetaField instance once and adds it to the meta-field type list. */
extern "C" void func_00132100() {
    if (!D_00470788) {
        D_00470788 = (igMetaField*)func_0015D620(igMemoryDescriptorMetaField::_Meta, func_001523F0());
        if (D_00470788) {
            func_0014CFB0(D_00470AE8, D_00470788);
            D_00470788->_internalIndex = D_00470AE8->_count - 1;
            func_0015C6B0(D_00470788);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00132100);
#endif

unsigned short igMemoryDescriptorMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001321A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001321B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__15igStandardQueueFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00132390);

void igStandardQueue::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStandardQueue::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igQueue::arkRegister, igQueue::getStaticMeta,
                                     getClassMeta, "igStandardQueue", 0x2C, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igStandardQueueFv);
#endif

igMetaObject* igQueue::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igStandardQueueFv);

void* igPsx2ThreadManager::instantiateVtable() {
    igPsx2ThreadManager* object = new (NULL) igPsx2ThreadManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2ThreadManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2ThreadManager::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igThreadManager::arkRegister,
                                     igThreadManager::getStaticMeta, getClassMeta,
                                     "igPsx2ThreadManager", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__19igPsx2ThreadManagerFv);
#endif

igMetaObject* igThreadManager::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__19igPsx2ThreadManagerFv);

void* igPsx2Thread::instantiateVtable() {
    igPsx2Thread* object = new (NULL) igPsx2Thread;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Thread::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2Thread::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igThread::arkRegister, igThread::getStaticMeta,
                                     getClassMeta, "igPsx2Thread", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igPsx2ThreadFv);
#endif

igMetaObject* igThread::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__12igPsx2ThreadFv);

void* igPsx2Semaphore::instantiateVtable() {
    igPsx2Semaphore* object = new (NULL) igPsx2Semaphore;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Semaphore::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2Semaphore::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igSemaphore::arkRegister,
                                     igSemaphore::getStaticMeta, getClassMeta, "igPsx2Semaphore",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igPsx2SemaphoreFv);
#endif

igMetaObject* igSemaphore::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igPsx2SemaphoreFv);

igPsx2Media* igPsx2Media::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2Media*)func_0015D620(_Meta, pool);
}

void* igPsx2Media::instantiateVtable() {
    igPsx2Media* object = new (NULL) igPsx2Media;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Media::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2Media::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2IopRpcConnection::registerClass, igSemaphore::registerClass, igStringObj::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMedia::arkRegister, igMedia::getStaticMeta,
                                     getClassMeta, "igPsx2Media", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__11igPsx2MediaFv);
#endif

igMetaObject* igMedia::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igPsx2MediaFv);

void* igPsx2LongTimer::instantiateVtable() {
    igPsx2LongTimer* object = new (NULL) igPsx2LongTimer;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2LongTimer::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2LongTimer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igLongTimer::arkRegister,
                                     igLongTimer::getStaticMeta, getClassMeta, "igPsx2LongTimer",
                                     0x28, instantiateVtable, NULL, NULL, func_00133540, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__15igPsx2LongTimerFv);
#endif

igMetaObject* igLongTimer::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133540);

void* igPsx2IopRpcConnection::instantiateVtable() {
    igPsx2IopRpcConnection* object = new (NULL) igPsx2IopRpcConnection;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2IopRpcConnection::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2IopRpcConnection::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igPsx2IopRpcConnection", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__22igPsx2IopRpcConnectionFv);
#endif

igMetaObject* igPsx2IopRpcConnection::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igPsx2IopRpcConnection_k_sifData;
igMetaField* igPsx2IopRpcConnection_k_dataMemory;
igMetaField* igPsx2IopRpcConnection_k_sema;

void igPsx2IopRpcConnection::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_sifData", "_dataMemory", "_sema"};
    static igMetaField** slots[] = {&igPsx2IopRpcConnection_k_sifData, &igPsx2IopRpcConnection_k_dataMemory, &igPsx2IopRpcConnection_k_sema};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__22igPsx2IopRpcConnectionFv);
#endif

void* igPsx2Folder::instantiateVtable() {
    igPsx2Folder* object = new (NULL) igPsx2Folder;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Folder::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2Folder::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFolder::arkRegister, igFolder::getStaticMeta,
                                     getClassMeta, "igPsx2Folder", 0xC, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igPsx2FolderFv);
#endif

igMetaObject* igFolder::getStaticMeta() {
    return _Meta;
}

igPsx2File* igPsx2File::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2File*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", instantiateVtable__10igPsx2FileFv);

void igPsx2File::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2File::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFile::arkRegister, igFile::getStaticMeta,
                                     getClassMeta, "igPsx2File", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, func_00133C00, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__10igPsx2FileFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igPsx2FileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133C00);

void* igPsx2CallStackTracer::instantiateVtable() {
    igPsx2CallStackTracer* object = new (NULL) igPsx2CallStackTracer;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2CallStackTracer::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2CallStackTracer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCallStackTracer::arkRegister,
                                     igCallStackTracer::getStaticMeta, getClassMeta,
                                     "igPsx2CallStackTracer", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__21igPsx2CallStackTracerFv);
#endif

igMetaObject* igCallStackTracer::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__21igPsx2CallStackTracerFv);

igMemoryPool* igAliasMemoryPool::vfunc170() {
    return _aliasedMemoryPool;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133DF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133F00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133F30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133F40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133F50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134190);

unsigned short igAliasMemoryPool::vfunc90() {
    return _alignment;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001341C0);

unsigned int igAliasMemoryPool::vfunc98() {
    return _elementSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001341F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134240);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001342A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001342E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001344A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001344E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134520);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134620);

igEventTracker* igAliasMemoryPool::vfunc14C() {
    return _eventTracker;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001347E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134860);

int igAliasMemoryPool::vfunc154() {
    return _poolIndex;
}

void igAliasMemoryPool::vfunc158(int arg) {
    _poolIndex = arg;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001349C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134C70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134C80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134C90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134F50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136FD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00136FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001370E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001371C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001372D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137330);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001373A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001373B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001374E0);

igBoolMetaField::igBoolMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 1;
}

unsigned short igBoolMetaField::vfunc5C() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001375E0);

int igBoolMetaField::vfunc64() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001376A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001377A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001377F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001378D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137A80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137CB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137D30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001380A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001380F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001381C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138320);

void igCallStackTracer::vfunc6C() {
}

void igCallStackTracer::vfunc70() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001389E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138A30);

igCharMetaField::igCharMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 1;
}

unsigned short igCharMetaField::vfunc5C() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138B10);

int igCharMetaField::vfunc64() {
    return 1;
}

unsigned short igCompoundMetaField::vfunc60() {
    return _size;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138BF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138C70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138D70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138DF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00138F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001390A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001391D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001393B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001394F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001396C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001397A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001399E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139AC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139D60);

int igContext::vfunc58() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00139D80);

#ifdef NON_MATCHING
igMetaObject* igContext::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__9igContextFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A0B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A190);

void igContextExt::vfunc6C() {
}

int igContextExt::vfunc68() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A2D0);

int igDataList::vfunc54() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A8E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AC80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013ADA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AE30);

void igDirEntry::vfunc64() {
}

void igDirEntry::vfunc68() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AEA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AEB0);

void igDirEntry::vfunc94() {
}

void igDirEntry::vfunc90() {
}

void igDirEntry::vfunc88() {
}

void igDirEntry::vfunc8C() {
}

void igDirEntry::vfunc7C() {
}

void igDirEntry::vfunc80() {
}

void igDirEntry::vfunc84() {
}

void igDirEntry::vfunc74() {
}

void igDirEntry::vfunc78() {
}

void igDirEntry::vfunc70() {
}

void igDirEntry::vfunc6C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AF70);

void igDirEntry::vfunc54(void* arg) {
    _ref = arg;
}

void igDirEntry::vfunc58() {
}

void igDirEntry::vfunc5C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AFD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B4D0);

#ifdef NON_MATCHING
igMetaObject* igObject::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__8igObjectFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B7C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B8E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BA30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BAF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BBF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BC80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BD80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BF90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C170);

#ifdef NON_MATCHING
igMetaObject* igDirEntry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__10igDirEntryFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C4F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C5A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C660);

unsigned short igDoubleMetaField::vfunc5C() {
    return 8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C700);

int igDoubleMetaField::vfunc64() {
    return 8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C8C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C8F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013CEF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013D210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013D250);

void igContext::vfunc64() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013D410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013D960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013D9E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DA40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DA50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DB20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DC10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DC60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DD80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DD90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DE50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DF00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DF60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DF90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E5B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E7A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E8A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013EA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013ED10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013EED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013EF60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013EFD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F5B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F9F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FA00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FAC0);

igEnumMetaField::igEnumMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 4;
}

unsigned short igEnumMetaField::vfunc5C() {
    return 4;
}

int igEnumMetaField::vfunc64() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FB80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FBE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FC40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FC50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FDF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FE00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FE10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FF20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00140030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001401B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001402A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00140370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00141490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00141FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001422A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001429B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142AF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142C70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00142ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00143050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001431A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001444A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001444F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144A00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144C20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144D60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144F60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001451D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001452E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001453C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001454D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001455F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001459D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145A00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145DC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145F30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001461B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001462A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001463E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146540);

unsigned short igFloatMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001465F0);

int igFloatMetaField::vfunc64() {
    return 16;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001466F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001469A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146B20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146C40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001473B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001475F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147B10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001484C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148BB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148E60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148F10);

#ifdef NON_MATCHING
igMetaObject* igMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00149AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00149B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00149B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00149C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00149F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014A140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014A3B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014A4A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014A860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014A890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014A960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014A9B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014AC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014AD20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B0F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B4C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014BC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014BC40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014BCF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014BD70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C3D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C7B0);

#ifdef NON_MATCHING
igMetaObject* igInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__6igInfoFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C8A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CA00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CA40);

unsigned short igIntMetaField::vfunc5C() {
    return 4;
}

igIntMetaField::igIntMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CB20);

int igIntMetaField::vfunc64() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__20__internalObjectListFP12igMetaObjecti);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CBC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CDB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CE70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CEC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CF40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D0F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D240);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D5A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014D8A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DA40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DB50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DC80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DCF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DD00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DD40);

unsigned short igLongMetaField::vfunc5C() {
    return 8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DDE0);

int igLongMetaField::vfunc64() {
    return 8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DE20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DF40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DF50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014DFC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014E430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014E4F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014E740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014E750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014E7E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014E8F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014E9B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014EAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014EB60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014EE30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014EF10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014EFA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F080);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F3A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F4C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F4F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F6B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F6C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001505C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001506A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001506B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001506C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001507C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001507D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150C40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150C70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150F00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001510D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001513E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151410);

#ifdef NON_MATCHING
igMetaObject* igMemoryDirEntry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igMemoryDirEntryFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001517D0);

void igMemoryDirEntry::vfunc80() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151AD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151B50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151C10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151C80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151DC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151EC0);

int igMemoryFile::vfunc6C() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151FD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151FE0);

int igMemoryFile::vfunc84() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152040);

int igMemoryFile::vfunc8C() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152060);

int igMemoryFile::vfunc94() {
    return _iSeekPosition;
}

int igMemoryFile::vfunc80() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001520F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001521F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001523A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001523F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001524F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001526B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001526C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001526D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001526E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001526F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001527E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001527F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152A50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152B20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152B30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152C00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152D10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001532B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001538D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153B10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153C90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153DB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153DC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001542E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001543F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001545E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001546F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001558C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001558D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155C00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155DF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155E00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001567F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001568F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00156E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00156F00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00156F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001575E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00157810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001585E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001588D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001589D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158B10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158C30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158D30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159130);

#ifdef NON_MATCHING
igMetaObject* igMemoryPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__12igMemoryPoolFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001592A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001593A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001595F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001596C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001596D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001596F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159A80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015A030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015A0F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015A3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015A670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015A980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015A9F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AA70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AAC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015ABB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015ACC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AD70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AD80);

unsigned short igMemoryRefMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AEA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015AFA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B0B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B9F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BB30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BC10);

igMemoryRefMetaField::igMemoryRefMetaField(igMetaObject* meta, int flag) : igRefMetaField(meta, flag) {
    _refCounted = true;
    _memSize = 0;
    _memType = 0;
    _size = 4;
    _resetMethod = 3;
    _releaseOnReset = false;
    _releaseOnCopy = false;
    _alignmentType = -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BD50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BEE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BEF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BF40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015BF90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__11igMetaFieldFP12igMetaObjecti);

int igMetaField::vfunc64() {
    return -1;
}

unsigned short igMetaField::vfunc5C() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C3A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C520);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C5E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C680);

void igMetaField::vfunc6C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C6B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C8C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CA30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CA40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CA50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CA60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CAC0);

void igMetaField::vfunc98() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CD70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CE40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CE80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CEA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CF50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CFF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D080);

int igMetaField::vfuncB8() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D0A0);

void igMetaField::vfuncA0() {
}

void igMetaField::vfunc74() {
}

void igMetaField::vfunc78() {
}

void igMetaField::vfunc7C() {
}

void igMetaField::vfunc80() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D1C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D2C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__12igMetaObjectFP12igMetaObjecti);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D9B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DA50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DA60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DB30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DB50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DBF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DCC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DE80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DEE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DF00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DFD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E080);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E0A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015EC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015ECA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__8igObjectFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015ED30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__8igObjectFP12igMetaObjecti);

#ifdef NON_MATCHING
void igObject::vfunc08() {
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc08__8igObjectFv);
#endif

void igObject::vfunc0C() {
}

void igObject::vfunc10() {
}

void igObject::vfunc20() {
}

void igObject::vfunc24() {
}

void igObject::vfunc14() {
}

bool igObject::vfunc18() {
    return true;
}

bool igObject::vfunc1C() {
    return true;
}

void igObject::vfunc30(bool reset) {
}

void igObject::vfunc28() {
}

void igObject::vfunc2C() {
}

void igObject::vfunc34() {
}

void igObject::vfunc38() {
}

void igObject::vfunc40() {
}

void igObject::vfunc3C() {
}

void igObject::vfunc44() {
}

void igObject::vfunc48() {
}

void igObject::vfunc4C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015EF40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F1D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F2C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __nw__8igObjectFUiiP12igMemoryPool);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __nw__8igObjectFUiP12igMemoryPool);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __dl__8igObjectFPv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F5D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F6C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F8E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015F9B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015FA50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015FAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015FBB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015FD50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001602C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001604D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001605A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160C30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160C80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160D30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160E30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160F60);

#ifdef NON_MATCHING
igMetaObject* igObjectDirEntry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igObjectDirEntryFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001613B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001616F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001617E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001619F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161A50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161BB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001620C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001623F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001625B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001626C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162820);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001628A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162D10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162E60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163100);

unsigned short igObjectRefMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001631A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001632E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001633C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001633F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001636E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001637A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163800);

igObjectRefMetaField::igObjectRefMetaField(igMetaObject* meta, int flag) : igRefMetaField(meta, flag) {
    _refCounted = true;
    _metaObject = 0;
    _size = 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001638B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001639A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163A60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163C10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163F30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164080);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001641A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001642B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001646C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001646F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164AE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164CA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164E50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164F60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165010);

unsigned short igRawRefMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165070);

igRawRefMetaField::igRawRefMetaField(igMetaObject* meta, int flag) : igRefMetaField(meta, flag) {
    _size = 4;
}

int igRefMetaField::vfuncD8(void* value, const char* string) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165100);

unsigned short igRefMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001651A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165250);

#ifdef NON_MATCHING
igMetaObject* igRefMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__14igRefMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001653E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165790);

igRefMetaField::igRefMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _construct = false;
    _destruct = false;
}

int igRefMetaField::vfunc64() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00166020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00166100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001661C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00166360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001664F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001668A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00166960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00166C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00166EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00166FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167080);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001670A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001670B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001671A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001679D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167C40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167CB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167F50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001680E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001681C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001681D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001689F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001691E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001691F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169B10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169BB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169D70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169DC0);

igShortMetaField::igShortMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 2;
}

unsigned short igShortMetaField::vfunc5C() {
    return 2;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169EA0);

int igShortMetaField::vfunc64() {
    return 2;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169F50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A0A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A1B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A1F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A2A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A3E0);

unsigned short igStringMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A4C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A780);

void igStringMetaField::vfuncC8(void* data, int count) {
}

void igStringMetaField::vfuncCC() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016A9B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AA20);

void igStringMetaField::vfunc74() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AAD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AB30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AB90);

igStringMetaField::igStringMetaField(igMetaObject* meta, int flag) : igRefMetaField(meta, flag) {
    _size = 4;
    _destruct = true;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AC40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016ACE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AD40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AD80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AEE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AF10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AF50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B0C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B2D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B5B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B5C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B6E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B7E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B9D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BBA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BC10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BCE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BD00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BD70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BEE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BF50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BFD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BFE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C0D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C2A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C4C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C4E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C8A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C8F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CA40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CB20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CC30);

unsigned short igStructMetaField::vfunc5C() {
    return _size;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CDF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CE00);

int igStructMetaField::vfunc64() {
    return _alignment;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CE90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CEA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CFD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CFF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D5D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D8C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D8E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D9C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DA70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DB50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DC70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DC80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DCD0);

unsigned short igUnsignedCharMetaField::vfunc5C() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DD70);

int igUnsignedCharMetaField::vfunc64() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DDB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DE20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DE30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DE70);

unsigned short igUnsignedIntMetaField::vfunc5C() {
    return 4;
}

igUnsignedIntMetaField::igUnsignedIntMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DF50);

int igUnsignedIntMetaField::vfunc64() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DF90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E050);

unsigned short igUnsignedLongMetaField::vfunc5C() {
    return 8;
}

igUnsignedLongMetaField::igUnsignedLongMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E130);

int igUnsignedLongMetaField::vfunc64() {
    return 8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E1F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E230);

unsigned short igUnsignedShortMetaField::vfunc5C() {
    return 2;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E2D0);

igUnsignedShortMetaField::igUnsignedShortMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 2;
}

int igUnsignedShortMetaField::vfunc64() {
    return 2;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E390);

unsigned short igVirtualCFuncMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E480);

int igVirtualCFuncMetaField::vfunc64() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E4E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E9D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016ED50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016F400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016F880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016FE20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016FEC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00170C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00170EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00170FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001712D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001713F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00171470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00171700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00171760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001717B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00171970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00171D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00173680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00173AF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00173C80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00174180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001742A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00177130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00177EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00178860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017A600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BA70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BAB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BD30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BDE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BE50);

bool igArenaMemoryPool::vfunc7C() {
    return _isActive;
}

void* igArenaMemoryPool::vfunc60() {
    return _rawMemory;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BEB0);

bool igArenaMemoryPool::vfunc5C() {
    return _isAlchemyMemory;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BF50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BF60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C1D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C1E0);

unsigned int igArenaMemoryPool::vfuncA8() {
    return _preSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C270);

unsigned short igArenaMemoryPool::vfunc90() {
    return _alignment;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C2A0);

unsigned int igArenaMemoryPool::vfunc98() {
    return _elementSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C2D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C2F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C3A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C5C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C5E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017CFA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017CFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017D010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017D630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017D870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017DA40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017DA60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017DB40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017DC50);

igEventTracker* igArenaMemoryPool::vfunc14C() {
    return _eventTracker;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017DD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017DDA0);

int igArenaMemoryPool::vfunc154() {
    return _poolIndex;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017DF40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017DF70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017E0D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017E140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017E200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017E320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017E360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017E390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F4E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F550);

void igArenaMemoryPool::vfunc194() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F5B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F5E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F6D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F7A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017F800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017FAC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017FB50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017FB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017FC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017FC60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017FF60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001801E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00180430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001808C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00180900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001809E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00180C70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00180CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00180E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00180EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181080);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001813B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001813D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001813E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181410);

unsigned short igMallocMemoryPool::vfunc90() {
    return _alignment;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181440);

unsigned int igMallocMemoryPool::vfunc98() {
    return _elementSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001814A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001814B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001814C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001814D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001814F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001815A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001815E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00181FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00182000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00182060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00182750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00182830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001837A0);

igEventTracker* igMallocMemoryPool::vfunc14C() {
    return _eventTracker;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001839B0);

int igMallocMemoryPool::vfunc154() {
    return _poolIndex;
}

void igMallocMemoryPool::vfunc158(int arg) {
    _poolIndex = arg;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183B30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183F80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001841A0);

void igProgramFile::vfunc70() {
}

void igProgramFile::vfunc74() {
}

void igProgramFile::vfunc78() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001841E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001842B0);

bool igStackMemoryPool::vfunc7C() {
    return _isActive;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001842F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184330);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184340);

unsigned int igStackMemoryPool::vfunc98() {
    return _elementSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001843B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001843C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001843D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001844C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001845D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001847B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184AD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184CE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184D70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184DB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184ED0);

igEventTracker* igStackMemoryPool::vfunc14C() {
    return _eventTracker;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185080);

int igStackMemoryPool::vfunc154() {
    return _poolIndex;
}

void igStackMemoryPool::vfunc158(int arg) {
    _poolIndex = arg;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001850D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001851B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001851E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001854B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001855D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001855F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001856E0);

unsigned int igStandardQueue::vfunc74() {
    return _capacity;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001857F0);

unsigned int igStandardQueue::vfunc7C() {
    return _maxCapacity;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185AC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185D60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185FD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001865A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001869E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001869F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186A50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186A60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186AD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186BF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186C90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186D30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186DB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001870D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001873A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001876C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187AE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187BC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187C70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187F00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001882B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001884E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001888A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188C40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188D50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001891E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001893F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189560);

int igPsx2LongTimer::vfunc58() {
    return 108;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001895A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001895B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001896C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001897A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189AC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189F30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A0F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A3B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A520);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A5D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A6A0);

int igPsx2Media::vfunc78() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A760);

unsigned int igPsx2Semaphore::vfunc64() {
    return _initCount;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A7B0);

unsigned int igPsx2Semaphore::vfunc6C() {
    return _maxCount;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018A9F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AA60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AB20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AC40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018ACA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018ACD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AD20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018ADF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AF70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B0A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B0D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B5A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B6B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B8B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018B9F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BA30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BA60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BAB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BAD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BB50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BBE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BCA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BD60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BD90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BE10);

#ifdef NON_MATCHING
igMetaObject* igPsx2ThreadManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__19igPsx2ThreadManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2Thread::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__12igPsx2ThreadFv);
#endif

int igPsx2Thread::vfuncA0() {
    return 16;
}

int igPsx2Thread::vfuncA4() {
    return 16;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BEA0);

void* igThread::vfunc80() {
    return _function;
}

void* igThread::vfunc88() {
    return _arg;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BF00);

void* igThread::vfunc90() {
    return _stack;
}

unsigned int igThread::vfunc98() {
    return _stackSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BFE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BFF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C000);

#ifdef NON_MATCHING
igMetaObject* igPsx2Semaphore::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igPsx2SemaphoreFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C030);

#ifdef NON_MATCHING
igMetaObject* igPsx2Media::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igPsx2MediaFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2LongTimer::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igPsx2LongTimerFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C0B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C1A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C240);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C330);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C410);

bool igLongTimer::vfunc88() {
    return _isStopped;
}

#ifdef NON_MATCHING
igMetaObject* igPsx2IopRpcConnection::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igPsx2IopRpcConnectionFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2Folder::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__12igPsx2FolderFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPsx2File::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__10igPsx2FileFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C4F0);

#ifdef NON_MATCHING
igMetaObject* igPsx2CallStackTracer::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__21igPsx2CallStackTracerFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C5A0);

#ifdef NON_MATCHING
igMetaObject* igStandardQueue::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igStandardQueueFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igStackMemoryPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igStackMemoryPoolFv);
#endif

bool igStackMemoryPool::vfunc5C() {
    return _isAlchemyMemory;
}

int igStackMemoryPool::vfunc6C() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C5F0);

int igStackMemoryPool::vfunc138() {
    return 1;
}

#ifdef NON_MATCHING
igMetaObject* igProgramFile::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__13igProgramFileFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMallocMemoryPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__18igMallocMemoryPoolFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C640);

void igMallocMemoryPool::vfunc74() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C6A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C6B0);

int igMallocMemoryPool::vfunc138() {
    return 1;
}

#ifdef NON_MATCHING
igMetaObject* igElfFile::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__9igElfFileFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igArenaMemoryPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igArenaMemoryPoolFv);
#endif

int igArenaMemoryPool::vfunc138() {
    return 1;
}

#ifdef NON_MATCHING
igMetaObject* igVirtualCFuncMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__23igVirtualCFuncMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C710);

#ifdef NON_MATCHING
igMetaObject* igUnsignedShortMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__24igUnsignedShortMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C730);

#ifdef NON_MATCHING
igMetaObject* igUnsignedShortArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__29igUnsignedShortArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C750);

#ifdef NON_MATCHING
igMetaObject* igUnsignedLongMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__23igUnsignedLongMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C770);

#ifdef NON_MATCHING
igMetaObject* igUnsignedLongArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__28igUnsignedLongArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C790);

#ifdef NON_MATCHING
igMetaObject* igUnsignedIntMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igUnsignedIntMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C7B0);

#ifdef NON_MATCHING
igMetaObject* igUnsignedIntArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__27igUnsignedIntArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C7D0);

#ifdef NON_MATCHING
igMetaObject* igUnsignedCharMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__23igUnsignedCharMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C7F0);

#ifdef NON_MATCHING
igMetaObject* igUnsignedCharArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__28igUnsignedCharArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C810);

#ifdef NON_MATCHING
igMetaObject* igThreadManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igThreadManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igThread::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__8igThreadFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C840);

#ifdef NON_MATCHING
igMetaObject* igSymbolTable::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__13igSymbolTableFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igStructMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igStructMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C8A0);

#ifdef NON_MATCHING
igMetaObject* igStringTable::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__13igStringTableFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igStringRefList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igStringRefListFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C8D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C8E0);

#ifdef NON_MATCHING
igMetaObject* igStringMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igStringMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C920);

#ifdef NON_MATCHING
igMetaObject* igStringArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igStringArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C940);

#ifdef NON_MATCHING
igMetaObject* igShortMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igShortMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C960);

#ifdef NON_MATCHING
igMetaObject* igShortArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__21igShortArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C980);

#ifdef NON_MATCHING
igMetaObject* igResource::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__10igResourceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRegistry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__10igRegistryFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C9B0);

#ifdef NON_MATCHING
igMetaObject* igRawRefMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igRawRefMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C9D0);

#ifdef NON_MATCHING
igMetaObject* igRawRefArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igRawRefArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C9F0);

#ifdef NON_MATCHING
igMetaObject* igQueue::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__7igQueueFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPluginHelper::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__14igPluginHelperFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igObjectRefMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igObjectRefMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CA30);

#ifdef NON_MATCHING
igMetaObject* igObjectRefArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__25igObjectRefArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CA50);

#ifdef NON_MATCHING
igMetaObject* igMetaObject::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__12igMetaObjectFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMemoryRefMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igMemoryRefMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CA80);

#ifdef NON_MATCHING
igMetaObject* igMemoryRefArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__25igMemoryRefArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CAA0);

#ifdef NON_MATCHING
igMetaObject* igMemoryPoolInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igMemoryPoolInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMemoryPoolContextInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__23igMemoryPoolContextInfoFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CAD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__12igMemoryFileFv);

#ifdef NON_MATCHING
igMetaObject* igMemoryDictionary::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__18igMemoryDictionaryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMediaFile::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igMediaFileFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLongMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igLongMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CB20);

#ifdef NON_MATCHING
igMetaObject* igLongArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igLongArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CB40);

#ifdef NON_MATCHING
igMetaObject* igLocationTable::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igLocationTableFv);
#endif

#ifdef NON_MATCHING
igMetaObject* __internalObjectList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20__internalObjectListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIntMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__14igIntMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIntArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__19igIntArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CB90);

#ifdef NON_MATCHING
igMetaObject* igIGBFile::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__9igIGBFileFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igFolder::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__8igFolderFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CBC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CBF0);

#ifdef NON_MATCHING
igMetaObject* igFloatMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igFloatMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CC30);

#ifdef NON_MATCHING
igMetaObject* igFloatArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__21igFloatArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CC50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__6igFileFv);

#ifdef NON_MATCHING
igMetaObject* igExternalInfoEntry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__19igExternalInfoEntryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igExternalIndexedEntry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igExternalIndexedEntryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igExternalDirEntry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__18igExternalDirEntryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igEventTracker::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__14igEventTrackerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igEnumMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igEnumMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CCC0);

#ifdef NON_MATCHING
igMetaObject* igEnumArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igEnumArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CCE0);

#ifdef NON_MATCHING
igMetaObject* igDriverDatabase::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igDriverDatabaseFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDoubleMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igDoubleMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CD10);

#ifdef NON_MATCHING
igMetaObject* igDoubleArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igDoubleArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CD30);

#ifdef NON_MATCHING
igMetaObject* igDirectory::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igDirectoryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCharMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igCharMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CD60);

#ifdef NON_MATCHING
igMetaObject* igCharArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igCharArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CD80);

#ifdef NON_MATCHING
igMetaObject* igCallStackTracer::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igCallStackTracerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCallStackTable::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igCallStackTableFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBoolMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igBoolMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CDC0);

#ifdef NON_MATCHING
igMetaObject* igBoolArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igBoolArrayMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CDE0);

#ifdef NON_MATCHING
igMetaObject* igAliasMemoryPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igAliasMemoryPoolFv);
#endif

int igAliasMemoryPool::vfunc138() {
    return 1;
}

#ifdef NON_MATCHING
igMetaObject* igLongTimer::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igLongTimerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTimer::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__7igTimerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMedia::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__7igMediaFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igSemaphore::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igSemaphoreFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CE50);

#ifdef NON_MATCHING
igMetaObject* igMemoryDescriptorMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__27igMemoryDescriptorMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CE70);

#ifdef NON_MATCHING
igMetaObject* igCompoundMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__19igCompoundMetaFieldFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igContextList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__13igContextListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igContextExtInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igContextExtInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igContextExtInfoList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igContextExtInfoListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igContextExtList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igContextExtListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCharListNoClean::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igCharListNoCleanFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CEE0);

#ifdef NON_MATCHING
igMetaObject* igCharList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__10igCharListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIntListNoClean::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igIntListNoCleanFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018CF10);

#ifdef NON_MATCHING
igMetaObject* igIntList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__9igIntListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLongList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__10igLongListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igUnsignedIntListNoClean::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__24igUnsignedIntListNoCleanFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igUnsignedIntList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igUnsignedIntListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igUnsignedShortList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__19igUnsignedShortListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igShortList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igShortListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igShortListList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igShortListListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igUnsignedCharList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__18igUnsignedCharListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igFloatList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igFloatListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDoubleList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__12igDoubleListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPointerList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__13igPointerListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMetaObjectList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igMetaObjectListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMetaFieldList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igMetaFieldListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIntListList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__13igIntListListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igStringRefListList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__19igStringRefListListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDependencyMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__21igDependencyMetaFieldFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D020);

#ifdef NON_MATCHING
igMetaObject* igDirectoryList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igDirectoryListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igErrorHandler::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__14igErrorHandlerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igInfoList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__10igInfoListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLibraryList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__13igLibraryListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMediaList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igMediaListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMemoryFileEntry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igMemoryFileEntryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMemoryFileEntryList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__21igMemoryFileEntryListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMemoryPoolInfoList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igMemoryPoolInfoListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMetaEnum::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__10igMetaEnumFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNamedObjectList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igNamedObjectListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igObjectStringMap::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igObjectStringMapFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPluginRepository::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__18igPluginRepositoryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPluginRepositoryList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igPluginRepositoryListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRegistryValue::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igRegistryValueFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRegistryValueList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__19igRegistryValueListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igStringObj::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__11igStringObjFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igStringObjList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igStringObjListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igThreadList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__12igThreadListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNonRefCountedThreadList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__25igNonRefCountedThreadListFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D170);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D1A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D1B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D1C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D1D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D1F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D240);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D2A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D2C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D2D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D2F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D330);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D4B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D4E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018D540);
