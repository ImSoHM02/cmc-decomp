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
/* hand: alch23. Module functions of this unit named by address; signatures read from the code. */
extern "C" void* malloc(size_t size);
extern "C" void* calloc(size_t count, size_t size);
extern "C" void* realloc(void* block, size_t size);
extern "C" void free(void* block);
extern "C" void func_0012F220(igMetaFieldList* list);
extern "C" igMemoryPool* D_00470AA0;
extern "C" igMemoryPool* D_00470AA8;
extern "C" igMemoryPool* func_00159600(int index);
extern "C" void* func_0014F3C0(int count, size_t size, igMemoryPool* pool);
/* hand: alch23 end */
/* hand: alch20. Module functions of this unit named by address; signatures read from the code. */
#include <string.h>
extern "C" igObject* func_00160B00(igObject* object, igMetaObject* meta);
extern "C" void func_00163050(igMetaField* field, igObject* object, igObject* value);
extern "C" void func_00164CA0(igQueue* queue);
extern "C" unsigned char D_0046E9C4;
extern "C" igMetaField* D_0046F368;
extern "C" igMetaField* D_0046F388;
extern "C" igMetaField* D_0046F3A0;
extern "C" igMetaField* D_0046F3B0;
extern "C" igMetaField* D_0046F3D8;
extern "C" igMetaField* D_0046F400;
extern "C" igMetaField* D_0046F510;
extern "C" igMetaField* D_0046F5B0;
extern "C" igMetaField* D_0046F5D8;
extern "C" igMetaField* D_0046F6D8;
extern "C" igMetaField* D_0046F708;
extern "C" igMetaField* D_0046F7C0;
extern "C" igMetaField* D_0046F9E0;
extern "C" igMetaField* D_0046FA40;
extern "C" igMetaField* D_0046FC40;
extern "C" igMetaField* D_0046FCD8;
extern "C" igMetaField* D_0046FF38;
extern "C" igMetaField* D_00470140;
extern "C" igMetaField* D_00470158;
extern "C" igMetaField* D_004701F0;
extern "C" igMetaField* D_004702C8;
extern "C" igMetaField* D_00470438;
extern "C" igMetaField* D_00470460;
extern "C" igMetaField* D_004704A8;
extern "C" igMetaField* D_004704B8;
extern "C" igMetaField* D_00470788;
extern "C" igMetaField* D_00470AF0;
extern "C" void func_00260E70(long* value);
/* hand: alch20 end */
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
extern "C" void func_0013F9F0(igMetaField* field, int* value);
extern "C" void func_0016DF50(igMetaField* field, unsigned int value);
extern "C" void func_0016E2D0(igMetaField* field, unsigned short value);
extern "C" void func_00138B10(igMetaField* field, char value);
extern "C" igMetaEnum* func_0011E5D0();
extern "C" void func_00163120(igMetaField* field, igMetaField* value);
extern "C" igMetaField* D_0046FCC8;
extern "C" void func_0016E130(igMetaField* field, unsigned long value);
extern "C" igMetaEnum* func_00131A60();
extern "C" void func_0016DAA0();
extern "C" void func_0016DB50();
extern "C" void func_00118D10();
extern "C" void func_00151AD0();
extern "C" void func_00122B70();
extern "C" void func_00151B00();
extern "C" void func_00122B80();
extern "C" void func_0014DED0();
extern "C" void func_0014DF50();
extern "C" void func_00149B60();
extern "C" void func_0013FB70();
extern "C" void func_0013FB80();
extern "C" void func_0013AFD0();
extern "C" void func_001895A0();
extern "C" void func_00187EB0();
extern "C" void func_001027A0();
extern "C" void func_00134C70();
extern "C" void func_00102790();
extern "C" void func_00134C80();
extern "C" void func_0013B450();
extern "C" void func_0013B310();
extern "C" void func_0013FBE0();
extern "C" void func_00152580();
extern "C" void func_0014F6B0();
extern "C" void func_00152400();
extern "C" void func_00152150();
extern "C" void func_001524F0();
extern "C" void func_00152160();
extern "C" void func_00152700();
extern "C" void func_001526E0();
extern "C" void func_001593A0();
extern "C" void func_001595F0();
extern "C" void func_0015C5E0();
extern "C" void func_0015CAC0();
extern "C" void func_0014F660(void* block);
extern "C" void func_0016BD00(void* block);
extern "C" void func_0016C2A0(void* block);
extern "C" void func_001380A0();
extern "C" void func_00186D30();
extern "C" void func_00189590();
extern "C" igMetaEnum* func_00118D20();
extern "C" igMetaEnum* func_00118D80();
extern "C" igMetaEnum* func_00118DE0();
extern "C" igMetaEnum* func_00118E40();
extern "C" igMetaEnum* func_001295E0();
extern "C" igMetaEnum* func_0012AA90();
extern "C" igMetaEnum* func_0012AA30();
extern "C" void func_0015C3A0(igMetaField* field, const char* name, igMetaField** slot, int offset, igMetaObject* meta);
extern "C" void func_00169EA0(igMetaField* field, short value);
extern "C" igMetaEnum* func_00120B30();
extern "C" igMetaEnum* func_00127670();
extern "C" igMetaEnum* func_001276D0();
extern "C" igMetaEnum* func_00130AF0();
extern "C" igMetaEnum* func_00130B50();
extern "C" int D_003F0420;
extern "C" int D_00470B40;
extern "C" void* func_0014F420(size_t size);
extern "C" void func_0014F610(void* block);
extern "C" void* func_0014F4F0(void* block, size_t size);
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

#ifdef NON_MATCHING
igMetaField* igThreadManager_k_threadList;
igMetaField* igThreadManager_k_sema;

void igThreadManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_threadList", "_sema"};
    static igMetaField** slots[] = {&igThreadManager_k_threadList, &igThreadManager_k_sema};
    static int offsets[] = {0x8, 0xC};
    _Meta->_volatile = true;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNonRefCountedThreadList::_Meta) {
        igNonRefCountedThreadList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedThreadList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSemaphore::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2ThreadManager::getClassMeta;
    func_0015E080(func_00118D10);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igThreadManagerFv);
#endif

igMetaObject* igPsx2ThreadManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

extern "C" void func_00118D00() {
    func_0016DAA0();
}

extern "C" void func_00118D10() {
    func_0016DB50();
}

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

#ifdef NON_MATCHING
igMetaField* igThread_k_priority;
igMetaField* igThread_k_type;
igMetaField* igThread_k_scope;
igMetaField* igThread_k_state;
igMetaField* igThread_k_arg;
igMetaField* igThread_k_stack;
igMetaField* igThread_k_stackSize;
igMetaField* igThread_k_function;
igMetaField* igThread_k_isMaster;
igMetaField* igThread_k_userStack;

void igThread::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_priority", "_type", "_scope", "_state", "_arg", "_stack", "_stackSize", "_function", "_isMaster", "_userStack"};
    static igMetaField** slots[] = {&igThread_k_priority, &igThread_k_type, &igThread_k_scope, &igThread_k_state, &igThread_k_arg, &igThread_k_stack, &igThread_k_stackSize, &igThread_k_function, &igThread_k_isMaster, &igThread_k_userStack};
    static int offsets[] = {0x18, 0xC, 0x10, 0x14, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x2D};
    static int priorityDefault = 0x80;
    static int typeDefault = 0x0;
    static int scopeDefault = 0x0;
    static int stateDefault = 0x0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 10);
    {
        igEnumMetaField* field = (igEnumMetaField*)func_0015DB30(meta, first);
        func_0013F9F0(field, &priorityDefault);
        field->_getMetaEnumFunction = func_00118D20;
    }
    {
        igEnumMetaField* field = (igEnumMetaField*)func_0015DB30(meta, first + 1);
        func_0013F9F0(field, &typeDefault);
        field->_getMetaEnumFunction = func_00118E40;
    }
    {
        igEnumMetaField* field = (igEnumMetaField*)func_0015DB30(meta, first + 2);
        func_0013F9F0(field, &scopeDefault);
        field->_getMetaEnumFunction = func_00118DE0;
    }
    {
        igEnumMetaField* field = (igEnumMetaField*)func_0015DB30(meta, first + 3);
        func_0013F9F0(field, &stateDefault);
        field->_getMetaEnumFunction = func_00118D80;
    }
    func_0016DF50(func_0015DB30(meta, first + 6), 0x1000);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2Thread::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__8igThreadFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igSymbolTable_k_capacity;
igMetaField* igSymbolTable_k_hashCapacity;
igMetaField* igSymbolTable_k_lowAddress;
igMetaField* igSymbolTable_k_highAddress;
igMetaField* igSymbolTable_k_hashIncrement;
igMetaField* igSymbolTable_k_symbols;
igMetaField* igSymbolTable_k_hashIndex;
igMetaField* igSymbolTable_k_symbolNames;
igMetaField* igSymbolTable_k_sourceFileNames;

void igSymbolTable::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_capacity", "_hashCapacity", "_lowAddress", "_highAddress", "_hashIncrement", "_symbols", "_hashIndex", "_symbolNames", "_sourceFileNames"};
    static igMetaField** slots[] = {&igSymbolTable_k_capacity, &igSymbolTable_k_hashCapacity, &igSymbolTable_k_lowAddress, &igSymbolTable_k_highAddress, &igSymbolTable_k_hashIncrement, &igSymbolTable_k_symbols, &igSymbolTable_k_hashIndex, &igSymbolTable_k_symbolNames, &igSymbolTable_k_sourceFileNames};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 9);
    func_0016DF50(func_0015DB30(meta, first + 3), -1);
    func_0016DF50(func_0015DB30(meta, first + 4), 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igUnsignedIntListNoClean::_Meta) {
        igUnsignedIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntListNoClean::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igIntListNoClean::_Meta) {
        igIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntListNoClean::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringTable::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringTable::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__13igSymbolTableFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igStructMetaField_k_size;
igMetaField* igStructMetaField_k_alignment;

void igStructMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_alignment"};
    static igMetaField** slots[] = {&igStructMetaField_k_alignment};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    int index;
    igMemoryRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igMemoryRefMetaField*)func_0015DB50(meta, "_size");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    func_0016E2D0(field, 1);
    field->_externalEnumStorage = &igStructMetaField_k_size;
    func_0015DAA0(meta, index, field);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igStructMetaFieldFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igStringTable_k_capacity;
igMetaField* igStringTable_k_hashCapacity;
igMetaField* igStringTable_k_strings;
igMetaField* igStringTable_k_hashIndex;

void igStringTable::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_capacity", "_hashCapacity", "_strings", "_hashIndex"};
    static igMetaField** slots[] = {&igStringTable_k_capacity, &igStringTable_k_hashCapacity, &igStringTable_k_strings, &igStringTable_k_hashIndex};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 4);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igCharListNoClean::_Meta) {
        igCharListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igCharListNoClean::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igIntListNoClean::_Meta) {
        igIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntListNoClean::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__13igStringTableFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igStringObj_k_buffer;
igMetaField* igStringObj_k_length;

void igStringObj::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_00117A90};
    static const char* names[] = {"_buffer", "_length"};
    static igMetaField** slots[] = {&igStringObj_k_buffer, &igStringObj_k_length};
    static int offsets[] = {0x8, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igStringObjFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igStringMetaField_k_shallowCopyMethod;
igMetaField* igStringMetaField_k_destruct;
igMetaField* igStringMetaField_k_refCounted;

void igStringMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_refCounted"};
    static igMetaField** slots[] = {&igStringMetaField_k_refCounted};
    static int offsets[] = {0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    int index;
    igMemoryRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igMemoryRefMetaField*)func_0015DB50(meta, "_shallowCopyMethod");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    func_00138B10(field, 2);
    field->_externalEnumStorage = &igStringMetaField_k_shallowCopyMethod;
    func_0015DAA0(meta, index, field);
    field = (igMemoryRefMetaField*)func_0015DB50(meta, "_destruct");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    func_001375E0(field, true);
    field->_externalEnumStorage = &igStringMetaField_k_destruct;
    func_0015DAA0(meta, index, field);
    func_001375E0(func_0015DB30(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igStringMetaFieldFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igResource_k_imageDirectory;
igMetaField* igResource_k_directoryList;
igMetaField* igResource_k_relativeFilePath;
igMetaField* igResource_k_absoluteFilePath;
igMetaField* igResource_k_asyncLoadState;
igMetaField* igResource_k_loadQueue;
igMetaField* igResource_k_loadThread;
igMetaField* igResource_k_autoCompatibility;
igMetaField* igResource_k_alignmentStrings;
igMetaField* igResource_k_alignmentValues;
igMetaField* igResource_k_postProcessAsyncronousFilesState;
igMetaField* igResource_k_temporaryMemoryPool;
igMetaField* igResource_k_dataMemoryPool;
igMetaField* igResource_k_objectMemoryPool;
igMetaField* igResource_k_IGBSharingState;
igMetaField* igResource_k_IGBChunkSize;

void igResource::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_imageDirectory", "_directoryList", "_relativeFilePath", "_absoluteFilePath", "_asyncLoadState", "_loadQueue", "_loadThread", "_autoCompatibility", "_alignmentStrings", "_alignmentValues", "_postProcessAsyncronousFilesState", "_temporaryMemoryPool", "_dataMemoryPool", "_objectMemoryPool", "_IGBSharingState", "_IGBChunkSize"};
    static igMetaField** slots[] = {&igResource_k_imageDirectory, &igResource_k_directoryList, &igResource_k_relativeFilePath, &igResource_k_absoluteFilePath, &igResource_k_asyncLoadState, &igResource_k_loadQueue, &igResource_k_loadThread, &igResource_k_autoCompatibility, &igResource_k_alignmentStrings, &igResource_k_alignmentValues, &igResource_k_postProcessAsyncronousFilesState, &igResource_k_temporaryMemoryPool, &igResource_k_dataMemoryPool, &igResource_k_objectMemoryPool, &igResource_k_IGBSharingState, &igResource_k_IGBChunkSize};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 16);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igDirectory::_Meta) {
        igDirectory::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDirectory::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igDirectoryList::_Meta) {
        igDirectoryList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDirectoryList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0016A420(func_0015DB30(meta, first + 2), NULL);
    func_0016A420(func_0015DB30(meta, first + 3), NULL);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igQueue::_Meta) {
        igQueue::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igQueue::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igThread::_Meta) {
        igThread::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igThread::_Meta;
    func_001375E0(func_0015DB30(meta, first + 7), true);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igStringObjList::_Meta) {
        igStringObjList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringObjList::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_persistent = false;
    func_001375E0(func_0015DB30(meta, first + 10), true);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 11);
    field->_metaObject = igMemoryPool::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    field->_metaObject = igMemoryPool::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    field->_metaObject = igMemoryPool::_Meta;
    func_001375E0(func_0015DB30(meta, first + 14), true);
    func_0014CB20(func_0015DB30(meta, first + 15), 0x20000);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igResourceFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igRegistry_k_valueTable;
igMetaField* igRegistry_k_registryFile;
igMetaField* igRegistry_k_additionalSectionNames;
igMetaField* igRegistry_k_showQueries;
igMetaField* igRegistry_k_valueNameCaseSensitive;

void igRegistry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_valueTable", "_registryFile", "_additionalSectionNames", "_showQueries", "_valueNameCaseSensitive"};
    static igMetaField** slots[] = {&igRegistry_k_valueTable, &igRegistry_k_registryFile, &igRegistry_k_additionalSectionNames, &igRegistry_k_showQueries, &igRegistry_k_valueNameCaseSensitive};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x15};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 5);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igRegistryValueList::_Meta) {
        igRegistryValueList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRegistryValueList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igFile::_Meta) {
        igFile::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igFile::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igStringObjList::_Meta) {
        igStringObjList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringObjList::_Meta;
    field->_construct = true;
    func_001375E0(func_0015DB30(meta, first + 4), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igRegistryFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igRegistryValue_k_section;
igMetaField* igRegistryValue_k_value;
igMetaField* igRegistryValue_k_valueName;

void igRegistryValue::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_section", "_value", "_valueName"};
    static igMetaField** slots[] = {&igRegistryValue_k_section, &igRegistryValue_k_value, &igRegistryValue_k_valueName};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    func_0014CB20(func_0015DB30(meta, first), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igStringObj::_Meta) {
        igStringObj::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringObj::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igStringObj::_Meta) {
        igStringObj::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringObj::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igRegistryValueFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igQueue_k_serviceThreads;

void igQueue::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_serviceThreads"};
    static igMetaField** slots[] = {&igQueue_k_serviceThreads};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igThreadList::_Meta) {
        igThreadList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igThreadList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igStandardQueue::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__7igQueueFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igPluginHelper_k_pluginExtension;
igMetaField* igPluginHelper_k_repositoryList;
igMetaField* igPluginHelper_k_libraryLoader;
igMetaField* igPluginHelper_k_loadedPlugins;

void igPluginHelper::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_pluginExtension", "_repositoryList", "_libraryLoader", "_loadedPlugins"};
    static igMetaField** slots[] = {&igPluginHelper_k_pluginExtension, &igPluginHelper_k_repositoryList, &igPluginHelper_k_libraryLoader, &igPluginHelper_k_loadedPlugins};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 4);
    func_0016A420(func_0015DB30(meta, first), ".so");
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igPluginRepositoryList::_Meta) {
        igPluginRepositoryList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPluginRepositoryList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igLibraryLoader::_Meta) {
        igLibraryLoader::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLibraryLoader::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igLibraryList::_Meta) {
        igLibraryList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLibraryList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__14igPluginHelperFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igPluginRepository_k_location;
igMetaField* igPluginRepository_k_locationType;

void igPluginRepository::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_00128E30};
    static const char* names[] = {"_location", "_locationType"};
    static igMetaField** slots[] = {&igPluginRepository_k_location, &igPluginRepository_k_locationType};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igEnumMetaField*)func_0015DB30(meta, first + 1);
    field->_getMetaEnumFunction = func_0011E5D0;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igPluginRepositoryFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011E950);

void* igObjectStringMap::instantiateVtable() {
    igObjectStringMap* object = new (NULL) igObjectStringMap;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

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

#ifdef NON_MATCHING
igMetaField* igObjectStringMap_k_names;
igMetaField* igObjectStringMap_k_data;

void igObjectStringMap::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_names", "_data"};
    static igMetaField** slots[] = {&igObjectStringMap_k_names, &igObjectStringMap_k_data};
    static int offsets[] = {0x8, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNamedObjectList::_Meta) {
        igNamedObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNamedObjectList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igObjectList::_Meta) {
        igObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igObjectList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igObjectStringMapFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igObjectRefMetaField_k_metaObject;
igMetaField* igObjectRefMetaField_k_refCounted;
igMetaField* igObjectRefMetaField_k_poolName;

void igObjectRefMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_metaObject", "_refCounted", "_poolName"};
    static igMetaField** slots[] = {&igObjectRefMetaField_k_metaObject, &igObjectRefMetaField_k_refCounted, &igObjectRefMetaField_k_poolName};
    static int offsets[] = {0x38, 0x3C, 0x40};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    field->_metaObject = igMetaObject::_Meta;
    field->_refCounted = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    func_001375E0(func_0015DB30(meta, first + 1), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20igObjectRefMetaFieldFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igObjectDirEntry_k_ref;
igMetaField* igObjectDirEntry_k_typeMeta;
igMetaField* igObjectDirEntry_k_typeMetaName;
igMetaField* igObjectDirEntry_k_majorVersion;
igMetaField* igObjectDirEntry_k_minorVersion;
igMetaField* igObjectDirEntry_k_typeMetaIndex;

void igObjectDirEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_typeMeta", "_typeMetaName", "_majorVersion", "_minorVersion", "_typeMetaIndex"};
    static igMetaField** slots[] = {&igObjectDirEntry_k_typeMeta, &igObjectDirEntry_k_typeMetaName, &igObjectDirEntry_k_majorVersion, &igObjectDirEntry_k_minorVersion, &igObjectDirEntry_k_typeMetaIndex};
    static int offsets[] = {0x1C, 0x20, 0x24, 0x28, 0x2C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    int index;
    __internalObjectList* list;
    igObjectRefMetaField* field;
    igStringMetaField* field2;
    igIntMetaField* field3;

    func_0015DB70(meta, factories, 5);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    field->_metaObject = igMetaObject::_Meta;
    field->_persistent = false;
    field2 = (igStringMetaField*)func_0015DB30(meta, first + 1);
    func_0016A420(field2, "NoMeta");
    field2->_destruct = true;
    field2->_persistent = false;
    field3 = (igIntMetaField*)func_0015DB30(meta, first + 2);
    field3->_persistent = false;
    field3 = (igIntMetaField*)func_0015DB30(meta, first + 3);
    field3->_persistent = false;
    list = meta->_metaFields;
    index = list->indexOf(func_0015DB50(meta, "_ref"));
    field = (igObjectRefMetaField*)func_0011EDB0(func_001523F0());
    func_0015C3A0(field, "_ref", &igObjectDirEntry_k_ref, 0x18, meta);
    field->_metaObject = igObject::_Meta;
    func_00163120(field, 0);
    field->_persistent = false;
    field->_externalEnumStorage = &igObjectDirEntry_k_ref;
    func_0015DAA0(meta, index, field);
    func_0014CB20(func_0015DB30(meta, first + 4), -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igObjectDirEntryFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMetaObject_k_id;
igMetaField* igMetaObject_k_index;
igMetaField* igMetaObject_k_majorVersion;
igMetaField* igMetaObject_k_minorVersion;
igMetaField* igMetaObject_k_volatile;
igMetaField* igMetaObject_k_persistent;
igMetaField* igMetaObject_k_abstractState;
igMetaField* igMetaObject_k_name;
igMetaField* igMetaObject_k_runTimeSize;
igMetaField* igMetaObject_k_validity;
igMetaField* igMetaObject_k_metaFields;
igMetaField* igMetaObject_k_instanceCount;
igMetaField* igMetaObject_k_instances;
igMetaField* igMetaObject_k_children;
igMetaField* igMetaObject_k_parent;
igMetaField* igMetaObject_k_abstractProxy;
igMetaField* igMetaObject_k_writeProxy;
igMetaField* igMetaObject_k_templateObject;
igMetaField* igMetaObject_k_sizeofSize;
igMetaField* igMetaObject_k_setupFunction;
igMetaField* igMetaObject_k_cleanupFunction;
igMetaField* igMetaObject_k_instanceFunction;
igMetaField* igMetaObject_k_getMetaObjectFunction;
igMetaField* igMetaObject_k_requiredAlignment;
igMetaField* igMetaObject_k_vTablePointer;
igMetaField* igMetaObject_k_poolName;

void igMetaObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_00116CD0, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_id", "_index", "_majorVersion", "_minorVersion", "_volatile", "_persistent", "_abstractState", "_name", "_runTimeSize", "_validity", "_metaFields", "_instanceCount", "_instances", "_children", "_parent", "_abstractProxy", "_writeProxy", "_templateObject", "_sizeofSize", "_setupFunction", "_cleanupFunction", "_instanceFunction", "_getMetaObjectFunction", "_requiredAlignment", "_vTablePointer", "_poolName"};
    static igMetaField** slots[] = {&igMetaObject_k_id, &igMetaObject_k_index, &igMetaObject_k_majorVersion, &igMetaObject_k_minorVersion, &igMetaObject_k_volatile, &igMetaObject_k_persistent, &igMetaObject_k_abstractState, &igMetaObject_k_name, &igMetaObject_k_runTimeSize, &igMetaObject_k_validity, &igMetaObject_k_metaFields, &igMetaObject_k_instanceCount, &igMetaObject_k_instances, &igMetaObject_k_children, &igMetaObject_k_parent, &igMetaObject_k_abstractProxy, &igMetaObject_k_writeProxy, &igMetaObject_k_templateObject, &igMetaObject_k_sizeofSize, &igMetaObject_k_setupFunction, &igMetaObject_k_cleanupFunction, &igMetaObject_k_instanceFunction, &igMetaObject_k_getMetaObjectFunction, &igMetaObject_k_requiredAlignment, &igMetaObject_k_vTablePointer, &igMetaObject_k_poolName};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x19, 0x1A, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igIntMetaField* field;
    igObjectRefMetaField* field2;
    igRawRefMetaField* field3;

    func_0015DB70(meta, factories, 26);
    field = (igIntMetaField*)func_0015DB30(meta, first);
    func_0014CB20(field, -1);
    field->_persistent = false;
    field = (igIntMetaField*)func_0015DB30(meta, first + 1);
    func_0014CB20(field, -1);
    field->_persistent = false;
    func_001375E0(func_0015DB30(meta, first + 5), true);
    func_0016A420(func_0015DB30(meta, first + 7), NULL);
    field = (igIntMetaField*)func_0015DB30(meta, first + 8);
    func_0014CB20(field, -1);
    field->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    field2->_metaObject = __internalObjectList::_Meta;
    field2->_construct = true;
    field2->_destruct = true;
    field2->_refCounted = false;
    field = (igIntMetaField*)func_0015DB30(meta, first + 11);
    field->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    field2->_metaObject = __internalObjectList::_Meta;
    field2->_destruct = true;
    field2->_refCounted = false;
    field2->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    field2->_metaObject = __internalObjectList::_Meta;
    field2->_refCounted = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 14);
    field2->_metaObject = igMetaObject::_Meta;
    field2->_refCounted = false;
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 15);
    field3->_persistent = false;
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 16);
    field3->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 17);
    field2->_metaObject = igObject::_Meta;
    field2->_destruct = true;
    field2->_refCounted = false;
    field2->_persistent = false;
    func_0014CB20(func_0015DB30(meta, first + 18), -1);
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 19);
    field3->_persistent = false;
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 20);
    field3->_persistent = false;
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 21);
    field3->_persistent = false;
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 22);
    field3->_persistent = false;
    func_0016E2D0(func_0015DB30(meta, first + 23), 4);
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 24);
    field3->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__12igMetaObjectFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMetaField_k_offset;
igMetaField* igMetaField_k_fieldName;
igMetaField* igMetaField_k_typeIndex;
igMetaField* igMetaField_k_internalIndex;
igMetaField* igMetaField_k_size;
igMetaField* igMetaField_k_parentMetaObject;
igMetaField* igMetaField_k_externalEnumStorage;
igMetaField* igMetaField_k_default;
igMetaField* igMetaField_k_resetMethod;
igMetaField* igMetaField_k_isRunTime;
igMetaField* igMetaField_k_persistent;
igMetaField* igMetaField_k_shallowCopyMethod;
igMetaField* igMetaField_k_deepCopyMethod;
igMetaField* igMetaField_k_constructCopyMethod;
igMetaField* igMetaField_k_isAlikeExactlyMethod;
igMetaField* igMetaField_k_isAlikeDeepMethod;
igMetaField* igMetaField_k_isAlikeShallowMethod;
igMetaField* igMetaField_k_invarianceFunction;

void igMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011B460, (igMetaFieldFactory)func_0011B460, (igMetaFieldFactory)func_00116CD0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_0012F230, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012F230, (igMetaFieldFactory)func_0012F230, (igMetaFieldFactory)func_0012F230, (igMetaFieldFactory)func_0012F230, (igMetaFieldFactory)func_0012F230, (igMetaFieldFactory)func_0012F230, (igMetaFieldFactory)func_0011D500};
    static const char* names[] = {"_offset", "_fieldName", "_typeIndex", "_internalIndex", "_size", "_parentMetaObject", "_externalEnumStorage", "_default", "_resetMethod", "_isRunTime", "_persistent", "_shallowCopyMethod", "_deepCopyMethod", "_constructCopyMethod", "_isAlikeExactlyMethod", "_isAlikeDeepMethod", "_isAlikeShallowMethod", "_invarianceFunction"};
    static igMetaField** slots[] = {&igMetaField_k_offset, &igMetaField_k_fieldName, &igMetaField_k_typeIndex, &igMetaField_k_internalIndex, &igMetaField_k_size, &igMetaField_k_parentMetaObject, &igMetaField_k_externalEnumStorage, &igMetaField_k_default, &igMetaField_k_resetMethod, &igMetaField_k_isRunTime, &igMetaField_k_persistent, &igMetaField_k_shallowCopyMethod, &igMetaField_k_deepCopyMethod, &igMetaField_k_constructCopyMethod, &igMetaField_k_isAlikeExactlyMethod, &igMetaField_k_isAlikeDeepMethod, &igMetaField_k_isAlikeShallowMethod, &igMetaField_k_invarianceFunction};
    static int offsets[] = {0x8, 0xC, 0x10, 0x12, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x30};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igRawRefMetaField* field2;
    igMemoryRefMetaField* field3;

    func_0015DB70(meta, factories, 18);
    func_00169EA0(func_0015DB30(meta, first + 2), -1);
    func_00169EA0(func_0015DB30(meta, first + 3), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    field->_metaObject = igMetaObject::_Meta;
    field->_refCounted = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field2 = (igRawRefMetaField*)func_0015DB30(meta, first + 6);
    field2->_persistent = false;
    field2->_deepCopyMethod = 1;
    field3 = (igMemoryRefMetaField*)func_0015DB30(meta, first + 7);
    field3->_destruct = true;
    field3->_releaseOnCopy = true;
    field3->_releaseOnReset = true;
    field3->_persistent = false;
    func_00138B10(func_0015DB30(meta, first + 8), 0);
    func_001375E0(func_0015DB30(meta, first + 10), true);
    func_00138B10(func_0015DB30(meta, first + 11), 1);
    func_00138B10(func_0015DB30(meta, first + 12), 0);
    func_00138B10(func_0015DB30(meta, first + 13), 0);
    func_00138B10(func_0015DB30(meta, first + 14), 0);
    func_00138B10(func_0015DB30(meta, first + 15), 1);
    func_00138B10(func_0015DB30(meta, first + 16), 2);
    field2 = (igRawRefMetaField*)func_0015DB30(meta, first + 17);
    field2->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igMetaFieldFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMetaEnum_k_name;
igMetaField* igMetaEnum_k_names;
igMetaField* igMetaEnum_k_values;

void igMetaEnum::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_name", "_names", "_values"};
    static igMetaField** slots[] = {&igMetaEnum_k_name, &igMetaEnum_k_names, &igMetaEnum_k_values};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
        if (!igStringRefList::_Meta) {
            igStringRefList::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igStringRefList::_Meta;
    }
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
        if (!igIntList::_Meta) {
            igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igIntList::_Meta;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igMetaEnumFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMemoryRefMetaField_k_shallowCopyMethod;
igMetaField* igMemoryRefMetaField_k_resetMethod;
igMetaField* igMemoryRefMetaField_k_memSize;
igMetaField* igMemoryRefMetaField_k_memType;
igMetaField* igMemoryRefMetaField_k_releaseOnCopy;
igMetaField* igMemoryRefMetaField_k_releaseOnReset;
igMetaField* igMemoryRefMetaField_k_refCounted;
igMetaField* igMemoryRefMetaField_k_alignmentType;
igMetaField* igMemoryRefMetaField_k_memTypeRef;
igMetaField* igMemoryRefMetaField_k_poolName;

void igMemoryRefMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_memSize", "_memType", "_releaseOnCopy", "_releaseOnReset", "_refCounted", "_alignmentType", "_memTypeRef", "_poolName"};
    static igMetaField** slots[] = {&igMemoryRefMetaField_k_memSize, &igMemoryRefMetaField_k_memType, &igMemoryRefMetaField_k_releaseOnCopy, &igMemoryRefMetaField_k_releaseOnReset, &igMemoryRefMetaField_k_refCounted, &igMemoryRefMetaField_k_alignmentType, &igMemoryRefMetaField_k_memTypeRef, &igMemoryRefMetaField_k_poolName};
    static int offsets[] = {0x38, 0x3C, 0x40, 0x41, 0x42, 0x44, 0x48, 0x4C};
    static int resetMethodDefault = 0x3;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    int index;
    __internalObjectList* list;
    igMemoryRefMetaField* field;
    igObjectRefMetaField* field2;
    igEnumMetaField* field3;

    func_0015DB70(meta, factories, 8);
    field = (igMemoryRefMetaField*)func_0015DB50(meta, "_shallowCopyMethod");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    func_00138B10(field, 2);
    field->_externalEnumStorage = &igMemoryRefMetaField_k_shallowCopyMethod;
    func_0015DAA0(meta, index, field);
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    field2->_metaObject = igMetaField::_Meta;
    field2->_refCounted = false;
    field2->_deepCopyMethod = 1;
    func_001375E0(func_0015DB30(meta, first + 2), true);
    func_001375E0(func_0015DB30(meta, first + 3), true);
    list = meta->_metaFields;
    index = list->indexOf(func_0015DB50(meta, "_resetMethod"));
    field3 = (igEnumMetaField*)func_00128E30(func_001523F0());
    func_0015C3A0(field3, "_resetMethod", &igMemoryRefMetaField_k_resetMethod, 0x24, meta);
    func_0013F9F0(field3, &resetMethodDefault);
    field3->_getMetaEnumFunction = func_00120B30;
    field3->_externalEnumStorage = &igMemoryRefMetaField_k_resetMethod;
    func_0015DAA0(meta, index, field3);
    func_001375E0(func_0015DB30(meta, first + 4), true);
    func_0014CB20(func_0015DB30(meta, first + 5), -1);
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    field2->_metaObject = igMetaField::_Meta;
    field2->_deepCopyMethod = 1;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20igMemoryRefMetaFieldFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMemoryPoolContextInfo_k_memoryPoolInfos;

void igMemoryPoolContextInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_memoryPoolInfos"};
    static igMetaField** slots[] = {&igMemoryPoolContextInfo_k_memoryPoolInfos};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igMemoryPoolInfoList::_Meta) {
        igMemoryPoolInfoList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMemoryPoolInfoList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__23igMemoryPoolContextInfoFv);
#endif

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

void igMemoryFile::registerClass() {
    func_0015E780(arkRegister);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__12igMemoryFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getClassMeta__12igMemoryFileFv);

igMetaObject* igFile::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMemoryFile_k_bIsOpen;
igMetaField* igMemoryFile_k_buffer;
igMetaField* igMemoryFile_k_iBufferSize;
igMetaField* igMemoryFile_k_iSeekPosition;

void igMemoryFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_bIsOpen", "_buffer", "_iBufferSize", "_iSeekPosition"};
    static igMetaField** slots[] = {&igMemoryFile_k_bIsOpen, &igMemoryFile_k_buffer, &igMemoryFile_k_iBufferSize, &igMemoryFile_k_iSeekPosition};
    static int offsets[] = {0x2C, 0x30, 0x34, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 4);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igFile::getClassMeta;
    func_0015E080(func_00122B80);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__12igMemoryFileFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getClassMeta__6igFileFv);

extern "C" void func_00122B70() {
    func_00151AD0();
}

extern "C" void func_00122B80() {
    func_00151B00();
}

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

#ifdef NON_MATCHING
igMetaField* igMemoryDirEntry_k_memSize;
igMetaField* igMemoryDirEntry_k_memTypeSize;
igMetaField* igMemoryDirEntry_k_memType;
igMetaField* igMemoryDirEntry_k_memTypeIndex;
igMetaField* igMemoryDirEntry_k_refCounted;
igMetaField* igMemoryDirEntry_k_alignmentTypeIndex;

void igMemoryDirEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_memSize", "_memTypeSize", "_memType", "_memTypeIndex", "_refCounted", "_alignmentTypeIndex"};
    static igMetaField** slots[] = {&igMemoryDirEntry_k_memSize, &igMemoryDirEntry_k_memTypeSize, &igMemoryDirEntry_k_memType, &igMemoryDirEntry_k_memTypeIndex, &igMemoryDirEntry_k_refCounted, &igMemoryDirEntry_k_alignmentTypeIndex};
    static int offsets[] = {0x1C, 0x20, 0x24, 0x28, 0x30, 0x2C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igIntMetaField* field;
    igObjectRefMetaField* field2;

    func_0015DB70(meta, factories, 6);
    field = (igIntMetaField*)func_0015DB30(meta, first + 1);
    func_0014CB20(field, -1);
    field->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    field2->_metaObject = igMetaField::_Meta;
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    func_00163120(field2, D_00470450);
    field2->_refCounted = false;
    field2->_persistent = false;
    func_0014CB20(func_0015DB30(meta, first + 3), -1);
    func_001375E0(func_0015DB30(meta, first + 4), true);
    func_0014CB20(func_0015DB30(meta, first + 5), -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igMemoryDirEntryFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMemoryDictionary_k_capacity;
igMetaField* igMemoryDictionary_k_count;
igMetaField* igMemoryDictionary_k_memoryEntries;
igMetaField* igMemoryDictionary_k_cachedIndex;

void igMemoryDictionary::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_capacity", "_count", "_memoryEntries", "_cachedIndex"};
    static igMetaField** slots[] = {&igMemoryDictionary_k_capacity, &igMemoryDictionary_k_count, &igMemoryDictionary_k_memoryEntries, &igMemoryDictionary_k_cachedIndex};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igIntMetaField* field2;

    func_0015DB70(meta, factories, 4);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igUnsignedIntListNoClean::_Meta) {
        igUnsignedIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntListNoClean::_Meta;
    field->_construct = true;
    field2 = (igIntMetaField*)func_0015DB30(meta, first + 3);
    field2->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igMemoryDictionaryFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMediaFile_k_isBinary;
igMetaField* igMediaFile_k_isOpen;
igMetaField* igMediaFile_k_write;
igMetaField* igMediaFile_k_read;
igMetaField* igMediaFile_k_bufSize;
igMetaField* igMediaFile_k_fileSize;
igMetaField* igMediaFile_k_bufPos;
igMetaField* igMediaFile_k_fBuf;
igMetaField* igMediaFile_k_media;

void igMediaFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_isBinary", "_isOpen", "_write", "_read", "_bufSize", "_fileSize", "_bufPos", "_fBuf", "_media"};
    static igMetaField** slots[] = {&igMediaFile_k_isBinary, &igMediaFile_k_isOpen, &igMediaFile_k_write, &igMediaFile_k_read, &igMediaFile_k_bufSize, &igMediaFile_k_fileSize, &igMediaFile_k_bufPos, &igMediaFile_k_fBuf, &igMediaFile_k_media};
    static int offsets[] = {0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x34, 0x38, 0x3C, 0x40};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;
    igObjectRefMetaField* field2;

    func_0015DB70(meta, factories, 9);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 7);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    field->_memType = D_0046F3F0;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igMedia::_Meta) {
        igMedia::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igMedia::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igMediaFileFv);
#endif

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

extern "C" void func_00123E70() {
    func_0014DED0();
}

extern "C" void func_00123E80() {
    func_0014DF50();
}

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

#ifdef NON_MATCHING
igMetaField* igLocationTable_k_capacity;
igMetaField* igLocationTable_k_hashCapacity;
igMetaField* igLocationTable_k_locations;
igMetaField* igLocationTable_k_hashIndex;
igMetaField* igLocationTable_k_symbolNames;
igMetaField* igLocationTable_k_sourceFileNames;

void igLocationTable::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_capacity", "_hashCapacity", "_locations", "_hashIndex", "_symbolNames", "_sourceFileNames"};
    static igMetaField** slots[] = {&igLocationTable_k_capacity, &igLocationTable_k_hashCapacity, &igLocationTable_k_locations, &igLocationTable_k_hashIndex, &igLocationTable_k_symbolNames, &igLocationTable_k_sourceFileNames};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 6);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igUnsignedIntListNoClean::_Meta) {
        igUnsignedIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntListNoClean::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igIntListNoClean::_Meta) {
        igIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntListNoClean::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringTable::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringTable::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igLocationTableFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* __internalObjectList_k_data;
igMetaField* __internalObjectList_k_count;

void __internalObjectList::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_data", "_count"};
    static igMetaField** slots[] = {&__internalObjectList_k_data, &__internalObjectList_k_count};
    static int offsets[] = {0x8, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first);
    if (!D_0046F798) {
        igObjectRefMetaField::registerClass();
    }
    field->_memType = D_0046F798;
    field->_memSize = 32;
    field->_construct = true;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    field->_refCounted = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__20__internalObjectListFv);
#endif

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

void igIntMetaField::registerClass() {
    func_0015E780(igIntMetaField::arkRegister);
}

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

#ifdef NON_MATCHING
igMetaField* igInfo_k_directory;
igMetaField* igInfo_k_resolveState;

void igInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_directory", "_resolveState"};
    static igMetaField** slots[] = {&igInfo_k_directory, &igInfo_k_resolveState};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igDirectory::_Meta) {
        igDirectory::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDirectory::_Meta;
    field->_refCounted = false;
    field->_persistent = false;
    func_001375E0(func_0015DB30(meta, first + 1), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__6igInfoFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igIGBFile_k_data;
igMetaField* igIGBFile_k_count;
igMetaField* igIGBFile_k_capacity;
igMetaField* igIGBFile_k_magicCookie;
igMetaField* igIGBFile_k_magicVersion;
igMetaField* igIGBFile_k_file;
igMetaField* igIGBFile_k_majorVersion;
igMetaField* igIGBFile_k_minorVersion;
igMetaField* igIGBFile_k_hasTemplates;
igMetaField* igIGBFile_k_entryCount;
igMetaField* igIGBFile_k_indexBufferSize;
igMetaField* igIGBFile_k_indexBuffer;
igMetaField* igIGBFile_k_entryBufferSize;
igMetaField* igIGBFile_k_metaObjectCount;
igMetaField* igIGBFile_k_metaObjectBufferSize;
igMetaField* igIGBFile_k_metaFieldCount;
igMetaField* igIGBFile_k_metaFieldBufferSize;
igMetaField* igIGBFile_k_objectCount;
igMetaField* igIGBFile_k_objectBufferSize;
igMetaField* igIGBFile_k_memoryRefCount;
igMetaField* igIGBFile_k_memoryRefBufferSize;
igMetaField* igIGBFile_k_userLoadFunction;
igMetaField* igIGBFile_k_forceChunkSize;
igMetaField* igIGBFile_k_endianSwap;
igMetaField* igIGBFile_k_metaObjectBuffer;
igMetaField* igIGBFile_k_dirBuf;
igMetaField* igIGBFile_k_objBuf;
igMetaField* igIGBFile_k_mfBuf;
igMetaField* igIGBFile_k_metaFieldListInFile;
igMetaField* igIGBFile_k_metaObjectListInFile;
igMetaField* igIGBFile_k_autoOpened;
igMetaField* igIGBFile_k_basePath;
igMetaField* igIGBFile_kimf;
igMetaField* igIGBFile_ksmf;
igMetaField* igIGBFile_k_hasInfo;
igMetaField* igIGBFile_k_hasExternal;
igMetaField* igIGBFile_k_sharedEntries;
igMetaField* igIGBFile_k_hasVersion1Cruft;
igMetaField* igIGBFile_k_version1CruftMultiply;
igMetaField* igIGBFile_k_infoListPlace;
igMetaField* igIGBFile_k_externalDirectoryBuffer;
igMetaField* igIGBFile_k_externalDirectoryBufferSize;
igMetaField* igIGBFile_k_previousResourceFilePath;
igMetaField* igIGBFile_k_alignmentBuffer;
igMetaField* igIGBFile_k_alignmentBufferSize;
igMetaField* igIGBFile_k_alignmentListInFile;
igMetaField* igIGBFile_k_alignmentCount;
igMetaField* igIGBFile_k_objectBufferPlace;
igMetaField* igIGBFile_k_memoryBufferPlace;
igMetaField* igIGBFile_k_chunkSize;
igMetaField* igIGBFile_k_chunk;
igMetaField* igIGBFile_k_chunkPlace;
igMetaField* igIGBFile_k_bufferPlace;
igMetaField* igIGBFile_k_bufferSize;
igMetaField* igIGBFile_k_memoryBytesCopied;
igMetaField* igIGBFile_k_bytesRemainingInChunk;
igMetaField* igIGBFile_k_hasCriticalFailure;
igMetaField* igIGBFile_k_autoReadFilePostProcessState;
igMetaField* igIGBFile_k_autoWriteFilePostProcessState;
igMetaField* igIGBFile_k_readFilePostProcessedState;
igMetaField* igIGBFile_k_temporaryMemoryPool;
igMetaField* igIGBFile_k_dataMemoryPool;
igMetaField* igIGBFile_k_objectMemoryPool;
igMetaField* igIGBFile_k_entryPool;

void igIGBFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_magicCookie", "_magicVersion", "_file", "_majorVersion", "_minorVersion", "_hasTemplates", "_entryCount", "_indexBufferSize", "_indexBuffer", "_entryBufferSize", "_metaObjectCount", "_metaObjectBufferSize", "_metaFieldCount", "_metaFieldBufferSize", "_objectCount", "_objectBufferSize", "_memoryRefCount", "_memoryRefBufferSize", "_userLoadFunction", "_forceChunkSize", "_endianSwap", "_metaObjectBuffer", "_dirBuf", "_objBuf", "_mfBuf", "_metaFieldListInFile", "_metaObjectListInFile", "_autoOpened", "_basePath", "imf", "smf", "_hasInfo", "_hasExternal", "_sharedEntries", "_hasVersion1Cruft", "_version1CruftMultiply", "_infoListPlace", "_externalDirectoryBuffer", "_externalDirectoryBufferSize", "_previousResourceFilePath", "_alignmentBuffer", "_alignmentBufferSize", "_alignmentListInFile", "_alignmentCount", "_objectBufferPlace", "_memoryBufferPlace", "_chunkSize", "_chunk", "_chunkPlace", "_bufferPlace", "_bufferSize", "_memoryBytesCopied", "_bytesRemainingInChunk", "_hasCriticalFailure", "_autoReadFilePostProcessState", "_autoWriteFilePostProcessState", "_readFilePostProcessedState", "_temporaryMemoryPool", "_dataMemoryPool", "_objectMemoryPool", "_entryPool"};
    static igMetaField** slots[] = {&igIGBFile_k_magicCookie, &igIGBFile_k_magicVersion, &igIGBFile_k_file, &igIGBFile_k_majorVersion, &igIGBFile_k_minorVersion, &igIGBFile_k_hasTemplates, &igIGBFile_k_entryCount, &igIGBFile_k_indexBufferSize, &igIGBFile_k_indexBuffer, &igIGBFile_k_entryBufferSize, &igIGBFile_k_metaObjectCount, &igIGBFile_k_metaObjectBufferSize, &igIGBFile_k_metaFieldCount, &igIGBFile_k_metaFieldBufferSize, &igIGBFile_k_objectCount, &igIGBFile_k_objectBufferSize, &igIGBFile_k_memoryRefCount, &igIGBFile_k_memoryRefBufferSize, &igIGBFile_k_userLoadFunction, &igIGBFile_k_forceChunkSize, &igIGBFile_k_endianSwap, &igIGBFile_k_metaObjectBuffer, &igIGBFile_k_dirBuf, &igIGBFile_k_objBuf, &igIGBFile_k_mfBuf, &igIGBFile_k_metaFieldListInFile, &igIGBFile_k_metaObjectListInFile, &igIGBFile_k_autoOpened, &igIGBFile_k_basePath, &igIGBFile_kimf, &igIGBFile_ksmf, &igIGBFile_k_hasInfo, &igIGBFile_k_hasExternal, &igIGBFile_k_sharedEntries, &igIGBFile_k_hasVersion1Cruft, &igIGBFile_k_version1CruftMultiply, &igIGBFile_k_infoListPlace, &igIGBFile_k_externalDirectoryBuffer, &igIGBFile_k_externalDirectoryBufferSize, &igIGBFile_k_previousResourceFilePath, &igIGBFile_k_alignmentBuffer, &igIGBFile_k_alignmentBufferSize, &igIGBFile_k_alignmentListInFile, &igIGBFile_k_alignmentCount, &igIGBFile_k_objectBufferPlace, &igIGBFile_k_memoryBufferPlace, &igIGBFile_k_chunkSize, &igIGBFile_k_chunk, &igIGBFile_k_chunkPlace, &igIGBFile_k_bufferPlace, &igIGBFile_k_bufferSize, &igIGBFile_k_memoryBytesCopied, &igIGBFile_k_bytesRemainingInChunk, &igIGBFile_k_hasCriticalFailure, &igIGBFile_k_autoReadFilePostProcessState, &igIGBFile_k_autoWriteFilePostProcessState, &igIGBFile_k_readFilePostProcessedState, &igIGBFile_k_temporaryMemoryPool, &igIGBFile_k_dataMemoryPool, &igIGBFile_k_objectMemoryPool, &igIGBFile_k_entryPool};
    static int offsets[] = {0x5C, 0x60, 0x64, 0x44, 0x48, 0x68, 0x6C, 0x70, 0x74, 0x78, 0x7C, 0x80, 0x84, 0x88, 0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD8, 0xDC, 0xE0, 0xE4, 0xE8, 0xEC, 0xF0, 0xF4, 0xF8, 0xFC, 0x100, 0x104, 0x4C, 0x50, 0x54, 0x108, 0x10C, 0x110, 0x111, 0x112, 0x113, 0x114, 0x118, 0x11C, 0x58};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    int index;
    igMemoryRefMetaField* field;
    igObjectRefMetaField* field2;
    igRawRefMetaField* field3;

    func_0015DB70(meta, factories, 61);
    field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046F798) {
        igObjectRefMetaField::registerClass();
    }
    field->_memType = D_0046F798;
    field->_memSize = 0;
    field->_persistent = false;
    field->_externalEnumStorage = &igIGBFile_k_data;
    func_0015DAA0(meta, index, field);
    field = (igMemoryRefMetaField*)func_0015DB50(meta, "_count");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    field->_persistent = false;
    field->_externalEnumStorage = &igIGBFile_k_count;
    func_0015DAA0(meta, index, field);
    field = (igMemoryRefMetaField*)func_0015DB50(meta, "_capacity");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    field->_persistent = false;
    field->_externalEnumStorage = &igIGBFile_k_capacity;
    func_0015DAA0(meta, index, field);
    func_0014CB20(func_0015DB30(meta, first), 0xfada);
    func_0014CB20(func_0015DB30(meta, first + 1), 6);
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igFile::_Meta) {
        igFile::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igFile::_Meta;
    field2->_persistent = false;
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 8);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 18);
    field3->_persistent = false;
    func_0014CB20(func_0015DB30(meta, first + 19), -1);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 21);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 22);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 23);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 24);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 25);
    if (!igMetaFieldList::_Meta) {
        igMetaFieldList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igMetaFieldList::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 26);
    if (!igMetaObjectList::_Meta) {
        igMetaObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igMetaObjectList::_Meta;
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 28);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 29);
    field2->_metaObject = igMetaField::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 30);
    field2->_metaObject = igMetaField::_Meta;
    func_0014CB20(func_0015DB30(meta, first + 36), -1);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 37);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    func_0016A420(func_0015DB30(meta, first + 39), NULL);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 40);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 42);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igIntList::_Meta;
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 44);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    func_0014CB20(func_0015DB30(meta, first + 46), -1);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 47);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field->_memType = D_00470450;
    func_0014CB20(func_0015DB30(meta, first + 50), -1);
    func_001375E0(func_0015DB30(meta, first + 54), true);
    func_001375E0(func_0015DB30(meta, first + 55), true);
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 57);
    field2->_metaObject = igMemoryPool::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 58);
    field2->_metaObject = igMemoryPool::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 59);
    field2->_metaObject = igMemoryPool::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 60);
    if (!igObjectList::_Meta) {
        igObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igObjectList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igIGBFileFv);
#endif

extern "C" void func_00126CE0() {
    func_00149B60();
}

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

void igFile::registerClass() {
    func_0015E780(arkRegister);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegister__6igFileFv);

#ifdef NON_MATCHING
igMetaField* igFile_k_fileName;
igMetaField* igFile_k_readMode;
igMetaField* igFile_k_openMode;
igMetaField* igFile_k_fileHandle;
igMetaField* igFile_k_optimalReadChunkSize;
igMetaField* igFile_k_optimalWriteChunkSize;
igMetaField* igFile_k_pageSize;
igMetaField* igFile_k_completeFilename;

void igFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_fileName", "_readMode", "_openMode", "_fileHandle", "_optimalReadChunkSize", "_optimalWriteChunkSize", "_pageSize", "_completeFilename"};
    static igMetaField** slots[] = {&igFile_k_fileName, &igFile_k_readMode, &igFile_k_openMode, &igFile_k_fileHandle, &igFile_k_optimalReadChunkSize, &igFile_k_optimalWriteChunkSize, &igFile_k_pageSize, &igFile_k_completeFilename};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28};
    static int readModeDefault = 0x0;
    static int openModeDefault = 0x0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igRawRefMetaField* field2;
    igStringMetaField* field3;

    func_0015DB70(meta, factories, 8);
    func_0016A420(func_0015DB30(meta, first), "DefaultFileName");
    {
        igEnumMetaField* field = (igEnumMetaField*)func_0015DB30(meta, first + 1);
        func_0013F9F0(field, &readModeDefault);
        field->_getMetaEnumFunction = func_00127670;
    }
    {
        igEnumMetaField* field = (igEnumMetaField*)func_0015DB30(meta, first + 2);
        func_0013F9F0(field, &openModeDefault);
        field->_getMetaEnumFunction = func_001276D0;
    }
    field2 = (igRawRefMetaField*)func_0015DB30(meta, first + 3);
    field2->_persistent = false;
    func_0014CB20(func_0015DB30(meta, first + 4), 0x100000);
    func_0014CB20(func_0015DB30(meta, first + 5), 0x100000);
    func_0014CB20(func_0015DB30(meta, first + 6), 0x1000);
    field3 = (igStringMetaField*)func_0015DB30(meta, first + 7);
    field3->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2File::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__6igFileFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igExternalInfoEntry_k_key;
igMetaField* igExternalInfoEntry_k_directoryIndex;
igMetaField* igExternalInfoEntry_k_infoName;

void igExternalInfoEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_key", "_directoryIndex", "_infoName"};
    static igMetaField** slots[] = {&igExternalInfoEntry_k_key, &igExternalInfoEntry_k_directoryIndex, &igExternalInfoEntry_k_infoName};
    static int offsets[] = {0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    func_0016A420(func_0015DB30(meta, first), NULL);
    func_0014CB20(func_0015DB30(meta, first + 1), -1);
    func_0016A420(func_0015DB30(meta, first + 2), NULL);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__19igExternalInfoEntryFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igExternalIndexedEntry_k_directoryIndex;
igMetaField* igExternalIndexedEntry_k_entryIndex;
igMetaField* igExternalIndexedEntry_k_entryType;
igMetaField* igExternalIndexedEntry_k_entryTypeIndex;
igMetaField* igExternalIndexedEntry_k_objectType;
igMetaField* igExternalIndexedEntry_k_objectTypeIndex;

void igExternalIndexedEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_directoryIndex", "_entryIndex", "_entryType", "_entryTypeIndex", "_objectType", "_objectTypeIndex"};
    static igMetaField** slots[] = {&igExternalIndexedEntry_k_directoryIndex, &igExternalIndexedEntry_k_entryIndex, &igExternalIndexedEntry_k_entryType, &igExternalIndexedEntry_k_entryTypeIndex, &igExternalIndexedEntry_k_objectType, &igExternalIndexedEntry_k_objectTypeIndex};
    static int offsets[] = {0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 6);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    field->_metaObject = igMetaObject::_Meta;
    field->_persistent = false;
    func_0014CB20(func_0015DB30(meta, first + 3), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    field->_metaObject = igMetaObject::_Meta;
    field->_persistent = false;
    func_0014CB20(func_0015DB30(meta, first + 5), -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__22igExternalIndexedEntryFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igExternalDirEntry_k_ref;
igMetaField* igExternalDirEntry_k_directoryName;
igMetaField* igExternalDirEntry_k_entryName;
igMetaField* igExternalDirEntry_k_entryIndex;
igMetaField* igExternalDirEntry_k_externalFilePath;

void igExternalDirEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_directoryName", "_entryName", "_entryIndex", "_externalFilePath"};
    static igMetaField** slots[] = {&igExternalDirEntry_k_directoryName, &igExternalDirEntry_k_entryName, &igExternalDirEntry_k_entryIndex, &igExternalDirEntry_k_externalFilePath};
    static int offsets[] = {0x1C, 0x20, 0x24, 0x28};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    int index;
    __internalObjectList* list;
    igObjectRefMetaField* field;
    igStringMetaField* field2;

    func_0015DB70(meta, factories, 4);
    list = meta->_metaFields;
    index = list->indexOf(func_0015DB50(meta, "_ref"));
    field = (igObjectRefMetaField*)func_0011EDB0(func_001523F0());
    func_0015C3A0(field, "_ref", &igExternalDirEntry_k_ref, 0x18, meta);
    field->_metaObject = igObject::_Meta;
    field->_persistent = false;
    field->_externalEnumStorage = &igExternalDirEntry_k_ref;
    func_0015DAA0(meta, index, field);
    func_0016A420(func_0015DB30(meta, first), "Intrinsic");
    func_0016A420(func_0015DB30(meta, first + 1), "default");
    field2 = (igStringMetaField*)func_0015DB30(meta, first + 3);
    func_0016A420(field2, "");
    field2->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igExternalDirEntryFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igEventTracker_k_flags;
igMetaField* igEventTracker_k_eventTypeFilterFlags;
igMetaField* igEventTracker_k_markerTypeFilterFlags;
igMetaField* igEventTracker_k_notificationTypeFilterFlags;
igMetaField* igEventTracker_k_notificationCodeFilterFlags;
igMetaField* igEventTracker_k_capacity;
igMetaField* igEventTracker_k_count;
igMetaField* igEventTracker_k_detachAllocationsCounter;
igMetaField* igEventTracker_k_names;
igMetaField* igEventTracker_k_groups;
igMetaField* igEventTracker_k_classNames;
igMetaField* igEventTracker_k_memberNames;
igMetaField* igEventTracker_k_annotations;
igMetaField* igEventTracker_k_sourceFileNames;
igMetaField* igEventTracker_k_callStacks;
igMetaField* igEventTracker_k_locations;
igMetaField* igEventTracker_k_eventRecords;
igMetaField* igEventTracker_k_hashIndex;
igMetaField* igEventTracker_k_codeReferenceAddress;
igMetaField* igEventTracker_k_callStackTracer;
igMetaField* igEventTracker_k_eventFormatOffsets;
igMetaField* igEventTracker_k_defaultMemoryEventFormat;
igMetaField* igEventTracker_k_eventTypeNameOffsets;
igMetaField* igEventTracker_k_markerTypeNameOffsets;
igMetaField* igEventTracker_k_notificationTypeNameOffsets;
igMetaField* igEventTracker_k_notificationCodeNameOffsets;
igMetaField* igEventTracker_k_formatBuffer;
igMetaField* igEventTracker_k_eventTag;
igMetaField* igEventTracker_k_eventTagOffset;
igMetaField* igEventTracker_k_eventClassName;
igMetaField* igEventTracker_k_eventClassNameOffset;
igMetaField* igEventTracker_k_lock;

void igEventTracker::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igCharArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igCharArrayMetaField::instantiateFromPool, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)igCharArrayMetaField::instantiateFromPool, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_flags", "_eventTypeFilterFlags", "_markerTypeFilterFlags", "_notificationTypeFilterFlags", "_notificationCodeFilterFlags", "_capacity", "_count", "_detachAllocationsCounter", "_names", "_groups", "_classNames", "_memberNames", "_annotations", "_sourceFileNames", "_callStacks", "_locations", "_eventRecords", "_hashIndex", "_codeReferenceAddress", "_callStackTracer", "_eventFormatOffsets", "_defaultMemoryEventFormat", "_eventTypeNameOffsets", "_markerTypeNameOffsets", "_notificationTypeNameOffsets", "_notificationCodeNameOffsets", "_formatBuffer", "_eventTag", "_eventTagOffset", "_eventClassName", "_eventClassNameOffset", "_lock"};
    static igMetaField** slots[] = {&igEventTracker_k_flags, &igEventTracker_k_eventTypeFilterFlags, &igEventTracker_k_markerTypeFilterFlags, &igEventTracker_k_notificationTypeFilterFlags, &igEventTracker_k_notificationCodeFilterFlags, &igEventTracker_k_capacity, &igEventTracker_k_count, &igEventTracker_k_detachAllocationsCounter, &igEventTracker_k_names, &igEventTracker_k_groups, &igEventTracker_k_classNames, &igEventTracker_k_memberNames, &igEventTracker_k_annotations, &igEventTracker_k_sourceFileNames, &igEventTracker_k_callStacks, &igEventTracker_k_locations, &igEventTracker_k_eventRecords, &igEventTracker_k_hashIndex, &igEventTracker_k_codeReferenceAddress, &igEventTracker_k_callStackTracer, &igEventTracker_k_eventFormatOffsets, &igEventTracker_k_defaultMemoryEventFormat, &igEventTracker_k_eventTypeNameOffsets, &igEventTracker_k_markerTypeNameOffsets, &igEventTracker_k_notificationTypeNameOffsets, &igEventTracker_k_notificationCodeNameOffsets, &igEventTracker_k_formatBuffer, &igEventTracker_k_eventTag, &igEventTracker_k_eventTagOffset, &igEventTracker_k_eventClassName, &igEventTracker_k_eventClassNameOffset, &igEventTracker_k_lock};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0xDC, 0xE0, 0x160, 0x1E0, 0x220, 0x320, 0x2324, 0x2424, 0x2428, 0x2528, 0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igIntMetaField* field;
    igObjectRefMetaField* field2;
    igIntArrayMetaField* field3;
    igStringMetaField* field4;
    igCharArrayMetaField* field5;

    func_0015DB70(meta, factories, 32);
    func_0016DF50(func_0015DB30(meta, first + 1), -1);
    func_0016DF50(func_0015DB30(meta, first + 2), -1);
    func_0016DF50(func_0015DB30(meta, first + 3), -1);
    func_0016DF50(func_0015DB30(meta, first + 4), -1);
    field = (igIntMetaField*)func_0015DB30(meta, first + 7);
    field->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igStringTable::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igStringTable::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igStringTable::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 11);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igStringTable::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igStringTable::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igStringTable::_Meta) {
        igStringTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igStringTable::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 14);
    if (!igCallStackTable::_Meta) {
        igCallStackTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igCallStackTable::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 15);
    if (!igLocationTable::_Meta) {
        igLocationTable::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igLocationTable::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 16);
    if (!igCharListNoClean::_Meta) {
        igCharListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igCharListNoClean::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 17);
    if (!igIntListNoClean::_Meta) {
        igIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igIntListNoClean::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 19);
    if (!igCallStackTracer::_Meta) {
        igCallStackTracer::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igCallStackTracer::_Meta;
    field2->_construct = true;
    field2->_persistent = false;
    field3 = (igIntArrayMetaField*)func_0015DB30(meta, first + 20);
    field3->_num = 32;
    field4 = (igStringMetaField*)func_0015DB30(meta, first + 21);
    func_0016A420(field4, NULL);
    field4->_refCounted = false;
    field4->_persistent = false;
    field3 = (igIntArrayMetaField*)func_0015DB30(meta, first + 22);
    field3->_num = 32;
    field3 = (igIntArrayMetaField*)func_0015DB30(meta, first + 23);
    field3->_num = 32;
    field3 = (igIntArrayMetaField*)func_0015DB30(meta, first + 24);
    field3->_num = 16;
    field3 = (igIntArrayMetaField*)func_0015DB30(meta, first + 25);
    field3->_num = 64;
    field5 = (igCharArrayMetaField*)func_0015DB30(meta, first + 26);
    field5->_num = 0x2004;
    field5->_persistent = false;
    field5 = (igCharArrayMetaField*)func_0015DB30(meta, first + 27);
    field5->_num = 0x100;
    field5->_persistent = false;
    field = (igIntMetaField*)func_0015DB30(meta, first + 28);
    func_0014CB20(field, -1);
    field->_persistent = false;
    field5 = (igCharArrayMetaField*)func_0015DB30(meta, first + 29);
    field5->_num = 0x100;
    field5->_persistent = false;
    field = (igIntMetaField*)func_0015DB30(meta, first + 30);
    func_0014CB20(field, -1);
    field->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 31);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igSemaphore::_Meta;
    field2->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__14igEventTrackerFv);
#endif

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

extern "C" void func_00128E10() {
    func_0013FB70();
}

extern "C" void func_00128E20() {
    func_0013FB80();
}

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

#ifdef NON_MATCHING
igMetaField* igEnumMetaField_k_getMetaEnumFunction;

void igEnumMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011D500};
    static const char* names[] = {"_getMetaEnumFunction"};
    static igMetaField** slots[] = {&igEnumMetaField_k_getMetaEnumFunction};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igRawRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igRawRefMetaField*)func_0015DB30(meta, first);
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igEnumMetaFieldFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDriverDatabase_k_currentProperties;
igMetaField* igDriverDatabase_k_subPropertyNames;
igMetaField* igDriverDatabase_k_subPropertyValues;
igMetaField* igDriverDatabase_k_overrideSource;
igMetaField* igDriverDatabase_k_overrideSourceSection;
igMetaField* igDriverDatabase_k_overrideMode;
igMetaField* igDriverDatabase_k_databaseFile;
igMetaField* igDriverDatabase_k_databaseFileName;
igMetaField* igDriverDatabase_k_rawDatabase;
igMetaField* igDriverDatabase_k_currentLine;
igMetaField* igDriverDatabase_k_verbose;
igMetaField* igDriverDatabase_k_dbIndex;

void igDriverDatabase::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011D500};
    static const char* names[] = {"_currentProperties", "_subPropertyNames", "_subPropertyValues", "_overrideSource", "_overrideSourceSection", "_overrideMode", "_databaseFile", "_databaseFileName", "_rawDatabase", "_currentLine", "_verbose", "_dbIndex"};
    static igMetaField** slots[] = {&igDriverDatabase_k_currentProperties, &igDriverDatabase_k_subPropertyNames, &igDriverDatabase_k_subPropertyValues, &igDriverDatabase_k_overrideSource, &igDriverDatabase_k_overrideSourceSection, &igDriverDatabase_k_overrideMode, &igDriverDatabase_k_databaseFile, &igDriverDatabase_k_databaseFileName, &igDriverDatabase_k_rawDatabase, &igDriverDatabase_k_currentLine, &igDriverDatabase_k_verbose, &igDriverDatabase_k_dbIndex};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34};
    static int overrideModeDefault = 0x0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field2;
    igIntMetaField* field3;
    igBoolMetaField* field4;
    igRawRefMetaField* field5;

    func_0015DB70(meta, factories, 12);
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
        if (!igStringObjList::_Meta) {
            igStringObjList::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igStringObjList::_Meta;
        field->_construct = true;
    }
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
        if (!igStringRefListList::_Meta) {
            igStringRefListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igStringRefListList::_Meta;
        field->_construct = true;
    }
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
        if (!igStringRefListList::_Meta) {
            igStringRefListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igStringRefListList::_Meta;
        field->_construct = true;
    }
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
        if (!igRegistry::_Meta) {
            igRegistry::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igRegistry::_Meta;
    }
    func_0014CB20(func_0015DB30(meta, first + 4), -1);
    field2 = (igEnumMetaField*)func_0015DB30(meta, first + 5);
    func_0013F9F0(field2, &overrideModeDefault);
    field2->_getMetaEnumFunction = func_001295E0;
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
        if (!igFile::_Meta) {
            igFile::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igFile::_Meta;
        field->_persistent = false;
        field->_deepCopyMethod = 3;
        field->_shallowCopyMethod = 3;
    }
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
        if (!igStringObj::_Meta) {
            igStringObj::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igStringObj::_Meta;
        field->_construct = true;
        field->_persistent = false;
        field->_deepCopyMethod = 3;
        field->_shallowCopyMethod = 3;
    }
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
        if (!igStringObj::_Meta) {
            igStringObj::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igStringObj::_Meta;
        field->_construct = true;
        field->_persistent = false;
        field->_deepCopyMethod = 3;
        field->_shallowCopyMethod = 3;
        field3 = (igIntMetaField*)func_0015DB30(meta, first + 9);
        field3->_persistent = false;
        field3->_deepCopyMethod = 3;
        field3->_shallowCopyMethod = 3;
        field4 = (igBoolMetaField*)func_0015DB30(meta, first + 10);
        field4->_persistent = false;
        field5 = (igRawRefMetaField*)func_0015DB30(meta, first + 11);
        field5->_persistent = false;
        field5->_deepCopyMethod = 3;
        field5->_shallowCopyMethod = 3;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igDriverDatabaseFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDirectory_k_name;
igMetaField* igDirectory_k_externalDirectoryList;
igMetaField* igDirectory_k_infoList;
igMetaField* igDirectory_k_managingResource;
igMetaField* igDirectory_k_loadPendingState;
igMetaField* igDirectory_k_validState;
igMetaField* igDirectory_k_compatibleState;
igMetaField* igDirectory_k_loadedRefCount;
igMetaField* igDirectory_k_metaFieldPerObjectIndices;
igMetaField* igDirectory_k_concreteState;
igMetaField* igDirectory_k_sharingState;
igMetaField* igDirectory_k_trackUniqueEntries;
igMetaField* igDirectory_k_uniqueEntryList;
igMetaField* igDirectory_k_refList;
igMetaField* igDirectory_k_autoWriteFilePreProcessState;

void igDirectory::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_name", "_externalDirectoryList", "_infoList", "_managingResource", "_loadPendingState", "_validState", "_compatibleState", "_loadedRefCount", "_metaFieldPerObjectIndices", "_concreteState", "_sharingState", "_trackUniqueEntries", "_uniqueEntryList", "_refList", "_autoWriteFilePreProcessState"};
    static igMetaField** slots[] = {&igDirectory_k_name, &igDirectory_k_externalDirectoryList, &igDirectory_k_infoList, &igDirectory_k_managingResource, &igDirectory_k_loadPendingState, &igDirectory_k_validState, &igDirectory_k_compatibleState, &igDirectory_k_loadedRefCount, &igDirectory_k_metaFieldPerObjectIndices, &igDirectory_k_concreteState, &igDirectory_k_sharingState, &igDirectory_k_trackUniqueEntries, &igDirectory_k_uniqueEntryList, &igDirectory_k_refList, &igDirectory_k_autoWriteFilePreProcessState};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x30, 0x31, 0x32, 0x34, 0x3C, 0x38, 0x24, 0x25, 0x28, 0x2C, 0x40};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igStringMetaField* field;
    igObjectRefMetaField* field2;

    func_0015DB70(meta, factories, 15);
    field = (igStringMetaField*)func_0015DB30(meta, first);
    func_0016A420(field, NULL);
    field->_destruct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igDirectoryList::_Meta) {
        igDirectoryList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igDirectoryList::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igInfoList::_Meta) {
        igInfoList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igInfoList::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igResource::_Meta) {
        igResource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igResource::_Meta;
    field2->_refCounted = false;
    func_001375E0(func_0015DB30(meta, first + 5), true);
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igShortListList::_Meta) {
        igShortListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igShortListList::_Meta;
    func_001375E0(func_0015DB30(meta, first + 10), true);
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    if (!igDirectory::_Meta) {
        igDirectory::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igDirectory::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igPointerList::_Meta) {
        igPointerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igPointerList::_Meta;
    func_001375E0(func_0015DB30(meta, first + 14), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igDirectoryFv);
#endif

extern "C" void func_0012AA20() {
    func_0013AFD0();
}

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

#ifdef NON_MATCHING
igMetaField* igDirEntry_k_index;
igMetaField* igDirEntry_k_resolveMethod;
igMetaField* igDirEntry_k_refType;
igMetaField* igDirEntry_k_ref;

void igDirEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_0011D500};
    static const char* names[] = {"_index", "_resolveMethod", "_refType", "_ref"};
    static igMetaField** slots[] = {&igDirEntry_k_index, &igDirEntry_k_resolveMethod, &igDirEntry_k_refType, &igDirEntry_k_ref};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18};
    static int resolveMethodDefault = 0x0;
    static int refTypeDefault = 0x0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 4);
    {
        igIntMetaField* field = (igIntMetaField*)func_0015DB30(meta, first);
        func_0014CB20(field, -1);
        field->_persistent = false;
    }
    {
        igEnumMetaField* field = (igEnumMetaField*)func_0015DB30(meta, first + 1);
        func_0013F9F0(field, &resolveMethodDefault);
        field->_persistent = false;
        field->_getMetaEnumFunction = func_0012AA90;
    }
    {
        igEnumMetaField* field = (igEnumMetaField*)func_0015DB30(meta, first + 2);
        func_0013F9F0(field, &refTypeDefault);
        field->_persistent = false;
        field->_getMetaEnumFunction = func_0012AA30;
    }
    {
        igRawRefMetaField* field = (igRawRefMetaField*)func_0015DB30(meta, first + 3);
        field->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igDirEntryFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igDataList_k_count;
igMetaField* igDataList_k_capacity;
igMetaField* igDataList_k_data;

void igDataList::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00121250};
    static const char* names[] = {"_count", "_capacity", "_data"};
    static igMetaField** slots[] = {&igDataList_k_count, &igDataList_k_capacity, &igDataList_k_data};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 2);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    field->_memType = D_0046F3F0;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igDataListFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igIntList_k_data;

void igIntList::arkRegisterFields() {
    igMetaObject* meta = _Meta;
    int index;
    igMemoryRefMetaField* field;

    field = (igMemoryRefMetaField*)func_0015DB50(meta, "_data");
    index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    if (!D_0046FCC8) {
        igIntMetaField::registerClass();
    }
    field->_memType = D_0046FCC8;
    field->_memSize = 0;
    field->_externalEnumStorage = &igIntList_k_data;
    func_0015DAA0(meta, index, field);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igIntListFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igContextExtInfo_k_pMeta;
igMetaField* igContextExtInfo_k_pName;
igMetaField* igContextExtInfo_k_pVendorName;

void igContextExtInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_00121250};
    static const char* names[] = {"_pMeta", "_pName", "_pVendorName"};
    static igMetaField** slots[] = {&igContextExtInfo_k_pMeta, &igContextExtInfo_k_pName, &igContextExtInfo_k_pVendorName};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igStringMetaField* field2;
    igMemoryRefMetaField* field3;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    field->_metaObject = igMetaObject::_Meta;
    field2 = (igStringMetaField*)func_0015DB30(meta, first + 1);
    func_0016A420(field2, NULL);
    field2->_destruct = true;
    field3 = (igMemoryRefMetaField*)func_0015DB30(meta, first + 2);
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    field3->_memType = D_00470450;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igContextExtInfoFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igContext_k_pExtList;
igMetaField* igContext_k_iNumExts;
igMetaField* igContext_k_pExtInstances;

void igContext::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_pExtList", "_iNumExts", "_pExtInstances"};
    static igMetaField** slots[] = {&igContext_k_pExtList, &igContext_k_iNumExts, &igContext_k_pExtInstances};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
        if (!igContextExtInfoList::_Meta) {
            igContextExtInfoList::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igContextExtInfoList::_Meta;
    }
    {
        igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
        if (!igContextExtList::_Meta) {
            igContextExtList::_Meta = func_00120590(D_00470908->_metaObjectPool);
        }
        field->_metaObject = igContextExtList::_Meta;
        field->_construct = true;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igContextFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igCompoundMetaField_k_fieldList;

void igCompoundMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_fieldList"};
    static igMetaField** slots[] = {&igCompoundMetaField_k_fieldList};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igMetaFieldList::_Meta) {
        igMetaFieldList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMetaFieldList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__19igCompoundMetaFieldFv);
#endif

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

extern "C" void func_0012F220(igMetaFieldList* list) {
}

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

#ifdef NON_MATCHING
igMetaField* igCallStackTable_k_capacity;
igMetaField* igCallStackTable_k_hashCapacity;
igMetaField* igCallStackTable_k_callStacks;
igMetaField* igCallStackTable_k_hashIndex;

void igCallStackTable::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_capacity", "_hashCapacity", "_callStacks", "_hashIndex"};
    static igMetaField** slots[] = {&igCallStackTable_k_capacity, &igCallStackTable_k_hashCapacity, &igCallStackTable_k_callStacks, &igCallStackTable_k_hashIndex};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 4);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igUnsignedIntListNoClean::_Meta) {
        igUnsignedIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntListNoClean::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igIntListNoClean::_Meta) {
        igIntListNoClean::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntListNoClean::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__16igCallStackTableFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igAliasMemoryPool_k_poolIndex;
igMetaField* igAliasMemoryPool_k_allocedBytes;
igMetaField* igAliasMemoryPool_k_nAllocs;
igMetaField* igAliasMemoryPool_k_nFrees;
igMetaField* igAliasMemoryPool_k_maxSize;
igMetaField* igAliasMemoryPool_k_eventTracker;
igMetaField* igAliasMemoryPool_k_allocedBytesHigh;
igMetaField* igAliasMemoryPool_k_netAllocsHigh;
igMetaField* igAliasMemoryPool_k_isActive;
igMetaField* igAliasMemoryPool_k_isReassignable;
igMetaField* igAliasMemoryPool_k_allocationLock;
igMetaField* igAliasMemoryPool_k_elementSize;
igMetaField* igAliasMemoryPool_k_alignment;
igMetaField* igAliasMemoryPool_k_aliasedMemoryPool;

void igAliasMemoryPool::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00116CD0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_poolIndex", "_allocedBytes", "_nAllocs", "_nFrees", "_maxSize", "_eventTracker", "_allocedBytesHigh", "_netAllocsHigh", "_isActive", "_isReassignable", "_allocationLock", "_elementSize", "_alignment", "_aliasedMemoryPool"};
    static igMetaField** slots[] = {&igAliasMemoryPool_k_poolIndex, &igAliasMemoryPool_k_allocedBytes, &igAliasMemoryPool_k_nAllocs, &igAliasMemoryPool_k_nFrees, &igAliasMemoryPool_k_maxSize, &igAliasMemoryPool_k_eventTracker, &igAliasMemoryPool_k_allocedBytesHigh, &igAliasMemoryPool_k_netAllocsHigh, &igAliasMemoryPool_k_isActive, &igAliasMemoryPool_k_isReassignable, &igAliasMemoryPool_k_allocationLock, &igAliasMemoryPool_k_elementSize, &igAliasMemoryPool_k_alignment, &igAliasMemoryPool_k_aliasedMemoryPool};
    static int offsets[] = {0x10, 0x18, 0x20, 0x24, 0x28, 0x30, 0x38, 0x40, 0x8, 0x9, 0xC, 0x44, 0x48, 0x4C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 14);
    func_0014CB20(func_0015DB30(meta, first), -1);
    func_0016E130(func_0015DB30(meta, first + 4), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igEventTracker::_Meta) {
        igEventTracker::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igEventTracker::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSemaphore::_Meta;
    func_0016E2D0(func_0015DB30(meta, first + 12), 8);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    field->_metaObject = igMemoryPool::_Meta;
    field->_construct = false;
    field->_destruct = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igMemoryPool::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igAliasMemoryPoolFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igArenaMemoryPool_k_arenaState;
igMetaField* igArenaMemoryPool_k_rawMemory;
igMetaField* igArenaMemoryPool_k_isAlchemyMemory;
igMetaField* igArenaMemoryPool_k_allocedBytes;
igMetaField* igArenaMemoryPool_k_allocedBytesWithOverhead;
igMetaField* igArenaMemoryPool_k_systemAllocated;
igMetaField* igArenaMemoryPool_k_elementSize;
igMetaField* igArenaMemoryPool_k_nAllocs;
igMetaField* igArenaMemoryPool_k_nFrees;
igMetaField* igArenaMemoryPool_k_maxSize;
igMetaField* igArenaMemoryPool_k_size;
igMetaField* igArenaMemoryPool_k_preSize;
igMetaField* igArenaMemoryPool_k_alignment;
igMetaField* igArenaMemoryPool_k_eventTracker;
igMetaField* igArenaMemoryPool_k_isActive;
igMetaField* igArenaMemoryPool_k_allocationLock;
igMetaField* igArenaMemoryPool_k_poolIndex;
igMetaField* igArenaMemoryPool_k_heapIntegrityCheckLevel;
igMetaField* igArenaMemoryPool_k_messageLevel;
igMetaField* igArenaMemoryPool_k_poolOptionFlags;
igMetaField* igArenaMemoryPool_k_poolPreSized;
igMetaField* igArenaMemoryPool_k_allocedBytesHigh;
igMetaField* igArenaMemoryPool_k_allocedBytesHighWithOverhead;
igMetaField* igArenaMemoryPool_k_netAllocsHigh;
igMetaField* igArenaMemoryPool_k_smallestChunkSize;
igMetaField* igArenaMemoryPool_k_highestAddress;

void igArenaMemoryPool::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igStructMetaField::instantiateFromPool, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00116CD0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_0011D500};
    static const char* names[] = {"_arenaState", "_rawMemory", "_isAlchemyMemory", "_allocedBytes", "_allocedBytesWithOverhead", "_systemAllocated", "_elementSize", "_nAllocs", "_nFrees", "_maxSize", "_size", "_preSize", "_alignment", "_eventTracker", "_isActive", "_allocationLock", "_poolIndex", "_heapIntegrityCheckLevel", "_messageLevel", "_poolOptionFlags", "_poolPreSized", "_allocedBytesHigh", "_allocedBytesHighWithOverhead", "_netAllocsHigh", "_smallestChunkSize", "_highestAddress"};
    static igMetaField** slots[] = {&igArenaMemoryPool_k_arenaState, &igArenaMemoryPool_k_rawMemory, &igArenaMemoryPool_k_isAlchemyMemory, &igArenaMemoryPool_k_allocedBytes, &igArenaMemoryPool_k_allocedBytesWithOverhead, &igArenaMemoryPool_k_systemAllocated, &igArenaMemoryPool_k_elementSize, &igArenaMemoryPool_k_nAllocs, &igArenaMemoryPool_k_nFrees, &igArenaMemoryPool_k_maxSize, &igArenaMemoryPool_k_size, &igArenaMemoryPool_k_preSize, &igArenaMemoryPool_k_alignment, &igArenaMemoryPool_k_eventTracker, &igArenaMemoryPool_k_isActive, &igArenaMemoryPool_k_allocationLock, &igArenaMemoryPool_k_poolIndex, &igArenaMemoryPool_k_heapIntegrityCheckLevel, &igArenaMemoryPool_k_messageLevel, &igArenaMemoryPool_k_poolOptionFlags, &igArenaMemoryPool_k_poolPreSized, &igArenaMemoryPool_k_allocedBytesHigh, &igArenaMemoryPool_k_allocedBytesHighWithOverhead, &igArenaMemoryPool_k_netAllocsHigh, &igArenaMemoryPool_k_smallestChunkSize, &igArenaMemoryPool_k_highestAddress};
    static int offsets[] = {0xC, 0x18, 0x1C, 0x20, 0x28, 0x30, 0x38, 0x3C, 0x40, 0x48, 0x50, 0x58, 0x5C, 0x60, 0x10, 0x14, 0x64, 0x68, 0x6C, 0x70, 0x74, 0x78, 0x80, 0x88, 0x8C, 0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igStructMetaField* field;
    igObjectRefMetaField* field2;
    igEnumMetaField* field3;
    int value1;
    int value2;

    func_0015DB70(meta, factories, 26);
    field = (igStructMetaField*)func_0015DB30(meta, first);
    field->_size = 4;
    field->_resetMethod = 3;
    field->_persistent = false;
    func_0016E130(func_0015DB30(meta, first + 9), -1);
    func_0016E2D0(func_0015DB30(meta, first + 12), 8);
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igEventTracker::_Meta) {
        igEventTracker::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igEventTracker::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 15);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igSemaphore::_Meta;
    func_0014CB20(func_0015DB30(meta, first + 16), -1);
    field3 = (igEnumMetaField*)func_0015DB30(meta, first + 17);
    value1 = D_00470B40;
    func_0013F9F0(field3, &value1);
    field3->_getMetaEnumFunction = func_00130B50;
    field3 = (igEnumMetaField*)func_0015DB30(meta, first + 18);
    value2 = D_003F0420;
    func_0013F9F0(field3, &value2);
    field3->_getMetaEnumFunction = func_00130AF0;
    func_0016DF50(func_0015DB30(meta, first + 24), 16);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igMemoryPool::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igArenaMemoryPoolFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igStackMemoryPool_k_poolIndex;
igMetaField* igStackMemoryPool_k_alignment;
igMetaField* igStackMemoryPool_k_rawMemory;
igMetaField* igStackMemoryPool_k_totalSize;
igMetaField* igStackMemoryPool_k_elementSize;
igMetaField* igStackMemoryPool_k_stackPtr;
igMetaField* igStackMemoryPool_k_nextInt;
igMetaField* igStackMemoryPool_k_isActive;
igMetaField* igStackMemoryPool_k_isAlchemyMemory;
igMetaField* igStackMemoryPool_k_eventTracker;

void igStackMemoryPool::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00116CD0, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_poolIndex", "_alignment", "_rawMemory", "_totalSize", "_elementSize", "_stackPtr", "_nextInt", "_isActive", "_isAlchemyMemory", "_eventTracker"};
    static igMetaField** slots[] = {&igStackMemoryPool_k_poolIndex, &igStackMemoryPool_k_alignment, &igStackMemoryPool_k_rawMemory, &igStackMemoryPool_k_totalSize, &igStackMemoryPool_k_elementSize, &igStackMemoryPool_k_stackPtr, &igStackMemoryPool_k_nextInt, &igStackMemoryPool_k_isActive, &igStackMemoryPool_k_isAlchemyMemory, &igStackMemoryPool_k_eventTracker};
    static int offsets[] = {0x28, 0x8, 0xC, 0x10, 0x18, 0x1C, 0x20, 0x24, 0x25, 0x2C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 10);
    func_0014CB20(func_0015DB30(meta, first), -1);
    func_0016E2D0(func_0015DB30(meta, first + 1), 4);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igEventTracker::_Meta) {
        igEventTracker::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igEventTracker::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__17igStackMemoryPoolFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igProgramFile_k_fileName;
igMetaField* igProgramFile_k_file;

void igProgramFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011AAF0, (igMetaFieldFactory)func_0011EDB0};
    static const char* names[] = {"_fileName", "_file"};
    static igMetaField** slots[] = {&igProgramFile_k_fileName, &igProgramFile_k_file};
    static int offsets[] = {0x8, 0xC};
    _Meta->_persistent = false;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igStringMetaField* field;
    igObjectRefMetaField* field2;

    func_0015DB70(meta, factories, 2);
    field = (igStringMetaField*)func_0015DB30(meta, first);
    field->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igFile::_Meta) {
        igFile::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igFile::_Meta;
    field2->_construct = false;
    field2->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igElfFile::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__13igProgramFileFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igElfFile_k_header;
igMetaField* igElfFile_k_sectionHeaderStringTableSize;
igMetaField* igElfFile_k_sectionHeaderStringTable;
igMetaField* igElfFile_k_sectionHeaderCount;
igMetaField* igElfFile_k_sectionHeaders;
igMetaField* igElfFile_k_symbolStringTableSize;
igMetaField* igElfFile_k_symbolStringTable;
igMetaField* igElfFile_k_symbolCount;
igMetaField* igElfFile_k_symbols;

void igElfFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igStructMetaField::instantiateFromPool, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)igStructMetaField::instantiateFromPool, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)igStructMetaField::instantiateFromPool, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)igStructMetaField::instantiateFromPool, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)igStructMetaField::instantiateFromPool};
    static const char* names[] = {"_header", "_sectionHeaderStringTableSize", "_sectionHeaderStringTable", "_sectionHeaderCount", "_sectionHeaders", "_symbolStringTableSize", "_symbolStringTable", "_symbolCount", "_symbols"};
    static igMetaField** slots[] = {&igElfFile_k_header, &igElfFile_k_sectionHeaderStringTableSize, &igElfFile_k_sectionHeaderStringTable, &igElfFile_k_sectionHeaderCount, &igElfFile_k_sectionHeaders, &igElfFile_k_symbolStringTableSize, &igElfFile_k_symbolStringTable, &igElfFile_k_symbolCount, &igElfFile_k_symbols};
    static int offsets[] = {0x10, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60};
    _Meta->_persistent = false;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igStructMetaField* field;
    igIntMetaField* field2;

    func_0015DB70(meta, factories, 9);
    field = (igStructMetaField*)func_0015DB30(meta, first);
    field->_size = 52;
    field->_persistent = false;
    field2 = (igIntMetaField*)func_0015DB30(meta, first + 1);
    field2->_persistent = false;
    field = (igStructMetaField*)func_0015DB30(meta, first + 2);
    field->_size = 4;
    field->_persistent = false;
    field2 = (igIntMetaField*)func_0015DB30(meta, first + 3);
    field2->_persistent = false;
    field = (igStructMetaField*)func_0015DB30(meta, first + 4);
    field->_size = 4;
    field->_persistent = false;
    field2 = (igIntMetaField*)func_0015DB30(meta, first + 5);
    field2->_persistent = false;
    field = (igStructMetaField*)func_0015DB30(meta, first + 6);
    field->_size = 4;
    field->_persistent = false;
    field2 = (igIntMetaField*)func_0015DB30(meta, first + 7);
    field2->_persistent = false;
    field = (igStructMetaField*)func_0015DB30(meta, first + 8);
    field->_size = 4;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__9igElfFileFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igMallocMemoryPool_k_poolIndex;
igMetaField* igMallocMemoryPool_k_allocedBytes;
igMetaField* igMallocMemoryPool_k_allocedBytesWithOverhead;
igMetaField* igMallocMemoryPool_k_elementSize;
igMetaField* igMallocMemoryPool_k_nAllocs;
igMetaField* igMallocMemoryPool_k_nFrees;
igMetaField* igMallocMemoryPool_k_maxSize;
igMetaField* igMallocMemoryPool_k_size;
igMetaField* igMallocMemoryPool_k_alignment;
igMetaField* igMallocMemoryPool_k_eventTracker;
igMetaField* igMallocMemoryPool_k_isActive;
igMetaField* igMallocMemoryPool_k_allocationLock;
igMetaField* igMallocMemoryPool_k_messageLevel;
igMetaField* igMallocMemoryPool_k_allocedBytesHigh;
igMetaField* igMallocMemoryPool_k_allocedBytesHighWithOverhead;
igMetaField* igMallocMemoryPool_k_netAllocsHigh;

void igMallocMemoryPool::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_00116CD0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_00128E30, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001173B0, (igMetaFieldFactory)func_001252B0};
    static const char* names[] = {"_poolIndex", "_allocedBytes", "_allocedBytesWithOverhead", "_elementSize", "_nAllocs", "_nFrees", "_maxSize", "_size", "_alignment", "_eventTracker", "_isActive", "_allocationLock", "_messageLevel", "_allocedBytesHigh", "_allocedBytesHighWithOverhead", "_netAllocsHigh"};
    static igMetaField** slots[] = {&igMallocMemoryPool_k_poolIndex, &igMallocMemoryPool_k_allocedBytes, &igMallocMemoryPool_k_allocedBytesWithOverhead, &igMallocMemoryPool_k_elementSize, &igMallocMemoryPool_k_nAllocs, &igMallocMemoryPool_k_nFrees, &igMallocMemoryPool_k_maxSize, &igMallocMemoryPool_k_size, &igMallocMemoryPool_k_alignment, &igMallocMemoryPool_k_eventTracker, &igMallocMemoryPool_k_isActive, &igMallocMemoryPool_k_allocationLock, &igMallocMemoryPool_k_messageLevel, &igMallocMemoryPool_k_allocedBytesHigh, &igMallocMemoryPool_k_allocedBytesHighWithOverhead, &igMallocMemoryPool_k_netAllocsHigh};
    static int offsets[] = {0x10, 0x18, 0x20, 0x28, 0x2C, 0x30, 0x38, 0x40, 0x48, 0x4C, 0x8, 0xC, 0x50, 0x58, 0x60, 0x68};
    static int messageLevelDefault = 0x1;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* field2;

    func_0015DB70(meta, factories, 16);
    func_0014CB20(func_0015DB30(meta, first), -1);
    func_0016E130(func_0015DB30(meta, first + 6), -1);
    func_0016E2D0(func_0015DB30(meta, first + 8), 4);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igEventTracker::_Meta) {
        igEventTracker::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igEventTracker::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 11);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSemaphore::_Meta;
    field2 = (igEnumMetaField*)func_0015DB30(meta, first + 12);
    func_0013F9F0(field2, &messageLevelDefault);
    field2->_getMetaEnumFunction = func_00131A60;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igMemoryPool::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__18igMallocMemoryPoolFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igStandardQueue_k_insertLock;
igMetaField* igStandardQueue_k_removeLock;
igMetaField* igStandardQueue_k_queueSema;
igMetaField* igStandardQueue_k_capacity;
igMetaField* igStandardQueue_k_insertElement;
igMetaField* igStandardQueue_k_removeElement;
igMetaField* igStandardQueue_k_data;
igMetaField* igStandardQueue_k_maxCapacity;

void igStandardQueue::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_00117A90};
    static const char* names[] = {"_insertLock", "_removeLock", "_queueSema", "_capacity", "_insertElement", "_removeElement", "_data", "_maxCapacity"};
    static igMetaField** slots[] = {&igStandardQueue_k_insertLock, &igStandardQueue_k_removeLock, &igStandardQueue_k_queueSema, &igStandardQueue_k_capacity, &igStandardQueue_k_insertElement, &igStandardQueue_k_removeElement, &igStandardQueue_k_data, &igStandardQueue_k_maxCapacity};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMemoryRefMetaField* field2;

    func_0015DB70(meta, factories, 8);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSemaphore::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSemaphore::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSemaphore::_Meta;
    field->_construct = true;
    func_0016DF50(func_0015DB30(meta, first + 3), 4);
    field2 = (igMemoryRefMetaField*)func_0015DB30(meta, first + 6);
    if (!D_0046F6F8) {
        igRawRefMetaField::registerClass();
    }
    field2->_memType = D_0046F6F8;
    field2->_destruct = true;
    field2->_releaseOnCopy = true;
    field2->_releaseOnReset = true;
    func_0016DF50(func_0015DB30(meta, first + 7), 0x2000);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igQueue::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igStandardQueueFv);
#endif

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

void igPsx2ThreadManager::arkRegisterFields() {
    _Meta->_writeProxy = igThreadManager::getClassMeta;
}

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

#ifdef NON_MATCHING
igMetaField* igPsx2Thread_k_threadID;
igMetaField* igPsx2Thread_k_threadDoneSema;
igMetaField* igPsx2Thread_k_result;
igMetaField* igPsx2Thread_k_isDeferred;
igMetaField* igPsx2Thread_k_stopRequested;
igMetaField* igPsx2Thread_k_atStoppingPoint;

void igPsx2Thread::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10, (igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_threadID", "_threadDoneSema", "_result", "_isDeferred", "_stopRequested", "_atStoppingPoint"};
    static igMetaField** slots[] = {&igPsx2Thread_k_threadID, &igPsx2Thread_k_threadDoneSema, &igPsx2Thread_k_result, &igPsx2Thread_k_isDeferred, &igPsx2Thread_k_stopRequested, &igPsx2Thread_k_atStoppingPoint};
    static int offsets[] = {0x3C, 0x30, 0x34, 0x38, 0x39, 0x3A};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 6);
    func_0014CB20(func_0015DB30(meta, first), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSemaphore::_Meta;
    field->_construct = true;
    func_001375E0(func_0015DB30(meta, first + 3), true);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igThread::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__12igPsx2ThreadFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igPsx2Semaphore_k_semaID;
igMetaField* igPsx2Semaphore_k_initCount;
igMetaField* igPsx2Semaphore_k_maxCount;

void igPsx2Semaphore::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_00117A90, (igMetaFieldFactory)func_00117A90};
    static const char* names[] = {"_semaID", "_initCount", "_maxCount"};
    static igMetaField** slots[] = {&igPsx2Semaphore_k_semaID, &igPsx2Semaphore_k_initCount, &igPsx2Semaphore_k_maxCount};
    static int offsets[] = {0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    func_0014CB20(func_0015DB30(meta, first), -1);
    func_0016DF50(func_0015DB30(meta, first + 1), 1);
    func_0016DF50(func_0015DB30(meta, first + 2), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igSemaphore::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__15igPsx2SemaphoreFv);
#endif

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

#ifdef NON_MATCHING
igMetaField* igPsx2Media_k_headAndTailBuffer;
igMetaField* igPsx2Media_k_connection;
igMetaField* igPsx2Media_k_sema;
igMetaField* igPsx2Media_k_commandBuffer;
igMetaField* igPsx2Media_k_writeBuffer;
igMetaField* igPsx2Media_k_handlePool;
igMetaField* igPsx2Media_k_conversionString;
igMetaField* igPsx2Media_k_initialized;

void igPsx2Media::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011EDB0, (igMetaFieldFactory)func_0012FF10};
    static const char* names[] = {"_headAndTailBuffer", "_connection", "_sema", "_commandBuffer", "_writeBuffer", "_handlePool", "_conversionString", "_initialized"};
    static igMetaField** slots[] = {&igPsx2Media_k_headAndTailBuffer, &igPsx2Media_k_connection, &igPsx2Media_k_sema, &igPsx2Media_k_commandBuffer, &igPsx2Media_k_writeBuffer, &igPsx2Media_k_handlePool, &igPsx2Media_k_conversionString, &igPsx2Media_k_initialized};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;
    igObjectRefMetaField* field2;
    igRawRefMetaField* field3;

    func_0015DB70(meta, factories, 8);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    field->_memType = D_0046F3F0;
    field->_resetMethod = 3;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igPsx2IopRpcConnection::_Meta) {
        igPsx2IopRpcConnection::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igPsx2IopRpcConnection::_Meta;
    field2->_construct = true;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igSemaphore::_Meta) {
        igSemaphore::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igSemaphore::_Meta;
    field2->_construct = true;
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 3);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    field->_memType = D_0046F3F0;
    field->_resetMethod = 3;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first + 4);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    field->_memType = D_0046F3F0;
    field->_resetMethod = 3;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    field3 = (igRawRefMetaField*)func_0015DB30(meta, first + 5);
    field3->_resetMethod = 3;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igStringObj::_Meta) {
        igStringObj::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igStringObj::_Meta;
    field2->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__11igPsx2MediaFv);
#endif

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

extern "C" void func_00133540() {
    func_001895A0();
}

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

#ifdef NON_MATCHING
igMetaField* igPsx2File_k_fBuf;
igMetaField* igPsx2File_k_bufSize;
igMetaField* igPsx2File_k_bufPos;
igMetaField* igPsx2File_k_fileSize;
igMetaField* igPsx2File_k_isBinary;
igMetaField* igPsx2File_k_isOpen;
igMetaField* igPsx2File_k_stringFile;
igMetaField* igPsx2File_k_prefix;

void igPsx2File::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)func_00121250, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_001252B0, (igMetaFieldFactory)func_0011D500, (igMetaFieldFactory)func_0011AAF0};
    static const char* names[] = {"_fBuf", "_bufSize", "_bufPos", "_fileSize", "_isBinary", "_isOpen", "_stringFile", "_prefix"};
    static igMetaField** slots[] = {&igPsx2File_k_fBuf, &igPsx2File_k_bufSize, &igPsx2File_k_bufPos, &igPsx2File_k_fileSize, &igPsx2File_k_isBinary, &igPsx2File_k_isOpen, &igPsx2File_k_stringFile, &igPsx2File_k_prefix};
    static int offsets[] = {0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;
    igStringMetaField* field2;

    func_0015DB70(meta, factories, 8);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first);
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    field->_memType = D_0046F3F0;
    field2 = (igStringMetaField*)func_0015DB30(meta, first + 7);
    field2->_resetMethod = 3;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igFile::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", arkRegisterFields__10igPsx2FileFv);
#endif

extern "C" void func_00133C00() {
    func_00187EB0();
}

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

void igPsx2CallStackTracer::arkRegisterFields() {
    _Meta->_writeProxy = igCallStackTracer::getClassMeta;
}

igMemoryPool* igAliasMemoryPool::vfunc170() {
    return _aliasedMemoryPool;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133DF0);

void igAliasMemoryPool::vfunc70() {
    _allocedBytes = 0;
    _allocedBytesHigh = 0;
    _nAllocs = 0;
    _nFrees = 0;
    _netAllocsHigh = 0;
    _isActive = true;
}

void igAliasMemoryPool::vfunc74() {
    _allocedBytes = 0;
    _allocedBytesHigh = 0;
    _nAllocs = 0;
    _nFrees = 0;
    _netAllocsHigh = 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133ED0);

bool igAliasMemoryPool::vfunc7C() {
    return _isActive;
}

void* igAliasMemoryPool::vfunc60() {
    return 0;
}

igResult igAliasMemoryPool::init(void* block, unsigned int size, int arg) {
    return D_0042B278;
}

bool igAliasMemoryPool::vfunc5C() {
    return false;
}

int igAliasMemoryPool::vfunc6C() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00133F50);

igResult igAliasMemoryPool::vfunc84(unsigned long size) {
    return D_0042B278;
}

unsigned long igAliasMemoryPool::vfunc88() {
    return 0;
}

igResult igAliasMemoryPool::vfunc9C(unsigned long size) {
    _maxSize = size;
    return D_0042B270;
}

unsigned long igAliasMemoryPool::vfuncA0() {
    return _maxSize;
}

igResult igAliasMemoryPool::vfunc8C(unsigned short alignment) {
    _alignment = alignment;
    return D_0042B270;
}

unsigned short igAliasMemoryPool::vfunc90() {
    return _alignment;
}

igResult igAliasMemoryPool::vfunc94(unsigned int elementSize) {
    _elementSize = elementSize;
    return D_0042B270;
}

unsigned int igAliasMemoryPool::vfunc98() {
    return _elementSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001341F0);

unsigned long igAliasMemoryPool::vfuncB0() {
    return _maxSize - _allocedBytes;
}

unsigned long igAliasMemoryPool::vfuncB4() {
    return _allocedBytes;
}

unsigned long igAliasMemoryPool::vfuncB8() {
    return _allocedBytes;
}

unsigned long igAliasMemoryPool::vfunc178() {
    return _allocedBytesHigh;
}

unsigned long igAliasMemoryPool::vfunc17C() {
    return _allocedBytesHigh;
}

unsigned long igAliasMemoryPool::vfuncBC() {
    return _maxSize - _allocedBytes;
}

void* igAliasMemoryPool::vfuncC0() {
    return vfuncC4(_elementSize);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001342A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001342E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134310);

void* igAliasMemoryPool::vfuncC4(unsigned int size) {
    return vfunc180(0, size, _alignment);
}

void* igAliasMemoryPool::alloc(unsigned int size, unsigned short align) {
    return vfunc180(0, size, align);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134400);

void* igAliasMemoryPool::vfuncD4(void* block, unsigned int size) {
    return vfunc180(block, size, _alignment);
}

void* igAliasMemoryPool::vfuncD8(void* block, unsigned int size, unsigned short alignment) {
    return vfunc180(block, size, alignment);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001344A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001344E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134520);

void igAliasMemoryPool::vfuncF4(void* block) {
    vfunc180(block, -1, _alignment);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134570);

void igAliasMemoryPool::vfunc13C() {
    _aliasedMemoryPool->vfunc13C();
}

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

extern "C" void func_00134C70() {
    func_001027A0();
}

extern "C" void func_00134C80() {
    func_00102790();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134C90);

extern "C" void func_00134CC0() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134F50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135060);

igMetaField* igIntMetaField::vfunc54() {
    return D_0046FCC8;
}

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

extern "C" void* func_00137310(size_t size) {
    return malloc(size);
}

extern "C" void func_00137320(void* block) {
    free(block);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00137330);

unsigned short igBoolArrayMetaField::vfunc5C() {
    return _num;
}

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

unsigned short igCharArrayMetaField::vfunc5C() {
    return _num;
}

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

igMetaField* igCompoundMetaField::vfunc54() {
    return D_00470438;
}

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

void igContextExt::vfunc6C(igVisualContext* context) {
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

igDirEntry* igDirEntry::vfunc60() {
    return this;
}

igObject* igDirEntry::vfunc98() {
    return 0;
}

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

extern "C" void func_0013B310() {
    func_0013B450();
}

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

unsigned short igDoubleArrayMetaField::vfunc5C() {
    return _num * 8;
}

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

extern "C" int func_0013DD80() {
    return 1;
}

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

unsigned short igEnumArrayMetaField::vfunc5C() {
    return _num * 4;
}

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

extern "C" void func_0013FB70() {
    func_0013FBE0();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FB80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FBE0);

extern "C" void func_0013FC40() {
}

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

void igEventTracker::vfuncB0() {
    _callStackTracer->vfunc6C();
}

void igEventTracker::vfuncB4() {
    _callStackTracer->vfunc70();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144F60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00144FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145120);

extern "C" void func_00145170(void* block) {
    memset(block, 0, 0x90);
}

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

unsigned short igFloatArrayMetaField::vfunc5C() {
    return _num * 4;
}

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

unsigned short igIntArrayMetaField::vfunc5C() {
    return _num * 4;
}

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

extern "C" void* func_0014D240(size_t size) {
    return func_0014F420(size);
}

extern "C" void func_0014D250(void* block) {
    func_0014F610(block);
}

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

unsigned short igLongArrayMetaField::vfunc5C() {
    return _num * 8;
}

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

void igMediaFile::vfunc60() {
    vfunc58();
}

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

extern "C" void* func_0014F3A0(size_t size, igMemoryPool* pool) {
    return func_0014F3C0(1, size, pool);
}

extern "C" void* func_0014F3C0(int count, size_t size, igMemoryPool* pool) {
    return pool->vfuncC4(size);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F3E0);

extern "C" void* func_0014F420(size_t size) {
    return D_00470AA0->vfuncC4(size);
}

extern "C" void* func_0014F440(size_t size, igMemoryPool* pool) {
    return pool->vfuncC4(size);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F4C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F4F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F570);

extern "C" void* func_0014F600(void* block, size_t size) {
    return func_0014F4F0(block, size);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F610);

extern "C" void func_0014F660(void* block) {
    func_0014F610(block);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F670);

extern "C" void func_0014F6B0() {
    func_00152580();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F6C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F730);

extern "C" void func_0014F780(void* block) {
    func_0014F610(block);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014F7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001505C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150630);

int igMemoryDictionary::vfunc54() {
    return _capacity;
}

void igMemoryDictionary::vfunc58(int capacity) {
    _capacity = capacity;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001506C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150750);

bool igMemoryDictionary::vfunc68() {
    return _capacity != 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001507D0);

int igMemoryDictionary::vfunc6C() {
    return _count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150C40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150C70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00150E90);

igObject* igMemoryDirEntry::vfunc98() {
    return func_00160B00(_memType, igRefMetaField::_Meta);
}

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

void igMemoryDirEntry::vfunc74() {
    vfunc78();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151AD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151B50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151C10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151C80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151CD0);

void igMemoryFile::vfunc58() {
    _bIsOpen = false;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151DD0);

void igMemoryFile::vfunc60() {
    vfunc58();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151EC0);

int igMemoryFile::vfunc6C() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151FA0);

int igMemoryFile::vfunc78() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151FE0);

int igMemoryFile::vfunc84() {
    return -1;
}

int igMemoryFile::vfunc88() {
    return 0;
}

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

extern "C" void* func_001520F0(size_t count, size_t size) {
    return malloc(size + count);
}

extern "C" void func_00152100(void* block) {
    free(block);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152110);

extern "C" void func_00152150() {
    func_00152400();
}

extern "C" void func_00152160() {
    func_001524F0();
}

extern "C" igMemoryPool* func_00152170() {
    return D_00470AA8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001521F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001523A0);

extern "C" igMemoryPool* func_001523F0() {
    return func_00159600(3);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001524F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152580);

igResult igMemoryPool::vfunc15C() {
    return D_0042B278;
}

int igMemoryPool::vfunc160() {
    return 0;
}

int igMemoryPool::vfunc164() {
    return -1;
}

extern "C" void func_001526E0() {
    func_00152700();
}

extern "C" void func_001526F0() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152790);

igResult igMemoryPool::vfuncA4(unsigned int size) {
    return D_0042B278;
}

unsigned int igMemoryPool::vfuncA8() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152850);

int igMemoryPool::vfunc64() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152920);

void* igMemoryPool::vfuncF0(unsigned int size) {
    return vfuncC4(size);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152A50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152AB0);

extern "C" int func_00152B20() {
    return 0;
}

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

void igMemoryPool::vfunc168() {
}

void igMemoryPool::vfunc16C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153DC0);

igResult igMemoryPool::vfunc80() {
    return D_0042B278;
}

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

extern "C" void func_00155DF0() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155E00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001567F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001568F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00156E70);

extern "C" igResult func_00156F00() {
    return D_0042B270;
}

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

extern "C" void func_001595F0() {
    func_001593A0();
}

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

unsigned short igMemoryRefArrayMetaField::vfunc5C() {
    return _num * 4;
}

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

void igMetaField::vfunc68(igObject* object) {
    memcpy((char*)object + _offset, _default, _size);
}

void igMetaField::vfunc70(igObject* object) {
    memcpy((char*)object + _offset, _default, _size);
}

void igMetaField::vfunc6C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C6B0);

igMetaField* igMetaField::vfunc54() {
    return D_00470AF0;
}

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

void igMetaField::vfunc88(igObject* object, void* source) {
    memcpy((char*)object + _offset, (char*)source + _offset, _size);
}

void igMetaField::vfunc90(igObject* object, void* source) {
    memcpy((char*)object + _offset, (char*)source + _offset, _size);
}

void igMetaField::vfunc8C(igObject* object, void* source) {
    memcpy((char*)object + _offset, (char*)source + _offset, _size);
}

extern "C" void func_0015CAC0() {
    func_0015C5E0();
}

void igMetaField::vfunc98() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CD70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CE40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CE80);

int igMetaField::vfuncD8(void* value, const char* string) {
    return strlen(string);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CF50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015CFF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D020);

void igMetaField::vfuncB0() {
    vfuncAC();
}

void igMetaField::vfuncB4() {
    vfuncAC();
}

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

void igMetaField::vfunc58(igObject* object, void* value) {
    memcpy((char*)object + _offset, value, _size);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D200);

void igMetaField::vfuncCC(igObject* object) {
    vfuncC8((char*)object + _offset, 1);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D2C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__12igMetaObjectFP12igMetaObjecti);

extern "C" igObject* func_0015D610(igMetaObject* meta) {
    return func_0015D620(meta, D_00470AA0);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D9B0);

extern "C" void func_0015DA50(igMetaObject* meta, igMetaField* field) {
    func_0014CFB0(meta->_metaFields, field);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DA60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DAA0);

extern "C" igMetaField* func_0015DB30(igMetaObject* meta, int index) {
    return (igMetaField*)meta->_metaFields->_data[index];
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DB50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DB70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DBF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DCC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DE80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DEB0);

extern "C" __internalObjectList* func_0015DED0(igMetaObject* meta) {
    return meta->_children;
}

extern "C" igMetaObject* func_0015DEE0(igMetaObject* meta, int index) {
    return (igMetaObject*)meta->_children->_data[index];
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DF00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DFD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E060);

extern "C" int func_0015E070(igMetaObject* meta) {
    return meta->_metaFields->_count;
}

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

igObject::igObject(igMetaObject* meta) {
    func_0015EF40(this, _Meta);
}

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

void igObject::vfunc20(int arg) {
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

void igObject::operator delete(void* object) {
    func_0014F610(object);
}

extern "C" igObject* func_0015F540(igMemoryPool* pool) {
    if (igObject::_Meta->isRegistered()) {
        return new (igObject::_Meta->_runTimeSize, pool) igObject(igObject::_Meta);
    } else {
        return new (0, pool) igObject(igObject::_Meta, 1);
    }
}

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

void igObjectDirEntry::vfunc84() {
    ((igObject*)_ref)->vfunc40();
}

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

unsigned short igObjectRefArrayMetaField::vfunc5C() {
    return _num * 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162D10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162E60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163050);

void igObjectRefMetaField::vfunc58(igObject* object, void* value) {
    func_00163050(this, object, *(igObject**)value);
}

unsigned short igObjectRefMetaField::vfunc5C() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001631A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001632E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001633C0);

void igObjectRefMetaField::vfunc70(igObject* object) {
    func_00163050(this, object, *(igObject**)_default);
}

void igObjectRefMetaField::vfunc8C(igObject* object, void* source) {
    func_00163050(this, object, *(igObject**)((char*)source + _offset));
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001636E0);

int igObjectRefMetaField::vfuncA8(igObject* object1, igObject* object2) {
    return *(int*)((char*)object1 + _offset) - *(int*)((char*)object2 + _offset);
}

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

void igQueue::vfunc2C() {
    func_00164CA0(this);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164E50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164F60);

unsigned short igRawRefArrayMetaField::vfunc5C() {
    return _num * 4;
}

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

igObjectRef igRefMetaField::vfuncDC() {
    return igObjectRef();
}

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

int igRefMetaField::vfuncA8(igObject* object1, igObject* object2) {
    return *(int*)((char*)object1 + _offset) - *(int*)((char*)object2 + _offset);
}

igRefMetaField::igRefMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _construct = false;
    _destruct = false;
}

int igRefMetaField::vfunc64() {
    return 4;
}

extern "C" int func_00165800() {
    return 1;
}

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

unsigned short igShortArrayMetaField::vfunc5C() {
    return _num * 2;
}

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

unsigned short igStringArrayMetaField::vfunc5C() {
    return _num * 4;
}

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

void igStringMetaField::vfuncCC(igObject* object) {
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

extern "C" void* func_0016BCE0(size_t size, igMemoryPool* pool) {
    return pool->vfuncC4(size);
}

extern "C" void func_0016BD00(void* block) {
    func_0014F660(block);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BD10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BD70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BEE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BF50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BFD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016BFE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C0D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C120);

extern "C" void* func_0016C280(size_t size, igMemoryPool* pool) {
    return pool->vfuncC4(size);
}

extern "C" void func_0016C2A0(void* block) {
    func_0014F660(block);
}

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

int igStructMetaField::vfuncD8(void* value, const char* string) {
    return strlen(string);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CE00);

int igStructMetaField::vfunc64() {
    return _alignment;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CE90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CEA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CEB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CF30);

int igSymbolTable::vfunc54() {
    return _symbols->_count / 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016CFF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D3F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D5D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D730);

igResult igThread::vfuncC0(Priority priority) {
    _priority = priority;
    return D_0042B270;
}

igResult igThread::vfuncC4(Priority priority) {
    _priority = priority;
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016D9C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DA70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DB50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016DC00);

unsigned short igUnsignedCharArrayMetaField::vfunc5C() {
    return _num;
}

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

unsigned short igUnsignedIntArrayMetaField::vfunc5C() {
    return _num * 4;
}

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

unsigned short igUnsignedLongArrayMetaField::vfunc5C() {
    return _num * 8;
}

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

unsigned short igUnsignedShortArrayMetaField::vfunc5C() {
    return _num * 2;
}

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

int igArenaMemoryPool::vfunc6C() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017BF60);

igResult igArenaMemoryPool::vfunc84(unsigned long size) {
    return D_0042B278;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C190);

unsigned long igArenaMemoryPool::vfuncA0() {
    return _maxSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C1E0);

unsigned int igArenaMemoryPool::vfuncA8() {
    return _preSize;
}

igResult igArenaMemoryPool::vfunc8C(unsigned short alignment) {
    _alignment = alignment;
    return D_0042B270;
}

unsigned short igArenaMemoryPool::vfunc90() {
    return _alignment;
}

igResult igArenaMemoryPool::vfunc94(unsigned int elementSize) {
    _elementSize = elementSize;
    return D_0042B270;
}

unsigned int igArenaMemoryPool::vfunc98() {
    return _elementSize;
}

unsigned long igArenaMemoryPool::vfuncB0() {
    return _maxSize - _allocedBytesWithOverhead;
}

unsigned long igArenaMemoryPool::vfuncB4() {
    return _allocedBytes;
}

unsigned long igArenaMemoryPool::vfuncB8() {
    return _allocedBytesWithOverhead;
}

unsigned long igArenaMemoryPool::vfunc170() {
    return _allocedBytesHigh;
}

unsigned long igArenaMemoryPool::vfunc174() {
    return _allocedBytesHighWithOverhead;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C340);

unsigned long igArenaMemoryPool::vfunc178() {
    unsigned long size = _size;
    if (size) {
        return size;
    }
    return _systemAllocated;
}

unsigned long igArenaMemoryPool::vfuncBC() {
    return _maxSize - _allocedBytesWithOverhead;
}

void* igArenaMemoryPool::vfuncC0() {
    return vfuncC4(_elementSize);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C3A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C410);

void* igArenaMemoryPool::vfuncC4(unsigned int size) {
    return vfunc184(0, size, _alignment);
}

void* igArenaMemoryPool::alloc(unsigned int size, unsigned short align) {
    return vfunc184(0, size, align);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C530);

void* igArenaMemoryPool::vfuncD4(void* block, unsigned int size) {
    return vfunc184(block, size, _alignment);
}

void* igArenaMemoryPool::vfuncD8(void* block, unsigned int size, unsigned short alignment) {
    return vfunc184(block, size, alignment);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017C5F0);

igResult igArenaMemoryPool::vfuncE8() {
    return D_0042B278;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017CFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017D010);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017D630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017D870);

void igArenaMemoryPool::vfuncF4(void* block) {
    vfunc184(block, -1, _alignment);
}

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

igResult igMallocMemoryPool::vfunc84(unsigned long size) {
    _size = size;
    return D_0042B270;
}

unsigned long igMallocMemoryPool::vfunc88() {
    return _size;
}

igResult igMallocMemoryPool::vfunc9C(unsigned long size) {
    _maxSize = size;
    return D_0042B270;
}

unsigned long igMallocMemoryPool::vfuncA0() {
    return _maxSize;
}

igResult igMallocMemoryPool::vfunc8C(unsigned short alignment) {
    _alignment = alignment;
    return D_0042B270;
}

unsigned short igMallocMemoryPool::vfunc90() {
    return _alignment;
}

igResult igMallocMemoryPool::vfunc94(unsigned int elementSize) {
    _elementSize = elementSize;
    return D_0042B270;
}

unsigned int igMallocMemoryPool::vfunc98() {
    return _elementSize;
}

unsigned long igMallocMemoryPool::vfuncB0() {
    return _maxSize - _allocedBytesWithOverhead;
}

unsigned long igMallocMemoryPool::vfuncB4() {
    return _allocedBytes;
}

unsigned long igMallocMemoryPool::vfuncB8() {
    return _allocedBytesWithOverhead;
}

unsigned long igMallocMemoryPool::vfunc170() {
    return _allocedBytesHigh;
}

unsigned long igMallocMemoryPool::vfunc174() {
    return _allocedBytesHighWithOverhead;
}

unsigned long igMallocMemoryPool::vfuncBC() {
    return _maxSize - _allocedBytesWithOverhead;
}

void* igMallocMemoryPool::vfuncC0() {
    return vfuncC4(_elementSize);
}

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

igResult igMallocMemoryPool::vfuncE8() {
    return D_0042B278;
}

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

igResult igProgramFile::vfunc64() {
    return D_0042B278;
}

igResult igProgramFile::vfunc68() {
    return D_0042B278;
}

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

igResult igStackMemoryPool::vfunc84(unsigned long size) {
    return D_0042B278;
}

unsigned long igStackMemoryPool::vfunc88() {
    return _totalSize;
}

igResult igStackMemoryPool::vfunc8C(unsigned short alignment) {
    _alignment = alignment;
    return D_0042B270;
}

unsigned short igStackMemoryPool::vfunc90() {
    return _alignment;
}

igResult igStackMemoryPool::vfunc94(unsigned int elementSize) {
    _elementSize = elementSize;
    return D_0042B270;
}

unsigned int igStackMemoryPool::vfunc98() {
    return _elementSize;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00184370);

void* igStackMemoryPool::vfunc60() {
    return _rawMemory;
}

unsigned long igStackMemoryPool::vfuncA0() {
    return _totalSize;
}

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

bool igStandardQueue::vfunc5C() {
    return _data != 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001854B0);

void igStandardQueue::vfunc68() {
    _queueSema->vfunc70();
}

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

extern "C" void* func_00185A10(void* self, size_t size) {
    return malloc(size);
}

extern "C" void* func_00185A20(void* self, size_t count, size_t size) {
    return calloc(count, size);
}

extern "C" void* func_00185A30(void* self, void* block, size_t size) {
    return realloc(block, size);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185A40);

extern "C" void func_00185AB0(void* self, void* block) {
    free(block);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185AC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185D60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185E70);

extern "C" int func_00185E90() {
    return 0x1000;
}

extern "C" int func_00185EA0() {
    return 0x10000;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185ED0);

extern "C" int func_00185FD0() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186280);

extern "C" int func_00186400() {
    return -1;
}

extern "C" int func_00186410() {
    return -1;
}

extern "C" void func_00186420(void* self, int* a, int* b, int* c) {
    *a = -1;
    *b = -1;
    *c = -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001865A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186770);

extern "C" int func_001869E0() {
    return -1;
}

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

extern "C" void func_00186D30() {
    func_001380A0();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186DB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001870D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00187140);

void igPsx2File::vfunc60() {
    vfunc58();
}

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

long igPsx2LongTimer::vfunc8C() {
    long value;
    func_00260E70(&value);
    return value;
}

int igPsx2LongTimer::vfunc58() {
    return 108;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189590);

extern "C" void func_001895A0() {
    func_00189590();
}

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

extern "C" int func_0018AD10() {
    return 6;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AD20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018ADF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AE60);

bool igPsx2Thread::vfunc54(igThread* other) {
    return _threadID == ((igPsx2Thread*)other)->_threadID;
}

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

igResult igThread::vfuncC8() {
    return D_0042B278;
}

igResult igThread::vfuncCC() {
    return D_0042B278;
}

igResult igThread::vfuncD0() {
    return D_0042B278;
}

#ifdef NON_MATCHING
igMetaObject* igPsx2Semaphore::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__15igPsx2SemaphoreFv);
#endif

bool igPsx2Semaphore::vfunc5C() {
    return _semaID != -1;
}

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

void igLongTimer::vfunc70() {
    _isStopped = true;
    _additionalTime = _resetTime;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C390);

void igLongTimer::vfunc7C(long value) {
    _resetTime = value;
}

long igLongTimer::vfunc84() {
    return _resetTime;
}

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

void igUnsignedIntListNoClean::vfunc44() {
}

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

igResult igStackMemoryPool::vfunc9C(unsigned long size) {
    return D_0042B278;
}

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

void igMallocMemoryPool::vfunc28() {
    D_0046E9C4++;
    func_00152150();
}

void igMallocMemoryPool::vfunc2C() {
    D_0046E9C4--;
    func_00152160();
}

void igMallocMemoryPool::vfunc74() {
}

void igMallocMemoryPool::vfunc78() {
    _isActive = false;
}

bool igMallocMemoryPool::vfunc7C() {
    return _isActive;
}

igResult igMallocMemoryPool::init(void* block, unsigned int size, int arg) {
    return D_0042B278;
}

bool igMallocMemoryPool::vfunc5C() {
    return false;
}

void* igMallocMemoryPool::vfunc60() {
    return 0;
}

int igMallocMemoryPool::vfunc6C() {
    return 0;
}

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

igMetaField* igVirtualCFuncMetaField::vfunc54() {
    return D_0046F368;
}

#ifdef NON_MATCHING
igMetaObject* igUnsignedShortMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__24igUnsignedShortMetaFieldFv);
#endif

igMetaField* igUnsignedShortMetaField::vfunc54() {
    return D_0046F378;
}

#ifdef NON_MATCHING
igMetaObject* igUnsignedShortArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__29igUnsignedShortArrayMetaFieldFv);
#endif

igMetaField* igUnsignedShortArrayMetaField::vfunc54() {
    return D_0046F388;
}

#ifdef NON_MATCHING
igMetaObject* igUnsignedLongMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__23igUnsignedLongMetaFieldFv);
#endif

igMetaField* igUnsignedLongMetaField::vfunc54() {
    return D_0046F3A0;
}

#ifdef NON_MATCHING
igMetaObject* igUnsignedLongArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__28igUnsignedLongArrayMetaFieldFv);
#endif

igMetaField* igUnsignedLongArrayMetaField::vfunc54() {
    return D_0046F3B0;
}

#ifdef NON_MATCHING
igMetaObject* igUnsignedIntMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igUnsignedIntMetaFieldFv);
#endif

igMetaField* igUnsignedIntMetaField::vfunc54() {
    return D_0046F3C8;
}

#ifdef NON_MATCHING
igMetaObject* igUnsignedIntArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__27igUnsignedIntArrayMetaFieldFv);
#endif

igMetaField* igUnsignedIntArrayMetaField::vfunc54() {
    return D_0046F3D8;
}

#ifdef NON_MATCHING
igMetaObject* igUnsignedCharMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__23igUnsignedCharMetaFieldFv);
#endif

igMetaField* igUnsignedCharMetaField::vfunc54() {
    return D_0046F3F0;
}

#ifdef NON_MATCHING
igMetaObject* igUnsignedCharArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__28igUnsignedCharArrayMetaFieldFv);
#endif

igMetaField* igUnsignedCharArrayMetaField::vfunc54() {
    return D_0046F400;
}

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

igMetaField* igStructMetaField::vfunc54() {
    return D_0046F510;
}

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

void igStringRefList::vfunc34() {
    vfunc44();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018C8E0);

#ifdef NON_MATCHING
igMetaObject* igStringMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igStringMetaFieldFv);
#endif

igMetaField* igStringMetaField::vfunc54() {
    return D_0046F588;
}

#ifdef NON_MATCHING
igMetaObject* igStringArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igStringArrayMetaFieldFv);
#endif

igMetaField* igStringArrayMetaField::vfunc54() {
    return D_0046F5B0;
}

#ifdef NON_MATCHING
igMetaObject* igShortMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__16igShortMetaFieldFv);
#endif

igMetaField* igShortMetaField::vfunc54() {
    return D_0046F5C8;
}

#ifdef NON_MATCHING
igMetaObject* igShortArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__21igShortArrayMetaFieldFv);
#endif

igMetaField* igShortArrayMetaField::vfunc54() {
    return D_0046F5D8;
}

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

igMetaField* igRefMetaField::vfunc54() {
    return D_0046F6D8;
}

#ifdef NON_MATCHING
igMetaObject* igRawRefMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__17igRawRefMetaFieldFv);
#endif

igMetaField* igRawRefMetaField::vfunc54() {
    return D_0046F6F8;
}

#ifdef NON_MATCHING
igMetaObject* igRawRefArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igRawRefArrayMetaFieldFv);
#endif

igMetaField* igRawRefArrayMetaField::vfunc54() {
    return D_0046F708;
}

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

igMetaField* igObjectRefMetaField::vfunc54() {
    return D_0046F798;
}

#ifdef NON_MATCHING
igMetaObject* igObjectRefArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__25igObjectRefArrayMetaFieldFv);
#endif

igMetaField* igObjectRefArrayMetaField::vfunc54() {
    return D_0046F7C0;
}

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

igMetaField* igMemoryRefMetaField::vfunc54() {
    return D_0046F9E0;
}

#ifdef NON_MATCHING
igMetaObject* igMemoryRefArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__25igMemoryRefArrayMetaFieldFv);
#endif

igMetaField* igMemoryRefArrayMetaField::vfunc54() {
    return D_0046FA40;
}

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

igMetaField* igLongMetaField::vfunc54() {
    return D_0046FC30;
}

#ifdef NON_MATCHING
igMetaObject* igLongArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igLongArrayMetaFieldFv);
#endif

igMetaField* igLongArrayMetaField::vfunc54() {
    return D_0046FC40;
}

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

igMetaField* igIntArrayMetaField::vfunc54() {
    return D_0046FCD8;
}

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

igMetaField* igFloatMetaField::vfunc54() {
    return D_0046FF28;
}

#ifdef NON_MATCHING
igMetaObject* igFloatArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__21igFloatArrayMetaFieldFv);
#endif

igMetaField* igFloatArrayMetaField::vfunc54() {
    return D_0046FF38;
}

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

igMetaField* igEnumMetaField::vfunc54() {
    return D_00470140;
}

#ifdef NON_MATCHING
igMetaObject* igEnumArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igEnumArrayMetaFieldFv);
#endif

igMetaField* igEnumArrayMetaField::vfunc54() {
    return D_00470158;
}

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

igMetaField* igDoubleMetaField::vfunc54() {
    return D_004701E0;
}

#ifdef NON_MATCHING
igMetaObject* igDoubleArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__22igDoubleArrayMetaFieldFv);
#endif

igMetaField* igDoubleArrayMetaField::vfunc54() {
    return D_004701F0;
}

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

igMetaField* igCharMetaField::vfunc54() {
    return D_00470450;
}

#ifdef NON_MATCHING
igMetaObject* igCharArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igCharArrayMetaFieldFv);
#endif

igMetaField* igCharArrayMetaField::vfunc54() {
    return D_00470460;
}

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

igMetaField* igBoolMetaField::vfunc54() {
    return D_004704A8;
}

#ifdef NON_MATCHING
igMetaObject* igBoolArrayMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__20igBoolArrayMetaFieldFv);
#endif

igMetaField* igBoolArrayMetaField::vfunc54() {
    return D_004704B8;
}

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

void igSemaphore::vfunc2C() {
    igObject::vfunc2C();
}

#ifdef NON_MATCHING
igMetaObject* igMemoryDescriptorMetaField::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__27igMemoryDescriptorMetaFieldFv);
#endif

igMetaField* igMemoryDescriptorMetaField::vfunc54() {
    return D_00470788;
}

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

void igCharListNoClean::vfunc44() {
}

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

void igIntListNoClean::vfunc44() {
}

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

igMetaField* igDependencyMetaField::vfunc54() {
    return D_004702C8;
}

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
