#include "common.h"
#include <ctype.h>
#include <stdarg.h>
#include "alchemy/ps2layer.h"
/* First, in this order, so that the typed lists' template instances are instantiated in the
   order the original's tail shows (tmpl1: each template's members come out in reverse order
   of instantiation, the igTDataList vfunc44 run in instantiation order). The original runs
   from igTNonRefCountedObjectList<igContext>, <igThread> (0x18D160) through the igTDataList
   vfunc54 run (0x18D180-0x18D220) and the igTObjectList run (0x18D230-0x18D350) to
   igTDataList<void*>::vfunc44 (0x18D510). */
#include "alchemy/igStringRefList.h"
#include "alchemy/igCharList.h"
#include "alchemy/igIntList.h"
#include "alchemy/igLongList.h"
#include "alchemy/igUnsignedIntList.h"
#include "alchemy/igUnsignedShortList.h"
#include "alchemy/igShortList.h"
#include "alchemy/igUnsignedCharList.h"
#include "alchemy/igFloatList.h"
#include "alchemy/igDoubleList.h"
#include "alchemy/igPointerList.h"
#include "alchemy/igNonRefCountedThreadList.h"
#include "alchemy/igContextList.h"
#include "alchemy/igShortListList.h"
#include "alchemy/igMetaObjectList.h"
#include "alchemy/igMetaFieldList.h"
#include "alchemy/igIntListList.h"
#include "alchemy/igStringRefListList.h"
#include "alchemy/igLibraryList.h"
#include "alchemy/igNamedObjectList.h"
#include "alchemy/igThreadList.h"
#include "alchemy/igStringObjList.h"
#include "alchemy/igDirectory.h"
#include "alchemy/igDirectoryList.h"
#include "alchemy/igRegistryValueList.h"
#include "alchemy/igPluginRepositoryList.h"
#include "alchemy/igInfoList.h"
#include "alchemy/igMemoryPoolInfoList.h"
#include "alchemy/igMemoryFileEntryList.h"
#include "alchemy/igMediaList.h"
#include "alchemy/igContextExtInfoList.h"
#include "alchemy/igContextExtList.h"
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
#include "alchemy/igOsServices.h"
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
extern "C" igMemoryPool* D_00470AA8;
extern "C" igMemoryPool* func_00159600(int index);
extern "C" void* func_0014F3C0(int count, size_t size, igMemoryPool* pool);
extern "C" igMemoryFileEntryList* D_00470A88;
extern "C" void func_00145170(void* block);
extern "C" void func_0015E1E0(igMetaObject* meta, igMetaField* field);
extern "C" void func_0015E2E0(igMetaObject* meta);
/* hand: alch23 end */
/* hand: alch20. Module functions of this unit named by address; signatures read from the code. */
#include <string.h>
#include <stdio.h>
extern "C" char D_00429A08[]; /* "%d" (hand: alch57) */
extern "C" char D_004299D0[]; /* the integer scan format, with a %n count (hand: alch64) */
extern "C" char D_00429A50[]; /* the double scan format (hand: alch64) */
extern "C" char D_00429EA8[]; /* the float scan format (hand: alch64) */
extern "C" char D_00429FB0[]; /* the long scan format (hand: alch64) */
extern "C" char D_0042B280[]; /* the short scan format (hand: alch64) */
extern "C" char D_0042B2A0[]; /* the unsigned scan format (hand: alch64) */
extern "C" char D_0042B2B0[]; /* the function-pointer scan format (hand: alch64) */
extern "C" char D_004299D8[]; /* the 4-letter true word (hand: alch64) */
extern "C" char D_004299E0[]; /* the 5-letter false word (hand: alch64) */
extern "C" int strncasecmp(const char* a, const char* b, size_t length); /* hand: alch64 */
extern "C" int sscanf(const char* string, const char* format, ...); /* hand: alch64 */
/* The field printer (alch57): a printf to the log, then a flush. */ /* hand: alch57 */
extern "C" void func_00164010(const char* format, ...);
extern "C" void func_00164260();
extern "C" char D_0042AD80[]; /* the reference line format (indent, name, pointer) */
extern "C" void func_001602C0(igObject* object, int recurse, const char* indent); /* prints an object */
extern "C" char D_0042AD90[]; /* the field line format (indent, name, value) */
extern "C" char D_0046E83C; /* the default indent: a zero word in .sbss read as an empty string */
extern "C" bool func_00160B00(igObject* object, igMetaObject* meta);
inline bool igObject::isNotOfType(igMetaObject* meta) { return !func_00160B00(this, meta); } /* hand: isof1 */
extern "C" bool func_00160650(igObject* object1, igObject* object2);
extern "C" bool func_00160750(igObject* object1, igObject* object2);
extern "C" bool func_00160850(igObject* object1, igObject* object2);
extern "C" void func_00163050(igObjectRefMetaField* field, igObject* object, igObject* value);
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
extern "C" igObject* func_00160A90(igObject* object, int mode); /* clones object into its own pool (mode as func_00160A30) */
extern "C" void func_0015DAA0(igMetaObject* meta, int index, igMetaField* field);
extern "C" void func_00128E20();
extern "C" void func_0016A420(igMetaField* field, const char* value);
extern "C" void func_001375E0(igMetaField* field, bool value);
extern "C" void func_00123E80();
extern "C" void func_0015E080(void (*function)());
extern "C" igMetaField* func_00116CD0(igMemoryPool* pool);
extern "C" igMetaField* func_001173B0(igMemoryPool* pool);
extern "C" igMetaField* func_00117A90(igMemoryPool* pool);
extern "C" igMetaField* func_0011AAF0(igMemoryPool* pool);
extern "C" igMetaField* func_0011B460(igMemoryPool* pool);
extern "C" igMetaField* func_0011D500(igMemoryPool* pool);
extern "C" igMetaField* func_0011EDB0(igMemoryPool* pool);
extern "C" igMetaField* func_00121250(igMemoryPool* pool);
extern "C" igObject* func_00124F30(igMemoryPool* pool);
extern "C" igMetaField* func_001252B0(igMemoryPool* pool);
extern "C" igMetaField* func_00128E30(igMemoryPool* pool);
extern "C" igMetaField* func_0012F230(igMemoryPool* pool);
extern "C" igMetaField* func_0012FF10(igMemoryPool* pool);
extern "C" void func_0015EF40(igObject* object, igMetaObject* meta);
extern "C" igObject* func_0016E300(igObject* object, igMetaObject* meta, int flag);
extern "C" void func_0013F9F0(igMetaField* field, int* value);
extern "C" void func_0016DF50(igMetaField* field, unsigned int value);
extern "C" void func_0016E2D0(igMetaField* field, unsigned short value);
extern "C" void func_00138B10(igMetaField* field, char value);
extern "C" igMetaEnum* func_0011E5D0();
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
extern "C" igDirEntry* func_0013B450(igDirectory* dir, int index);
extern "C" igDirEntry* func_0013B310(igDirectory* dir, int index);
extern "C" igErrorHandler* func_0013FBE0();
extern "C" igMemoryPool* func_00152580(void* block); /* finds the pool that owns block (orchestrator at the alch193 merge: callers pass the block) */
extern "C" igMemoryPool* func_0014F6B0(void* block);
extern "C" void func_00152400();
extern "C" void func_001524F0(igMemoryPool* pool);
extern "C" int func_00152700(igMemoryPool* pool);
class igNamedPoolTable;
extern "C" igNamedPoolTable* func_001593A0(); /* the pool table (alch242: slot 0x54 of the result is igNamedPoolTable's pool lookup) */
extern "C" igNamedPoolTable* func_001595F0();
extern "C" void func_0015C5E0(igMetaField* field, igObject* object);
extern "C" void func_0014F660(void* block);
extern "C" void func_0016BD00(void* block);
extern "C" void func_0016C2A0(void* block);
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
extern "C" int func_0014CFB0(__internalObjectList* list, igObject* object);
extern "C" int D_003F0428;
extern "C" int SleepThread(void);
extern "C" int GetThreadId(void);
extern "C" int DeleteSema(int semaId);
extern "C" int SignalSema(int semaId);
extern "C" int iSignalSema(int semaId);
extern "C" int iPollSema(int semaId);
extern "C" int WaitSema(int semaId);
extern "C" int WakeupThread(int threadId);
extern "C" int iWakeupThread(int threadId);
extern "C" int SuspendThread(int threadId);
extern "C" int iSuspendThread(int threadId);
extern "C" int ResumeThread(int threadId);
extern "C" int iResumeThread(int threadId);
extern "C" void func_0018BAB0(igPsx2Thread* thread, void* result);
/* (alch240) The node class func_0016BD70 destroys (func_0016B9D0 unlinks it first): a doubly
   linked node with a heap block at 0x10. The name is invented. */
struct UnkStringPoolTable;
struct igBufferNode {
    UnkStringPoolTable* _table; /* 0x00: the table of the pool the block comes from */
    igBufferNode* _next; /* 0x04 */
    igBufferNode* _prev; /* 0x08 */
    unsigned int _size; /* 0x0C: the block size */
    char* _buffer; /* 0x10: freed by func_0016BFD0 */
    /* (alch262) The rest from the constructor func_0016BD10 (0x24 bytes, allocated by
       func_0016BDD0 through func_0016C280). */
    char* _unknown14;
    char* _freeList; /* (alch263) the free list: the end of the first free block */
    int _largestFree; /* the largest free size in bytes, -1 when unknown (new) */
    bool _empty; /* true while the whole block is free */
};
/* (alch262) The string block manager func_0014D040 builds: a table, the first block node, the
   block size and the pool (func_00159600(4), else D_00470AA0) everything comes from. The node
   list starts at _first; the names are invented. */
struct UnkStringPool {
    UnkStringPoolTable* _table; /* 0x00 */
    igBufferNode* _first; /* 0x04 */
    int _blockSize; /* 0x08: 0x3FC00 */
    igMemoryPool* _pool; /* 0x0C */
};
/* (alch262) The manager's 0x18-byte table (constructor func_0016B680): _size pointer slots
   from the manager's pool. Name invented. */
/* (alch265) One pooled string: the block node it lives in, a reference count and the text.
   The table keeps pointers to these sorted by text (func_0016BAA0 searches them). */
struct UnkStringPoolEntry {
    igBufferNode* _node; /* 0x00 */
    int _refCount; /* 0x04 */
    char _string[4]; /* 0x08: the text, as long as it needs */
};
struct UnkStringPoolTable {
    UnkStringPool* _owner; /* 0x00 */
    unsigned int _count; /* (alch265) the entries in use */
    unsigned int _step; /* (alch265) the binary search start: a power of two <= _count */
    int _size; /* 0x0C */
    UnkStringPoolEntry** _slots; /* 0x10: sorted by text */
    int _unknown14;
};
/* The EE kernel's semaphore status block (ReferSemaStatus fills it; the count comes first). */
struct igPsx2SemaStatus {
    int count;
    int maxCount;
    int initCount;
    int waitThreads;
    unsigned int attr;
    unsigned int option;
};
extern "C" int ReferSemaStatus(int semaId, igPsx2SemaStatus* status);
extern "C" int ReferThreadStatus(int threadId, void* status);
extern "C" igThreadManager* D_00470B30;
extern "C" void func_0018BB50(igThreadManager* manager, igPsx2Thread* thread);
extern "C" igMemoryPool* func_001523F0();
extern "C" void func_0015C6B0(igMetaField* field);
#include "alchemy/igMemoryFile.h" /* hand: alch10 (its slots are here) */
#include "alchemy/igReport.h"
#include "alchemy/placement.h"
extern "C" void func_0014D150(UnkStringPool* pool);
extern "C" UnkStringPoolTable* func_0016B6E0(UnkStringPoolTable* table, short flags);
extern "C" void func_0014D250(void* block);
extern "C" void func_0016BC10(UnkStringPoolTable* table, UnkStringPoolEntry* entry, int index);
extern "C" void func_001873A0(igPsx2File* file, int size);
extern "C" const char D_0042A088[];
extern "C" igSemaphore* D_00470B28;
extern "C" char* func_0016B7E0(UnkStringPoolTable* table, const char* string);
extern "C" char* func_0016B870(UnkStringPoolTable* table, char* block, igBufferNode* node, char* string);
extern "C" char* func_0016BDD0(igBufferNode* first, int length, igBufferNode** nodeOut, char** blockOut);
extern "C" int func_0016BAA0(UnkStringPoolTable* table, const char* string, char** foundOut, int* indexOut);
extern "C" void func_0016BBA0(UnkStringPoolTable* table, int index);
extern "C" igBufferNode* func_0016BD70(igBufferNode* node, short flags);
extern "C" char* func_0016BFE0(igBufferNode* node, unsigned int size);
extern "C" void func_0016C120(igBufferNode* node, char* block, unsigned int length);
extern "C" void func_0016B930(UnkStringPoolTable* table, void* block);
extern "C" void func_0016B9D0(UnkStringPoolTable* table, igBufferNode* node);
extern "C" int vsprintf(char* buffer, const char* format, va_list args);
extern "C" igMemoryDictionary* D_00470AC0;
extern "C" igMemoryPool* func_00152790(int index);
extern "C" void func_0013DE50(igDriverDatabase* database, char* text);
extern "C" char D_00429B10[];
extern "C" char D_00429B58[];
extern "C" char D_00429B68[];
extern "C" const char* D_00429AB0[];
extern "C" int func_0015DFD0(void* meta);
extern "C" igMetaObject* func_0015DF00(igMetaObject* meta, int index);
extern "C" void func_0015DCC0(void* field);
extern "C" void func_00160430(igObject* object, igObject* source);
extern "C" void func_001604D0(igObject* object, igObject* source);
extern "C" void func_001605A0(igObject* object, igObject* source);
extern "C" int D_00470AE0;
extern "C" igNamedPoolTable* D_00470AC8;
extern "C" igNamedPoolTable* D_00470ACC[];
/* The out-of-memory hook igMemoryPool::vfunc54 defers to when one is installed. */
extern "C" bool (*D_00470A90)(igMemoryPool* pool, unsigned int size, int reason);
extern "C" void func_0015D9B0(igMetaObject* meta, const char* name);
extern "C" int func_00167D90(int level, const char* message);
/* The installed report handler, the report level and whether the level has been read. */
extern "C" int (*D_003F0400)(int level, const char* message);
extern "C" int D_003F03F8;
extern "C" bool D_0046E844;
extern "C" const char* func_00159680(igMemoryPool* pool);
extern "C" char D_004294F8[];
extern "C" char D_00429500[];
extern "C" char* func_001712D0(char* buffer, int size, int value, igMetaEnum* meta);
extern "C" char D_0042BFD0[];
extern "C" int func_0017C320(igArenaMemoryPool* pool);
extern "C" int func_0017C340(igArenaMemoryPool* pool);
extern "C" char* func_001713F0(char* buffer, int size, int value, igMetaEnum* meta);
extern "C" char D_0042E820[];
extern "C" char D_004294F0[];
extern "C" char D_0042A150[];
/* hand: alch236. The two pool lists slot 0x68 walks: data at 0, count at 4. */
struct igMemoryPoolArray {
    static void* operator new(size_t size); /* 0x15AB70: from igArkCore's _unknown30 pool */ /* hand: rename11 */
    igMemoryPoolArray(); /* 0x15A980: capacity 64, cleared */ /* hand: rename11 */
    ~igMemoryPoolArray(); /* 0x15A9F0: frees _data through igArkCore's _unknown30 pool */ /* hand: rename12 */
    static void operator delete(void* block); /* 0x15AB90: into igArkCore's _unknown30 pool */ /* hand: rename12 */
    igMemoryPool** _data;
    int _count;
    int _capacity; /* 0x08 64 from func_0015A980 */ /* hand: alch266 */
};
extern "C" igMemoryPoolArray* D_00470AB8;
extern "C" igMemoryPoolArray* D_00470AB0;
extern "C" igObject* func_0015D750(igMetaObject* meta, igMemoryPool* pool);
extern "C" char D_00429E30[];
extern "C" bool D_0046E81C;
extern "C" void func_0013B360(igDirectory* directory, int index, igObject* object);
extern "C" char D_0042F108[];
extern "C" char D_0042AA90[];
extern "C" char D_00429A10[];
extern "C" igMetaObject* func_0013A0B0(igContext* context, const char* name);
extern "C" igContextExt* func_0013A2D0(igContext* context, igMetaObject* meta);
extern "C" void func_0014CEC0(__internalObjectList* list, int count);
extern "C" void func_0016C390(igStringRefList* list, int count);
extern "C" char D_0042E0B0[];
extern "C" void func_00180CF0(igElfFile* file, int index, unsigned char* section);
extern "C" int D_003F02A0; /* the empty slot igLocationTable::vfunc78 fills _hashIndex with (hand: alch220) */
struct igLocation {
    unsigned int key;
    int symbol;
    int line;
    int file;
    int x;
};
extern "C" int iChangeThreadPriority(int id, int priority);
extern "C" int PollSema(int semaId);
extern "C" void func_0018BA60(igPsx2Thread* thread);
extern "C" void func_0018BAA0(igPsx2Thread* thread);
extern "C" unsigned int D_003F02B0; /* the empty key igMemoryDictionary::vfunc80 fills the new entries with (hand: alch215) */
extern "C" unsigned int D_003F02A8; /* the empty key igMemoryDictionary::vfunc64 fills with (hand: alch215) */
extern "C" bool D_0046E92C;
extern "C" char D_0042CA80[];
extern "C" void func_00177EE0(igArenaMemoryPool* pool);
extern "C" igResult func_00173C80(igArenaMemoryPool* pool, int index, igArenaChunk* start, igArenaChunk* end);
extern "C" bool D_0046E88C;
extern "C" bool D_0046E890;
extern "C" bool D_0046E894;
extern "C" bool D_0046E898;
extern "C" char D_0042B690[];
extern "C" char D_0042B6D0[];
extern "C" char D_0042B6F0[];
extern "C" char D_0042B730[];
extern "C" void func_0016ED50(igArenaMemoryPool* pool, igArenaChunk* chunk);
extern "C" bool D_0046E850;
extern "C" bool D_0046E854;
extern "C" bool D_0046E858;
extern "C" bool D_0046E85C;
extern "C" bool D_0046E860;
extern "C" char D_0042B360[];
extern "C" char D_0042B3B0[];
extern "C" char D_0042B3D0[];
extern "C" char D_0042B3F0[];
extern "C" char D_0042B450[];
extern "C" char D_0042B470[];
extern "C" bool D_0046E988;
extern "C" char D_0042D590[];
extern "C" char D_0042D5D0[];
extern "C" void func_00159590(int level, igMemoryPool* pool);
extern "C" void func_0016F880(igArenaMemoryPool* pool, igArenaChunk* chunk, unsigned int request);
extern "C" char D_0042B410[];
extern "C" char D_0042B8D0[];
extern "C" char D_0042D510[];
extern "C" bool D_0046E8C0;
extern "C" bool D_0046E984;
extern "C" igResult func_00171970(igArenaMemoryPool* pool, int index, igArenaChunk* start, igArenaChunk* end);
extern "C" char D_0042C370[];
extern "C" char D_0042C3B0[];
extern "C" bool D_0046E8FC;
extern "C" bool D_0046E900;
extern "C" igMemoryPool* func_00159640(const char* name);
extern "C" int fioClose(int fd);
extern "C" int fioDopen(const char* name);
extern "C" int fioDread(int fd, void* entry);
extern "C" int fioDclose(int fd);
struct fio_stat_t {
    unsigned int mode;
    unsigned int attr;
    unsigned int size;
    unsigned char ctime[8];
    unsigned char atime[8];
    unsigned char mtime[8];
    unsigned int hisize;
    unsigned int private_[6];
};
struct fio_dirent_t {
    fio_stat_t stat;
    char name[256];
    unsigned int unknown;
};
extern "C" int fioGetstat(const char* name, struct fio_stat_t* stat);
extern "C" void func_0014CC20(__internalObjectList* list, int capacity);
extern "C" igStringRef func_0015BE60(igMetaEnum* metaEnum, int value);
extern "C" void func_00162460(igObjectRefArrayMetaField* field, igObject* object, int index, igObject* value);
extern "C" void func_0015B0B0(igMemoryRefMetaField* field, igObject* object);
extern "C" void* func_0014F6C0(void* block);
extern "C" void func_0015B000(igMemoryRefMetaField* field, igObject* object);
extern "C" void func_0012B170(igObjectList* owner);
extern "C" void func_001321B0(igObjectList* owner);
extern "C" void func_00160930(igObject* object, igMetaFieldVisitFunction function, void* userData);
igRef<igMediaList> D_00470A80; /* the media list func_0014DED0 makes and func_0014DF50 drops */
const igResult D_0042B270(0);
const igResult D_0042B278(1);
extern "C" void* D_00470A68;
extern "C" char D_00429EF0[]; /* the registry key func_00149B60 reads */
extern "C" bool D_0046E820; /* the flag func_00149B60 reads from the registry */
extern "C" bool func_001668A0(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a);
extern "C" void func_00160A30(igObject* object, igObject* source, int mode); /* copies source into object; mode 0, 1 or 2 picks the copy */
extern "C" bool D_0046E810; /* set once the thread classes are registered */
extern "C" igErrorHandler* D_00470938; /* the error handler func_0013FBE0 makes on first use */
extern "C" bool D_0046E818; /* while set, func_0013FBE0 makes no error handler */
extern "C" void func_0016AC40(igStringObj* string, const char* value, int length);
extern "C" igResult func_00152280(void* block, igMemoryPool** pool);
extern "C" igObject* func_0015ECA0(igDataList* list, igMetaField* field, int value);
extern "C" void func_00168570(igResource* resource);
extern "C" unsigned int func_0014F670(void* block);
extern "C" int D_003F0008;
/* (strpool1) Stores a counted string into the object's field (0x16A360, name unknown); the string
   arrives by value. */
extern "C" void func_0016A360(igStringMetaField* field, igObject* object, igStringRef string);
extern "C" void func_00151C10(const char* name, void** buffer, int* size);
extern "C" int D_003F0280;
extern "C" igMemoryPool* func_0018BD60(int tag);
extern "C" void func_0013B800(igDirectory* directory, igObject* info);
extern "C" char D_00429B70[];
extern "C" char D_00429AF0[];
extern "C" char D_00429AF8[];
extern "C" char* strlwr(char* string);
extern "C" igObject* func_00161F90(igObjectList* list, igMetaField* field, const char* value);
extern "C" void func_0014D320(igLocationTable* table);
extern "C" void func_0013FC50(igEventTracker* tracker, int a);
extern "C" void* func_0013E110(igDriverDatabase* database);
extern "C" igMemoryPool* func_00160E30(igObject* object);
extern "C" void* func_00160B60(igObject* object);
extern unsigned int D_003F0000;
extern "C" int ChangeThreadPriority(int id, int priority);
extern unsigned int D_003F06A8;
extern "C" void func_0016C540(igStringTable* table);
extern unsigned int D_003F06B0;
extern "C" void func_001613B0(igObjectDirEntry* entry, igMetaObject* meta);
extern "C" int func_0015E3E0(igMetaObjectList* list, igMetaObject* meta);
extern "C" int func_0015FAE0(igObject* object);
extern "C" int fioLseek(int fd, int offset, int whence);
extern "C" void func_00169B10(igResource* resource, const char* name);
extern "C" igResult func_0014BCF0(igIGBFile* file);
extern "C" int func_0013BBF0(igDirectory* dir, igObject* object, const char* name, int flags);
extern "C" const char* func_0016C770(igStringTable* table, int offset);
extern "C" void func_0013C390(igDirectory* dir);
extern "C" void func_0014B4C0(igIGBFile* file);

extern "C" void func_001169E0() {
    if (!D_0046E810) {
        D_0046E810 = true;
        igThreadManager::registerClass();
        igThreadList::registerClass();
        igThread::registerClass();
        igErrorHandler::registerClass();
        igContextExt::registerClass();
    }
}

void* igVirtualCFuncMetaField::instantiateVtable() {
    igVirtualCFuncMetaField* object = new (0) igVirtualCFuncMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVirtualCFuncMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igVirtualCFuncMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00116C40, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igVirtualCFuncMetaField", 0x34, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

igMetaObject* igVirtualCFuncMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igMetaField::getStaticMeta() {
    return _Meta;
}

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

/* The factory of igUnsignedShortMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_00116CD0(igMemoryPool* pool) {
    if (igUnsignedShortMetaField::_Meta && igUnsignedShortMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igUnsignedShortMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_00116D70(pool);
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
    igUnsignedShortMetaField* object = new (0) igUnsignedShortMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedShortMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedShortMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00116FE0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedShortMetaField", 0x34, instantiateVtable,
                                     func_00116D70, NULL, NULL, dependencies);
    return list;
}

igMetaObject* igUnsignedShortMetaField::getClassMeta() {
    return _Meta;
}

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

void* igUnsignedShortArrayMetaField::instantiateVtable() {
    igUnsignedShortArrayMetaField* object = new (0) igUnsignedShortArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedShortArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedShortArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00117320, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedShortMetaField::arkRegister,
                                     igUnsignedShortMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedShortArrayMetaField", 0x38, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igUnsignedShortArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedShortMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igUnsignedShortArrayMetaField_k_num;

void igUnsignedShortArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igUnsignedShortArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

/* The factory of igUnsignedLongMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_001173B0(igMemoryPool* pool) {
    if (igUnsignedLongMetaField::_Meta && igUnsignedLongMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igUnsignedLongMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_00117450(pool);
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
    igUnsignedLongMetaField* object = new (0) igUnsignedLongMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedLongMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedLongMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001176C0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedLongMetaField", 0x34, instantiateVtable,
                                     func_00117450, NULL, NULL, dependencies);
    return list;
}

igMetaObject* igUnsignedLongMetaField::getClassMeta() {
    return _Meta;
}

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

void* igUnsignedLongArrayMetaField::instantiateVtable() {
    igUnsignedLongArrayMetaField* object = new (0) igUnsignedLongArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedLongArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedLongArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00117A00, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedLongMetaField::arkRegister,
                                     igUnsignedLongMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedLongArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igUnsignedLongArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedLongMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igUnsignedLongArrayMetaField_k_num;

void igUnsignedLongArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igUnsignedLongArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

/* The factory of igUnsignedIntMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_00117A90(igMemoryPool* pool) {
    if (igUnsignedIntMetaField::_Meta && igUnsignedIntMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igUnsignedIntMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_00117B30(pool);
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
    igUnsignedIntMetaField* object = new (0) igUnsignedIntMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedIntMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedIntMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00117DA0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedIntMetaField", 0x34, instantiateVtable,
                                     func_00117B30, NULL, NULL, dependencies);
    return list;
}

igMetaObject* igUnsignedIntMetaField::getClassMeta() {
    return _Meta;
}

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

igUnsignedIntArrayMetaField* igUnsignedIntArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedIntArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igUnsignedIntArrayMetaField::instantiateVtable() {
    igUnsignedIntArrayMetaField* object = new (0) igUnsignedIntArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedIntArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedIntArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00118120, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedIntMetaField::arkRegister,
                                     igUnsignedIntMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedIntArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igUnsignedIntArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedIntMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igUnsignedIntArrayMetaField_k_num;

void igUnsignedIntArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igUnsignedIntArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

igUnsignedCharMetaField* igUnsignedCharMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedCharMetaField*)func_0015D620(_Meta, pool);
}

void* igUnsignedCharMetaField::instantiateVtable() {
    igUnsignedCharMetaField* object = new (0) igUnsignedCharMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedCharMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedCharMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001183F0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedCharMetaField", 0x34, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

igMetaObject* igUnsignedCharMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

extern "C" igMetaField* func_00118480(igMemoryPool* pool) {
    igUnsignedCharArrayMetaField::registerClass();
    return (igMetaField*)func_0015D620(igUnsignedCharArrayMetaField::_Meta, pool);
}

void* igUnsignedCharArrayMetaField::instantiateVtable() {
    igUnsignedCharArrayMetaField* object = new (0) igUnsignedCharArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedCharArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedCharArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00118780, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedCharMetaField::arkRegister,
                                     igUnsignedCharMetaField::getStaticMeta, getClassMeta,
                                     "igUnsignedCharArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igUnsignedCharArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igUnsignedCharMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igUnsignedCharArrayMetaField_k_num;

void igUnsignedCharArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igUnsignedCharArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

igTimer* igTimer::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTimer*)func_0015D620(_Meta, pool);
}

void igTimer::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTimer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igTimer", 0x8, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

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

igObjectRef igThreadManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedThreadList::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igThreadManager", 0x10, NULL, NULL, arkRegisterFields,
                                     func_00118D00, dependencies);
    return list;
}

igMetaObject* igThreadManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igThreadManager_k_threadList;
igMetaField* igThreadManager_k_sema;

void igThreadManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0};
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

extern "C" igMetaEnum* func_0015BF90(const char* name, const char** names, int* values, int count);
extern "C" igMetaEnum* D_0046F430;
extern "C" char D_004264F8[];
extern "C" const char* D_003ED860[];
extern "C" int D_003ED880[];

extern "C" igMetaEnum* func_00118D20() {
    if (!D_0046F430) {
        D_0046F430 = func_0015BF90(D_004264F8, D_003ED860, D_003ED880, 6);
    }
    return D_0046F430;
}

extern "C" igMetaEnum* D_0046F438;
extern "C" char D_00426528[];
extern "C" const char* D_003ED898[];
extern "C" int D_003ED8A0[];

extern "C" igMetaEnum* func_00118D80() {
    if (!D_0046F438) {
        D_0046F438 = func_0015BF90(D_00426528, D_003ED898, D_003ED8A0, 2);
    }
    return D_0046F438;
}

extern "C" igMetaEnum* D_0046F440;
extern "C" char D_00426550[];
extern "C" const char* D_003ED8A8[];
extern "C" int D_003ED8B8[];

extern "C" igMetaEnum* func_00118DE0() {
    if (!D_0046F440) {
        D_0046F440 = func_0015BF90(D_00426550, D_003ED8A8, D_003ED8B8, 3);
    }
    return D_0046F440;
}

extern "C" igMetaEnum* D_0046F448;
extern "C" char D_00426568[];
extern "C" const char* D_003ED8C8[];
extern "C" int D_003ED8D0[];

extern "C" igMetaEnum* func_00118E40() {
    if (!D_0046F448) {
        D_0046F448 = func_0015BF90(D_00426568, D_003ED8C8, D_003ED8D0, 2);
    }
    return D_0046F448;
}

igThread* igThread::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igThread*)func_0015D620(_Meta, pool);
}

void igThread::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igThread::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igThread", 0x30,
                                     NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igThread::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igNamedObject::getStaticMeta() {
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_00128E30, func_00128E30, func_00128E30, func_00128E30, func_0011D500, func_0011D500, func_00117A90, func_0011D500, func_0012FF10, func_0012FF10};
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

igMetaObject* igPsx2Thread::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igNonRefCountedThreadList::instantiateVtable() {
    igNonRefCountedThreadList* object = new (0) igNonRefCountedThreadList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedThreadList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igNonRefCountedThreadList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igThread::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedThreadList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

igMetaObject* igNonRefCountedThreadList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igThreadList::instantiateVtable() {
    igThreadList* object = new (0) igThreadList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igThreadList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igThreadList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igThread::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igThreadList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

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

void* igSymbolTable::instantiateVtable() {
    igSymbolTable* object = new (0) igSymbolTable;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igSymbolTable::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igSymbolTable::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntListNoClean::registerClass, igIntListNoClean::registerClass, igStringTable::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igSymbolTable", 0x2C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igSymbolTable::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_00117A90, func_00117A90, func_00117A90, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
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

igStructMetaField* igStructMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStructMetaField*)func_0015D620(_Meta, pool);
}

void* igStructMetaField::instantiateVtable() {
    igStructMetaField* object = new (0) igStructMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStructMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStructMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00119E90, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igStructMetaField",
                                     0x38, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igStructMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igStructMetaField_k_size;
igMetaField* igStructMetaField_k_alignment;

void igStructMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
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

igStringTable* igStringTable::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStringTable*)func_0015D620(_Meta, pool);
}

void* igStringTable::instantiateVtable() {
    igStringTable* object = new (0) igStringTable;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringTable::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStringTable::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCharListNoClean::registerClass, igIntListNoClean::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igStringTable", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igStringTable::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igStringTable_k_capacity;
igMetaField* igStringTable_k_hashCapacity;
igMetaField* igStringTable_k_strings;
igMetaField* igStringTable_k_hashIndex;

void igStringTable::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_0011EDB0, func_0011EDB0};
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

igStringRefList* igStringRefList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStringRefList*)func_0015D620(_Meta, pool);
}

void* igStringRefList::instantiateVtable() {
    igStringRefList* object = new (0) igStringRefList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringRefList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStringRefList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igStringRefList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igStringRefList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igStringObjList* igStringObjList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStringObjList*)func_0015D620(_Meta, pool);
}

void* igStringObjList::instantiateVtable() {
    igStringObjList* object = new (0) igStringObjList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringObjList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStringObjList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringObj::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igStringObjList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igStringObjList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igStringObj* igStringObj::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStringObj*)func_0015D620(_Meta, pool);
}

void* igStringObj::instantiateVtable() {
    igStringObj* object = new (0) igStringObj;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringObj::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStringObj::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igStringObj", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igStringObj::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igStringObj_k_buffer;
igMetaField* igStringObj_k_length;

void igStringObj::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_00117A90};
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

/* The factory of igStringMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_0011AAF0(igMemoryPool* pool) {
    if (igStringMetaField::_Meta && igStringMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igStringMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_0011AC30(pool);
    }
}

igStringMetaField::igStringMetaField() {
}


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
    igStringMetaField* object = new (0) igStringMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStringMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011B080, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igRefMetaField::arkRegister,
                                     igRefMetaField::getStaticMeta, getClassMeta,
                                     "igStringMetaField", 0x3C, instantiateVtable, func_0011AC30,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igStringMetaField::getClassMeta() {
    return _Meta;
}

igMetaObject* igRefMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igStringMetaField_k_shallowCopyMethod;
igMetaField* igStringMetaField_k_destruct;
igMetaField* igStringMetaField_k_refCounted;

void igStringMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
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

void* igStringArrayMetaField::instantiateVtable() {
    igStringArrayMetaField* object = new (0) igStringArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStringArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011B3D0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igStringMetaField::arkRegister,
                                     igStringMetaField::getStaticMeta, getClassMeta,
                                     "igStringArrayMetaField", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igStringArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igStringMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igStringArrayMetaField_k_num;

void igStringArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igStringArrayMetaField_k_num};
    static int offsets[] = {0x3C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

/* The factory of igShortMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_0011B460(igMemoryPool* pool) {
    if (igShortMetaField::_Meta && igShortMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igShortMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_0011B500(pool);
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
    igShortMetaField* object = new (0) igShortMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShortMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igShortMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011B770, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igShortMetaField",
                                     0x34, instantiateVtable, func_0011B500, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igShortMetaField::getClassMeta() {
    return _Meta;
}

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

void* igShortArrayMetaField::instantiateVtable() {
    igShortArrayMetaField* object = new (0) igShortArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShortArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igShortArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011BAB0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igShortMetaField::arkRegister,
                                     igShortMetaField::getStaticMeta, getClassMeta,
                                     "igShortArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igShortArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igShortMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igShortArrayMetaField_k_num;

void igShortArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igShortArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

igSemaphore* igSemaphore::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igSemaphore*)func_0015D620(_Meta, pool);
}

void igSemaphore::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igSemaphore::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igSemaphore",
                                     0xC, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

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

void* igResource::instantiateVtable() {
    igResource* object = new (0) igResource;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igResource::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igResource::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDirectory::registerClass, igDirectoryList::registerClass, igQueue::registerClass, igThread::registerClass, igStringObjList::registerClass, igIntList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igResource", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igResource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011AAF0, func_0011AAF0, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0012FF10, func_001252B0};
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

igRegistry* igRegistry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRegistry*)func_0015D620(_Meta, pool);
}

void* igRegistry::instantiateVtable() {
    igRegistry* object = new (0) igRegistry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRegistry::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igRegistry::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRegistryValueList::registerClass, igFile::registerClass, igStringObjList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igRegistry", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igRegistry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igRegistry_k_valueTable;
igMetaField* igRegistry_k_registryFile;
igMetaField* igRegistry_k_additionalSectionNames;
igMetaField* igRegistry_k_showQueries;
igMetaField* igRegistry_k_valueNameCaseSensitive;

void igRegistry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0012FF10};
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

void* igRegistryValueList::instantiateVtable() {
    igRegistryValueList* object = new (0) igRegistryValueList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRegistryValueList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igRegistryValueList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRegistryValue::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igRegistryValueList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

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
    igRegistryValue* object = new (0) igRegistryValue;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRegistryValue::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igRegistryValue::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringObj::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igRegistryValue", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igRegistryValue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igRegistryValue_k_section;
igMetaField* igRegistryValue_k_value;
igMetaField* igRegistryValue_k_valueName;

void igRegistryValue::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0, func_0011EDB0};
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

igRefMetaField::igRefMetaField() {
}

void igRefMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igRefMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011D470, NULL};
    igObjectRef list = func_0015E830(true, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igRefMetaField",
                                     0x38, NULL, NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igRefMetaField::getClassMeta() {
    return _Meta;
}

igMetaField* igRefMetaField_k_construct;
igMetaField* igRefMetaField_k_destruct;

void igRefMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_0012FF10};
    static const char* names[] = {"_construct", "_destruct"};
    static igMetaField** slots[] = {&igRefMetaField_k_construct, &igRefMetaField_k_destruct};
    static int offsets[] = {0x34, 0x35};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

/* The factory of igRawRefMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_0011D500(igMemoryPool* pool) {
    if (igRawRefMetaField::_Meta && igRawRefMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igRawRefMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_0011D5A0(pool);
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
    igRawRefMetaField* object = new (0) igRawRefMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRawRefMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igRawRefMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011D820, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igRefMetaField::arkRegister,
                                     igRefMetaField::getStaticMeta, getClassMeta,
                                     "igRawRefMetaField", 0x38, instantiateVtable, func_0011D5A0,
                                     NULL, NULL, dependencies);
    return list;
}

igMetaObject* igRawRefMetaField::getClassMeta() {
    return _Meta;
}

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

void* igRawRefArrayMetaField::instantiateVtable() {
    igRawRefArrayMetaField* object = new (0) igRawRefArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRawRefArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igRawRefArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011DB70, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igRawRefMetaField::arkRegister,
                                     igRawRefMetaField::getStaticMeta, getClassMeta,
                                     "igRawRefArrayMetaField", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igRawRefArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igRawRefMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igRawRefArrayMetaField_k_num;

void igRawRefArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igRawRefArrayMetaField_k_num};
    static int offsets[] = {0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

extern "C" igQueue* func_0011DC00(igMemoryPool* pool) {
    igQueue::registerClass();
    return (igQueue*)func_0015D620(igQueue::_Meta, pool);
}

void igQueue::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igQueue::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igThreadList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igQueue", 0xC, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igQueue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igQueue_k_serviceThreads;

void igQueue::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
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

void* igPluginHelper::instantiateVtable() {
    igPluginHelper* object = new (0) igPluginHelper;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPluginHelper::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPluginHelper::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPluginRepositoryList::registerClass, igLibraryLoader::registerClass, igLibraryList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igPluginHelper", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igPluginHelper::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igPluginHelper_k_pluginExtension;
igMetaField* igPluginHelper_k_repositoryList;
igMetaField* igPluginHelper_k_libraryLoader;
igMetaField* igPluginHelper_k_loadedPlugins;

void igPluginHelper::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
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

void* igPluginRepositoryList::instantiateVtable() {
    igPluginRepositoryList* object = new (0) igPluginRepositoryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPluginRepositoryList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPluginRepositoryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPluginRepository::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igPluginRepositoryList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

igMetaObject* igPluginRepositoryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

extern "C" igMetaEnum* D_0046F758;
extern "C" char D_00426C18[];
extern "C" const char* D_003EDE98[];
extern "C" int D_003EDEA8[];

extern "C" igMetaEnum* func_0011E5D0() {
    if (!D_0046F758) {
        D_0046F758 = func_0015BF90(D_00426C18, D_003EDE98, D_003EDEA8, 3);
    }
    return D_0046F758;
}

igPluginRepository* igPluginRepository::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPluginRepository*)func_0015D620(_Meta, pool);
}

void* igPluginRepository::instantiateVtable() {
    igPluginRepository* object = new (0) igPluginRepository;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPluginRepository::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPluginRepository::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igPluginRepository", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igPluginRepository::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igPluginRepository_k_location;
igMetaField* igPluginRepository_k_locationType;

void igPluginRepository::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_00128E30};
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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0011E950);

void* igObjectStringMap::instantiateVtable() {
    igObjectStringMap* object = new (0) igObjectStringMap;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igObjectStringMap::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igObjectStringMap::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNamedObjectList::registerClass, igObjectList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igObjectStringMap", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igObjectStringMap::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igObjectStringMap_k_names;
igMetaField* igObjectStringMap_k_data;

void igObjectStringMap::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0};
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

/* The factory of igObjectRefMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_0011EDB0(igMemoryPool* pool) {
    if (igObjectRefMetaField::_Meta && igObjectRefMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igObjectRefMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_0011EE50(pool);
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
    igObjectRefMetaField* object = new (0) igObjectRefMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igObjectRefMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igObjectRefMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011F1C0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igRefMetaField::arkRegister,
                                     igRefMetaField::getStaticMeta, getClassMeta,
                                     "igObjectRefMetaField", 0x44, instantiateVtable,
                                     func_0011EE50, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igObjectRefMetaField::getClassMeta() {
    return _Meta;
}

igMetaField* igObjectRefMetaField_k_metaObject;
igMetaField* igObjectRefMetaField_k_refCounted;
igMetaField* igObjectRefMetaField_k_poolName;

void igObjectRefMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0012FF10, func_0011AAF0};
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

igObjectRefArrayMetaField* igObjectRefArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igObjectRefArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igObjectRefArrayMetaField::instantiateVtable() {
    igObjectRefArrayMetaField* object = new (0) igObjectRefArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igObjectRefArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igObjectRefArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0011F590, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectRefMetaField::arkRegister,
                                     igObjectRefMetaField::getStaticMeta, getClassMeta,
                                     "igObjectRefArrayMetaField", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igObjectRefArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igObjectRefMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igObjectRefArrayMetaField_k_num;

void igObjectRefArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igObjectRefArrayMetaField_k_num};
    static int offsets[] = {0x44};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

igObjectList* igObjectList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igObjectList*)func_0015D620(_Meta, pool);
}

void* igObjectList::instantiateVtable() {
    igObjectList* object = new (0) igObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igObjectList::registerClass() {
    func_0015E780(func_0011F6F0);
}

igObjectRef func_0011F6F0() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &igObjectList::_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, igObjectList::getClassMeta,
                                     "igObjectList", 0x14, igObjectList::instantiateVtable, NULL,
                                     igObjectList::arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igObjectDirEntry* igObjectDirEntry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igObjectDirEntry*)func_0015D620(_Meta, pool);
}

void* igObjectDirEntry::instantiateVtable() {
    igObjectDirEntry* object = new (0) igObjectDirEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igObjectDirEntry::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igObjectDirEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta, "igObjectDirEntry",
                                     0x30, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igObjectDirEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDirEntry::getStaticMeta() {
    return _Meta;
}

igMetaField* igObjectDirEntry_k_ref;
igMetaField* igObjectDirEntry_k_typeMeta;
igMetaField* igObjectDirEntry_k_typeMetaName;
igMetaField* igObjectDirEntry_k_majorVersion;
igMetaField* igObjectDirEntry_k_minorVersion;
igMetaField* igObjectDirEntry_k_typeMetaIndex;

void igObjectDirEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011AAF0, func_001252B0, func_001252B0, func_001252B0};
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

void* igNonRefCountedObjectList::instantiateVtable() {
    igNonRefCountedObjectList* object = new (0) igNonRefCountedObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedObjectList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igNonRefCountedObjectList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedObjectList", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igNonRefCountedObjectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igNamedObjectList::instantiateVtable() {
    igNamedObjectList* object = new (0) igNamedObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNamedObjectList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igNamedObjectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNamedObject::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igNamedObjectList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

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
    igNamedObject* object = new (0) igNamedObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNamedObject::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igNamedObject::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igNamedObject", 0xC, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igNamedObject::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igNamedObject_k_name;

void igNamedObject::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0};
    static const char* names[] = {"_name"};
    static igMetaField** slots[] = {&igNamedObject_k_name};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0016A420(func_0015DB30(meta, first), 0);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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
    igMetaObject* object = new (0) igMetaObject;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMetaObject::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMetaObject::arkRegister() {
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMetaObject", 0x68, instantiateVtable, func_00120630,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMetaObject::getClassMeta() {
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_0012FF10, func_0012FF10, func_0012FF10, func_0011AAF0, func_001252B0, func_001252B0, func_0011EDB0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011D500, func_0011D500, func_0011EDB0, func_001252B0, func_0011D500, func_0011D500, func_0011D500, func_0011D500, func_00116CD0, func_0011D500, func_0011AAF0};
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

extern "C" igMetaEnum* D_0046F918;
extern "C" char D_00426FC0[];
extern "C" const char* D_003EE1E0[];
extern "C" int D_003EE1F0[];

extern "C" igMetaEnum* func_00120B30() {
    if (!D_0046F918) {
        D_0046F918 = func_0015BF90(D_00426FC0, D_003EE1E0, D_003EE1F0, 4);
    }
    return D_0046F918;
}

igMetaField::igMetaField() {
}

void igMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMetaField::arkRegister() {
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMetaField", 0x34, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

igMetaObject* igMetaField::getClassMeta() {
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011AAF0, func_0011B460, func_0011B460, func_00116CD0, func_0011EDB0, func_0011D500, func_00121250, func_0012F230, func_0012FF10, func_0012FF10, func_0012F230, func_0012F230, func_0012F230, func_0012F230, func_0012F230, func_0012F230, func_0011D500};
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

igMetaEnum* igMetaEnum::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMetaEnum*)func_0015D620(_Meta, pool);
}

void* igMetaEnum::instantiateVtable() {
    igMetaEnum* object = new (0) igMetaEnum;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMetaEnum::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMetaEnum::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringRefList::registerClass, igIntList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMetaEnum", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igMetaEnum::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMetaEnum_k_name;
igMetaField* igMetaEnum_k_names;
igMetaField* igMetaEnum_k_values;

void igMetaEnum::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_0011EDB0, func_0011EDB0};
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

/* The factory of igMemoryRefMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_00121250(igMemoryPool* pool) {
    if (igMemoryRefMetaField::_Meta && igMemoryRefMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igMemoryRefMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_00121370(pool);
    }
}

igMemoryRefMetaField::igMemoryRefMetaField() {
}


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

void* igMemoryRefMetaField::instantiateVtable() {
    igMemoryRefMetaField* object = new (0) igMemoryRefMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryRefMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryRefMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00121840, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igRefMetaField::arkRegister,
                                     igRefMetaField::getStaticMeta, getClassMeta,
                                     "igMemoryRefMetaField", 0x50, instantiateVtable,
                                     func_00121370, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igMemoryRefMetaField::getClassMeta() {
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0012FF10, func_001252B0, func_0011EDB0, func_0011AAF0};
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

void* igMemoryRefArrayMetaField::instantiateVtable() {
    igMemoryRefArrayMetaField* object = new (0) igMemoryRefArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryRefArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryRefArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00121C60, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryRefMetaField::arkRegister,
                                     igMemoryRefMetaField::getStaticMeta, getClassMeta,
                                     "igMemoryRefArrayMetaField", 0x54, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igMemoryRefArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igMemoryRefMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igMemoryRefArrayMetaField_k_num;

void igMemoryRefArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igMemoryRefArrayMetaField_k_num};
    static int offsets[] = {0x50};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

void* igMemoryPoolInfoList::instantiateVtable() {
    igMemoryPoolInfoList* object = new (0) igMemoryPoolInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryPoolInfoList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryPoolInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMemoryPoolInfo::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMemoryPoolInfoList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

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

void* igMemoryPoolInfo::instantiateVtable() {
    igMemoryPoolInfo* object = new (0) igMemoryPoolInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryPoolInfo::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryPoolInfo::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igMemoryPoolInfo", 0x50, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMemoryPoolInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_0011AAF0, func_001252B0, func_001252B0, func_001252B0, func_0011AAF0, func_0011AAF0, func_0011AAF0, func_0011AAF0, func_0011AAF0, func_0011AAF0, func_0011AAF0, func_0011AAF0, func_0011AAF0, func_0011AAF0};
    static const char* names[] = {"_handleName", "_aliasedTo", "_size", "_maxSize", "_address", "_class", "_arenaType", "_source", "_scope", "_debugOptions", "_releaseOptions", "_debugChecking", "_releaseChecking", "_debugMessages", "_releaseMessages"};
    static igMetaField** slots[] = {&igMemoryPoolInfo_k_handleName, &igMemoryPoolInfo_k_aliasedTo, &igMemoryPoolInfo_k_size, &igMemoryPoolInfo_k_maxSize, &igMemoryPoolInfo_k_address, &igMemoryPoolInfo_k_class, &igMemoryPoolInfo_k_arenaType, &igMemoryPoolInfo_k_source, &igMemoryPoolInfo_k_scope, &igMemoryPoolInfo_k_debugOptions, &igMemoryPoolInfo_k_releaseOptions, &igMemoryPoolInfo_k_debugChecking, &igMemoryPoolInfo_k_releaseChecking, &igMemoryPoolInfo_k_debugMessages, &igMemoryPoolInfo_k_releaseMessages};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 15);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igMemoryPoolContextInfo* igMemoryPoolContextInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryPoolContextInfo*)func_0015D620(_Meta, pool);
}

void* igMemoryPoolContextInfo::instantiateVtable() {
    igMemoryPoolContextInfo* object = new (0) igMemoryPoolContextInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryPoolContextInfo::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryPoolContextInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMemoryPoolInfoList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igMemoryPoolContextInfo", 0x18,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igMemoryPoolContextInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMemoryPoolContextInfo_k_memoryPoolInfos;

void igMemoryPoolContextInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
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

igMemoryPool::igMemoryPool() {
}

void igMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryPool::arkRegister() {
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMemoryPool", 0x8, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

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

igMemoryFile* igMemoryFile::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryFile*)func_0015D620(_Meta, pool);
}

void* igMemoryFile::instantiateVtable() {
    igMemoryFile* object = new (0) igMemoryFile;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryFile::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryFile::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFile::arkRegister, igFile::getStaticMeta,
                                     getClassMeta, "igMemoryFile", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, func_00122B70, NULL);
    return list;
}

igMetaObject* igMemoryFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igFile::getStaticMeta() {
    return _Meta;
}

igMetaField* igMemoryFile_k_bIsOpen;
igMetaField* igMemoryFile_k_buffer;
igMetaField* igMemoryFile_k_iBufferSize;
igMetaField* igMemoryFile_k_iSeekPosition;

void igMemoryFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_0011D500, func_001252B0, func_001252B0};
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

igMetaObject* igFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    igMemoryFileEntryList* object = new (0) igMemoryFileEntryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryFileEntryList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryFileEntryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMemoryFileEntry::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMemoryFileEntryList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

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
    igMemoryFileEntry* object = new (0) igMemoryFileEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryFileEntry::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryFileEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igMemoryFileEntry", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMemoryFileEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMemoryFileEntry_k_buffer;
igMetaField* igMemoryFileEntry_k_size;

void igMemoryFileEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011D500, func_00117A90};
    static const char* names[] = {"_buffer", "_size"};
    static igMetaField** slots[] = {&igMemoryFileEntry_k_buffer, &igMemoryFileEntry_k_size};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igMemoryDirEntry* igMemoryDirEntry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryDirEntry*)func_0015D620(_Meta, pool);
}

void* igMemoryDirEntry::instantiateVtable() {
    igMemoryDirEntry* object = new (0) igMemoryDirEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryDirEntry::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryDirEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta, "igMemoryDirEntry",
                                     0x34, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMemoryDirEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMemoryDirEntry_k_memSize;
igMetaField* igMemoryDirEntry_k_memTypeSize;
igMetaField* igMemoryDirEntry_k_memType;
igMetaField* igMemoryDirEntry_k_memTypeIndex;
igMetaField* igMemoryDirEntry_k_refCounted;
igMetaField* igMemoryDirEntry_k_alignmentTypeIndex;

void igMemoryDirEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_0011EDB0, func_001252B0, func_0012FF10, func_001252B0};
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

igMemoryDictionary* igMemoryDictionary::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMemoryDictionary*)func_0015D620(_Meta, pool);
}

void* igMemoryDictionary::instantiateVtable() {
    igMemoryDictionary* object = new (0) igMemoryDictionary;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryDictionary::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryDictionary::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntListNoClean::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMemoryDictionary", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igMemoryDictionary::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMemoryDictionary_k_capacity;
igMetaField* igMemoryDictionary_k_count;
igMetaField* igMemoryDictionary_k_memoryEntries;
igMetaField* igMemoryDictionary_k_cachedIndex;

void igMemoryDictionary::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_0011EDB0, func_001252B0};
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

void* igMediaFile::instantiateVtable() {
    igMediaFile* object = new (0) igMediaFile;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMediaFile::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMediaFile::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMedia::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFile::arkRegister, igFile::getStaticMeta,
                                     getClassMeta, "igMediaFile", 0x44, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igMediaFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_0012FF10, func_0012FF10, func_0012FF10, func_0012FF10, func_001252B0, func_001252B0, func_001252B0, func_00121250, func_0011EDB0};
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

igMediaList* igMediaList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMediaList*)func_0015D620(_Meta, pool);
}

void* igMediaList::instantiateVtable() {
    igMediaList* object = new (0) igMediaList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMediaList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMediaList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMedia::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMediaList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igMediaList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igMedia::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMedia::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMedia", 0x8, NULL, NULL, arkRegisterFields, func_00123E70,
                                     NULL);
    return list;
}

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

igObjectRef igLongTimer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igTimer::arkRegister, igTimer::getStaticMeta,
                                     getClassMeta, "igLongTimer", 0x28, NULL, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igTimer::getStaticMeta() {
    return _Meta;
}

igMetaField* igLongTimer_k_startTime;
igMetaField* igLongTimer_k_additionalTime;
igMetaField* igLongTimer_k_resetTime;
igMetaField* igLongTimer_k_isStopped;

void igLongTimer::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0012FF10};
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
    igLongMetaField* object = new (0) igLongMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLongMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLongMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001242F0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igLongMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

igMetaObject* igLongMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igLongArrayMetaField::instantiateVtable() {
    igLongArrayMetaField* object = new (0) igLongArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLongArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLongArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00124640, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igLongMetaField::arkRegister,
                                     igLongMetaField::getStaticMeta, getClassMeta,
                                     "igLongArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igLongArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igLongMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igLongArrayMetaField_k_num;

void igLongArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igLongArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

void* igLocationTable::instantiateVtable() {
    igLocationTable* object = new (0) igLocationTable;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLocationTable::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLocationTable::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntListNoClean::registerClass, igIntListNoClean::registerClass, igStringTable::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igLocationTable", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igLocationTable::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLocationTable_k_capacity;
igMetaField* igLocationTable_k_hashCapacity;
igMetaField* igLocationTable_k_locations;
igMetaField* igLocationTable_k_hashIndex;
igMetaField* igLocationTable_k_symbolNames;
igMetaField* igLocationTable_k_sourceFileNames;

void igLocationTable::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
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

void igLibraryLoader::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLibraryLoader::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igLibraryLoader", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

igMetaObject* igLibraryLoader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igLibraryList::instantiateVtable() {
    igLibraryList* object = new (0) igLibraryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLibraryList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLibraryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLibrary::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igLibraryList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igLibraryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igLibrary::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLibrary::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igLibrary", 0xC, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igLibrary::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLibrary_k_registerFunction;

void igLibrary::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011D500};
    static const char* names[] = {"_registerFunction"};
    static igMetaField** slots[] = {&igLibrary_k_registerFunction};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

void* __internalObjectList::instantiateVtable() {
    __internalObjectList* object = new (0) __internalObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void __internalObjectList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef __internalObjectList::arkRegister() {
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "__internalObjectList", 0x10, instantiateVtable,
                                     func_00124FD0, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* __internalObjectList::getClassMeta() {
    return _Meta;
}

igMetaField* __internalObjectList_k_data;
igMetaField* __internalObjectList_k_count;

void __internalObjectList::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_001252B0};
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

/* The factory of igIntMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_001252B0(igMemoryPool* pool) {
    if (igIntMetaField::_Meta && igIntMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igIntMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_00125350(pool);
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
    igIntMetaField* object = new (0) igIntMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntMetaField::registerClass() {
    func_0015E780(igIntMetaField::arkRegister);
}

igObjectRef igIntMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001255C0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igIntMetaField",
                                     0x34, instantiateVtable, func_00125350, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igIntMetaField::getClassMeta() {
    return _Meta;
}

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

igIntArrayMetaField* igIntArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igIntArrayMetaField::instantiateVtable() {
    igIntArrayMetaField* object = new (0) igIntArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igIntArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00125940, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igIntMetaField::arkRegister,
                                     igIntMetaField::getStaticMeta, getClassMeta,
                                     "igIntArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igIntArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igIntMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igIntArrayMetaField_k_num;

void igIntArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igIntArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

void* igInfoList::instantiateVtable() {
    igInfoList* object = new (0) igInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igInfoList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igInfo::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igInfoList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igInfoList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igInfo::instantiateVtable() {
    igInfo* object = new (0) igInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igInfo::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDirectory::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igInfo", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igInfo_k_directory;
igMetaField* igInfo_k_resolveState;

void igInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0012FF10};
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

igIGBFile* igIGBFile::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIGBFile*)func_0015D620(_Meta, pool);
}

void* igIGBFile::instantiateVtable() {
    igIGBFile* object = new (0) igIGBFile;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIGBFile::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igIGBFile::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFile::registerClass, igMetaFieldList::registerClass, igMetaObjectList::registerClass, igIntList::registerClass, igObjectList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirectory::arkRegister,
                                     igDirectory::getStaticMeta, getClassMeta, "igIGBFile", 0x120,
                                     instantiateVtable, NULL, arkRegisterFields, func_00126CE0,
                                     dependencies);
    return list;
}

igMetaObject* igIGBFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDirectory::getStaticMeta() {
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_0011EDB0, func_001252B0, func_001252B0, func_0012FF10, func_001252B0, func_001252B0, func_00121250, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_0011D500, func_001252B0, func_0012FF10, func_00121250, func_00121250, func_00121250, func_00121250, func_0011EDB0, func_0011EDB0, func_001252B0, func_00121250, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0012FF10, func_0012FF10, func_001252B0, func_001252B0, func_00121250, func_001252B0, func_0011AAF0, func_00121250, func_001252B0, func_0011EDB0, func_001252B0, func_00121250, func_001252B0, func_001252B0, func_00121250, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_0012FF10, func_0012FF10, func_0012FF10, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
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

extern "C" void func_00126CE0() {
    func_00149B60();
}

igFolder* igFolder::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFolder*)func_0015D620(_Meta, pool);
}

void* igFolder::instantiateVtable() {
    igFolder* object = new (0) igFolder;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFolder::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igFolder::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igFolder", 0xC, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}

igMetaObject* igFolder::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igFolder_k_folderName;

void igFolder::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0};
    static const char* names[] = {"_folderName"};
    static igMetaField** slots[] = {&igFolder_k_folderName};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2Folder::getClassMeta;
}

igMetaObject* igPsx2Folder::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

extern "C" igMetaField* func_00127010(igMemoryPool* pool) {
    igFloatMetaField::registerClass();
    return (igMetaField*)func_0015D620(igFloatMetaField::_Meta, pool);
}

void* igFloatMetaField::instantiateVtable() {
    igFloatMetaField* object = new (0) igFloatMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFloatMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igFloatMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00127250, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igFloatMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

igMetaObject* igFloatMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

extern "C" igMetaField* func_001272E0(igMemoryPool* pool) {
    igFloatArrayMetaField::registerClass();
    return (igMetaField*)func_0015D620(igFloatArrayMetaField::_Meta, pool);
}

void* igFloatArrayMetaField::instantiateVtable() {
    igFloatArrayMetaField* object = new (0) igFloatArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFloatArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igFloatArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001275E0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFloatMetaField::arkRegister,
                                     igFloatMetaField::getStaticMeta, getClassMeta,
                                     "igFloatArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igFloatArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igFloatMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igFloatArrayMetaField_k_num;

void igFloatArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igFloatArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

extern "C" igMetaEnum* D_0046FF48;
extern "C" char D_00427C28[];
extern "C" const char* D_003EED88[];
extern "C" int D_003EED98[];

extern "C" igMetaEnum* func_00127670() {
    if (!D_0046FF48) {
        D_0046FF48 = func_0015BF90(D_00427C28, D_003EED88, D_003EED98, 3);
    }
    return D_0046FF48;
}

extern "C" igMetaEnum* D_0046FF50;
extern "C" char D_00427CC8[];
extern "C" const char* D_003EEDB0[];
extern "C" int D_003EEDE0[];

extern "C" igMetaEnum* func_001276D0() {
    if (!D_0046FF50) {
        D_0046FF50 = func_0015BF90(D_00427CC8, D_003EEDB0, D_003EEDE0, 9);
    }
    return D_0046FF50;
}

igFile* igFile::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFile*)func_0015D620(_Meta, pool);
}

void igFile::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igFile::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister, igNamedObject::getStaticMeta,
                                     getClassMeta, "igFile", 0x2C, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

igMetaField* igFile_k_fileName;
igMetaField* igFile_k_readMode;
igMetaField* igFile_k_openMode;
igMetaField* igFile_k_fileHandle;
igMetaField* igFile_k_optimalReadChunkSize;
igMetaField* igFile_k_optimalWriteChunkSize;
igMetaField* igFile_k_pageSize;
igMetaField* igFile_k_completeFilename;

void igFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_00128E30, func_00128E30, func_0011D500, func_001252B0, func_001252B0, func_001252B0, func_0011AAF0};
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

void* igExternalInfoEntry::instantiateVtable() {
    igExternalInfoEntry* object = new (0) igExternalInfoEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igExternalInfoEntry::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igExternalInfoEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta,
                                     "igExternalInfoEntry", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igExternalInfoEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igExternalInfoEntry_k_key;
igMetaField* igExternalInfoEntry_k_directoryIndex;
igMetaField* igExternalInfoEntry_k_infoName;

void igExternalInfoEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_001252B0, func_0011AAF0};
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

void* igExternalIndexedEntry::instantiateVtable() {
    igExternalIndexedEntry* object = new (0) igExternalIndexedEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igExternalIndexedEntry::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igExternalIndexedEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta,
                                     "igExternalIndexedEntry", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igExternalIndexedEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igExternalIndexedEntry_k_directoryIndex;
igMetaField* igExternalIndexedEntry_k_entryIndex;
igMetaField* igExternalIndexedEntry_k_entryType;
igMetaField* igExternalIndexedEntry_k_entryTypeIndex;
igMetaField* igExternalIndexedEntry_k_objectType;
igMetaField* igExternalIndexedEntry_k_objectTypeIndex;

void igExternalIndexedEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_0011EDB0, func_001252B0, func_0011EDB0, func_001252B0};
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

void* igExternalDirEntry::instantiateVtable() {
    igExternalDirEntry* object = new (0) igExternalDirEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igExternalDirEntry::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igExternalDirEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDirEntry::arkRegister,
                                     igDirEntry::getStaticMeta, getClassMeta, "igExternalDirEntry",
                                     0x2C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igExternalDirEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igExternalDirEntry_k_ref;
igMetaField* igExternalDirEntry_k_directoryName;
igMetaField* igExternalDirEntry_k_entryName;
igMetaField* igExternalDirEntry_k_entryIndex;
igMetaField* igExternalDirEntry_k_externalFilePath;

void igExternalDirEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_0011AAF0, func_001252B0, func_0011AAF0};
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

igEventTracker* igEventTracker::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igEventTracker*)func_0015D620(_Meta, pool);
}

void* igEventTracker::instantiateVtable() {
    igEventTracker* object = new (0) igEventTracker;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igEventTracker::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igEventTracker::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringTable::registerClass, igCallStackTable::registerClass, igLocationTable::registerClass, igCharListNoClean::registerClass, igIntListNoClean::registerClass, igCallStackTracer::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igEventTracker", 0x252C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igEventTracker::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_00117A90, func_00117A90, func_00117A90, func_00117A90, func_001252B0, func_001252B0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_00117A90, func_0011EDB0, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, func_0011AAF0, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igIntArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igCharArrayMetaField::instantiateFromPool, (igMetaFieldFactory)igCharArrayMetaField::instantiateFromPool, func_001252B0, (igMetaFieldFactory)igCharArrayMetaField::instantiateFromPool, func_001252B0, func_0011EDB0};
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

igErrorHandler* igErrorHandler::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igErrorHandler*)func_0015D620(_Meta, pool);
}

void* igErrorHandler::instantiateVtable() {
    igErrorHandler* object = new (0) igErrorHandler;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igErrorHandler::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igErrorHandler::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igErrorHandler", 0x8, instantiateVtable, NULL,
                                     arkRegisterFields, func_00128E10, NULL);
    return list;
}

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
extern "C" igMetaField* func_00128E30(igMemoryPool* pool) {
    if (igEnumMetaField::_Meta && igEnumMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igEnumMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_00128ED0(pool);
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
    igEnumMetaField* object = new (0) igEnumMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igEnumMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igEnumMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001291D0, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igEnumMetaField",
                                     0x38, instantiateVtable, func_00128ED0, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

igMetaObject* igEnumMetaField::getClassMeta() {
    return _Meta;
}

igMetaField* igEnumMetaField_k_getMetaEnumFunction;

void igEnumMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011D500};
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

igEnumArrayMetaField* igEnumArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igEnumArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igEnumArrayMetaField::instantiateVtable() {
    igEnumArrayMetaField* object = new (0) igEnumArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igEnumArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igEnumArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00129550, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igEnumMetaField::arkRegister,
                                     igEnumMetaField::getStaticMeta, getClassMeta,
                                     "igEnumArrayMetaField", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igEnumArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igEnumMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igEnumArrayMetaField_k_num;

void igEnumArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igEnumArrayMetaField_k_num};
    static int offsets[] = {0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

extern "C" igMetaEnum* D_00470168;
extern "C" char D_004284A0[];
extern "C" const char* D_003EF210[];
extern "C" int D_003EF218[];

extern "C" igMetaEnum* func_001295E0() {
    if (!D_00470168) {
        D_00470168 = func_0015BF90(D_004284A0, D_003EF210, D_003EF218, 2);
    }
    return D_00470168;
}

igDriverDatabase* igDriverDatabase::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDriverDatabase*)func_0015D620(_Meta, pool);
}

void* igDriverDatabase::instantiateVtable() {
    igDriverDatabase* object = new (0) igDriverDatabase;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDriverDatabase::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDriverDatabase::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringObjList::registerClass, igStringRefListList::registerClass, igRegistry::registerClass, igFile::registerClass, igStringObj::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDriverDatabase", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDriverDatabase::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_001252B0, func_00128E30, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_001252B0, func_0012FF10, func_0011D500};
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

igDoubleMetaField* igDoubleMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDoubleMetaField*)func_0015D620(_Meta, pool);
}

void* igDoubleMetaField::instantiateVtable() {
    igDoubleMetaField* object = new (0) igDoubleMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDoubleMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDoubleMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00129F30, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igDoubleMetaField",
                                     0x34, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

igMetaObject* igDoubleMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igDoubleArrayMetaField::instantiateVtable() {
    igDoubleArrayMetaField* object = new (0) igDoubleArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDoubleArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDoubleArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0012A280, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDoubleMetaField::arkRegister,
                                     igDoubleMetaField::getStaticMeta, getClassMeta,
                                     "igDoubleArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDoubleArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igDoubleMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igDoubleArrayMetaField_k_num;

void igDoubleArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igDoubleArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

void* igDirectoryList::instantiateVtable() {
    igDirectoryList* object = new (0) igDirectoryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDirectoryList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDirectoryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDirectory::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igDirectoryList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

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

void* igDirectory::instantiateVtable() {
    igDirectory* object = new (0) igDirectory;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDirectory::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDirectory::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDirEntry::registerClass, igDirectoryList::registerClass, igInfoList::registerClass, igResource::registerClass, igShortListList::registerClass, igPointerList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igDirectory", 0x44, instantiateVtable, NULL,
                                     arkRegisterFields, func_0012AA20, dependencies);
    return list;
}

igMetaObject* igDirectory::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0012FF10, func_001252B0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0012FF10};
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

extern "C" void func_0012AA20() {
    func_0013AFD0();
}

extern "C" igMetaEnum* D_00470288;
extern "C" char D_00428888[];
extern "C" const char* D_003EF460[];
extern "C" int D_003EF470[];

extern "C" igMetaEnum* func_0012AA30() {
    if (!D_00470288) {
        D_00470288 = func_0015BF90(D_00428888, D_003EF460, D_003EF470, 3);
    }
    return D_00470288;
}

extern "C" igMetaEnum* D_00470290;
extern "C" char D_004288A0[];
extern "C" const char* D_003EF480[];
extern "C" int D_003EF490[];

extern "C" igMetaEnum* func_0012AA90() {
    if (!D_00470290) {
        D_00470290 = func_0015BF90(D_004288A0, D_003EF480, D_003EF490, 3);
    }
    return D_00470290;
}

igDirEntry* igDirEntry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDirEntry*)func_0015D620(_Meta, pool);
}

void* igDirEntry::instantiateVtable() {
    igDirEntry* object = new (0) igDirEntry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDirEntry::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDirEntry::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igDirEntry",
                                     0x1C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igDirEntry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDirEntry_k_index;
igMetaField* igDirEntry_k_resolveMethod;
igMetaField* igDirEntry_k_refType;
igMetaField* igDirEntry_k_ref;

void igDirEntry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_00128E30, func_00128E30, func_0011D500};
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

void* igDependencyMetaField::instantiateVtable() {
    igDependencyMetaField* object = new (0) igDependencyMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDependencyMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDependencyMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0012B0C0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCompoundMetaField::arkRegister,
                                     igCompoundMetaField::getStaticMeta, getClassMeta,
                                     "igDependencyMetaField", 0x38, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

igMetaObject* igDependencyMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igCompoundMetaField::getStaticMeta() {
    return _Meta;
}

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

unsigned short igDependencyMetaField::vfunc5C() {
    return 8;
}

void igDependencyMetaField::vfunc28() {
    func_0012B170(_fieldList);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0012B170);

igDataList* igDataList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDataList*)func_0015D620(_Meta, pool);
}

void* igDataList::instantiateVtable() {
    igDataList* object = new (0) igDataList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDataList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDataList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igDataList", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igDataList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDataList_k_count;
igMetaField* igDataList_k_capacity;
igMetaField* igDataList_k_data;

void igDataList::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_00121250};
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

void* igStringRefListList::instantiateVtable() {
    igStringRefListList* object = new (0) igStringRefListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringRefListList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStringRefListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igStringRefList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igStringRefListList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

igMetaObject* igStringRefListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igIntListList::instantiateVtable() {
    igIntListList* object = new (0) igIntListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntListList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igIntListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igIntList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igIntListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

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
    igMetaFieldList* object = new (0) igMetaFieldList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMetaFieldList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMetaFieldList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMetaFieldList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     NULL);
    return list;
}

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
    igMetaObjectList* object = new (0) igMetaObjectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMetaObjectList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMetaObjectList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMetaObjectList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     NULL);
    return list;
}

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
    igPointerList* object = new (0) igPointerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPointerList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPointerList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igPointerList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igPointerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igDoubleList::instantiateVtable() {
    igDoubleList* object = new (0) igDoubleList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDoubleList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDoubleList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igDoubleList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igDoubleList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igFloatList* igFloatList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFloatList*)func_0015D620(_Meta, pool);
}

void* igFloatList::instantiateVtable() {
    igFloatList* object = new (0) igFloatList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFloatList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igFloatList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igFloatList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igFloatList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igUnsignedCharList* igUnsignedCharList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedCharList*)func_0015D620(_Meta, pool);
}

void* igUnsignedCharList::instantiateVtable() {
    igUnsignedCharList* object = new (0) igUnsignedCharList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedCharList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedCharList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igUnsignedCharList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igUnsignedCharList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igShortListList* igShortListList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShortListList*)func_0015D620(_Meta, pool);
}

void* igShortListList::instantiateVtable() {
    igShortListList* object = new (0) igShortListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShortListList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igShortListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShortList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igShortListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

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
    igShortList* object = new (0) igShortList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShortList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igShortList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igShortList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igShortList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igUnsignedShortList* igUnsignedShortList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedShortList*)func_0015D620(_Meta, pool);
}

void* igUnsignedShortList::instantiateVtable() {
    igUnsignedShortList* object = new (0) igUnsignedShortList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedShortList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedShortList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igUnsignedShortList", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igUnsignedShortList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igUnsignedIntListNoClean* igUnsignedIntListNoClean::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igUnsignedIntListNoClean*)func_0015D620(_Meta, pool);
}

void* igUnsignedIntListNoClean::instantiateVtable() {
    igUnsignedIntListNoClean* object = new (0) igUnsignedIntListNoClean;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedIntListNoClean::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedIntListNoClean::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedIntList::arkRegister,
                                     igUnsignedIntList::getStaticMeta, getClassMeta,
                                     "igUnsignedIntListNoClean", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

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
    igUnsignedIntList* object = new (0) igUnsignedIntList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igUnsignedIntList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igUnsignedIntList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igUnsignedIntList",
                                     0x14, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igUnsignedIntList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igLongList::instantiateVtable() {
    igLongList* object = new (0) igLongList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLongList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLongList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igLongList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igLongList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igIntListNoClean* igIntListNoClean::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntListNoClean*)func_0015D620(_Meta, pool);
}

void* igIntListNoClean::instantiateVtable() {
    igIntListNoClean* object = new (0) igIntListNoClean;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntListNoClean::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igIntListNoClean::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igIntList::arkRegister,
                                     igIntList::getStaticMeta, getClassMeta, "igIntListNoClean",
                                     0x14, instantiateVtable, NULL, NULL, NULL, NULL);
    return list;
}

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
    igIntList* object = new (0) igIntList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igIntList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igIntList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igIntList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igIntList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igCharListNoClean::instantiateVtable() {
    igCharListNoClean* object = new (0) igCharListNoClean;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCharListNoClean::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igCharListNoClean::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCharList::arkRegister,
                                     igCharList::getStaticMeta, getClassMeta, "igCharListNoClean",
                                     0x14, instantiateVtable, NULL, NULL, NULL, NULL);
    return list;
}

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
    igCharList* object = new (0) igCharList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCharList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igCharList::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta, "igCharList", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igCharList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

void* igContextExtList::instantiateVtable() {
    igContextExtList* object = new (0) igContextExtList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igContextExtList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igContextExtList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igContextExt::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igContextExtList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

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
    igContextExtInfoList* object = new (0) igContextExtInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igContextExtInfoList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igContextExtInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igContextExtInfo::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igContextExtInfoList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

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
    igContextExtInfo* object = new (0) igContextExtInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igContextExtInfo::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igContextExtInfo::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igContextExtInfo", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igContextExtInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igContextExtInfo_k_pMeta;
igMetaField* igContextExtInfo_k_pName;
igMetaField* igContextExtInfo_k_pVendorName;

void igContextExtInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011AAF0, func_00121250};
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

void igContextExt::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igContextExt::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igContext::arkRegister,
                                     igContext::getStaticMeta, getClassMeta, "igContextExt", 0x14,
                                     NULL, NULL, NULL, NULL, NULL);
    return list;
}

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
    igContextList* object = new (0) igContextList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igContextList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igContextList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igContext::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igContextList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igContextList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igContext::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igContext::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igContextExtInfoList::registerClass, igContextExtList::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igContext", 0x14, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igContext::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igContext_k_pExtList;
igMetaField* igContext_k_iNumExts;
igMetaField* igContext_k_pExtInstances;

void igContext::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0, func_0011EDB0};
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

void igCompoundMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igCompoundMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMetaFieldList::registerClass, func_0012F170, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(true, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta,
                                     "igCompoundMetaField", 0x38, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

igMetaObject* igCompoundMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igCompoundMetaField_k_fieldList;

void igCompoundMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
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

unsigned short igCompoundMetaField::vfunc5C() {
    return 1;
}

void igCompoundMetaField::vfunc28() {
    func_0012F220(_fieldList);
}

extern "C" void func_0012F220(igMetaFieldList* list) {
}

/* The factory of igCharMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_0012F230(igMemoryPool* pool) {
    if (igCharMetaField::_Meta && igCharMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igCharMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_0012F2D0(pool);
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
    igCharMetaField* object = new (0) igCharMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCharMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igCharMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0012F540, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igCharMetaField",
                                     0x34, instantiateVtable, func_0012F2D0, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igCharMetaField::getClassMeta() {
    return _Meta;
}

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

igCharArrayMetaField* igCharArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCharArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igCharArrayMetaField::instantiateVtable() {
    igCharArrayMetaField* object = new (0) igCharArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCharArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igCharArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_0012F8C0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCharMetaField::arkRegister,
                                     igCharMetaField::getStaticMeta, getClassMeta,
                                     "igCharArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igCharArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igCharMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igCharArrayMetaField_k_num;

void igCharArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igCharArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

void* igCallStackTracer::instantiateVtable() {
    igCallStackTracer* object = new (0) igCallStackTracer;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCallStackTracer::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igCallStackTracer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedIntListNoClean::arkRegister,
                                     igUnsignedIntListNoClean::getStaticMeta, getClassMeta,
                                     "igCallStackTracer", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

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
    igCallStackTable* object = new (0) igCallStackTable;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCallStackTable::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igCallStackTable::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntListNoClean::registerClass, igIntListNoClean::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igCallStackTable", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igCallStackTable::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igCallStackTable_k_capacity;
igMetaField* igCallStackTable_k_hashCapacity;
igMetaField* igCallStackTable_k_callStacks;
igMetaField* igCallStackTable_k_hashIndex;

void igCallStackTable::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_0011EDB0, func_0011EDB0};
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

/* The factory of igBoolMetaField: through its meta object once that is registered, else directly. */
extern "C" igMetaField* func_0012FF10(igMemoryPool* pool) {
    if (igBoolMetaField::_Meta && igBoolMetaField::_Meta->isRegistered()) {
        return (igMetaField*)func_0015D620(igBoolMetaField::_Meta, pool);
    } else {
        return (igMetaField*)func_0012FFB0(pool);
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
    igBoolMetaField* object = new (0) igBoolMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBoolMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igBoolMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00130220, NULL};
    igObjectRef list = func_0015E830(false, &_Meta, igMetaField::arkRegister,
                                     igMetaField::getStaticMeta, getClassMeta, "igBoolMetaField",
                                     0x34, instantiateVtable, func_0012FFB0, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igBoolMetaField::getClassMeta() {
    return _Meta;
}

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

igBoolArrayMetaField* igBoolArrayMetaField::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBoolArrayMetaField*)func_0015D620(_Meta, pool);
}

void* igBoolArrayMetaField::instantiateVtable() {
    igBoolArrayMetaField* object = new (0) igBoolArrayMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBoolArrayMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igBoolArrayMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_001305A0, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igBoolMetaField::arkRegister,
                                     igBoolMetaField::getStaticMeta, getClassMeta,
                                     "igBoolArrayMetaField", 0x38, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igBoolArrayMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igBoolMetaField::getStaticMeta() {
    return _Meta;
}

igMetaField* igBoolArrayMetaField_k_num;

void igBoolArrayMetaField::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_num"};
    static igMetaField** slots[] = {&igBoolArrayMetaField_k_num};
    static int offsets[] = {0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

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

igAliasMemoryPool* igAliasMemoryPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAliasMemoryPool*)func_0015D620(_Meta, pool);
}

void* igAliasMemoryPool::instantiateVtable() {
    igAliasMemoryPool* object = new (0, D_00470AA0) igAliasMemoryPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAliasMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igAliasMemoryPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventTracker::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryPool::arkRegister,
                                     igMemoryPool::getStaticMeta, getClassMeta,
                                     "igAliasMemoryPool", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igAliasMemoryPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igMemoryPool::getStaticMeta() {
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_001173B0, func_001252B0, func_001252B0, func_001173B0, func_0011EDB0, func_001173B0, func_001252B0, func_0012FF10, func_0012FF10, func_0011EDB0, func_00117A90, func_00116CD0, func_0011EDB0};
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

extern "C" igMetaEnum* D_00470540;
extern "C" char D_00428E30[];
extern "C" const char* D_003EF7F0[];
extern "C" int D_003EF820[];

extern "C" igMetaEnum* func_00130A90() {
    if (!D_00470540) {
        D_00470540 = func_0015BF90(D_00428E30, D_003EF7F0, D_003EF820, 9);
    }
    return D_00470540;
}

extern "C" igMetaEnum* D_00470548;
extern "C" char D_00428E98[];
extern "C" const char* D_003EF850[];
extern "C" int D_003EF860[];

extern "C" igMetaEnum* func_00130AF0() {
    if (!D_00470548) {
        D_00470548 = func_0015BF90(D_00428E98, D_003EF850, D_003EF860, 4);
    }
    return D_00470548;
}

extern "C" igMetaEnum* D_00470550;
extern "C" char D_00428F00[];
extern "C" const char* D_003EF870[];
extern "C" int D_003EF880[];

extern "C" igMetaEnum* func_00130B50() {
    if (!D_00470550) {
        D_00470550 = func_0015BF90(D_00428F00, D_003EF870, D_003EF880, 4);
    }
    return D_00470550;
}

igArenaMemoryPool* igArenaMemoryPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igArenaMemoryPool*)func_0015D620(_Meta, pool);
}

void* igArenaMemoryPool::instantiateVtable() {
    igArenaMemoryPool* object = new (0, D_00470AA0) igArenaMemoryPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igArenaMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igArenaMemoryPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventTracker::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryPool::arkRegister,
                                     igMemoryPool::getStaticMeta, getClassMeta,
                                     "igArenaMemoryPool", 0x90, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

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
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igStructMetaField::instantiateFromPool, func_0011D500, func_0012FF10, func_001173B0, func_001173B0, func_001173B0, func_00117A90, func_001252B0, func_001252B0, func_001173B0, func_001173B0, func_00117A90, func_00116CD0, func_0011EDB0, func_0012FF10, func_0011EDB0, func_001252B0, func_00128E30, func_00128E30, func_001252B0, func_001252B0, func_001173B0, func_001173B0, func_001252B0, func_00117A90, func_0011D500};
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

igStackMemoryPool* igStackMemoryPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStackMemoryPool*)func_0015D620(_Meta, pool);
}

void* igStackMemoryPool::instantiateVtable() {
    igStackMemoryPool* object = new (0, D_00470AA0) igStackMemoryPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStackMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStackMemoryPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventTracker::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryPool::arkRegister,
                                     igMemoryPool::getStaticMeta, getClassMeta,
                                     "igStackMemoryPool", 0x30, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igStackMemoryPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_00116CD0, func_0011D500, func_001173B0, func_00117A90, func_00117A90, func_00117A90, func_0012FF10, func_0012FF10, func_0011EDB0};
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

void* igProgramFile::instantiateVtable() {
    igProgramFile* object = new (0) igProgramFile;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igProgramFile::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igProgramFile::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igFile::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igProgramFile", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igProgramFile::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igProgramFile_k_fileName;
igMetaField* igProgramFile_k_file;

void igProgramFile::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_0011EDB0};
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
    igElfFile* object = new (0) igElfFile;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igElfFile::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igElfFile::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igProgramFile::arkRegister,
                                     igProgramFile::getStaticMeta, getClassMeta, "igElfFile", 0x64,
                                     instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igProgramFile::getStaticMeta() {
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igStructMetaField::instantiateFromPool, func_001252B0, (igMetaFieldFactory)igStructMetaField::instantiateFromPool, func_001252B0, (igMetaFieldFactory)igStructMetaField::instantiateFromPool, func_001252B0, (igMetaFieldFactory)igStructMetaField::instantiateFromPool, func_001252B0, (igMetaFieldFactory)igStructMetaField::instantiateFromPool};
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

extern "C" igMetaEnum* D_004706F0;
extern "C" const char* D_003EFC00[];
extern "C" int D_003EFC10[];

extern "C" igMetaEnum* func_00131A60() {
    if (!D_004706F0) {
        D_004706F0 = func_0015BF90(D_00428E98, D_003EFC00, D_003EFC10, 4);
    }
    return D_004706F0;
}

void* igMallocMemoryPool::instantiateVtable() {
    igMallocMemoryPool* object = new (0, D_00470AA0) igMallocMemoryPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMallocMemoryPool::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMallocMemoryPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEventTracker::registerClass, igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMemoryPool::arkRegister,
                                     igMemoryPool::getStaticMeta, getClassMeta,
                                     "igMallocMemoryPool", 0x70, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igMallocMemoryPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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
    static igMetaFieldFactory factories[] = {func_001252B0, func_001173B0, func_001173B0, func_00117A90, func_001252B0, func_001252B0, func_001173B0, func_001173B0, func_00116CD0, func_0011EDB0, func_0012FF10, func_0011EDB0, func_00128E30, func_001173B0, func_001173B0, func_001252B0};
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

void* igMemoryDescriptorMetaField::instantiateVtable() {
    igMemoryDescriptorMetaField* object = new (0) igMemoryDescriptorMetaField;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMemoryDescriptorMetaField::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMemoryDescriptorMetaField::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00132100, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCompoundMetaField::arkRegister,
                                     igCompoundMetaField::getStaticMeta, getClassMeta,
                                     "igMemoryDescriptorMetaField", 0x38, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

igMetaObject* igMemoryDescriptorMetaField::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

unsigned short igMemoryDescriptorMetaField::vfunc5C() {
    return 4;
}

void igMemoryDescriptorMetaField::vfunc28() {
    func_001321B0(_fieldList);
}

extern "C" void func_0015C570(igMetaField* field, igStringRef name);
extern "C" void func_00161B00(igObjectList* list, igObject* object);
extern "C" char D_004291F0[];
extern "C" void func_001321B0(igObjectList* owner) {
    igMetaField* field = func_00117A90(func_001523F0());
    func_0015C570(field, D_004291F0);
    field->_offset = 0;
    func_0015C6B0(field);
    func_00161B00(owner, field);
    igRef<igMetaField>::release(field);
}

void* igStandardQueue::instantiateVtable() {
    igStandardQueue* object = new (0) igStandardQueue;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStandardQueue::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStandardQueue::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igQueue::arkRegister, igQueue::getStaticMeta,
                                     getClassMeta, "igStandardQueue", 0x2C, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igQueue::getStaticMeta() {
    return _Meta;
}

igMetaField* igStandardQueue_k_insertLock;
igMetaField* igStandardQueue_k_removeLock;
igMetaField* igStandardQueue_k_queueSema;
igMetaField* igStandardQueue_k_capacity;
igMetaField* igStandardQueue_k_insertElement;
igMetaField* igStandardQueue_k_removeElement;
igMetaField* igStandardQueue_k_data;
igMetaField* igStandardQueue_k_maxCapacity;

void igStandardQueue::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_00117A90, func_00117A90, func_00117A90, func_00121250, func_00117A90};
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

void* igPsx2ThreadManager::instantiateVtable() {
    igPsx2ThreadManager* object = new (0) igPsx2ThreadManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2ThreadManager::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2ThreadManager::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igThreadManager::arkRegister,
                                     igThreadManager::getStaticMeta, getClassMeta,
                                     "igPsx2ThreadManager", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igThreadManager::getStaticMeta() {
    return _Meta;
}

void igPsx2ThreadManager::arkRegisterFields() {
    _Meta->_writeProxy = igThreadManager::getClassMeta;
}

void* igPsx2Thread::instantiateVtable() {
    igPsx2Thread* object = new (0) igPsx2Thread;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Thread::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2Thread::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSemaphore::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igThread::arkRegister, igThread::getStaticMeta,
                                     getClassMeta, "igPsx2Thread", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igThread::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2Thread_k_threadID;
igMetaField* igPsx2Thread_k_threadDoneSema;
igMetaField* igPsx2Thread_k_result;
igMetaField* igPsx2Thread_k_isDeferred;
igMetaField* igPsx2Thread_k_stopRequested;
igMetaField* igPsx2Thread_k_atStoppingPoint;

void igPsx2Thread::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0, func_0011D500, func_0012FF10, func_0012FF10, func_0012FF10};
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

void* igPsx2Semaphore::instantiateVtable() {
    igPsx2Semaphore* object = new (0) igPsx2Semaphore;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Semaphore::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2Semaphore::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igSemaphore::arkRegister,
                                     igSemaphore::getStaticMeta, getClassMeta, "igPsx2Semaphore",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igSemaphore::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2Semaphore_k_semaID;
igMetaField* igPsx2Semaphore_k_initCount;
igMetaField* igPsx2Semaphore_k_maxCount;

void igPsx2Semaphore::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_00117A90, func_00117A90};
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

igPsx2Media* igPsx2Media::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2Media*)func_0015D620(_Meta, pool);
}

void* igPsx2Media::instantiateVtable() {
    igPsx2Media* object = new (0) igPsx2Media;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Media::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2Media::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPsx2IopRpcConnection::registerClass, igSemaphore::registerClass, igStringObj::registerClass, NULL};
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igMedia::arkRegister, igMedia::getStaticMeta,
                                     getClassMeta, "igPsx2Media", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igMedia::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2Media_k_headAndTailBuffer;
igMetaField* igPsx2Media_k_connection;
igMetaField* igPsx2Media_k_sema;
igMetaField* igPsx2Media_k_commandBuffer;
igMetaField* igPsx2Media_k_writeBuffer;
igMetaField* igPsx2Media_k_handlePool;
igMetaField* igPsx2Media_k_conversionString;
igMetaField* igPsx2Media_k_initialized;

void igPsx2Media::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_0011EDB0, func_0011EDB0, func_00121250, func_00121250, func_0011D500, func_0011EDB0, func_0012FF10};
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

void* igPsx2LongTimer::instantiateVtable() {
    igPsx2LongTimer* object = new (0) igPsx2LongTimer;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2LongTimer::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2LongTimer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igLongTimer::arkRegister,
                                     igLongTimer::getStaticMeta, getClassMeta, "igPsx2LongTimer",
                                     0x28, instantiateVtable, NULL, NULL, func_00133540, NULL);
    return list;
}

igMetaObject* igLongTimer::getStaticMeta() {
    return _Meta;
}

extern "C" void func_00133540() {
    func_001895A0();
}

void* igPsx2IopRpcConnection::instantiateVtable() {
    igPsx2IopRpcConnection* object = new (0) igPsx2IopRpcConnection;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2IopRpcConnection::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2IopRpcConnection::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igPsx2IopRpcConnection", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igPsx2IopRpcConnection::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igPsx2IopRpcConnection_k_sifData;
igMetaField* igPsx2IopRpcConnection_k_dataMemory;
igMetaField* igPsx2IopRpcConnection_k_sema;

void igPsx2IopRpcConnection::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011D500, func_0011D500, func_001252B0};
    static const char* names[] = {"_sifData", "_dataMemory", "_sema"};
    static igMetaField** slots[] = {&igPsx2IopRpcConnection_k_sifData, &igPsx2IopRpcConnection_k_dataMemory, &igPsx2IopRpcConnection_k_sema};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igPsx2Folder::instantiateVtable() {
    igPsx2Folder* object = new (0) igPsx2Folder;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2Folder::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2Folder::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFolder::arkRegister, igFolder::getStaticMeta,
                                     getClassMeta, "igPsx2Folder", 0xC, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

igMetaObject* igFolder::getStaticMeta() {
    return _Meta;
}

igPsx2File* igPsx2File::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPsx2File*)func_0015D620(_Meta, pool);
}

void* igPsx2File::instantiateVtable() {
    igPsx2File* object = new (0) igPsx2File;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2File::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2File::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igFile::arkRegister, igFile::getStaticMeta,
                                     getClassMeta, "igPsx2File", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, func_00133C00, NULL);
    return list;
}

igMetaField* igPsx2File_k_fBuf;
igMetaField* igPsx2File_k_bufSize;
igMetaField* igPsx2File_k_bufPos;
igMetaField* igPsx2File_k_fileSize;
igMetaField* igPsx2File_k_isBinary;
igMetaField* igPsx2File_k_isOpen;
igMetaField* igPsx2File_k_stringFile;
igMetaField* igPsx2File_k_prefix;

void igPsx2File::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_0011D500, func_0011AAF0};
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

extern "C" void func_00133C00() {
    func_00187EB0();
}

void* igPsx2CallStackTracer::instantiateVtable() {
    igPsx2CallStackTracer* object = new (0) igPsx2CallStackTracer;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPsx2CallStackTracer::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPsx2CallStackTracer::arkRegister() {
    func_001169E0();
    igObjectRef list = func_0015E830(false, &_Meta, igCallStackTracer::arkRegister,
                                     igCallStackTracer::getStaticMeta, getClassMeta,
                                     "igPsx2CallStackTracer", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igCallStackTracer::getStaticMeta() {
    return _Meta;
}

void igPsx2CallStackTracer::arkRegisterFields() {
    _Meta->_writeProxy = igCallStackTracer::getClassMeta;
}

igMemoryPool* igAliasMemoryPool::vfunc170() {
    return _aliasedMemoryPool;
}

void igAliasMemoryPool::vfunc174(igMemoryPool* pool) {
    _aliasedMemoryPool = pool;
    if (pool) {
        _isReassignable = pool->vfunc160(this);
    } else {
        _isReassignable = false;
    }
}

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

void igAliasMemoryPool::vfunc78() {
    vfunc74();
    _isActive = false;
}

bool igAliasMemoryPool::vfunc7C() {
    return _isActive;
}

void* igAliasMemoryPool::vfunc60() {
    return 0;
}

igResult igAliasMemoryPool::init(void* block, unsigned long size, bool arg) {
    return D_0042B278;
}

bool igAliasMemoryPool::vfunc5C() {
    return false;
}

int igAliasMemoryPool::vfunc6C() {
    return 0;
}

igResult igAliasMemoryPool::vfunc80(bool enable) {
    if (enable == false) {
        igRef<igSemaphore> lock = _allocationLock;
        _allocationLock = NULL;
        if (lock) {
            lock->vfunc7C(true);
            lock->vfunc58();
        }
    } else if (enable == true) { /* the game tests the masked flag a second time */
        if (_allocationLock) {
            return D_0042B270;
        }
        igRef<igSemaphore> lock(igSemaphore::instantiateFromPool(func_00160E30(this)), igTakeOver);
        lock->vfunc54();
        _allocationLock = lock;
    }
    return D_0042B270;
}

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

igResult igAliasMemoryPool::vfuncAC(igMemoryPoolInfo* info) {
    igResult result = igMemoryPool::vfuncAC(info);
    return result;
}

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

extern "C" void func_001342A0(igAliasMemoryPool* pool) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc7C(true);
    }
}

extern "C" void func_001342E0(igAliasMemoryPool* pool) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc74();
    }
}

extern "C" void* func_00134310(igAliasMemoryPool* pool, void* result) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc74();
    }
    return result;
}

void* igAliasMemoryPool::vfuncC4(unsigned int size) {
    return vfunc180(0, size, _alignment);
}

void* igAliasMemoryPool::alloc(unsigned int size, unsigned short align) {
    return vfunc180(0, size, align);
}

void* igAliasMemoryPool::vfuncCC(unsigned int count, unsigned int size) {
    unsigned int total = count * size;
    void* block = vfunc180(NULL, total, _alignment);
    if (block != NULL && total != 0) {
        memset(block, 0, total);
    }
    return block;
}

void* igAliasMemoryPool::vfuncD0(unsigned int count, unsigned int size, unsigned short alignment) {
    unsigned int total = count * size;
    void* block = vfunc180(NULL, total, alignment);
    if (block != NULL && total != 0) {
        memset(block, 0, total);
    }
    return block;
}

void* igAliasMemoryPool::vfuncD4(void* block, unsigned int size) {
    return vfunc180(block, size, _alignment);
}

void* igAliasMemoryPool::vfuncD8(void* block, unsigned int size, unsigned short alignment) {
    return vfunc180(block, size, alignment);
}

igResult igAliasMemoryPool::vfuncE4(unsigned short count, unsigned int* sizes, void** blocks) {
    if (_aliasedMemoryPool) {
        return _aliasedMemoryPool->vfuncE4(count, sizes, blocks);
    }
    return D_0042B278;
}

igResult igAliasMemoryPool::vfuncE8(unsigned short count, unsigned int* sizes, void** blocks,
                                     unsigned short* alignments) {
    if (_aliasedMemoryPool) {
        return _aliasedMemoryPool->vfuncE8(count, sizes, blocks, alignments);
    }
    return D_0042B278;
}

void igAliasMemoryPool::vfuncEC(unsigned int count, void** blocks) {
    if (_aliasedMemoryPool) {
        _aliasedMemoryPool->vfuncEC(count, blocks);
    }
}

void igAliasMemoryPool::vfuncF4(void* block) {
    vfunc180(block, -1, _alignment);
}

bool igAliasMemoryPool::vfunc140(void* block) {
    if (_isReassignable) {
        if (_poolIndex == _aliasedMemoryPool->vfunc164(block)) {
            return true;
        }
    } else {
        igMemoryPool* pool;
        if (func_00152280(block, &pool) == D_0042B270) {
            return pool == this;
        }
    }
    return false;
}

unsigned int igAliasMemoryPool::vfunc13C(void* block) {
    return _aliasedMemoryPool->vfunc13C(block);
}

void igAliasMemoryPool::vfunc148(const char* title) {
    if (title && *title) {
        func_00164010(D_004294F0, title);
        func_00164260();
    }
    long netAllocsHigh = _netAllocsHigh;
    long netAllocs = _nAllocs - _nFrees;
    long nFrees = _nFrees;
    long nAllocs = _nAllocs;
    func_00164010(D_00429500, vfunc170() ? func_00159680(vfunc170()) : D_004294F8,
                  (int)vfuncB4(), (int)vfuncB8(), (int)vfunc178(), (int)vfunc17C(),
                  (int)nAllocs, (int)nFrees, (int)netAllocs, (int)netAllocsHigh, (int)vfuncA0());
    func_00164260();
}

igEventTracker* igAliasMemoryPool::vfunc14C() {
    return _eventTracker;
}

void igAliasMemoryPool::vfunc150(igEventTracker* tracker) {
    _eventTracker = tracker;
}

extern "C" char D_004296D0[];
extern "C" char D_00429710[];

/* Dumps the pool: prints D_004296D0 to the named file (opened with D_00429710), or with printf
   when there is no name; under the pool's lock (func_001342A0/func_001342E0). */
void igAliasMemoryPool::vfunc144(unsigned int a, int b, int c, const char* fileName) {
    func_001342A0(this);
    const char* text = D_004296D0;
    if (fileName) {
        igRef<igFile> file = igRef<igFile>(igFile::instantiateFromPool(func_00160E30(this)), igTakeOver);
        if (!file->vfunc5C(fileName, D_00429710)) {
            func_001342E0(this);
            return;
        }
        file->vfunc74(text);
        file->vfunc60();
    } else {
        printf(text);
    }
    func_001342E0(this);
}

int igAliasMemoryPool::vfunc154() {
    return _poolIndex;
}

void igAliasMemoryPool::vfunc158(int arg) {
    _poolIndex = arg;
}

/* Exact in the try (rename31); guarded: the inner `if (block)` repeats the outer test. */
extern "C" igResult func_00152320(void* block, igMemoryPool* pool);
extern "C" igResult func_001523A0(void* block, igMemoryPool* pool);

void* igAliasMemoryPool::vfunc180(void* block, unsigned int size, unsigned short alignment) {
    void* result = NULL;
    func_001342A0(this);
    if (alignment < _alignment) {
        alignment = _alignment;
    }
    while (true) {
        if (size == (unsigned int)-1) {
            result = NULL;
            if (!block) {
                func_001342E0(this);
                return NULL;
            }
            int blockSize = vfunc13C(block);
            _allocedBytes -= blockSize;
            _nFrees++;
            if (_isReassignable) {
                _aliasedMemoryPool->vfunc15C(block, _aliasedMemoryPool);
            } else {
                func_001523A0(block, this);
            }
            _aliasedMemoryPool->vfuncF4(block);
            break;
        }
        if (_allocedBytes + (int)size > _maxSize) {
            if (!vfunc54(size, 1)) {
                result = NULL;
                break;
            }
            continue;
        }
        if (block) {
            if (_aliasedMemoryPool) {
                if (block) { /* the game tests block again here */
                    int blockSize = vfunc13C(block);
                    _allocedBytes -= blockSize;
                    _nFrees++;
                }
                result = _aliasedMemoryPool->vfuncD8(block, size, alignment);
            }
        } else if (_aliasedMemoryPool) {
            result = _aliasedMemoryPool->alloc(size, alignment);
        }
        if (result) {
            _allocedBytes += (int)size;
            if (_allocedBytesHigh < _allocedBytes) {
                _allocedBytesHigh = _allocedBytes;
            }
            _nAllocs++;
            if (_netAllocsHigh < _nAllocs - _nFrees) {
                _netAllocsHigh = _nAllocs - _nFrees;
            }
            if (_isReassignable) {
                _aliasedMemoryPool->vfunc15C(result, this);
            } else {
                func_00152320(result, this);
            }
        }
        break;
    }
    return func_00134310(this, result);
}

extern "C" void func_00134C70() {
    func_001027A0();
}

extern "C" void func_00134C80() {
    func_00102790();
}

extern "C" void func_00134C90() {
    func_00134C70();
    func_00134C80();
}

extern "C" void func_00134CC0() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00134DA0);

extern "C" igMetaEnum* D_00470900;
extern "C" char D_00427ED0[];

extern "C" igMetaEnum* func_00134EA0() {
    if (!D_00470900) {
        D_00470900 = func_0015BF90(D_00427ED0, 0, 0, 0);
    }
    return D_00470900;
}

extern "C" int func_00167CB0(const char* format, ...);
extern "C" const char D_00429720[];
extern "C" bool D_0046E814;

extern "C" void func_00134EF0(igArkCore* core, int version) {
    if (version != 3000 && core->_failOnDllVersionMismatch == 1 && !D_0046E814) {
        int answer = func_00167CB0(D_00429720, 3000, version);
        if (answer == 1) {
            return;
        }
        if (answer == 2) {
            D_0046E814 = 1;
        }
    }
}

/* Initialises the ark core's fields (called from func_00134CD0); returns core. */
extern "C" igArkCore* func_00134F50(igArkCore* core) {
    core->_unknown394._string = NULL;
    core->_unknown398._string = NULL;
    core->_unknown14 = false;
    core->_unknown15 = false;
    core->_unknown16 = false;
    core->_poolsReady = false;
    core->_metaObjectList = NULL;
    core->_unknown30 = NULL;
    core->_unknown20 = NULL;
    core->_unknown24 = NULL;
    core->_unknown28 = NULL;
    core->_unknown2C = NULL;
    core->_registry = NULL;
    core->_unknown44 = NULL;
    core->_unknown48 = NULL;
    core->_unknown70 = false;
    core->_unknown71 = false;
    core->_unknown72 = false;
    core->_unknown73 = false;
    core->_unknown74 = false;
    core->_failOnDllVersionMismatch = false;
    core->_unknown76 = false;
    core->_unknown78 = 0x80000;
    core->_unknown7C = -1;
    core->_unknown80 = -1;
    core->_unknown84 = -1;
    core->_unknown88 = -1;
    core->_unknown8C[0] = 0;
    core->_unknown10C[0] = 0;
    core->_unknown18C[0] = 0;
    core->_eventTrackerFileName[0] = 0;
    core->_symbolsFileName[0] = 0;
    core->_symbolTable = NULL;
    core->_eventTracker = NULL;
    core->_metaObjectPool = NULL;
    core->_unknown5C = false;
    core->_unknown60 = NULL;
    core->_unknown58 = NULL;
    core->_unknown64 = NULL;
    core->_unknown68 = NULL;
    core->_driverDatabase = NULL;
    core->_vTablePointerOffset = 0;
    core->_unknown4C = NULL;
    core->_unknown6C = NULL;
    return core;
}

extern "C" void func_00135010(igMetaObject** meta, const char* name) {
    *meta = func_00120590(NULL);
    func_0015D9B0(*meta, name);
}

/* (alch125) The object behind vtable 0x460A00 (slot 0x98 makes the ark core's arena pool) keeps
   40 named records of 0x90 bytes at 0x14: a key word, then a name. */
struct igNamedPoolRecord {
    igMemoryPool* _key; /* (alch128) slots 0x70/0x74 are called on it */
    char _name[0x80];
    igMemoryPoolInfo* _object84; /* (alch128) passed to func_0015EC00 with the new name; the pool's info (alch387: func_00154A70 copies its fields) */
    unsigned int _flags88; /* (alch440) slot 0xC8 (func_001575E0) tests and clears bit 0 (frees the pool's block) and bit 1 (unmaps it through D_00470B60 slot 0x2C) */
    unsigned int _flags8C; /* bit 26: made on first lookup (func_00154050 calls slot 0xC4) */
};


/* (alch128) An igObject subclass with no meta of its own (slot 0x50 is its getMeta); its
   slots past igObject's are declared from the vtable at 0x460A00. */
class igNamedPoolTable : public igObject {
public:
    virtual igMetaObject* getMeta(); /* 0x50 returns D_0046FAE8 (alch242) */
    virtual void vfunc0C();
    virtual void vfunc30(bool reset);
    virtual void vfunc44();
    virtual igMemoryPool* vfunc54(int index); /* 0x54 the pool at that index, NULL past 40 (alch242) */
    virtual void vfunc58(); /* 0x58 placeholder, signature unknown */
    virtual void vfunc5C(int index, igMemoryPool* pool); /* 0x5C placeholder: func_00155C00 passes (0, pool) and (3, pool) */ /* hand: alch331 */
    virtual const char* vfunc60(int index); /* 0x60 */
    virtual const char* vfunc64(igMemoryPool* key); /* 0x64 */
    virtual void vfunc68(int index, const char* name); /* 0x68 (alch128) */
    virtual int vfunc6C(const char* name); /* 0x6C (alch128) */
    virtual int vfunc70(const char* name); /* 0x70: the record index for a handle name (slot 0x84, func_00154920; alch442) */
    virtual int vfunc74(igMemoryPool* key); /* 0x74 */
    virtual void vfunc78(); /* 0x78 placeholder, signature unknown */
    virtual void vfunc7C(); /* 0x7C placeholder, signature unknown */
    virtual void vfunc80(); /* 0x80 placeholder, signature unknown */
    virtual void vfunc84(); /* 0x84 placeholder, signature unknown */
    virtual igResult vfunc88(int index, igMemoryPoolInfo* info); /* 0x88 copies record index's pool info into info (alch387) */
    virtual igResult vfunc8C(int index, igMemoryPoolInfo* info, int apply); /* 0x8C sets record index (-1 appends) from info; apply makes its pool through slot 0xC4 (alch387) */
    virtual void vfunc90(int flags); /* 0x90 (alch128) */
    virtual void vfunc94(); /* 0x94 (alch128) */
    virtual void vfunc98(); /* 0x98 placeholder, signature unknown */
    virtual void vfunc9C(); /* 0x9C (alch128) */
    virtual void vfuncA0(); /* 0xA0 placeholder, signature unknown */
    virtual void vfuncA4(); /* 0xA4 placeholder, signature unknown */
    virtual void vfuncA8(); /* 0xA8 placeholder, signature unknown */
    virtual void vfuncAC(); /* 0xAC placeholder, signature unknown */
    virtual igResult vfuncB0(); /* 0xB0 returns a result (func_00135790 passes a result slot; alch400) */
    virtual void vfuncB4(); /* 0xB4 placeholder, signature unknown */
    virtual void vfuncB8(); /* 0xB8 placeholder, signature unknown */
    virtual void vfuncBC(); /* 0xBC placeholder, signature unknown */
    virtual void vfuncC0(); /* 0xC0 placeholder, signature unknown */
    virtual igResult vfuncC4(int index, int create); /* 0xC4: makes the record's pool (func_00154050 passes 1) */
    virtual void vfuncC8(int index); /* 0xC8: called for each record */
    virtual void vfuncCC(); /* 0xCC placeholder, signature unknown */
    virtual void vfuncD0(); /* 0xD0 placeholder, signature unknown */
    virtual void vfuncD4(); /* 0xD4 placeholder, signature unknown */
    virtual void vfuncD8(); /* 0xD8 placeholder, signature unknown */
    virtual void vfuncDC(); /* 0xDC placeholder, signature unknown */
    virtual void vfuncE0(); /* 0xE0 placeholder, signature unknown */
    virtual void vfuncE4(); /* 0xE4 placeholder, signature unknown */
    virtual void vfuncE8(); /* 0xE8 placeholder, signature unknown */
    virtual void vfuncEC(); /* 0xEC placeholder, signature unknown */
    virtual void vfuncF0(); /* 0xF0 placeholder, signature unknown */
    virtual void vfuncF4(); /* 0xF4 placeholder, signature unknown */
    virtual void vfuncF8(int level, igMemoryPool* pool); /* 0xF8: func_00159590 with a pool (alch257) */
    virtual void vfuncFC(int level); /* 0xFC: func_00159590 without one (alch257) */
    virtual void vfunc100(int flag); /* 0x100 placeholder: func_00136910 passes 1 after slot 0xA8 */

    int _unknown08;
    int _flags; /* 0x0C (alch128): slot 0x90 sets it, slot 0x94 sets bit 3 */
    igRef<igMemoryPoolContextInfo> _contextInfo; /* 0x10 (alch361: func_001568F0 rebuilds it) */
    igNamedPoolRecord _records[40];
};

extern "C" void func_00186C60(void);
extern "C" igNamedPoolTable* func_00153EF0(void* block);
extern "C" void* func_00159510(size_t size);
extern "C" void func_0015F1D0();
extern "C" void func_0015F2C0();
extern "C" const char D_00426DD0[];
extern "C" const char D_00427600[];
extern "C" const char D_00429880[];
extern "C" const char D_00426FD0[];
extern "C" const char D_00428C40[];
extern "C" const char D_00428BD0[];
extern "C" const char D_00426800[];
extern "C" const char D_00426380[];
extern "C" const char D_00427618[];
extern "C" const char D_00426410[];
extern "C" const char D_004263D0[];
extern "C" const char D_00426AD8[];
extern "C" const char D_00426B00[];
extern "C" const char D_00428420[];
extern "C" const char D_00426780[];
extern "C" const char D_00427150[];
extern "C" const char D_00426C90[];

/* The ark core's start-up: makes the pool table, the core metas and lists, then registers the
   core classes. */
extern "C" void func_00135060(igArkCore* core) {
    __internalObjectList* list;
    igMetaObject* meta;

    core->_unknown14 = true;
    func_00186C60();
    core->_vTablePointerOffset = 0;
    if (!D_00470AC8) {
        igNamedPoolTable* table = (igNamedPoolTable*)func_00159510(0x1694);
        if (table) {
            table = func_00153EF0(table);
        }
        D_00470AC8 = table;
    }
    D_00470AC8->vfuncA0();
    meta = func_00120590(NULL);
    igMetaObject::_Meta = meta;
    func_0015D9B0(meta, D_00426DD0);
    meta = func_00120590(NULL);
    __internalObjectList::_Meta = meta;
    func_0015D9B0(meta, D_00427600);
    meta = func_00120590(NULL);
    igObject::_Meta = meta;
    func_0015D9B0(meta, D_00429880);
    meta = func_00120590(NULL);
    igMetaField::_Meta = meta;
    func_0015D9B0(meta, D_00426FD0);
    func_00135010(&igBoolMetaField::_Meta, D_00428C40);
    func_00135010(&igCharMetaField::_Meta, D_00428BD0);
    func_00135010(&igShortMetaField::_Meta, D_00426800);
    func_00135010(&igUnsignedShortMetaField::_Meta, D_00426380);
    func_00135010(&igIntMetaField::_Meta, D_00427618);
    func_00135010(&igUnsignedIntMetaField::_Meta, D_00426410);
    func_00135010(&igUnsignedLongMetaField::_Meta, D_004263D0);
    func_00135010(&igRefMetaField::_Meta, D_00426AD8);
    func_00135010(&igRawRefMetaField::_Meta, D_00426B00);
    func_00135010(&igEnumMetaField::_Meta, D_00428420);
    func_00135010(&igStringMetaField::_Meta, D_00426780);
    func_00135010(&igMemoryRefMetaField::_Meta, D_00427150);
    func_00135010(&igObjectRefMetaField::_Meta, D_00426C90);
    func_0015F2C0();
    __internalObjectList::_Meta->_parent = igObject::_Meta;
    core->_metaObjectList = (__internalObjectList*)func_00124F30(NULL);
    list = core->_metaObjectList;
    if ((list->_data == NULL ? 0 : (int)(func_0014F670(list->_data) / sizeof(igObject*))) <= 0x400) {
        func_0014CC20(list, 0x400);
    }
    core->_unknown24 = (__internalObjectList*)func_00124F30(NULL);
    core->_unknown28 = (__internalObjectList*)func_00124F30(NULL);
    core->_unknown2C = (__internalObjectList*)func_00124F30(NULL);
    func_0014CFB0(core->_metaObjectList, igObject::_Meta);
    func_0014CFB0(core->_metaObjectList, igMetaObject::_Meta);
    func_0014CFB0(core->_metaObjectList, igMetaField::_Meta);
    D_00470AE8 = (__internalObjectList*)func_00124F30(NULL);
    func_0015F1D0();
    igMetaField::registerClass();
    igBoolMetaField::registerClass();
    igCharMetaField::registerClass();
    igShortMetaField::registerClass();
    igUnsignedShortMetaField::registerClass();
    igIntMetaField::registerClass();
    igUnsignedIntMetaField::registerClass();
    igUnsignedLongMetaField::registerClass();
    igRefMetaField::registerClass();
    igRawRefMetaField::registerClass();
    igEnumMetaField::registerClass();
    igStringMetaField::registerClass();
    igMemoryRefMetaField::registerClass();
    igObjectRefMetaField::registerClass();
    igMetaField_k_externalEnumStorage->_deepCopyMethod = 1;
    func_00138B10(igMetaField_k_shallowCopyMethod, 1);
    func_00138B10(igMetaField_k_deepCopyMethod, 0);
    func_00138B10(igMetaField_k_constructCopyMethod, 0);
    igMetaObject::registerClass();
    __internalObjectList::registerClass();
    igMemoryPool::registerClass();
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    ((igMemoryRefMetaField*)igMetaField_k_default)->_memType = D_00470450;
    igMetaField_k_offset->_typeIndex = igMetaField_k_offset->vfunc54()->_internalIndex;
    core->_poolsReady = true;
    core->_metaObjectCount = core->_metaObjectList->_count;
    core->_metaFieldCount = D_00470AE8->_count;
    igMetaEnum::registerClass();
    igMallocMemoryPool::registerClass();
    igArenaMemoryPool::registerClass();
    igAliasMemoryPool::registerClass();
    igMemoryDictionary::registerClass();
    igCharList::registerClass();
    igCharListNoClean::registerClass();
    igIntList::registerClass();
    igIntListNoClean::registerClass();
    igUnsignedIntList::registerClass();
    igUnsignedIntListNoClean::registerClass();
    igStringTable::registerClass();
    igSymbolTable::registerClass();
    igCallStackTable::registerClass();
    igCallStackTracer::registerClass();
    igPsx2CallStackTracer::registerClass();
    igLocationTable::registerClass();
    igEventTracker::registerClass();
    igFloatMetaField::registerClass();
    igLongMetaField::registerClass();
    igUnsignedCharMetaField::registerClass();
    if (!D_0046F6F8) {
        igRawRefMetaField::registerClass();
    }
    D_0046F6D8 = D_0046F6F8;
    D_00470AC8->vfuncA4();
}

igMetaField* igIntMetaField::vfunc54() {
    return D_0046FCC8;
}

extern "C" const char* func_00135570(igArkCore* core) {
    return core->_unknown394.getString();
}

extern "C" const char* func_00135580(igArkCore* core) {
    return core->_unknown398.getString();
}

extern "C" char* getenv(const char* name);
extern "C" const char D_00429890[];
extern "C" const char D_00429898[];
extern "C" const char D_004298A0[];

/* Sets the core's two counted strings: 0x394 from an environment variable, 0x398 to a fixed
   string (set twice, the first value replaced at once). */
extern "C" void func_00135590(igArkCore* core) {
    igStringRef value;
    value = getenv(D_00429890);
    core->_unknown394 = value;
    core->_unknown398 = D_00429898;
    core->_unknown398 = D_004298A0;
}

/* hand: alch400. The registry file setter as func_00135790 inlines it (the registry is the base of
   every access, as igResource's pool setters); here because igFile is incomplete in igRegistry.h. */
inline void igRegistry::setRegistryFile(igFile* file) {
    if (file) {
        igObjectRef::addRef(file);
    }
    if (_registryFile._ptr) {
        igObjectRef::release(_registryFile._ptr);
    }
    _registryFile._ptr = file;
}
#ifdef NON_MATCHING
extern "C" void func_00135590(igArkCore* core);
extern "C" int func_00165800();
extern "C" bool func_00165840(igRegistry* registry, const char* fileName, const char* path);
extern "C" void func_00151B50(const char* name, const char* data, int size);
extern "C" void func_0014DF40(igMedia* media);
extern "C" void func_0014DFB0(void* value);
extern "C" void func_00188EF0();
extern "C" void func_0013D250(igDriverDatabase* database, igContextList* list);
extern "C" void func_001646F0(igPluginHelper* helper);
extern "C" void func_00164300(igPluginHelper* helper, const char* name, const char* location, igPluginRepository::LOCATION_TYPE type);
extern "C" void func_00167F50();
extern "C" bool func_00166100(igRegistry* registry, int section, const char* name, int* value,
                             int defaultValue, int create);
extern "C" igMemoryPool* func_00152170();
extern "C" void func_0013FDF0(igEventTracker* tracker, int capacity);
extern "C" void func_001461B0();
extern "C" int func_001670A0(igRegistry* registry);
extern "C" igObject* func_00167080(igRegistry* registry, int index);
extern "C" int func_0016C7D0(igStringTable* table, const char* string);
extern "C" igResult func_0015E660(igMetaObject* meta, void* value);
extern "C" void func_0016B740(int create);
extern "C" bool D_0046E790;
extern "C" const char* D_00470C98;
extern "C" const char* D_00470920;
extern "C" const char* D_003EFFF0;
extern "C" const char D_0042B208[];
extern "C" const char* D_00470CA0;
extern "C" int func_00165E70(igRegistry* registry, const char* name, int create);
extern "C" void func_0016C4C0(igStringTable* table, int capacity);
extern "C" void func_0016C4D0(igStringTable* table, int capacity);
extern "C" void func_0016C4E0(igStringTable* table);
extern "C" igMetaObject* func_00136F80(igArkCore* core, const char* name);
extern "C" void func_001681C0(igResource* resource, igDirectory* directory);
extern "C" void func_00135790(igArkCore* core) {
    func_00135590(core);
    core->_registry = igRegistry::instantiateFromPool(NULL);
    if (D_0046E790 && func_00165800()) {
        if (D_00470C98) {
            igRef<igPsx2File> file(igPsx2File::instantiateFromPool(NULL), igTakeReference());
            file->setPrefix(NULL);
            core->_registry->setRegistryFile(file);
            func_00165840(core->_registry, D_00470C98, D_00427ED0);
        } else {
            if (D_00470920) {
                igRef<igMemoryFile> file(igMemoryFile::instantiateFromPool(NULL), igTakeReference());
                func_00151B50("alchemy.ini", D_00470920, strlen(D_00470920));
                core->_registry->setRegistryFile(file);
            }
            func_00165840(core->_registry, D_00427ED0, D_00427ED0);
        }
    }
    igRef<igPsx2Media> media(igPsx2Media::instantiateFromPool(NULL), igTakeReference());
    if (media->_initialized == true) {
        func_0014DF40(media);
        func_0014DFB0(media);
        igMediaFile::registerClass();
        igFile::_Meta->_abstractProxy = (void*)igMediaFile::getStaticMeta;
    }
    if (D_00470CA0) {
        func_00188EF0();
    }
    core->_driverDatabase = igDriverDatabase::instantiateFromPool(NULL);
    func_0013D250(core->_driverDatabase, NULL);
    igIGBFile::registerClass();
    core->_unknown4C = igPluginHelper::instantiateFromPool(NULL);
    func_001646F0(core->_unknown4C);
    func_00164300(core->_unknown4C, "Alchemy", "plugins", (igPluginRepository::LOCATION_TYPE)1);
    core->_unknown0C = core->_metaObjectList->_count;
    core->_unknown10 = D_00470AE8->_count;
    func_00167F50();
    core->_unknown40 = igResource::instantiateFromPool(NULL);
    D_00470910 = core->_unknown40;
    igRef<igDirectory> directory(igDirectory::instantiateFromPool(NULL), igTakeReference());
    directory->setName(D_0042B208);
    func_001681C0(core->_unknown40, directory);
    directory->_loadedRefCount++;
    func_001668A0(core->_registry, 2, "failOnDllVersionMismatch", &core->_failOnDllVersionMismatch, true, 0);
    func_001668A0(core->_registry, 2, "warnOnDllDateMismatch", &core->_unknown76, true, 0);
    func_00166100(core->_registry, 2, "resourceTempMemoryPoolSize", (int*)&core->_unknown48, 0, 0);
    func_00166100(core->_registry, 2, "moveVTablesToScratchPad", &core->_unknown64, 0, 0);
    if (D_00470AC8) {
        D_00470AC8->vfuncB0();
    }
    if (core->_unknown48) {
        core->_unknown44 = igStackMemoryPool::instantiateFromPool(NULL);
        void* block = func_0014F420(core->_unknown48);
        memset(block, 0, core->_unknown48);
        core->_unknown44->init(block, core->_unknown48, true);
        core->_unknown44->vfunc84(core->_unknown44->vfuncA0());
        if (core->_unknown70 && core->_unknown71) {
            igEventTracker* tracker = igEventTracker::instantiateFromPool(func_00152170());
            func_0013FDF0(tracker, 0x4000);
            tracker->vfunc54();
            core->_unknown44->vfunc150(tracker);
        }
        core->_unknown44->vfunc70();
        core->_unknown40->setTemporaryMemoryPool(core->_unknown44);
    }
    func_00166100(core->_registry, 2, "stringPoolStatisticsLevel", &core->_unknown38C, 0, 0);
    func_001461B0();
    D_00470B38 = igTimer::instantiateFromPool(core->_metaObjectPool);
    D_00470B38->vfunc64();
    func_00164010("\n%s\n\n", D_003EFFF0);
    func_00164260();
    if (core->_unknown64) {
        int section = func_00165E70(core->_registry, "CLASSES_TO_VTABLE_CACHE", 1);
        if (section != -1) {
            int count = func_001670A0(core->_registry);
            core->_unknown68 = igStringTable::instantiateFromPool(NULL);
            func_0016C4C0(core->_unknown68, 0x200);
            func_0016C4D0(core->_unknown68, 0x10);
            func_0016C4E0(core->_unknown68);
            for (int i = 0; i < count; i++) {
                igRegistryValue* value = (igRegistryValue*)func_00167080(core->_registry, i);
                if (value && value->_section == section) {
                    igStringObj* text = value->_value;
                    if (text == NULL || (text->_buffer == NULL ? D_003F0408 : text->_buffer) == NULL ||
                        *text->getString() != '0') {
                        char* name = value->_valueName->getString();
                        func_0016C7D0(core->_unknown68, name);
                        if (core->_unknown60) {
                            igMetaObject* meta = func_00136F80(core, name);
                            if (meta) {
                                func_0015E660(meta, core->_unknown60);
                            }
                        }
                    }
                }
            }
        }
    }
    func_0016B740(1);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00135790);
#endif

igMetaObject* igMediaFile::getStaticMeta() {
    return _Meta;
}

extern "C" void func_0013FE10(igEventTracker* tracker, const char* name);
extern "C" const char D_00429998[];

extern "C" void func_00135F90(igArkCore* core) {
    core->_unknown15 = true;
    if (core->_eventTracker) {
        core->_eventTracker->vfuncB0();
        func_0013FE10(core->_eventTracker, D_00429998);
    }
}

extern "C" void func_00169100(igResource* resource);
extern "C" void func_00169000(igResource* resource);
extern "C" void func_001680E0();
extern "C" void func_00163F30(igFile* file);
extern "C" void func_00163FA0(igFile* file);
extern "C" void func_00136720(igArkCore* core);
extern "C" void func_0016B740(int create);

/* Tears the ark core down: stops the pools' event tracking, runs the 0x28 list's functions
   backwards, releases the system classes' metas and field types, the memory pools and the
   registry, then empties the two counted strings at 0x394 and 0x398. */
extern "C" void func_00135FF0(igArkCore* core) {
    igMemoryPool* pool;
    int count;
    int i;

    func_00169100(core->_unknown40);
    if (core->_unknown40->_asyncLoadState) {
        func_00168570(core->_unknown40);
    }
    core->_unknown40->setTemporaryMemoryPool(NULL);
    core->_unknown40->setObjectMemoryPool(NULL);
    core->_unknown40->setDataMemoryPool(NULL);
    func_0016B740(0);
    count = D_00470AB8->_count;
    for (i = 0; i < count; i++) {
        pool = D_00470AB8->_data[i];
        if (pool) {
            pool->vfunc80(false);
            igEventTracker* tracker = pool->vfunc14C();
            if (tracker) {
                func_0013FC50(tracker, 0);
            }
        }
    }
    count = D_00470AB0->_count;
    for (i = 0; i < count; i++) {
        pool = D_00470AB0->_data[i];
        if (pool) {
            pool->vfunc80(false);
            igEventTracker* tracker = pool->vfunc14C();
            if (tracker) {
                func_0013FC50(tracker, 0);
            }
        }
    }
    if (D_00470AC8) {
        D_00470AC8->vfuncBC();
    }
    func_00136720(core);
    core->_unknown16 = true;
    i = core->_unknown28->_count;
    while (--i >= 0) {
        ((void (*)())core->_unknown28->_data[i])();
    }
    igRef<igObject>::release(core->_unknown28);
    core->_unknown28 = NULL;
    func_00169000(core->_unknown40);
    igRef<igObject>::release(core->_driverDatabase);
    igRef<igObject>::release(D_00470B38);
    for (i = core->_unknown10; i < D_00470AE8->_count; i++) {
        igRef<igObject>::release(D_00470AE8->_data[i]);
    }
    for (i = core->_metaObjectList->_count - 1; i >= core->_unknown0C; i--) {
        igRef<igObject>::release(core->_metaObjectList->_data[i]);
    }
    igRef<igObject>::release(core->_unknown4C);
    core->_unknown4C = NULL;
    if (core->_unknown44) {
        core->_unknown44->vfunc78();
        void* block = core->_unknown44->vfunc60();
        if (block) {
            core->_unknown44->init(NULL, 0, false);
            func_0014F610(block);
        }
        core->_unknown40->setTemporaryMemoryPool(NULL);
        igRef<igObject>::release(core->_unknown44);
        core->_unknown44 = NULL;
    }
    if (core->_unknown60) {
        core->_unknown60->vfunc74();
        core->_unknown60->vfunc78();
        igRef<igObject>::release(core->_unknown60);
        core->_unknown60 = NULL;
    }
    if (core->_unknown58) {
        core->_unknown58->vfunc74();
        core->_unknown58->vfunc78();
        igRef<igObject>::release(core->_unknown58);
        core->_unknown58 = NULL;
    }
    if (core->_unknown68) {
        igRef<igObject>::release(core->_unknown68);
        core->_unknown68 = NULL;
    }
    if (core->_symbolTable) {
        igRef<igObject>::release(core->_symbolTable);
        core->_symbolTable = NULL;
    }
    igRef<igObject>::release(core->_registry);
    igRef<igObject>::release(core->_unknown40);
    func_001680E0();
    func_00163F30(NULL);
    func_00163FA0(NULL);
    /* the two counted strings are emptied through igStringRef's assignment */
    core->_unknown394 = NULL;
    core->_unknown398 = NULL;
}

extern "C" const char D_004299A0[];
extern "C" const char D_004299B0[];
extern "C" void func_001671A0(igRegistry* registry);

extern "C" void func_00136720(igArkCore* core) {
    if (core->_eventTracker) {
        core->_eventTracker->vfuncB4();
        func_0013FE10(core->_eventTracker, D_004299A0);
    }
    if (core->_unknown71) {
        igRegistry* registry = D_00470908->_registry;
        igMemoryPool* pool = registry ? func_00160E30(registry) : NULL;
        if (pool) {
            igEventTracker* tracker = pool->vfunc14C();
            if (tracker) {
                tracker->vfuncA8(D_004299B0);
            }
        }
        func_001671A0(registry);
        if (D_00470AC8) {
            D_00470AC8->vfuncD4();
        }
    }
}

extern "C" void func_0014F3E0(void* block);
/* Frees a meta object with its child, instance and field lists (func_0015D9B0 clears its name). */
extern "C" void func_00136800(igMetaObject* meta) {
    if (meta->_children) {
        func_0014F610(meta->_children->_data);
        func_0014F3E0(meta->_children);
    }
    if (meta->_instances) {
        func_0014F610(meta->_instances->_data);
        func_0014F3E0(meta->_instances);
    }
    func_0015D9B0(meta, NULL);
    func_0014F610(meta->_metaFields->_data);
    func_0014F3E0(meta->_metaFields);
    func_0014F3E0(meta);
}

extern "C" void func_00136880(igMetaObject* meta, int start, int end) {
    for (int i = start; i < end; i++) {
        igMetaField* field = (igMetaField*)meta->_metaFields->_data[i];
        if (field->_default) {
            func_0014F3E0(field->_default);
        }
        func_0014F3E0(field);
    }
}

extern "C" igMemoryPool* D_00470A98;
extern "C" void func_00146060(const char* path);
extern "C" __internalObjectList* func_0015DED0(igMetaObject* meta);
extern "C" UnkStringPool* func_0014D0F0(UnkStringPool* pool, short flags);
extern "C" void func_00186C90();

/* Shuts the meta system down: releases the enum metas, the field types and the system classes'
   children, frees the metas past the first three (the list and object-ref field metas and the
   first three go last, field by field). */
extern "C" void func_00136910(igArkCore* core) {
    int count;
    int i;
    int j;
    igMetaObject* meta;
    igObject** data;
    igMetaObject* listMeta;
    igMetaObject* refFieldMeta;
    igObject** metas;
    igMetaObject* baseMeta;
    igMetaObject* fieldMeta;
    igMetaObject* objectMeta;

    D_00470A98 = core->_unknown30;
    D_00470AA0 = core->_unknown30;
    count = core->_unknown24->_count;
    for (i = 0; i < count; i++) {
        igRef<igObject>::release(core->_unknown24->_data[i]);
    }
    igRef<igObject>::release(core->_unknown24);
    func_00146060(NULL);
    igRef<igObject>::release(core->_unknown2C);
    for (i = core->_metaFieldCount; i < core->_unknown10; i++) {
        igRef<igObject>::release(D_00470AE8->_data[i]);
    }
    for (i = core->_unknown0C - 1; i >= 0; i--) {
        igMetaObject* meta = (igMetaObject*)core->_metaObjectList->_data[i];
        __internalObjectList* children = func_0015DED0(meta);
        if (children) {
            children->vfunc44();
            children->vfunc24();
            igRef<igObject>::release(meta->_children);
            meta->_children = NULL;
        }
    }
    if (D_00470AC8) {
        D_00470AC8->vfuncB4();
    }
    for (i = core->_unknown0C - 1; i >= core->_metaObjectCount; i--) {
        igRef<igObject>::release(core->_metaObjectList->_data[i]);
    }
    core->_poolsReady = false;
    {
        __internalObjectList* list = core->_metaObjectList;
        int n = core->_metaObjectCount;
        if (n >= (list->_data == NULL ? 0 : (int)(func_0014F670(list->_data) / sizeof(igObject*)))) {
            func_0014CC20(list, n);
        }
        list->_count = n;
    }
    ((igMemoryRefMetaField*)igMetaField_k_default)->_memType = NULL;
    for (i = 0; i < core->_metaFieldCount; i++) {
        igRef<igObject>::release(D_00470AE8->_data[i]);
    }
    igRef<igObject>::release(D_00470AE8);
    listMeta = NULL;
    refFieldMeta = NULL;
    {
        data = core->_metaObjectList->_data;
        int total = core->_metaObjectList->_count;
        unsigned int size = func_0014F670(data);
        metas = (igObject**)func_0014F420(size);
        memcpy(metas, data, size);
        igRef<igObject>::release(core->_metaObjectList);
        for (j = 0; j < total; j++) {
            igMetaObject* meta = (igMetaObject*)metas[j];
            for (i = 0; i < func_0015E070(meta); i++) {
                func_0015C570(func_0015DB30(meta, i), igStringRef());
            }
        }
        for (i = total - 1; i >= 3; i--) {
            meta = (igMetaObject*)metas[i];
            if (strcmp(meta->_name._string, D_00427600) != 0 && strcmp(meta->_name._string, D_00426C90) != 0) {
                func_0015D9B0(meta, NULL);
                igRef<igObject>::release(meta);
            } else if (strcmp(meta->_name._string, D_00427600) == 0) {
                listMeta = meta;
            } else {
                refFieldMeta = meta;
            }
        }
    }
    objectMeta = (igMetaObject*)metas[2];
    fieldMeta = (igMetaObject*)metas[1];
    baseMeta = (igMetaObject*)metas[0];
    func_00136880(listMeta, func_0015E070(listMeta->_parent), func_0015E070(listMeta));
    func_00136880(refFieldMeta, 22, 25);
    func_00136880(objectMeta, func_0015E070(objectMeta->_parent), func_0015E070(objectMeta));
    func_00136880(fieldMeta, func_0015E070(fieldMeta->_parent), func_0015E070(fieldMeta));
    func_00136880(baseMeta, 0, func_0015E070(baseMeta));
    func_00136800(objectMeta);
    func_00136800(fieldMeta);
    func_00136800(baseMeta);
    func_00136800(listMeta);
    func_00136800(refFieldMeta);
    if (!D_00470A60) {
        void* pool = func_0014D240(0x10);
        if (pool) {
            pool = func_0014D040(pool);
        }
        D_00470A60 = pool;
    }
    func_0014D0F0((UnkStringPool*)D_00470A60, 1);
    func_0014F610(metas);
    core->_unknown14 = false;
    if (D_00470AC8) {
        D_00470AC8->vfuncA8();
        if (D_00470AC8) {
            D_00470AC8->vfunc100(1);
        }
        D_00470AC8 = NULL;
    }
    func_00186C90();
}

extern "C" void func_00136F70(igArkCore* core, igObject* object) {
    func_0014CFB0(core->_metaObjectList, object);
}

extern "C" igObject* func_0014CD10(__internalObjectList* list, igMetaField* field, const char* value);

extern "C" igMetaObject* func_00136F80(igArkCore* core, const char* name) {
    if (core->_poolsReady) {
        return (igMetaObject*)func_0014CD10(core->_metaObjectList, igMetaObject_k_name, name);
    }
    return 0;
}

extern "C" void func_00136FC0(igArkCore* core, igObject* object) {
    func_0014CFB0(core->_unknown24, object);
}

extern "C" void func_00136FD0(igArkCore* core, void (*function)()) {
    func_0014CFB0(core->_unknown28, (igObject*)function);
}

/* Calls function on every meta object, then keeps it for the ones made later (0x2C list). */
extern "C" void func_00136FE0(igArkCore* core, void (*function)(igMetaObject*)) {
    for (int i = 0; i < core->_metaObjectList->_count; i++) {
        function((igMetaObject*)core->_metaObjectList->_data[i]);
    }
    func_0014CFB0(core->_unknown2C, (igObject*)function);
}

/* Calls every function of the 0x2C list with one argument. */
extern "C" void func_00137060(igArkCore* core, void* arg) {
    int count = core->_unknown2C->_count;
    for (int i = 0; i < count; i++) {
        ((void (*)(void*))core->_unknown2C->_data[i])(arg);
    }
}

extern "C" char* D_003F0018;

extern "C" void func_001370E0(igArkCore* core, const char* format) {
    if (format) {
        strncpy(core->_unknown8C, format, 0x7F);
        core->_unknown8C[0x7F] = 0;
    } else {
        core->_unknown8C[0] = 0;
    }
    if (format && *format) {
        D_003F0018 = core->_unknown8C;
    }
}

extern "C" char* D_003F0020;

extern "C" void func_00137150(igArkCore* core, const char* format) {
    if (format) {
        strncpy(core->_unknown10C, format, 0x7F);
        core->_unknown10C[0x7F] = 0;
    } else {
        core->_unknown10C[0] = 0;
    }
    if (format && *format) {
        D_003F0020 = core->_unknown10C;
    }
}

extern "C" char* D_003F0028;

extern "C" void func_001371C0(igArkCore* core, const char* format) {
    if (format) {
        strncpy(core->_unknown18C, format, 0x7F);
        core->_unknown18C[0x7F] = 0;
    } else {
        core->_unknown18C[0] = 0;
    }
    if (format && *format) {
        D_003F0028 = core->_unknown18C;
    }
}

extern "C" void func_00137230(igArkCore* core, const char* name) {
    if (name && *name) {
        strncpy(core->_eventTrackerFileName, name, 0x7F);
        core->_eventTrackerFileName[0x7F] = 0;
    } else {
        core->_eventTrackerFileName[0] = 0;
    }
}

extern "C" void func_00137280(igArkCore* core, const char* name) {
    if (name && *name) {
        strncpy(core->_systemPoolEventTrackerFileName, name, 0x7F);
        core->_systemPoolEventTrackerFileName[0x7F] = 0;
    } else {
        core->_systemPoolEventTrackerFileName[0] = 0;
    }
}

extern "C" void func_001372D0(igArkCore* core, const char* name) {
    if (name) {
        strncpy(core->_symbolsFileName, name, 0x7F);
        core->_symbolsFileName[0x7F] = 0;
    } else {
        core->_symbolsFileName[0] = 0;
    }
}

extern "C" void* func_00137310(size_t size) {
    return malloc(size);
}

extern "C" void func_00137320(void* block) {
    free(block);
}

void igBoolArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_004704A8) {
        igBoolMetaField::registerClass();
    }
    D_004704A8->vfuncC8(data, count * num);
}

unsigned short igBoolArrayMetaField::vfunc5C() {
    return _num;
}

extern "C" void func_001373B0(igBoolArrayMetaField* field, bool value) {
    bool* data;
    int i;

    field->vfunc84(NULL);
    data = (bool*)field->_default;
    for (i = 0; i < field->_num; i++) {
        data[i] = value;
    }
}

int igBoolMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    int number = 0;
    sscanf(string, D_004299D0, &number, &count);
    if (count > 0) {
        *(bool*)value = number != 0;
        return count;
    }
    if (strncasecmp(D_004299D8, string, 4) == 0) {
        *(bool*)value = true;
        return 4;
    }
    if (strncasecmp(D_004299E0, string, 5) == 0) {
        *(bool*)value = false;
        return 5;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__15igBoolMetaFieldFPvi);

igBoolMetaField::igBoolMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 1;
}

unsigned short igBoolMetaField::vfunc5C() {
    return 1;
}

extern "C" void func_001375E0(igMetaField* field, bool value) {
    field->vfunc84(&value);
}

int igBoolMetaField::vfunc64() {
    return 1;
}

extern "C" void func_00137620(igCallStackTable* table, int capacity) {
    table->_capacity = capacity;
}

extern "C" void func_00137630(igCallStackTable* table, int hashCapacity) {
    table->_hashCapacity = hashCapacity;
}

extern "C" void func_00137640(igCallStackTable* table) {
    int capacity = table->_capacity;
    if (capacity >= table->_callStacks->_count) {
        func_0013A370(table->_callStacks, capacity, 4);
    }
    table->vfunc74(table->_hashCapacity);
}

extern "C" void func_001376A0(igCallStackTable* table) {
    table->_callStacks->setCount(0, sizeof(unsigned int));
    table->_callStacks->setCapacity(0, sizeof(unsigned int));
    table->_hashIndex->setCount(0, sizeof(int));
    if (table->_hashIndex) {
        table->_hashIndex->setCount(0, sizeof(int));
        table->_hashIndex->setCapacity(0, sizeof(int));
    }
}

extern "C" void func_00137770(igCallStackTable* table) {
    table->vfunc58(0);
}

int igCallStackTable::vfunc54() {
    int zeros = 0;
    unsigned int* data = (unsigned int*)_callStacks->_data;
    int count = _callStacks->_count;
    for (int i = 0; i < count; data++, i++) {
        if (*data == 0) {
            zeros++;
        }
    }
    return zeros;
}

igResult igCallStackTable::vfunc58(int count) {
    int i;
    int found;
    igUnsignedIntListNoClean* stacks = _callStacks;
    unsigned int* data = (unsigned int*)stacks->_data;
    int size = stacks->_count;
    found = 0;
    if (count == 0) {
        stacks->setCount(0, sizeof(unsigned int));
        return D_0042B270;
    }
    for (i = 0; i < size; i++) {
        if (*data == 0) {
            found++;
            if (found == count) {
                stacks->setCount(i + 1, sizeof(unsigned int));
                return D_0042B270;
            }
        }
    }
    return D_0042B278;
}

unsigned int* igCallStackTable::vfunc5C(int index) {
    if (index < 0 || index >= _callStacks->_count || _callStacks->_data == NULL) {
        return NULL;
    }
    unsigned int* stack = (unsigned int*)_callStacks->_data + index;
    if (index > 0 && stack[-1] != 0) {
        return NULL;
    }
    return stack;
}

extern "C" void func_0013A8E0(igDataList* list, int count, const int* items);

#ifdef NON_MATCHING
int igCallStackTable::vfunc60(unsigned int* stack) {
    int length = 0;
    unsigned int* p = stack;
    while (*p++ != 0) {
        length++;
    }
    int size = length + 1;
    int index = _callStacks->_count;
    if (_callStacks->_capacity < size + index) {
        _callStacks->setCapacity(_callStacks->_capacity * 2, sizeof(unsigned int));
    }
    func_0013A8E0(_callStacks, size, (const int*)stack);
    if (_hashIndex && _hashIndex->_count != 0) {
        vfunc70((unsigned int*)_callStacks->_data + index, index);
    }
    return index;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc60__16igCallStackTableFPUi);
#endif

int igCallStackTable::vfunc64(unsigned int* stack) {
    int index = vfunc68(stack);
    if (index != -1) {
        return index;
    }
    return vfunc60(stack);
}

#ifdef NON_MATCHING
static inline int compareCallStacks(const unsigned int* a, const unsigned int* b) {
    while (*a && *b && *a == *b) {
        a++;
        b++;
    }
    if (*a < *b) {
        return 1;
    }
    if (*a > *b) {
        return -1;
    }
    return 0;
}

int igCallStackTable::vfunc68(unsigned int* stack) {
    if (_hashIndex && _hashIndex->_count != 0) {
        int slot = vfunc6C(stack);
        int i = 0;
        int count = _hashIndex->_count;
        int* table = (int*)_hashIndex->_data;
        for (;;) {
            int entry = table[slot];
            if (entry == -1) {
                return -1;
            }
            if (compareCallStacks((unsigned int*)_callStacks->_data + entry, stack) == 0) {
                return entry;
            }
            if (++slot >= count) {
                slot = 0;
            }
            if (++i >= count) {
                return -1;
            }
        }
    }
    unsigned int* begin;
    unsigned int* end;
    unsigned int* p;
    begin = (unsigned int*)_callStacks->_data;
    p = begin;
    end = begin + _callStacks->_count;
    while (p < end) {
        if (compareCallStacks(stack, p) == 0) {
            return p - begin;
        }
        unsigned int* q = p;
        int length = 0;
        while (*q++ != 0) {
            length++;
        }
        p += length + 1;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc68__16igCallStackTableFPUi);
#endif

unsigned int igCallStackTable::vfunc6C(unsigned int* stack) {
    unsigned int hash = 0;
    unsigned int count = _hashIndex ? _hashIndex->_count : 0;
    if (stack && _hashIndex && count) {
        while (*stack) {
            hash += *stack;
            stack++;
        }
        return hash % count;
    }
    return 0;
}

bool igCallStackTable::vfunc70(unsigned int* stack, int index) {
    int i = 0;
    int capacity = _hashIndex->_count;
    int probes = capacity / 2;
    if (capacity != 0) {
        int slot = vfunc6C(stack);
        for (;;) {
            if (((int*)_hashIndex->_data)[slot] == -1) {
                _hashIndex->set(slot, index);
                break;
            }
            if (++slot >= capacity) {
                slot = 0;
            }
            if (++i >= probes) {
                vfunc74(capacity * 2);
                return false;
            }
        }
    }
    return true;
}

extern "C" const int D_003EFFF8;
void igCallStackTable::vfunc74(int hashCapacity) {
    func_00137630(this, hashCapacity);
    if (hashCapacity) {
        if (!_hashIndex) {
            _hashIndex.instantiate(func_00160E30(this));
        }
        _hashIndex->setCapacity(hashCapacity, sizeof(int));
        _hashIndex->setCount(hashCapacity, sizeof(int));
        int count = _hashIndex->_count;
        int* data = (int*)_hashIndex->_data;
        for (int i = 0; i < count; i++) {
            data[i] = D_003EFFF8;
        }
        unsigned int* begin;
        unsigned int* end;
        unsigned int* stack;
        begin = (unsigned int*)_callStacks->_data;
        stack = begin;
        end = begin + _callStacks->_count;
        while (stack < end) {
            if (!vfunc70(stack, stack - begin)) {
                return;
            }
            unsigned int* p = stack;
            int length = 0;
            while (*p++ != 0) {
                length++;
            }
            stack += length + 1;
        }
    } else if (_hashIndex._ptr) {
        _hashIndex = NULL;
    }
}

unsigned int* igCallStackTracer::vfunc58(int x, int depth) {
    setCount(1, sizeof(unsigned int));
    set(0, D_003F0000);
    return (unsigned int*)_data;
}

bool igCallStackTracer::vfunc5C() {
    igSymbolTable* table = D_00470908->_symbolTable;
    if (table != NULL && table->vfunc54()) {
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
igResult igCallStackTracer::vfunc60(unsigned int key, char* name, char* buffer, int size) {
    char symbol[0x100];
    char file[0x100];
    int line;
    int x;
    igResult result = vfunc64(key, symbol, 0xFF, &line, file, 0xFF, &x);
    vfunc68(key, symbol, line, file, x, name, buffer, size);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc60__17igCallStackTracerFUiPcPci);
#endif

#ifdef NON_MATCHING
extern "C" const char D_004299F0[];

igResult igCallStackTracer::vfunc64(unsigned int key, char* symbol, int symbolSize, int* line, char* file, int fileSize, int* x) {
    igSymbolTable* table = D_00470908->_symbolTable;
    if (table != NULL && table->vfunc54()) {
        unsigned int start = 0;
        unsigned int size = 0;
        if (table->vfunc64(key, symbol, symbolSize, &start, &size, file, fileSize, x) == D_0042B270) {
            *line = key - start;
            return D_0042B270;
        }
    }
    if (symbol) {
        char text[0x14];
        sprintf(text, D_004299F0, key);
        strncpy(symbol, text, symbolSize);
    }
    *line = 0;
    if (file) {
        *file = 0;
    }
    *x = 0;
    return D_0042B278;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc64__17igCallStackTracerFUiPciPiPciPi);
#endif

extern "C" char* D_00470930;
extern "C" char D_004299F8[];
extern "C" char D_004299E8[]; /* "%s" */
extern "C" char D_00429A28[]; /* "%c" */
extern "C" const char D_004299F0[];
extern "C" char D_00429A18[];
extern "C" char D_00429A20[];
extern "C" char* strrchr(const char* s, int c);
extern "C" char* strncat(char* dst, const char* src, size_t n);

igResult igCallStackTracer::vfunc68(unsigned int key, char* symbol, int offset, char* file, int line, char* name, char* buffer, int size) {
    igResult result = D_0042B270;
    char format[0x100];
    char text[0x100];
    char c;

    if (name == NULL || *name == 0) {
        name = D_00470930;
    }
    if (name == NULL || *name == 0) {
        name = D_004299F8;
    }
    if (size != 0) {
        *buffer = 0;
    }
    while ((c = *name) != 0) {
        format[0] = 0;
        name++;
        if (c != '"' && *name == '\'') {
            int n = 0;
            name++;
            while (*name && *name != '\'' && n < 0xFF) {
                if (*name == '\\') {
                    name++;
                    switch (*name) {
                    case 'n':
                        format[n++] = '\n';
                        break;
                    case 'r':
                        format[n++] = '\r';
                        break;
                    case 't':
                        format[n++] = '\t';
                        break;
                    }
                } else {
                    format[n++] = *name;
                }
                name++;
            }
            format[n] = 0;
            if (*name == '\'') {
                name++;
            }
        }
        text[0] = 0;
        switch (c) {
        case 'a':
            sprintf(text, format[0] ? format : D_004299F0, key);
            break;
        case 'f': {
            char* back = strrchr(file, '\\');
            char* slash = strrchr(file, '/');
            char* base;
            if (back && slash) {
                base = slash < back ? back : slash;
            } else if (back) {
                base = back;
            } else {
                base = slash;
            }
            if (base) {
                base++;
            } else {
                base = file;
            }
            if (base && *base) {
                sprintf(text, format[0] ? format : D_004299E8, base);
            }
            break;
        }
        case 'l':
            sprintf(text, format[0] ? format : D_00429A08, line);
            break;
        case 'o':
            sprintf(text, format[0] ? format : D_00429A08, offset);
            break;
        case 'p':
            if (file && *file) {
                sprintf(text, format[0] ? format : D_004299E8, file);
            }
            break;
        case 's':
            sprintf(text, format[0] ? format : D_004299E8, symbol);
            break;
        case '\\':
            switch (*name++) {
            case 'n':
                strcpy(text, "\n");
                break;
            case 'r':
                strcpy(text, "\r");
                break;
            case 't':
                strcpy(text, "\t");
                break;
            }
            break;
        case '"':
            while (*name && *name != '"') {
                if (*name == '\\') {
                    name++;
                    switch (*name) {
                    case 'n':
                        strcat(text, D_00429A10);
                        break;
                    case 'r':
                        strcat(text, D_00429A18);
                        break;
                    case 't':
                        strcat(text, D_00429A20);
                        break;
                    }
                } else {
                    sprintf(text + strlen(text), D_00429A28, *name);
                }
                name++;
            }
            if (*name == '"') {
                name++;
            }
            break;
        default:
            sprintf(text, D_00429A28, c);
            break;
        }
        strncat(buffer, text, size);
    }
    if (size > 1) {
        buffer[size - 1] = 0;
    }
    return result;
}

void igCallStackTracer::vfunc6C() {
}

void igCallStackTracer::vfunc70() {
}

void igCharArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_00470450) {
        igCharMetaField::registerClass();
    }
    D_00470450->vfuncC8(data, count * num);
}

unsigned short igCharArrayMetaField::vfunc5C() {
    return _num;
}

void igCharArrayMetaField::setDefault(int index, char value) {
    vfunc84(NULL);
    char* data = (char*)_default;
    data[index] = value;
}

int igCharMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    int number = 0;
    sscanf(string, D_004299D0, &number, &count);
    *(char*)value = number;
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__15igCharMetaFieldFPvi);

igCharMetaField::igCharMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 1;
}

unsigned short igCharMetaField::vfunc5C() {
    return 1;
}

extern "C" void func_00138B10(igMetaField* field, char value) {
    field->vfunc84(&value);
}

int igCharMetaField::vfunc64() {
    return 1;
}

int igCompoundMetaField::vfunc60() {
    return _size;
}

int igCompoundMetaField::vfunc64() {
    int alignment = 0;
    for (int i = 0; i < _fieldList->_count; i++) {
        int fieldAlignment = ((igMetaField**)_fieldList->_data)[i]->vfunc64();
        if (alignment < fieldAlignment) {
            alignment = fieldAlignment;
        }
    }
    return alignment;
}

void igCompoundMetaField::vfunc68(igObject* object) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc68(object);
    }
}

void igCompoundMetaField::vfunc70(igObject* object) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc70(object);
    }
}

void igCompoundMetaField::vfunc74(igObject* object) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc74(object);
    }
}

void igCompoundMetaField::vfunc78(igObject* object) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc78(object);
    }
}

void igCompoundMetaField::vfunc7C(igObject* object) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc7C(object);
    }
}

void igCompoundMetaField::vfunc80(igObject* object) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc80(object);
    }
}

void igCompoundMetaField::vfunc88(igObject* object, void* source) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc88(object, source);
    }
}

void igCompoundMetaField::vfunc8C(igObject* object, void* source) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc8C(object, source);
    }
}

void igCompoundMetaField::vfunc94(igObject* object, void* source) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc94(object, source);
    }
}

void igCompoundMetaField::vfunc98(igObject* object, void* source) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc98(object, source);
    }
}

void igCompoundMetaField::vfunc9C(igObject* object, int recurse, const char* indent) {
    unsigned int count = _fieldList->_count;
    for (unsigned int i = 0; i < count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfunc9C(object, recurse, indent);
    }
}

void igCompoundMetaField::vfuncA0(igObject* object, igMetaFieldVisitFunction function, void* userData) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfuncA0(object, function, userData);
    }
}

int igCompoundMetaField::vfuncA4(igObject* object, igDirectory* directory) {
    int sum = 0;
    for (int i = 0; i < _fieldList->_count; i++) {
        sum += ((igMetaField**)_fieldList->_data)[i]->vfuncA4(object, directory);
    }
    return sum;
}

int igCompoundMetaField::vfuncA8(igObject* object1, igObject* object2) {
    for (int i = 0; i < _fieldList->_count; i++) {
        if (((igMetaField**)_fieldList->_data)[i]->vfuncA8(object1, object2)) {
            return -1;
        }
    }
    return 0;
}

bool igCompoundMetaField::vfuncAC(igObject* object1, igObject* object2) {
    for (int i = 0; i < _fieldList->_count; i++) {
        if (!((igMetaField**)_fieldList->_data)[i]->vfuncAC(object1, object2)) {
            return 0;
        }
    }
    return 1;
}

bool igCompoundMetaField::vfuncB0(igObject* object1, igObject* object2) {
    for (int i = 0; i < _fieldList->_count; i++) {
        if (!((igMetaField**)_fieldList->_data)[i]->vfuncB0(object1, object2)) {
            return 0;
        }
    }
    return 1;
}

bool igCompoundMetaField::vfuncB4(igObject* object1, igObject* object2) {
    for (int i = 0; i < _fieldList->_count; i++) {
        if (!((igMetaField**)_fieldList->_data)[i]->vfuncB4(object1, object2)) {
            return 0;
        }
    }
    return 1;
}

bool igCompoundMetaField::vfuncB8(igObject* object1, igObject* object2) {
    for (int i = 0; i < _fieldList->_count; i++) {
        if (!((igMetaField**)_fieldList->_data)[i]->vfuncB8(object1, object2)) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncBC__19igCompoundMetaFieldFP8igObject);

int igCompoundMetaField::vfuncC0(void* data, void* memory, igDirectory* directory, bool swap) {
    int size = 0;
    int count = _fieldList->_count;
    int base = _offset;
    for (int i = 0; i < count; i++) {
        igMetaField* field = ((igMetaField**)_fieldList->_data)[i];
        size += field->vfuncC0((char*)data + field->_offset - base, (char*)memory + field->_offset - base, directory, swap);
    }
    return size;
}

int igCompoundMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    int size = 0;
    int count = _fieldList->_count;
    int base = _offset;
    for (int i = 0; i < count; i++) {
        igMetaField* field = ((igMetaField**)_fieldList->_data)[i];
        size += field->vfuncC4((char*)data + field->_offset - base, (char*)memory + field->_offset - base, directory, swap);
    }
    return size;
}

void igCompoundMetaField::vfuncC8(void* data, int count) {
    char* element = (char*)data;
    igMetaFieldList* list = ((igCompoundMetaField*)vfunc54())->_fieldList;
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < list->_count; j++) {
            igMetaField* field = ((igMetaField**)list->_data)[j];
            field->vfuncC8(element + field->_offset, 1);
        }
        element += _size;
    }
}

igMetaField* igCompoundMetaField::vfunc54() {
    return D_00470438;
}

void igCompoundMetaField::vfuncCC(igObject* object) {
    for (int i = 0; i < _fieldList->_count; i++) {
        ((igMetaField**)_fieldList->_data)[i]->vfuncCC(object);
    }
}

extern "C" char D_00429A30[]; /* scan format; its %n count is where the member values start (hand: alch296) */
extern "C" char D_00429A38[]; /* scan format; its %n count is added to the result (hand: alch296) */

int igCompoundMetaField::vfuncD8(void* value, const char* string, int arg) {
    int end;
    int start = 0;
    sscanf(string, D_00429A30, &start);
    igMetaFieldList* list = ((igCompoundMetaField*)vfunc54())->_fieldList;
    for (int i = 0; i < list->_count; i++) {
        igMetaField* field = ((igMetaField**)list->_data)[i];
        field->vfuncD8((char*)value + field->_offset, string + start, arg);
    }
    sscanf(string, D_00429A38, &end);
    return start + end;
}

extern "C" char D_00429A40[]; /* " { " */
extern "C" char D_00429A48[]; /* " } " */
extern "C" void* func_00160C30(igObject* object, unsigned int count, unsigned int size);

/* The member fields' slot 0xDC strings joined between D_00429A40 and D_00429A48, each followed by
   a space (the 9 is both brackets with their spaces and the terminator). */
igStringRef igCompoundMetaField::vfuncDC(void* value, int arg) {
    const char* open = D_00429A40;
    const char* close = D_00429A48;
    igMetaFieldList* list = ((igCompoundMetaField*)vfunc54())->_fieldList;
    int count = list->_count;
    igStringRef* strings = (igStringRef*)func_00160C30(this, count, sizeof(igStringRef));
    int length = 9;
    int i;
    for (i = 0; i < count; i++) {
        igMetaField* field = ((igMetaField**)list->_data)[i];
        strings[i] = field->vfuncDC((char*)value + field->_offset, arg);
        length += strlen(strings[i]._string) + 1;
    }
    char* buffer = (char*)func_00160BA0(this, length);
    strcpy(buffer, open);
    buffer[3] = ' ';
    char* place = buffer + 4;
    for (i = 0; i < count; i++) {
        strcpy(place, strings[i]._string);
        place += strlen(strings[i]._string);
        *place++ = ' ';
    }
    strcpy(place, close);
    igStringRef result(buffer);
    func_00160D80(this, buffer);
    return result;
}

bool igContext::vfunc54(int capability) {
}

int igContext::vfunc58() {
    return 1;
}

extern "C" char D_00428B38[]; /* "igContextExt" */
extern "C" igMetaObject* func_0015E060(const char* name);

/* Builds the context's extension info list once: one igContextExtInfo (meta, name, no vendor)
   for each class below igContextExt (the base itself, index 0, is skipped). */
extern "C" void func_00139D80(igContext* context) {
    if (context->_pExtList == NULL) {
        context->_pExtList = igContextExtInfoList::instantiateFromPool(NULL);
        igObjectRef::release(context->_pExtList);
        context->getMeta(); /* the original makes this call and discards the result too */
        igMetaObject* base = func_0015E060(D_00428B38);
        context->_iNumExts = func_0015DFD0(base) - 1;
        if (context->_iNumExts >= context->_pExtList->_count) {
            func_0013A370(context->_pExtList, context->_iNumExts, 4);
        }
        func_00161BB0(context->_pExtList, context->_iNumExts);
        for (int i = 0; i < context->_iNumExts; i++) {
            igMetaObject* meta = func_0015DF00(base, i + 1);
            igContextExtInfo* info = igContextExtInfo::instantiateFromPool(func_00160E30(context));
            info->_pMeta = meta;
            info->_pName = meta->_name._string;
            info->_pVendorName = NULL;
            context->_pExtList->setObject(i, info);
            igObjectRef::release(info);
        }
    }
}

igMetaObject* igContext::getMeta() {
    return _Meta;
}

extern "C" void func_00139D80(igContext* context);
igContextExtInfoList* igContext::vfunc5C() {
    if (!_pExtList) {
        func_00139D80(this);
    }
    if (_iNumExts <= 0) {
        return NULL;
    }
    return _pExtList;
}

igMetaObject* func_0013A0B0(igContext* context, const char* name) {
    int i;
    bool searching;
    igContextExtInfo* info = NULL;
    if (!context->_pExtList) {
        func_00139D80(context);
    }
    if (context->_iNumExts <= 0) {
        return NULL;
    }
    i = 0;
    searching = true;
    while (i < context->_iNumExts && searching) {
        info = ((igContextExtInfo**)context->_pExtList->_data)[i];
        if (strcmp(info->_pName._string, name) == 0) {
            searching = false;
        } else {
            i++;
        }
    }
    if (searching == true) {
        return NULL;
    }
    return info->_pMeta;
}

igContextExt* igContext::vfunc60(const char* name) {
    igMetaObject* meta = func_0013A0B0(this, name);
    if (meta == NULL) {
        return NULL;
    }
    igContextExt* ext = func_0013A2D0(this, meta);
    if (ext == NULL) {
        ext = (igContextExt*)func_0015D620(meta, func_00160E30(this));
        if (ext != NULL) {
            if (!ext->vfunc68(this)) {
                igObjectRef::release(ext);
                ext = NULL;
            } else {
                func_00161B00(_pExtInstances, ext);
                igObjectRef::release(ext);
                ext->vfunc6C(this);
            }
        }
    }
    return ext;
}

void igContextExt::vfunc6C(igContext* context) {
}

int igContextExt::vfunc68(igContext* context) {
    return 1;
}

extern "C" igContextExt* func_0013A2D0(igContext* context, igMetaObject* meta) {
    for (int i = 0; i < context->_pExtInstances->_count; i++) {
        if (func_00160B00(((igObject**)context->_pExtInstances->_data)[i], meta)) {
            return ((igContextExt**)context->_pExtInstances->_data)[i];
        }
    }
    return NULL;
}

int igDataList::vfunc54() {
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A370);

extern "C" void func_0013A480(igDataList* list, int count, int elementSize) {
    int capacity = list->_capacity;
    capacity = capacity > 4 ? capacity : 4;
    while (capacity < count) {
        if (capacity < 0x400) {
            capacity *= 2;
        } else {
            capacity += 0x400;
        }
    }
    func_0013A370(list, capacity, elementSize);
    list->_count = count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A500);

extern "C" void func_0013A5F0(igDataList* list, int count, const void* items, int elementSize) {
    if (count >= 0 && count != 0) {
        int index = list->_count;
        int newCount = index + count;
        if (newCount <= list->_capacity) {
            list->_count = newCount;
        } else {
            func_0013A480(list, newCount, elementSize);
        }
        memcpy(list->_data + index * elementSize, items, count * elementSize);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A690);

extern "C" void func_0013A710(igDataList* list, int value) {
    int index = list->_count;
    func_0013A480(list, index + 1, sizeof(int));
    ((int*)list->_data)[index] = value;
}

extern "C" int func_0013A770(igDataList* list, void* arg, int (*compare)(void*, void*), int start) {
    int count = list->_count;
    int* item = (int*)list->_data + start;
    for (int i = start; i < count; i++, item++) {
        if (compare(item, arg) == 0) {
            return i;
        }
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A800);

extern "C" void func_0013A8E0(igDataList* list, int count, const int* items) {
    if (count >= 0 && count != 0) {
        int index = list->_count;
        int newCount = index + count;
        if (newCount <= list->_capacity) {
            list->_count = newCount;
        } else {
            func_0013A480(list, newCount, sizeof(int));
        }
        memcpy((int*)list->_data + index, items, count * sizeof(int));
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013A970);

extern "C" void func_0013AA20(igDataList* list, int index) {
    int count = list->_count;
    if (count <= 0 || index < 0 || index >= count) {
        return;
    }
    if (index != count - 1) {
        int* dest = &((int*)list->_data)[index];
        memmove(dest, dest + 1, (count - (index + 1)) * sizeof(int));
    }
    list->_count--;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AB90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013AC80);

extern "C" void func_0013ADA0(igStringRefList* list, const igStringRef* value) {
    int count = list->_count;
    func_0016C390(list, count + 1);
    ((igStringRef*)list->_data)[count] = *value;
}

/* The int list's index of *value at or after start, -1 when absent. */
extern "C" int func_0013AE30(igIntList* list, const int* value, int start) {
    return list->find(*value, start);
}

void igDirEntry::vfunc64(void* ref) {
}

void igDirEntry::vfunc68(igObject* object) {
}

igDirEntry* igDirEntry::vfunc60(igIGBFile* file) {
    return this;
}

bool igDirEntry::vfunc98() {
    return false;
}

void igDirEntry::vfunc94(igIGBFile* file) {
}

void igDirEntry::vfunc90(igIGBFile* file) {
}

void igDirEntry::vfunc88(igIGBFile* file) {
}

void igDirEntry::vfunc8C(igIGBFile* file) {
}

void igDirEntry::vfunc7C(igIGBFile* file) {
}

void igDirEntry::vfunc80(bool useTypeMeta) {
}

void igDirEntry::vfunc84(igIGBFile* file) {
}

void igDirEntry::vfunc74(igIGBFile* file) {
}

void igDirEntry::vfunc78(igIGBFile* file) {
}

void igDirEntry::vfunc70(igIGBFile* file) {
}

void igDirEntry::vfunc6C(igIGBFile* file) {
}

void igDirEntry::vfunc28() {
    igObject::vfunc28();
    func_0015EC00(this, NULL);
}

void igDirEntry::vfunc54(void* arg) {
    _ref = arg;
}

void igDirEntry::vfunc58() {
}

void igDirEntry::vfunc5C(igObject* object) {
}

/* Registers the directory entry classes and igInfo/igResource where they aren't yet. */
extern "C" void func_0013AFD0() {
    if (!igDirEntry::_Meta || !igDirEntry::_Meta->isRegistered()) {
        igDirEntry::registerClass();
    }
    if (!igObjectDirEntry::_Meta || !igObjectDirEntry::_Meta->isRegistered()) {
        igObjectDirEntry::registerClass();
    }
    if (!igMemoryDirEntry::_Meta || !igMemoryDirEntry::_Meta->isRegistered()) {
        igMemoryDirEntry::registerClass();
    }
    if (!igExternalDirEntry::_Meta || !igExternalDirEntry::_Meta->isRegistered()) {
        igExternalDirEntry::registerClass();
    }
    if (!igExternalIndexedEntry::_Meta || !igExternalIndexedEntry::_Meta->isRegistered()) {
        igExternalIndexedEntry::registerClass();
    }
    if (!igExternalInfoEntry::_Meta || !igExternalInfoEntry::_Meta->isRegistered()) {
        igExternalInfoEntry::registerClass();
    }
    if (!igInfo::_Meta || !igInfo::_Meta->isRegistered()) {
        igInfo::registerClass();
    }
    if (!igResource::_Meta || !igResource::_Meta->isRegistered()) {
        igResource::registerClass();
    }
}

extern "C" void func_00168E40(igResource* resource, const char* name);
extern "C" int func_0013C590(igDirectory* directory);
extern "C" igInfo* func_0013B940(igDirectory* directory, int index);

/* Releases the external directories from the managing resource and clears every info's
   back pointer to this directory. */
void igDirectory::vfunc2C() {
    int i;
    int count;
    if (_managingResource) {
        for (i = 0; i < _externalDirectoryList->_count; i++) {
            func_00168E40(_managingResource, ((igDirectory**)_externalDirectoryList->_data)[i]->_name._string);
        }
    }
    count = func_0013C590(this);
    for (i = 0; i < count; i++) {
        igInfo* info = func_0013B940(this, i);
        if (info->_directory == this) {
            info->_directory = NULL;
        }
    }
    igObject::vfunc2C();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B210);

extern "C" igDirEntry* func_0013B310(igDirectory* dir, int index) {
    return func_0013B450(dir, index);
}

extern "C" void* func_0013B320(igDirectory* directory, int index) {
    if (directory->_refList) {
        return ((void**)directory->_refList->_data)[index];
    }
    return ((igDirEntry**)directory->_data)[index]->_ref;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B360);

extern "C" igDirEntry* func_0013B450(igDirectory* dir, int index) {
    if (dir->_refList) {
        igDirEntry* entry = ((igDirEntry**)dir->_data)[index];
        entry->vfunc54(func_0013B320(dir, index));
        entry->_index = index;
        return entry;
    }
    return ((igDirEntry**)dir->_data)[index];
}

#ifdef NON_MATCHING
/* Replaces oldObject by newObject in the directory: in each entry (or the reference list) that
   holds it, and in every object-reference field of the objects the directory's object entries
   hold. Returns the number of references replaced. */
extern "C" int func_0013B4D0(igDirectory* directory, igObjectRef oldObject, igObjectRef newObject) {
    int replaced = 0;
    for (int i = 0; i < directory->_count; i++) {
        if (func_0013B320(directory, i) == oldObject) {
            if (directory->_refList) {
                if (oldObject._ptr) {
                    igObjectRef::release(oldObject._ptr);
                }
                if (newObject._ptr) {
                    igObjectRef::addRef(newObject._ptr);
                }
                directory->_refList->set(i, newObject);
            } else {
                ((igDirEntry**)directory->_data)[i]->vfunc54(newObject);
            }
            replaced++;
        }
        igObjectDirEntry* entry = igDynamicCast<igObjectDirEntry>(func_0013B450(directory, i));
        if (!entry) {
            continue;
        }
        igObjectRef object = (igObject*)entry->_ref;
        if (object == NULL) {
            continue;
        }
        int count = func_0015E070(object->getMeta());
        for (int j = 0; j < count; j++) {
            igObjectRefMetaField* field = igDynamicCast<igObjectRefMetaField>(func_0015DB30(object->getMeta(), j));
            if (field && *(igObject**)((char*)object._ptr + field->_offset) == oldObject._ptr) {
                func_00163050(field, object, newObject);
                replaced++;
            }
        }
    }
    return replaced;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B4D0);
#endif

igMetaObject* igObject::getMeta() {
    return _Meta;
}

extern "C" void func_0013B7C0(igDirectory* directory, const char* name) {
    func_0013B800(directory, func_00161F90(directory->_infoList, igNamedObject_k_name, name));
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013B800);

extern "C" void func_00161B00(igObjectList* list, igObject* object);

extern "C" void func_0013B8E0(igDirectory* directory, igInfo* info) {
    func_00161B00(directory->_infoList, info);
    info->_directory = directory;
}

extern "C" igObject* func_0013B920(igDirectory* directory, const char* name) {
    return func_00161F90(directory->_infoList, igNamedObject_k_name, name);
}

extern "C" igInfo* func_0013B940(igDirectory* directory, int index) {
    if (index > -1 && index < directory->_infoList->_count) {
        return ((igInfo**)directory->_infoList->_data)[index];
    }
    return NULL;
}

extern "C" bool func_0013B980(igDirectory* directory, igIGBFile* file, igObject* object) {
    for (int i = 0; i < directory->_infoList->_count; i++) {
        igInfo* info = ((igInfo**)directory->_infoList->_data)[i];
        if (info->_resolveState == true && info->vfunc54(file, object) == true) {
            return true;
        }
    }
    return false;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BA30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BAF0);

extern "C" int func_0013BAF0(igObject* object, igMetaField* field, void* userData);
extern "C" int func_0013BC80(igDirectory* dir, igMetaField* field, igObject* object);

extern "C" int func_0013BBF0(igDirectory* dir, igObject* object, const char* name, int flags) {
    if (object) {
        func_00160930(object, func_0013BAF0, dir);
        int index = func_0013BC80(dir, igDirEntry_k_ref, object);
        func_0015EC00(func_0013B450(dir, index), name);
        return index;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BC80);

extern "C" int func_0013BD80(igDirectory* dir, igObject* object, const char* name, igDirEntry::ResolveMethod method) {
    int index = 0;
    if (!object) {
        return -1;
    }
    if (dir->_count > 0) {
        index = func_0013BC80(dir, igDirEntry_k_ref, object);
        if (index < dir->_count && func_0013B320(dir, index) == object) {
            return -1;
        }
    }
    /* the game tests object again here and before func_001613B0 */
    if (object) {
        object->vfunc44();
        if (func_00160B00(dir, igIGBFile::_Meta)) {
            if (dir->_autoWriteFilePreProcessState == true) {
                object->vfunc38();
            }
            igMetaObject* (*proxy)() = object->getMeta()->_writeProxy;
            if (proxy) {
                dir->_concreteState = false;
                object->vfunc48(proxy());
            }
        }
    }
    igRef<igObjectDirEntry> entry(igObjectDirEntry::instantiateFromPool(func_00160E30(dir)), igTakeOver);
    entry->_index = index;
    dir->insert(index, entry);
    if (name) {
        func_0015EC00(entry, name);
    }
    entry->_resolveMethod = method;
    entry->_refType = igDirEntry::kObjectRef;
    entry->vfunc54(object);
    if (object) {
        func_001613B0(entry, object->getMeta());
    }
    return index;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013BF90);

/* Adds a raw-memory entry for memory to the directory (igRawRefMetaField's write path): -1 for
   NULL or memory already entered at its place, else the new entry's index. */
extern "C" int func_0013C170(igDirectory* directory, void* object, void* name, int arg3) {
    int index;
    if (!object) {
        return -1;
    }
    index = func_0013BC80(directory, igDirEntry_k_ref, (igObject*)object);
    if (directory->_count > 0 && index < directory->_count && func_0013B320(directory, index) == object) {
        return -1;
    }
    igRef<igDirEntry> entry(igDirEntry::instantiateFromPool(func_00160E30(directory)), igTakeOver);
    func_0015EC00(entry, (const char*)name);
    entry->_resolveMethod = (igDirEntry::ResolveMethod)arg3;
    entry->_refType = igDirEntry::kRawRef;
    entry->vfunc54(object);
    entry->_index = index;
    directory->insert(index, entry);
    return entry->_index;
}

igMetaObject* igDirEntry::getMeta() {
    return _Meta;
}

extern "C" void* func_0013C2E0(igObjectList* list, const char* name) {
    igDirEntry* entry = (igDirEntry*)func_00161F90(list, igNamedObject_k_name, name);
    if (entry == NULL) {
        return NULL;
    }
    return entry->_ref;
}

extern "C" void* func_0013C320(igObjectList* list, const char* name) {
    igDirEntry* entry = (igDirEntry*)func_00161F90(list, igNamedObject_k_name, name);
    if (entry == NULL) {
        return NULL;
    }
    if (func_00160B00(entry, igObjectDirEntry::_Meta)) {
        return entry->_ref;
    }
    return NULL;
}

extern "C" igObject* func_0013C380(igObjectList* list, const char* name) {
    return func_00161F90(list, igNamedObject_k_name, name);
}

/* Makes the directory concrete once: hands each object entry's object its type meta (slot
   0x4C) when that meta has an abstract proxy. */
extern "C" void func_0013C390(igDirectory* dir) {
    if (dir->_concreteState == 1) {
        return;
    }
    unsigned int count = dir->_count;
    for (unsigned int i = 0; i < count; i++) {
        igObjectDirEntry* entry = (igObjectDirEntry*)func_0013B450(dir, i);
        if (entry && func_00160B00(entry, igObjectDirEntry::_Meta)) {
            igMetaObject* meta = entry->_typeMeta;
            if (meta && meta->_abstractProxy) {
                ((igObject*)entry->_ref)->vfunc4C(meta);
            }
        }
    }
    dir->_concreteState = 1;
}

extern "C" void func_0013C450(igDirectory* directory, const char* name) {
    directory->_name = name;
}

bool igDirectory::vfunc5C(igExternalDirEntry* entry) {
    if (entry->_entryName._string) {
        igDirEntry* found = (igDirEntry*)func_0013C380(this, entry->_entryName._string);
        if (found) {
            entry->vfunc54(found->_ref);
            return true;
        }
    } else {
        int index = entry->_entryIndex;
        int count = _count;
        if (index >= 0 && index < count) {
            entry->vfunc54(func_0013B450(this, index)->_ref);
            return true;
        }
    }
    return false;
}

extern "C" int func_0013C590(igDirectory* directory) {
    return directory->_infoList->_count;
}

void igDoubleArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_004701E0) {
        igDoubleMetaField::registerClass();
    }
    D_004701E0->vfuncC8(data, count * num);
}

unsigned short igDoubleArrayMetaField::vfunc5C() {
    return _num * 8;
}

int igDoubleMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_00429A50, value, &count);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__17igDoubleMetaFieldFPvi);

unsigned short igDoubleMetaField::vfunc5C() {
    return 8;
}

extern "C" void func_0013C700(igMetaField* field, double value) {
    field->vfunc84(&value);
}

int igDoubleMetaField::vfunc64() {
    return 8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc28__16igDriverDatabaseFv);

extern "C" void func_0013DA40(igDriverDatabase* database);
void igDriverDatabase::vfunc2C() {
    func_0013DA40(this);
    igObject::vfunc2C();
}

extern "C" void func_0016ACE0(igStringObj* string, const char* value);

extern "C" void func_0013C8F0(igDriverDatabase* database, int index, const char* value) {
    func_0016ACE0(((igStringObj**)database->_currentProperties->_data)[index], value);
}

extern "C" const char* D_003F0408;

extern "C" const char* func_0013C910(igDriverDatabase* database, int index) {
    const char* string = ((igStringObj**)database->_currentProperties->_data)[index]->_buffer;
    if (!string) {
        string = D_003F0408;
    }
    return string;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013C940);

extern "C" igStringRef func_0013D210(igStringRefList* list, int index);

/* The value of name in the sub-property section, from its counted names list and the value at the
   same index; null when the section has no names or the name is absent. */
extern "C" const char* func_0013CEF0(igDriverDatabase* database, int section, const char* name) {
    igRef<igStringRefList> names;
    igRef<igStringRefList> values;
    igStringRefList* list = ((igStringRefList**)database->_subPropertyNames->_data)[section];
    if (!list) {
        return NULL;
    }
    names = list;
    values = ((igStringRefList**)database->_subPropertyValues->_data)[section];
    int index;
    {
        igStringRef key(name);
        index = func_0013AE30((igIntList*)(igStringRefList*)names, (const int*)&key, 0);
    }
    if (index >= 0) {
        return func_0013D210(values, index)._string;
    }
    return NULL;
}

extern "C" igStringRef func_0013D210(igStringRefList* list, int index) {
    return ((igStringRef*)list->_data)[index];
}

extern "C" int func_0013DF00(igStringObj* string);
extern "C" int func_0013DF30(igStringObj* string);
extern "C" int func_0013DF60(igStringObj* string);

/* Fills the database's first properties from the three default strings, then lets each context
   in list add its own. */
extern "C" void func_0013D250(igDriverDatabase* database, igContextList* list) {
    igRef<igStringObj> string(igStringObj::instantiateFromPool(func_00160E30(database)), igTakeOver);
    if (func_0013DF00(string)) {
        const char* text = string->_buffer;
        func_0013C8F0(database, 0, text == NULL ? D_003F0408 : text);
    }
    if (func_0013DF30(string)) {
        const char* text = string->_buffer;
        func_0013C8F0(database, 6, text == NULL ? D_003F0408 : text);
    }
    if (func_0013DF60(string)) {
        const char* text = string->_buffer;
        func_0013C8F0(database, 7, text == NULL ? D_003F0408 : text);
    }
    if (!list || !list->_count) {
        return;
    }
    for (int i = 0; i < list->_count; i++) {
        ((igContext**)list->_data)[i]->vfunc64(database);
    }
}

void igContext::vfunc64(igDriverDatabase* database) {
}

extern "C" void func_0013DD90(igDriverDatabase* database, igFile* file);
extern "C" char D_00429AD8[];
extern "C" char D_00429AE8[];
/* Opens the driver database file: the given name (drivers.ini when empty) in the current
   directory, then under the given path or the core's first search path, then under its second;
   reads the file found and closes it. */
extern "C" bool func_0013D410(igDriverDatabase* database, const char* fileName, const char* path) {
    igStringRef name(fileName);
    if (!name._string || !strlen(name._string)) {
        name = D_00429AD8;
    }
    database->_databaseFile.instantiate(func_00160E30(database));
    igFile* file = database->_databaseFile->vfunc5C(name._string, D_00429AE8);
    if (!file) {
        if (!path || !strlen(path)) {
            path = func_00135570(D_00470908);
        }
        if (path && strlen(path)) {
            igRef<igFolder> folder(igFolder::instantiateFromPool(func_00160E30(database)), igTakeOver);
            folder->setFolderName(path);
            file = database->_databaseFile->vfunc5C(folder->vfunc54(name._string)->getString(), D_00429AE8);
        }
    }
    if (!file) {
        igRef<igFolder> folder(igFolder::instantiateFromPool(func_00160E30(database)), igTakeOver);
        folder->setFolderName(func_00135580(D_00470908));
        file = database->_databaseFile->vfunc5C(folder->vfunc54(name._string)->getString(), D_00429AE8);
    }
    if (!file) {
        database->_databaseFile = NULL;
        return false;
    }
    func_0016ACE0(database->_databaseFileName, file->_fileName._string);
    func_0013DD90(database, database->_databaseFile);
    database->_databaseFile->vfunc60();
    database->_databaseFile = NULL;
    return true;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013D960);

extern "C" bool func_0013D9E0(igDriverDatabase* database, char* text, const char* name) {
    if (!text) {
        return false;
    }
    func_0016ACE0(database->_databaseFileName, name);
    func_0013DE50(database, text);
    return true;
}

extern "C" void func_0016AD40(igStringObj* string);

extern "C" void func_0013DA40(igDriverDatabase* database) {
    func_0016AD40(database->_rawDatabase);
}

extern "C" igDataList* func_0013DA50(igDriverDatabase* database) {
    void* item;
    igDataList* list = igDataList::instantiateFromPool(func_00160E30(database));
    database->_currentLine = 1;
    const char* string = database->_rawDatabase->_buffer;
    if (!string) {
        string = D_003F0408;
    }
    database->_dbIndex = string;
    do {
        item = func_0013E110(database);
        if (item) {
            int index = list->getCount();
            if (index < list->getCapacity()) {
                list->_count++;
            } else {
                func_0013A480(list, index + 1, sizeof(void*));
            }
            ((void**)list->_data)[index] = item;
        }
    } while (item);
    return list;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DB20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __dt__21igDriverDatabaseEntryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DC60);

extern "C" int func_0013DD80(igDriverDatabase* database, igRegistry* registry, int section, int a) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DD90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DE50);

extern "C" int func_0013DF00(igStringObj* string) {
    func_0016ACE0(string, D_00429AF0);
    return 1;
}

extern "C" int func_0013DF30(igStringObj* string) {
    func_0016ACE0(string, D_00429AF8);
    return 1;
}

extern "C" int func_0013DF60(igStringObj* string) {
    func_0016ACE0(string, D_00429AF0);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013DF90);

/* Reads one line from a text cursor into buf (at most size - 2 characters, then "\n"). */
extern "C" int func_0013E070(void* unused, char** cursor, char* buf, int size) {
    int n = 0;
    int c = *(*cursor)++;
    int result;
    while (c != '\n' && c != '\r' && c != '\0') {
        if (n < size - 2) {
            buf[n] = c;
        }
        c = *(*cursor)++;
        n++;
    }
    if (n > size - 2) {
        n = size - 2;
    }
    buf[n] = '\n';
    buf[n + 1] = '\0';
    result = n > 0;
    if (!result) {
        result = c != '\0';
    }
    return result;
}

/* Entries of the driver database text file (invented names; docs/proposed-names.md). The
   vtable sits after `_type` at 0x4; each vtable's one virtual is the deleting destructor
   (base 0x00461C38 at 0x13DC10, settings 0x00461C18 at 0x13F5B0, section 0x00461C08
   at 0x13F770; a third, 0x00461C28 func_0013F490, is unused here). */
class igDriverDatabaseEntry {
public:
    int _type; /* 1 settings, 0 section */
    virtual ~igDriverDatabaseEntry();
};

class igDriverDatabaseSettings : public igDriverDatabaseEntry {
public:
    igDataList* _values;
    igStringObj* _name;
    igDriverDatabaseSettings(); /* 0x13F550 */
    virtual ~igDriverDatabaseSettings();
};

class igDriverDatabaseSection : public igDriverDatabaseEntry {
public:
    int _section; /* index into the 13 names at D_00429A60 */
    igStringObj* _name;
    igDataList* _values;
    int _unk14;
    igStringObj* _unk18;
    igDriverDatabaseSection(int section); /* 0x13F700 */
    virtual ~igDriverDatabaseSection();
};

extern "C" char D_00429B00[];
extern "C" const char* D_00429A60[];
extern "C" void func_0013E740(igDriverDatabase* database);
extern "C" bool func_0013E800(igDriverDatabase* database, igStringObj** string);
extern "C" bool func_0013EA10(igDriverDatabase* database, igDriverDatabaseSettings* entry);
extern "C" bool func_0013ED10(igDriverDatabase* database, igDriverDatabaseSection* entry);

#ifdef NON_MATCHING
/* Reads the next database entry: a "SETTINGS" block or one of the 13 named sections; returns it,
   or NULL at the end of the text or when it fails to parse. */
extern "C" void* func_0013E110(igDriverDatabase* database) {
    void* result = NULL;
    int i;
    int section;
    bool found;
    igStringObj* string = NULL;
    func_0013E740(database);
    if (*database->_dbIndex == '\0') {
        return NULL;
    }
    if (func_0013E800(database, &string)) {
        const char* text = string->_buffer;
        if (strcmp(text == NULL ? D_003F0408 : text, D_00429B00) == 0) {
            igDriverDatabaseSettings* settings = new igDriverDatabaseSettings;
            if (func_0013EA10(database, settings)) {
                result = settings;
            } else {
                delete settings;
            }
        } else {
            section = -1;
            found = false;
            for (i = 0; i < 13; i++) {
                const char* name = D_00429A60[i];
                text = string->_buffer;
                if (strcmp(text == NULL ? D_003F0408 : text, name) == 0) {
                    section = i;
                    found = true;
                    break;
                }
            }
            if (found) {
                igDriverDatabaseSection* entry = new igDriverDatabaseSection(section);
                if (func_0013ED10(database, entry)) {
                    result = entry;
                } else {
                    delete entry;
                }
            }
        }
        igObjectRef::release(string);
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013E110);
#endif

extern "C" int func_0013EF60(igDriverDatabase* database, int section);
extern "C" int func_0013E5B0(igDriverDatabase* database, igStringObj* name, igRegistry* registry,
                             int current);
extern "C" void func_0013E490(igDriverDatabase* database, igDataList* values, igRegistry* registry,
                              int section);
extern "C" const char* func_0013CEF0(igDriverDatabase* database, int section, const char* name);
extern "C" bool func_0013EFD0(igDriverDatabase* database, int kind, const char* value, int unk14,
                              const char* name);

extern "C" void func_0013E300(igDriverDatabase* database, igDriverDatabaseEntry* entry, igRegistry* a,
                              int b) {
    int i;
    if (entry->_type == 1) {
        igDriverDatabaseSettings* settings = (igDriverDatabaseSettings*)entry;
        int index = func_0013E5B0(database, settings->_name, a, b);
        if (index != -1) {
            func_0013E490(database, settings->_values, a, index);
        }
    } else {
        igDriverDatabaseSection* section = (igDriverDatabaseSection*)entry;
        igStringObj* key = section->_unk18;
        const char* value;
        if (key && key->_length) {
            const char* text = key->_buffer;
            value = func_0013CEF0(database, section->_section, text == NULL ? D_003F0408 : text);
        } else {
            value = func_0013C910(database, section->_section);
        }
        bool ok;
        if (!value || strlen(value) == 0) {
            ok = false;
        } else {
            const char* text = section->_name->_buffer;
            ok = func_0013EFD0(database, func_0013EF60(database, section->_section), value,
                               section->_unk14, text == NULL ? D_003F0408 : text);
        }
        if (ok) {
            for (i = 0; i < section->_values->_count; i++) {
                func_0013E300(database, ((igDriverDatabaseEntry**)section->_values->_data)[i], a, b);
            }
        }
    }
}

extern "C" char D_00427ED0[];
extern "C" bool func_001661C0(igRegistry* registry, int section, const char* name,
                              igRef<igStringObj>* value, const char* defaultValue, int a);
extern "C" int func_00167100(igRegistry* registry, int section, const char* name, const char* value);
/* One name = value line of a driver database settings block (invented). */
struct UnkDriverDatabaseValue {
    igStringObj* _name;
    igStringObj* _value;
};

/* Writes each name = value pair of a settings block into the registry section, reading the
   current value first. */
extern "C" void func_0013E490(igDriverDatabase* database, igDataList* values, igRegistry* registry,
                              int section) {
    igRef<igStringObj> value(igStringObj::instantiateFromPool(func_00160E30(database)), igTakeOver);
    for (int i = 0; i < values->_count; i++) {
        UnkDriverDatabaseValue* pair = ((UnkDriverDatabaseValue**)values->_data)[i];
        const char* text = pair->_name->_buffer;
        func_001661C0(registry, section, text == NULL ? D_003F0408 : text, &value, D_00427ED0, 0);
        text = pair->_name->_buffer;
        const char* name = text == NULL ? D_003F0408 : text;
        text = pair->_value->_buffer;
        func_00167100(registry, section, name, text == NULL ? D_003F0408 : text);
    }
}

extern "C" int func_00165E70(igRegistry* registry, const char* name, int create);

/* The registry section a settings block's name selects, made if missing: the name itself, or
   with an override source the value it gives the name (failing to -1 in override mode 1). An
   empty name keeps the current section (-1 in mode 1). */
extern "C" int func_0013E5B0(igDriverDatabase* database, igStringObj* name, igRegistry* registry,
                             int current) {
    if (!name->_length) {
        return database->_overrideMode == 1 ? -1 : current;
    }
    igRef<igStringObj> value(igStringObj::instantiateFromPool(func_00160E30(database)), igTakeOver);
    if (!database->_overrideSource) {
        igStringObj* string = value;
        const char* text = name->_buffer;
        int length = name->_length;
        func_0016AC40(string, text == NULL ? D_003F0408 : text, length);
    } else {
        const char* text = name->_buffer;
        const char* key = text == NULL ? D_003F0408 : text;
        bool found = func_001661C0(database->_overrideSource, database->_overrideSourceSection, key,
                                   &value, text == NULL ? D_003F0408 : text, 0);
        if (!found && database->_overrideMode == 1) {
            return -1;
        }
    }
    const char* text = value->_buffer;
    return func_00165E70(registry, text == NULL ? D_003F0408 : text, 1);
}

extern "C" void func_0013E740(igDriverDatabase* database) {
    char c;
    while (isspace(c = *database->_dbIndex)) {
        if (c == '\n') {
            database->_currentLine++;
        }
        database->_dbIndex++;
    }
}

extern "C" void func_0013E7A0(igDriverDatabase* database, char* text) {
    for (int i = strlen(text) - 1; i >= 0 && isspace(text[i]); i--) {
        text[i] = 0;
    }
}

extern "C" bool func_0013E800(igDriverDatabase* database, igStringObj** string) {
    char buffer[0x1000];
    bool result = false;
    func_0013E740(database);
    if (sscanf(database->_dbIndex, D_00429B10, buffer) == 1) {
        database->_dbIndex += strlen(buffer);
        *string = igStringObj::instantiateFromPool(func_00160E30(database));
        func_0016ACE0(*string, buffer);
        result = true;
    }
    return result;
}

extern "C" bool func_0013E8A0(igDriverDatabase* database, igStringObj** string) {
    char buffer[0x1000];
    bool result = false;
    func_0013E740(database);
    if (sscanf(database->_dbIndex, D_00429B58, buffer) == 1) {
        database->_dbIndex += strlen(buffer);
        func_0013E7A0(database, buffer);
        *string = igStringObj::instantiateFromPool(func_00160E30(database));
        func_0016ACE0(*string, buffer);
        result = true;
    }
    return result;
}

extern "C" bool func_0013E950(igDriverDatabase* database, int* mode) {
    char buffer[0x1000];
    bool result = false;
    func_0013E740(database);
    if (sscanf(database->_dbIndex, D_00429B68, buffer) == 1) {
        database->_dbIndex += strlen(buffer);
        for (int i = 0; i < 3; i++) {
            if (strcmp(buffer, D_00429AB0[i]) == 0) {
                *mode = i;
                result = true;
                break;
            }
        }
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013EA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013ED10);

extern "C" bool func_0013EED0(igDriverDatabase* database, igStringObj** string) {
    func_0013E740(database);
    if (*database->_dbIndex != '(') {
        return false;
    }
    database->_dbIndex++;
    if (!func_0013E800(database, string)) {
        return false;
    }
    func_0013E740(database);
    database->_dbIndex++;
    return true;
}

extern "C" int func_0013EF60(igDriverDatabase* database, int section) {
    switch (section) {
    case 8:
    case 10:
        return 1;
    case 11:
        return 2;
    case 12:
        return 3;
    case 9:
    default:
        return 0;
    }
}

extern "C" char D_00429B78[];
extern "C" bool func_0013F270(void* unused, const char* name, int mode, const char* pattern);
extern "C" bool func_0013F310(void* owner, int a, int op, int b);
extern "C" bool func_0013F360(void* owner, float a, int op, float b);
extern "C" bool func_0013F3E0(void* owner, bool a, int op, bool b);
extern "C" bool func_0016AF50(igStringObj* string, bool* value);

/* Compares a database value with a pattern by type: 0 a name (func_0013F270), 1 ints, 2 floats,
   3 bools (parsed through an igStringObj); false when a value does not parse. */
extern "C" bool func_0013EFD0(igDriverDatabase* database, int type, const char* value, int op, const char* pattern) {
    bool result;
    switch (type) {
    case 1: {
        int a = 0;
        int b = 0;
        if (sscanf(value, D_00429B70, &a) != 1) {
            return false;
        }
        if (sscanf(pattern, D_00429B70, &b) != 1) {
            return false;
        }
        result = func_0013F310(database, a, op, b);
        break;
    }
    case 2: {
        float a = 0.0f;
        float b = 0.0f;
        if (sscanf(value, D_00429B78, &a) != 1) {
            return false;
        }
        if (sscanf(pattern, D_00429B78, &b) != 1) {
            return false;
        }
        result = func_0013F360(database, a, op, b);
        break;
    }
    case 3: {
        bool a = false;
        bool b = false;
        igRef<igStringObj> string(igStringObj::instantiateFromPool(func_00160E30(database)), igTakeOver);
        func_0016ACE0(string, value);
        if (!func_0016AF50(string, &a)) {
            return false;
        }
        func_0016ACE0(string, pattern);
        if (!func_0016AF50(string, &b)) {
            return false;
        }
        result = func_0013F3E0(database, a, op, b);
        break;
    }
    case 0:
    default:
        result = func_0013F270(database, value, op, pattern);
        break;
    }
    return result;
}

extern "C" int strcasecmp(const char* a, const char* b); /* hand: rename8 */
/* Compares a name with a pattern: 0 equal, 1 pattern is a prefix of the name, 2 different. */
extern "C" bool func_0013F270(void* unused, const char* name, int mode, const char* pattern) {
    switch (mode) {
    case 0:
        return strcasecmp(name, pattern) == 0;
    case 1:
        return strncasecmp(name, pattern, strlen(pattern)) == 0;
    case 2:
        return strcasecmp(name, pattern) != 0;
    }
    return 0;
}

extern "C" bool func_0013F310(void* owner, int a, int op, int b) {
    switch (op) {
    case 0:
        return a == b;
    case 1:
        return a >= b;
    case 2:
        return a != b;
    }
    return false;
}

extern "C" bool func_0013F360(void* owner, float a, int op, float b) {
    switch (op) {
    case 0:
        return a == b;
    case 1:
        return a >= b;
    case 2:
        return a != b;
    }
    return false;
}

extern "C" bool func_0013F3E0(void* owner, bool a, int op, bool b) {
    switch (op) {
    case 0:
        return a == b;
    case 1:
        break;
    case 2:
        return a != b;
    }
    return false;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013F490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__24igDriverDatabaseSettingsFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __dt__24igDriverDatabaseSettingsFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__23igDriverDatabaseSectionFi);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __dt__23igDriverDatabaseSectionFv);

void igEnumArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_00470140) {
        igEnumMetaField::registerClass();
    }
    D_00470140->vfuncC8(data, count * num);
}

unsigned short igEnumArrayMetaField::vfunc5C() {
    return _num * 4;
}

extern "C" void func_0013F980(igEnumArrayMetaField* field, int value) {
    int* data;
    int i;

    field->vfunc84(NULL);
    data = (int*)field->_default;
    for (i = 0; i < field->_num; i++) {
        data[i] = value;
    }
}

extern "C" void func_0013F9F0(igMetaField* field, int* value) {
    field->vfunc84(value);
}

extern "C" igResult func_0015BD50(igMetaEnum* metaEnum, const char* name, int* value);
/* Parses an enum value: a number, or else the name of one of the enum's values. Returns the
   count of characters read. */
int igEnumMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    int scanned = sscanf(string, D_004299D0, value, &count);
    if ((scanned == 0 || scanned == -1) && string) {
        int number;
        igResult result = func_0015BD50(_getMetaEnumFunction(), string, &number);
        if (D_0042B270 == result) {
            *(int*)value = number;
            count = strlen(string);
        }
    }
    return count;
}

igStringRef igEnumMetaField::vfuncDC(void* value, int arg) {
    return func_0015BE60(_getMetaEnumFunction(), *(int*)value);
}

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

extern "C" void func_0013FB80() {
    if (D_00470938) {
        igObjectRef::release(D_00470938);
    }
    D_00470938 = NULL;
    D_0046E818 = true;
}

extern "C" igErrorHandler* func_0013FBE0() {
    if (!D_00470938 && igErrorHandler::_Meta && !D_0046E818) {
        D_00470938 = igErrorHandler::instantiateFromPool(NULL);
    }
    return D_00470938;
}

extern "C" void func_0013FC40() {
}

/* Creates the tracker's lock semaphore (enable) or takes it down. */
extern "C" void func_0013FC50(igEventTracker* tracker, int enable) {
    if (enable) {
        if (!tracker->_lock) {
            igRef<igSemaphore> lock(igSemaphore::instantiateFromPool(func_00160E30(tracker)), igTakeOver);
            lock->vfunc54();
            tracker->_lock = lock;
        }
    } else if (tracker->_lock) {
        igRef<igSemaphore> lock = tracker->_lock;
        tracker->_lock = NULL;
        if (lock) {
            lock->vfunc58();
        }
    }
}

extern "C" void func_0013FDF0(igEventTracker* tracker, int capacity) {
    tracker->_capacity = capacity;
}

extern "C" int func_0013FE00(igEventTracker* tracker) {
    return tracker->_count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FE10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0013FF20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc54__14igEventTrackerFv);

void igEventTracker::vfunc58() {
    if (!isFlagSet(2)) {
        _flags |= 2;
        func_0016C540(_groups);
        func_0016C540(_classNames);
        func_0016C540(_sourceFileNames);
        func_0016C540(_annotations);
        func_0016C540(_sourceFileNames);
        func_001376A0(_callStacks);
        if (_callStackTracer->vfunc5C()) {
            func_0014D320(_locations);
        }
        _eventRecords->setCount(0, sizeof(char));
        _eventRecords->setCapacity(0, sizeof(char));
        func_0013FC50(this, 0);
        _flags &= ~2;
    }
}

extern "C" void func_0016C5F0(igStringTable* table);

void igEventTracker::vfunc5C() {
    igSemaphoreLock lock(_lock);
    _count = 0;
    func_0016C5F0(_groups);
    func_0016C5F0(_classNames);
    func_0016C5F0(_sourceFileNames);
    func_0016C5F0(_annotations);
    func_0016C5F0(_sourceFileNames);
    func_00137770(_callStacks);
    _eventRecords->setCount(0, sizeof(char));
    vfuncC0(_hashIndex->_capacity);
}

#ifdef NON_MATCHING
extern "C" const int D_003F0010;
extern "C" int func_0016C8A0(igStringTable* table, const char* string);
extern "C" int func_001451D0(igEventRecord* record, int i);
extern "C" int func_00145200(igEventRecord* record, int i);
extern "C" int func_00145270(igEventRecord* record, int i);
extern "C" const char* func_001452E0(igEventRecord* record, int i);

/* hand: alch421. The encoder's 7-bit groups, written low group first with bit 7 set on every
   byte but the last: unsigned values stop at zero, signed ones (PUT_SIGNED) at 0 or -1 and add a
   byte when the last one's bit 6 does not carry the sign. The decoder is slot 0x64. */
#define PUT_UNSIGNED(v) \
    do { \
        *p = (v) & 0x7F; \
        (v) >>= 7; \
        if (v) { \
            *p |= 0x80; \
        } \
        p++; \
    } while (v)
#define PUT_SIGNED(v) \
    { \
        int end; \
        char sign; \
        if ((v) < 0) { \
            end = -1; \
            sign = 0x40; \
        } else { \
            end = 0; \
            sign = 0; \
        } \
        for (;;) { \
            *p = (v) & 0x7F; \
            (v) >>= 7; \
            if ((v) == end) { \
                if ((*p & 0x40) != sign) { \
                    *p |= 0x80; \
                    p++; \
                    *p = end & 0x7F; \
                } \
                break; \
            } \
            *p |= 0x80; \
            p++; \
        } \
        p++; \
    }

int igEventTracker::vfunc60(igEventRecord* record, int value) {
    unsigned int type = record->_type;
    if (!isEventTypeOn(type)) {
        return -1;
    }
    switch (type) {
    case 13:
        if (!isMarkerTypeOn(record->_x14)) {
            return -1;
        }
        break;
    case 14:
        if (!isNotificationTypeOn(record->_x20)) {
            return -1;
        }
        if (!isNotificationTypeOn(record->_x24)) {
            return -1;
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 15:
        break;
    }
    int offset;
    {
    igSemaphoreLock lock(_lock);
    if (isFlagSet(2)) {
        return -1;
    }
    unsigned int flags = 0;
    int group = -1;
    int className;
    int member = -1;
    int annotation = -1;
    int stack = -1;
    char buf[32];
    char* p = buf;
    _flags |= 2;
    int arg = 0;
    int file = -1;
    unsigned int t = record->_type;
    offset = _eventRecords->_count;
    PUT_UNSIGNED(t);
    const char* s = record->_x2C;
    if (s && *s) {
        group = func_0016C8A0(_groups, s);
    }
    s = record->_name;
    if (s && *s) {
        className = func_0016C8A0(_classNames, s);
    } else {
        className = _eventClassNameOffset;
    }
    s = record->_x34;
    if (s && *s) {
        member = func_0016C8A0(_memberNames, s);
    }
    s = record->_x38;
    if (s && *s) {
        annotation = func_0016C8A0(_annotations, s);
    }
    s = record->_x40;
    if (s && *s) {
        file = func_0016C8A0(_sourceFileNames, s);
    }
    if (value != -1) {
        unsigned int* trace = _callStackTracer->vfunc58(D_003F0010, value + 1);
        stack = _callStacks->vfunc64(trace);
        if (stack != -1) {
            flags |= 0x20;
        }
    }
    if (group != -1) {
        flags |= 2;
    }
    if (className != -1) {
        flags |= 0x40;
    }
    if (member != -1) {
        flags |= 0x80;
    }
    if (annotation != -1) {
        flags |= 4;
    }
    if (_eventTagOffset != -1) {
        flags |= 0x100;
    }
    if (file != -1) {
        flags |= 8;
    }
    if (record->_x44) {
        flags |= 0x10;
    }
    if (stack != -1) {
        flags |= 0x20;
    }
    if (record->_argTypes) {
        flags |= 0x8000;
    }
    switch (record->_type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12: {
        flags |= 1;
        if (isFlagSet(5) && record->_type == 3) {
            int found = vfunc74((int)record->_memory);
            if (found != -1) {
                int kind;
                if (vfunc68(found, &kind) == D_0042B270 && kind == 3) {
                    annotation = func_0016C8A0(_annotations, "Double-deletion");
                    flags |= 4;
                }
            }
        }
        p++;
        PUT_UNSIGNED(flags);
        unsigned int address = (unsigned int)record->_memory;
        *p++ = address;
        *p++ = address >> 8;
        *p++ = address >> 16;
        *p++ = address >> 24;
        int size;
        if ((size = record->_size) == 0 && (record->_type == 3 || record->_type == 8)) {
            int found = vfunc74((int)record->_memory);
            if (found != -1) {
                vfunc70(found, &size);
            }
        }
        int sized = size;
        PUT_SIGNED(sized);
        int alignment = record->_x10;
        PUT_SIGNED(alignment);
        vfuncBC((int)record->_memory, offset);
        break;
    }
    case 13: {
        int text = -1;
        if (record->_x14) {
            flags |= 0x200;
        }
        if (record->_x18) {
            flags |= 0x400;
        }
        s = record->_x1C;
        if (s && *s) {
            text = func_0016C8A0(_annotations, s);
            if (text != -1) {
                flags |= 0x800;
            }
        }
        p++;
        PUT_UNSIGNED(flags);
        unsigned int marker = record->_x14;
        if (marker) {
            PUT_UNSIGNED(marker);
        }
        int x18 = record->_x18;
        if (x18) {
            PUT_SIGNED(x18);
        }
        if (text != -1) {
            PUT_SIGNED(text);
        }
        break;
    }
    case 14: {
        int text = -1;
        if (record->_x20) {
            flags |= 0x1000;
        }
        if (record->_x24) {
            flags |= 0x2000;
        }
        s = record->_x28;
        if (s && *s) {
            text = func_0016C8A0(_annotations, s);
            if (text != -1) {
                flags |= 0x4000;
            }
        }
        p++;
        PUT_UNSIGNED(flags);
        unsigned int code = record->_x20;
        if (code) {
            PUT_UNSIGNED(code);
        }
        int x24 = record->_x24;
        if (x24) {
            PUT_SIGNED(x24);
        }
        if (text != -1) {
            PUT_SIGNED(text);
        }
        break;
    }
    case 15:
        p++;
        PUT_UNSIGNED(flags);
        break;
    default:
        p++;
        PUT_UNSIGNED(flags);
        break;
    }
    int count = _count;
    PUT_SIGNED(count);
    if (group != -1) {
        PUT_SIGNED(group);
    }
    if (className != -1) {
        PUT_SIGNED(className);
    }
    if (member != -1) {
        PUT_SIGNED(member);
    }
    if (annotation != -1) {
        PUT_SIGNED(annotation);
    }
    int tag = _eventTagOffset;
    if (tag != -1) {
        PUT_SIGNED(tag);
    }
    if (file != -1) {
        PUT_SIGNED(file);
    }
    unsigned int line = record->_x44;
    if (line) {
        PUT_UNSIGNED(line);
    }
    if (stack != -1) {
        PUT_SIGNED(stack);
    }
    unsigned int argTypes = record->_argTypes;
    if (argTypes) {
        PUT_UNSIGNED(argTypes);
        int argType;
        do {
            argType = func_001451D0(record, arg);
            switch (argType) {
            case 0:
                break;
            case 1: {
                int n = func_00145200(record, arg);
                PUT_SIGNED(n);
                break;
            }
            case 2: {
                unsigned int u = func_00145270(record, arg);
                PUT_UNSIGNED(u);
                break;
            }
            case 3: {
                const char* string = func_001452E0(record, arg);
                if (string && *string) {
                    int index = func_0016C8A0(_annotations, string);
                    if (index != -1) {
                        PUT_SIGNED(index);
                    }
                }
                break;
            }
            }
            arg++;
        } while (argType != 0);
    }
    int length = p - buf;
    buf[1] = (char)length - 2;
    if (_eventRecords->_capacity < length + _eventRecords->getCount()) {
        _eventRecords->setCapacity(_eventRecords->_capacity * 2, sizeof(char));
    }
    func_0013A5F0(_eventRecords, length, buf, sizeof(char));
    _count++;
    _flags &= ~2;
    }
    if (isDetachingAllocations() && (record->_type == 1 || record->_type == 6)) {
        igEventRecord copy(*record);
        if (record->_type == 1) {
            copy._type = 2;
        } else {
            copy._type = 7;
        }
        vfunc60(&copy, value + 1);
    }
    return offset;
}
#undef PUT_UNSIGNED
#undef PUT_SIGNED
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc60__14igEventTrackerFP13igEventRecordi);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc64__14igEventTrackerFiP13igEventRecord);

igResult igEventTracker::vfunc68(int offset, int* value) {
    const signed char* p = (const signed char*)_eventRecords->_data + offset;
    int result;
    int shift = 0;
    result = 0;
    for (;;) {
        signed char c = *p;
        result |= (c & 0x7F) << shift;
        p++;
        if ((c & 0x80) == 0) {
            break;
        }
        shift += 7;
    }
    *value = result;
    if (*value >= 32) {
        return D_0042B278;
    }
    return D_0042B270;
}

igResult igEventTracker::vfunc6C(int offset, int* value) {
    const signed char* p = (const signed char*)_eventRecords->_data + offset;
    int type;
    int flags;
    int shift = 0;
    type = 0;
    for (;;) {
        signed char c = *p;
        type |= (c & 0x7F) << shift;
        p++;
        if ((c & 0x80) == 0) {
            break;
        }
        shift += 7;
    }
    if (type >= 32) {
        return D_0042B278;
    }
    signed char length = *p;
    const signed char* q = p + 1;
    if (length > D_003F0008) {
        return D_0042B278;
    }
    flags = 0;
    shift = 0;
    for (;;) {
        signed char c = *q;
        flags |= (c & 0x7F) << shift;
        q++;
        if ((c & 0x80) == 0) {
            break;
        }
        shift += 7;
    }
    if (flags & 1) {
        const unsigned char* bytes = (const unsigned char*)q;
        *value = (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | bytes[0];
    } else {
        return D_0042B278;
    }
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc70__14igEventTrackerFiPi);

void igEventTracker::vfunc78(int first, int last, int* count, int* typeCounts, int* otherCount, unsigned int* allocated, unsigned int* freed, unsigned int* current, unsigned int* peak, unsigned int* largest, unsigned int* mark1Current, int mark1, int mark1Hit, unsigned int* mark2Current, int mark2, int mark2Hit) {
    int i = 0;
    int offset = 0;
    int type;
    igEventRecord record;
    int hit1 = -1;
    int hit2 = -1;
    int buckets = _hashIndex->_count;
    if (last == -1) {
        last = _count - 1;
    }
    *count = 0;
    if (typeCounts) {
        memset(typeCounts, 0, 0x80);
    }
    *otherCount = 0;
    *allocated = 0;
    *freed = 0;
    *current = 0;
    *peak = 0;
    *largest = 0;
    *mark1Current = 0;
    *mark2Current = 0;
    for (; i < first; i++) {
        offset = vfunc80(offset);
    }
    do {
        if (vfunc64(offset, &record) != D_0042B270) {
            break;
        }
        type = record._type;
        (*count)++;
        if (typeCounts && type >= 0 && type < 32) {
            typeCounts[type]++;
        }
        switch (type) {
        case 1:
            *allocated += record._size;
            *current = *allocated - *freed;
            if (*peak < *current) {
                *peak = *current;
            }
            if (*largest < record._size) {
                *largest = record._size;
            }
            break;
        case 3:
            *freed += record._size;
            *current = *allocated - *freed;
            break;
        case 13:
            if (mark1 == record._x14) {
                if (++hit1 == mark1Hit || mark1Hit == -1) {
                    *mark1Current = *current;
                }
            }
            if (mark2 == record._x14) {
                if (++hit2 == mark2Hit || mark2Hit == -1) {
                    *mark2Current = *current;
                }
            }
            break;
        case 0:
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 14:
        case 15:
            break;
        }
        offset = vfunc80(offset);
        i++;
    } while (i < last && offset != -1);
    for (offset = 0; offset < buckets; offset++) {
        int at = ((int*)_hashIndex->_data)[offset];
        if (at == -1) {
            continue;
        }
        if (vfunc64(at, &record) == D_0042B278) {
            continue;
        }
        if (record._x04 < first || record._x04 > last) {
            continue;
        }
        type = record._type;
        if (record.getType() != 3 && type != 8 && type != 2 && type != 7) {
            (*otherCount)++;
        }
    }
}

void igEventTracker::vfunc7C(int first, int last, const char* name, int* count6, int* count8, int* size6, int* size8) {
    int i = 0;
    int offset = 0;
    igEventRecord record;
    if (last == -1) {
        last = _count - 1;
    }
    *count6 = 0;
    *count8 = 0;
    *size6 = 0;
    *size8 = 0;
    for (; i < first; i++) {
        offset = vfunc80(offset);
    }
    do {
        if (vfunc64(offset, &record) != D_0042B270) {
            break;
        }
        if (record._name && *record._name && !strcmp(record._name, name)) {
            switch (record._type) {
            case 6:
                (*count6)++;
                *size6 += record.getSize();
                break;
            case 8:
                (*count8)++;
                *size8 += record.getSize();
                break;
            }
        }
        offset = vfunc80(offset);
        i++;
    } while (i < last && offset != -1);
}

int igEventTracker::vfunc74(int value) {
    int bucket = vfuncB8(value);
    int offset;
    int count;
    int i = 0;
    count = _hashIndex->_count;
    do {
        offset = ((int*)_hashIndex->_data)[bucket];
        if (offset == -1) {
            return -1;
        }
        int found;
        vfunc6C(offset, &found);
        if (found == value) {
            return offset;
        }
        if (++bucket >= count) {
            bucket = 0;
        }
    } while (++i < count);
    return -1;
}

int igEventTracker::vfunc80(int index) {
    igCharListNoClean* records = _eventRecords;
    int count = records->_count;
    if (count < index) {
        return -1;
    }
    const signed char* p = (const signed char*)records->_data + index;
    if ((unsigned int)*p++ >= 0x20) {
        return -1;
    }
    signed char length = *p;
    if (length > D_003F0008) {
        return -1;
    }
    index += length + 2;
    if (index >= count) {
        index = -1;
    }
    return index;
}

int igEventTracker::vfunc84() {
    igSemaphoreLock lock(_lock);
    int i;
    int count = _hashIndex->_count;
    igEventRecord record;
    int live = 0;
    for (i = 0; i < count; i++) {
        int offset = ((int*)_hashIndex->_data)[i];
        if (offset != -1 && vfunc64(offset, &record) != D_0042B278) {
            int type = record.getType();
            if (record._type != 3 && type != 8 && type != 2 && type != 7) {
                live++;
            }
        }
    }
    return live;
}

int igEventTracker::vfunc88(int* index) {
    igSemaphoreLock lock(_lock);
    int offset;
    int count = _hashIndex->_count;
    igEventRecord record;
    for (; *index < count; (*index)++) {
        offset = ((int*)_hashIndex->_data)[*index];
        if (offset != -1 && vfunc64(offset, &record) != D_0042B278) {
            int type = record.getType();
            if (record._type != 3 && type != 8 && type != 2 && type != 7) {
                (*index)++;
                return offset;
            }
        }
    }
    return -1;
}

extern "C" char D_00429D10[];

void igEventTracker::vfunc8C(const char* name) {
    igSemaphoreLock lock(_lock);
    int i;
    int count = _hashIndex->_count;
    igEventRecord record;
    if (!_callStackTracer->vfunc5C()) {
        return;
    }
    for (i = 0; i < count; i++) {
        int offset = ((int*)_hashIndex->_data)[i];
        if (offset != -1 && vfunc64(offset, &record) != D_0042B278 && record._type != 3) {
            if (!record._callStack) {
                continue;
            }
            for (; *record._callStack; record._callStack++) {
                char symbol[0x100];
                int line;
                int x;
                vfunc98(*record._callStack, symbol, 0xFF, &line, NULL, 0, &x);
                if (!strcmp(symbol, D_00429D10)) {
                    break;
                }
                if (strstr(symbol, name)) {
                    record._type = 3;
                    record._x40 = 0;
                    record._x44 = 0;
                    vfunc60(&record, -1);
                }
            }
        }
    }
}

unsigned int igEventTracker::vfuncB8(unsigned int hash) {
    if (_hashIndex->_count) {
        return hash % _hashIndex->_count;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncBC__14igEventTrackerFii);

void igEventTracker::vfuncC0(int size) {
    func_0013FDF0(this, size);
    _hashIndex->setCapacity(size, 4);
    _hashIndex->setCount(size, 4);
    igIntListNoClean* hash = _hashIndex;
    int count = hash->_count;
    int* data = (int*)hash->_data;
    for (int i = 0; i < count; i++) {
        data[i] = D_003F0280;
    }
    char* start = (char*)_eventRecords->_data;
    char* end = start + _eventRecords->_count;
    char* p = start;
    while (p < end) {
        int length = (signed char)p[1];
        int offset = p - start;
        p += 2;
        int value;
        if (vfunc6C(offset, &value) == D_0042B270) {
            vfuncBC(value, offset);
        }
        p += length;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc90__14igEventTrackerFP13igEventRecordPci);

extern "C" const char* func_00144400(igEventTracker* tracker, int type) {
    if (type >= 0 && type < 32) {
        int offset = tracker->_eventFormatOffsets[type];
        if (offset != -1) {
            return func_0016C770(tracker->_names, offset);
        }
    }
    return 0;
}

extern "C" const char* func_00144450(igEventTracker* tracker, int type) {
    if (type >= 0 && type < 32) {
        int offset = tracker->_eventTypeNameOffsets[type];
        if (offset != -1) {
            return func_0016C770(tracker->_names, offset);
        }
    }
    return 0;
}

extern "C" const char* func_001444A0(igEventTracker* tracker, int type) {
    if (type >= 0 && type < 32) {
        int offset = tracker->_markerTypeNameOffsets[type];
        if (offset != -1) {
            return func_0016C770(tracker->_names, offset);
        }
    }
    return 0;
}

extern "C" const char* func_001444F0(igEventTracker* tracker, int type) {
    if (type >= 0 && type < 16) {
        int offset = tracker->_notificationTypeNameOffsets[type];
        if (offset != -1) {
            return func_0016C770(tracker->_names, offset);
        }
    }
    return 0;
}

extern "C" const char* func_00144540(igEventTracker* tracker, int code) {
    if (code >= 0 && code < 64) {
        int offset = tracker->_notificationCodeNameOffsets[code];
        if (offset != -1) {
            return func_0016C770(tracker->_names, offset);
        }
    }
    return 0;
}

igResult igEventTracker::vfunc94(unsigned int key, char* name, char* buffer, int size) {
    char symbol[0x100];
    char file[0x100];
    int line;
    int x;
    igResult result = vfunc98(key, symbol, 0xFF, &line, file, 0xFF, &x);
    _callStackTracer->vfunc68(key, symbol, line, file, x, name, buffer, size);
    return result;
}

extern "C" bool func_0014D3E0(igLocationTable* table);
extern "C" int D_00470940;
extern "C" int D_00470948;
extern "C" int D_00470950;

/* Looks key up in _locations; on a miss asks _callStackTracer (when its slot 0x5C allows) and adds
   the answer to _locations. Counts lookups (D_00470940), tracer lookups (D_00470948) and the rest
   (D_00470950). */
igResult igEventTracker::vfunc98(unsigned int key, char* symbol, int symbolSize, int* line, char* file, int fileSize, int* x) {
    igResult result;
    if (func_0014D3E0(_locations)) {
        result = _locations->vfunc64(key, symbol, symbolSize, line, file, fileSize, x);
        if (result == D_0042B278 && _callStackTracer->vfunc5C()) {
            result = _callStackTracer->vfunc64(key, symbol, symbolSize, line, file, fileSize, x);
            _locations->vfunc6C(key, symbol, *line, file, *x);
            D_00470948++;
        } else {
            D_00470950++;
        }
    } else {
        result = _callStackTracer->vfunc64(key, symbol, symbolSize, line, file, fileSize, x);
        D_00470948++;
    }
    D_00470940++;
    return result;
}

void igEventTracker::vfunc9C(int offset) {
    igEventRecord record;
    if (vfunc64(offset, &record) != D_0042B270) {
        return;
    }
    vfunc90(&record, _formatBuffer, 0x2003);
    igSemaphoreLock lock(_lock);
    int length = strlen(_formatBuffer);
    for (int i = 0; i < length; i += 0x80) {
        char saved;
        char* end = _formatBuffer + i + 0x80;
        saved = *end;
        *end = 0;
        func_00164010(_formatBuffer + i);
        func_00164260();
        *end = saved;
    }
}

void igEventTracker::vfuncA0() {
    int i;
    for (i = 0; i != -1; i = vfunc80(i)) {
        vfunc9C(i);
    }
}

void igEventTracker::vfuncA4() {
    int i;
    int count = _hashIndex->_count;
    igEventRecord record;
    for (i = 0; i < count; i++) {
        int offset = ((int*)_hashIndex->_data)[i];
        if (offset != -1 && vfunc64(offset, &record) != D_0042B278) {
            int type = record.getType();
            if (record._type != 3 && type != 8 && type != 2 && type != 7) {
                vfunc9C(offset);
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncA8__14igEventTrackerFPCc);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncAC__14igEventTrackerFv);

void igEventTracker::vfuncB0() {
    _callStackTracer->vfunc6C();
}

void igEventTracker::vfuncB4() {
    _callStackTracer->vfunc70();
}

extern "C" const char* D_003F0040[32];
extern "C" const char* D_003F00C0[32];
extern "C" const char* D_003F0140[16];
extern "C" const char* D_003F0180[64];
extern "C" void func_0016C4C0(igStringTable* table, int capacity);
extern "C" void func_0016C4D0(igStringTable* table, int capacity);
extern "C" void func_0016C4E0(igStringTable* table);
extern "C" int func_0016C8A0(igStringTable* table, const char* string);

/* Clears the tag and class name, takes the filter flags from the ark core, resets the name table
   and stores the offsets of the event, marker, notification type and notification code names. */
void igEventTracker::vfunc30(bool reset) {
    int i;
    _eventTag[0] = 0;
    _eventTag[255] = 0;
    _eventClassName[0] = 0;
    _eventClassName[255] = 0;
    if (D_00470908) {
        _eventTypeFilterFlags = D_00470908->_unknown7C;
        _markerTypeFilterFlags = D_00470908->_unknown80;
        _notificationTypeFilterFlags = D_00470908->_unknown84;
        _notificationCodeFilterFlags = D_00470908->_unknown88;
    }
    func_0016C4C0(_names, 0x1000);
    func_0016C4D0(_names, 0x100);
    func_0016C4E0(_names);
    memset(_eventFormatOffsets, 0xFF, sizeof(_eventFormatOffsets));
    memset(_eventTypeNameOffsets, 0xFF, sizeof(_eventTypeNameOffsets));
    memset(_markerTypeNameOffsets, 0xFF, sizeof(_markerTypeNameOffsets));
    memset(_notificationTypeNameOffsets, 0xFF, sizeof(_notificationTypeNameOffsets));
    memset(_notificationCodeNameOffsets, 0xFF, sizeof(_notificationCodeNameOffsets));
    for (i = 0; i < 32; i++) {
        _eventTypeNameOffsets[i] = func_0016C8A0(_names, D_003F0040[i]);
    }
    for (i = 0; i < 32; i++) {
        _markerTypeNameOffsets[i] = func_0016C8A0(_names, D_003F00C0[i]);
    }
    for (i = 0; i < 16; i++) {
        _notificationTypeNameOffsets[i] = func_0016C8A0(_names, D_003F0140[i]);
    }
    for (i = 0; i < 64; i++) {
        _notificationCodeNameOffsets[i] = func_0016C8A0(_names, D_003F0180[i]);
    }
}

igEventRecord::igEventRecord() {
    func_00145170(this);
}

igEventRecord::igEventRecord(const igEventRecord& other) {
    memcpy(this, &other, sizeof(igEventRecord));
}

igEventRecord::igEventRecord(int type, void* memory, int size, int alignment, const char* x2C,
                             const char* name, const char* x34, const char* x38, const char* x40,
                             int x44) {
    func_00145170(this);
    _type = type;
    _memory = memory;
    _size = size;
    _x10 = alignment;
    _x2C = x2C;
    _name = name;
    _x34 = x34;
    _x38 = x38;
    _x40 = x40;
    _x44 = x44;
}

igEventRecord::igEventRecord(int markerId, int x18, const char* x1C, const char* x2C,
                             const char* name, const char* x34, const char* x38, const char* x40,
                             int x44) {
    func_00145170(this);
    _type = 13;
    _x14 = markerId;
    _x18 = x18;
    _x1C = x1C;
    _x2C = x2C;
    _name = name;
    _x34 = x34;
    _x38 = x38;
    _x40 = x40;
    _x44 = x44;
}

igEventRecord::~igEventRecord() {
}

extern "C" void func_00145170(void* block) {
    memset(block, 0, 0x90);
}

extern "C" int func_00145180(igEventRecord* record) {
    for (int i = 0; i < 16; i++) {
        if ((record->_argTypes & (3 << (i * 2))) == 0) {
            return i;
        }
    }
    return 0;
}

extern "C" int func_001451D0(igEventRecord* record, int i) {
    if (i < 16) {
        return (record->_argTypes >> (i * 2)) & 3;
    }
    return 0;
}

extern "C" int func_00145200(igEventRecord* record, int i) {
    if (i < 16) {
        return record->_args[i]._int;
    }
    return -1;
}

extern "C" void func_00145220(igEventRecord* record, int i, int value) {
    if (i < 16) {
        record->_argTypes = (1 << (i * 2)) | (record->_argTypes & ~(3 << (i * 2)));
        record->_args[i]._int = value;
    }
}

extern "C" int func_00145270(igEventRecord* record, int i) {
    if (i < 16) {
        return record->_args[i]._int;
    }
    return -1;
}

extern "C" void func_00145290(igEventRecord* record, int i, int value) {
    if (i < 16) {
        record->_argTypes = (2 << (i * 2)) | (record->_argTypes & ~(3 << (i * 2)));
        record->_args[i]._int = value;
    }
}

extern "C" const char* func_001452E0(igEventRecord* record, int i) {
    if (i < 16) {
        return record->_args[i]._string;
    }
    return NULL;
}

extern "C" void func_00145300(igEventRecord* record, int i, const char* value) {
    if (i < 16) {
        record->_argTypes = (3 << (i * 2)) | (record->_argTypes & ~(3 << (i * 2)));
        record->_args[i]._string = value;
    }
}

extern "C" void func_00145340(igEventRecord* record, int i, int* out) {
    if (out && i < 16) {
        out[0] = func_00145270(record, i);
        out[1] = func_00145270(record, i + 1);
        out[2] = func_00145270(record, i + 2);
    }
}

void igExternalDirEntry::vfunc6C(igIGBFile* file) {
    _externalFilePath = file->_basePath;
    vfunc9C(file->_userLoadFunction);
    if (!_ref) {
        IG_REPORT_FAILURE(D_0046E81C, D_00429E30, _entryName._string, _externalFilePath._string);
    }
    func_0013B360(file, _index, (igObject*)_ref);
}

extern "C" void func_001454D0(igExternalDirEntry* entry, const char* name) {
    entry->_directoryName = name;
}

void igExternalDirEntry::vfunc54(void* arg) {
    igObject* object = (igObject*)arg;
    if (object) {
        igRef<igObject>::addRef(object);
    }
    if (_ref) {
        igRef<igObject>::release((igObject*)_ref);
    }
    _ref = object;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncA0__18igExternalDirEntryFPv);

extern "C" igRef<igDirectory> func_00168110(igResource* resource, const char* name);
extern "C" void func_001681C0(igResource* resource, igDirectory* directory);
/* Resolves the entry through the directory named _directoryName (made, named and added to the
   ark core's resource when it has none): the directory's vfunc5C, else vfuncA0, else the user
   load function. When resolved, a copy of the entry (an object reference to the same object)
   is appended to the directory; returns whether it was resolved. */
bool igExternalDirEntry::vfunc9C(void* userLoadFunction) {
    igMemoryPool* pool;
    igResource* resource = (igResource*)D_00470908->_unknown40;
    igRef<igDirectory> directory = func_00168110(resource, _directoryName._string);
    if (!directory) {
        pool = func_00160E30(this);
        directory.instantiate(pool);
        func_0013C450(directory, _directoryName._string);
        func_001681C0(resource, directory);
    }
    directory->vfunc5C(this);
    if (!_ref) {
        vfuncA0(userLoadFunction);
    }
    if (!_ref && userLoadFunction) {
        ((void (*)(igExternalDirEntry*))userLoadFunction)(this);
    }
    if (_ref) {
        igRef<igExternalDirEntry> entry = (igExternalDirEntry*)func_00160A90(this, 1);
        igRef<igObject>::release(entry);
        func_0015EC00(entry, _entryName._string);
        entry->_refType = kObjectRef;
        entry->vfunc54(_ref);
        entry->_index = directory->_count;
        func_00161B00(directory, entry);
        return true;
    }
    return false;
}

void igExternalDirEntry::vfunc28() {
    igDirEntry::vfunc28();
    _resolveMethod = kGlobal;
    _refType = kObjectRef;
}

void igExternalDirEntry::vfunc2C() {
    vfunc54(NULL);
    igObject::vfunc2C();
}

/* Takes the object from the file's external directory and records it at the entry's index. */
void igExternalIndexedEntry::vfunc70(igIGBFile* file) {
    vfunc54(func_0013B320(((igDirectory**)file->_externalDirectoryList->_data)[_directoryIndex], _entryIndex));
    func_0013B360(file, _index, (igObject*)_ref);
}

void igExternalInfoEntry::vfunc6C(igIGBFile* file) {
    igInfo* info = (igInfo*)func_0013B920(((igDirectory**)file->_externalDirectoryList->_data)[_directoryIndex], _infoName._string);
    if (info) {
        func_0013B360(file, _index, info->vfunc58(_key._string));
    } else {
        func_0013B360(file, _index, NULL);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00145DC0);

extern "C" void func_00145E90(igFile* file, const char* name) {
    file->_fileName = name;
}

void igFile::vfunc98(char c) {
    char ch;
    do {
        ch = vfunc7C();
    } while (c != ch && ch != -1);
}

extern "C" void func_00145F90(igFile* file, igFile::OpenMode mode) {
    file->_openMode = mode;
}

extern "C" bool func_00145FA0(const char* path) {
    if (path == NULL) {
        return false;
    }
    if (path[0] == '/' || path[0] == '\\') {
        return true;
    }
    return strchr(path, ':') != NULL;
}

extern "C" bool func_00146000(const char* path) {
    if (path == NULL) {
        return false;
    }
    if (strchr(path, '/') == NULL && strchr(path, '\\') == NULL) {
        return false;
    }
    return true;
}

extern "C" igStringRef** func_00145DC0();
extern "C" void func_00146060(const char* path) {
    if (path == NULL) {
        igStringRef* ref = *func_00145DC0();
        if (ref) {
            ref->~igStringRef();
            func_0014F610(ref);
        }
    } else {
        **func_00145DC0() = path;
    }
}

int igFile::vfunc68(void* buffer, int count, int (*callback)(int, int), int arg) {
    return callback(vfunc64(buffer, 1, count), arg);
}

extern "C" bool func_001661C0(igRegistry* registry, int section, const char* name,
                              igRef<igStringObj>* value, const char* defaultValue, int a);
extern "C" const char* D_003F0288; /* the default search path */
extern const char D_00429E98[]; /* "searchFilePath" */
/* Sets the file search path from the registry's "searchFilePath" (section 2). */
extern "C" void func_001461B0() {
    const char* defaultPath = D_003F0288;
    igRegistry* registry = D_00470908->_registry;
    if (registry) {
        igRef<igStringObj> value(igStringObj::instantiateFromPool(NULL), igTakeReference());
        func_001661C0(registry, 2, D_00429E98, &value, defaultPath, 0);
        const char* path = value->_buffer;
        if (!path) {
            path = D_003F0408;
        }
        func_00146060(path);
    }
}

extern "C" igStringRef** func_00145DC0();
extern "C" const char* func_00146270() {
    return (*func_00145DC0())->_string;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001462A0);

const char* igMediaFile::vfunc9C(const char* name) {
    _completeFilename = name;
    return name;
}

unsigned short igFloatArrayMetaField::vfunc5C() {
    return _num * 4;
}

void igFloatArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046FF28) {
        igFloatMetaField::registerClass();
    }
    D_0046FF28->vfuncC8(data, count * num);
}

int igFloatMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_00429EA8, value, &count);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__16igFloatMetaFieldFPvi);

unsigned short igFloatMetaField::vfunc5C() {
    return 4;
}

extern "C" void func_001465F0(igMetaField* field, float value) {
    field->vfunc84(&value);
}

int igFloatMetaField::vfunc64() {
    return 16;
}

extern "C" void func_0016B0C0(igStringObj* string, const char* format, ...);
extern const char D_00429EB8[]; /* "%s/%s" */
/* Returns a new string holding _folderName and name joined with '/'. */
igRef<igStringObj> igFolder::vfunc54(const char* name) {
    igRef<igStringObj> path(igStringObj::instantiateFromPool(func_00160E30(this)), igTakeOver);
    func_0016B0C0(path, D_00429EB8, _folderName._string, name);
    return path;
}

extern "C" int func_001466F0(igIGBFile* file, int* header) {
    int value = header[1];
    if (file->_endianSwap) {
        if (!D_0046FCC8) {
            igIntMetaField::registerClass();
        }
        D_0046FCC8->vfuncC8(&value, 1);
    }
    return value;
}

extern "C" igResult func_00146750(igIGBFile* file, const char* name, igFile::OpenMode mode) {
    if (name == NULL && file->_file == NULL) {
        return D_0042B278;
    }
    if (name == NULL && file->_file != NULL) {
        return file->_file->vfunc54(mode);
    }
    if (file->_file == NULL && name != NULL) {
        file->_file = igRef<igFile>(igFile::instantiateFromPool(file->_temporaryMemoryPool), igTakeOver);
        if (file->_file == NULL) {
            return D_0042B278;
        }
        func_00145E90(file->_file, name);
        return file->_file->vfunc54(mode);
    }
    file->_file->vfunc58();
    file->_file = igRef<igFile>(igFile::instantiateFromPool(file->_temporaryMemoryPool), igTakeOver);
    func_00145E90(file->_file, name);
    return file->_file->vfunc54(mode);
}

extern "C" void func_001469A0(igIGBFile* file) {
    if (file->_file) {
        file->_file->vfunc58();
        file->_file = NULL;
    }
}

extern "C" void func_00146A20(igIGBFile* file) {
    if (file->_name._string == NULL || strcmp(file->_name._string, D_00427ED0) == 0) {
        char* path = file->_file->_fileName._string;
        int i = strlen(path) - 1;
        while (i > 0 && path[i - 1] != '/' && path[i - 1] != '\\') {
            i--;
        }
        file->_name = path + i;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146B20);

extern "C" int func_00161F10(igObjectList* list, igObject* object);

/* Builds the file's meta-object list: igDirEntry's meta first, then every meta derived from it. */
extern "C" igResult func_00146C40(igIGBFile* file) {
    igMetaObject* meta;
    unsigned int count;
    unsigned int i;
    file->_metaObjectListInFile = igRef<igMetaObjectList>(igMetaObjectList::instantiateFromPool(file->_temporaryMemoryPool), igTakeOver);
    func_0015E3E0(file->_metaObjectListInFile, igDirEntry::_Meta);
    meta = igDirEntry::_Meta;
    count = func_0015DFD0(meta);
    for (i = 0; i < count; i++) {
        igMetaObject* derived = func_0015DF00(meta, i);
        func_00161F10(file->_metaObjectListInFile, derived);
    }
    return D_0042B270;
}

extern "C" igResult func_00146D80(igIGBFile* file) {
    int i;
    for (i = 0; i < file->_count; i++) {
        ((igDirEntry**)file->_data)[i]->_index = i;
        ((igDirEntry**)file->_data)[i]->vfunc88(file);
    }
    return D_0042B270;
}

extern "C" igResult func_00146E10(igIGBFile* file) {
    int i;
    file->_objectCount = 0;
    file->_memoryRefCount = 0;
    file->_objectBufferSize = 0;
    file->_memoryRefBufferSize = 0;
    for (i = 0; i < file->_count; i++) {
        ((igDirEntry**)file->_data)[i]->vfunc8C(file);
    }
    return D_0042B270;
}

#ifdef NON_MATCHING
extern "C" int D_003F0290; /* the fill of func_00146EA0's persistent-field counts */
extern "C" int D_003F0298; /* the fill of func_00146EA0's field counts */
/* Builds the IGB file's meta-object buffer: a 24-byte record per meta object in the file
   (aligned name length, major and minor version, persistent field count, parent index, first
   field index), then each name followed by its persistent fields' (type, internal index, size). */
extern "C" igResult func_00146EA0(igIGBFile* file) {
    int k;
    int* record;
    int first;
    char* names;
    int i;
    file->_metaObjectCount = file->_metaObjectListInFile->_count;
    file->_metaObjectBufferSize = file->_metaObjectCount * 24;
    igRef<igIntList> persistentCounts(igIntList::instantiateFromPool(file->_temporaryMemoryPool), igTakeOver);
    persistentCounts->setCount(file->_metaObjectCount, 4);
    int count = persistentCounts->_count;
    int* data = (int*)persistentCounts->_data;
    for (int j = 0; j < count; j++) {
        data[j] = D_003F0290;
    }
    igRef<igIntList> fieldCounts(igIntList::instantiateFromPool(file->_temporaryMemoryPool), igTakeOver);
    fieldCounts->setCount(file->_metaObjectCount, 4);
    count = fieldCounts->_count;
    data = (int*)fieldCounts->_data;
    for (int j = 0; j < count; j++) {
        data[j] = D_003F0298;
    }
    first = func_0015E070(igObject::_Meta);
    for (i = 0; i < file->_metaObjectCount; i++) {
        igMetaObject* meta = ((igMetaObject**)file->_metaObjectListInFile->_data)[i];
        __internalObjectList* fields = meta->_metaFields;
        int fieldCount = fields->_count;
        for (int j = first; j < fieldCount; j++) {
            igMetaField* field = (igMetaField*)fields->_data[j];
            if (!field->_isRunTime) {
                if (field->_persistent) {
                    file->_metaObjectBufferSize += 6;
                    ((int*)persistentCounts->_data)[i]++;
                }
                ((int*)fieldCounts->_data)[i]++;
            }
        }
        file->_metaObjectBufferSize += strlen(meta->_name._string) + 1;
        file->_metaObjectBufferSize = (file->_metaObjectBufferSize + 1) & ~1;
    }
    file->_metaObjectBuffer = (char*)file->_temporaryMemoryPool->alloc(file->_metaObjectBufferSize, 16);
    record = (int*)file->_metaObjectBuffer;
    for (i = 0; i < file->_metaObjectCount; i++) {
        igMetaObject* meta = ((igMetaObject**)file->_metaObjectListInFile->_data)[i];
        int length = strlen(meta->_name._string) + 1;
        record[0] = (length + 1) & ~1;
        record[1] = meta->_majorVersion;
        record[2] = meta->_minorVersion;
        record[3] = ((int*)persistentCounts->_data)[i];
        record[4] = file->_metaObjectListInFile->find(meta->_parent);
        record[5] = first + ((int*)fieldCounts->_data)[i];
        record += 6;
    }
    names = file->_metaObjectBuffer + file->_metaObjectCount * 24;
    if (!D_0046F5C8) {
        igShortMetaField::registerClass();
    }
    igMetaField* shortField = D_0046F5C8;
    for (k = 0; k < file->_metaObjectCount; k++) {
        igMetaObject* meta = ((igMetaObject**)file->_metaObjectListInFile->_data)[k];
        strcpy(names, meta->_name._string);
        __internalObjectList* fields = meta->_metaFields;
        names += ((int*)file->_metaObjectBuffer)[k * 6];
        short* out = (short*)names;
        int fieldCount = fields->_count;
        for (int j = first; j < fieldCount; j++) {
            igMetaField* field = (igMetaField*)fields->_data[j];
            if (field->_persistent && !field->_isRunTime) {
                out[0] = field->_typeIndex;
                out[1] = field->_internalIndex;
                out[2] = field->_size;
                out += 3;
            }
        }
        if (file->_endianSwap) {
            shortField->vfuncC8(names, ((int*)persistentCounts->_data)[k] * 3);
        }
        names = (char*)out;
    }
    if (file->_endianSwap) {
        file->imf->vfuncC8(file->_metaObjectBuffer, file->_metaObjectCount * 6);
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00146EA0);
#endif

/* Builds the IGB file's meta-field buffer from the registered internal objects: a header of
   (name length + 1, major version, minor version) per object, then the names. */
extern "C" igResult func_001473B0(igIGBFile* file) {
    int i;
    int j;
    int* header;
    int k;
    char* names;
    file->_metaFieldCount = D_00470AE8->_count;
    file->_metaFieldBufferSize = file->_metaFieldCount * 12;
    for (i = 0; i < file->_metaFieldCount; i++) {
        file->_metaFieldBufferSize += strlen(D_00470AE8->_data[i]->getMeta()->_name._string) + 1;
    }
    file->_mfBuf = (char*)file->_temporaryMemoryPool->alloc(file->_metaFieldBufferSize, 16);
    header = (int*)file->_mfBuf;
    j = 0;
    for (i = 0; i < file->_metaFieldCount; i++) {
        igObject* object = D_00470AE8->_data[i];
        header[j++] = strlen(object->getMeta()->_name._string) + 1;
        header[j++] = object->getMeta()->_majorVersion;
        header[j++] = object->getMeta()->_minorVersion;
    }
    names = file->_mfBuf + file->_metaFieldCount * 12;
    for (k = 0; k < file->_metaFieldCount; k++) {
        strcpy(names, D_00470AE8->_data[k]->getMeta()->_name._string);
        names += ((int*)file->_mfBuf)[k * 3];
    }
    if (file->_endianSwap) {
        file->imf->vfuncC8(file->_mfBuf, file->_metaFieldCount * 3);
    }
    return D_0042B270;
}

#ifdef NON_MATCHING
/* Builds the IGB file's alignment buffer from the resource manager's alignment type names: a
   header of (buffer size, 1, count), the name lengths + 1, then the names. */
extern "C" igResult func_001475F0(igIGBFile* file) {
    int i;
    int j;
    int* header;
    int* lengths;
    char* names;
    igRef<igStringObjList> typeNames(D_00470910->_alignmentStrings);
    file->_alignmentCount = typeNames ? typeNames->_count : 0;
    file->_alignmentBufferSize = file->_alignmentCount * sizeof(int) + 0xC;
    for (i = 0; i < file->_alignmentCount; i++) {
        const char* text = ((igStringObj**)typeNames->_data)[i]->_buffer;
        file->_alignmentBufferSize += strlen(text == NULL ? D_003F0408 : text) + 1;
    }
    file->_alignmentBuffer = (char*)file->_temporaryMemoryPool->alloc(file->_alignmentBufferSize, 16);
    header = (int*)file->_alignmentBuffer;
    lengths = header + 3;
    header[0] = file->_alignmentBufferSize;
    header[1] = 1;
    header[2] = file->_alignmentCount;
    for (j = 0; j < file->_alignmentCount; j++) {
        const char* text = ((igStringObj**)typeNames->_data)[j]->_buffer;
        lengths[j] = strlen(text == NULL ? D_003F0408 : text) + 1;
    }
    names = (char*)(lengths + file->_alignmentCount);
    for (j = 0; j < file->_alignmentCount; j++) {
        const char* text = ((igStringObj**)typeNames->_data)[j]->_buffer;
        strcpy(names, text == NULL ? D_003F0408 : text);
        names += lengths[j];
    }
    if (file->_endianSwap) {
        file->imf->vfuncC8(file->_alignmentBuffer, file->_alignmentCount + 3);
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001475F0);
#endif

#ifdef NON_MATCHING
extern "C" igResult func_00147840(igIGBFile* file) {
    int i;
    int count;
    if (file->_externalDirectoryList && (count = file->_externalDirectoryList->_count) > 0) {
        file->_hasExternal = true;
        file->_externalDirectoryBufferSize = (count + 3) * sizeof(int);
        for (i = 0; i < count; i++) {
            file->_externalDirectoryBufferSize += strlen(((igDirectory**)file->_externalDirectoryList->_data)[i]->_name._string) + 1;
        }
        file->_externalDirectoryBuffer = (char*)file->_temporaryMemoryPool->alloc(file->_externalDirectoryBufferSize, 16);
        ((int*)file->_externalDirectoryBuffer)[0] = file->_externalDirectoryBufferSize;
        ((int*)file->_externalDirectoryBuffer)[1] = 1;
        ((int*)file->_externalDirectoryBuffer)[2] = count;
        int* lengths = (int*)file->_externalDirectoryBuffer + 3;
        for (i = 0; i < count; i++) {
            lengths[i] = strlen(((igDirectory**)file->_externalDirectoryList->_data)[i]->_name._string) + 1;
        }
        int k;
        char* place = file->_externalDirectoryBuffer + (count + 3) * sizeof(int);
        for (k = 0; k < count; k++) {
            strcpy(place, ((igDirectory**)file->_externalDirectoryList->_data)[k]->_name._string);
            place += strlen(place) + 1;
        }
        if (file->_endianSwap) {
            file->imf->vfuncC8(file->_externalDirectoryBuffer, count + 2);
        }
    } else {
        file->_hasExternal = false;
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147840);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147B10);

#ifdef NON_MATCHING
/* Builds the file's reference list, entry pool and unique-entry list from its entries (once;
   _sharedEntries marks it done). */
extern "C" igResult func_00147CC0(igIGBFile* file) {
    if (file->_sharedEntries) {
        return D_0042B270;
    }
    file->_refList.instantiate(file->_temporaryMemoryPool);
    file->_refList->setCount(file->_count, sizeof(void*));
    file->_entryPool.instantiate(file->_temporaryMemoryPool);
    file->_uniqueEntryList.instantiate(NULL);
    int count = file->_count;
    for (int i = 0; i < count; i++) {
        igDirEntry* entry = ((igDirEntry**)file->_data)[i];
        if (entry == entry->vfunc60(file)) {
            file->_uniqueEntryList->insertSorted(entry);
        }
        void* ref = entry->_ref;
        file->_refList->set(i, ref);
        entry->vfunc64(entry->_ref);
        entry->vfunc54(NULL);
        entry->_index = i;
        file->setObject(i, entry->vfunc60(file));
    }
    file->_sharedEntries = true;
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147CC0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00147FA0);

extern "C" igResult func_00148090(igIGBFile* file) {
    int i;
    int count;
    file->_objBuf = (char*)file->_temporaryMemoryPool->alloc(file->_objectBufferSize, 16);
    file->_objectBufferPlace = file->_objBuf;
    count = file->_count;
    for (i = 0; i < count; i++) {
        func_0013B450(file, i)->vfunc90(file);
    }
    return D_0042B270;
}

/* Writes the IGB file's 0x30-byte header: the buffer sizes and counts, the magic cookie and
   the version word with the info, external and sharing flags in its top three bits. */
extern "C" igResult func_00148140(igIGBFile* file) {
    int* header;
    int version;
    header = (int*)file->_temporaryMemoryPool->alloc(0x30, 16);
    memset(header, 0, 0x30);
    header[0] = file->_entryBufferSize;
    header[1] = file->_entryCount;
    header[2] = file->_metaObjectBufferSize;
    header[3] = file->_metaObjectCount;
    header[4] = file->_objectBufferSize;
    header[5] = file->_objectCount;
    header[6] = file->_memoryRefBufferSize;
    header[7] = file->_memoryRefCount;
    header[8] = file->_metaFieldBufferSize;
    header[9] = file->_metaFieldCount;
    header[10] = file->_magicCookie;
    version = file->_magicVersion;
    if (file->_hasInfo) {
        version |= 0x80000000;
    }
    if (file->_hasExternal) {
        version |= 0x40000000;
    }
    if (file->_sharingState) {
        version |= 0x20000000;
    }
    header[11] = version;
    if (file->_endianSwap) {
        file->imf->vfuncC8(header, 12);
    }
    file->_file->vfunc6C(header, 4, 12);
    file->_temporaryMemoryPool->vfuncF4(header);
    return D_0042B270;
}

/* Writes the IGB file's buffers to _file in file order (meta fields, alignments, meta objects,
   the external directory, entries, the index, the info list place, objects), then slot 0x80;
   fails when every write returned 0. */
extern "C" igResult func_00148290(igIGBFile* file) {
    int metaFields = file->_file->vfunc6C(file->_mfBuf, file->_metaFieldBufferSize, 1);
    int alignments = file->_file->vfunc6C(file->_alignmentBuffer, file->_alignmentBufferSize, 1);
    int metaObjects = file->_file->vfunc6C(file->_metaObjectBuffer, file->_metaObjectBufferSize, 1);
    if (file->_externalDirectoryBuffer) {
        file->_file->vfunc6C(file->_externalDirectoryBuffer, file->_externalDirectoryBufferSize, 1);
        file->_temporaryMemoryPool->vfuncF4(file->_externalDirectoryBuffer);
        file->_externalDirectoryBuffer = NULL;
    }
    int entries = file->_file->vfunc6C(file->_dirBuf, file->_entryBufferSize, 1);
    if (file->_endianSwap) {
        file->imf->vfuncC8(file->_indexBuffer, 2);
    }
    int indices = file->_file->vfunc6C(file->_indexBuffer, file->_indexBufferSize, 1);
    if (file->_infoListPlace > -1) {
        if (file->_endianSwap) {
            file->imf->vfuncC8((char*)file + igIGBFile_k_infoListPlace->_offset, 1);
        }
        file->_file->vfunc6C((char*)file + igIGBFile_k_infoListPlace->_offset, 4, 1);
    }
    int objects = file->_file->vfunc6C(file->_objBuf, file->_objectBufferSize, 1);
    int memory = file->vfunc80();
    if (metaObjects + entries + objects + memory + metaFields + alignments + indices == 0) {
        return D_0042B278;
    }
    return D_0042B270;
}

extern "C" void func_001469A0(igIGBFile* file);

extern "C" igResult func_001484C0(igIGBFile* file) {
    if (file->_autoOpened) {
        func_001469A0(file);
    }
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148500);

extern "C" igResult func_00148600(igIGBFile* file) {
    if (file->_infoList->_count > 0) {
        file->_infoListPlace = func_0013BBF0(file, file->_infoList, NULL, 0);
        file->_hasInfo = true;
    }
    return D_0042B270;
}

extern "C" igResult func_00146B20(igIGBFile* file, const char* fileName);
extern "C" igResult func_00146C40(igIGBFile* file);
extern "C" igResult func_00147A10(igIGBFile* file);
extern "C" igResult func_00147B10(igIGBFile* file);
extern "C" igResult func_00147FA0(igIGBFile* file);
extern "C" igResult func_00148140(igIGBFile* file);
extern "C" igResult func_00148500(igIGBFile* file);
extern "C" igResult func_00146EA0(igIGBFile* file);
extern "C" igResult func_001473B0(igIGBFile* file);
extern "C" igResult func_001475F0(igIGBFile* file);
extern "C" igResult func_00147840(igIGBFile* file);
extern "C" igResult func_00147CC0(igIGBFile* file);
extern "C" void func_00162210(igObjectList* list, igMetaField* field);

/* Writes the named file: opens it, lays out the info list, the meta fields and objects, the
   entries and the objects, writes the buffers and closes it; returns _count, 0 on a failure. */
int igIGBFile::vfunc68(const char* fileName) {
    if (func_00146B20(this, fileName) == D_0042B278) {
        return 0;
    }
    if (func_00148600(this) == D_0042B278) {
        return 0;
    }
    func_00162210(this, igDirEntry_k_ref);
    if (!D_0046FCC8) {
        igIntMetaField::registerClass();
    }
    imf = D_0046FCC8;
    if (!D_0046F5C8) {
        igShortMetaField::registerClass();
    }
    smf = D_0046F5C8;
    if (func_00146C40(this) == D_0042B278) {
        return 0;
    }
    if (func_00146D80(this) == D_0042B278) {
        return 0;
    }
    if (func_00146E10(this) == D_0042B278) {
        return 0;
    }
    if (func_00146EA0(this) == D_0042B278) {
        return 0;
    }
    if (func_001473B0(this) == D_0042B278) {
        return 0;
    }
    if (func_001475F0(this) == D_0042B278) {
        return 0;
    }
    if (func_00147840(this) == D_0042B278) {
        return 0;
    }
    if (!_sharingState) {
        if (func_00147FA0(this) == D_0042B278) {
            return 0;
        }
    } else {
        if (func_00147CC0(this) == D_0042B278) {
            return 0;
        }
        if (func_00147A10(this) == D_0042B278) {
            return 0;
        }
        if (func_00147B10(this) == D_0042B278) {
            return 0;
        }
    }
    if (func_00148090(this) == D_0042B278) {
        return 0;
    }
    if (func_00148140(this) == D_0042B278) {
        return 0;
    }
    if (func_00148290(this) == D_0042B278) {
        return 0;
    }
    if (func_001484C0(this) == D_0042B278) {
        return 0;
    }
    if (func_00148500(this) == D_0042B278) {
        return 0;
    }
    if (_autoWriteFilePostProcessState == true) {
        vfunc78();
    }
    return _count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148A90);

extern "C" igResult func_0014C620(igIGBFile* file, int size);

/* The IGB file header's 12 words as func_00148BB0 reads them (hand: alch349). */
struct UnkIGBHeader {
    int _entryBufferSize;      /* 0x00 */
    int _entryCount;           /* 0x04 */
    int _metaObjectBufferSize; /* 0x08 */
    int _metaObjectCount;      /* 0x0C */
    int _objectBufferSize;     /* 0x10 */
    int _objectCount;          /* 0x14 */
    int _memoryRefBufferSize;  /* 0x18 */
    int _memoryRefCount;       /* 0x1C */
    int _metaFieldBufferSize;  /* 0x20 */
    int _metaFieldCount;       /* 0x24 */
    int _magicCookie;          /* 0x28 */
    union {
        unsigned short _version; /* the low half: the format version */
        int _flags;              /* the high bits: info, external, shared entries; 1: version 1 */
    };                         /* 0x2C */
};

/* Reads the IGB header into the chunk: swaps it when the magic cookie matches only swapped,
   fails on a wrong cookie or a version above 6, then takes the flags and the section sizes. */
extern "C" igResult func_00148BB0(igIGBFile* file) {
    if (func_0014C620(file, 0xC0) == D_0042B278) {
        return D_0042B278;
    }
    UnkIGBHeader* header = (UnkIGBHeader*)file->_chunk;
    file->_file->vfunc64(header, 4, 12);
    if (!D_0046FCC8) {
        igIntMetaField::registerClass();
    }
    file->imf = D_0046FCC8;
    if (!D_0046F5C8) {
        igShortMetaField::registerClass();
    }
    file->smf = D_0046F5C8;
    if (header->_magicCookie != file->_magicCookie) {
        file->imf->vfuncC8(header, 12);
        if (header->_magicCookie == file->_magicCookie) {
            file->_endianSwap = true;
        }
    } else {
        file->_endianSwap = false;
    }
    if (header->_magicCookie != file->_magicCookie) {
        return D_0042B278;
    }
    file->_magicVersion = header->_version;
    if (file->_magicVersion > 6) {
        return D_0042B278;
    }
    file->_hasInfo = (header->_flags & 0x80000000) != 0;
    file->_hasExternal = (header->_flags & 0x40000000) > 0;
    file->_sharedEntries = (header->_flags & 0x20000000) > 0;
    file->_hasVersion1Cruft = header->_flags == 1;
    if (file->_hasVersion1Cruft) {
        file->_version1CruftMultiply = 1;
    } else {
        file->_version1CruftMultiply = 0;
    }
    file->_entryBufferSize = header->_entryBufferSize;
    file->_entryCount = header->_entryCount;
    file->_metaObjectBufferSize = header->_metaObjectBufferSize;
    file->_metaObjectCount = header->_metaObjectCount;
    file->_objectBufferSize = header->_objectBufferSize;
    file->_objectCount = header->_objectCount;
    file->_memoryRefBufferSize = header->_memoryRefBufferSize;
    file->_memoryRefCount = header->_memoryRefCount;
    file->_metaFieldBufferSize = header->_metaFieldBufferSize;
    file->_metaFieldCount = header->_metaFieldCount;
    return D_0042B270;
}

extern "C" igResult func_0014C620(igIGBFile* file, int size);

extern "C" igResult func_00148E60(igIGBFile* file) {
    bool ok;
    if (func_0014C620(file, file->_metaObjectBufferSize) == D_0042B278) {
        return D_0042B278;
    }
    file->_metaObjectBuffer = file->_chunk;
    ok = true;
    if (file->_metaObjectBufferSize) {
        ok = file->_file->vfunc64(file->_metaObjectBuffer, file->_metaObjectBufferSize, 1) == 1;
    }
    igResult result = D_0042B270;
    if (!ok) {
        result = D_0042B278;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00148F10);

igMetaObject* igMetaField::getMeta() {
    return _Meta;
}

extern "C" igResult func_00149AB0(igIGBFile* file) {
    int i;
    file->_basePath = file->_temporaryMemoryPool->vfuncDC(file->_file->_fileName._string);
    i = strlen(file->_basePath);
    while (--i >= 0) {
        if (file->_basePath[i] == '/' || file->_basePath[i] == '\\') {
            file->_basePath[i] = '\0';
            break;
        }
    }
    if (i < 0) {
        file->_basePath[0] = '\0';
    }
    return D_0042B270;
}

extern "C" void func_00149B60() {
    func_001668A0(D_00470908->_registry, 2, D_00429EF0, &D_0046E820, false, 0);
}

/* Refills the IGB file's chunk buffer: moves the unread tail to the front and reads the rest of
   the chunk (no further than the buffer's end) from the file. */
extern "C" igResult func_00149B90(igIGBFile* file) {
    int left = (file->_chunkSize - file->_chunkPlace) % file->_chunkSize;
    if (left > 0) {
        memcpy(file->_chunk, file->_chunk + file->_chunkPlace, left);
    }
    int size = file->_chunkSize - left;
    if (file->_bufferPlace + size + left > file->_bufferSize) {
        size = file->_bufferSize - file->_bufferPlace - left;
    }
    if (file->_file->vfunc64(file->_chunk + left, size, 1) != 1) {
        return D_0042B278;
    }
    file->_chunkPlace = 0;
    return D_0042B270;
}

extern "C" int func_0015FD50(igObject* object, char* place, igIGBFile* file, igMetaObjectList* metaList,
                             bool endianSwap);
extern "C" int func_00160060(void* object, char* place, igIGBFile* file, igMetaObjectList* metaList,
                             bool endianSwap);
extern "C" void func_0015F110(void* ref, igMetaObject* meta);

/* Reads the next directory entry from the IGB file's chunk (refilling it when the entry may not
   fit): its meta index, a new entry of that class, then the entry's fields (func_0015FD50 before
   version 4, func_00160060 after). NULL when the refill fails. */
extern "C" igRef<igDirEntry> func_00149C60(igIGBFile* file) {
    char* place = file->_chunk + file->_chunkPlace;
    if (file->_chunkPlace > file->_chunkSize - 9 ||
        file->_chunkPlace + func_001466F0(file, (int*)place) +
                file->_version1CruftMultiply * 4 >
            file->_chunkSize) {
        if (func_00149B90(file) == D_0042B278) {
            return NULL;
        }
    }
    place = file->_chunk + file->_chunkPlace;
    int index = *(int*)place;
    if (file->_endianSwap) {
        if (!D_0046FCC8) {
            igIntMetaField::registerClass();
        }
        D_0046FCC8->vfuncC8(&index, 1);
    }
    igRef<igDirEntry> entry(igDynamicCast<igDirEntry>(func_0015D750(
        ((igMetaObject**)file->_metaObjectListInFile->_data)[index], file->_temporaryMemoryPool)));
    igObjectRef::release(entry);
    func_0015F110(entry, NULL);
    int size;
    if (file->_magicVersion < 4) {
        size = func_0015FD50(entry, place, file, file->_metaObjectListInFile, file->_endianSwap);
    } else {
        size = func_00160060(entry, place, file, file->_metaObjectListInFile, file->_endianSwap);
    }
    file->_chunkPlace += size;
    file->_bufferPlace += size;
    file->_chunkPlace += file->_version1CruftMultiply * 4;
    file->_bufferPlace += file->_version1CruftMultiply * 4;
    return entry;
}

extern "C" igRef<igDirEntry> func_00149C60(igIGBFile* file);

/* Reads the IGB file's directory entries into _uniqueEntryList, one counted entry per index;
   fails when an entry can't be read or the file had a critical failure. */
extern "C" igResult func_00149F10(igIGBFile* file) {
    file->_chunkPlace = file->_chunkSize;
    file->_bufferPlace = 0;
    file->_bufferSize = file->_entryBufferSize;
    file->_uniqueEntryList.instantiate(file->_temporaryMemoryPool);
    func_00161BB0(file->_uniqueEntryList, file->_entryCount);
    if (func_00149B90(file) == D_0042B278) {
        return D_0042B278;
    }
    for (int i = 0; i < file->_entryCount; i++) {
        igRef<igDirEntry> entry = func_00149C60(file);
        if (!entry) {
            return D_0042B278;
        }
        file->_uniqueEntryList->setObject(i, entry);
    }
    if (file->_hasCriticalFailure) {
        return D_0042B278;
    }
    return D_0042B270;
}

/* Reads the IGB file's entry index buffer: its size and the entry count, then the 16-bit indices
   chunk by chunk, each storing the unique entry of that index (func_0013B310) at its place in
   the directory. */
extern "C" igResult func_0014A140(igIGBFile* file) {
    int count = 0;
    file->_file->vfunc64(&file->_indexBufferSize, 4, 1);
    file->_file->vfunc64(&count, 4, 1);
    if (file->_endianSwap) {
        file->imf->vfuncC8(&file->_indexBufferSize, 1);
        file->imf->vfuncC8(&count, 1);
    }
    if (func_0014C620(file, 0x1000) == D_0042B278) {
        return D_0042B278;
    }
    int read = 8;
    func_00161BB0(file, count);
    while (read < file->_indexBufferSize) {
        int size = file->_chunkSize & ~1;
        if (file->_indexBufferSize - read < size) {
            size = file->_indexBufferSize - read;
        }
        int n = size >> 1;
        file->_file->vfunc64(file->_chunk, size, 1);
        if (file->_endianSwap) {
            file->smf->vfuncC8(file->_chunk, n);
        }
        int base = (read - 8) / sizeof(short);
        for (int i = 0; i < n; i++) {
            file->setObject(i + base, func_0013B310(file->_uniqueEntryList, ((short*)file->_chunk)[i]));
        }
        read += size;
    }
    return D_0042B270;
}

extern "C" igResult func_0014A3B0(igIGBFile* file) {
    int count = file->_count;
    igMemoryPool* pool = file->_temporaryMemoryPool;
    int i;
    file->_refList.instantiate(pool);
    file->_refList->setCount(count, sizeof(void*));
    for (i = 0; i < count; i++) {
        func_0013B450(file, i)->vfunc6C(file);
    }
    return D_0042B270;
}

/* Reads the file's directory entries from the chunk; with _sharingState also builds the
   reference list and entry pool and shares each entry (as func_00147CC0). */
extern "C" igResult func_0014A4A0(igIGBFile* file) {
    file->_chunkPlace = file->_chunkSize;
    file->_bufferPlace = 0;
    file->_bufferSize = file->_entryBufferSize;
    if (file->_sharingState) {
        file->_refList.instantiate(file->_temporaryMemoryPool);
        file->_refList->setCount(file->_entryCount, sizeof(void*));
        file->_entryPool.instantiate(file->_temporaryMemoryPool);
    }
    if (func_00149B90(file) == D_0042B278) {
        return D_0042B278;
    }
    func_00161BB0(file, file->_entryCount);
    for (int i = 0; i < file->_entryCount; i++) {
        igRef<igDirEntry> entry = func_00149C60(file);
        if (!entry) {
            return D_0042B278;
        }
        entry->_index = i;
        file->setObject(i, entry);
        entry->vfunc6C(file);
        if (file->_sharingState) {
            void* ref = entry->_ref;
            file->_refList->set(i, ref);
            entry->vfunc64(entry->_ref);
            entry->vfunc54(NULL);
            entry->_index = i;
            file->setObject(i, entry->vfunc60(file));
        }
    }
    if (file->_hasCriticalFailure) {
        return D_0042B278;
    }
    return D_0042B270;
}

char* igIGBFile::vfunc64() {
    if (_file->_openMode == igFile::kReadBinary) {
        return _chunk + _chunkPlace;
    }
    return _objectBufferPlace;
}

void igIGBFile::vfunc60(char* place) {
    if (_file->_openMode == igFile::kReadBinary) {
        char* old = _chunk + _chunkPlace;
        _chunkPlace = place - _chunk;
        _bufferPlace += place - old;
        if (_bufferPlace != _bufferSize) {
            if (_chunkPlace > _chunkSize - 9) {
                func_00149B90(this);
            } else {
                int size = func_001466F0(this, (int*)place) + _version1CruftMultiply * 4;
                if (_chunkPlace + size > _chunkSize) {
                    func_00149B90(this);
                }
            }
        }
    } else {
        _objectBufferPlace = place;
    }
}

extern "C" igResult func_0014A960(igIGBFile* file) {
    file->_temporaryMemoryPool->vfuncF4(file->_basePath);
    file->_basePath = 0;
    return D_0042B270;
}

/* Reads the IGB file's meta-field buffer: for each name in the file finds the registered
   internal object of that meta name and appends it (or NULL when there is none) to
   _metaFieldListInFile. */
extern "C" igResult func_0014A9B0(igIGBFile* file) {
    bool found;
    __internalObjectList* list;
    if (func_0014C620(file, file->_metaFieldBufferSize) == D_0042B278) {
        return D_0042B278;
    }
    file->_mfBuf = file->_chunk;
    file->_file->vfunc64(file->_mfBuf, file->_metaFieldBufferSize, 1);
    int* header = (int*)file->_mfBuf;
    list = D_00470AE8;
    int count = list->_count;
    char* name = (char*)header + file->_metaFieldCount * 12;
    if (file->_endianSwap) {
        file->imf->vfuncC8(header, file->_metaFieldCount * 3);
    }
    file->_metaFieldListInFile = igMetaFieldList::instantiateFromPool(file->_temporaryMemoryPool);
    if (file->_metaFieldCount >= file->_metaFieldListInFile->_count) {
        func_0013A370(file->_metaFieldListInFile, file->_metaFieldCount, 4);
    }
    for (int i = 0; i < file->_metaFieldCount; i++) {
        found = false;
        igObject* field = NULL;
        for (int j = 0; j < count; j++) {
            field = list->_data[j];
            if (strcmp(field->getMeta()->_name._string, name) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            field = NULL;
        } else {
            field->getMeta(); /* the original makes this call and discards the result too */
        }
        func_00161B00(file->_metaFieldListInFile, field);
        name += header[i * 3];
    }
    file->_mfBuf = NULL;
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc30__9igIGBFileFb);

#ifdef NON_MATCHING
extern "C" igResult func_0014AD20(igIGBFile* file) {
    int header[3];
    if (file->_file->vfunc64(header, 0xC, 1) != 1) {
        return D_0042B278;
    }
    if (file->_endianSwap) {
        file->imf->vfuncC8(header, 3);
    }
    file->_alignmentBufferSize = header[0] - 0xC;
    file->_alignmentCount = header[2];
    if (file->_alignmentCount <= 0) {
        return D_0042B270;
    }
    file->_alignmentBuffer = file->_chunk;
    if (file->_file->vfunc64(file->_alignmentBuffer, file->_alignmentBufferSize, 1) != 1) {
        return D_0042B278;
    }
    int* sizes = (int*)file->_alignmentBuffer;
    if (file->_endianSwap) {
        file->imf->vfuncC8(sizes, file->_alignmentCount);
    }
    char* names = (char*)(sizes + file->_alignmentCount);
    igRef<igStringObjList> typeNames(D_00470910->_alignmentStrings);
    igRef<igIntList> alignments(D_00470910->_alignmentValues);
    int typeCount = typeNames ? typeNames->_count : 0;
    {
        igRef<igIntList> list(igIntList::instantiateFromPool(file->_temporaryMemoryPool));
        if (file->_alignmentListInFile._ptr) {
            igRef<igIntList>::release(file->_alignmentListInFile._ptr);
        }
        file->_alignmentListInFile._ptr = list;
    }
    file->_alignmentListInFile->setCapacity(file->_alignmentCount, sizeof(int));
    for (int i = 0; i < file->_alignmentCount; i++) {
        bool found = false;
        int alignment = 0x10;
        int j;
        for (j = 0; j < typeCount; j++) {
            const char* text = ((igStringObj**)typeNames->_data)[j]->_buffer;
            if (strcmp(text == NULL ? D_003F0408 : text, names) == 0) {
                found = true;
                break;
            }
        }
        if (found) {
            alignment = ((int*)alignments->_data)[j];
        }
        igIntList* list = file->_alignmentListInFile;
        int index = list->getCount();
        if (index < list->getCapacity()) {
            list->_count++;
        } else {
            func_0013A480(list, index + 1, sizeof(int));
        }
        ((int*)list->_data)[index] = alignment;
        names += sizes[i];
    }
    file->_alignmentBuffer = NULL;
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014AD20);
#endif

/* Reads the IGB file's object buffer: refills the chunk, then runs each object entry's slots
   0x70 and 0x74 (before version 4) or 0x78 (version 4 on) with the file. */
extern "C" igResult func_0014B0F0(igIGBFile* file) {
    file->_objectBufferPlace = file->_objBuf;
    file->_chunkPlace = file->_chunkSize;
    file->_bufferPlace = 0;
    file->_bufferSize = file->_objectBufferSize;
    if (func_00149B90(file) == D_0042B278) {
        return D_0042B278;
    }
    int count = file->_count;
    int i;
    for (i = 0; i < count; i++) {
        if (func_00160B00(((igObject**)file->_data)[i], igObjectDirEntry::_Meta)) {
            func_0013B450(file, i)->vfunc70(file);
        }
    }
    if (file->_magicVersion < 4) {
        for (i = 0; i < count; i++) {
            if (func_00160B00(((igObject**)file->_data)[i], igObjectDirEntry::_Meta)) {
                func_0013B450(file, i)->vfunc74(file);
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            if (func_00160B00(((igObject**)file->_data)[i], igObjectDirEntry::_Meta)) {
                igRef<igDirEntry> entry = func_0013B450(file, i);
                entry->vfunc78(file);
            }
        }
    }
    return D_0042B270;
}

extern "C" igResult func_0014B300(igIGBFile* file) {
    int i;
    for (i = 0; i < file->_count; i++) {
        if (((igObject**)file->_data)[i]->isNotOfType(igObjectDirEntry::_Meta)) {
            func_0013B450(file, i)->vfunc70(file);
        }
    }
    if (file->_magicVersion < 4) {
        for (i = 0; i < file->_count; i++) {
            if (((igObject**)file->_data)[i]->isNotOfType(igObjectDirEntry::_Meta)) {
                func_0013B450(file, i)->vfunc74(file);
            }
        }
    } else {
        for (i = 0; i < file->_count; i++) {
            if (((igObject**)file->_data)[i]->isNotOfType(igObjectDirEntry::_Meta)) {
                func_0013B450(file, i)->vfunc78(file);
            }
        }
    }
    return D_0042B270;
}

extern "C" void func_0014B490(igIGBFile* file) {
    if (file->_autoOpened > 0) {
        func_001469A0(file);
    }
}

/* Drops the file's load-time tables and buffers (the meta-field list is released twice). */
extern "C" void func_0014B4C0(igIGBFile* file) {
    if (file->_metaFieldListInFile._ptr) {
        igRef<igMetaFieldList>::release(file->_metaFieldListInFile._ptr);
    }
    file->_metaFieldListInFile = NULL;
    file->_metaObjectListInFile = NULL;
    file->_metaFieldPerObjectIndices = NULL;
    file->_metaObjectBuffer = NULL;
    file->_dirBuf = NULL;
    file->_mfBuf = NULL;
    file->_objBuf = NULL;
    file->_entryPool = NULL;
    file->_indexBuffer = NULL;
    file->_uniqueEntryList = NULL;
    file->_temporaryMemoryPool->vfuncF4(file->_chunk);
    file->_chunk = NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc0C__9igIGBFileFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B760);

#ifdef NON_MATCHING
extern "C" void* func_001691E0();
extern "C" igDirectory* func_00168720(igResource* resource, const char* name);
/* Reads the IGB file's external directory names (when it has any): a 12-byte header, then the
   names' sizes and the names; each named directory is loaded through the managing resource
   (func_00168720, with the resource's relative path set to the file's base path meanwhile) and
   appended to _externalDirectoryList. */
extern "C" igResult func_0014B870(igIGBFile* file) {
    int header[3];
    if (file->_hasExternal) {
        if (file->_file->vfunc64(header, 0xC, 1) != 1) {
            return D_0042B278;
        }
        if (file->_endianSwap) {
            file->imf->vfuncC8(header, 3);
        }
        file->_externalDirectoryBufferSize = header[0] - 0xC;
        int count = header[2];
        file->_externalDirectoryBuffer = (char*)file->_temporaryMemoryPool->alloc(file->_externalDirectoryBufferSize, 0x10);
        if (file->_file->vfunc64(file->_externalDirectoryBuffer, file->_externalDirectoryBufferSize, 1) != 1) {
            return D_0042B278;
        }
        int* sizes = (int*)file->_externalDirectoryBuffer;
        if (file->_endianSwap) {
            file->imf->vfuncC8(sizes, count);
        }
        char* name = (char*)sizes + count * 4;
        if (!file->_managingResource) {
            file->_managingResource = (igResource*)func_001691E0();
        }
        if (file->_managingResource) {
            file->_previousResourceFilePath = file->_managingResource->_relativeFilePath._string;
            igResource* resource = file->_managingResource;
            resource->_relativeFilePath = file->_basePath;
        }
        for (int i = 0; i < count; i++) {
            igDirectory* directory = func_00168720(file->_managingResource, name);
            func_00161B00(file->_externalDirectoryList, directory);
            name += sizes[i];
        }
        file->_temporaryMemoryPool->vfuncF4(file->_externalDirectoryBuffer);
        file->_externalDirectoryBuffer = NULL;
        igResource* resource = file->_managingResource;
        if (resource) {
            resource->_relativeFilePath = file->_previousResourceFilePath._string;
            file->_previousResourceFilePath = (const char*)NULL;
        }
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014B870);
#endif

extern "C" int func_0014BC00(igIGBFile* file) {
    func_0014B4C0(file);
    file->_loadPendingState = false;
    file->_validState = false;
    func_0014B490(file);
    return -1;
}

extern "C" igResult func_0014BC40(igIGBFile* file) {
    int i;
    int count;
    bool useTypeMeta;
    i = 0;
    useTypeMeta = !file->_concreteState;
    count = file->_count;
    for (; i < count; i++) {
        func_0013B450(file, i)->vfunc80(useTypeMeta);
    }
    if (useTypeMeta) {
        file->_concreteState = true;
    }
    return D_0042B270;
}

extern "C" igResult func_0014BCF0(igIGBFile* file) {
    int i;
    for (i = 0; i < file->_count; i++) {
        func_0013B450(file, i)->vfunc84(file);
    }
    return D_0042B270;
}

extern "C" char D_00470960[];
extern "C" char D_00429F00[];
extern "C" char D_00429F10[];
extern "C" bool D_0046E824;
extern "C" igResult func_00148A90(igIGBFile* file, const char* fileName);
extern "C" igResult func_00148F10(igIGBFile* file);
extern "C" igResult func_0014B760(igIGBFile* file);
extern "C" igResult func_0014B870(igIGBFile* file);
extern "C" igResult func_00148BB0(igIGBFile* file);
extern "C" igResult func_0014A9B0(igIGBFile* file);
extern "C" igResult func_0014AD20(igIGBFile* file);
extern "C" igResult func_00148E60(igIGBFile* file);
extern "C" igResult func_00149AB0(igIGBFile* file);
extern "C" igResult func_00149F10(igIGBFile* file);
extern "C" igResult func_0014A140(igIGBFile* file);
extern "C" igResult func_0014A3B0(igIGBFile* file);
extern "C" igResult func_0014A4A0(igIGBFile* file);
extern "C" igResult func_0014B0F0(igIGBFile* file);
extern "C" igResult func_0014B300(igIGBFile* file);
extern "C" igResult func_0014A960(igIGBFile* file);

/* Reads the named file: the header, the meta objects and fields, the entries and the objects,
   in the order the file's version asks for. */
int igIGBFile::vfunc6C(const char* fileName) {
    sprintf(D_00470960, D_00429F00, fileName);
    D_00470B38->vfunc5C();
    _validState = false;
    _loadPendingState = true;
    _concreteState = false;
    if (func_00148A90(this, fileName) == D_0042B278) {
        return func_0014BC00(this);
    }
    if (func_00148BB0(this) == D_0042B278) {
        return func_0014BC00(this);
    }
    if (_magicVersion < 5 && _hasExternal) {
        IG_REPORT_ERROR(D_0046E824, D_00429F10, _file->_fileName._string, _file->_fileName._string);
        return func_0014BC00(this);
    }
    if (_magicVersion >= 3) {
        if (func_0014A9B0(this) == D_0042B278) {
            return func_0014BC00(this);
        }
        if (func_0014AD20(this) == D_0042B278) {
            return func_0014BC00(this);
        }
    }
    if (func_00148E60(this) == D_0042B278) {
        return func_0014BC00(this);
    }
    if (func_00148F10(this) == D_0042B278) {
        return func_0014BC00(this);
    }
    if (func_00149AB0(this) == D_0042B278) {
        return func_0014BC00(this);
    }
    if (_magicVersion >= 5) {
        if (func_0014B870(this) == D_0042B278) {
            return func_0014BC00(this);
        }
    }
    if (_sharedEntries) {
        if (func_00149F10(this) == D_0042B278) {
            return func_0014BC00(this);
        }
        if (func_0014A140(this) == D_0042B278) {
            return func_0014BC00(this);
        }
        if (func_0014A3B0(this) == D_0042B278) {
            return func_0014BC00(this);
        }
    } else {
        if (func_0014A4A0(this) == D_0042B278) {
            return func_0014BC00(this);
        }
    }
    if (_magicVersion >= 5) {
        if (func_0014B760(this) == D_0042B278) {
            return func_0014BC00(this);
        }
    }
    if (func_0014B0F0(this) == D_0042B278) {
        return func_0014BC00(this);
    }
    if (vfunc7C() == D_0042B278) {
        return func_0014BC00(this);
    }
    if (_magicVersion < 3) {
        if (func_0014A9B0(this) == D_0042B278) {
            return func_0014BC00(this);
        }
    }
    if (_magicVersion < 5) {
        if (func_0014B760(this) == D_0042B278) {
            return func_0014BC00(this);
        }
    }
    if (_magicVersion < 5) {
        if (func_0014B870(this) == D_0042B278) {
            return func_0014BC00(this);
        }
    }
    if (func_0014B300(this) == D_0042B278) {
        return func_0014BC00(this);
    }
    if (func_0014A960(this) == D_0042B278) {
        return func_0014BC00(this);
    }
    func_0014BC40(this);
    if (_autoReadFilePostProcessState == true) {
        if (vfunc70() == D_0042B278) {
            return func_0014BC00(this);
        }
    }
    _validState = true;
    _loadPendingState = false;
    func_0014B490(this);
    func_0014B4C0(this);
    return _count;
}

igResult igIGBFile::vfunc78() {
    if (!_concreteState) {
        func_0013C390(this);
    }
    return D_0042B270;
}

igResult igIGBFile::vfunc70() {
    if (!_readFilePostProcessedState) {
        igResult result = func_0014BCF0(this);
        if (_managingResource) {
            func_00169B10(_managingResource, _name._string);
        }
        _readFilePostProcessedState = true;
        return result;
    }
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc74__9igIGBFileFv);

int igIGBFile::vfunc80() {
    _chunkSize = _forceChunkSize;
    if (_chunkSize < 0) {
        _chunkSize = _file->_optimalWriteChunkSize;
    }
    if (_memoryRefBufferSize < _chunkSize) {
        _chunkSize = _memoryRefBufferSize;
    }
    _chunk = (char*)_temporaryMemoryPool->alloc(_chunkSize, _file->_pageSize);
    _memoryBufferPlace = 0;
    _memoryBytesCopied = 0;
    _bytesRemainingInChunk = _chunkSize;
    for (int i = 0; i < _count; i++) {
        func_0013B450(this, i)->vfunc94(this);
    }
    _temporaryMemoryPool->vfuncF4(_chunk);
    _chunk = NULL;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014C620);

igResult igIGBFile::vfunc7C() {
    int count;
    int i;
    _memoryBufferPlace = 0;
    _memoryBytesCopied = 0;
    _bytesRemainingInChunk = 0;
    count = _count;
    for (i = 0; i < count; i++) {
        func_0013B450(this, i)->vfunc7C(this);
    }
    return D_0042B270;
}

extern "C" bool func_00145B40(igIGBFile* file, igObject* owner, const char* name, igObject* object);

bool igInfo::vfunc54(igIGBFile* file, igObject* object) {
    igMetaObject* meta = getMeta();
    for (int i = 0; i < func_0015E070(meta); i++) {
        igMetaField* field = func_0015DB30(meta, i);
        if (func_00160B00(field, igRefMetaField::_Meta) && *(igObject**)((char*)this + field->_offset) == object) {
            func_00145B40(file, this, field->_fieldName._string, object);
            return true;
        }
    }
    return false;
}

igMetaObject* igInfo::getMeta() {
    return _Meta;
}

igObject* igInfo::vfunc58(const char* name) {
    if (!name) {
        return NULL;
    }
    igMetaField* field = func_0015DB50(getMeta(), name);
    return field == NULL ? NULL : *(igObject**)((char*)this + field->_offset);
}

void igIntArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046FCC8) {
        igIntMetaField::registerClass();
    }
    D_0046FCC8->vfuncC8(data, count * num);
}

unsigned short igIntArrayMetaField::vfunc5C() {
    return _num * 4;
}

extern "C" void func_0014C990(igIntArrayMetaField* field, int value) {
    int* data;
    int i;

    field->vfunc84(NULL);
    data = (int*)field->_default;
    for (i = 0; i < field->_num; i++) {
        data[i] = value;
    }
}

int igIntMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_004299D0, value, &count);
    return count;
}

#ifdef NON_MATCHING
/* The original keeps the inlined constructor's null test on the buffer address (row in hard-functions.md). */
igStringRef igIntMetaField::vfuncDC(void* value, int arg) {
    char buffer[0x400];
    sprintf(buffer, D_00429A08, *(int*)value);
    return igStringRef(buffer);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__14igIntMetaFieldFPvi);
#endif

unsigned short igIntMetaField::vfunc5C() {
    return 4;
}

igIntMetaField::igIntMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 4;
}

extern "C" void func_0014CB20(igMetaField* field, int value) {
    field->vfunc84(&value);
}

int igIntMetaField::vfunc64() {
    return 4;
}

__internalObjectList::__internalObjectList(igMetaObject* meta, int flag) : igObject(meta, flag) {
    _data = (igObject**)func_00160E30(this)->vfuncC4(0x10);
    _count = 0;
}

void __internalObjectList::vfunc24() {
    if (_Meta != NULL && _Meta->isRegistered()) {
        return;
    }
    func_00160E30(this)->vfuncF4(_data);
    _data = NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0014CC20);

/* The first object in the list whose string field (at field's offset) equals value, or NULL. */
extern "C" igObject* func_0014CD10(__internalObjectList* list, igMetaField* field, const char* value) {
    for (int i = 0; i < list->_count; i++) {
        if (strcmp(*(const char**)((char*)list->_data[i] + field->_offset), value) == 0) {
            return list->_data[i];
        }
    }
    return NULL;
}

/* Inserts the object at index, growing the list when it is full (as func_0014CFB0) and moving
   the later objects up one. */
extern "C" void func_0014CDB0(__internalObjectList* list, int index, igObject* object) {
    int count = list->_count;
    if (count >= (list->_data == NULL ? 0 : (int)(func_0014F670(list->_data) / sizeof(igObject*)))) {
        func_0014CC20(list, count);
    }
    for (int i = list->_count; i > index; i--) {
        list->_data[i] = list->_data[i - 1];
    }
    list->_data[index] = object;
    list->_count++;
}

extern "C" int func_0014CE70(__internalObjectList* list, int index) {
    int i;
    for (i = index; i < list->_count - 1; i++) {
        list->_data[i] = list->_data[i + 1];
    }
    if (index < list->_count) {
        list->_count--;
        return index;
    }
    return -1;
}

extern "C" void func_0014CEC0(__internalObjectList* list, int count) {
    for (int i = count; i < list->_count; i++) {
        igObjectRef::release(list->_data[i]);
    }
}

void __internalObjectList::vfunc44() {
    for (int i = _count; i < (_data ? (int)(func_0014F670(_data) / sizeof(igObject*)) : 0); i++) {
        _data[i] = NULL;
    }
}

extern "C" int func_0014CFB0(__internalObjectList* list, igObject* object) {
    int count = list->_count;
    if (count >= (list->_data == NULL ? 0 : (int)(func_0014F670(list->_data) / sizeof(igObject*)))) {
        func_0014CC20(list, count);
    }
    list->_data[list->_count] = object;
    return list->_count++;
}

extern "C" void* func_0016BCE0(size_t size, igMemoryPool* pool);
extern "C" void* func_0016C280(size_t size, igMemoryPool* pool);
extern "C" UnkStringPoolTable* func_0016B680(UnkStringPoolTable* table, UnkStringPool* owner, int size);
extern "C" igBufferNode* func_0016BD10(igBufferNode* node, igBufferNode* prev, UnkStringPoolTable* owner, int size);
/* The manager's constructor written out (the table and the first node come from the
   classes' pool allocators). */
extern "C" void* func_0014D040(void* object) {
    UnkStringPool* pool = (UnkStringPool*)object;
    pool->_table = NULL;
    pool->_first = NULL;
    pool->_blockSize = 0x3FC00;
    pool->_pool = func_00159600(4);
    if (!pool->_pool) {
        pool->_pool = D_00470AA0;
    }
    UnkStringPoolTable* table = (UnkStringPoolTable*)func_0016BCE0(sizeof(UnkStringPoolTable), pool->_pool);
    if (table) {
        table = func_0016B680(table, pool, 0x1000);
    }
    pool->_table = table;
    igBufferNode* node = (igBufferNode*)func_0016C280(sizeof(igBufferNode), pool->_pool);
    if (node) {
        node = func_0016BD10(node, NULL, pool->_table, pool->_blockSize);
    }
    pool->_first = node;
    return pool;
}

/* (alch265) The string pool's deleting destructor: its nodes, then its table. */
extern "C" UnkStringPool* func_0014D0F0(UnkStringPool* pool, short flags) {
    if (pool) {
        func_0014D150(pool);
        func_0016B6E0(pool->_table, 1);
        if (flags > 0) {
            func_0014D250(pool);
        }
    }
    return pool;
}

extern "C" igBufferNode* func_0016BD70(igBufferNode* node, short flags);

/* Destroys every block node of the pool (func_0016BD70 with 1 deletes one). */
extern "C" void func_0014D150(UnkStringPool* pool) {
    igBufferNode* node = pool->_first;
    while (node) {
        igBufferNode* current = node;
        node = node->_next;
        func_0016BD70(current, 1);
    }
}

extern "C" char* func_0014D190(void* object, const char* string) {
    if (!string) {
        return NULL;
    }
    char* block = NULL;
    char* result = func_0016B7E0(((UnkStringPool*)object)->_table, string);
    if (!result) {
        igBufferNode* node = NULL;
        int length = strlen(string) + 1;
        result = func_0016BDD0(((UnkStringPool*)object)->_first, length, &node, &block);
        memcpy(result, string, length);
        func_0016B870(((UnkStringPool*)object)->_table, block, node, result);
    }
    return result;
}

extern "C" void* func_0014D240(size_t size) {
    return func_0014F420(size);
}

extern "C" void func_0014D250(void* block) {
    func_0014F610(block);
}

extern "C" void func_0014D260(igLocationTable* table, int capacity) {
    table->_capacity = capacity;
}

extern "C" void func_0014D270(igLocationTable* table, int hashCapacity) {
    table->_hashCapacity = hashCapacity;
}

extern "C" void func_0016C4C0(igStringTable* table, int capacity);
extern "C" void func_0016C4D0(igStringTable* table, int capacity);
extern "C" void func_0016C4E0(igStringTable* table);

extern "C" void func_0014D280(igLocationTable* table) {
    int capacity = table->_capacity * 5;
    if (capacity >= table->_locations->_count) {
        func_0013A370(table->_locations, capacity, 4);
    }
    table->vfunc78(table->_hashCapacity);
    func_0016C4C0(table->_symbolNames, table->_capacity * 4);
    func_0016C4D0(table->_symbolNames, table->_capacity);
    func_0016C4E0(table->_symbolNames);
    func_0016C4C0(table->_sourceFileNames, 0x1000);
    func_0016C4D0(table->_sourceFileNames, 0x100);
    func_0016C4E0(table->_sourceFileNames);
}

extern "C" void func_0014D320(igLocationTable* table) {
    table->_locations->setCount(0, sizeof(unsigned int));
    table->_locations->setCapacity(0, sizeof(unsigned int));
    if (table->_hashIndex) {
        table->_hashIndex->setCount(0, sizeof(int));
        table->_hashIndex->setCapacity(0, sizeof(int));
    }
    func_0016C540(table->_symbolNames);
    func_0016C540(table->_sourceFileNames);
}

extern "C" bool func_0014D3E0(igLocationTable* table) {
    return table->_capacity != 0;
}

int igLocationTable::vfunc54() {
    return _locations->_count / 5;
}

igResult igLocationTable::vfunc58(int count) {
    igUnsignedIntListNoClean* locations = _locations;
    int size = count * 5;
    if (size >= 0) {
        if (size <= locations->_capacity) {
            locations->_count = size;
        } else {
            func_0013A480(locations, size, 4);
        }
    }
    return D_0042B270;
}

igResult igLocationTable::vfunc5C(int index, unsigned int* key, char* symbol, int symbolSize, int* line, char* file, int fileSize, int* x) {
    igResult result = D_0042B278;
    const char* name;
    if (index >= 0 && index * 5 < _locations->_count) {
        int* location = (int*)_locations->_data + index * 5;
        *key = location[0];
        if (symbol) {
            if ((name = func_0016C770(_symbolNames, location[1])) != NULL) {
                strncpy(symbol, name, symbolSize);
            } else {
                *symbol = 0;
            }
        }
        *line = location[2];
        if (file) {
            if ((name = func_0016C770(_sourceFileNames, location[3])) != NULL) {
                strncpy(file, name, fileSize);
            } else {
                *file = 0;
            }
        }
        *x = location[4];
        result = D_0042B270;
    }
    return result;
}

int igLocationTable::vfunc60(unsigned int key) {
    int index = vfunc70(key);
    igIntListNoClean* hash = _hashIndex;
    int entry;
    int count;
    int i = 0;
    int found = -1;
    int* table;
    count = hash->_count;
    table = (int*)hash->_data;
    for (;;) {
        entry = table[index];
        if (entry == -1) {
            return found;
        }
        unsigned int* location = (unsigned int*)_locations->_data + entry * 5;
        if (*location == key) {
            found = entry;
            break;
        }
        if (++index >= count) {
            index = 0;
        }
        if (++i >= count) {
            break;
        }
    }
    return found;
}

igResult igLocationTable::vfunc64(unsigned int key, char* symbol, int symbolSize, int* line, char* file, int fileSize, int* x) {
    int index = vfunc70(key);
    igIntListNoClean* hash = _hashIndex;
    int count;
    int i;
    igResult result;
    const char* name;
    result = D_0042B278;
    i = 0;
    count = hash->_count;
    for (;;) {
        int entry = ((int*)hash->_data)[index];
        if (entry == -1) {
            return result;
        }
        int* location = (int*)_locations->_data + entry * 5;
        if (location[0] == key) {
            if (symbol) {
                if ((name = func_0016C770(_symbolNames, location[1])) != NULL) {
                    strncpy(symbol, name, symbolSize);
                } else {
                    *symbol = 0;
                }
            }
            *line = location[2];
            if (file) {
                if ((name = func_0016C770(_sourceFileNames, location[3])) != NULL) {
                    strncpy(file, name, fileSize);
                } else {
                    *file = 0;
                }
            }
            *x = location[4];
            result = D_0042B270;
            break;
        }
        if (++index >= count) {
            index = 0;
        }
        if (++i >= count) {
            break;
        }
    }
    return result;
}

int igLocationTable::vfunc68(unsigned int key, const char* symbol, int line, const char* file, int x) {
    int index = vfunc60(key);
    if (index != -1) {
        return index;
    }
    return vfunc6C(key, symbol, line, file, x);
}

extern "C" int func_0016C8A0(igStringTable* table, const char* string);

int igLocationTable::vfunc6C(unsigned int key, const char* symbol, int line, const char* file, int x) {
    int index = vfunc60(key);
    if (index != -1) {
        return index;
    }
    index = _locations->_count / 5;
    int symbolIndex = -1;
    int fileIndex = -1;
    if (symbol && *symbol) {
        symbolIndex = func_0016C8A0(_symbolNames, symbol);
    }
    if (file && *file) {
        fileIndex = func_0016C8A0(_sourceFileNames, file);
    }
    int record[5];
    record[1] = symbolIndex;
    record[2] = line;
    record[3] = fileIndex;
    record[4] = x;
    record[0] = key;
    if (_locations->getCount() + 5 > _locations->getCapacity()) {
        _locations->setCapacity(_locations->getCapacity() * 2, sizeof(unsigned int));
    }
    func_0013A8E0(_locations, 5, record);
    vfunc74(key, index);
    return index;
}

unsigned int igLocationTable::vfunc70(unsigned int key) {
    if (_hashCapacity != 0) {
        return key % _hashCapacity;
    }
    return 0;
}

bool igLocationTable::vfunc74(unsigned int key, int index) {
    int i = 0;
    int capacity = _hashIndex->_count;
    int probes = capacity / 2;
    if (capacity != 0) {
        int bucket = vfunc70(key);
        for (;;) {
            if (((int*)_hashIndex->_data)[bucket] == -1) {
                _hashIndex->set(bucket, index);
                break;
            }
            if (++bucket >= capacity) {
                bucket = 0;
            }
            if (++i >= probes) {
                vfunc78(capacity * 2);
                return false;
            }
        }
    }
    return true;
}

void igLocationTable::vfunc78(int capacity) {
    func_0014D270(this, capacity);
    _hashIndex->setCapacity(capacity, 4);
    _hashIndex->setCount(capacity, 4);
    igIntListNoClean* hash = _hashIndex;
    int count = hash->_count;
    int* data = (int*)hash->_data;
    for (int i = 0; i < count; i++) {
        data[i] = D_003F02A0;
    }
    igLocation* start = (igLocation*)_locations->_data;
    igLocation* p = start;
    igLocation* end = start + _locations->_count / 5;
    while (p < end) {
        if (!vfunc74(p->key, p - start)) {
            break;
        }
        p++;
    }
}

void igLongArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046FC30) {
        igLongMetaField::registerClass();
    }
    D_0046FC30->vfuncC8(data, count * num);
}

unsigned short igLongArrayMetaField::vfunc5C() {
    return _num * 8;
}

int igLongMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_00429FB0, value, &count);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__15igLongMetaFieldFPvi);

unsigned short igLongMetaField::vfunc5C() {
    return 8;
}

extern "C" void func_0014DDE0(igMetaField* field, long value) {
    field->vfunc84(&value);
}

int igLongMetaField::vfunc64() {
    return 8;
}

/* The media whose vfunc78 takes the path's device prefix (up to ':'), else the default media
   D_00470A68. The original loop test is i <= 0, so it only looks at entry 0 when there is one entry. */
extern "C" void* func_0014DE20(const char* path) {
    const char* colon = strchr(path, ':');
    if (colon) {
        int length = colon - path;
        int i;
        for (i = D_00470A80->_count - 1; i <= 0; i--) {
            igMedia* media = ((igMedia**)D_00470A80->_data)[i];
            if (media->vfunc78(path, length)) {
                return media;
            }
        }
    }
    return D_00470A68;
}

extern "C" void func_0014DED0() {
    D_00470A80.instantiate(func_001523F0());
}

extern "C" void func_0014DF40(igMedia* media) {
    func_00161B00(D_00470A80, media);
}

extern "C" void func_0014DF50() {
    D_00470A68 = NULL;
    D_00470A80 = NULL;
}

extern "C" void* D_00470A68;

extern "C" void func_0014DFB0(void* value) {
    D_00470A68 = value;
}

#ifdef NON_MATCHING
extern "C" bool func_001462A0(const char** search, char* buffer, int size);
extern "C" int func_00167C40(const char* format, ...);
extern "C" bool D_0046E828;
extern "C" char D_00429FC0[];
extern "C" void func_0014E750(igMediaFile* file, int size);

/* Open: sets the binary and access flags from the mode, then tries the file name under each
   search directory (func_001462A0; once for an absolute name) on the media its device prefix
   picks, until the media's open (slot 0x5C) succeeds. Reports a failure at level 6 once, else
   reads the whole of a text file into the buffer. */
igResult igMediaFile::vfunc54(OpenMode mode) {
    if (_isOpen == true) {
        return D_0042B278;
    }
    _openMode = mode;
    switch (_openMode) {
    case kRead:
    case kWrite:
    case kAppend:
    case kReadWrite:
    case kDefaultOpenMode:
        _isBinary = false;
        break;
    case kReadBinary:
    case kWriteBinary:
    case kAppendBinary:
    case kReadWriteBinary:
        _isBinary = true;
        break;
    }
    switch (_openMode) {
    case kWrite:
    case kWriteBinary:
        _write = true;
        _read = false;
        break;
    case kAppend:
    case kAppendBinary:
        _write = true;
        _read = false;
        break;
    case kReadWrite:
    case kReadWriteBinary:
        _write = true;
        _read = true;
        break;
    case kRead:
    case kReadBinary:
    case kDefaultOpenMode:
        _write = false;
        _read = true;
        break;
    }
    _bufSize = 0;
    _bufPos = 0;
    char path[0x200];
    new (path) char[0x200]();
    bool absolute = func_00145FA0(_fileName._string);
    const char* search = func_00146270();
    igResult result = D_0042B278;
    while (search) {
        if (absolute) {
            path[0] = '\0';
            search = NULL;
        } else if (!func_001462A0(&search, path, 0x200)) {
            continue;
        }
        strcat(path, _fileName._string);
        igMedia* previous = _media;
        _media = (igMedia*)func_0014DE20(path);
        if (!_media) {
            break;
        }
        if (_media != previous) {
            if (previous) {
                previous->vfunc58((int)_fileHandle);
            }
            _fileHandle = (void*)_media->vfunc54();
        }
        result = _media->vfunc5C((int)_fileHandle, igStringRef(path), _openMode);
        if (result == D_0042B270) {
            break;
        }
    }
    if (result == D_0042B278) {
        if (!D_0046E828) {
            int answer = func_00167C40(D_00429FC0, _fileName._string);
            if (answer == IG_REPORT_BREAK) {
                IG_DEBUG_BREAK();
            } else if (answer == IG_REPORT_IGNORE) {
                D_0046E828 = true;
            }
        }
        if (_media) {
            _media->vfunc58((int)_fileHandle);
            _media = NULL;
        }
        return D_0042B278;
    }
    _media->vfunc70(_fileHandle, 0, 2);
    _fileSize = _media->vfunc74(_fileHandle);
    _media->vfunc70(_fileHandle, 0, 0);
    if (!_isBinary) {
        func_0014E750(this, _fileSize);
        if (_fileSize > 0) {
            int read = _media->vfunc68(_fileHandle, _fBuf, _fileSize);
            if (read != _fileSize) {
                _fileSize = read;
                func_0014E750(this, read);
            }
        }
    }
    if (_openMode == kAppend) {
        _bufPos = _fileSize;
    } else {
        _bufPos = 0;
    }
    _isOpen = true;
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc54__11igMediaFileFQ26igFile8OpenMode);
#endif

/* Close: flushes (slot 0x78), closes and frees the media handle, then drops the buffer. */
void igMediaFile::vfunc58() {
    if (_isOpen) {
        vfunc78();
        _media->vfunc60(_fileHandle);
        _media->vfunc58((int)_fileHandle);
        _media = NULL;
        _fileHandle = (void*)-1;
        func_00160D80(this, _fBuf);
        _fBuf = NULL;
        _bufSize = 0;
        _bufPos = 0;
        _isOpen = false;
    }
}

extern "C" char D_00429AE8[];
extern "C" char D_0042A038[];
extern "C" char D_00429710[];
extern "C" char D_0042A040[];
extern "C" char D_0042A048[];
extern "C" char D_0042A050[];
extern "C" char D_0042A058[];
extern "C" char D_0042A060[];
extern "C" char D_0042A068[];
extern "C" char D_0042A070[];
extern "C" char D_0042A078[];
extern "C" char D_0042A080[];
igFile* igMediaFile::vfunc5C(const char* name, const char* mode) {
    igResult result;
    func_00145E90(this, name);
    if (strcmp(mode, D_00429AE8) == 0) {
        result = vfunc54(kRead);
    } else if (strcmp(mode, D_0042A038) == 0) {
        result = vfunc54(kReadBinary);
    } else if (strcmp(mode, D_00429710) == 0) {
        result = vfunc54(kWrite);
    } else if (strcmp(mode, D_0042A040) == 0) {
        result = vfunc54(kWriteBinary);
    } else if (strcmp(mode, D_0042A048) == 0 || strcmp(mode, D_0042A050) == 0) {
        result = vfunc54(kReadWrite);
    } else if (strcmp(mode, D_0042A058) == 0 || strcmp(mode, D_0042A060) == 0) {
        result = vfunc54(kReadWriteBinary);
    } else if (strcmp(mode, D_0042A068) == 0 || strcmp(mode, D_0042A070) == 0) {
        result = vfunc54(kAppend);
    } else if (strcmp(mode, D_0042A078) == 0 || strcmp(mode, D_0042A080) == 0) {
        result = vfunc54(kAppendBinary);
    } else {
        return NULL;
    }
    return result == D_0042B278 ? NULL : this;
}

void igMediaFile::vfunc60() {
    vfunc58();
}

extern "C" void* func_00160C80(igObject* object, void* block, unsigned int size);

extern "C" void func_0014E750(igMediaFile* file, int size) {
    if (file->_bufSize < size) {
        int bufSize;
        if (size > 0x100000) {
            bufSize = size + 0x100000;
        } else {
            bufSize = size * 2;
        }
        if (file->_fBuf) {
            file->_fBuf = (unsigned char*)func_00160C80(file, file->_fBuf, bufSize);
        } else {
            file->_fBuf = (unsigned char*)func_00160BA0(file, bufSize);
        }
        file->_bufSize = bufSize;
    }
    file->_fileSize = size;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc64__11igMediaFileFPvii);

/* Read with a completion callback: tells the callback about a closed file with -1, starts a
   media read for binary files, then reads through slot 0x64 and passes the count on. */
int igMediaFile::vfunc68(void* buffer, int count, int (*callback)(int, int), int arg) {
    if (!_isOpen) {
        callback(arg, -1);
    }
    if (_isBinary == true) {
        _media->vfunc6C(_fileHandle, buffer, count, (void*)callback, arg);
    }
    return callback(arg, vfunc64(buffer, 1, count));
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc6C__11igMediaFileFPCvii);

int igMediaFile::vfunc78() {
    if (_isBinary) {
        return 0;
    }
    if (_write) {
        _media->vfunc70(_fileHandle, 0, 0);
        _media->vfunc64(_fileHandle, _fBuf, _fileSize);
    }
    return 0;
}

/* Reads from the text buffer at _bufPos like vscanf (igPsx2File::vfunc70's twin): each conversion
   of the format is run through sscanf on its own with a %n appended (D_0042A088). Returns the
   number of fields assigned, or -1 for a binary file. */
int igMediaFile::vfunc70(const char* format, ...) {
    if (_isBinary) {
        return -1;
    }
    va_list args;
    va_start(args, format);
    if (!format) {
        return 0;
    }
    int length = strlen(format);
    int pos = 0;
    int count = 0;
    while (pos < length) {
        char spec[520];
        int state = 0;
        int n = 0;
        while (!state) {
            if (pos == length) {
                state = 1;
            } else {
                char c = format[pos];
                if (c != '%') {
                    spec[n++] = c;
                    pos++;
                } else if (c == '%' && format[pos + 1] == '%') {
                    spec[n] = c;
                    spec[n + 1] = format[pos + 1];
                    n += 2;
                    pos += 2;
                } else if (c == '%') {
                    spec[n++] = c;
                    pos++;
                    while (!isspace(format[pos]) && format[pos] != 'u' && format[pos] != 'x' &&
                           format[pos] != 'i' && format[pos] != 's' && format[pos] != 'S' &&
                           (unsigned int)(format[pos] - 'c') > 4 && format[pos] != 'C' &&
                           format[pos] != ']' && (unsigned int)(format[pos] - 'n') > 2 &&
                           pos != length) {
                        spec[n++] = format[pos++];
                    }
                    if (!isspace(format[pos])) {
                        spec[n++] = format[pos++];
                    }
                    state = 2;
                }
            }
        }
        spec[n] = 0;
        strcat(spec, D_0042A088);
        if (state == 1) {
            int read = 0;
            sscanf((char*)_fBuf + _bufPos, spec, &read);
            _bufPos += read;
        } else {
            void* field = va_arg(args, void*);
            int read = 0;
            int result = sscanf((char*)_fBuf + _bufPos, spec, field, &read);
            if (result == -1) {
                break;
            }
            count += result;
            _bufPos += read;
        }
    }
    return count;
}

int igMediaFile::vfunc74(const char* format, ...) {
    char buffer[0x4000];
    if (_isBinary) {
        return -1;
    }
    va_list args;
    va_start(args, format);
    int length = vsprintf(buffer, format, args);
    if (_bufPos + length >= _fileSize) {
        func_0014E750(this, _bufPos + length);
    }
    memcpy(_fBuf + _bufPos, buffer, length);
    _bufPos += length;
    return length;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc7C__11igMediaFileFv);

int igMediaFile::vfunc80(int c) {
    if (_isBinary) {
        return -1;
    }
    if (_bufPos == 0) {
        return -1;
    }
    _bufPos--;
    if ((unsigned char)c != _fBuf[_bufPos]) {
        c = -1;
    }
    return c;
}

int igMediaFile::putc(int c) {
    if (_isBinary) {
        return -1;
    }
    if (_bufPos + 1 >= _fileSize) {
        func_0014E750(this, _bufPos + 1);
    }
    _fBuf[_bufPos] = c;
    _bufPos++;
    return (unsigned char)c;
}

/* Reads a line: up to size - 1 bytes, stopping after a newline; NULL in binary mode or at the end. */
char* igMediaFile::gets(char* buffer, int size) {
    if (buffer == NULL) {
        return NULL;
    }
    if (_isBinary) {
        return NULL;
    }
    if (_bufPos >= _fileSize) {
        return NULL;
    }
    size--;
    int i = 0;
    if (size + _bufPos >= _fileSize) {
        size = _fileSize - _bufPos;
    }
    while (i < size) {
        unsigned char c = _fBuf[_bufPos];
        buffer[i++] = c;
        _bufPos++;
        if (c == '\n') {
            break;
        }
    }
    buffer[i] = 0;
    return buffer;
}

int igMediaFile::puts(const char* s) {
    if (s == NULL) {
        return -1;
    }
    if (_isBinary) {
        return -1;
    }
    int length = strlen(s);
    if (_bufPos + length >= _fileSize) {
        func_0014E750(this, _bufPos + length);
    }
    memcpy(_fBuf + _bufPos, s, length);
    _bufPos += length;
    return length;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc90__11igMediaFileFii);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc94__11igMediaFileFv);

extern "C" void* func_0014F3A0(size_t size, igMemoryPool* pool) {
    return func_0014F3C0(1, size, pool);
}

extern "C" void* func_0014F3C0(int count, size_t size, igMemoryPool* pool) {
    return pool->vfuncC4(size);
}

extern "C" void func_0014F3E0(void* block) {
    func_00152580(block)->vfuncF4(block);
}

extern "C" void* func_0014F420(size_t size) {
    return D_00470AA0->vfuncC4(size);
}

extern "C" void* func_0014F440(size_t size, igMemoryPool* pool) {
    return pool->vfuncC4(size);
}

extern "C" void* func_0014F460(size_t size, unsigned short alignment) {
    return D_00470AA0->alloc(size, alignment);
}

extern "C" void* func_0014F490(unsigned int count, unsigned int size) {
    return D_00470AA0->vfuncCC(count, size);
}

extern "C" void* func_0014F4C0(unsigned int count, unsigned int size, unsigned short alignment) {
    return D_00470AA0->vfuncD0(count, size, alignment);
}

extern "C" void* func_0014F4F0(void* block, size_t size) {
    if (!block) {
        return func_0014F420(size);
    }
    igMemoryPool* pool = func_00152580(block);
    if (pool) {
        return pool->vfuncD4(block, size);
    }
    return NULL;
}

extern "C" void* func_0014F570(void* block, size_t size, unsigned short alignment) {
    if (!block) {
        return func_0014F460(size, alignment);
    }
    igMemoryPool* pool = func_00152580(block);
    if (pool) {
        return pool->vfuncD8(block, size, alignment);
    }
    return NULL;
}

extern "C" void* func_0014F600(void* block, size_t size) {
    return func_0014F4F0(block, size);
}

extern "C" void func_0014F610(void* block) {
    if (block) {
        igMemoryPool* pool = func_00152580(block);
        if (pool) {
            pool->vfuncF4(block);
        }
    }
}

extern "C" void func_0014F660(void* block) {
    func_0014F610(block);
}

extern "C" unsigned int func_0014F670(void* block) {
    return func_00152580(block)->vfunc13C(block);
}

extern "C" igMemoryPool* func_0014F6B0(void* block) {
    return func_00152580(block);
}

/* (alch265) Duplicates a heap block: same size, same pool. */
extern "C" void* func_0014F6C0(void* block) {
    void* copy = func_0014F3A0(func_0014F670(block), func_0014F6B0(block));
    memcpy(copy, block, func_0014F670(block));
    return copy;
}

extern "C" char* func_0014F730(const char* string) {
    char* copy = (char*)func_0014F420(strlen(string) + 1);
    strcpy(copy, string);
    return copy;
}

extern "C" void func_0014F780(void* block) {
    func_0014F610(block);
}

extern "C" void func_0014F790(void* block) {
    func_0014F6B0(block)->vfuncF4(block);
}

/* hand: alch403. Hex dump of memory..memory+size: `width` bytes per value (1..8), `perLine` values
   per line, each line led by its address in `digits` hex digits (none for 0); to the file
   `fileName` when given, else to the report stream. One loop per width (a macro). */
#define DUMP_WIDTH(format, value, step)                                          \
    mask = (1 << (digits * 4)) - 1;                                              \
    while (more) {                                                               \
        if (showAddress) {                                                       \
            if (digits < 8) {                                                    \
                if (file) {                                                      \
                    file->vfunc74("0x%0*x: ", digits,                            \
                                  (unsigned int)memory & mask);  \
                } else {                                                         \
                    func_00164010("0x%0*x: ", digits,                            \
                                  (unsigned int)memory & mask);  \
                    func_00164260();                                             \
                }                                                                \
            } else {                                                             \
                if (file) {                                                      \
                    file->vfunc74("0x%08x: ", memory);                              \
                } else {                                                         \
                    func_00164010("0x%08x: ", memory);                              \
                    func_00164260();                                             \
                }                                                                \
            }                                                                    \
        }                                                                        \
        for (i = 0; i < perLine; i++) {                                          \
            if (file) {                                                          \
                file->vfunc74(format, value);                                    \
            } else {                                                             \
                func_00164010(format, value);                                    \
                func_00164260();                                                 \
            }                                                                    \
            memory = (unsigned char*)memory + step;                                                       \
            if ((unsigned int)memory >= end) {                                        \
                more = false;                                                    \
                break;                                                           \
            }                                                                    \
        }                                                                        \
        if (file) {                                                              \
            file->vfunc74(D_00429A10);                                           \
        } else {                                                                 \
            func_00164010(D_00429A10);                                           \
            func_00164260();                                                     \
        }                                                                        \
    }
extern "C" void func_0014F7D0(unsigned int width, unsigned int perLine, unsigned int digits, void* memory,
                              unsigned long long size, const char* fileName) {
    bool showAddress = digits != 0;
    bool more = true;
    igFile* file = NULL;
    unsigned int i;
    unsigned long long end;
    unsigned int mask;
    if (width == 0) {
        width = 1;
    } else if (width > 8) {
        width = 8;
    }
    if (fileName) {
        if (!(file = igFile::instantiateFromPool(NULL))->vfunc5C(fileName, "w")) {
            return;
        }
    }
    end = (unsigned int)memory + size;
    switch (width) {
    case 1:
        DUMP_WIDTH("%02x ", *(unsigned char*)memory, 1);
        break;
    case 2:
        DUMP_WIDTH("%04x ", *(unsigned short*)memory, 2);
        break;
    case 3:
        DUMP_WIDTH("%06x ", *(unsigned int*)memory & 0xFFFFFFull, 3);
        break;
    case 4:
        DUMP_WIDTH("%08x ", *(unsigned int*)memory, 4);
        break;
    case 5:
        DUMP_WIDTH("%010lx", *(unsigned long long*)memory & 0xFFFFFFFFFFull, 5);
        break;
    case 6:
        DUMP_WIDTH("%012lx", *(unsigned long long*)memory & 0xFFFFFFFFFFFFull, 6);
        break;
    case 7:
        DUMP_WIDTH("%014lx", *(unsigned long long*)memory & 0xFFFFFFFFFFFFFFull, 7);
        break;
    default:
        DUMP_WIDTH("%016lx", *(unsigned long long*)memory, 8);
        break;
    }
    if (file) {
        file->vfunc60();
        igObjectRef::release(file);
    }
}
#undef DUMP_WIDTH

extern "C" void func_0018ACA0();

extern "C" void* func_001505C0(unsigned int size) {
    if (!D_00470B60) {
        func_0018ACA0();
    }
    if (D_00470B60) {
        return D_00470B60->vfunc10(size);
    }
    return malloc(size);
}

extern "C" void func_00150630(void* block) {
    if (!D_00470B60) {
        func_0018ACA0();
    }
    if (D_00470B60) {
        D_00470B60->vfunc20(block);
    } else {
        free(block);
    }
}

int igMemoryDictionary::vfunc54() {
    return _capacity;
}

void igMemoryDictionary::vfunc58(int capacity) {
    _capacity = capacity;
}

void igMemoryDictionary::vfunc5C() {
    _memoryEntries->setCapacity(_capacity * 2, sizeof(unsigned int));
    _memoryEntries->setCount(_capacity * 2, sizeof(unsigned int));
    vfunc64();
}

void igMemoryDictionary::vfunc60() {
    _memoryEntries->setCount(0, sizeof(unsigned int));
    _memoryEntries->setCapacity(0, sizeof(unsigned int));
    _count = 0;
    _cachedIndex = 0;
}

bool igMemoryDictionary::vfunc68() {
    return _capacity != 0;
}

void igMemoryDictionary::vfunc64() {
    int pairs = _memoryEntries->_count / 2;
    igUnsignedIntListNoClean* entries = _memoryEntries;
    unsigned int* entry = (unsigned int*)entries->_data;
    int count = entries->_count;
    for (int i = 0; i < count; i++) {
        entry[i] = D_003F02A8;
    }
    _count = 0;
    _cachedIndex = 0;
    for (int i = 0; i < pairs; i++) {
        entry[1] = (unsigned int)-1;
        entry += 2;
    }
}

int igMemoryDictionary::vfunc6C() {
    return _count;
}

igResult igMemoryDictionary::vfunc70(unsigned int key, unsigned int* value) {
    unsigned int* entry = (unsigned int*)_memoryEntries->_data + _cachedIndex * 2;
    if (entry[0] == key) {
        *value = entry[1];
        return D_0042B270;
    }
    int index = vfunc7C(key);
    int capacity = _memoryEntries->_count / 2;
    igResult result = D_0042B278;
    entry = (unsigned int*)_memoryEntries->getData() + index * 2;
    int i = 0;
    do {
        if (entry[0] == key) {
            *value = entry[1];
            result = D_0042B270;
            _cachedIndex = index;
            break;
        }
        if (entry[1] == (unsigned int)-1) {
            break;
        }
        if (++index >= capacity) {
            entry = (unsigned int*)_memoryEntries->_data;
            index = 0;
        } else {
            entry += 2;
        }
    } while (++i < capacity);
    return result;
}

igResult igMemoryDictionary::vfunc74(unsigned int key, unsigned int value) {
    int i = 0;
    int capacity = _memoryEntries->_count / 2;
    int half = capacity / 2;
    if (capacity != 0) {
        int index = vfunc7C(key);
        igUnsignedIntListNoClean* entries = _memoryEntries;
        unsigned int* entry = (unsigned int*)entries->_data + index * 2;
        do {
            if (entry[0] == key) {
                entry[1] = value;
                return D_0042B270;
            }
            if (entry[0] == 0) {
                entry[0] = key;
                entry[1] = value;
                _count++;
                if (i >= half) {
                    return vfunc80(capacity * 2);
                }
                return D_0042B270;
            }
            if (++index >= capacity) {
                entry = (unsigned int*)entries->_data;
                index = 0;
            } else {
                entry += 2;
            }
        } while (++i < capacity);
    }
    return D_0042B278;
}

igResult igMemoryDictionary::vfunc78(unsigned int key) {
    int i = 0;
    int capacity = _memoryEntries->_count / 2;
    if (capacity != 0) {
        int index = vfunc7C(key);
        unsigned int* entry = (unsigned int*)_memoryEntries->getData() + index * 2;
        for (;;) {
            unsigned int* next;
            if (++index >= capacity) {
                next = (unsigned int*)_memoryEntries->_data;
                index = 0;
            } else {
                next = entry + 2;
            }
            if (entry[0] == key) {
                entry[0] = 0;
                _count--;
                if (next[1] == (unsigned int)-1) {
                    entry[1] = (unsigned int)-1;
                } else {
                    entry[1] = (unsigned int)-2;
                }
                break;
            }
            if (entry[1] == (unsigned int)-1) {
                return D_0042B278;
            }
            entry = next;
            if (++i >= capacity) {
                return D_0042B278;
            }
        }
    }
    return D_0042B270;
}

unsigned int igMemoryDictionary::vfunc7C(unsigned int key) {
    if (_capacity != 0) {
        return key % _capacity;
    }
    return 0;
}

igResult igMemoryDictionary::vfunc80(int capacity) {
    igRef<igUnsignedIntListNoClean> old = _memoryEntries;
    int oldCount = old->_count;
    unsigned int* oldEntry = (unsigned int*)old->_data;
    _capacity = capacity;
    _cachedIndex = 0;
    _memoryEntries.instantiate(func_00160E30(this));
    _memoryEntries->setCapacity(_capacity * 2, sizeof(unsigned int));
    if (_memoryEntries->_data == NULL) {
        return D_0042B278;
    }
    _memoryEntries->setCount(_capacity * 2, sizeof(unsigned int));
    igUnsignedIntListNoClean* entries = _memoryEntries;
    int count = entries->_count;
    unsigned int* entry = (unsigned int*)entries->_data;
    for (int i = 0; i < count; i++) {
        entry[i] = D_003F02B0;
    }
    _count = 0;
    int i = 0;
    while (i < oldCount) {
        if (oldEntry[0] != 0) {
            vfunc74(oldEntry[0], oldEntry[1]);
        }
        i += 2;
        oldEntry += 2;
    }
    return D_0042B270;
}

extern "C" void func_00150E90(igMemoryDirEntry* entry, igMetaField* type) {
    entry->_memType = type;
    if (type) {
        int i;
        __internalObjectList* list = D_00470AE8;
        int count = list->_count;
        for (i = 0; i < count; i++) {
            if (list->_data[i] == type) {
                entry->_memTypeIndex = i;
                return;
            }
        }
    }
}

bool igMemoryDirEntry::vfunc98() {
    return func_00160B00(_memType, igRefMetaField::_Meta);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc6C__16igMemoryDirEntryFP9igIGBFile);

void igMemoryDirEntry::vfunc94(igIGBFile* file) {
    int chunkSize = file->_chunkSize;
    int place = file->_memoryBufferPlace;
    int copied = file->_memoryBytesCopied;
    int remaining = file->_bytesRemainingInChunk;
    char* chunk = file->_chunk;
    int size = _memSize;
    igMetaField* type = _memType;
    int typeSize = type->_size;
    int count = size / typeSize;
    int elements;
    int done;
    char* src;
    int n;
    if (type->isNotOfType(igRefMetaField::_Meta) && file->_endianSwap) {
        type->vfuncC8(_ref, count);
    }
    elements = 0;
    done = 0;
    src = (char*)_ref;
    while (done < size) {
        n = size - done;
        n = n < remaining ? n : remaining;
        if (func_00160B00(type, igRefMetaField::_Meta)) {
            int i;
            char* dst;
            int k = n / typeSize;
            elements = count - elements;
            elements = elements < k ? elements : k;
            dst = chunk + place;
            for (i = 0; i < elements; i++) {
                type->vfuncC0(src + i * typeSize, dst + i * typeSize, file, file->_endianSwap);
            }
        } else {
            memcpy(chunk + place, src, n);
        }
        src += n;
        place = (place + n) % chunkSize;
        remaining -= n;
        done += n;
        if (remaining == 0) {
            copied += chunkSize * file->_file->vfunc6C(chunk, chunkSize, 1);
            remaining = file->_memoryRefBufferSize - copied;
            remaining = remaining < chunkSize ? remaining : chunkSize;
            chunkSize = remaining;
        }
    }
    if (chunkSize != 0) {
        n = ((place + 3) & ~3) % chunkSize;
        remaining -= n - place;
        if (n < place) {
            copied += chunkSize * file->_file->vfunc6C(chunk, chunkSize, 1);
            remaining = file->_memoryRefBufferSize - copied;
            remaining = remaining < chunkSize ? remaining : chunkSize;
            chunkSize = remaining;
        }
        if (type->isNotOfType(igRefMetaField::_Meta) && file->_endianSwap) {
            type->vfuncC8(_ref, count);
        }
        file->_memoryBytesCopied = copied;
        file->_bytesRemainingInChunk = remaining;
        file->_memoryBufferPlace = n;
        file->_chunkSize = chunkSize;
    }
}

void igMemoryDirEntry::vfunc8C(igIGBFile* file) {
    file->_memoryRefCount++;
    file->_memoryRefBufferSize += (_memSize + 3) & ~3;
}

/* Shares memory entries through the file's entry pool: the pool holds, at the entry class's
   meta index, a list of the entries met so far; an entry of the same memory type index, size
   and counting is returned in place of this one, else this one is added and returned. */
igDirEntry* igMemoryDirEntry::vfunc60(igIGBFile* file) {
    igRef<igObjectList> pool = file->_entryPool;
    if (!pool) {
        return this;
    }
    int i;
    int index = getMeta()->_index;
    if (pool->_count <= index) {
        func_00161BB0(pool, index + 1);
        pool->setObject(index, NULL);
    }
    igRef<igObjectList> list = igDynamicCast<igObjectList>(((igObject**)pool->_data)[index]);
    if (!list) {
        list.instantiate(file->_temporaryMemoryPool);
        pool->setObject(index, list);
    }
    int count = list->_count;
    _index = -1;
    igObjectList* entries = list;
    for (i = 0; i < count; i++) {
        igMemoryDirEntry* entry = ((igMemoryDirEntry**)entries->_data)[i];
        if (entry->_memTypeIndex == _memTypeIndex && entry->_memSize == _memSize && entry->_refCounted == _refCounted) {
            return entry;
        }
    }
    func_00161B00(entries, this);
    return this;
}

igMetaObject* igMemoryDirEntry::getMeta() {
    return _Meta;
}

void igMemoryDirEntry::vfunc7C(igIGBFile* file) {
    int done = 0;
    int size = _memSize;
    char* dst = (char*)_ref;
    int chunkSize = file->_chunkSize;
    int place = file->_memoryBufferPlace;
    int copied = file->_memoryBytesCopied;
    int remaining = file->_bytesRemainingInChunk;
    char* chunk = file->_chunk;
    int old;
    while (done < size) {
        int n;
        if (remaining == 0) {
            if (file->_memoryRefBufferSize < chunkSize + copied) {
                chunkSize = file->_memoryRefBufferSize - copied;
            }
            copied += chunkSize * file->_file->vfunc64(chunk, chunkSize, 1);
            remaining = chunkSize;
        }
        n = size - done;
        n = n < remaining ? n : remaining;
        memcpy(dst, chunk + place, n);
        place = (place + n) % chunkSize;
        dst += n;
        remaining -= n;
        done += n;
    }
    old = place;
    if (chunkSize > 0) {
        place = ((place + 3) & ~3) % chunkSize;
    }
    remaining -= place - old;
    if (place < old) {
        remaining = 0;
    }
    file->_chunkSize = chunkSize;
    file->_memoryBufferPlace = place;
    file->_memoryBytesCopied = copied;
    file->_bytesRemainingInChunk = remaining;
}

void igMemoryDirEntry::vfunc80(bool useTypeMeta) {
}

void igMemoryDirEntry::vfunc74(igIGBFile* file) {
    vfunc78(file);
}

void igMemoryDirEntry::vfunc78(igIGBFile* file) {
    igMetaField* type = ((igMetaField**)file->_metaFieldListInFile->_data)[_memTypeIndex];
    _memType = type;
    if (type->isNotOfType(igRefMetaField::_Meta) && file->_endianSwap) {
        type->vfuncC8(_ref, _memSize / type->_size);
    }
    if (func_00160B00(type, igRefMetaField::_Meta)) {
        int size;
        int count;
        char* data;
        bool saved;
        bool isObjectRef;
        int i;
        size = type->_size;
        data = (char*)_ref;
        count = _memSize / size;
        saved = false;
        isObjectRef = func_00160B00(type, igObjectRefMetaField::_Meta);
        if (isObjectRef) {
            saved = ((igObjectRefMetaField*)type)->_refCounted;
            ((igObjectRefMetaField*)type)->_refCounted = _refCounted;
        }
        for (i = 0; i < count; i++) {
            type->vfuncC4(data + i * size, data + i * size, file, file->_endianSwap);
        }
        if (isObjectRef) {
            ((igObjectRefMetaField*)type)->_refCounted = saved;
        }
    }
}

extern "C" void func_00151AD0() {
    D_00470A88 = igMemoryFileEntryList::instantiateFromPool(func_001523F0());
}

extern "C" void func_00151B00() {
    igObjectRef::release(D_00470A88);
    D_00470A88 = NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00151B50);

extern "C" void func_00151C10(const char* name, void** buffer, int* size) {
    *buffer = NULL;
    *size = 0;
    if (D_00470A88) {
        igMemoryFileEntry* entry = (igMemoryFileEntry*)func_00161F90(D_00470A88, igNamedObject_k_name, name);
        if (entry) {
            *buffer = entry->_buffer;
            *size = entry->_size;
        }
    }
}

extern "C" int func_00161DD0(igObjectList* list, igObject* item, int start);

extern "C" void func_00151C80(const char* name) {
    if (D_00470A88) {
        igObject* entry = func_00161F90(D_00470A88, igNamedObject_k_name, name);
        if (entry) {
            func_00161DD0(D_00470A88, entry, 0);
        }
    }
}

igResult igMemoryFile::vfunc54(OpenMode mode) {
    if (_bIsOpen) {
        return D_0042B270;
    }
    if (mode == kDefaultOpenMode) {
        mode = _openMode;
    }
    switch (mode) {
    case kWrite:
    case kAppend:
    case kReadWrite:
    case kWriteBinary:
    case kAppendBinary:
        return D_0042B278;
    default:
        return D_0042B278;
    case kRead:
    case kReadBinary:
        void* buffer;
        int size;
        func_00151C10(_fileName._string, &buffer, &size);
        if (buffer == NULL) {
            return D_0042B278;
        }
        _iSeekPosition = 0;
        _buffer = buffer;
        _iBufferSize = size;
        _bIsOpen = true;
        _fileHandle = buffer;
        return D_0042B270;
    }
}

void igMemoryFile::vfunc58() {
    _bIsOpen = false;
}

extern "C" char D_00429AE8[];
extern "C" char D_0042A038[];
igFile* igMemoryFile::vfunc5C(const char* name, const char* mode) {
    bool opened;
    func_00145E90(this, name);
    if (strcmp(mode, D_00429AE8) == 0) {
        opened = vfunc54(kRead) == D_0042B270;
    } else if (strcmp(mode, D_0042A038) == 0) {
        opened = vfunc54(kReadBinary) == D_0042B270;
    } else {
        return NULL;
    }
    return opened ? this : NULL;
}

void igMemoryFile::vfunc60() {
    vfunc58();
}

int igMemoryFile::vfunc64(void* buffer, int size, int count) {
    if (!_bIsOpen) {
        return -1;
    }
    int bytes = size * count;
    int available = _iBufferSize - _iSeekPosition;
    if (available < bytes) {
        bytes = available;
    }
    if (bytes <= 0) {
        return 0;
    }
    memcpy(buffer, (char*)_buffer + _iSeekPosition, bytes);
    _iSeekPosition += bytes;
    return bytes / size;
}

int igMemoryFile::vfunc6C(const void* buffer, int size, int count) {
    return -1;
}

int igMemoryFile::vfunc70(const char* format, ...) {
    return -1;
}

int igMemoryFile::vfunc74(const char* format, ...) {
    return -1;
}

int igMemoryFile::vfunc78() {
    return 0;
}

int igMemoryFile::vfunc7C() {
    if (!_bIsOpen) {
        return -1;
    }
    int position = _iSeekPosition;
    if (_iBufferSize - position <= 0) {
        return -1;
    }
    char c = ((char*)_buffer)[position];
    _iSeekPosition = position + 1;
    return c;
}

int igMemoryFile::putc(int c) {
    return -1;
}

char* igMemoryFile::gets(char* buffer, int size) {
    return NULL;
}

int igMemoryFile::puts(const char* s) {
    return -1;
}

/* Seek: whence 0 from the start, 1 from the position, 2 from the end; -1 outside the buffer. */
int igMemoryFile::vfunc90(int offset, int whence) {
    switch (whence) {
    case 0:
        _iSeekPosition = offset;
        break;
    case 1:
        _iSeekPosition += offset;
        break;
    case 2:
        _iSeekPosition = _iBufferSize + offset;
        break;
    }
    if (_iSeekPosition < 0) {
        return -1;
    }
    return _iSeekPosition > _iBufferSize ? -1 : 0;
}

int igMemoryFile::vfunc94() {
    return _iSeekPosition;
}

int igMemoryFile::vfunc80(int c) {
    return -1;
}

void* igMemoryPool::operator new(size_t size, int extra, igMemoryPool* pool) {
    return malloc(extra + size);
}

void igMemoryPool::operator delete(void* object) {
    free(object);
}

bool igMemoryPool::vfunc54(unsigned int size, int reason) {
    if (D_00470A90) {
        return D_00470A90(this, size, reason);
    }
    return reason == 4;
}

void igMemoryPool::vfunc28() {
    func_00152400();
}

void igMemoryPool::vfunc2C() {
    func_001524F0(this);
}

extern "C" igMemoryPool* func_00152170() {
    return D_00470AA8;
}

extern "C" void func_00152180(igMemoryPool* pool) {
    igMemoryPool* current = D_00470AA8;
    if (current && current != pool) {
        igObjectRef::release(current);
    }
    D_00470AA8 = pool;
}

extern "C" void func_001521F0(igMemoryDictionary* dictionary) {
    igMemoryDictionary* current = D_00470AC0;
    if (current != dictionary) {
        if (current) {
            D_00470AC0 = NULL;
            current->vfunc60();
            igObjectRef::release(current);
        }
        D_00470AC0 = dictionary;
    }
}

extern "C" igResult func_00152280(void* block, igMemoryPool** pool) {
    if (D_00470AC0) {
        unsigned int index;
        if (D_00470AC0->vfunc70((unsigned int)block, &index) == D_0042B270) {
            *pool = func_00152790(index);
            if (*pool) {
                return D_0042B270;
            }
        }
    }
    *pool = NULL;
    return D_0042B278;
}

extern "C" igResult func_00152320(void* block, igMemoryPool* pool) {
    if (D_00470AC0) {
        return D_00470AC0->vfunc74((unsigned int)block, pool->vfunc154());
    }
    return D_0042B278;
}

extern "C" igResult func_001523A0(void* block, igMemoryPool* pool) {
    if (D_00470AC0) {
        return D_00470AC0->vfunc78((unsigned int)block);
    }
    return D_0042B278;
}

extern "C" igMemoryPool* func_001523F0() {
    return func_00159600(3);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152400);

extern "C" int func_0015AA70(igMemoryPoolArray* array, igMemoryPool* pool);

extern "C" void func_001524F0(igMemoryPool* pool) {
    if (!pool->vfunc6C()) {
        int index = func_0015AA70(D_00470AB0, pool);
        if (index >= 0) {
            D_00470AB0->_data[index] = NULL;
        }
    } else {
        int index = func_0015AA70(D_00470AB8, pool);
        if (index >= 0) {
            D_00470AB8->_data[index] = NULL;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00152580);

igResult igMemoryPool::vfunc15C(void* block, igMemoryPool* pool) {
    return D_0042B278;
}

bool igMemoryPool::vfunc160(igMemoryPool* other) {
    return false;
}

int igMemoryPool::vfunc164(void* block) {
    return -1;
}

int igMemoryPool::vfunc154() {
    return func_00152700(this);
}

void igMemoryPool::vfunc158(int arg) {
}

extern "C" int func_00152700(igMemoryPool* pool) {
    if (D_00470908->_poolsReady && !pool->vfunc6C()) {
        return func_0015AA70(D_00470AB0, pool) << 1;
    }
    if (D_00470908->_poolsReady) {
        return (func_0015AA70(D_00470AB8, pool) << 1) | 1;
    }
    return 0;
}

extern "C" igMemoryPool* func_00152790(int index) {
    if (index & 1) {
        return D_00470AB8->_data[index >> 1];
    }
    return D_00470AB0->_data[index >> 1];
}

igResult igMemoryPool::vfuncA4(unsigned int size) {
    return D_0042B278;
}

unsigned int igMemoryPool::vfuncA8() {
    return 0;
}

igResult igMemoryPool::vfuncAC(igMemoryPoolInfo* info) {
    if (info->_maxSize) {
        vfunc9C(info->_maxSize);
    }
    return D_0042B270;
}

void igMemoryPool::vfunc148(const char* title) {
    if (title && *title) {
        func_00164010(D_004294F0, title);
        func_00164260();
    }
    func_00164010(D_0042A150, (int)vfuncB4(), (int)vfuncB8(), (int)vfuncA0());
    func_00164260();
}

bool igMemoryPool::vfunc64() {
    return 0;
}

bool igMemoryPool::vfunc68() {
    bool result = false;
    int i;
    for (i = D_00470AB8->_count - 1; i >= 0; i--) {
        igMemoryPool* pool = D_00470AB8->_data[i];
        if (pool && pool->vfunc7C() && pool->vfunc64()) {
            result = true;
        }
    }
    for (i = D_00470AB0->_count - 1; i >= 0; i--) {
        igMemoryPool* pool = D_00470AB0->_data[i];
        if (pool && pool->vfunc7C() && pool->vfunc64()) {
            result = true;
        }
    }
    return result;
}

void* igMemoryPool::vfuncF0(unsigned int size) {
    return vfuncC4(size);
}

char* igMemoryPool::vfuncDC(const char* string) {
    char* copy = (char*)vfuncC4(strlen(string) + 1);
    strcpy(copy, string);
    return copy;
}

char* igMemoryPool::vfuncE0(const char* string, unsigned short alignment) {
    char* copy = (char*)alloc(strlen(string) + 1, alignment);
    strcpy(copy, string);
    return copy;
}

igEventTracker* igMemoryPool::vfunc14C() {
    return NULL;
}

void igMemoryPool::vfunc150(igEventTracker* tracker) {
    if (tracker) {
        igRef<igEventTracker>::release(tracker);
    }
}

extern "C" int D_003F02B8;

extern "C" void func_00152B70(int mask) {
    D_003F02B8 = mask;
}

void igMemoryPool::vfuncF8(igEventRecord* record, unsigned int mask, int depth) {
    if (mask == 0 || (mask & D_003F02B8) != 0) {
        igEventTracker* tracker = vfunc14C();
        if (tracker != NULL) {
            tracker->vfunc60(record, depth + 1);
        }
    }
}

void* igMemoryPool::vfuncFC(unsigned int mask, const char* x2C, const char* x38, const char* x40, int x44, int depth) {
    void* block = vfuncC0();
    if (block != NULL) {
        igEventRecord record(1, block, func_0014F670(block), vfunc90(), x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return block;
}

void* igMemoryPool::vfunc100(unsigned int size, unsigned int mask, const char* x2C, const char* x38, const char* x40, int x44,
                             int depth) {
    void* block = vfuncC4(size);
    if (block != NULL) {
        igEventRecord record(1, block, size, vfunc90(), x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return block;
}

void* igMemoryPool::vfunc104(unsigned int size, unsigned short alignment, unsigned int mask, const char* x2C,
                             const char* x38, const char* x40, int x44, int depth) {
    void* block = alloc(size, alignment);
    if (block != NULL) {
        igEventRecord record(1, block, size, alignment, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return block;
}

void* igMemoryPool::vfunc108(unsigned int count, unsigned int size, unsigned int mask, const char* x2C, const char* x38,
                             const char* x40, int x44, int depth) {
    void* block = vfuncCC(count, size);
    if (block != NULL) {
        igEventRecord record(1, block, count * size, vfunc90(), x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return block;
}

void* igMemoryPool::vfunc10C(unsigned int count, unsigned int size, unsigned short alignment,
                             unsigned int mask, const char* x2C, const char* x38, const char* x40, int x44, int depth) {
    void* block = vfuncD0(count, size, alignment);
    if (block != NULL) {
        igEventRecord record(1, block, count * size, alignment, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return block;
}

void* igMemoryPool::vfunc110(void* block, unsigned int size, unsigned int mask, const char* x2C, const char* x38,
                             const char* x40, int x44, int depth) {
    if (block != NULL) {
        igEventRecord record(3, block, func_0014F670(block), vfunc90(), x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    block = vfuncD4(block, size);
    if (block != NULL) {
        igEventRecord record(1, block, size, vfunc90(), x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return block;
}

void* igMemoryPool::vfunc114(void* block, unsigned int size, unsigned short alignment, unsigned int mask,
                             const char* x2C, const char* x38, const char* x40, int x44, int depth) {
    if (block != NULL) {
        igEventRecord record(3, block, func_0014F670(block), 0, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    block = vfuncD8(block, size, alignment);
    if (block != NULL) {
        igEventRecord record(1, block, size, alignment, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return block;
}

char* igMemoryPool::vfunc118(const char* string, unsigned int mask, const char* x2C, const char* x38, const char* x40, int x44,
                             int depth) {
    char* copy = vfuncDC(string);
    if (copy != NULL) {
        igEventRecord record(1, copy, strlen(string) + 1, vfunc90(), x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return copy;
}

char* igMemoryPool::vfunc11C(const char* string, unsigned short alignment, unsigned int mask, const char* x2C,
                             const char* x38, const char* x40, int x44, int depth) {
    char* copy = vfuncE0(string, alignment);
    if (copy != NULL) {
        igEventRecord record(1, copy, strlen(string) + 1, alignment, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return copy;
}

igResult igMemoryPool::vfunc120(unsigned short count, unsigned int* sizes, void** blocks,
                                unsigned int mask, const char* x2C, const char* x38, const char* x40, int x44, int depth) {
    igResult result = vfuncE4(count, sizes, blocks);
    if (count && sizes && blocks && result == D_0042B270) {
        void* first = blocks[0];
        unsigned int total = 0;
        for (unsigned int i = 0; i < count; i++) {
            total += sizes[i];
        }
        igEventRecord record(1, first, total, vfunc90(), x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return result;
}

igResult igMemoryPool::vfunc124(unsigned short count, unsigned int* sizes, void** blocks,
                                unsigned short* alignments, unsigned int mask, const char* x2C, const char* x38, const char* x40,
                                int x44, int depth) {
    igResult result = vfuncE8(count, sizes, blocks, alignments);
    if (count && sizes && blocks && result == D_0042B270) {
        void* first = blocks[0];
        unsigned int total = 0;
        for (unsigned int i = 0; i < count; i++) {
            total += sizes[i];
        }
        igEventRecord record(1, first, total, 0, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return result;
}

void igMemoryPool::vfunc128(unsigned int count, void** blocks, unsigned int mask, const char* x2C, const char* x38,
                            const char* x40, int x44, int depth) {
    vfuncEC(count, blocks);
    if (count != 0 && blocks != NULL) {
        void* first = blocks[0];
        unsigned int total = 0;
        for (unsigned int i = 0; i < count; i++) {
            if (blocks[i] != NULL) {
                total += func_0014F670(blocks[i]);
            }
        }
        igEventRecord record(3, first, total, 0, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
}

void* igMemoryPool::vfunc12C(unsigned int size, unsigned int mask, const char* x2C, const char* x38, const char* x40, int x44,
                             int depth) {
    void* block = vfuncF0(size);
    if (block != NULL) {
        igEventRecord record(1, block, size, vfunc90(), x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    return block;
}

void igMemoryPool::vfunc130(void* block, unsigned int mask, const char* x2C, const char* x38, const char* x40, int x44,
                            int depth) {
    if (block != NULL) {
        igEventRecord record(3, block, 0, 0, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    vfuncF4(block);
}

void igMemoryPool::vfunc134(void* block, unsigned int mask, const char* x2C, const char* x38, const char* x40, int x44,
                            int depth) {
    if (block != NULL) {
        igEventRecord record(3, block, 0, 0, x2C, NULL, NULL, x38, x40, x44);
        vfuncF8(&record, mask, depth + 1);
    }
    vfuncF4(block);
}

extern "C" void func_0015AAC0(igMemoryPoolArray* array, igMemoryPool* pool);
extern "C" igMemoryPool* D_00470A98;

extern "C" void func_00153C90(igMemoryPool* pool) {
    pool->vfunc168();
    pool->vfunc70();
    D_00470AB0 = new igMemoryPoolArray;
    func_0015AAC0(D_00470AB0, pool);
    pool->_countBytes._poolIndex = 0;
    D_00470AB8 = new igMemoryPoolArray;
    D_00470A98 = pool;
    D_00470AA0 = pool;
}

extern "C" void func_00153D40(igMemoryPool* pool) {
    delete D_00470AB0;
    delete D_00470AB8;
    D_00470AB0 = NULL;
    D_00470AB8 = NULL;
    pool->vfunc16C();
}

void igMemoryPool::vfunc168() {
}

void igMemoryPool::vfunc16C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153DC0);

igResult igMemoryPool::vfunc80(bool enable) {
    return D_0042B278;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00153F90);

/* The pool of record index, made through slot 0xC4 when the record asks for it (bit 26); NULL
   past the 40 records. */
extern "C" igMemoryPool* func_00154050(igNamedPoolTable* table, int index) {
    igMemoryPool* pool = NULL;
    if (index >= 0 && index < 40) {
        pool = table->_records[index]._key;
        if (pool == NULL && (table->_records[index]._flags8C & 0x4000000)) {
            table->vfuncC4(index, 1);
            pool = table->_records[index]._key;
            if (pool != NULL && !pool->vfunc7C()) {
                pool->vfunc70();
            }
        }
    }
    return pool;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154110);

/* Sets record index's pool (counted), letting slot 0xC8 drop the old one first; the table's
   used count grows past index. */
extern "C" void func_00154220(igNamedPoolTable* table, int index, igMemoryPool* pool) {
    if (index >= 0 && index < 40) {
        if (table->_records[index]._key != NULL && table->_records[index]._key == pool) {
            return;
        }
        if (table->_records[index]._key != NULL) {
            table->vfuncC8(index);
        }
        table->_records[index]._key = pool;
        if (pool != NULL) {
            igObjectRef::addRef(pool);
            if (index >= table->_unknown08) {
                table->_unknown08 = index + 1;
            }
        }
    }
}

const char* igNamedPoolTable::vfunc60(int index) {
    if (index >= 0 && index < 40) {
        return _records[index]._name;
    }
    return D_00427ED0;
}

const char* igNamedPoolTable::vfunc64(igMemoryPool* key) {
    if (key != NULL) {
        for (int i = 0; i < 40; i++) {
            if (_records[i]._key == key) {
                return _records[i]._name;
            }
        }
    }
    return D_00427ED0;
}

void igNamedPoolTable::vfunc68(int index, const char* name) {
    if (index >= 0 && index < 40) {
        igNamedPoolRecord* record = &_records[index];
        strncpy(record->_name, name, 0x7F);
        record->_name[0x7F] = 0;
        if (record->_object84 != NULL) {
            func_0015EC00(record->_object84, name);
        }
    }
}

int igNamedPoolTable::vfunc6C(const char* name) {
    if (name != NULL && name[0] != 0) {
        for (int i = 0; i < 40; i++) {
            if (strcmp(_records[i]._name, name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154480);

int igNamedPoolTable::vfunc74(igMemoryPool* key) {
    if (key != NULL) {
        for (int i = 0; i < 40; i++) {
            if (key == _records[i]._key) {
                return i;
            }
        }
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001545E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001546F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00154800);

extern "C" int func_001596C0(igMemoryPoolContextInfo* info);
extern "C" igMemoryPoolInfo* func_001596D0(igMemoryPoolContextInfo* info, int index);
/* igNamedPoolTable slot 0x84: stores every pool info of info into the record its handle name
   finds (slot 0x70), through slot 0x8C; fails when one of them fails. Makes the table's context
   info first when it has none. */
extern "C" igResult func_00154920(igNamedPoolTable* table, igMemoryPoolContextInfo* info, int apply) {
    int count;
    int i;
    igMemoryPoolInfo* item;
    igResult result;

    count = func_001596C0(info);
    result = D_0042B270;
    if (table->_contextInfo == NULL) {
        table->_contextInfo.instantiate(func_00160E30(table));
    }
    for (i = 0; i < count; i++) {
        if ((item = func_001596D0(info, i)) != NULL) {
            if (table->vfunc8C(table->vfunc70(item->_handleName._string), item, apply) == D_0042B278) {
                result = D_0042B278;
            }
        }
    }
    return result;
}

extern "C" char D_0042A370[]; /* "kIGMemoryPoolHandle%s" */
extern "C" const char* D_003F02C0[];

/* Copies record index's pool info (name, aliasing, sizes, options) into info; the size comes
   from the live arena pool when it is larger. */
igResult igNamedPoolTable::vfunc88(int index, igMemoryPoolInfo* info) {
    igResult result = D_0042B270;
    if (index >= 0 && index < 40) {
        igNamedPoolRecord* record = &_records[index];
        func_0015EC00(info, record->_name);
        if (record->_object84 != NULL) {
            info->_aliasedTo = record->_object84->_aliasedTo._string;
            igMemoryPool* pool = _records[index]._key;
            if (pool != NULL) {
                if (func_00160B00(pool, igArenaMemoryPool::_Meta) && pool->vfuncA8()) {
                    if (((igArenaMemoryPool*)pool)->vfunc174() > pool->vfuncA8()) {
                        record->_object84->_size = ((igArenaMemoryPool*)pool)->vfunc174();
                    }
                }
                if (pool->vfunc88()) {
                    record->_object84->_size = pool->vfunc88();
                }
            }
            info->_size = record->_object84->_size;
            info->_maxSize = record->_object84->_maxSize;
            info->_address = record->_object84->_address;
            info->_class = record->_object84->_class._string;
            info->_arenaType = record->_object84->_arenaType._string;
            info->_source = record->_object84->_source._string;
            info->_scope = record->_object84->_scope._string;
            info->_debugOptions = record->_object84->_debugOptions._string;
            info->_releaseOptions = record->_object84->_releaseOptions._string;
            info->_debugChecking = record->_object84->_debugChecking._string;
            info->_releaseChecking = record->_object84->_releaseChecking._string;
            info->_debugMessages = record->_object84->_debugMessages._string;
            info->_releaseMessages = record->_object84->_releaseMessages._string;
        }
        char buffer[0x80];
        sprintf(buffer, D_0042A370, D_003F02C0[index]);
        info->_handleName = buffer;
    } else {
        result = D_0042B278;
    }
    return result;
}

extern "C" igMemoryPoolInfo* func_00159850(igMemoryPoolContextInfo* info, const char* name);
extern "C" igMemoryPoolInfo* func_00159910(igMemoryPoolContextInfo* info, const char* handleName);
extern "C" void func_001596F0(igMemoryPoolContextInfo* info, igMemoryPoolInfo* item);

/* Slot 0x8C, the reverse of vfunc88 (slot 0x88): stores info into record index (-1 appends a record at the
   count, named after its default handle), finding or making the record's pool info in the
   context info and copying info's fields into it; create makes the record's pool (slot 0xC4). */
igResult igNamedPoolTable::vfunc8C(int index, igMemoryPoolInfo* info, int create) {
    igResult result = D_0042B270;
    if (index == -1) {
        index = this->_unknown08;
        if (index < 40) {
            info->_handleName = D_003F02C0[index];
            this->_unknown08++;
        }
    } else if (index >= this->_unknown08) {
        this->_unknown08 = index + 1;
    }
    if (index >= 0 && index < 40) {
        igNamedPoolRecord* record = &this->_records[index];
        strncpy(record->_name, info->_name._string ? info->_name._string : D_0042F108, 0x7F);
        record->_name[0x7F] = 0;
        record->_object84 = func_00159850(this->_contextInfo, info->_name._string ? info->_name._string : D_0042F108);
        if (record->_object84 == NULL) {
            record->_object84 = func_00159910(this->_contextInfo, info->_handleName._string);
        }
        if (record->_object84 == NULL) {
            record->_object84 = igMemoryPoolInfo::instantiateFromPool(func_00159600(3));
            func_001596F0(this->_contextInfo, record->_object84);
        }
        if (record->_object84 != info) {
            record->_object84->setAliasedTo(info->_aliasedTo._string);
            record->_object84->_size = info->_size;
            record->_object84->_maxSize = info->_maxSize;
            record->_object84->_address = info->_address;
            record->_object84->setClass(info->_class._string);
            record->_object84->setArenaType(info->_arenaType._string);
            record->_object84->setSource(info->_source._string);
            record->_object84->setScope(info->_scope._string);
            record->_object84->setDebugOptions(info->_debugOptions._string);
            record->_object84->setReleaseOptions(info->_releaseOptions._string);
            record->_object84->setDebugChecking(info->_debugChecking._string);
            record->_object84->setReleaseChecking(info->_releaseChecking._string);
            record->_object84->setDebugMessages(info->_debugMessages._string);
            record->_object84->setReleaseMessages(info->_releaseMessages._string);
        }
        if (create) {
            if (this->vfuncC4(index, 0) == D_0042B278) {
                result = D_0042B278;
            }
        }
    } else {
        result = D_0042B278;
    }
    return result;
}

void igNamedPoolTable::vfunc90(int flags) {
    _flags = flags;
}

void igNamedPoolTable::vfunc94() {
    igNamedPoolRecord* record = _records;
    for (int i = 0; i < 40; i++, record++) {
        if (record->_key != NULL) {
            record->_key->vfunc70();
        }
    }
    vfunc90(_flags | 8);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155950);

void igNamedPoolTable::vfunc9C() {
    igNamedPoolRecord* record = _records;
    for (int i = 0; i < 40; i++, record++) {
        igMemoryPool* pool = record->_key;
        if (pool != NULL && (pool->_refCount & 0x7FFFFF) == 1) {
            pool->vfunc74();
        }
    }
}

void igNamedPoolTable::vfunc44() {
    vfuncBC();
    vfuncD0();
    for (int i = 39; i >= 0; i--) {
        vfuncC8(i);
    }
    memset(_records, 0, sizeof(_records));
    vfuncAC();
}

void igNamedPoolTable::vfunc30(bool reset) {
    memset(_records, 0, sizeof(_records));
    vfuncAC();
    igObject::vfunc30(reset);
}

void igNamedPoolTable::vfunc0C() {
    igObject::vfunc0C();
    for (int i = 39; i >= 0; i--) {
        vfuncC8(i);
    }
    memset(_records, 0, sizeof(_records));
}

extern "C" igResult func_00159400(igNamedPoolTable* table);
extern "C" void func_00153C90(igMemoryPool* pool);
extern "C" const char* D_00470928; /* the main pool's kind name (NULL for the default) */
extern "C" char D_00428F20[];
extern "C" char D_004291B0[];

/* Pushes table, makes the ark core's main pool (an igArenaMemoryPool unless the kind names
   igMallocMemoryPool's), which also becomes the meta object pool, and enters it in table as
   pools 0 and 3. */
extern "C" void func_00155C00(igNamedPoolTable* table) {
    func_00159400(table);
    if (D_00470928) {
        if (strcmp(D_00470928, D_00428F20) == 0) {
            D_00470908->_unknown30 = new (0, D_00470AA0) igArenaMemoryPool;
        } else if (strcmp(D_00470928, D_004291B0) == 0) {
            D_00470908->_unknown30 = new (0, D_00470AA0) igMallocMemoryPool;
        } else {
            D_00470908->_unknown30 = new (0, D_00470AA0) igArenaMemoryPool;
        }
    } else {
        D_00470908->_unknown30 = new (0, D_00470AA0) igArenaMemoryPool;
    }
    func_00153C90(D_00470908->_unknown30);
    D_00470908->_metaObjectPool = D_00470908->_unknown30;
    table->vfunc5C(0, D_00470908->_unknown30);
    table->vfunc5C(3, D_00470908->_metaObjectPool);
}

extern "C" void func_00155DF0() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155E00);

extern "C" const char* D_003F02C0[];
extern "C" void func_00155F20(igNamedPoolTable* table) {
    for (int i = 0; i < 40; i++) {
        strncpy(table->_records[i]._name, D_003F02C0[i], 0x7F);
        table->_records[i]._name[0x7F] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00155FA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001567F0);

extern "C" void func_001596F0(igMemoryPoolContextInfo* info, igMemoryPoolInfo* item);
extern "C" void func_00159790(igMemoryPoolContextInfo* info);
extern "C" bool func_00166100(igRegistry* registry, int section, const char* name, int* value,
                             int defaultValue, int create);
extern "C" const char* D_003F02CC; /* D_003F02C0[3]: the splitter starts a label there */
extern "C" const char D_0042A4D0[];
extern "C" const char D_0042A4E0[];
extern "C" const char D_0042A4F8[];
extern "C" const char D_0042A500[];
extern "C" const char D_0042A510[];
/* Rebuilds the pool table's context info: an igMemoryPoolInfo per named pool (the first 24),
   then the registry's section over them when one is given. */
extern "C" igResult func_001568F0(igNamedPoolTable* table, igRegistry* registry, const char* section) {
    int i;
    igMemoryPoolInfo* info;
    igNamedPoolRecord* record = table->_records;
    if (table->_contextInfo) {
        func_00159790(table->_contextInfo);
        table->_contextInfo = NULL;
    }
    table->_contextInfo.instantiate(func_00159600(3));
    for (i = 0; i < 24; i++) {
        info = igMemoryPoolInfo::instantiateFromPool(func_00159600(3));
        func_0015EC00(info, table->vfunc60(i));
        info->_handleName = D_003F02C0[i];
        switch (i) {
        case 5: {
            int size;
            func_00166100(D_00470908->_registry, 2, D_0042A4D0, &size, 0, 0);
            func_00166100(D_00470908->_registry, 2, D_0042A4E0, &size, size, 0);
            if (size) {
                if (size > 0x4000) {
                    size = 0x4000;
                }
                info->_address = 0x70000000;
                info->_size = 0x4000;
                info->_arenaType = D_0042A4F8;
                info->_source = D_0042A500;
                info->_size = size;
            } else {
                info->_aliasedTo = D_003F02C0[0];
            }
            break;
        }
        case 1:
        case 4:
            info->_aliasedTo = D_003F02CC;
            break;
        default:
            info->_aliasedTo = D_003F02C0[0];
            break;
        }
        if (!info->_scope._string || !info->_scope._string[0]) {
            info->_scope = D_0042A510;
        }
        func_001596F0(table->_contextInfo, info);
        record->_object84 = info;
        record++;
    }
    if (registry && section && *section) {
        table->_contextInfo->vfunc5C(registry, section);
    }
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00156E70);

extern "C" igResult func_00156F00() {
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00156F10);

/* igNamedPoolTable slot 0xC8: takes record index's pool out of the table; when the table held its
   last reference, the pool is shut down and its block freed (bit 0 of _flags88) or unmapped (bit 1). */
extern "C" void func_001575E0(igNamedPoolTable* table, int index) {
    igNamedPoolRecord* record;
    igMemoryPool* pool;
    igMemoryPool* owner;
    void* block;
    void* address;
    int size;

    if (index >= 0 && index < 40) {
        record = &table->_records[index];
        pool = record->_key;
        if (pool != NULL) {
            record->_key = NULL;
            if ((pool->_refCount & 0x7FFFFF) == 1) {
                if (pool->vfuncB4()) {
                    pool->vfunc148(NULL);
                }
                pool->vfunc78();
                if (record->_flags88 & 1) {
                    record->_flags88 &= ~1;
                    block = pool->vfunc60();
                    if (block != NULL) {
                        pool->init(NULL, 0, false);
                        owner = func_00152580(block);
                        if (owner != NULL) {
                            igRef<igObject>::release(owner);
                            func_0014F610(block);
                        }
                    }
                } else if (record->_flags88 & 2) {
                    record->_flags88 &= ~2;
                    address = pool->vfunc60();
                    if (address != NULL) {
                        size = pool->vfunc88();
                        pool->init(NULL, 0, false);
                        D_00470B60->vfunc2C(address, size);
                    }
                }
            }
            igRef<igObject>::release(pool);
            if (index == table->_unknown08 + 1) {
                table->_unknown08 = index;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00157810);

extern "C" int func_00158180(const char** a, const char** b) {
    return strcmp(*a, *b);
}

#ifdef NON_MATCHING
/* (alch440) 3 diff lines: the type-count loop keeps its entry test in the target, and the
   null-tracker branch jumps past the second test (docs/hard-functions.md). */
extern "C" void qsort(void* base, size_t count, size_t size, int (*compare)(const void*, const void*));
extern "C" int func_0016C620(igStringTable* table);
extern "C" int func_0016CA40(igStringTable* table, int offset);
extern "C" char D_0042A820[];
extern "C" char D_0042A878[];
extern "C" char D_0042A880[];
extern "C" char D_0042A8A0[];
extern "C" char D_0042A8C0[];
extern "C" char D_004299E8[];

/* igNamedPoolTable slot 0xD0: reports the event tracker (per class name with _unknown74, memory
   statistics with _unknown73), then shuts down every pool's tracker and clears the core's. */
extern "C" void func_00158190(igNamedPoolTable* table) {
    int count6;
    int count8;
    int size6;
    int size8;
    int count;
    int otherCount;
    unsigned int allocated;
    unsigned int freed;
    unsigned int current;
    unsigned int peak;
    unsigned int largest;
    unsigned int mark1Current;
    unsigned int mark2Current;
    char line[0x80];
    int typeCounts[32];
    char typeName[0x50];
    int total;
    igEventTracker* tracker;
    igStringTable* classNames;
    int i;
    int offset;
    const char** names;
    const char* name;
    igMemoryPool* pool;
    int index;
    int j;
    int found;
    igEventTracker* poolTracker;

    tracker = D_00470908->_eventTracker;
    if (tracker != NULL) {
        if (D_00470908->_unknown74) {
            classNames = tracker->_classNames;
            if (classNames != NULL) {
                total = func_0016C620(classNames);
                offset = 0;
                names = (const char**)func_001505C0(total * sizeof(const char*));
                memset(names, 0, total * sizeof(const char*));
                func_00164010(D_0042A820);
                func_00164260();
                for (i = 0; i < total; i++) {
                    if (offset == -1) {
                        break;
                    }
                    names[i] = func_0016C770(classNames, offset);
                    offset = func_0016CA40(classNames, offset);
                }
                qsort(names, total, sizeof(const char*), (int (*)(const void*, const void*))func_00158180);
                for (i = 0; i < total; i++) {
                    name = names[i];
                    tracker->vfunc7C(0, -1, name, &count6, &count8, &size6, &size8);
                    sprintf(line, D_0042A878, name);
                    func_00164010(D_0042A880, line, count6, count8, size6, size8);
                    func_00164260();
                }
            }
        }
        if (D_00470908->_unknown73) {
            count = 0;
            otherCount = 0;
            allocated = 0;
            freed = 0;
            current = 0;
            peak = 0;
            largest = 0;
            mark1Current = 0;
            mark2Current = 0;
            tracker->vfunc78(0, -1, &count, typeCounts, &otherCount, &allocated, &freed, &current, &peak,
                             &largest, &mark1Current, 1, 1, &mark2Current, 2, -1);
            for (i = 0; i < 32; i++) {
                if (typeCounts[i] != 0) {
                    sprintf(typeName, D_004299E8, func_00144450(tracker, i));
                    func_00164010(D_0042A8A0, typeName, typeCounts[i]);
                    func_00164260();
                }
            }
            func_00164010(D_0042A8C0, count, otherCount, allocated, freed, current, mark1Current, mark2Current,
                          peak, largest);
            func_00164260();
        }
    }
    for (index = 0; index < 40; index++) {
        if (table->_records[index]._key != NULL) {
            poolTracker = table->_records[index]._key->vfunc14C();
            found = 0;
            if (poolTracker != NULL) {
                for (j = 0; j < index; j++) {
                    pool = table->_records[j]._key;
                    if (pool != NULL && pool->vfunc14C() == poolTracker) {
                        found = 1;
                        break;
                    }
                }
            }
            if (poolTracker != NULL && !found) {
                if (D_00470908->_unknown72) {
                    if (poolTracker->vfunc84() > 0) {
                        poolTracker->vfuncA4();
                    }
                }
                poolTracker->vfunc58();
            }
        }
    }
    for (i = 0; i < 40; i++) {
        pool = table->_records[i]._key;
        if (pool != NULL && pool->vfunc14C() != NULL) {
            pool->vfunc150(NULL);
        }
    }
    D_00470908->_eventTracker = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00158190);
#endif

extern "C" char D_0042A9F8[];
/* Hands each pool's event tracker (once per tracker) its file name: the core's names for pools 0 and 3,
   else D_0042A9F8 with the pool's name, through slot 0xA8 when func_0013FE00 allows. */
extern "C" void func_001585E0(igNamedPoolTable* table) {
    for (int i = 0; i < 40; i++) {
        igMemoryPool* pool = table->_records[i]._key;
        if (pool) {
            int j;
            int seen;
            igEventTracker* tracker;
            tracker = pool->vfunc14C();
            if (tracker) {
                seen = 0;
                for (j = 0; j < i; j++) {
                    igMemoryPool* other = table->_records[j]._key;
                    if (other && other->vfunc14C() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen && tracker) {
                    char name[0x100];
                    name[0xFF] = 0;
                    if (i == 0) {
                        strncpy(name, D_00470908->_eventTrackerFileName, 0xFF);
                    } else if (i == 3) {
                        strncpy(name, D_00470908->_systemPoolEventTrackerFileName, 0xFF);
                    } else {
                        name[0] = 0;
                    }
                    if (!name[0]) {
                        sprintf(name, D_0042A9F8, table->vfunc60(i));
                    }
                    if (func_0013FE00(tracker)) {
                        tracker->vfuncA8(name);
                    }
                }
            }
        }
    }
}

/* igNamedPoolTable slot 0xD8: for each record of the group (_flags8C's low 24 bits) with flags
   besides bit 26, either makes its pool (bit 24, slot 0xC4) or, with release set, shuts the pool
   down (slot 0x74 when bit 25) and drops it (slot 0xC8 when bit 24). */
extern "C" igResult func_00158780(igNamedPoolTable* table, unsigned int group, int release) {
    int i;
    igNamedPoolRecord* record;
    igResult result = D_0042B270;

    record = table->_records;
    for (i = 0; i < 40; i++, record++) {
        if ((record->_flags8C & ~0x4000000) != 0 && (record->_flags8C & 0xFFFFFF) == group) {
            if (release) {
                if (record->_key != NULL) {
                    if (record->_flags8C & 0x2000000) {
                        record->_key->vfunc74();
                    }
                    if (record->_flags8C & 0x1000000) {
                        table->vfuncC8(i);
                    }
                }
            } else if (record->_flags8C & 0x1000000) {
                if (table->vfuncC4(i, 1) == D_0042B278) {
                    result = D_0042B278;
                }
            }
        }
    }
    return result;
}

/* Sets the event tag of each pool's event tracker (once per tracker). */
extern "C" void func_001588D0(igNamedPoolTable* table, const char* name) {
    for (int i = 0; i < 40; i++) {
        igMemoryPool* pool = table->_records[i]._key;
        if (pool) {
            int j;
            int seen;
            igEventTracker* tracker;
            tracker = pool->vfunc14C();
            if (tracker) {
                seen = 0;
                for (j = 0; j < i; j++) {
                    igMemoryPool* other = table->_records[j]._key;
                    if (other && other->vfunc14C() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen && tracker) {
                    func_0013FE10(tracker, name);
                }
            }
        }
    }
}

/* func_001588D0 for at most count trackers, each one's old event tag buffer stored first. */
extern "C" void func_001589D0(igNamedPoolTable* table, const char* name, const char** previous, int count) {
    for (int i = 0; i < 40; i++) {
        igMemoryPool* pool = table->_records[i]._key;
        if (pool) {
            int j;
            int seen;
            igEventTracker* tracker;
            tracker = pool->vfunc14C();
            if (tracker) {
                seen = 0;
                for (j = 0; j < i; j++) {
                    igMemoryPool* other = table->_records[j]._key;
                    if (other && other->vfunc14C() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen && tracker) {
                    if (count <= 0) {
                        break;
                    }
                    *previous++ = tracker->_eventTag;
                    count--;
                    func_0013FE10(tracker, name);
                }
            }
        }
    }
}

/* Gives the first count unique event trackers the event tags from names, in order. */
extern "C" void func_00158B10(igNamedPoolTable* table, const char** names, int count) {
    for (int i = 0; i < 40; i++) {
        igMemoryPool* pool = table->_records[i]._key;
        if (pool) {
            int j;
            int seen;
            igEventTracker* tracker;
            tracker = pool->vfunc14C();
            if (tracker) {
                seen = 0;
                for (j = 0; j < i; j++) {
                    igMemoryPool* other = table->_records[j]._key;
                    if (other && other->vfunc14C() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen && tracker) {
                    if (count <= 0) {
                        break;
                    }
                    func_0013FE10(tracker, *names);
                    names++;
                    count--;
                }
            }
        }
    }
}

extern "C" void func_0013FF20(igEventTracker* tracker, const char* name);
/* Sets the event class name of each pool's event tracker (once per tracker). */
extern "C" void func_00158C30(igNamedPoolTable* table, const char* name) {
    for (int i = 0; i < 40; i++) {
        igMemoryPool* pool = table->_records[i]._key;
        if (pool) {
            int j;
            int seen;
            igEventTracker* tracker;
            tracker = pool->vfunc14C();
            if (tracker) {
                seen = 0;
                for (j = 0; j < i; j++) {
                    igMemoryPool* other = table->_records[j]._key;
                    if (other && other->vfunc14C() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen && tracker) {
                    func_0013FF20(tracker, name);
                }
            }
        }
    }
}

/* func_001588D0 for at most count trackers, each one's old event class name buffer stored first. */
extern "C" void func_00158D30(igNamedPoolTable* table, const char* name, const char** previous, int count) {
    for (int i = 0; i < 40; i++) {
        igMemoryPool* pool = table->_records[i]._key;
        if (pool) {
            int j;
            int seen;
            igEventTracker* tracker;
            tracker = pool->vfunc14C();
            if (tracker) {
                seen = 0;
                for (j = 0; j < i; j++) {
                    igMemoryPool* other = table->_records[j]._key;
                    if (other && other->vfunc14C() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen && tracker) {
                    if (count <= 0) {
                        break;
                    }
                    *previous++ = tracker->_eventClassName;
                    count--;
                    func_0013FF20(tracker, name);
                }
            }
        }
    }
}

/* Gives the first count unique event trackers the event class names from names, in order. */
extern "C" void func_00158E70(igNamedPoolTable* table, const char** names, int count) {
    for (int i = 0; i < 40; i++) {
        igMemoryPool* pool = table->_records[i]._key;
        if (pool) {
            int j;
            int seen;
            igEventTracker* tracker;
            tracker = pool->vfunc14C();
            if (tracker) {
                seen = 0;
                for (j = 0; j < i; j++) {
                    igMemoryPool* other = table->_records[j]._key;
                    if (other && other->vfunc14C() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen && tracker) {
                    if (count <= 0) {
                        break;
                    }
                    func_0013FF20(tracker, *names);
                    names++;
                    count--;
                }
            }
        }
    }
}

/* Records a marker (type 13 event) in each pool's event tracker, once per tracker, where the
   tracker's filters take markers and this id. */
extern "C" void func_00158F90(igNamedPoolTable* table, int id, int x18, const char* x1C) {
    for (int i = 0; i < 40; i++) {
        igMemoryPool* pool = table->_records[i]._key;
        if (pool) {
            int j;
            int seen;
            igEventTracker* tracker;
            tracker = pool->vfunc14C();
            if (tracker) {
                seen = 0;
                for (j = 0; j < i; j++) {
                    igMemoryPool* other = table->_records[j]._key;
                    if (other && other->vfunc14C() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (!seen && tracker && tracker->isEventTypeOn(13) && tracker->isMarkerTypeOn(id)) {
                    igEventRecord record(id, x18, x1C, NULL, NULL, NULL, NULL, NULL, 0);
                    tracker->vfunc60(&record, -1);
                }
            }
        }
    }
}

extern "C" char D_0042AA00[];
extern "C" char D_0042AA10[];
extern "C" char D_0042AA20[];

/* igNamedPoolTable slot 0xF8: prints each record that holds pool under title (default
   D_0042AA00), the title alone when none does, then the pool's statistics and the first
   record's default name. */
extern "C" void func_00159130(igNamedPoolTable* table, const char* title, igMemoryPool* pool) {
    igMetaObject* meta;
    int i;
    int found = 0;
    int first = -1;

    if (title == NULL) {
        title = D_0042AA00;
    }
    for (i = 0; i < 40; i++) {
        if (pool == table->_records[i]._key) {
            meta = pool->getMeta();
            func_00164010(D_0042AA10, title, table->vfunc60(i), meta->_name._string);
            func_00164260();
            found++;
            if (found == 1) {
                first = i;
            }
        }
    }
    if (!found) {
        func_00164010(D_004294F0, title);
        func_00164260();
    }
    pool->vfunc148(NULL);
    if (first != -1) {
        func_00164010(D_0042AA20, D_003F02C0[first], first);
        func_00164260();
    }
}

igMetaObject* igMemoryPool::getMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001592A0);

extern "C" igNamedPoolTable* func_001593A0() {
    int level = D_00470AE0;
    if (level > 0 && level < 4) {
        return D_00470ACC[level];
    }
    if (level == 0 && D_00470AC8) {
        return D_00470AC8;
    }
    return 0;
}

extern "C" igNamedPoolTable* D_00470AD0[];
extern "C" igResult func_00159400(igNamedPoolTable* table) {
    if (table && D_00470AE0 >= 0 && D_00470AE0 < 4) {
        D_00470AD0[D_00470AE0] = table;
        D_00470AE0++;
        igObjectRef::addRef(table);
        return D_0042B270;
    }
    return D_0042B278;
}

extern "C" igNamedPoolTable* func_00159480() {
    if (D_00470AE0 > 0 && D_00470AE0 <= 4) {
        igNamedPoolTable* table = D_00470AD0[--D_00470AE0];
        if (table) {
            igObjectRef::release(table);
        }
        return table;
    }
    return NULL;
}

extern "C" void* func_00159510(size_t size) {
    if (D_00470908->_poolsReady) {
        return igObject::operator new(size, 0);
    }
    return malloc(size);
}

extern "C" void func_00159550(void* block) {
    if (D_00470908->_poolsReady) {
        igObject::operator delete(block);
    } else {
        free(block);
    }
}

extern "C" void func_00159590(int level, igMemoryPool* pool) {
    if (pool) {
        D_00470AC8->vfuncF8(level, pool);
    } else {
        D_00470AC8->vfuncFC(level);
    }
}

extern "C" igNamedPoolTable* func_001595F0() {
    return func_001593A0();
}

extern "C" igMemoryPool* func_00159600(int index) {
    return func_001595F0()->vfunc54(index);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159640);

extern "C" const char* func_00159680(igMemoryPool* pool) {
    return func_001595F0()->vfunc64(pool);
}

extern "C" int func_001596C0(igMemoryPoolContextInfo* info) {
    return info->_memoryPoolInfos->_count;
}

extern "C" igMemoryPoolInfo* func_001596D0(igMemoryPoolContextInfo* info, int index) {
    return ((igMemoryPoolInfo**)info->_memoryPoolInfos->_data)[index];
}

extern "C" void func_001596F0(igMemoryPoolContextInfo* info, igMemoryPoolInfo* item) {
    if (item) {
        func_00161B00(info->_memoryPoolInfos, item);
        igObjectRef::release(item);
    }
}

extern "C" void func_00159750(igMemoryPoolContextInfo* info, igMemoryPoolInfo* item) {
    func_00161B00(info->_memoryPoolInfos, item);
}

extern "C" igResult func_00161CD0(igObjectList* list, igObject* object, int arg);

extern "C" void func_00159760(igMemoryPoolContextInfo* info, igMemoryPoolInfo* item) {
    func_00161CD0(info->_memoryPoolInfos, item, 0);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00159790);

/* The pool info with the given name, or NULL (an unnamed info compares as D_0042F108). */
extern "C" igMemoryPoolInfo* func_00159850(igMemoryPoolContextInfo* info, const char* name) {
    int i;
    int count = info->_memoryPoolInfos->_count;
    for (i = 0; i < count; i++) {
        igMemoryPoolInfo* item = ((igMemoryPoolInfo**)info->_memoryPoolInfos->_data)[i];
        if (item && strcmp(item->_name._string ? item->_name._string : D_0042F108, name) == 0) {
            return item;
        }
    }
    return NULL;
}

extern "C" const char D_0042A358[]; /* "kIGMemoryPool" */
extern "C" const char D_0042AA80[]; /* "Handle" */

/* The pool info whose handle name matches handleName, or NULL. Both names drop a leading
   "kIGMemoryPool" and then a leading "Handle" (the info's only when handleName itself is not
   6 characters long: the target measures handleName there). */
extern "C" igMemoryPoolInfo* func_00159910(igMemoryPoolContextInfo* info, const char* handleName) {
    int i;
    const char* name;
    int count;
    igMemoryPoolInfo* item;
    count = info->_memoryPoolInfos->_count;
    if (!handleName || !*handleName) {
        return NULL;
    }
    if (strncmp(handleName, D_0042A358, 13) == 0) {
        handleName += 13;
    }
    if (strncmp(handleName, D_0042AA80, 6) == 0 && strlen(handleName) != 6) {
        handleName += 6;
    }
    for (i = 0; i < count; i++) {
        item = ((igMemoryPoolInfo**)info->_memoryPoolInfos->_data)[i];
        if (item) {
            name = item->_handleName._string;
            if (name && *name) {
                if (strncmp(name, D_0042A358, 13) == 0) {
                    name += 13;
                }
                if (strncmp(name, D_0042AA80, 6) == 0 && strlen(handleName) != 6) {
                    name += 6;
                }
                if (strcmp(name, handleName) == 0) {
                    return item;
                }
            }
        }
    }
    return NULL;
}

extern "C" const char* D_003F0360; /* the registry's default section name */
extern "C" int func_00165E70(igRegistry* registry, const char* name, int create);

/* Reads the context info from the registry section called section (the default section's name
   when NULL or empty). The target keeps a counted string reference it never fills (released at
   each return), as igMemoryPoolInfo::vfunc5C uses for the section name. */
igResult igMemoryPoolContextInfo::vfunc5C(igRegistry* registry, const char* section) {
    igRef<igStringObj> name;
    if (!registry) {
        registry = D_00470908->_registry;
    }
    if (!registry) {
        return D_0042B278;
    }
    if (!section || !*section) {
        section = D_003F0360;
    }
    int index = func_00165E70(registry, section, 0);
    if (index == -1) {
        return D_0042B278;
    }
    if (vfunc60(registry, index) == D_0042B270) {
        return D_0042B270;
    }
    return D_0042B278;
}

extern "C" unsigned int func_00165FC0(igRegistry* registry, int section);
extern "C" bool func_00166020(igRegistry* registry, int section, unsigned int index,
                              igRef<igStringObj>* key);
extern "C" igMemoryPoolInfo* func_00159910(igMemoryPoolContextInfo* info, const char* handleName);

/* Reads each pool info named in the registry section (the default section when -1): a value
   names the info's own section, read through the info's slot 0x5C; a new info is added. */
igResult igMemoryPoolContextInfo::vfunc60(igRegistry* registry, int section) {
    if (!registry) {
        registry = D_00470908->_registry;
    }
    if (!registry) {
        return D_0042B278;
    }
    if (section == -1) {
        section = func_00165E70(registry, D_003F0360, 0);
        if (section == -1) {
            return D_0042B278;
        }
    }
    unsigned int count = func_00165FC0(registry, section);
    igRef<igStringObj> key;
    igRef<igStringObj> value;
    igRef<igMemoryPoolInfo> info;
    for (unsigned int i = 0; i < count; i++) {
        if (!func_00166020(registry, section, i, &key)) {
            break;
        }
        const char* text = key->_buffer;
        if (func_001661C0(registry, section, text == NULL ? D_003F0408 : text, &value, D_00427ED0, 0) &&
            value && value->_length) {
            bool created;
            text = key->_buffer;
            info = func_00159850(this, text == NULL ? D_003F0408 : text);
            if (!info) {
                info.instantiate(func_00160E30(this));
                created = true;
            } else {
                created = false;
            }
            if (info->vfunc5C(registry, value->getString()) == D_0042B270) {
                if (!info->getName() || !*info->getName()) {
                    func_0015EC00(info, key->getString());
                }
                const char* handle = info->_handleName._string;
                if (handle && *handle) {
                    igMemoryPoolInfo* found = func_00159910(this, handle);
                    if (found != info) {
                        func_00159760(this, found);
                    }
                }
            }
            if (created) {
                func_00159750(this, info);
            }
        }
    }
    return D_0042B270;
}

void igMemoryPoolContextInfo::vfunc64() {
    int count = func_001596C0(this);
    func_00164010(D_0042AA90, _name._string ? _name._string : D_0042F108);
    func_00164260();
    for (int i = 0; i < count; i++) {
        igMemoryPoolInfo* info;
        if ((info = func_001596D0(this, i)) != NULL) {
            func_00164010(D_00429A10);
            func_00164260();
            info->vfunc64();
        }
    }
}

extern "C" const char* D_003F0360; /* the registry's default section name */
extern "C" int func_00165E70(igRegistry* registry, const char* name, int create);

/* Reads the pool info from the registry section called section; with no name, from the section
   the default section names under this info's name. Fails when the registry or a section is
   missing. */
igResult igMemoryPoolInfo::vfunc5C(igRegistry* registry, const char* section) {
    int index = -1;
    igRef<igStringObj> name;
    if (!registry) {
        registry = D_00470908->_registry;
    }
    if (!registry) {
        return D_0042B278;
    }
    if (!section || !*section) {
        int defaults = func_00165E70(registry, D_003F0360, 0);
        if (defaults == -1) {
            return D_0042B278;
        }
        if (!func_001661C0(registry, defaults, _name._string ? _name._string : D_0042F108, &name, D_00427ED0, 0)) {
            return D_0042B278;
        }
        const char* text = name->_buffer;
        section = text == NULL ? D_003F0408 : text;
    }
    if (section && *section) {
        index = func_00165E70(registry, section, 0);
        if (index == -1) {
            return D_0042B278;
        }
    }
    if (vfunc60(registry, index) == D_0042B270) {
        return D_0042B270;
    }
    return D_0042B278;
}

extern "C" bool func_00166100(igRegistry* registry, int section, const char* name, int* value,
                             int defaultValue, int create);
extern "C" bool func_00166360(igRegistry* registry, int section, const char* name, igStringRef* value,
                             const char* defaultValue, int create);
/* The registry value names of igMemoryPoolInfo's fields. */
extern "C" const char* D_003F0368;
extern "C" const char* D_003F0370;
extern "C" const char* D_003F0378;
extern "C" const char* D_003F0380;
extern "C" const char* D_003F0388;
extern "C" const char* D_003F0390;
extern "C" const char* D_003F0398;
extern "C" const char* D_003F03A0;
extern "C" const char* D_003F03A8;
extern "C" const char* D_003F03B0;
extern "C" const char* D_003F03B8;
extern "C" const char* D_003F03C0;
extern "C" const char* D_003F03C8;
extern "C" const char* D_003F03D0;
extern "C" const char* D_003F03D8;
extern "C" const char* D_003F03E0;

/* Reads each field from the registry section, keeping the current value as the default. */
igResult igMemoryPoolInfo::vfunc60(igRegistry* registry, int section) {
    if (!registry) {
        registry = D_00470908->_registry;
    }
    if (!registry) {
        return D_0042B278;
    }
    func_00166360(registry, section, D_003F0368, &_name, _name._string, 0);
    func_00166360(registry, section, D_003F0370, &_handleName, _handleName._string, 0);
    func_00166360(registry, section, D_003F0378, &_aliasedTo, _aliasedTo._string, 0);
    func_00166100(registry, section, D_003F0380, &_size, _size, 0);
    func_00166100(registry, section, D_003F0388, &_maxSize, _maxSize, 0);
    func_00166100(registry, section, D_003F0390, &_address, _address, 0);
    func_00166360(registry, section, D_003F0398, &_class, _class._string, 0);
    func_00166360(registry, section, D_003F03A0, &_arenaType, _arenaType._string, 0);
    func_00166360(registry, section, D_003F03A8, &_source, _source._string, 0);
    func_00166360(registry, section, D_003F03B0, &_scope, _scope._string, 0);
    func_00166360(registry, section, D_003F03B8, &_debugOptions, _debugOptions._string, 0);
    func_00166360(registry, section, D_003F03C0, &_releaseOptions, _releaseOptions._string, 0);
    func_00166360(registry, section, D_003F03C8, &_debugChecking, _debugChecking._string, 0);
    func_00166360(registry, section, D_003F03D0, &_releaseChecking, _releaseChecking._string, 0);
    func_00166360(registry, section, D_003F03D8, &_debugMessages, _debugMessages._string, 0);
    func_00166360(registry, section, D_003F03E0, &_releaseMessages, _releaseMessages._string, 0);
    return D_0042B270;
}

extern "C" char D_0042AB70[];
extern "C" char D_0042AB90[];
extern "C" char D_0042ABB0[];
extern "C" char D_0042ABD0[];
extern "C" char D_0042ABF0[];
extern "C" char D_0042AC10[];
extern "C" char D_0042AC40[];
extern "C" char D_0042AC60[];
extern "C" char D_0042AC80[];
extern "C" char D_0042ACA0[];
extern "C" char D_0042ACC0[];
extern "C" char D_0042ACE0[];
extern "C" char D_0042AD00[];
extern "C" char D_0042AD20[];
extern "C" char D_0042AD40[];
extern "C" char D_0042AD60[];
/* Prints the info, one line per field (a string field without a value as D_00427ED0). */
void igMemoryPoolInfo::vfunc64() {
    func_00164010(D_0042AB70, getName() ? getName() : D_00427ED0);
    func_00164260();
    func_00164010(D_0042AB90, _handleName._string ? _handleName._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042ABB0, _aliasedTo._string ? _aliasedTo._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042ABD0, _size);
    func_00164260();
    func_00164010(D_0042ABF0, _maxSize);
    func_00164260();
    func_00164010(D_0042AC10, _address);
    func_00164260();
    func_00164010(D_0042AC40, _class._string ? _class._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042AC60, _arenaType._string ? _arenaType._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042AC80, _source._string ? _source._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042ACA0, _scope._string ? _scope._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042ACC0, _debugOptions._string ? _debugOptions._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042ACE0, _releaseOptions._string ? _releaseOptions._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042AD00, _debugChecking._string ? _debugChecking._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042AD20, _releaseChecking._string ? _releaseChecking._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042AD40, _debugMessages._string ? _debugMessages._string : D_00427ED0);
    func_00164260();
    func_00164010(D_0042AD60, _releaseMessages._string ? _releaseMessages._string : D_00427ED0);
    func_00164260();
}

igMemoryPoolArray::igMemoryPoolArray() {
    _capacity = 0x40;
    _count = 0;
    _data = (igMemoryPool**)D_00470908->_unknown30->vfuncC4(_capacity * sizeof(igMemoryPool*));
    memset(_data, 0, _capacity * sizeof(igMemoryPool*));
}

igMemoryPoolArray::~igMemoryPoolArray() {
    if (_data) {
        D_00470908->_unknown30->vfuncF4(_data);
    }
}

extern "C" int func_0015AA70(igMemoryPoolArray* array, igMemoryPool* pool) {
    int count = array->_count;
    int i;
    for (i = 0; i < count; i++) {
        if (array->_data[i] == pool) {
            return i;
        }
    }
    return -1;
}

extern "C" void func_0015AAC0(igMemoryPoolArray* array, igMemoryPool* pool) {
    if (array->_count >= array->_capacity) {
        array->_capacity += 4;
        array->_data = (igMemoryPool**)D_00470908->_unknown30->vfuncD4(array->_data, array->_capacity * sizeof(igMemoryPool*));
        memset(array->_data + (array->_capacity - 4), 0, 4 * sizeof(igMemoryPool*));
    }
    array->_data[array->_count++] = pool;
}

void* igMemoryPoolArray::operator new(size_t size) {
    return D_00470908->_unknown30->vfuncC4(size);
}

void igMemoryPoolArray::operator delete(void* block) {
    D_00470908->_unknown30->vfuncF4(block);
}

void igMemoryRefArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F9E0) {
        igMemoryRefMetaField::registerClass();
    }
    D_0046F9E0->vfuncC8(data, count * num);
}

int igMemoryRefArrayMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    char* item = (char*)data;
    char* cur = (char*)memory;
    char* start = cur;
    for (int i = 0; i < _num; i++) {
        cur += igMemoryRefMetaField::vfuncC4(item, cur, directory, swap);
        item += 4;
    }
    return cur - start;
}

int igMemoryRefArrayMetaField::vfuncC0(void* data, void* memory, igDirectory* directory, bool swap) {
    char* item = (char*)data;
    char* cur = (char*)memory;
    char* start = cur;
    for (int i = 0; i < _num; i++) {
        cur += igMemoryRefMetaField::vfuncC0(item, cur, directory, swap);
        item += 4;
    }
    return (cur - start + 3) & ~3;
}

unsigned short igMemoryRefArrayMetaField::vfunc5C() {
    return _num * 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncA0__25igMemoryRefArrayMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv);

unsigned short igMemoryRefMetaField::vfunc5C() {
    return 4;
}

extern "C" void func_0015AEA0(igMetaField* field, int value) {
    field->vfunc84(&value);
}

extern "C" igResult func_0015B640(igMemoryRefMetaField* field, igObject* object, unsigned int count,
                                  igMemoryPool* pool);

/* Constructs the field's memory block: _memSize bytes rounded up to whole elements, from the
   named pool when there is one, else from the object's pool. */
void igMemoryRefMetaField::vfunc74(igObject* object) {
    if (_construct) {
        unsigned int size = _memType->vfunc5C();
        unsigned int count = (_memSize + size - 1) / size;
        igMemoryPool* pool;
        if (_poolName._string && _poolName._string[0]) {
            pool = func_00159640(_poolName._string);
            if (!pool) {
                pool = func_00160E30(object);
            }
        } else {
            pool = func_00160E30(object);
        }
        func_0015B640(this, object, count, pool);
    }
}

void igMemoryRefMetaField::vfunc78(igObject* object) {
    if (_destruct) {
        func_0015B0B0(this, object);
        func_0014F610(*(void**)((char*)object + _offset));
        *(void**)((char*)object + _offset) = NULL;
    }
}

extern "C" void func_0015B000(igMemoryRefMetaField* field, igObject* object) {
    if (field->_refCounted && field->_memType && func_00160B00(field->_memType, igObjectRefMetaField::_Meta)) {
        igObject** data = *(igObject***)((char*)object + field->_offset);
        if (data) {
            int count = func_0014F670(data) / sizeof(igObject*);
            int i;
            for (i = 0; i < count; i++) {
                if (data[i]) {
                    data[i]->_refCount++;
                }
            }
        }
    }
}

/* Releases every object in a counted object-reference block (the twin of func_0015B000). */
extern "C" void func_0015B0B0(igMemoryRefMetaField* field, igObject* object) {
    if (field->_refCounted && field->_memType && func_00160B00(field->_memType, igObjectRefMetaField::_Meta)) {
        igObject** data = *(igObject***)((char*)object + field->_offset);
        if (data) {
            int count = func_0014F670(data) / sizeof(igObject*);
            int i;
            for (i = 0; i < count; i++) {
                if (data[i]) {
                    igObjectRef::release(data[i]);
                }
            }
        }
    }
}

void igMemoryRefMetaField::vfunc68(igObject* object) {
    func_0015B0B0(this, object);
    if (_releaseOnReset) {
        void* block = *(void**)((char*)object + _offset);
        if (block) {
            func_0014F790(block);
        }
    }
    void* from = *(void**)_default;
    void* copy;
    if (!from) {
        copy = NULL;
    } else {
        copy = func_0014F6C0(from);
    }
    *(void**)((char*)object + _offset) = copy;
    func_0015B000(this, object);
}

void igMemoryRefMetaField::vfunc88(igObject* object, void* source) {
    func_0015B0B0(this, object);
    if (_releaseOnCopy) {
        void* block = *(void**)((char*)object + _offset);
        if (block) {
            func_0014F790(block);
        }
    }
    void* from = *(void**)((char*)source + _offset);
    void* copy;
    if (!from) {
        copy = NULL;
    } else {
        copy = func_0014F6C0(from);
    }
    *(void**)((char*)object + _offset) = copy;
    if (_memType) {
        if (func_00160B00(_memType, igObjectRefMetaField::_Meta)) {
            igObject** objects = *(igObject***)((char*)source + _offset);
            igObject** copies = *(igObject***)((char*)object + _offset);
            if (objects && copies) {
                int count = func_0014F670(objects) / sizeof(igObject*);
                for (int i = 0; i < count; i++) {
                    igObject* item = NULL;
                    if (objects[i]) {
                        item = func_00160A90(objects[i], 1);
                    }
                    copies[i] = item;
                }
            }
        } else if (func_00160B00(_memType, igMemoryRefMetaField::_Meta)) {
            void** blocks = *(void***)((char*)source + _offset);
            void** copies = *(void***)((char*)object + _offset);
            int count = func_0014F670(blocks) / sizeof(void*);
            for (int i = 0; i < count; i++) {
                void* item;
                if (!blocks[i]) {
                    item = NULL;
                } else {
                    item = func_0014F6C0(blocks[i]);
                }
                copies[i] = item;
            }
        }
    }
}

void igMemoryRefMetaField::vfunc90(igObject* object, void* source) {
    func_0015B0B0(this, object);
    if (_releaseOnCopy) {
        void* block = *(void**)((char*)object + _offset);
        if (block) {
            func_0014F790(block);
        }
    }
    void* from = *(void**)((char*)source + _offset);
    void* copy;
    if (!from) {
        copy = NULL;
    } else {
        copy = func_0014F6C0(from);
    }
    *(void**)((char*)object + _offset) = copy;
    func_0015B000(this, object);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc9C__20igMemoryRefMetaFieldFP8igObjectiPCc);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncA0__20igMemoryRefMetaFieldFP8igObjectPFP8igObjectP11igMetaFieldPv_iPv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015B640);

/* Sets the field's alignment type to the index of name in the resource's alignment names
   (D_00470910->_alignmentStrings); no name gives -1, an unknown one leaves it. */
extern "C" void func_0015B730(igMemoryRefMetaField* field, const char* name) {
    if (name == NULL) {
        field->_alignmentType = -1;
        return;
    }
    igRef<igStringObjList> typeNames(D_00470910->_alignmentStrings);
    int count = typeNames ? typeNames->_count : 0;
    for (int i = 0; i < count; i++) {
        const char* text = ((igStringObj**)typeNames->_data)[i]->_buffer;
        if (strcmp(text == NULL ? D_003F0408 : text, name) == 0) {
            field->_alignmentType = i;
            return;
        }
    }
}

/* hand: alch56, adds a memory block to a directory as an igMemoryDirEntry; returns its index or -1 */
extern "C" int func_0013BF90(igDirectory* directory, void* memory, igMetaField* type, int alignment, int arg4, int arg5, bool refCounted);

#ifdef NON_MATCHING
int igMemoryRefMetaField::vfuncA4(igObject* object, igDirectory* directory) {
    int count;
    if (!_persistent) {
        return -1;
    }
    void** memory = *(void***)((char*)object + _offset);
    if (!memory) {
        return -1;
    }
    if (func_00160B00(_memType, igMemoryRefMetaField::_Meta)) {
        count = func_0014F670(memory) / sizeof(void*);
        int index = func_0013BF90(directory, memory, _memType, _alignmentType, 0, 0, true);
        for (int i = 0; i < count; i++) {
            if (memory[i]) {
                func_0013BF90(directory, memory[i], 0, _alignmentType, 0, 0, true);
            }
        }
        return index;
    }
    if (func_00160B00(_memType, igObjectRefMetaField::_Meta)) {
        return func_0013BF90(directory, memory, _memType, _alignmentType, 0, 0, _refCounted);
    }
    return func_0013BF90(directory, memory, _memType, _alignmentType, 0, 0, true);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncA4__20igMemoryRefMetaFieldFP8igObjectP11igDirectory);
#endif

bool igMemoryRefMetaField::vfuncAC(igObject* object1, igObject* object2) {
    return *(void**)((char*)object1 + _offset) == *(void**)((char*)object2 + _offset);
}

bool igMemoryRefMetaField::vfuncB0(igObject* object1, igObject* object2) {
    if (!func_00160B00(_memType, igObjectRefMetaField::_Meta)) {
        return vfuncB4(object1, object2);
    }
    int count;
    igObject** field1 = *(igObject***)((char*)object1 + _offset);
    igObject** field2 = *(igObject***)((char*)object2 + _offset);
    if (field1 == field2) {
        return true;
    }
    if (!field1 || !field2) {
        return false;
    }
    count = func_0014F670(field1);
    if (count != func_0014F670(field2)) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        if (func_00160650(field1[i], field2[i]) == false) {
            return false;
        }
    }
    return true;
}

int igMemoryRefMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    void** slot = (void**)data;
    if (directory != NULL && *(int*)memory != -1) {
        int index = *(int*)memory;
        if (swap) {
            if (!D_0046FCC8) {
                igIntMetaField::registerClass();
            }
            D_0046FCC8->vfuncC8(&index, 1);
        }
        igDirEntry* entry = func_0013B450(directory, index);
        if (entry != NULL) {
            *slot = entry->_ref;
            if (_memType == NULL && this != D_0046F9E0) {
                _memType = ((igMemoryDirEntry*)entry)->_memType;
            }
        } else {
            *slot = NULL;
        }
    } else {
        *slot = NULL;
    }
    return 4;
}

bool igMemoryRefMetaField::vfuncB4(igObject* object1, igObject* object2) {
    int size;
    char* field1 = *(char**)((char*)object1 + _offset);
    char* field2 = *(char**)((char*)object2 + _offset);
    if (field1 == field2) {
        return true;
    }
    if (!field1 || !field2) {
        return false;
    }
    size = func_0014F670(field1);
    if (size != func_0014F670(field2)) {
        return false;
    }
    for (int i = 0; i < size; i++) {
        if (field1[i] != field2[i]) {
            return false;
        }
    }
    return true;
}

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

/* igMetaEnum's entry count (func_001712D0 walks the names with func_0015BEF0/BF40). */
extern "C" int func_0015BEE0(igMetaEnum* metaEnum) {
    return metaEnum->_names->_count;
}

extern "C" igStringRef func_0015BEF0(igMetaEnum* metaEnum, int index) {
    igStringRefList* names = metaEnum->_names;
    if (names && index >= 0 && index < names->_count) {
        return func_0013D210(names, index);
    }
    return igStringRef();
}

extern "C" int func_0015BF40(igMetaEnum* metaEnum, int index) {
    igIntList* values = metaEnum->_values;
    if (values && index >= 0 && index < values->_count) {
        return ((int*)values->_data)[index];
    }
    return 0;
}

/* Makes an enum meta in the ark core's meta pool: its name, the count names and values, then
   registers it with the core (func_00136FC0). */
extern "C" igMetaEnum* func_0015BF90(const char* name, const char** names, int* values, int count) {
    igMetaEnum* metaEnum = igMetaEnum::instantiateFromPool(D_00470908->_metaObjectPool);
    metaEnum->_name = name;
    metaEnum->_names.instantiate(D_00470908->_metaObjectPool);
    func_0016C390(metaEnum->_names, count);
    metaEnum->_values.instantiate(D_00470908->_metaObjectPool);
    metaEnum->_values->setCount(count, 4);
    for (int i = 0; i < count; i++) {
        metaEnum->_names->set(i, igStringRef(names[i]));
        metaEnum->_values->igTDataList<int>::set(i, values[i]);
    }
    func_00136FC0(D_00470908, metaEnum);
    return metaEnum;
}

igMetaField::igMetaField(igMetaObject* meta, int flag) : igObject(meta, flag) {
    _parentMetaObject = NULL;
    _offset = 0;
    _isRunTime = false;
    _internalIndex = 0;
    _default = NULL;
    _externalEnumStorage = NULL;
    _fieldName = NULL;
    _parentMetaObject = NULL;
    _invarianceFunction = NULL;
    _resetMethod = 0;
    _shallowCopyMethod = 0;
    _deepCopyMethod = 0;
    _constructCopyMethod = 0;
    _isAlikeExactlyMethod = 0;
    _isAlikeDeepMethod = 1;
    _isAlikeShallowMethod = 2;
    _persistent = true;
}

int igMetaField::vfunc64() {
    return -1;
}

unsigned short igMetaField::vfunc5C() {
    return 0;
}

extern "C" void func_0015C490(igMetaField* field); /* hand: alch39; moved up by sig11 */
extern "C" void func_0015C3A0(igMetaField* field, const char* name, igMetaField** slot, int offset, igMetaObject* meta) {
    func_0015C570(field, name);
    field->_externalEnumStorage = slot;
    field->_offset = offset;
    field->_parentMetaObject = meta;
    func_0015C490(field);
}

extern "C" void* func_00160C30(igObject* object, unsigned int count, unsigned int size);
extern "C" void func_00160D30(igObject* object, void* block);
/* Sets the field's size from slot 0x5C and makes its default block at least that big. */
extern "C" void func_0015C490(igMetaField* field) {
    field->_size = field->vfunc5C();
    if (field->_default == NULL) {
        field->_default = func_00160C30(field, field->_size, 1);
    } else if (field->_size > (int)func_0014F670(field->_default)) {
        func_00160D30(field, field->_default);
        field->_default = func_00160C30(field, field->_size, 1);
    }
}

void igMetaField::vfunc84(const void* value) {
    func_0015C490(this);
    if (value) {
        memcpy(_default, value, _size);
    }
}

extern "C" void func_0015C570(igMetaField* field, igStringRef name) {
    field->_fieldName = name;
}

extern "C" void func_0015C5E0(igMetaField* field, igObject* object) {
    switch (field->_resetMethod) {
    case 0:
        field->vfunc68(object);
        break;
    case 3:
        field->vfunc6C();
        break;
    case 2:
        field->vfunc70(object);
        break;
    }
}

void igMetaField::vfunc68(igObject* object) {
    memcpy((char*)object + _offset, _default, _size);
}

void igMetaField::vfunc70(igObject* object) {
    memcpy((char*)object + _offset, _default, _size);
}

void igMetaField::vfunc6C() {
}

extern "C" void func_0015C6B0(igMetaField* field) {
    igMetaField* base = field->vfunc54();
    if (base) {
        field->_typeIndex = base->_internalIndex;
    } else {
        field->_typeIndex = -1;
    }
    field->_size = field->vfunc5C();
    field->vfunc84(NULL);
    if (field->_externalEnumStorage) {
        *(igMetaField**)field->_externalEnumStorage = field;
    }
}

igMetaField* igMetaField::vfunc54() {
    return D_00470AF0;
}

extern "C" int func_0015C740(igMetaField* field, int offset) {
    int mask = field->vfunc64() - 1;
    int end = offset + mask;
    mask = ~mask;
    return mask & end;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015C780);

extern "C" int func_0015C7D0(igMetaField* field, igObject* object, void* memory, igDirectory* directory, bool swap) {
    int size = field->vfuncC4((char*)object + field->_offset, (char*)memory + 4, directory, swap) + 4;
    return (size + 3) & ~3;
}

extern "C" int func_0015C810(igMetaField* field, igObject* object, void* memory, igDirectory* directory, bool swap) {
    return (field->vfuncC4((char*)object + field->_offset, memory, directory, swap) + 3) & ~3;
}

int igMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    memcpy(data, memory, _size);
    if (swap) {
        vfuncC8(data, 1);
    }
    return _size;
}

int igMetaField::vfuncC0(void* data, void* memory, igDirectory* directory, bool swap) {
    memcpy(memory, data, _size);
    if (swap) {
        vfuncC8(memory, 1);
    }
    return _size;
}

int igMetaField::vfuncBC(igObject* object) {
    int size;
    if (!_persistent || _isRunTime) {
        size = 0;
    } else {
        size = (_size + 3) & ~3;
    }
    return size;
}

extern "C" void func_0015C970(igMetaField* field, igObject* object, void* source, int method) {
    switch (method) {
    case 0:
        field->vfunc88(object, source);
        break;
    case 1:
        field->vfunc8C(object, source);
        break;
    case 2:
        field->vfunc90(object, source);
        break;
    case 3:
        field->vfunc94(object, source);
        break;
    case 4:
        field->vfunc98(object, source);
        break;
    }
}

extern "C" void func_0015CA30(igMetaField* field, igObject* object, void* source) {
    func_0015C970(field, object, source, field->_shallowCopyMethod);
}

extern "C" void func_0015CA40(igMetaField* field, igObject* object, void* source) {
    func_0015C970(field, object, source, field->_deepCopyMethod);
}

extern "C" void func_0015CA50(igMetaField* field, igObject* object, void* source) {
    func_0015C970(field, object, source, field->_constructCopyMethod);
}

void igMetaField::vfunc88(igObject* object, void* source) {
    memcpy((char*)object + _offset, (char*)source + _offset, _size);
}

void igMetaField::vfunc90(igObject* object, void* source) {
    memcpy((char*)object + _offset, (char*)source + _offset, _size);
}

void igMetaField::vfunc8C(igObject* object, void* source) {
    memcpy((char*)object + _offset, (char*)source + _offset, _size);
}

void igMetaField::vfunc94(igObject* object, void* source) {
    func_0015C5E0(this, object);
}

void igMetaField::vfunc98(igObject* object, void* source) {
}

int igMetaField::vfunc60() {
    unsigned short size = vfunc5C();
    return size;
}

extern "C" char D_004299E8[];

/* The string of count values: each value's slot 0xDC string (null ones skipped, the value advanced
   by slot 0x60 only past a non-null one), joined through D_004299E8 into one counted string. */
igStringRef igMetaField::vfuncE0(void* value, int count, int arg, const char* separator, int width) {
    int i;
    igStringRef* strings;
    int length;
    int used;
    strings = (igStringRef*)func_00160BA0(this, count * sizeof(igStringRef));
    length = 0;
    used = 0;
    for (i = 0; i < count; i++) {
        igStringRef string = vfuncDC(value, arg);
        if (string._string) {
            strings[used++] = string;
            length += strlen(string._string);
            value = (char*)value + vfunc60();
        }
    }
    char* buffer = (char*)func_00160BA0(this, length + 1);
    char* place = buffer;
    for (i = 0; i < used; i++) {
        place += sprintf(place, D_004299E8, strings[i]._string);
    }
    *place = 0;
    igStringRef result(buffer);
    func_00160D80(this, strings);
    func_00160D80(this, buffer);
    return result;
}

int igMetaField::vfuncE4(const char* string, void* value, int count, int arg) {
    const char* place = string;
    char* data = (char*)value;
    for (int i = 0; i < count; i++) {
        int read = vfuncD8(data, place, arg);
        if (read != 0) {
            place += read;
            data += vfunc60();
        } else {
            return 0;
        }
    }
    return place - string;
}

int igMetaField::vfuncD0(igObject* object, const char* string, int arg) {
    void* data = (char*)object + _offset;
    if (data != NULL) {
        return vfuncD8(data, string, arg);
    }
    return 0;
}

igStringRef igMetaField::vfuncD4(igObject* object, int arg) {
    return vfuncDC((char*)object + _offset, arg);
}

int igMetaField::vfuncD8(void* value, const char* string, int arg) {
    return strlen(string);
}

igStringRef igMetaField::vfuncDC(void* value, int arg) {
    return igStringRef(_fieldName._string);
}

int igMetaField::vfuncA4(igObject* object, igDirectory* directory) {
    return _persistent == false ? -1 : 0;
}

extern "C" bool func_0015CF50(igMetaField* field, igObject* object1, igObject* object2, int method) {
    switch (method) {
    case 0:
        return field->vfuncAC(object1, object2);
    case 1:
        return field->vfuncB0(object1, object2);
    case 2:
        return field->vfuncB4(object1, object2);
    case 3:
        return field->vfuncB8(object1, object2);
    }
    return false;
}

extern "C" bool func_0015CFF0(igMetaField* field, igObject* object1, igObject* object2) {
    return func_0015CF50(field, object1, object2, field->_isAlikeExactlyMethod);
}

extern "C" bool func_0015D000(igMetaField* field, igObject* object1, igObject* object2) {
    return func_0015CF50(field, object1, object2, field->_isAlikeDeepMethod);
}

extern "C" bool func_0015D010(igMetaField* field, igObject* object1, igObject* object2) {
    return func_0015CF50(field, object1, object2, field->_isAlikeShallowMethod);
}

bool igMetaField::vfuncAC(igObject* object1, igObject* object2) {
    unsigned char* field1 = (unsigned char*)object1 + _offset;
    unsigned char* field2 = (unsigned char*)object2 + _offset;
    int size = _size;
    for (int i = 0; i < size; i++) {
        if (field1[i] != field2[i]) {
            return 0;
        }
    }
    return 1;
}

bool igMetaField::vfuncB0(igObject* object1, igObject* object2) {
    return vfuncAC(object1, object2);
}

bool igMetaField::vfuncB4(igObject* object1, igObject* object2) {
    return vfuncAC(object1, object2);
}

bool igMetaField::vfuncB8(igObject* object1, igObject* object2) {
    return 1;
}

extern "C" bool func_0015CFF0(igMetaField* field, igObject* object1, igObject* object2);

int igMetaField::vfuncA8(igObject* object1, igObject* object2) {
    return !func_0015CFF0(this, object1, object2);
}

void igMetaField::vfuncA0(igObject* object, igMetaFieldVisitFunction function, void* userData) {
}

void igMetaField::vfunc74(igObject* object) {
}

void igMetaField::vfunc78(igObject* object) {
}

void igMetaField::vfunc7C(igObject* object) {
}

void igMetaField::vfunc80(igObject* object) {
}

void igMetaField::vfunc9C(igObject* object, int recurse, const char* indent) {
    igStringRef value = vfuncDC((char*)object + _offset, 0);
    if (!indent) {
        indent = &D_0046E83C;
    }
    func_00164010(D_0042AD90, indent, _fieldName._string, value._string);
    func_00164260();
}

void igMetaField::vfunc58(igObject* object, void* value) {
    memcpy((char*)object + _offset, value, _size);
}

extern "C" void func_0015D1E0(igMetaField* field, igObject* object, igMetaField* source, char* data) {
    field->vfunc58(object, data + source->_offset);
}

void igMetaField::vfuncC8(void* data, int count) {
    int size = _size;
    int i = 0;
    int j;
    if (size == 1) {
        return;
    }
    int half = size >> 1;
    for (; i < count; i++) {
        int first = i * size;
        int last = (i + 1) * size - 1;
        for (j = 0; j < half; j++) {
            unsigned char* a = (unsigned char*)data + (j + first);
            unsigned char* b = (unsigned char*)data + (last - j);
            unsigned char t = *a;
            *a = *b;
            *b = t;
        }
    }
}

void igMetaField::vfuncCC(igObject* object) {
    vfuncC8((char*)object + _offset, 1);
}

void igMetaField::vfunc3C() {
    igObject::vfunc3C();
    func_0015C490(this);
}

extern "C" igObject* func_0015D610(igMetaObject* meta);
/* A new instance of meta's class (default pool) as a counted reference: the creation's own
   reference is dropped once the local holds one. */
extern "C" igObjectRef func_0015D2C0(igMetaObject* meta) {
    igObjectRef object(func_0015D610(meta));
    if (object) {
        igObjectRef::release(object);
    }
    return object;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D390);

igMetaObject::igMetaObject(igMetaObject* meta, int flag) : igObject(meta, flag) {
    _metaFields = NULL;
    _instances = NULL;
    _children = NULL;
    _parent = NULL;
    _abstractProxy = NULL;
    _writeProxy = NULL;
    _templateObject = NULL;
    _volatile = false;
    _persistent = true;
    _name = NULL;
    _abstractState = false;
    _majorVersion = 1;
    _minorVersion = 0;
    _index = 0;
    _id = 0;
    _metaFields = (__internalObjectList*)func_00124F30(NULL);
    _runTimeSize = 0;
    _instanceCount = 0;
    _validity = 0;
    _sizeofSize = -1;
    _setupFunction = NULL;
    _cleanupFunction = NULL;
    _instanceFunction = NULL;
    _getMetaObjectFunction = NULL;
    _requiredAlignment = 4;
    _poolName = NULL;
}

extern "C" igObject* func_0015D610(igMetaObject* meta) {
    return func_0015D620(meta, D_00470AA0);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015D750);

extern "C" void func_0015DA50(igMetaObject* meta, igMetaField* field);
extern "C" igMetaField* func_0015DB30(igMetaObject* meta, int index);
/* Makes parent meta's parent: adds meta to the parent's children (the list made on first use),
   then copies the parent's vtable, alignment and sizes and inherits each of its fields. */
extern "C" void func_0015D850(igMetaObject* meta, igMetaObject* parent) {
    if (parent) {
        if (!parent->_children) {
            parent->_children = (__internalObjectList*)func_00124F30(D_00470908->_metaObjectPool);
        }
        func_0014CFB0(parent->_children, meta);
        meta->_parent = parent;
        meta->_vTablePointer = parent->_vTablePointer;
        meta->_requiredAlignment = meta->_parent->_requiredAlignment;
        meta->_runTimeSize = meta->_parent->_runTimeSize;
        meta->_sizeofSize = meta->_parent->_sizeofSize;
        int count = parent->_metaFields->_count;
        for (int i = 0; i < count; i++) {
            func_0015DA50(meta, func_0015DB30(parent, i));
        }
    }
}

/* The class's instance count, plus its subclasses' when recursive. */
extern "C" int func_0015D920(igMetaObject* meta, bool recursive) {
    int total = meta->_instanceCount;
    if (recursive && meta->_children) {
        int i;
        int count = meta->_children->_count;
        for (i = 0; i < count; i++) {
            total += func_0015D920((igMetaObject*)meta->_children->_data[i], true);
        }
    }
    return total;
}

extern "C" void func_0015D9B0(igMetaObject* meta, const char* name) {
    meta->_name = name;
}

extern "C" void func_0015DA50(igMetaObject* meta, igMetaField* field) {
    func_0014CFB0(meta->_metaFields, field);
}

/* Sets field up (func_0015C6B0) and appends it to meta's fields. */
extern "C" void func_0015DA60(igMetaObject* meta, igMetaField* field) {
    func_0015C6B0(field);
    func_0015DA50(meta, field);
}

extern "C" void func_0015DAA0(igMetaObject* meta, int index, igMetaField* field) {
    func_0015C6B0(field);
    __internalObjectList* list = meta->_metaFields;
    if (index >= (list->_data == NULL ? 0 : (int)(func_0014F670(list->_data) / sizeof(igObject*)))) {
        func_0014CC20(list, index);
    }
    list->_data[index] = field;
}

extern "C" igMetaField* func_0015DB30(igMetaObject* meta, int index) {
    return (igMetaField*)meta->_metaFields->_data[index];
}

extern "C" igMetaField* func_0015DB50(igMetaObject* meta, const char* name) {
    return (igMetaField*)func_0014CD10(meta->_metaFields, igMetaField_k_fieldName, name);
}

/* Appends one field per factory, each made in the ark's meta-object pool. */
extern "C" void func_0015DB70(igMetaObject* meta, igMetaFieldFactory* factories, int count) {
    int i;
    for (i = 0; i < count; i++) {
        func_0015DA50(meta, factories[i](D_00470908->_metaObjectPool));
    }
}

/* Names the fields from first on and sets their index slots and offsets, then finishes each. */
extern "C" void func_0015DBF0(igMetaObject* meta, const char** names, igMetaField*** slots, int* offsets,
                              int first) {
    int count = func_0015E070(meta);
    int i;
    for (i = 0; first < count; first++, i++) {
        igMetaField* field = (igMetaField*)meta->_metaFields->_data[first];
        func_0015C3A0(field, names[i], slots[i], offsets[i], meta);
        func_0015C6B0(field);
    }
}

#ifdef NON_MATCHING
/* Lays out a class's fields: run-time fields take offsets growing down from 0, aligned; fields the
   class does not share with its parent take their index (less the run-time fields before them) and
   the class as owner. Sets the required alignment, the run-time size (unless _sizeofSize is -1) and
   validity bit 4, then hands the class to the ark core (func_00137060). */
extern "C" void func_0015DCC0(void* object) {
    igMetaObject* meta = (igMetaObject*)object;
    int count = func_0015E070(meta);
    int offset = 0;
    int size = 0;
    int alignment = 4;
    int runTime = 0;
    unsigned short required = 4;
    for (int i = 0; i < count; i++) {
        igMetaField* field = func_0015DB30(meta, i);
        unsigned short fieldAlignment = field->vfunc64();
        if (required < fieldAlignment) {
            required = fieldAlignment;
        }
        if (field->_isRunTime) {
            runTime++;
            offset = (offset - field->_size) & ~(fieldAlignment - 1);
            field->_offset = offset;
        } else {
            bool own = false;
            if (!meta->_parent || func_0015E070(meta->_parent) <= i) {
                own = true;
            } else if (func_0015DB30(meta->_parent, i) != field) {
                own = true;
            }
            if (own) {
                field->_internalIndex = i - runTime;
                field->_parentMetaObject = meta;
            }
            alignment = fieldAlignment < alignment ? alignment : fieldAlignment;
        }
        if (field->_offset + field->_size > size) {
            size = field->_offset + field->_size;
        }
    }
    meta->_requiredAlignment = required;
    if (meta->_sizeofSize != -1) {
        meta->_runTimeSize = -(offset & ~(alignment - 1));
    }
    meta->_validity |= 4;
    func_00137060(D_00470908, meta);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015DCC0);
#endif

extern "C" bool func_0015DE80(igMetaObject* meta, igMetaObject* base) {
    while (meta) {
        if (base == meta) {
            return true;
        }
        meta = meta->_parent;
    }
    return false;
}

extern "C" int func_0015DEB0(igMetaObject* meta) {
    __internalObjectList* children = meta->_children;
    if (children == NULL) {
        return 0;
    }
    return children->_count;
}

extern "C" __internalObjectList* func_0015DED0(igMetaObject* meta) {
    return meta->_children;
}

extern "C" igMetaObject* func_0015DEE0(igMetaObject* meta, int index) {
    return (igMetaObject*)meta->_children->_data[index];
}

/* The class at a preorder index in this class's subtree (0 is the class itself). */
extern "C" igMetaObject* func_0015DF00(igMetaObject* meta, int index) {
    if (index == 0) {
        return meta;
    }
    if (meta->_children == NULL) {
        return NULL;
    }
    int count = meta->_children->_count;
    int base = 1;
    for (int i = 0; i < count; i++) {
        igMetaObject* child = (igMetaObject*)meta->_children->_data[i];
        int next = func_0015DFD0(child);
        next += base;
        if (index < next) {
            return func_0015DF00(child, index - base);
        }
        base = next;
    }
    return NULL;
}

extern "C" int func_0015DFD0(void* object) {
    igMetaObject* meta = (igMetaObject*)object;
    if (meta->_children == NULL) {
        return 1;
    }
    int total = 1;
    int count = meta->_children->_count;
    for (int i = 0; i < count; i++) {
        total += func_0015DFD0(meta->_children->_data[i]);
    }
    return total;
}

extern "C" igMetaObject* func_00136F80(igArkCore* core, const char* name);

extern "C" igMetaObject* func_0015E060(const char* name) {
    return func_00136F80(D_00470908, name);
}

extern "C" int func_0015E070(igMetaObject* meta) {
    return meta->_metaFields->_count;
}

extern "C" void func_0015E080(void (*function)()) {
    func_00136FD0(D_00470908, function);
}

extern "C" void func_00136FE0(igArkCore* core, void (*function)(igMetaObject*));

extern "C" void func_0015E090(void (*function)(igMetaObject*)) {
    func_00136FE0(D_00470908, function);
}

void igMetaObject::vfunc2C() {
    if (_parent) {
        func_0014CEC0(_metaFields, func_0015E070(_parent));
        for (int i = func_0015E070(_parent) - 1; i >= 0; i--) {
            igObject* field = _metaFields->_data[i];
            if (field != _parent->_metaFields->_data[i]) {
                igObjectRef::release(field);
            }
        }
    } else {
        func_0014CEC0(_metaFields, 0);
    }
    __internalObjectList* list = _metaFields;
    if (0 >= (list->_data == NULL ? 0 : (int)(func_0014F670(list->_data) / sizeof(igObject*)))) {
        func_0014CC20(list, 0);
    }
    list->_count = 0;
    if (_children) {
        igObjectRef::release(_children);
    }
}

/* Adds a run-time field to a class and to every class below it. */
extern "C" void func_0015E1E0(igMetaObject* meta, igMetaField* field) {
    meta->_validity &= ~4;
    field->_isRunTime = true;
    field->_parentMetaObject = meta;
    func_0015C6B0(field);
    int index = func_0014CFB0(meta->_metaFields, field);
    int count = func_0015DFD0(meta);
    for (int i = 1; i < count; i++) {
        igMetaObject* child = func_0015DF00(meta, i);
        child->_validity &= ~4;
        func_0014CDB0(child->_metaFields, index, field);
    }
    field->_refCount++;
}

extern "C" void func_0015E2B0(igMetaObject* meta, igMetaField* field) {
    func_0015E1E0(meta, field);
    func_0015E2E0(meta);
}

extern "C" void func_0015E2E0(igMetaObject* meta) {
    int count = func_0015DFD0(meta);
    for (int i = 0; i < count; i++) {
        func_0015DCC0(func_0015DF00(meta, i));
    }
}

void igMetaObject::vfunc40() {
    if (_children) {
        _children->_refCount++;
    }
    if (_metaFields) {
        _metaFields->_refCount++;
        for (int i = 0; i < func_0015E070(this); i++) {
            if (func_0015DB30(this, i)->_parentMetaObject == this) {
                func_0015DB30(this, i)->_refCount++;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E3E0);

extern "C" int func_0015E510(igMetaObject* meta) {
    int count = 0;
    int i;

    for (i = 0; i < func_0015E070(meta); i++) {
        if (!func_0015DB30(meta, i)->_isRunTime) {
            count++;
        }
    }
    return count;
}

/* Sets a meta object's index in the ark core's meta-object list, appending it when absent. */
extern "C" void func_0015E580(igMetaObject* meta) {
    meta->_index = D_00470908->_metaObjectList->indexOf(meta);
    if (meta->_index == -1) {
        func_00136F70(D_00470908, meta);
        meta->_index = D_00470908->_metaObjectList->indexOf(meta);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015E830);

extern "C" void func_0015EC00(igNamedObject* object, const char* name) {
    object->_name = name;
}

extern "C" igObject* func_0015ECA0(igDataList* list, igMetaField* field, int value) {
    int i;
    int count;
    if (!field) {
        return NULL;
    }
    count = list->_count;
    for (i = 0; i < count; i++) {
        igObject* object = ((igObject**)list->_data)[i];
        if (object && *(int*)((char*)object + field->_offset) == value) {
            return object;
        }
    }
    return NULL;
}

igObject::igObject() {
}

igObject::igObject(igMetaObject* meta) {
    func_0015EF40(this, _Meta);
}

igObject::igObject(igMetaObject* meta, int flag) {
    _countBits._count = 1;
    _countBits._flag = false;
    if (D_00470908->_poolsReady) {
        igMemoryPool* pool = func_00152580(func_00160B60(this));
        if (pool) {
            _countBytes._poolIndex = pool->vfunc154();
        } else {
            _countBytes._poolIndex = 0;
        }
    } else {
        _countBytes._poolIndex = 0;
    }
}

void igObject::vfunc08(int arg) {
}

void igObject::vfunc0C() {
}

void igObject::vfunc10(igObject* source) {
}

void igObject::vfunc20(int arg) {
}

void igObject::vfunc24() {
}

void igObject::vfunc14(igObject* source) {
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

void igObject::vfunc48(igMetaObject* meta) {
}

void igObject::vfunc4C(igMetaObject* meta) {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015EF40);

extern "C" void func_0015F6C0(igObject* object);

extern "C" void func_0015F060(igObject* object, igMetaObject* meta) {
    *(void**)((char*)object + D_00470908->_vTablePointerOffset) = meta->_vTablePointer;
    object->_countBits._count = 1;
    object->_countBits._flag = false;
    igMemoryPool* pool = func_00152580(func_00160B60(object));
    if (pool) {
        object->_countBytes._poolIndex = pool->vfunc154();
    } else {
        object->_countBytes._poolIndex = 0;
    }
    func_0015F6C0(object);
}

/* Finishes a read object: hands it its type meta (slot 0x4C) when that meta has an abstract
   proxy, runs its slots 0x08, 0x30 and 0x20, then counts it in its class meta and adds it to
   the meta's instance list when there is one. */
extern "C" void func_0015F110(void* ref, igMetaObject* meta) {
    igObject* object = (igObject*)ref;
    if (meta && meta->_abstractProxy) {
        object->vfunc4C(meta);
    }
    object->vfunc08(0);
    object->vfunc30(false);
    object->vfunc20(1);
    igMetaObject* objectMeta = object->getMeta();
    if (objectMeta) {
        objectMeta->_instanceCount++;
        if (objectMeta->_instances) {
            func_0014CFB0(objectMeta->_instances, object);
        }
    }
}

extern "C" igObject* func_0015F540(igMemoryPool* pool);

extern "C" void func_0015F1D0() {
    if (!igObject::_Meta->isRegistered()) {
        igObject* object = new (0) igObject;
        void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
        delete object;
        igObject::_Meta->_vTablePointer = vtable;
        igObject::_Meta->_instanceFunction = (void*)func_0015F540;
        igObject::_Meta->_sizeofSize = 8;
        func_0015DCC0(igObject::_Meta);
    }
}

extern "C" igObjectRef func_0015F280() {
    return igObjectRef(func_00124F30(D_00470908->_metaObjectPool), igTakeOver);
}

extern "C" igMetaField* D_00470B00;
extern "C" igMetaField* D_00470B08;
extern "C" char D_0042ADB0[];
extern "C" char D_0042ADC0[];

/* Adds two static fields to igObject's meta object (slots D_00470B00 and D_00470B08, offset 4,
   reset method 3, not persistent). */
extern "C" void func_0015F2C0() {
    igMetaField* field;

    field = func_00117A90(NULL);
    func_0015C490(field);
    field->_offset = 4;
    field->_externalEnumStorage = &D_00470B00;
    func_0016DF50(field, 0);
    func_0015C570(field, D_0042ADB0);
    field->_persistent = false;
    field->_resetMethod = 3;
    func_0015DA60(igObject::_Meta, field);

    field = func_00117A90(NULL);
    func_0015C490(field);
    field->_offset = 4;
    field->_externalEnumStorage = &D_00470B08;
    func_0016DF50(field, 0);
    func_0015C570(field, D_0042ADC0);
    field->_persistent = false;
    field->_resetMethod = 3;
    func_0015DA60(igObject::_Meta, field);
}

void* igObject::operator new(size_t size, int extra, igMemoryPool* pool) {
    if (pool == NULL) {
        pool = D_00470AA0;
    }
    return (char*)pool->vfuncC4(size + extra) + extra;
}

void* igObject::operator new(size_t size, int extra) {
    return (char*)D_00470AA0->vfuncC4(size + extra) + extra;
}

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

/* Calls slot 0x7C of each field the object's class adds to igObject's, when the class is
   registered or the ark core allows it. */
extern "C" void func_0015F6C0(igObject* object) {
    igMetaObject* meta = object->getMeta();
    if ((meta && meta->isRegistered()) || !D_00470908->_unknown14 || D_00470908->_poolsReady) {
        __internalObjectList* fields = meta->_metaFields;
        int count;
        int i;
        i = igObject::_Meta->_metaFields->_count;
        count = fields->_count;
        for (; i < count; i++) {
            ((igMetaField*)fields->_data[i])->vfunc7C(object);
        }
    }
}

/* Calls slot 0x74 of each field the object's class adds to igObject's, then slot 0x08 with 1. */
extern "C" void func_0015F790(igObject* object) {
    __internalObjectList* fields = object->getMeta()->_metaFields;
    int count;
    int i;
    i = igObject::_Meta->_metaFields->_count;
    count = fields->_count;
    for (; i < count; i++) {
        ((igMetaField*)fields->_data[i])->vfunc74(object);
    }
    object->vfunc08(1);
}

/* Runs func_0015C5E0 on each field the object's class adds to igObject's, then resets it. */
extern "C" void func_0015F840(igObject* object) {
    __internalObjectList* fields = object->getMeta()->_metaFields;
    int count;
    int i;
    i = igObject::_Meta->_metaFields->_count;
    count = fields->_count;
    for (; i < count; i++) {
        func_0015C5E0((igMetaField*)fields->_data[i], object);
    }
    object->vfunc30(true);
}

extern "C" void func_0015F840(igObject* object); /* hand: alch39 */

/* Runs func_0015C5E0 on each field the object's class adds to igObject's, except reference
   fields that construct their object, then resets it. */
extern "C" void func_0015F8E0(igObject* object) {
    __internalObjectList* fields = object->getMeta()->_metaFields;
    int count;
    int i;
    i = igObject::_Meta->_metaFields->_count;
    count = fields->_count;
    for (; i < count; i++) {
        igMetaField* field = (igMetaField*)fields->_data[i];
        if (!func_00160B00(field, igRefMetaField::_Meta) || !((igRefMetaField*)field)->_construct) {
            func_0015C5E0(field, object);
        }
    }
    object->vfunc30(true);
}

/* Calls slot 0x0C, then clears each field the object's class adds to igObject's (slot 0x78). */
extern "C" void func_0015F9B0(igObject* object) {
    __internalObjectList* fields;
    int count;
    int i;
    object->vfunc0C();
    fields = object->getMeta()->_metaFields;
    i = igObject::_Meta->_metaFields->_count;
    count = fields->_count;
    for (; i < count; i++) {
        ((igMetaField*)fields->_data[i])->vfunc78(object);
    }
}

/* Calls slot 0x80 of each meta field the object's class adds to igObject's. */
extern "C" void func_0015FA50(igObject* object) {
    __internalObjectList* fields = object->getMeta()->_metaFields;
    int count = fields->_count;
    for (int i = igObject::_Meta->_metaFields->_count; i < count; i++) {
        ((igMetaField*)fields->_data[i])->vfunc80(object);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0015FAE0);

extern "C" int func_0015C780(igMetaField* field, igObject* object, char* place, igIGBFile* file, bool swap);

/* Writes an object to place: its meta index, its size, then each persistent field the class adds to
   igObject's (func_0015C780); swaps the header when endianSwap. Returns the object's size. */
extern "C" int func_0015FBB0(igObject* object, char* place, igIGBFile* file, igMetaObjectList* metaObjects, bool endianSwap) {
    igMetaObject* objectMeta = ((igObject*)object)->getMeta();
    if (!objectMeta->_persistent) {
        return 0;
    }
    ((igObject*)object)->vfunc34();
    int index = 0;
    igMetaObject* meta = objectMeta->_writeProxy ? objectMeta->_writeProxy() : objectMeta;
    if (metaObjects) {
        index = func_0015E3E0(metaObjects, meta);
    }
    int count = func_0015E070(meta);
    int i = func_0015E070(igObject::_Meta);
    ((int*)place)[0] = index;
    ((int*)place)[1] = func_0015FAE0((igObject*)object);
    if (endianSwap) {
        if (!D_0046FCC8) {
            igIntMetaField::registerClass();
        }
        D_0046FCC8->vfuncC8(place, 2);
    }
    place += 8;
    for (; i < count; i++) {
        igMetaField* field = func_0015DB30(meta, i);
        if (field->_persistent == true && !field->_isRunTime) {
            place += func_0015C780(field, (igObject*)object, place, file, endianSwap);
        }
    }
    return func_0015FAE0((igObject*)object);
}

/* Reads an object from place: swaps the header when endianSwap, then reads each field the class
   adds to igObject's (func_0015C7D0), resetting run-time fields and fields past the stored count.
   Returns the object's size from the header. */
extern "C" int func_0015FD50(igObject* object, char* place, igIGBFile* file, igMetaObjectList* metaList,
                             bool endianSwap) {
    igMetaObject* meta = ((igObject*)object)->getMeta();
    if (!meta->_persistent) {
        return 0;
    }
    if (endianSwap) {
        if (!D_0046FCC8) {
            igIntMetaField::registerClass();
        }
        D_0046FCC8->vfuncC8(place, 3);
    }
    char* data = place + 12;
    int i = func_0015E070(igObject::_Meta);
    int count = func_0015E070(meta);
    int runTime = 0;
    int read = 0;
    for (; i < count; i++) {
        igMetaField* field = func_0015DB30(meta, i);
        if (field->_isRunTime) {
            runTime++;
            field->vfunc74((igObject*)object);
            if (!func_00160B00(field, igRefMetaField::_Meta) || !((igRefMetaField*)field)->_construct) {
                func_0015C5E0(field, (igObject*)object);
            }
        } else if (read >= ((int*)place)[2]) {
            field->vfunc74((igObject*)object);
            if (!func_00160B00(field, igRefMetaField::_Meta) || !((igRefMetaField*)field)->_construct) {
                func_0015C5E0(field, (igObject*)object);
            }
        } else {
            if (endianSwap) {
                if (!D_0046F5C8) {
                    igShortMetaField::registerClass();
                }
                D_0046F5C8->vfuncC8(data, 2);
            }
            if (i < *(short*)data + runTime) {
                field->vfunc74((igObject*)object);
                if (!func_00160B00(field, igRefMetaField::_Meta) || !((igRefMetaField*)field)->_construct) {
                    func_0015C5E0(field, (igObject*)object);
                }
                if (endianSwap) {
                    if (!D_0046F5C8) {
                        igShortMetaField::registerClass();
                    }
                    D_0046F5C8->vfuncC8(data, 2);
                }
            } else {
                read++;
                data += func_0015C7D0(field, (igObject*)object, data, file, endianSwap);
            }
        }
    }
    int size = ((int*)place)[1];
    if (endianSwap) {
        if (!D_0046FCC8) {
            igIntMetaField::registerClass();
        }
        D_0046FCC8->vfuncC8(place, 3);
    }
    ((igObject*)object)->vfunc3C();
    return size;
}

#ifdef NON_MATCHING
/* Reads an object from place (version 5 and later): swaps the header when endianSwap, then reads
   the fields listed for the object's stored class (the file's per-object field index lists),
   resetting the other fields. Returns the object's size from the header. */
/* The index of the next field stored in the file, the class's field count after the last one. */
static inline short nextStoredField(igShortList* stored, int read, int& next, int count) {
    if (read == stored->_count) {
        return count;
    }
    return ((short*)stored->_data)[next++];
}
extern "C" int func_00160060(void* object, char* place, igIGBFile* file, igMetaObjectList* metaList,
                             bool endianSwap) {
    short limit;
    igMetaObject* meta = ((igObject*)object)->getMeta();
    if (!meta->_persistent) {
        return 0;
    }
    igShortListList* indices = file->_metaFieldPerObjectIndices._ptr;
    if (endianSwap) {
        if (!D_0046FCC8) {
            igIntMetaField::registerClass();
        }
        D_0046FCC8->vfuncC8(place, 2);
    }
    igShortList* stored = ((igShortList**)indices->_data)[*(int*)place];
    char* data = place + 8;
    int i = func_0015E070(igObject::_Meta);
    int count = func_0015E070(meta);
    int read = 0;
    int next = 0;
    limit = nextStoredField(stored, read, next, count);
    for (; i < count; i++) {
        igMetaField* field = func_0015DB30(meta, i);
        if (i < limit) {
            field->vfunc74((igObject*)object);
            if (!func_00160B00(field, igRefMetaField::_Meta) || !((igRefMetaField*)field)->_construct) {
                func_0015C5E0(field, (igObject*)object);
            }
        } else {
            read++;
            data += func_0015C810(field, (igObject*)object, data, file, endianSwap);
            limit = nextStoredField(stored, read, next, count);
        }
    }
    int size = ((int*)place)[1];
    if (endianSwap) {
        if (!D_0046FCC8) {
            igIntMetaField::registerClass();
        }
        D_0046FCC8->vfuncC8(place, 2);
    }
    ((igObject*)object)->vfunc3C();
    return size;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160060);
#endif

extern "C" const char D_0042ADD0[];
extern "C" const char D_0042ADE8[];
extern "C" const char D_0042ADF0[];
extern "C" const char D_0042ADF8[];

/* Prints an object: a header line with its class name, then (when recurse is set) each field
   past igObject's own through the field's slot 0x9C, one level deeper and indented further. */
extern "C" void func_001602C0(igObject* object, int recurse, const char* indent) {
    __internalObjectList* fields;
    char* buffer;
    unsigned int count;
    unsigned int i;

    fields = object->getMeta()->_metaFields;
    func_00164010(D_0042ADD0, indent, object, object->getMeta()->_name._string);
    func_00164260();
    if (recurse) {
        buffer = (char*)func_00160BA0(object, (strlen(indent) + 2) * 4);
        sprintf(buffer, D_0042ADE8, indent);
        object->vfunc44();
        count = fields->_count;
        i = igObject::_Meta->_metaFields->_count;
        func_00164010(D_0042ADF0, indent);
        func_00164260();
        for (; i < count; i++) {
            ((igMetaField*)fields->_data[i])->vfunc9C(object, recurse - 1, buffer);
        }
        func_00164010(D_0042ADF8, indent);
        func_00164260();
        func_00160D80(object, buffer);
    }
}

/* Runs func_0015CA50 with source on each field the object's class adds to igObject's. */
extern "C" void func_00160430(igObject* object, igObject* source) {
    __internalObjectList* fields = object->getMeta()->_metaFields;
    int count = fields->_count;
    for (int i = func_0015E070(igObject::_Meta); i < count; i++) {
        func_0015CA50((igMetaField*)fields->_data[i], object, source);
    }
}

/* Deep copy: slot 0x44 on both objects, func_0015CA40 with source on each field the class adds to igObject's, then slot 0x10. */
extern "C" void func_001604D0(igObject* object, igObject* source) {
    igMetaObject* meta = object->getMeta();
    object->vfunc44();
    source->vfunc44();
    __internalObjectList* fields = meta->_metaFields;
    int count = fields->_count;
    for (int i = func_0015E070(igObject::_Meta); i < count; i++) {
        func_0015CA40((igMetaField*)fields->_data[i], object, source);
    }
    object->vfunc10(source);
}

/* Shallow copy: func_0015CA30 with source on each field the class adds to igObject's, then slot 0x14. */
extern "C" void func_001605A0(igObject* object, igObject* source) {
    __internalObjectList* fields = object->getMeta()->_metaFields;
    int count = fields->_count;
    for (int i = func_0015E070(igObject::_Meta); i < count; i++) {
        func_0015CA30((igMetaField*)fields->_data[i], object, source);
    }
    object->vfunc14(source);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160750);

extern "C" bool func_00160850(igObject* object1, igObject* object2) {
    int i;
    __internalObjectList* fields;
    int count;
    if (object2->getMeta() != object1->getMeta()) {
        return false;
    }
    fields = object1->getMeta()->_metaFields;
    count = fields->_count;
    for (i = func_0015E070(igObject::_Meta); i < count; i++) {
        if (!func_0015CFF0((igMetaField*)fields->_data[i], object1, object2)) {
            return false;
        }
    }
    return true;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160930);

extern "C" void func_00160A30(igObject* object, igObject* source, int mode) {
    switch (mode) {
    case 1:
        func_001604D0(object, source);
        break;
    case 0:
        func_001605A0(object, source);
        break;
    case 2:
        func_00160430(object, source);
        break;
    }
}

extern "C" igObject* func_00160A90(igObject* object, int mode) {
    igObject* copy = (igObject*)func_0015D620(object->getMeta(), func_00160E30(object));
    func_00160A30(copy, object, mode);
    return copy;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160B00);

extern "C" void* func_00160B60(igObject* object) {
    return (char*)object - object->getMeta()->_runTimeSize;
}

extern "C" igMemoryPool* func_00160E30(igObject* object);

extern "C" void* func_00160BA0(igObject* object, unsigned int size) {
    return func_00160E30(object)->vfuncC4(size);
}

extern "C" void* func_00160BE0(igObject* owner, unsigned int size, unsigned short align) {
    return func_00160E30(owner)->alloc(size, align);
}

extern "C" void* func_00160C30(igObject* object, unsigned int count, unsigned int size) {
    return func_00160E30(object)->vfuncCC(count, size);
}

extern "C" void* func_00160C80(igObject* object, void* block, unsigned int size) {
    return func_00160E30(object)->vfuncD4(block, size);
}

extern "C" void* func_00160CD0(igObject* object, void* block, unsigned int size, unsigned short alignment) {
    return func_00160E30(object)->vfuncD8(block, size, alignment);
}

/* Frees a block through the object's memory pool. */
extern "C" void func_00160D30(igObject* object, void* block) {
    if (block) {
        func_00160E30(object)->vfuncF4(block);
    }
}

/* Frees a block through the object's memory pool (a second copy of 0x160D30). */
extern "C" void func_00160D80(igObject* object, void* block) {
    if (block) {
        func_00160E30(object)->vfuncF4(block);
    }
}

extern "C" char* func_00160DD0(igObject* object, const char* string) {
    char* copy = (char*)func_00160BA0(object, strlen(string) + 1);
    strcpy(copy, string);
    return copy;
}

extern "C" igMemoryPool* func_00152790(int index);
extern "C" igMemoryPool* func_00160E30(igObject* object) {
    return func_00152790(object->_countBytes._poolIndex);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00160E40);

void igObjectDirEntry::vfunc2C() {
    vfunc54(NULL);
    igObject::vfunc2C();
}

/* Shares object entries through the file's entry pool, as igMemoryDirEntry::vfunc60: an entry
   of the same type meta and name is returned in place of this one, else this one is added. */
igDirEntry* igObjectDirEntry::vfunc60(igIGBFile* file) {
    igRef<igObjectList> pool = file->_entryPool;
    if (!pool) {
        return this;
    }
    int i;
    igObjectDirEntry* entry;
    int index = getMeta()->_index;
    if (pool->_count <= index) {
        func_00161BB0(pool, index + 1);
        pool->setObject(index, NULL);
    }
    igRef<igObjectList> list = igDynamicCast<igObjectList>(((igObject**)pool->_data)[index]);
    if (!list) {
        list.instantiate(file->_temporaryMemoryPool);
        pool->setObject(index, list);
    }
    int count = list->_count;
    _index = -1;
    igObjectList* entries = list;
    for (i = 0; i < count; i++) {
        entry = ((igObjectDirEntry**)entries->_data)[i];
        if (entry->_typeMeta._ptr == _typeMeta._ptr && entry->getName() == getName()) {
            return ((igObjectDirEntry**)list->_data)[i];
        }
    }
    func_00161B00(entries, this);
    return this;
}

igMetaObject* igObjectDirEntry::getMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc64__16igObjectDirEntryFPv);

void igObjectDirEntry::vfunc68(igObject* object) {
    if (object) {
        igObjectRef::release(object);
    }
}

extern "C" char D_00426D68[];
extern "C" void func_001613B0(igObjectDirEntry* entry, igMetaObject* meta) {
    entry->_typeMeta = meta;
    if (meta) {
        entry->_typeMetaName = meta->_name._string;
    } else {
        entry->_typeMetaName = D_00426D68;
    }
}

void igObjectDirEntry::vfunc54(void* arg) {
    igObject* object = (igObject*)arg;
    if (object) {
        igRef<igObject>::addRef(object);
    }
    if (_ref) {
        igRef<igObject>::release((igObject*)_ref);
    }
    _ref = object;
}

extern "C" int func_0015FBB0(igObject* object, char* place, igIGBFile* file, igMetaObjectList* metaObjects, bool endianSwap);
void igObjectDirEntry::vfunc90(igIGBFile* file) {
    char* place = file->vfunc64();
    int size = func_0015FBB0((igObject*)_ref, place, file, file->_metaObjectListInFile, file->_endianSwap);
    file->vfunc60(place + size);
}

void igObjectDirEntry::vfunc88(igIGBFile* file) {
    igObject* object = (igObject*)_ref;
    if (object != NULL) {
        igMetaObject* (*proxy)() = object->getMeta()->_writeProxy;
        if (proxy != NULL) {
            func_001613B0(this, proxy());
        }
    }
}

void igObjectDirEntry::vfunc8C(igIGBFile* file) {
    igObject* object = (igObject*)_ref;
    igMetaObject* meta = object->getMeta();
    if (meta->_writeProxy != NULL) {
        meta = meta->_writeProxy();
    }
    _typeMetaIndex = func_0015E3E0(file->_metaObjectListInFile, meta);
    int bufferSize = file->_objectBufferSize;
    file->_objectBufferSize = bufferSize + func_0015FAE0(object);
    file->_objectCount++;
}

extern "C" void func_0015F110(void* ref, igMetaObject* meta);
void igObjectDirEntry::vfunc80(bool useTypeMeta) {
    if (_ref != NULL) {
        if (useTypeMeta) {
            func_0015F110(_ref, _typeMeta);
        } else {
            func_0015F110(_ref, NULL);
        }
    }
}

void igObjectDirEntry::vfunc84(igIGBFile* file) {
    ((igObject*)_ref)->vfunc40();
}

/* Reads the entry's object at the file's read place and moves the place past it. */
extern "C" int func_0015FD50(igObject* object, char* place, igIGBFile* file, igMetaObjectList* metaList,
                             bool endianSwap); /* hand: rename7, rename30 */
void igObjectDirEntry::vfunc74(igIGBFile* file) {
    igObject* object = (igObject*)_ref;
    int size = func_0015FD50(object, file->vfunc64(), file, file->_metaObjectListInFile, file->_endianSwap);
    file->vfunc60(file->vfunc64() + size);
}

/* Second pass over the entry's object at the file's read place; moves the place past it. */
extern "C" int func_00160060(void* object, char* place, igIGBFile* file, igMetaObjectList* metaList,
                             bool endianSwap); /* hand: rename8 */
void igObjectDirEntry::vfunc78(igIGBFile* file) {
    void* object = _ref;
    int size = func_00160060(object, file->vfunc64(), file, file->_metaObjectListInFile, file->_endianSwap);
    file->vfunc60(file->vfunc64() + size);
}

void igObjectDirEntry::vfunc6C(igIGBFile* file) {
    if (_typeMetaIndex == -1) {
        _typeMeta = func_0015E060(_typeMetaName._string);
    } else {
        _typeMeta = ((igMetaObject**)file->_metaObjectListInFile->_data)[_typeMetaIndex];
    }
    if (_typeMeta) {
        igObject* object = func_0015D750(_typeMeta, file->_objectMemoryPool);
        if (!object) {
            file->_hasCriticalFailure = true;
            func_0013B360(file, _index, NULL);
        } else {
            func_0013B360(file, _index, object);
            igRef<igObject>::release(object);
        }
    } else {
        func_0013B360(file, _index, NULL);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc58__16igObjectDirEntryFv);

void igObjectDirEntry::vfunc5C(igObject* object) {
    if (object) {
        igObjectRef::release(object);
    }
}

/* igObjectList clear: releases every element, then zeroes the data. */
extern "C" void func_00161A50(igObjectList* list) {
    int count = list->_count;
    for (int i = 0; i < count; i++) {
        igObject* object = ((igObject**)list->_data)[i];
        if (object) {
            igObjectRef::release(object);
        }
    }
    if (list->_count) {
        memset(list->_data, 0, list->_count * sizeof(igObject*));
    }
}

extern "C" void func_00161B00(igObjectList* list, igObject* object) {
    if (object) {
        object->_refCount++;
    }
    int count = list->getCount();
    if (count < list->getCapacity()) {
        list->_count = count + 1;
        ((igObject**)list->_data)[count] = object;
    } else {
        func_0013A710(list, (int)object);
    }
}

extern "C" void func_00161B60(igObjectList* list, igObjectList* other) {
    igObject** data = (igObject**)other->_data;
    int count = other->_count;
    int i;
    for (i = 0; i < count; i++) {
        igObject* object = data[i];
        if (object) {
            igObjectRef::addRef(object);
        }
    }
    func_0013A8E0(list, other->_count, (const int*)other->_data);
}

extern "C" void func_00161BB0(igObjectList* list, int count) {
    int oldCount = list->_count;
    if (count <= oldCount) {
        for (int i = count; i < oldCount; i++) {
            igObject* object = ((igObject**)list->_data)[i];
            if (object) {
                object->_refCount--;
                if ((object->_refCount & 0x7FFFFF) == 0) {
                    func_0015F5D0(object);
                }
            }
        }
        for (int i = count; i < oldCount; i++) {
            ((igObject**)list->_data)[i] = NULL;
        }
        list->_count = count;
    } else {
        list->setCount(count, sizeof(igObject*));
        memset((igObject**)list->_data + oldCount, 0, (count - oldCount) * sizeof(igObject*));
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00161F10);

/* The element whose string field equals value, or NULL (also without a field or a value). */
extern "C" igObject* func_00161F90(igObjectList* list, igMetaField* field, const char* value) {
    if (!field || !value) {
        return NULL;
    }
    int i;
    int count = list->_count;
    for (i = 0; i < count; i++) {
        igObject* object = ((igObject**)list->_data)[i];
        const char* string = *(const char**)((char*)object + field->_offset);
        if (string && strcmp(string, value) == 0) {
            return object;
        }
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162050);

extern "C" int func_00162150(igObjectList* list, igMetaField* field, int value);
/* The element whose int field equals value, or NULL. */
extern "C" igObject* func_001620C0(igObjectList* list, igMetaField* field, int value) {
    if (field == NULL) {
        return NULL;
    }
    int index = func_00162150(list, field, value);
    if (index >= list->_count) {
        return NULL;
    }
    igObject* object = ((igObject**)list->_data)[index];
    int* slot = (int*)((char*)object + field->_offset);
    if (*slot != value) {
        return NULL;
    }
    return object;
}

/* Binary search of a list sorted on an unsigned field: the index of an object whose field
   equals value, else where value would go; -1 without a field. */
extern "C" int func_00162150(igObjectList* list, igMetaField* field, int value) {
    if (!field) {
        return -1;
    }
    int count = list->_count;
    if (count <= 0) {
        return 0;
    }
    int low = 0;
    int high = count - 1;
    while (low < high) {
        int mid = (low + high) >> 1;
        unsigned int key = *(unsigned int*)((char*)((igObject**)list->_data)[mid] + field->_offset);
        if (key < value) {
            low = mid + 1;
        } else if (value < key) {
            high = mid - 1;
        } else {
            return mid;
        }
    }
    if (*(unsigned int*)((char*)((igObject**)list->_data)[low] + field->_offset) < value) {
        return low + 1;
    }
    return low;
}

/* Sorts the list in place by an unsigned int field of its objects, smallest first (a bubble
   sort: passes over the list until one swaps nothing). */
extern "C" void func_00162210(igObjectList* list, igMetaField* field) {
    int i;
    int count;
    igObject* other;
    igObject* object;
    int swapped;
    unsigned int previous;
    unsigned int key;
    if (!field) {
        return;
    }
    swapped = 1;
    count = list->_count;
    if (count <= 1) {
        return;
    }
    while (swapped > 0) {
        swapped = 0;
        previous = *(unsigned int*)((char*)((igObject**)list->_data)[0] + field->_offset);
        for (i = 1; i < count; i++) {
            object = ((igObject**)list->_data)[i];
            key = *(unsigned int*)((char*)object + field->_offset);
            if (key < previous) {
                other = ((igObject**)list->_data)[i - 1];
                list->setObject(i, other);
                list->setObject(i - 1, object);
                swapped = 1;
            }
            previous = key;
        }
    }
}

void igObjectRefArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F798) {
        igObjectRefMetaField::registerClass();
    }
    D_0046F798->vfuncC8(data, count * num);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00162460);

int igObjectRefArrayMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    char* item = (char*)data;
    char* cur = (char*)memory;
    char* start = cur;
    for (int i = 0; i < _num; i++) {
        cur += igObjectRefMetaField::vfuncC4(item, cur, directory, swap);
        item += 4;
    }
    return cur - start;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc74__25igObjectRefArrayMetaFieldFP8igObject);

void igObjectRefArrayMetaField::vfunc78(igObject* object) {
    if (_destruct) {
        for (int i = 0; i < _num; i++) {
            igObject* ref = ((igObject**)((char*)object + _offset))[i];
            if (ref) {
                igObjectRef::release(ref);
            }
        }
    }
}

void igObjectRefArrayMetaField::vfunc80(igObject* object) {
    if (_persistent) {
        if (_refCounted) {
            for (int i = 0; i < _num; i++) {
                igObject* ref = ((igObject**)((char*)object + _offset))[i];
                if (ref) {
                    igObjectRef::release(ref);
                }
            }
        }
        igRefMetaField::vfunc80(object);
    }
}

void igObjectRefArrayMetaField::vfunc68(igObject* object) {
    for (int i = 0; i < _num; i++) {
        igObject* ref = ((igObject**)((char*)object + _offset))[i];
        if (ref) {
            func_0015F840(ref);
        }
    }
}

void igObjectRefArrayMetaField::vfunc70(igObject* object) {
    for (int i = 0; i < _num; i++) {
        func_00162460(this, object, i, ((igObject**)_default)[i]);
    }
}

void igObjectRefArrayMetaField::vfunc8C(igObject* object, void* source) {
    for (int i = 0; i < _num; i++) {
        func_00162460(this, object, i, ((igObject**)((char*)source + _offset))[i]);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc88__25igObjectRefArrayMetaFieldFP8igObjectPv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc90__25igObjectRefArrayMetaFieldFP8igObjectPv);

void igObjectRefArrayMetaField::vfunc94(igObject* object, void* source) {
    for (int i = 0; i < _num; i++) {
        igObject* ref = ((igObject**)((char*)object + _offset))[i];
        if (ref) {
            func_0015F840(ref);
        }
    }
}

int igObjectRefArrayMetaField::vfuncC0(void* data, void* memory, igDirectory* directory, bool swap) {
    char* item = (char*)data;
    char* cur = (char*)memory;
    char* start = cur;
    for (int i = 0; i < _num; i++) {
        cur += igObjectRefMetaField::vfuncC0(item, cur, directory, swap);
        item += 4;
    }
    return (cur - start + 3) & ~3;
}

unsigned short igObjectRefArrayMetaField::vfunc5C() {
    return _num * 4;
}

void igObjectRefArrayMetaField::vfuncA0(igObject* object, igMetaFieldVisitFunction function, void* userData) {
    for (int i = 0; i < _num; i++) {
        igObject* ref = ((igObject**)((char*)object + _offset))[i];
        if (ref) {
            func_00160930(ref, function, userData);
        }
    }
}

bool igObjectRefArrayMetaField::vfuncAC(igObject* object1, igObject* object2) {
    for (int i = 0; i < _num; i++) {
        igObject* field1 = ((igObject**)((char*)object1 + _offset))[i];
        igObject* field2 = ((igObject**)((char*)object2 + _offset))[i];
        if (field1 != field2) {
            if (!field1 || !field2) {
                return false;
            }
            if (func_00160850(field1, field2) == false) {
                return false;
            }
        }
    }
    return true;
}

bool igObjectRefArrayMetaField::vfuncB0(igObject* object1, igObject* object2) {
    for (int i = 0; i < _num; i++) {
        igObject* field1 = ((igObject**)((char*)object1 + _offset))[i];
        igObject* field2 = ((igObject**)((char*)object2 + _offset))[i];
        if (field1 != field2) {
            if (!field1 || !field2) {
                return false;
            }
            if (func_00160650(field1, field2) == false) {
                return false;
            }
        }
    }
    return true;
}

bool igObjectRefArrayMetaField::vfuncB4(igObject* object1, igObject* object2) {
    for (int i = 0; i < _num; i++) {
        igObject* field1 = ((igObject**)((char*)object1 + _offset))[i];
        igObject* field2 = ((igObject**)((char*)object2 + _offset))[i];
        if (field1 != field2) {
            if (!field1 || !field2) {
                return false;
            }
            if (func_00160750(field1, field2) == false) {
                return false;
            }
        }
    }
    return true;
}

void igObjectRefMetaField::vfunc2C() {
    func_00163120(this, 0);
    igRefMetaField::vfunc2C();
}

void igObjectRefMetaField::vfunc28() {
    igMetaField::vfunc28();
    vfunc84(NULL);
}

/* Stores value in the field of object; counted (value referenced, the old one released) when
   the field is ref-counted or destructs. */
extern "C" void func_00163050(igObjectRefMetaField* field, igObject* object, igObject* value) {
    igObject* old = *(igObject**)((char*)object + field->_offset);
    if (field->_refCounted || field->_destruct) {
        if (value) {
            igObjectRef::addRef(value);
        }
        if (old) {
            igObjectRef::release(old);
        }
    }
    *(igObject**)((char*)object + field->_offset) = value;
}

void igObjectRefMetaField::vfunc58(igObject* object, void* value) {
    func_00163050(this, object, *(igObject**)value);
}

unsigned short igObjectRefMetaField::vfunc5C() {
    return 4;
}

extern "C" void func_00163120(igMetaField* field, igObject* value) {
    *(igObjectRef*)field->_default = value;
}

int igObjectRefMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    int size = igRefMetaField::vfuncC4(data, memory, directory, swap);
    if (_refCounted || _destruct) {
        igObject* object = *(igObject**)data;
        if (object != NULL) {
            object->_refCount++;
        }
    }
    return size;
}

void igObjectRefMetaField::vfunc74(igObject* object) {
    if (_construct) {
        igMemoryPool* pool;
        if (_poolName._string && _poolName._string[0]) {
            pool = func_00159640(_poolName._string);
            if (!pool) {
                pool = func_00160E30(object);
            }
        } else {
            pool = func_00160E30(object);
        }
        igObject* value = func_0015D620(_metaObject, pool);
        func_00163050(this, object, value);
        if ((_refCounted || _destruct) && value) {
            igObjectRef::release(value);
        }
    }
}

void igObjectRefMetaField::vfunc78(igObject* object) {
    if (_destruct) {
        igObject* ref = *(igObject**)((char*)object + _offset);
        if (ref) {
            igObjectRef::release(ref);
        }
    }
}

void igObjectRefMetaField::vfunc80(igObject* object) {
    if (_refCounted) {
        igObject* ref = *(igObject**)((char*)object + _offset);
        if (ref) {
            igObjectRef::release(ref);
        }
    }
    igRefMetaField::vfunc80(object);
}

void igObjectRefMetaField::vfunc68(igObject* object) {
    igObject* ref = *(igObject**)((char*)object + _offset);
    if (ref != NULL) {
        func_0015F840(ref);
    }
}

void igObjectRefMetaField::vfunc70(igObject* object) {
    func_00163050(this, object, *(igObject**)_default);
}

void igObjectRefMetaField::vfunc8C(igObject* object, void* source) {
    func_00163050(this, object, *(igObject**)((char*)source + _offset));
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc88__20igObjectRefMetaFieldFP8igObjectPv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc90__20igObjectRefMetaFieldFP8igObjectPv);

void igObjectRefMetaField::vfunc94(igObject* object, void* source) {
    igObject* ref = *(igObject**)((char*)object + _offset);
    if (ref != NULL) {
        func_0015F840(ref);
    }
}

void igObjectRefMetaField::vfunc9C(igObject* object, int recurse, const char* indent) {
    func_00164010(D_0042AD80, indent, _fieldName._string, *(igObject**)((char*)object + _offset));
    func_00164260();
    if (recurse) {
        igObject* child = *(igObject**)((char*)object + _offset);
        if (child) {
            func_001602C0(child, recurse, indent);
        }
    }
}

void igObjectRefMetaField::vfuncA0(igObject* object, igMetaFieldVisitFunction function, void* userData) {
    igObject* ref = *(igObject**)((char*)object + _offset);
    if (ref) {
        func_00160930(ref, function, userData);
    }
}

int igObjectRefMetaField::vfuncA8(igObject* object1, igObject* object2) {
    return *(int*)((char*)object1 + _offset) - *(int*)((char*)object2 + _offset);
}

bool igObjectRefMetaField::vfuncAC(igObject* object1, igObject* object2) {
    igObject* field1 = *(igObject**)((char*)object1 + _offset);
    igObject* field2 = *(igObject**)((char*)object2 + _offset);
    if (field1 == field2) {
        return 1;
    }
    if (!field1 || !field2) {
        return 0;
    }
    return func_00160850(field1, field2);
}

bool igObjectRefMetaField::vfuncB0(igObject* object1, igObject* object2) {
    igObject* field1 = *(igObject**)((char*)object1 + _offset);
    igObject* field2 = *(igObject**)((char*)object2 + _offset);
    if (field1 == field2) {
        return 1;
    }
    if (!field1 || !field2) {
        return 0;
    }
    return func_00160650(field1, field2);
}

bool igObjectRefMetaField::vfuncB4(igObject* object1, igObject* object2) {
    igObject* field1 = *(igObject**)((char*)object1 + _offset);
    igObject* field2 = *(igObject**)((char*)object2 + _offset);
    if (field1 == field2) {
        return 1;
    } else if (field1 == 0 || field2 == 0) {
        return 0;
    } else {
        return func_00160750(field1, field2);
    }
}

igObjectRefMetaField::igObjectRefMetaField(igMetaObject* meta, int flag) : igRefMetaField(meta, flag) {
    _refCounted = true;
    _metaObject = 0;
    _size = 4;
}

/* Adds object to the map under name: a new igNamedObject carries the name. */
extern "C" void func_001638B0(igObjectStringMap* map, const char* name, igObject* object) {
    igRef<igNamedObject> entry(igNamedObject::instantiateFromPool(func_00160E30(map)), igTakeOver);
    func_0015EC00(entry, name);
    func_00161B00(map->_names, entry);
    func_00161B00(map->_data, object);
}

extern "C" int func_001639A0(igObjectStringMap* map, const char* name);

/* igObjectStringMap's value for name, or NULL. */
extern "C" igObject* func_00163950(igObjectStringMap* map, const char* name) {
    int index = func_001639A0(map, name);
    if (index == -1) {
        return 0;
    }
    return ((igObject**)map->_data->_data)[index];
}

/* Index of name's entry in the map, -1 when absent. */
extern "C" int func_001639A0(igObjectStringMap* map, const char* name) {
    igNamedObject* object = (igNamedObject*)func_00161F90(map->_names, igNamedObject_k_name, name);
    if (object == NULL) {
        return -1;
    }
    igNamedObjectList* names = map->_names;
    return names->find(object);
}

/* igObjectStringMap's entry count (called from func_002196D0 with func_00163A40/A60). */
extern "C" int func_00163A30(igObjectStringMap* map) {
    return map->_names->_count;
}

/* igObjectStringMap's value at index. */
extern "C" igObject* func_00163A40(igObjectStringMap* map, int index) {
    return ((igObject**)map->_data->_data)[index];
}

/* igObjectStringMap's name at index. */
extern "C" const char* func_00163A60(igObjectStringMap* map, int index) {
    igNamedObject* object = ((igNamedObject**)map->_names->_data)[index];
    if (!object) {
        return 0;
    }
    return object->_name._string ? object->_name._string : D_0042F108;
}

/* igObjectStringMap: releases and clears its names and its values (called from alchemy_1DDC30
   on its file cache). */
extern "C" void func_00163AB0(igObjectStringMap* map) {
    igObjectList* list;
    int count;
    int i;

    list = map->_names;
    count = list->_count;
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
    list = map->_data;
    count = list->_count;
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
/* Removes the map's entry at index: the last value and name move into its place and the last
   slot is removed from both lists. */
extern "C" void func_00163C10(igObjectStringMap* map, int index) {
    int count = func_00163A30(map);
    map->_data->setObject(index, ((igObject**)map->_data->_data)[count - 1]);
    map->_data->setObject(count - 1, NULL);
    map->_data->removeAt(map->_data->_count - 1);
    map->_names->setObject(index, ((igObject**)map->_names->_data)[count - 1]);
    map->_names->setObject(count - 1, NULL);
    map->_names->removeAt(map->_names->_count - 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00163C10);
#endif

extern "C" igFile* D_00470B10;

/* Sets the igFile D_00470B10, counted (the old one released first). */
extern "C" void func_00163F30(igFile* file) {
    if (D_00470B10) {
        igObjectRef::release(D_00470B10);
    }
    if (file) {
        igObjectRef::addRef(file);
    }
    D_00470B10 = file;
}

extern "C" igFile* D_00470B18;

/* Sets the igFile D_00470B18 (flushed by func_001642B0), counted. */
extern "C" void func_00163FA0(igFile* file) {
    if (D_00470B18) {
        igObjectRef::release(D_00470B18);
    }
    if (file) {
        igObjectRef::addRef(file);
    }
    D_00470B18 = file;
}

extern "C" void func_00164080(const char* format, va_list args);

/* printf-style output through func_00164080. */
extern "C" void func_00164010(const char* format, ...) {
    va_list args;
    va_start(args, format);
    func_00164080(format, args);
    va_end(args);
}

extern "C" bool D_0046E780; /* write the output to the igFile D_00470B10 */
extern "C" bool D_0046E784; /* echo the output to stdout */
extern "C" char D_004299E8[];
extern "C" int vprintf(const char* format, va_list args);
extern "C" int vsnprintf(char* buffer, size_t size, const char* format, va_list args);
/* Formats into a 4 KB buffer and writes it to the output file D_00470B10 (echoed with printf
   when D_0046E784), or prints it straight with vprintf when there is no file. */
extern "C" void func_00164080(const char* format, va_list args) {
    char buffer[0x1000];
    if (D_00470B10 && D_0046E780) {
        int n = vsnprintf(buffer, sizeof(buffer), format, args);
        if (n < 0 || n >= (int)sizeof(buffer)) {
            buffer[sizeof(buffer) - 1] = 0;
            n = sizeof(buffer);
        }
        D_00470B10->vfunc6C(buffer, n, 1);
        if (D_0046E784) {
            printf(D_004299E8, buffer);
        }
    } else if (D_0046E784) {
        vprintf(format, args);
    }
}

extern "C" void func_001641A0(const char* format, va_list args);

/* printf-style output through func_001641A0. */
extern "C" void func_00164130(const char* format, ...) {
    va_list args;
    va_start(args, format);
    func_001641A0(format, args);
    va_end(args);
}

extern "C" bool D_0046E788; /* write the error output to the igFile D_00470B18 */
extern "C" bool D_0046E78C; /* echo the error output to stderr */
extern "C" int vfprintf(FILE* stream, const char* format, va_list args);
/* The error twin of func_00164080: formats into a 4 KB buffer and writes it to the igFile
   D_00470B18 (echoed to stderr when D_0046E78C), or prints it straight to stderr when there
   is no file. */
extern "C" void func_001641A0(const char* format, va_list args) {
    char buffer[0x1000];
    if (D_00470B18 && D_0046E788) {
        int n = vsnprintf(buffer, sizeof(buffer), format, args);
        if (n < 0 || n >= (int)sizeof(buffer)) {
            buffer[sizeof(buffer) - 1] = 0;
            n = sizeof(buffer);
        }
        D_00470B18->vfunc6C(buffer, n, 1);
        if (D_0046E78C) {
            fprintf(stderr, D_004299E8, buffer);
        }
    } else if (D_0046E78C) {
        vfprintf(stderr, format, args);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164260);

extern "C" void func_001642B0() {
    if (D_00470B18) {
        D_00470B18->vfunc78();
    }
    fflush(stderr);
}

extern "C" void func_00164300(igPluginHelper* helper, const char* name, const char* location, igPluginRepository::LOCATION_TYPE type) {
    igRef<igPluginRepository> repository(igPluginRepository::instantiateFromPool(func_00160E30(helper)), igTakeOver);
    func_0015EC00(repository, name);
    repository->setLocation(location);
    repository->_locationType = type;
    func_00161B00(helper->_repositoryList, repository);
}

#ifdef NON_MATCHING
extern "C" const char* D_003F03E8;
extern "C" const char* D_003F03F0;
extern "C" int D_0042AE28;
extern "C" int D_0042AE30;
extern "C" char D_0046E82C;
extern "C" char D_0046E830;

/* Adds a plugin repository named name to the helper's list. A location starting with the
   prefix D_003F03E8 is relative to the Alchemy base, one starting with D_003F03F0 to the
   application base (the prefix is dropped); any other is absolute. The prefix lengths are
   taken once (D_0042AE28 and D_0042AE30, set flags D_0046E82C and D_0046E830). */
extern "C" void func_00164420(igPluginHelper* helper, const char* name, const char* location) {
    if (!D_0046E82C) {
        D_0042AE28 = strlen(D_003F03E8);
        D_0046E82C = 1;
    }
    if (!D_0046E830) {
        D_0042AE30 = strlen(D_003F03F0);
        D_0046E830 = 1;
    }
    igRef<igPluginRepository> repository(igPluginRepository::instantiateFromPool(func_00160E30(helper)), igTakeOver);
    func_0015EC00(repository, name);
    if (strncmp(location, D_003F03E8, D_0042AE28) == 0) {
        repository->setLocation(location + D_0042AE28);
        repository->_locationType = igPluginRepository::ALCHEMY_BASE;
    } else if (strncmp(location, D_003F03F0, D_0042AE30) == 0) {
        repository->setLocation(location + D_0042AE30);
        repository->_locationType = igPluginRepository::APPLICATION_BASE;
    } else {
        repository->setLocation(location);
        repository->_locationType = igPluginRepository::ABSOLUTE_BASE;
    }
    func_00161B00(helper->_repositoryList, repository);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164420);
#endif

igRef<igStringRefList> igFolder::vfunc58() {
    return NULL;
}

extern "C" char D_0042AE38[];
extern "C" unsigned int func_00165FC0(igRegistry* registry, int section);
extern "C" bool func_00166020(igRegistry* registry, int section, unsigned int index,
                              igRef<igStringObj>* key);
extern "C" void func_00164420(igPluginHelper* helper, const char* name, const char* location);
extern "C" bool func_001664F0(igRegistry* registry, int section, const char* name, igStringRefList* value,
                             int create);

/* Adds a plugin repository for each location listed under each key of the registry section
   D_0042AE38 (the key names the repository). */
extern "C" void func_001646F0(igPluginHelper* helper) {
    igRegistry* registry = D_00470908->_registry;
    int section = func_00165E70(registry, D_0042AE38, 1);
    if (section < 0) {
        return;
    }
    unsigned int count = func_00165FC0(registry, section);
    for (unsigned int i = 0; i < count; i++) {
        igRef<igStringObj> key;
        if (!func_00166020(registry, section, i, &key)) {
            continue;
        }
        igRef<igStringRefList> locations(igStringRefList::instantiateFromPool(func_00160E30(helper)), igTakeOver);
        if (!func_001664F0(registry, section, key->getString(), locations, 0)) {
            continue;
        }
        for (int j = 0; j < locations->_count; j++) {
            func_00164420(helper, key->getString(), func_0013D210(locations, j).getString());
        }
    }
}

/* Hands every loaded plugin library to the library loader's slot 0x58. */
void igPluginHelper::vfunc24() {
    int count = _loadedPlugins->getCount();
    for (int i = 0; i < count; i++) {
        _libraryLoader->vfunc58(((igLibrary**)_loadedPlugins->_data)[i]);
    }
}

struct igQueueThreadArgs {
    igResult (*handler)(void* item);
    igQueue* queue;
};

extern "C" int func_00164A40(igQueueThreadArgs* args) {
    igQueue* queue = args->queue;
    igResult (*handler)(void* item) = args->handler;
    func_0014F610(args);
    void* item;
    queue->vfunc64(&item, true);
    while (handler(item) == D_0042B270) {
        queue->vfunc64(&item, true);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00164AE0);

igResult igThread::vfunc94(unsigned int stackSize) {
    if (!vfunc78()) {
        if (stackSize & 0xF) {
            return D_0042B278;
        }
        _stackSize = stackSize;
        if (!_userStack && _stack) {
            func_00160D80(this, _stack);
        }
        _userStack = false;
        _stack = func_00160BE0(this, _stackSize, vfuncA0());
        return D_0042B270;
    }
    return D_0042B278;
}

/* Shuts the queue's service threads down: each running thread is stopped (slot 0xA8) and joined
   from the current thread while it still runs, and its reference dropped; then the list releases
   and clears its entries. */
extern "C" void func_00164CA0(igQueue* queue) {
    int count = queue->_serviceThreads->_count;
    int i;
    for (i = 0; i < count; i++) {
        igThread* thread = ((igThread**)queue->_serviceThreads->_data)[i];
        if (thread->vfunc78()) {
            thread->vfuncA8();
        }
        if (thread->vfunc78()) {
            D_00470B30->vfunc54()->vfunc58(thread);
        }
        igObjectRef::release(thread);
    }
    if (count > 0) {
        igThreadList* threads = queue->_serviceThreads;
        count = threads->_count;
        for (i = 0; i < count; i++) {
            igThread* thread = ((igThread**)threads->_data)[i];
            if (thread) {
                igObjectRef::release(thread);
            }
        }
        count = threads->_count;
        for (i = 0; i < count; i++) {
            ((igThread**)threads->_data)[i] = NULL;
        }
        threads->_count = 0;
    }
}

void igQueue::vfunc2C() {
    func_00164CA0(this);
}

void igRawRefArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F6F8) {
        igRawRefMetaField::registerClass();
    }
    D_0046F6F8->vfuncC8(data, count * num);
}

int igRawRefArrayMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    char* item = (char*)data;
    char* cur = (char*)memory;
    char* start = cur;
    for (int i = 0; i < _num; i++) {
        cur += igRawRefMetaField::vfuncC4(item, cur, directory, swap);
        item += 4;
    }
    return cur - start;
}

int igRawRefArrayMetaField::vfuncC0(void* data, void* memory, igDirectory* directory, bool swap) {
    char* item = (char*)data;
    char* cur = (char*)memory;
    char* start = cur;
    for (int i = 0; i < _num; i++) {
        cur += igRawRefMetaField::vfuncC0(item, cur, directory, swap);
        item += 4;
    }
    return (cur - start + 3) & ~3;
}

unsigned short igRawRefArrayMetaField::vfunc5C() {
    return _num * 4;
}

unsigned short igRawRefMetaField::vfunc5C() {
    return 4;
}

#ifdef NON_MATCHING
/* The original loads the pointer into v0 and moves it to a3 in the call's delay slot (row in hard-functions.md). */
void igRawRefMetaField::vfunc9C(igObject* object, int recurse, const char* indent) {
    void* value = *(void**)((char*)object + _offset);
    func_00164010(D_0042AD80, indent, _fieldName._string, value);
    func_00164260();
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc9C__17igRawRefMetaFieldFP8igObjectiPCc);
#endif

/* hand: alch56, adds an object to a directory as an igDirEntry; returns its index or -1 */
extern "C" int func_0013C170(igDirectory* directory, void* object, void* name, int arg3);

int igRawRefMetaField::vfuncA4(igObject* object, igDirectory* directory) {
    if (_persistent == true) {
        return func_0013C170(directory, *(void**)((char*)object + _offset), 0, 0);
    }
    return -1;
}

igRawRefMetaField::igRawRefMetaField(igMetaObject* meta, int flag) : igRefMetaField(meta, flag) {
    _size = 4;
}

int igRefMetaField::vfuncD8(void* value, const char* string, int arg) {
    return 0;
}

igStringRef igRefMetaField::vfuncDC(void* value, int arg) {
    return igStringRef();
}

unsigned short igRefMetaField::vfunc5C() {
    return 4;
}

void igRefMetaField::vfunc7C(igObject* object) {
    void* field = (char*)object + _offset;
    memset(field, 0, vfunc5C());
}

void igRefMetaField::vfunc80(igObject* object) {
    void* field = (char*)object + _offset;
    memset(field, 0, vfunc5C());
}

int igRefMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    void** slot = (void**)data;
    if (directory != NULL && *(int*)memory != -1) {
        int index = *(int*)memory;
        if (swap) {
            if (!D_0046FCC8) {
                igIntMetaField::registerClass();
            }
            D_0046FCC8->vfuncC8(&index, 1);
        }
        igDirEntry* entry = func_0013B450(directory, index);
        if (entry != NULL) {
            *slot = entry->_ref;
        } else {
            *slot = NULL;
        }
    } else {
        *slot = NULL;
    }
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncC0__14igRefMetaFieldFPvPvP11igDirectoryb);

igMetaObject* igRefMetaField::getMeta() {
    return _Meta;
}

extern "C" char* func_001653E0(char* s, char c) {
    while (*s != c && *s != 0 && *s != -1) {
        s++;
    }
    if (*s != c) {
        return 0;
    }
    return s + 1;
}

extern "C" char D_0046E840; /* a zero word in .sbss read as an empty string (as D_0046E83C) */
extern "C" char D_0042AF38[];
extern "C" char D_0042AF40[];
extern "C" char D_0042AF48[];
extern "C" char D_0042AF50[];
extern "C" char D_0042AF60[];

/* An entry of func_0013B210's lookup (a directory's sorted object list): the object's index at 0xC. */
struct UnkDirectoryObjectEntry {
    int _unk0[3];
    int _index;
};
extern "C" UnkDirectoryObjectEntry* func_0013B210(igDirectory* directory, igObject* object);

/* The references as text: each line the padded separator, a brace, then "Reference[ index ]"
   with the first value's index in the directory passed as arg (-1 when there is none). */
igStringRef igRefMetaField::vfuncE0(void* value, int count, int arg, const char* separator, int width) {
    char text[256];
    char format[32];
    if (!separator) {
        separator = &D_0046E840;
    }
    if (width == -1) {
        width = strlen(separator) + 5;
    }
    sprintf(format, D_0042AF38, width);
    char* buffer = (char*)func_0014F420(count * (strlen(format) + 0x80));
    char* place = buffer;
    for (int i = 0; i < count; i++) {
        sprintf(text, format, separator);
        if (i == 0 && count > 1) {
            sprintf(place, D_0042AF40, text);
        } else {
            sprintf(place, D_0042AF48, text);
        }
        place = buffer + strlen(buffer);
        if (arg) {
            UnkDirectoryObjectEntry* entry = func_0013B210((igDirectory*)arg, *(igObject**)value);
            if (entry) {
                sprintf(place, D_0042AF50, entry->_index);
            } else {
                sprintf(place, D_0042AF60);
            }
        } else {
            sprintf(place, D_0042AF60);
        }
    }
    igStringRef result(buffer);
    func_0014F610(buffer);
    return result;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncE4__14igRefMetaFieldFPCcPvii);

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

void igRegistry::vfunc28() {
    igObject::vfunc28();
    func_00161BB0(_valueTable, 0x100);
}

extern "C" char D_004298A8[];
extern "C" char D_00429AE8[];
extern "C" void func_001671A0(igRegistry* registry);
extern "C" void func_00167270(igRegistry* registry, igFile* file, int overwrite);
/* Loads the registry file: the given name (alchemy.ini when empty) in the current directory,
   then under the given path or the core's first search path, then under its second. */
extern "C" bool func_00165840(igRegistry* registry, const char* fileName, const char* path) {
    igStringRef name(fileName);
    if (!name._string || !strlen(name._string)) {
        name = D_004298A8;
    }
    igFile* file = registry->_registryFile->vfunc5C(name._string, D_00429AE8);
    if (!file) {
        if (!path || !strlen(path)) {
            path = func_00135570(D_00470908);
        }
        if (path && strlen(path)) {
            igRef<igFolder> folder(igFolder::instantiateFromPool(func_00160E30(registry)), igTakeOver);
            folder->setFolderName(path);
            file = registry->_registryFile->vfunc5C(folder->vfunc54(name._string)->getString(), D_00429AE8);
        }
    }
    if (!file) {
        igRef<igFolder> folder(igFolder::instantiateFromPool(func_00160E30(registry)), igTakeOver);
        folder->setFolderName(func_00135580(D_00470908));
        file = registry->_registryFile->vfunc5C(folder->vfunc54(name._string)->getString(), D_00429AE8);
    }
    if (!file) {
        return false;
    }
    func_001671A0(registry);
    func_00167270(registry, registry->_registryFile, 1);
    registry->_registryFile->vfunc60();
    return true;
}

extern "C" const char* func_00167980(igRegistry* registry, int section);
extern "C" igRegistryValue* func_00167610(igRegistry* registry, int section, const char* name, int create);
extern "C" int func_00167100(igRegistry* registry, int section, const char* name, const char* value);

/* Copies every value of the source registry into the registry, under the same section names;
   without overwrite a value the registry already has is kept. */
extern "C" bool func_00165CD0(igRegistry* registry, igRegistry* source, bool overwrite) {
    igRef<igRegistryValue> entry;
    for (int i = 0; i < source->_valueTable->_count; i++) {
        entry = ((igRegistryValue**)source->_valueTable->_data)[i];
        if (entry) {
            int section = func_00165E70(registry, func_00167980(source, entry->_section), 1);
            const char* text;
            if (!overwrite) {
                text = entry->_valueName->_buffer;
                if (func_00167610(registry, section, text == NULL ? D_003F0408 : text, 0)) {
                    continue;
                }
            }
            igStringObj* string = entry->_value;
            text = entry->_valueName->_buffer;
            const char* name = text == NULL ? D_003F0408 : text;
            const char* value = string->_buffer;
            func_00167100(registry, section, name, value == NULL ? D_003F0408 : value);
        }
    }
    return true;
}

extern "C" int func_0016B5B0(const char* a, const char* b);
extern "C" const char* D_0042AFC0[];

/* Returns the index of the named registry section: the ten standard sections first, then the
   additional section names (from 10); appends a new name when create is set, else -1. */
extern "C" int func_00165E70(igRegistry* registry, const char* name, int create) {
    int i;
    int count;
    for (i = 0; i < 10; i++) {
        if (!func_0016B5B0(name, D_0042AFC0[i])) {
            return i;
        }
    }
    count = registry->_additionalSectionNames->_count;
    for (i = 0; i < count; i++) {
        const char* text = ((igStringObj**)registry->_additionalSectionNames->_data)[i]->_buffer;
        if (!func_0016B5B0(name, text == NULL ? D_003F0408 : text)) {
            return i + 10;
        }
    }
    if (create) {
        igRef<igStringObj> string(igStringObj::instantiateFromPool(func_00160E30(registry)), igTakeOver);
        func_0016ACE0(string, name);
        func_00161B00(registry->_additionalSectionNames, string);
        return count + 10;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00165FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00166020);

extern "C" igRegistryValue* func_00167610(igRegistry* registry, int section, const char* name, int create);
extern "C" bool func_0016AF10(igStringObj* string, int* value);
extern "C" int func_001670B0(igRegistry* registry, int section, const char* name, int value);

/* Reads an int value from the registry, storing (and optionally creating) the default when absent. */
extern "C" bool func_00166100(igRegistry* registry, int section, const char* name, int* value,
                             int defaultValue, int create) {
    bool found = false;
    igRegistryValue* entry = func_00167610(registry, section, name, 0);
    if (entry && func_0016AF10(entry->_value, value)) {
        found = true;
    }
    if (!found) {
        *value = defaultValue;
        if (create) {
            func_001670B0(registry, section, name, defaultValue);
        }
    }
    return found;
}

extern "C" int func_00167100(igRegistry* registry, int section, const char* name, const char* value);

/* Reads a string object from the registry, storing (and optionally creating) the default when absent. */
extern "C" bool func_001661C0(igRegistry* registry, int section, const char* name,
                              igRef<igStringObj>* value, const char* defaultValue, int a) {
    igRegistryValue* entry = func_00167610(registry, section, name, 0);
    if (entry) {
        *value = entry->_value;
    } else {
        igRef<igStringObj> string(igStringObj::instantiateFromPool(func_00160E30(registry)), igTakeOver);
        func_0016ACE0(string, defaultValue);
        *value = string;
        if (a) {
            func_00167100(registry, section, name, defaultValue);
        }
    }
    return entry != NULL;
}

extern "C" int func_00167100(igRegistry* registry, int section, const char* name, const char* value);

/* Reads a string value from the registry, storing (and optionally creating) the default when absent. */
extern "C" bool func_00166360(igRegistry* registry, int section, const char* name, igStringRef* value,
                             const char* defaultValue, int create) {
    igRegistryValue* entry = func_00167610(registry, section, name, 0);
    if (entry) {
        const char* text = entry->_value->_buffer;
        *value = text == NULL ? D_003F0408 : text;
    } else {
        *value = defaultValue;
        if (create) {
            func_00167100(registry, section, name, defaultValue);
        }
    }
    return entry != NULL;
}

extern "C" void func_0016B3C0(igStringObj* string, char separator, igStringRefList* list);
extern "C" void func_0016B5C0(igStringObj* string);
extern "C" void func_0016AD80(igStringObj* string, const char* text, int position, int length);
extern "C" const char D_0042AFE8[];

/* Appends text at the end of the string (inlined twice in func_001664F0). */
static inline void appendText(igStringObj* string, const char* text) {
    int end = string->_length;
    func_0016AD80(string, text, end, strlen(text));
}

/* Reads a comma-separated string list from the registry (each item trimmed); when absent,
   optionally creates the entry from the list joined with commas. */
extern "C" bool func_001664F0(igRegistry* registry, int section, const char* name, igStringRefList* value,
                             int create) {
    igRegistryValue* entry = func_00167610(registry, section, name, 0);
    if (entry) {
        func_0016B3C0(entry->_value, ',', value);
        igRef<igStringObj> string(igStringObj::instantiateFromPool(func_00160E30(registry)), igTakeOver);
        for (int i = 0; i < value->_count; i++) {
            func_0016ACE0(string, func_0013D210(value, i)._string);
            func_0016B5C0(string);
            value->set(i, igStringRef(string->getString()));
        }
    } else if (create) {
        igRef<igStringObj> string(igStringObj::instantiateFromPool(func_00160E30(registry)), igTakeOver);
        int count = value->_count;
        if (count) {
            func_0016ACE0(string, func_0013D210(value, 0)._string);
        }
        for (int i = 1; i < count; i++) {
            appendText(string, D_0042AFE8);
            appendText(string, func_0013D210(value, i).getString());
        }
        func_00167100(registry, section, name, string->getString());
    }
    return entry != NULL;
}

extern "C" bool func_0016AF50(igStringObj* string, bool* value);
extern "C" int func_00167150(igRegistry* registry, int section, const char* name, bool value);

/* Reads a bool value from the registry, storing (and optionally creating) the default when absent. */
extern "C" bool func_001668A0(igRegistry* registry, int section, const char* name, bool* value,
                             bool defaultValue, int create) {
    bool found = false;
    igRegistryValue* entry = func_00167610(registry, section, name, 0);
    if (entry && func_0016AF50(entry->_value, value)) {
        found = true;
    }
    if (!found) {
        *value = defaultValue;
        if (create) {
            func_00167150(registry, section, name, defaultValue);
        }
    }
    return found;
}

extern "C" char D_0042AFF0[]; /* "0x" */
extern "C" char D_0042AFF8[]; /* "0x%x" */

/* Parses an enum value: a number ("0x" hex or decimal), or blank-separated names of metaEnum
   whose values are or-ed together. format's leading text is skipped in text; its text after a
   "%s" ends the names. Returns false when a name is unknown or the trailing text is missing. */
extern "C" bool func_00166960(const char* text, unsigned int* value, igMetaEnum* metaEnum, const char* format) {
    const char* p = text;
    const char* end = text + strlen(text);
    *value = 0;
    bool ok = true;
    while (*p && isspace(*p)) {
        p++;
    }
    while (*p && *format && *p == *format) {
        p++;
        format++;
    }
    if (*format == '%') {
        format++;
        if (*format == 's') {
            format++;
        }
    }
    if (*format) {
        const char* found = strstr(p, format);
        if (found) {
            end = found;
        } else {
            ok = false;
        }
    }
    if (isdigit(*p)) {
        if (strncmp(text, D_0042AFF0, 2) == 0) {
            if (sscanf(text, D_0042AFF8, value) == 1) {
                return true;
            }
        } else if (sscanf(text, D_00429A08, value) == 1) {
            return true;
        }
    } else {
        while (*p && p < end) {
            while (*p && isspace(*p)) {
                p++;
            }
            const char* start = p;
            while (*p && !isspace(*p) && p < end) {
                p++;
            }
            int length = p - start;
            if (*start) {
                char name[256];
                if (length > 0xFF) {
                    length = 0xFF;
                }
                strncpy(name, start, length);
                name[length] = 0;
                int bits = 0;
                if (func_0015BD50(metaEnum, name, &bits) == D_0042B270) {
                    *value |= bits;
                } else {
                    ok = false;
                }
            }
        }
    }
    return ok;
}

/* Parses one enum value: a number ("0x" hex or decimal), or one name of metaEnum. format's
   leading text is skipped in text; its text after a "%s" ends the name. Returns false when the
   name is unknown or the trailing text is missing. */
extern "C" bool func_00166C50(const char* text, int* value, igMetaEnum* metaEnum, const char* format) {
    const char* p = text;
    const char* end = text + strlen(text);
    while (*p && isspace(*p)) {
        p++;
    }
    while (*p && *format && *p == *format) {
        p++;
        format++;
    }
    if (*format == '%') {
        format++;
        if (*format == 's') {
            format++;
        }
    }
    if (*format) {
        const char* found = strstr(p, format);
        if (found) {
            end = found;
        } else {
            return false;
        }
    }
    if (isdigit(*p)) {
        if (strncmp(text, D_0042AFF0, 2) == 0) {
            if (sscanf(text, D_0042AFF8, value) == 1) {
                return true;
            }
        } else if (sscanf(text, D_00429A08, value) == 1) {
            return true;
        }
    } else {
        const char* start = p;
        while (*p && !isspace(*p) && p < end) {
            p++;
        }
        if (*start) {
            int length = p - start;
            char name[256];
            if (length > 0xFF) {
                length = 0xFF;
            }
            strncpy(name, start, length);
            name[length] = 0;
            if (func_0015BD50(metaEnum, name, value) == D_0042B270) {
                return true;
            } else {
                return false;
            }
        }
    }
    return false;
}

/* Reads an enum value (one name) from the registry, storing (and optionally creating) the
   default when absent. */
extern "C" bool func_00166EC0(igRegistry* registry, int section, const char* name, igMetaEnum* metaEnum,
                             int* value, int defaultValue, int create) {
    igRegistryValue* entry = func_00167610(registry, section, name, 0);
    if (entry) {
        const char* text = entry->_value->_buffer;
        func_00166C50(text == NULL ? D_003F0408 : text, value, metaEnum, D_004299E8);
    } else {
        *value = defaultValue;
        if (create) {
            func_001670B0(registry, section, name, defaultValue);
        }
    }
    return entry != NULL;
}

/* Reads an enum value (or-ed names) from the registry, storing (and optionally creating) the
   default when absent. */
extern "C" bool func_00166FA0(igRegistry* registry, int section, const char* name, igMetaEnum* metaEnum,
                             unsigned int* value, int defaultValue, int create) {
    igRegistryValue* entry = func_00167610(registry, section, name, 0);
    if (entry) {
        const char* text = entry->_value->_buffer;
        func_00166960(text == NULL ? D_003F0408 : text, value, metaEnum, D_004299E8);
    } else {
        *value = defaultValue;
        if (create) {
            func_001670B0(registry, section, name, defaultValue);
        }
    }
    return entry != NULL;
}

extern "C" igObject* func_00167080(igRegistry* registry, int index) {
    return ((igObject**)registry->_valueTable->_data)[index];
}

extern "C" int func_001670A0(igRegistry* registry) {
    return registry->_valueTable->getCount();
}

extern "C" igRegistryValue* func_00167610(igRegistry* registry, int section, const char* name, int create);
extern "C" void func_0016B000(igStringObj* string, int value, const char* format);

/* Stores an int value in the registry. */
extern "C" int func_001670B0(igRegistry* registry, int section, const char* name, int value) {
    igRegistryValue* entry = func_00167610(registry, section, name, 1);
    if (!entry) {
        return 0;
    }
    func_0016B000(entry->_value, value, D_00429A08);
    return 1;
}

/* Stores a string value in the registry. */
extern "C" int func_00167100(igRegistry* registry, int section, const char* name, const char* value) {
    igRegistryValue* entry = func_00167610(registry, section, name, 1);
    if (!entry) {
        return 0;
    }
    func_0016ACE0(entry->_value, value);
    return 1;
}

extern "C" void func_0016B050(igStringObj* string, bool value, int flag);

/* Stores a bool value in the registry. */
extern "C" int func_00167150(igRegistry* registry, int section, const char* name, bool value) {
    igRegistryValue* entry = func_00167610(registry, section, name, 1);
    if (!entry) {
        return 0;
    }
    func_0016B050(entry->_value, value, 0);
    return 1;
}

/* Clears the registry: releases and drops the additional section names, then clears the
   value table. */
extern "C" void func_001671A0(igRegistry* registry) {
    igStringObjList* names = registry->_additionalSectionNames;
    int count = names->_count;
    int i;
    for (i = 0; i < count; i++) {
        igStringObj* name = ((igStringObj**)names->_data)[i];
        if (name) {
            igObjectRef::release(name);
        }
    }
    count = names->_count;
    for (i = 0; i < count; i++) {
        ((igStringObj**)names->_data)[i] = NULL;
    }
    names->_count = 0;
    func_00161A50(registry->_valueTable);
}

extern "C" int func_00165E70(igRegistry* registry, const char* name, int a);
extern "C" void func_001679D0(igRegistry* registry, igFile* file, const char* line, int lineNumber, int overwrite);
extern "C" bool func_00167450(igRegistry* registry, igFile* file, char* buffer, int* line);
extern "C" igRegistryValue* func_00167610(igRegistry* registry, int section, const char* name, int create);
extern "C" int func_00167100(igRegistry* registry, int section, const char* name, const char* value);
extern "C" char D_0042B000[];
extern "C" char D_0042B010[];
extern "C" char D_0042B060[];
extern "C" char D_0042B0C0[];

/* Reads a registry file: '#' lines go to func_001679D0, "[section]" selects the section,
   "name = value" stores the value (unless present and not overwriting); then reads
   "showRegistryQueries". */
extern "C" void func_00167270(igRegistry* registry, igFile* file, int overwrite) {
    char line[0x1000];
    char name[0x1000];
    char value[0x1000];
    int lineNumber = 0;
    int section = -1;
    char sep;
    bool show;
    while (func_00167450(registry, file, line, &lineNumber)) {
        if (sscanf(line, D_0042B000, value) > 0) {
            if (value[0] == '#') {
                func_001679D0(registry, file, line, lineNumber, overwrite);
            } else if (sscanf(line, D_0042B010, value) == 1) {
                section = func_00165E70(registry, value, 1);
            } else {
                int n = sscanf(line, D_0042B060, name, &sep, value);
                /* the game keeps all three count compares, n <= 1 included */
                if (n > 0 && n != 1 && (n <= 1 || sep == '=')) {
                    if (n == 2) {
                        value[0] = 0;
                    }
                    if (overwrite || !func_00167610(registry, section, name, 0)) {
                        func_00167100(registry, section, name, value);
                    }
                }
            }
        }
    }
    igRegistry* global = D_00470908->_registry;
    show = registry->_showQueries;
    func_001668A0(global, 2, D_0042B0C0, &show, show, 0);
    registry->_showQueries = show;
    if (registry->_showQueries && global == registry) {
        func_001668A0(global, 2, D_0042B0C0, &show, show, 0);
    }
}

/* Reads one logical line of a registry file into buffer (at most 0xFFF characters): leading
   blanks skipped, '\r' dropped, ';' and "//" start a comment, a '\\' before the newline joins the
   next line; counts the lines read in *line. Returns whether a line was read. */
extern "C" bool func_00167450(igRegistry* registry, igFile* file, char* buffer, int* line) {
    int c = file->vfunc7C();
    int prev = 0;
    bool comment = false;
    int length = 0;
    bool result = false;
    bool leading = true;
    while (c != -1 && c != 0) {
        while (leading) {
            if (c == ' ' || c == '\t') {
                prev = c;
                c = file->vfunc7C();
            } else {
                leading = false;
            }
        }
        if (c == '\r') {
            c = file->vfunc7C();
            continue;
        }
        if (c != '\n') {
            if (!comment) {
                if (c == ';') {
                    comment = true;
                } else if (c == '/' && prev == '/') {
                    length--;
                    comment = true;
                } else {
                    if (length < 0xFFF) {
                        buffer[length] = c;
                    }
                    length++;
                }
            }
        } else {
            if (prev != '\\') {
                break;
            }
            leading = true;
            (*line)++;
            if (!comment) {
                length--;
            }
        }
        prev = c;
        c = file->vfunc7C();
    }
    if (length > 0 || c != -1) {
        result = true;
        (*line)++;
    }
    if (!(length < 0x1000)) {
        length = 0xFFF;
    }
    buffer[length] = 0;
    return result;
}

#ifdef NON_MATCHING
/* Finds the value named name in registry section section (case sensitive when the registry's
   _valueNameCaseSensitive is set); when absent and create is set, makes it in the first empty
   slot (or grows the table to twice its count) and returns it, else returns NULL. */
extern "C" igRegistryValue* func_00167610(igRegistry* registry, int section, const char* name, int create) {
    int i;
    int slot = -1;
    igRef<igRegistryValue> entry;
    for (i = 0; i < registry->_valueTable->_count; i++) {
        entry = ((igRegistryValue**)registry->_valueTable->_data)[i];
        if (entry && section == entry->_section) {
            const char* text;
            if (registry->_valueNameCaseSensitive) {
                text = entry->_valueName->_buffer;
                if (!strcmp(text == NULL ? D_003F0408 : text, name)) {
                    return entry;
                }
            } else {
                text = entry->_valueName->_buffer;
                if (!func_0016B5B0(text == NULL ? D_003F0408 : text, name)) {
                    return entry;
                }
            }
        } else if (!entry && slot < 0) {
            slot = i;
        }
    }
    if (create) {
        if (slot < 0) {
            slot = registry->_valueTable->_count;
            func_00161BB0(registry->_valueTable, slot * 2);
        }
        entry.instantiate(func_00160E30(registry));
        registry->_valueTable->setObject(slot, entry);
        entry->_section = section;
        func_0016ACE0(entry->_valueName, name);
        return entry;
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167610);
#endif

/* Returns the name of registry section index (func_00165E70's inverse). */
extern "C" const char* func_00167980(igRegistry* registry, int section) {
    if (section < 10) {
        return D_0042AFC0[section];
    }
    const char* text = ((igStringObj**)registry->_additionalSectionNames->_data)[section - 10]->_buffer;
    return text == NULL ? D_003F0408 : text;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001679D0);

extern "C" int func_00167ED0(int level, const char* format, va_list args);

extern "C" int func_00167BD0(const char* format, ...) {
    va_list args;
    va_start(args, format);
    return func_00167ED0(4, format, args);
}

/* Report at level 6. */
extern "C" int func_00167C40(const char* format, ...) {
    va_list args;
    va_start(args, format);
    return func_00167ED0(6, format, args);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167CB0);

extern "C" int func_00167D20(const char* format, ...) {
    va_list args;
    va_start(args, format);
    return func_00167ED0(2, format, args);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00167D90);

extern "C" int vsnprintf(char* buffer, size_t size, const char* format, va_list args);
extern "C" int func_00167ED0(int level, const char* format, va_list args) {
    char buffer[0x1000];
    if (!D_003F0400) {
        return 0;
    }
    int n = vsnprintf(buffer, sizeof(buffer), format, args);
    if (n < 0 || n >= (int)sizeof(buffer)) {
        buffer[sizeof(buffer) - 1] = 0;
    }
    return D_003F0400(level, buffer);
}

extern "C" bool D_0046E794;
extern "C" char D_0042B1B0[];
extern "C" char D_0042B1C0[];
extern "C" char D_0042B1D8[];
extern "C" char D_0042B1E0[];
extern "C" char D_0042B1E8[];
extern "C" char D_00427F18[];
extern "C" char D_00427F28[];
extern "C" void func_00167F50() {
    D_0046E844 = true;
    igRegistry* registry = D_00470908->_registry;
    if (registry) {
        func_001668A0(registry, 2, D_0042B1B0, &D_0046E794, true, 0);
        igRef<igStringObj> value(igStringObj::instantiateFromPool(NULL), igTakeReference());
        if (func_001661C0(registry, 2, D_0042B1C0, &value, D_00427ED0, 0)) {
            const char* text = value->_buffer;
            const char* name = text == NULL ? D_003F0408 : text;
            if (strcmp(name, D_0042B1D8) == 0) {
                D_003F03F8 = 6;
            } else if (strcmp(name, D_0042B1E0) == 0) {
                D_003F03F8 = 5;
            } else if (strcmp(name, D_0042B1E8) == 0) {
                D_003F03F8 = 4;
            } else if (strcmp(name, D_00427F18) == 0) {
                D_003F03F8 = 2;
            } else if (strcmp(name, D_00427F28) == 0) {
                D_003F03F8 = 1;
            }
        }
    }
}

extern "C" void func_001680E0() {
    D_003F0400 = func_00167D90;
    D_003F03F8 = 5;
    D_0046E844 = false;
}

extern "C" igDirectory* func_00168400(igResource* resource);
extern "C" char D_0042B1F0[];
/* The directory a resource knows by name: func_00168400's for D_0042B1F0, else the one in its directory list. */
extern "C" igRef<igDirectory> func_00168110(igResource* resource, const char* name) {
    if (strcmp(name, D_0042B1F0) == 0) {
        return func_00168400(resource);
    }
    return (igDirectory*)func_00161F90(resource->_directoryList, igDirectory_k_name, name);
}

extern "C" void func_001681C0(igResource* resource, igDirectory* directory) {
    func_00161B00(resource->_directoryList, directory);
}

/* Registers the alignment of a class name for the IGB loader: the name list and the value list
   are made on first use, then the name and the value are appended to them. */
extern "C" void func_001681D0(igResource* resource, const char* name, int alignment) {
    if (!resource->_alignmentStrings) {
        resource->_alignmentStrings = igRef<igStringObjList>(igStringObjList::instantiateFromPool(func_00160E30(resource)), igTakeOver);
        resource->_alignmentValues = igRef<igIntList>(igIntList::instantiateFromPool(func_00160E30(resource)), igTakeOver);
    }
    igRef<igStringObj> string(igStringObj::instantiateFromPool(func_00160E30(resource)), igTakeOver);
    func_0016ACE0(string, name);
    func_00161B00(resource->_alignmentStrings, string);
    igIntList* list = resource->_alignmentValues;
    int index = list->getCount();
    if (index < list->getCapacity()) {
        list->_count++;
    } else {
        func_0013A480(list, index + 1, sizeof(int));
    }
    ((int*)list->_data)[index] = alignment;
}

/* The resource's image directory, made, named and added to its directory list on first use. */
extern "C" igDirectory* func_00168400(igResource* resource) {
    if (!resource->_imageDirectory) {
        resource->_imageDirectory = igRef<igDirectory>(igDirectory::instantiateFromPool(func_00160E30(resource)), igTakeOver);
        igDirectory* directory = resource->_imageDirectory;
        directory->_name = D_0042B1F0;
        func_001681C0(resource, resource->_imageDirectory);
    }
    fflush(stdout);
    return resource->_imageDirectory;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168570);

void igResource::vfunc2C() {
    if (_asyncLoadState == 1) {
        func_00168570(this);
    }
    _alignmentStrings = NULL;
    _alignmentValues = NULL;
    igObject::vfunc2C();
}

extern "C" igDirectory* func_00168D40(igResource* resource, igDirectory* directory);

/* Loads the IGB file named name into the resource: a directory already loaded under that name
   only gains a loaded count; otherwise a new IGB file takes the resource's sharing state, chunk
   size and memory pools (each only when set) and is added (func_001681C0) and read
   (func_00168D40, whose result is returned). */
extern "C" igDirectory* func_00168720(igResource* resource, const char* name) {
    igDirectory* directory = func_00168110(resource, name);
    if (directory) {
        directory->_loadedRefCount++;
        return directory;
    }
    igRef<igIGBFile> file(igIGBFile::instantiateFromPool(resource->_temporaryMemoryPool), igTakeOver);
    file->_sharingState = resource->_IGBSharingState;
    file->_forceChunkSize = resource->_IGBChunkSize;
    if (resource->_temporaryMemoryPool) {
        file->setTemporaryMemoryPool(resource->_temporaryMemoryPool);
    }
    if (resource->_dataMemoryPool) {
        file->setDataMemoryPool(resource->_dataMemoryPool);
    }
    if (resource->_objectMemoryPool) {
        file->setObjectMemoryPool(resource->_objectMemoryPool);
    }
    if (resource->_asyncLoadState == true) {
        file->_autoReadFilePostProcessState = resource->_postProcessAsyncronousFilesState;
    }
    file->_validState = false;
    file->_loadPendingState = true;
    file->setName(name);
    file->_managingResource = resource;
    file->_loadedRefCount++;
    func_001681C0(resource, file);
    return func_00168D40(resource, file);
}

#ifdef NON_MATCHING
/* As func_00168720, but an asynchronous resource queues the new file on its load queue (with a
   second loaded count) and returns it instead of reading it now. */
extern "C" igDirectory* func_001689F0(igResource* resource, const char* name) {
    igDirectory* directory = func_00168110(resource, name);
    if (directory) {
        directory->_loadedRefCount++;
        return directory;
    }
    igRef<igIGBFile> file(igIGBFile::instantiateFromPool(resource->_temporaryMemoryPool), igTakeOver);
    file->_sharingState = resource->_IGBSharingState;
    file->_forceChunkSize = resource->_IGBChunkSize;
    if (resource->_temporaryMemoryPool) {
        file->setTemporaryMemoryPool(resource->_temporaryMemoryPool);
    }
    if (resource->_dataMemoryPool) {
        file->setDataMemoryPool(resource->_dataMemoryPool);
    }
    if (resource->_objectMemoryPool) {
        file->setObjectMemoryPool(resource->_objectMemoryPool);
    }
    if (resource->_asyncLoadState == true) {
        file->_autoReadFilePostProcessState = resource->_postProcessAsyncronousFilesState;
    }
    file->_validState = false;
    file->_loadPendingState = true;
    file->setName(name);
    file->_managingResource = resource;
    file->_loadedRefCount++;
    func_001681C0(resource, file);
    if (!resource->_asyncLoadState) {
        return func_00168D40(resource, file);
    }
    file->_loadedRefCount++;
    resource->_loadQueue->vfunc60(file, true);
    return file;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001689F0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168D40);

#ifdef NON_MATCHING
/* Unloads a resource's directory by name: when its loaded count drops to 0 it leaves the
   directory list (and stops being the image directory). */
extern "C" void func_00168E40(igResource* resource, const char* name) {
    igRef<igDirectory> directory = func_00168110(resource, name);
    if (!directory) {
        return;
    }
    if (--directory->_loadedRefCount <= 0) {
        igDirectoryList* list = resource->_directoryList;
        int index = list->find(directory);
        resource->_directoryList->removeAt(index);
        if (directory._ptr == resource->_imageDirectory._ptr) {
            resource->_imageDirectory = NULL;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00168E40);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169000);

/* Releases and removes every IGB file from the resource's directory list, last first. */
extern "C" void func_00169100(igResource* resource) {
    for (int i = resource->_directoryList->_count - 1; i >= 0; i--) {
        if (func_00160B00(((igObject**)resource->_directoryList->_data)[i], igIGBFile::_Meta)) {
            resource->_directoryList->removeAt(i);
        }
    }
}

extern "C" void* func_001691E0() {
    return D_00470908->_unknown40;
}

/* The index-th info of class `typeName` (counting instances of subclasses) in a resource's
   directory, NULL when the directory or the class is unknown or there are not that many. */
extern "C" igInfo* func_001691F0(igResource* resource, const char* name, const char* typeName, int index) {
    igRef<igDirectory> directory = func_00168110(resource, name);
    igRef<igMetaObject> meta = func_0015E060(typeName);
    if (!directory || !meta) {
        return NULL;
    }
    int found = 0;
    for (unsigned int i = 0; i < func_0013C590(directory); i++) {
        if (func_00160B00(func_0013B940(directory, i), meta)) {
            if (found++ == index) {
                return func_0013B940(directory, i);
            }
        }
    }
    return NULL;
}

inline bool igMetaObject::isNotSubclassOf(igMetaObject* base) { return !func_0015DE80(this, base); } /* hand: alch347 */

/* The object an info of the directory holds in an object-reference field: NULL when the info is
   not in the directory's info list or the field is not one of its class's. */
extern "C" igObject* func_00169420(igResource* resource, igDirectory* directory, igInfo* info, igMetaField* field) {
    if (!directory) {
        return NULL;
    }
    if (!info) {
        return NULL;
    }
    if (!field) {
        return NULL;
    }
    igInfoList* list = directory->_infoList;
    if (list->find(info) == -1) {
        return NULL;
    }
    if (info->getMeta()->isNotSubclassOf(field->_parentMetaObject)) {
        return NULL;
    }
    if (func_00160B00(field, igObjectRefMetaField::_Meta)) {
        return *(igObject**)((char*)info + field->_offset);
    }
    return NULL;
}

extern "C" int func_0013B4D0(igDirectory* directory, igObjectRef oldObject, igObjectRef newObject);
/* Replaces every object of class `fromName` in the directory by a new instance of class `toName`
   holding a copy of each field the two classes share by name and type (the fields igObject adds
   are skipped); the new object takes the old one's place, and an info is added to the info list. */
extern "C" void func_00169540(igDirectory* directory, const char* fromName, const char* toName) {
    if (!directory) {
        return;
    }
    igMetaObject* from = func_0015E060(fromName);
    igMetaObject* to = func_0015E060(toName);
    if (!from) {
        return;
    }
    int count = directory->_count;
    for (int i = 0; i < count; i++) {
        igDirEntry* found = func_0013B450(directory, i);
        igObjectDirEntry* entry;
        if (found && func_00160B00(found, igObjectDirEntry::_Meta)) {
            entry = (igObjectDirEntry*)found;
        } else {
            entry = NULL;
        }
        if (entry && func_00160B00((igObject*)entry->_ref, from)) {
            if (!to) {
                return;
            }
            igObjectRef object = (igObject*)entry->_ref;
            igObjectRef created = func_0015D610(to);
            igObjectRef::release(created);
            int fieldCount = func_0015E070(from);
            for (int j = func_0015E070(igObject::_Meta); j < fieldCount; j++) {
                igMetaField* field = func_0015DB30(from, j);
                igMetaField* toField = func_0015DB50(to, field->_fieldName._string);
                if (toField && !toField->isNotOfType(field->getMeta())) {
                    func_0015CA30(field, (igObject*)((char*)created._ptr + toField->_offset - field->_offset), object);
                }
            }
            func_0013B4D0(directory, object, created);
            if (func_00160B00(created, igInfo::_Meta)) {
                func_0013B8E0(directory, (igInfo*)(igObject*)created);
            }
        }
    }
}

extern "C" char D_0042B210[];
extern "C" char D_00429E90[];
extern "C" char D_0042B218[];
extern "C" char D_0042B228[];
extern "C" char D_0042B238[];
extern "C" char D_0042B250[];
extern "C" int func_00161F10(igObjectList* list, igObject* object);

/* When the directory holds an object of class D_0042B210 by the name D_00429E90, makes a new
   info of class D_0042B218 that refers to it (object-reference field D_0042B228, also appended
   to the list in field D_0042B250; field D_0042B238 cleared) and adds the info to the directory. */
extern "C" void func_00169890(igDirectory* directory) {
    if (!directory) {
        return;
    }
    igMetaObject* meta = func_0015E060(D_0042B210);
    if (!meta) {
        return;
    }
    igObject* found = (igObject*)func_0013C320(directory, D_00429E90);
    if (!found) {
        return;
    }
    if (!func_00160B00(found, meta)) {
        return;
    }
    igMetaObject* infoMeta = func_0015E060(D_0042B218);
    if (!infoMeta) {
        return;
    }
    igObjectRef info = func_0015D610(infoMeta);
    igObjectRef::release(info);
    igObjectRefMetaField* objectField = igDynamicCast<igObjectRefMetaField>(func_0015DB50(info->getMeta(), D_0042B228));
    func_00163050(objectField, info, found);
    objectField = igDynamicCast<igObjectRefMetaField>(func_0015DB50(info->getMeta(), D_0042B238));
    igObjectRefMetaField* listField = igDynamicCast<igObjectRefMetaField>(func_0015DB50(info->getMeta(), D_0042B250));
    igObjectList* list = igDynamicCast<igObjectList>(*(igObject**)((char*)info._ptr + listField->_offset));
    if (list) {
        func_00161F10(list, found);
    }
    func_00163050(objectField, info, NULL);
    func_0013B8E0(directory, (igInfo*)(igObject*)info);
}

extern "C" igRef<igDirectory> func_00168110(igResource* resource, const char* name);
extern "C" void func_00169540(igDirectory* directory, const char* a, const char* b);
extern "C" void func_00169890(igDirectory* directory);
extern "C" char D_0042B260[];
extern "C" char D_0042B218[];
extern "C" void func_00169B10(igResource* resource, const char* name) {
    if (resource->_autoCompatibility) {
        igDirectory* directory = func_00168110(resource, name);
        if (directory) {
            func_00169540(directory, D_0042B260, D_0042B218);
            func_00169890(directory);
            directory->_compatibleState = true;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00169BB0);

void igShortArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F5C8) {
        igShortMetaField::registerClass();
    }
    D_0046F5C8->vfuncC8(data, count * num);
}

unsigned short igShortArrayMetaField::vfunc5C() {
    return _num * 2;
}

int igShortMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_0042B280, value, &count);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__16igShortMetaFieldFPvi);

igShortMetaField::igShortMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 2;
}

unsigned short igShortMetaField::vfunc5C() {
    return 2;
}

extern "C" void func_00169EA0(igMetaField* field, short value) {
    field->vfunc84(&value);
}

int igShortMetaField::vfunc64() {
    return 2;
}

void igStringArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F588) {
        igStringMetaField::registerClass();
    }
    D_0046F588->vfuncC8(data, count * num);
}

int igStringArrayMetaField::vfuncC4(void* data, void* memory, igDirectory* directory, bool swap) {
    char* item = (char*)data;
    char* cur = (char*)memory;
    char* start = cur;
    for (int i = 0; i < _num; i++) {
        cur += igStringMetaField::vfuncC4(item, cur, directory, swap);
        item += 4;
    }
    return cur - start;
}

int igStringArrayMetaField::vfuncC0(void* data, void* memory, igDirectory* directory, bool swap) {
    char* item = (char*)data;
    char* cur = (char*)memory;
    char* start = cur;
    for (int i = 0; i < _num; i++) {
        cur += igStringMetaField::vfuncC0(item, cur, directory, swap);
        item += 4;
    }
    return (cur - start + 3) & ~3;
}

void igStringArrayMetaField::vfunc78(igObject* object) {
    if (_destruct) {
        igStringRef* slot = (igStringRef*)((char*)object + _offset);
        for (int i = 0; i < _num; i++) {
            *slot = (const char*)NULL;
            slot++;
        }
    }
}

unsigned short igStringArrayMetaField::vfunc5C() {
    return _num * 4;
}

void igStringMetaField::vfunc2C() {
    func_0016A420(this, NULL);
    igRefMetaField::vfunc2C();
}

void igStringMetaField::vfunc28() {
    igMetaField::vfunc28();
    vfunc84(NULL);
}

int igStringMetaField::vfuncD8(void* value, const char* string, int arg) {
    igStringRef* ref = (igStringRef*)value;
    *ref = string;
    return strlen(string);
}

void igStringMetaField::vfunc58(igObject* object, void* value) {
    func_0016A360(this, object, *(char**)value);
}

extern "C" void func_0016A360(igStringMetaField* field, igObject* object, igStringRef string) {
    *(igStringRef*)((char*)object + field->_offset) = string;
}

igStringRef igStringMetaField::vfuncDC(void* value, int arg) {
    return *(igStringRef*)value;
}

unsigned short igStringMetaField::vfunc5C() {
    return 4;
}

extern "C" void func_0016A420(igMetaField* field, const char* value) {
    *(igStringRef*)field->_default = value;
}

int igStringMetaField::vfuncBC(igObject* object) {
    if (!_persistent) {
        return 0;
    }
    int size = 0;
    size += sizeof(int);
    const char* string = *(const char**)((char*)object + _offset);
    if (string) {
        int length = strlen(string) + 1;
        size += (length + 3) & ~3;
    }
    return size;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncC4__17igStringMetaFieldFPvPvP11igDirectoryb);

int igStringMetaField::vfuncC0(void* data, void* memory, igDirectory* directory, bool swap) {
    char** string = (char**)data;
    char* cur = (char*)memory;
    if (*string != NULL) {
        int length = strlen(*string) + 1;
        length = (length + 3) & ~3;
        *(int*)cur = length;
        if (swap) {
            if (!D_0046FCC8) {
                igIntMetaField::registerClass();
            }
            D_0046FCC8->vfuncC8(cur, 1);
        }
        cur += 4;
        strcpy(cur, *string);
        cur += length;
    } else {
        *(int*)cur = 0;
        cur += 4;
    }
    return cur - (char*)memory;
}

void igStringMetaField::vfuncC8(void* data, int count) {
}

void igStringMetaField::vfuncCC(igObject* object) {
}

void igStringMetaField::vfunc68(igObject* object) {
    func_0016A360(this, object, *(char**)_default);
}

void igStringMetaField::vfunc88(igObject* object, void* source) {
    func_0016A360(this, object, *(igStringRef*)((char*)source + _offset));
}

void igStringMetaField::vfunc90(igObject* object, void* source) {
    func_0016A360(this, object, *(igStringRef*)((char*)source + _offset));
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncA8__17igStringMetaFieldFP8igObjectP8igObject);

void igStringMetaField::vfunc74(igObject* object) {
}

void igStringMetaField::vfunc78(igObject* object) {
    if (_destruct) {
        func_0016A360(this, object, igStringRef());
    }
}

bool igStringMetaField::vfuncAC(igObject* object1, igObject* object2) {
    const char* field1 = *(const char**)((char*)object1 + _offset);
    const char* field2 = *(const char**)((char*)object2 + _offset);
    if (field1 == field2) {
        return 1;
    }
    if (!field1 || !field2) {
        return 0;
    }
    return !strcmp(field1, field2);
}

bool igStringMetaField::vfuncB0(igObject* object1, igObject* object2) {
    const char* field1 = *(const char**)((char*)object1 + _offset);
    const char* field2 = *(const char**)((char*)object2 + _offset);
    if (field1 == field2) {
        return 1;
    }
    if (!field1 || !field2) {
        return 0;
    }
    return !strcmp(field1, field2);
}

bool igStringMetaField::vfuncB4(igObject* object1, igObject* object2) {
    const char* field1 = *(const char**)((char*)object1 + _offset);
    const char* field2 = *(const char**)((char*)object2 + _offset);
    if (field1 == field2) {
        return 1;
    }
    if (!field1 || !field2) {
        return 0;
    }
    return !strcmp(field1, field2);
}

igStringMetaField::igStringMetaField(igMetaObject* meta, int flag) : igRefMetaField(meta, flag) {
    _size = 4;
    _destruct = true;
}

extern "C" void func_0016AC40(igStringObj* string, const char* value, int length) {
    char* old = string->_buffer;
    if (!value || !length) {
        string->_buffer = 0;
        string->_length = 0;
    } else {
        string->_buffer = (char*)func_00160BA0(string, length + 1);
        memcpy(string->_buffer, value, length);
        string->_buffer[length] = 0;
        string->_length = length;
    }
    if (old) {
        func_00160D80(string, old);
    }
}

extern "C" void func_0016ACE0(igStringObj* string, const char* value) {
    if (value) {
        func_0016AC40(string, value, strlen(value));
    } else {
        func_0016AD40(string);
    }
}

extern "C" void func_0016AD40(igStringObj* string) {
    if (string->_buffer) {
        func_00160D80(string, string->_buffer);
    }
    string->_buffer = 0;
    string->_length = 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016AD80);

extern "C" void func_0016AEE0(igStringObj* string) {
    if (string->_buffer) {
        strlwr(string->_buffer);
    }
}

extern "C" bool func_0016AF10(igStringObj* string, int* value) {
    const char* buffer = string->_buffer;
    if (!buffer) {
        buffer = D_003F0408;
    }
    return sscanf(buffer, D_00429B70, value) == 1;
}

/* Parses a boolean from the string's first letter: 't'/'T' true, 'f'/'F' false; returns
   whether it was one of them. */
extern "C" bool func_0016AF50(igStringObj* string, bool* value) {
    const char* text = string->_buffer;
    bool result = false;
    if ((text == NULL ? D_003F0408 : text)[0] == 't' || (text == NULL ? D_003F0408 : text)[0] == 'T') {
        *value = true;
        result = true;
    } else if ((text == NULL ? D_003F0408 : text)[0] == 'f' ||
               (text == NULL ? D_003F0408 : text)[0] == 'F') {
        *value = false;
        result = true;
    }
    return result;
}

extern "C" void func_0016B0C0(igStringObj* string, const char* format, ...);

/* Formats one value into string (func_002196D0 passes an igIntObject's value and a format). */
extern "C" void func_0016B000(igStringObj* string, int value, const char* format) {
    func_0016B0C0(string, format, value);
}

/* func_0016B000 for a float value. */
extern "C" void func_0016B010(igStringObj* string, float value, const char* format) {
    func_0016B0C0(string, format, value);
}

extern "C" char D_0042B290[];
extern "C" char D_0042B298[];

/* Sets string to a bool's word: D_0042B290/D_0042B298 when flag is set, else the true/false words. */
extern "C" void func_0016B050(igStringObj* string, bool value, int flag) {
    if (flag) {
        func_0016ACE0(string, value ? D_0042B290 : D_0042B298);
    } else {
        func_0016ACE0(string, value ? D_004299D8 : D_004299E0);
    }
}

extern "C" int func_0016B120(igStringObj* string, const char* format, va_list args);

/* Formats into string (vsprintf into a 2 KB buffer through func_0016B120). */
extern "C" void func_0016B0C0(igStringObj* string, const char* format, ...) {
    va_list args;
    va_start(args, format);
    func_0016B120(string, format, args);
    va_end(args);
}

extern "C" int func_0016B120(igStringObj* string, const char* format, va_list args) {
    char buffer[0x800];
    int length = vsprintf(buffer, format, args);
    if (length > 0x7FF) {
        length = -1;
    } else {
        func_0016AC40(string, buffer, length);
    }
    return length;
}

extern "C" void func_0016B180(igStringObj* string) {
    char* buffer = string->_buffer;
    if (buffer) {
        char* p = buffer + string->_length;
        while (--p > buffer) {
            if (*p == '\\' || *p == '/') {
                *p = 0;
                func_0016ACE0(string, string->_buffer);
                break;
            }
        }
        if (p == string->_buffer) {
            func_0016ACE0(string, D_003F0408);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016B220);

/* Removes length characters at position from the string; false when the range is outside it. */
extern "C" bool func_0016B2D0(igStringObj* string, unsigned int position, int length) {
    if (position > string->_length - 1 || string->_length < position + length) {
        return false;
    }
    igRef<igStringObj> rest(igStringObj::instantiateFromPool(func_00160E30(string)), igTakeOver);
    func_0016ACE0(rest, string->_buffer + (position + length));
    func_0016AD80(rest, string->_buffer, 0, position);
    const char* text = rest->_buffer;
    func_0016ACE0(string, text == NULL ? D_003F0408 : text);
    return true;
}

/* Splits the string at each separator into the list: the old entries are emptied and the count
   reset, then each piece of a copy cut at the separators is appended. */
extern "C" void func_0016B3C0(igStringObj* string, char separator, igStringRefList* list) {
    int count = list->_count;
    for (int i = 0; i < count; i++) {
        ((igStringRef*)list->_data)[i] = (const char*)NULL;
    }
    list->_count = 0;
    if (string->_buffer) {
        char* copy = func_00160DD0(string, string->_buffer);
        for (unsigned int j = 0; j < string->_length; j++) {
            if (copy[j] == separator) {
                copy[j] = 0;
            }
        }
        for (char* p = copy; p < copy + string->_length; p += strlen(p) + 1) {
            igStringRef piece(p);
            func_0013ADA0(list, &piece);
        }
        func_0014F610(copy);
    }
}

extern "C" int strcasecmp(const char* a, const char* b);

extern "C" int func_0016B5B0(const char* a, const char* b) {
    return strcasecmp(a, b);
}


/* Strips leading and trailing white space from the string. */
extern "C" void func_0016B5C0(igStringObj* string) {
    if (string->_buffer) {
        char* copy = func_00160DD0(string, string->_buffer);
        int i;
        char* p;
        int c;
        for (i = strlen(copy) - 1; i >= 0 && isspace(copy[i]); i--) {
            copy[i] = 0;
        }
        p = copy;
        while ((c = *p) != 0 && isspace(c)) {
            p++;
        }
        func_0016ACE0(string, p);
        func_0014F610(copy);
    }
}

/* The table's constructor written out. */
extern "C" UnkStringPoolTable* func_0016B680(UnkStringPoolTable* table, UnkStringPool* owner, int size) {
    table->_owner = owner;
    table->_count = 0;
    table->_step = 0;
    table->_size = size;
    table->_slots = (UnkStringPoolEntry**)owner->_pool->vfuncC4(size * sizeof(void*));
    table->_unknown14 = 0;
    return table;
}

/* (alch265) The table's deleting destructor. */
extern "C" UnkStringPoolTable* func_0016B6E0(UnkStringPoolTable* table, short flags) {
    if (table) {
        func_0014F610(table->_slots);
        if (flags > 0) {
            func_0016BD00(table);
        }
    }
    return table;
}

/* (alch265) Creates (nonzero) or releases (zero) the string pool lock D_00470B28. */
extern "C" void func_0016B740(int create) {
    if (create) {
        if (!D_00470B28) {
            igSemaphore* semaphore = igSemaphore::instantiateFromPool(func_001523F0());
            semaphore->vfunc54();
            D_00470B28 = semaphore;
        }
    } else {
        igSemaphore* semaphore = D_00470B28;
        if (semaphore) {
            D_00470B28 = NULL;
            semaphore->_refCount--;
            if ((semaphore->_refCount & 0x7FFFFF) == 0) {
                func_0015F5D0(semaphore);
            }
        }
    }
}

extern "C" char* func_0016B7E0(UnkStringPoolTable* table, const char* string) {
    int index = 0;
    char* found = NULL;
    if (D_00470B28) {
        D_00470B28->vfunc7C(true);
    }
    func_0016BAA0(table, string, &found, &index);
    if (D_00470B28) {
        D_00470B28->vfunc74();
    }
    return found;
}

extern "C" char* func_0016B870(UnkStringPoolTable* table, char* block, igBufferNode* node, char* string) {
    if (D_00470B28) {
        D_00470B28->vfunc7C(true);
    }
    ((UnkStringPoolEntry*)block)->_node = node;
    ((UnkStringPoolEntry*)block)->_refCount = 1;
    int index = 0;
    char* found = NULL;
    func_0016BAA0(table, string, &found, &index);
    func_0016BC10(table, (UnkStringPoolEntry*)block, index);
    if (D_00470B28) {
        D_00470B28->vfunc74();
    }
    return block;
}

extern "C" void func_0016B930(UnkStringPoolTable* table, void* block) {
    if (D_00470B28) {
        D_00470B28->vfunc7C(true);
    }
    int index = 0;
    char* found = NULL;
    func_0016BAA0(table, (char*)block + 8, &found, &index);
    func_0016BBA0(table, index);
    if (D_00470B28) {
        D_00470B28->vfunc74();
    }
}

extern "C" void func_0016B9D0(UnkStringPoolTable* table, igBufferNode* node) {
    if (D_00470B28) {
        D_00470B28->vfunc7C(true);
    }
    if (table->_unknown14 > 0) {
        igBufferNode** first = &table->_owner->_first;
        if (node == *first) {
            *first = (*first)->_next;
        } else {
            igBufferNode* prev = node->_prev;
            prev->_next = node->_next;
            if (prev->_next) {
                prev->_next->_prev = prev;
            }
        }
        func_0016BD70(node, 1);
    } else {
        table->_unknown14++;
    }
    if (D_00470B28) {
        D_00470B28->vfunc74();
    }
}

extern "C" int func_0016BAA0(UnkStringPoolTable* table, const char* string, char** foundOut, int* indexOut) {
    int base = 0;
    for (unsigned int step = table->_step; step != 0; step >>= 1) {
        unsigned int probe = base + step;
        if (table->_count >= probe) {
            UnkStringPoolEntry* entry = table->_slots[probe - 1];
            char* text = entry->_string;
            int cmp = strcmp(string, text);
            if (cmp == 0) {
                entry->_refCount++;
                *foundOut = text;
                *indexOut = probe - 1;
                return 1;
            }
            if (cmp > 0) {
                base = probe;
            }
        }
    }
    *indexOut = base;
    return 0;
}

extern "C" void func_0016BBA0(UnkStringPoolTable* table, int index) {
    UnkStringPoolEntry** slot = &table->_slots[index];
    table->_count--;
    memmove(slot, slot + 1, (table->_count - index) * sizeof(UnkStringPoolEntry*));
    if (table->_count < table->_step) {
        table->_step >>= 1;
    }
}

extern "C" void func_0016BC10(UnkStringPoolTable* table, UnkStringPoolEntry* entry, int index) {
    if (table->_count == table->_size) {
        int size = table->_size;
        table->_slots = (UnkStringPoolEntry**)func_0014F4F0(table->_slots, size * 2 * sizeof(UnkStringPoolEntry*));
        table->_size = size * 2;
    }
    UnkStringPoolEntry** slot = &table->_slots[index];
    memmove(slot + 1, slot, (table->_count - index) * sizeof(UnkStringPoolEntry*));
    table->_slots[index] = entry;
    table->_count++;
    if (table->_step * 2 <= table->_count) {
        table->_step = table->_step != 0 ? table->_step * 2 : 1;
    }
}

extern "C" void* func_0016BCE0(size_t size, igMemoryPool* pool) {
    return pool->vfuncC4(size);
}

extern "C" void func_0016BD00(void* block) {
    func_0014F660(block);
}

/* The two 16-bit word counts in front of each free block of a node's buffer (the block's end):
   the offset to the next free block and the block's own size, both in words. */
struct UnkStringBlockHeader {
    unsigned short _words0; /* -4: words to the next free block, 0 for the last */
    unsigned short _words1; /* -2: the block's size in words */
};

extern "C" void func_0016BF50(igBufferNode* node);
/* The node's constructor written out: links it after prev with an empty block of size. */
extern "C" igBufferNode* func_0016BD10(igBufferNode* node, igBufferNode* prev, UnkStringPoolTable* owner, int size) {
    node->_table = owner;
    node->_next = NULL;
    node->_prev = prev;
    node->_size = size;
    node->_buffer = NULL;
    node->_unknown14 = NULL;
    node->_freeList = NULL;
    node->_largestFree = -1;
    node->_empty = true;
    func_0016BF50(node);
    return node;
}

extern "C" void func_0016BFD0(igBufferNode* node);
/* The node's deleting destructor written out: frees the block, then the node when flags > 0. */
extern "C" igBufferNode* func_0016BD70(igBufferNode* node, short flags) {
    if (node) {
        func_0016BFD0(node);
        if (flags > 0) {
            func_0016C2A0(node);
        }
    }
    return node;
}

/* Allocates length bytes plus the 8-byte header from the first node with room, adding a node
   (at least the first node's size) at the end of the chain when none has. */
extern "C" char* func_0016BDD0(igBufferNode* first, int length, igBufferNode** nodeOut, char** blockOut) {
    unsigned int size = ((length + 3) & ~3) + 8;
    char* block = NULL;
    igBufferNode* node = first;
    for (;;) {
        if (node->_largestFree < 0 || size <= node->_largestFree) {
            block = func_0016BFE0(node, size);
        }
        if (block) {
            break;
        }
        if (!node->_next) {
            unsigned int blockSize = first->_size;
            if (blockSize < size) {
                blockSize = size;
            }
            igBufferNode* added = (igBufferNode*)func_0016C280(sizeof(igBufferNode), first->_table->_owner->_pool);
            if (added) {
                added = func_0016BD10(added, node, first->_table, blockSize);
            }
            node->_next = added;
        }
        node = node->_next;
    }
    *nodeOut = node;
    node->_empty = false;
    *blockOut = block;
    return block + 8;
}

/* Releases a counted string's block (the header word is the node) back to its node. */
extern "C" void func_0016BEE0(void* owner, void* block) {
    igBufferNode* node = (igBufferNode*)owner;
    char* string = (char*)block;
    func_0016B930(node->_table, string);
    func_0016C120(node, string, strlen(string + 8) + 9);
    if (node->_empty) {
        func_0016B9D0(node->_table, node);
    }
}

/* Takes the node's block from the pool; the whole block is one free block ending at its end. */
extern "C" void func_0016BF50(igBufferNode* node) {
    node->_buffer = (char*)node->_table->_owner->_pool->vfuncC4(node->_size);
    node->_freeList = node->_buffer + node->_size;
    node->_unknown14 = node->_buffer + node->_size;
    unsigned short* end = (unsigned short*)node->_freeList;
    end[-1] = node->_size >> 2;
    end[-2] = 0;
}

/* Frees the node's block (the destructor's first step). */
extern "C" void func_0016BFD0(igBufferNode* node) {
    func_0014F610(node->_buffer);
}

/* Takes size bytes from the node's free list (first fit); notes the largest free block in
   _largestFree when none is big enough, -1 when a block was taken. */
extern "C" char* func_0016BFE0(igBufferNode* node, unsigned int size) {
    unsigned short words;
    unsigned short largest;
    char* prev;
    char* p = node->_freeList;
    words = size >> 2;
    largest = 0;
    prev = NULL;
    while (p) {
        UnkStringBlockHeader* header = (UnkStringBlockHeader*)(p - 4);
        unsigned short avail = header->_words1;
        unsigned short next = header->_words0;
        if (largest < avail) {
            largest = avail;
        }
        if (words <= avail) {
            char* block = p - avail * 4;
            if (words == avail) {
                if (prev) {
                    UnkStringBlockHeader* prevHeader = (UnkStringBlockHeader*)(prev - 4);
                    if (next == 0) {
                        prevHeader->_words0 = 0;
                    } else {
                        prevHeader->_words0 += next;
                    }
                }
                if (p == node->_freeList) {
                    if (next != 0) {
                        node->_freeList = node->_freeList + next * 4;
                    } else {
                        node->_freeList = NULL;
                    }
                }
            } else {
                header->_words1 -= words;
            }
            node->_largestFree = -1;
            return block;
        }
        prev = p;
        if (next == 0) {
            p = NULL;
        } else {
            p += next * 4;
        }
    }
    node->_largestFree = largest << 2;
    return NULL;
}

/* Merges a freed block into its neighbours' word counts; returns the merged size in bytes. */
extern "C" int func_0016C0D0(igBufferNode* node, char* prev, char* block, char* next) {
    if (block == node->_freeList) {
        node->_freeList = next;
    }
    UnkStringBlockHeader* header = (UnkStringBlockHeader*)(block - 4);
    if (prev) {
        ((UnkStringBlockHeader*)(prev - 4))->_words0 += header->_words0;
    }
    ((UnkStringBlockHeader*)(next - 4))->_words1 += header->_words1;
    return ((UnkStringBlockHeader*)(next - 4))->_words1 << 2;
}

#ifdef NON_MATCHING
/* Puts a block back on the node's free list (kept in address order), merging it with free
   neighbours; the node is marked empty again when the merged block is the whole buffer. */
extern "C" void func_0016C120(igBufferNode* node, char* block, unsigned int length) {
    char* end;
    char* next;
    char* prevPrev;
    char* prev = NULL;
    next = node->_freeList;
    prevPrev = NULL;
    unsigned short words = (length + 3) >> 2;
    int bytes = words * 4;
    end = block + bytes;
    if (next == NULL || end < next) {
        node->_freeList = end;
    } else {
        while (next < end) {
            prevPrev = prev;
            prev = next;
            unsigned short offset = ((UnkStringBlockHeader*)(next - 4))->_words0;
            if (offset == 0) {
                next = NULL;
                break;
            }
            next += offset * 4;
        }
    }
    UnkStringBlockHeader* header = (UnkStringBlockHeader*)(end - 4);
    header->_words1 = words;
    header->_words0 = next == NULL ? 0 : (next - end) >> 2;
    if (prev) {
        ((UnkStringBlockHeader*)(prev - 4))->_words0 = (end - prev) >> 2;
        if (end - bytes == prev) {
            bytes = func_0016C0D0(node, prevPrev, prev, end);
            prev = prevPrev;
        }
    }
    if (next != NULL && next - ((UnkStringBlockHeader*)(next - 4))->_words1 * 4 == end) {
        bytes = func_0016C0D0(node, prev, end, next);
    }
    if (0 <= node->_largestFree && node->_largestFree < bytes) {
        node->_largestFree = bytes;
    }
    if (bytes == node->_size) {
        node->_empty = true;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C120);
#endif

extern "C" void* func_0016C280(size_t size, igMemoryPool* pool) {
    return pool->vfuncC4(size);
}

extern "C" void func_0016C2A0(void* block) {
    func_0014F660(block);
}

void igStringRefList::vfunc2C() {
    int count = _count;
    for (int i = 0; i < count; i++) {
        ((igStringRef*)_data)[i] = (const char*)NULL;
    }
    _count = 0;
    igObject::vfunc2C();
}

extern "C" void func_0016C390(igStringRefList* list, int count) {
    int old = list->_count;
    if (count <= old) {
        for (int i = count; i < old; i++) {
            ((igStringRef*)list->_data)[i] = (const char*)NULL;
        }
        list->_count = count;
    } else {
        list->setCount(count, 4);
        memset(list->_data + old * 4, 0, (count - old) * 4);
    }
}

extern "C" void func_0016C4C0(igStringTable* table, int capacity) {
    table->_capacity = capacity;
}

extern "C" void func_0016C4D0(igStringTable* table, int capacity) {
    table->_hashCapacity = capacity;
}

/* Applies the string table's capacities: grows the character list, then rebuilds the hash. */
extern "C" void func_0016C4E0(igStringTable* table) {
    table->_strings->setCapacity(table->_capacity, 1);
    table->vfunc5C(table->_hashCapacity);
}

extern "C" void func_0016C540(igStringTable* table) {
    table->_strings->setCount(0, sizeof(char));
    table->_strings->setCapacity(0, sizeof(char));
    if (table->_hashIndex) {
        table->_hashIndex->setCount(0, sizeof(int));
        table->_hashIndex->setCapacity(0, sizeof(int));
    }
}

extern "C" igResult func_0016C670(igStringTable* table, int capacity);
extern "C" void func_0016C5F0(igStringTable* table) {
    func_0016C670(table, 0);
}

/* Number of strings in the table (NUL bytes in _strings). */
extern "C" int func_0016C620(igStringTable* table) {
    igCharListNoClean* strings = table->_strings;
    char* data = (char*)strings->_data;
    int size = strings->_count;
    int count = 0;
    if (!data) {
        return 0;
    }
    for (int i = 0; i < size; i++) {
        if (*data == 0) {
            count++;
        }
        data++;
    }
    return count;
}

extern "C" igResult func_0016C670(igStringTable* table, int count) {
    int i;
    int found;
    igCharListNoClean* strings = table->_strings;
    char* data = (char*)strings->_data;
    int size = strings->_count;
    found = 0;
    if (count == 0) {
        strings->setCount(0, sizeof(char));
        table->vfunc5C(table->_hashCapacity);
        return D_0042B270;
    }
    for (i = 0; i < size; i++) {
        if (*data == 0) {
            found++;
            if (found == count) {
                strings->setCount(i + 1, sizeof(char));
                return D_0042B270;
            }
        }
    }
    return D_0042B278;
}

extern "C" const char* func_0016C770(igStringTable* table, int offset) {
    char* string;
    if (offset < 0 || offset >= table->_strings->_count || !table->_strings->_data) {
        string = NULL;
    } else {
        string = (char*)table->_strings->_data + offset;
        if (offset > 0 && string[-1] != 0) {
            string = NULL;
        }
    }
    return string;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C7D0);

extern "C" int func_0016C8F0(igStringTable* table, const char* string);
extern "C" int func_0016C7D0(igStringTable* table, const char* string);
extern "C" int func_0016C8A0(igStringTable* table, const char* string) {
    int index = func_0016C8F0(table, string);
    if (index != -1) {
        return index;
    }
    return func_0016C7D0(table, string);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016C8F0);

/* The offset of the string after the one at offset (past its NUL), -1 when out of range. */
extern "C" int func_0016CA40(igStringTable* table, int offset) {
    char* string = (char*)table->_strings->_data + offset;
    int count = table->_strings->_count;
    if (string == NULL || offset < 0) {
        return -1;
    }
    while (offset < count) {
        offset++;
        if (*string == 0) {
            if (offset < count) {
                return offset;
            }
            break;
        }
        string++;
    }
    return -1;
}

/* The hash bucket of a string: 0 for no string or no buckets. */
#ifdef NON_MATCHING
int igStringTable::vfunc54(const char* string) {
    unsigned int hash = 0;
    unsigned int count = _hashIndex ? _hashIndex->_count : 0;
    if (string && count) {
        for (; *string; string++) {
            hash ^= (hash << 5) + (hash >> 2) + *string;
        }
        return hash % count;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc54__13igStringTableFPCc);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc58__13igStringTableFPci);

extern "C" const int D_003F0410;
void igStringTable::vfunc5C(int hashCapacity) {
    func_0016C4D0(this, hashCapacity);
    if (hashCapacity) {
        if (!_hashIndex) {
            _hashIndex.instantiate(func_00160E30(this));
        }
        _hashIndex->setCount(hashCapacity, sizeof(int));
        _hashIndex->setCapacity(hashCapacity, sizeof(int));
        int count = _hashIndex->_count;
        int* data = (int*)_hashIndex->_data;
        for (int i = 0; i < count; i++) {
            data[i] = D_003F0410;
        }
        char* begin;
        char* end;
        char* string;
        begin = (char*)_strings->_data;
        string = begin;
        end = begin + _strings->_count;
        while (string < end) {
            if (!vfunc58(string, string - begin)) {
                return;
            }
            string += strlen(string) + 1;
        }
    } else if (_hashIndex._ptr) {
        _hashIndex = NULL;
    }
}

unsigned short igStructMetaField::vfunc5C() {
    return _size;
}

int igStructMetaField::vfuncD8(void* value, const char* string, int arg) {
    return strlen(string);
}

igStringRef igStructMetaField::vfuncDC(void* value, int arg) {
    return igStringRef(_fieldName._string);
}

int igStructMetaField::vfunc64() {
    return _alignment;
}

extern "C" void func_0016CE90(igSymbolTable* table, int capacity) {
    table->_capacity = capacity;
}

extern "C" void func_0016CEA0(igSymbolTable* table, int capacity) {
    table->_hashCapacity = capacity;
}

extern "C" void func_0016CEB0(igSymbolTable* table, unsigned int low, unsigned int high) {
    table->_lowAddress = low;
    table->_highAddress = high;
    if (table->_hashCapacity) {
        table->_hashIncrement = (table->_highAddress - table->_lowAddress) / table->_hashCapacity;
        if ((table->_highAddress - table->_lowAddress) % table->_hashCapacity) {
            table->_hashIncrement++;
        }
    } else {
        table->_hashIncrement = 1;
    }
}

extern "C" void func_0016CF30(igSymbolTable* table) {
    int capacity = table->_capacity * 4;
    if (capacity >= table->_symbols->_count) {
        func_0013A370(table->_symbols, capacity, 4);
    }
    table->vfunc78(table->_hashCapacity);
    func_0016C4C0(table->_symbolNames, table->_capacity * 4);
    func_0016C4D0(table->_symbolNames, table->_capacity);
    func_0016C4E0(table->_symbolNames);
    func_0016C4C0(table->_sourceFileNames, 0x1000);
    func_0016C4D0(table->_sourceFileNames, 0x100);
    func_0016C4E0(table->_sourceFileNames);
}

int igSymbolTable::vfunc54() {
    return _symbols->_count / 4;
}

extern "C" void func_0013A480(igDataList* list, int count, int elementSize);
igResult igSymbolTable::vfunc58(int count) {
    igUnsignedIntListNoClean* symbols = _symbols;
    int size = count * 4;
    if (size >= 0) {
        if (size <= symbols->_capacity) {
            symbols->_count = size;
        } else {
            func_0013A480(symbols, size, 4);
        }
    }
    return D_0042B270;
}

igResult igSymbolTable::vfunc5C(int index, char* name, int nameSize, unsigned int* address, unsigned int* size, char* file, int fileSize) {
    igResult result = D_0042B278;
    const char* text;
    if (index >= 0 && index * 4 < _symbols->_count) {
        int* symbol = (int*)_symbols->_data + index * 4;
        *address = symbol[1];
        if (name) {
            if ((text = func_0016C770(_symbolNames, symbol[0])) != NULL) {
                strncpy(name, text, nameSize);
            } else {
                *name = 0;
            }
        }
        *size = symbol[2];
        if (file) {
            if ((text = func_0016C770(_sourceFileNames, symbol[3])) != NULL) {
                strncpy(file, text, fileSize);
            } else {
                *file = 0;
            }
        }
        result = D_0042B270;
    } else {
        if (name) {
            *name = 0;
        }
        *address = 0;
        *size = 0;
        if (file) {
            *file = 0;
        }
    }
    return result;
}

int igSymbolTable::vfunc60(unsigned int address) {
    int start = vfunc70(address);
    int index = start;
    igIntListNoClean* hash = _hashIndex;
    unsigned int* symbol;
    int entry;
    int count;
    unsigned int end;
    int i = 0;
    int* table;
    count = hash->_count;
    table = (int*)hash->_data;
    for (;;) {
        entry = table[index];
        if (entry == -1) {
            break;
        }
        symbol = (unsigned int*)_symbols->_data + entry * 4;
        if (symbol[2] != 0) {
            end = symbol[1] + symbol[2];
        } else {
            end = symbol[1] + symbol[2] + 1;
        }
        if (address >= symbol[1] && address <= end) {
            return entry;
        }
        if (++index >= count) {
            index = 0;
        }
        if (++i >= count) {
            return -1;
        }
    }
    index = start - 1;
    while (index > 0) {
        if (((int*)hash->_data)[index] != -1) {
            break;
        }
        index--;
    }
    while (index > 0) {
        entry = ((int*)hash->_data)[index];
        if (entry == -1) {
            return -1;
        }
        symbol = (unsigned int*)_symbols->_data + entry * 4;
        if (symbol[2] != 0) {
            end = symbol[1] + symbol[2];
        } else {
            end = symbol[1] + symbol[2] + 1;
        }
        if (address >= symbol[1] && address <= end) {
            return entry;
        }
        index--;
    }
    return -1;
}

igResult igSymbolTable::vfunc64(unsigned int address, char* name, int nameSize, unsigned int* symbolAddress, unsigned int* size, char* file, int fileSize, int* x) {
    int index = vfunc60(address);
    igResult result = D_0042B278;
    *x = 0;
    if (index != -1) {
        result = vfunc5C(index, name, nameSize, symbolAddress, size, file, fileSize);
    }
    return result;
}

int igSymbolTable::vfunc68(const char* name, unsigned int address, int size, const char* file) {
    int index = vfunc60(address);
    if (index != -1) {
        return index;
    }
    return vfunc6C(name, address, size, file);
}

int igSymbolTable::vfunc6C(const char* name, unsigned int address, int size, const char* file) {
    int nameIndex = -1;
    int fileIndex = -1;
    int index = _symbols->_count / 4;
    if (name && *name) {
        nameIndex = func_0016C8A0(_symbolNames, name);
    }
    if (file && *file) {
        fileIndex = func_0016C8A0(_sourceFileNames, file);
    }
    int record[4];
    record[0] = nameIndex;
    record[1] = address;
    record[2] = size;
    record[3] = fileIndex;
    if (_symbols->getCount() + 4 > _symbols->getCapacity()) {
        _symbols->setCapacity(_symbols->getCapacity() * 2, sizeof(unsigned int));
    }
    func_0013A8E0(_symbols, 4, record);
    vfunc74(address, size, index);
    return index;
}

int igSymbolTable::vfunc70(unsigned int address) {
    int capacity = _hashCapacity;
    int index = 0;
    if (capacity != 0) {
        unsigned int increment = _hashIncrement;
        if (increment != 0) {
            index = ((address - _lowAddress) / increment) % capacity;
        }
    }
    return index;
}

bool igSymbolTable::vfunc74(unsigned int address, unsigned int size, int index) {
    int i = 0;
    int capacity = _hashIndex->_count;
    int probes = capacity / 2;
    if (capacity != 0) {
        int bucket = vfunc70(address);
        for (;;) {
            if (((int*)_hashIndex->_data)[bucket] == -1) {
                _hashIndex->set(bucket, index);
                break;
            }
            if (++bucket >= capacity) {
                bucket = 0;
            }
            if (++i >= probes) {
                vfunc78(capacity * 2);
                return false;
            }
        }
    }
    return true;
}

extern "C" int D_003F0418; /* the empty slot igSymbolTable::vfunc78 fills _hashIndex with */
struct igSymbol {
    int name;
    unsigned int address;
    int size; /* passed to vfunc74's unsigned size: the target evaluates it before the index */
    int file;
};
void igSymbolTable::vfunc78(int capacity) {
    func_0016CEA0(this, capacity);
    _hashIndex->setCapacity(capacity, 4);
    _hashIndex->setCount(capacity, 4);
    igIntListNoClean* hash = _hashIndex;
    int count = hash->_count;
    int* data = (int*)hash->_data;
    for (int i = 0; i < count; i++) {
        data[i] = D_003F0418;
    }
    if (_hashCapacity) {
        _hashIncrement = (_highAddress - _lowAddress) / _hashCapacity;
        if ((_highAddress - _lowAddress) % _hashCapacity) {
            _hashIncrement++;
        }
    } else {
        _hashIncrement = 1;
    }
    igSymbol* start = (igSymbol*)_symbols->_data;
    igSymbol* end = start + _symbols->_count / 4;
    for (igSymbol* p = start; p < end; p++) {
        if (!vfunc74(p->address, p->size, p - start)) {
            break;
        }
    }
}

igResult igThread::vfuncC0(Priority priority) {
    _priority = priority;
    return D_0042B270;
}

igResult igThread::vfuncC4(Priority priority) {
    _priority = priority;
    return D_0042B270;
}

void igThreadManager::vfunc58(igThread* thread) {
    thread->_refCount++;
    _sema->vfunc84();
    igNonRefCountedThreadList* list = _threadList;
    int index = list->getCount();
    if (index < list->getCapacity()) {
        list->_count++;
    } else {
        func_0013A480(list, index + 1, sizeof(igThread*));
    }
    ((igThread**)list->_data)[index] = thread;
    _sema->vfunc74();
}

/* Removes a thread from the manager's list, under the semaphore. */
void igThreadManager::vfunc5C(igThread* thread) {
    _sema->vfunc84();
    int index = _threadList->find(thread);
    if (index >= 0) {
        func_0013AA20(_threadList, index);
    }
    _sema->vfunc74();
}

void igThreadManager::vfunc28() {
    _sema->vfunc54();
}

/* Starts the thread manager: creates it, then registers the calling thread as the master one. */
extern "C" void func_0016DAA0() {
    D_00470B30 = igThreadManager::instantiateFromPool(func_001523F0());
    igRef<igThread> thread(igThread::instantiateFromPool(func_001523F0()), igTakeOver);
    thread->_isMaster = true;
    thread->vfuncD4();
    D_00470B30->vfunc58(thread);
}

/* Shuts the thread manager down: drops the calling thread from it, then releases both. */
extern "C" void func_0016DB50() {
    igThread* thread = D_00470B30->vfunc54();
    D_00470B30->vfunc5C(thread);
    igObjectRef::release(thread);
    igObjectRef::release(D_00470B30);
    D_00470B30 = NULL;
}

void igUnsignedCharArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F3F0) {
        igUnsignedCharMetaField::registerClass();
    }
    D_0046F3F0->vfuncC8(data, count * num);
}

unsigned short igUnsignedCharArrayMetaField::vfunc5C() {
    return _num;
}

int igUnsignedCharMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    int number = 0;
    sscanf(string, D_0042B2A0, &number, &count);
    *(unsigned char*)value = number;
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__23igUnsignedCharMetaFieldFPvi);

unsigned short igUnsignedCharMetaField::vfunc5C() {
    return 1;
}

extern "C" void func_0016DD70(igMetaField* field, unsigned char value) {
    field->vfunc84(&value);
}

int igUnsignedCharMetaField::vfunc64() {
    return 1;
}

void igUnsignedIntArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F3C8) {
        igUnsignedIntMetaField::registerClass();
    }
    D_0046F3C8->vfuncC8(data, count * num);
}

unsigned short igUnsignedIntArrayMetaField::vfunc5C() {
    return _num * 4;
}

int igUnsignedIntMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_0042B2A0, value, &count);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__22igUnsignedIntMetaFieldFPvi);

unsigned short igUnsignedIntMetaField::vfunc5C() {
    return 4;
}

igUnsignedIntMetaField::igUnsignedIntMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 4;
}

extern "C" void func_0016DF50(igMetaField* field, unsigned int value) {
    field->vfunc84(&value);
}

int igUnsignedIntMetaField::vfunc64() {
    return 4;
}

void igUnsignedLongArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F3A0) {
        igUnsignedLongMetaField::registerClass();
    }
    D_0046F3A0->vfuncC8(data, count * num);
}

unsigned short igUnsignedLongArrayMetaField::vfunc5C() {
    return _num * 8;
}

int igUnsignedLongMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_00429FB0, value, &count);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__23igUnsignedLongMetaFieldFPvi);

unsigned short igUnsignedLongMetaField::vfunc5C() {
    return 8;
}

igUnsignedLongMetaField::igUnsignedLongMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 8;
}

extern "C" void func_0016E130(igMetaField* field, unsigned long value) {
    field->vfunc84(&value);
}

int igUnsignedLongMetaField::vfunc64() {
    return 8;
}

void igUnsignedShortArrayMetaField::vfuncC8(void* data, int count) {
    int num = _num;
    if (!D_0046F378) {
        igUnsignedShortMetaField::registerClass();
    }
    D_0046F378->vfuncC8(data, count * num);
}

unsigned short igUnsignedShortArrayMetaField::vfunc5C() {
    return _num * 2;
}

int igUnsignedShortMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_0042B280, value, &count);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__24igUnsignedShortMetaFieldFPvi);

unsigned short igUnsignedShortMetaField::vfunc5C() {
    return 2;
}

/* Sets a meta-field's short value through slot 0x84. */
extern "C" void func_0016E2D0(igMetaField* field, unsigned short value) {
    field->vfunc84(&value);
}

igUnsignedShortMetaField::igUnsignedShortMetaField(igMetaObject* meta, int flag) : igMetaField(meta, flag) {
    _size = 2;
}

int igUnsignedShortMetaField::vfunc64() {
    return 2;
}

int igVirtualCFuncMetaField::vfuncD8(void* value, const char* string, int arg) {
    int count = 0;
    sscanf(string, D_0042B2B0, value, &count);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncDC__23igVirtualCFuncMetaFieldFPvi);

unsigned short igVirtualCFuncMetaField::vfunc5C() {
    return 4;
}

void igVirtualCFuncMetaField::vfunc68(igObject* object) {
    if (object) {
        void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
        vfunc58(object, (char*)vtable + *(int*)_default);
    }
}

void igVirtualCFuncMetaField::vfunc70(igObject* object) {
    if (object) {
        void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
        vfunc58(object, (char*)vtable + *(int*)_default);
    }
}

int igVirtualCFuncMetaField::vfunc64() {
    return 4;
}

#ifdef NON_MATCHING
extern "C" bool D_0046E848;
extern "C" bool D_0046E84C;
extern "C" char D_0042B2C0[];
extern "C" char D_0042B300[];
extern "C" void func_00186C60(void);
extern "C" void func_0016E4E0(igArenaMemoryPool* pool) {
    igArenaState* state = pool->_arenaState;
    int i;
    unsigned int smallest;
    func_00186C60();
    for (i = 1; i < 0x60; i++) {
        igArenaChunk* bin = &state->_bins[i]._chunk;
        bin->links()[0] = bin;
        bin->links()[1] = bin;
    }
    state->_value7C8 = 0;
    state->_value7D4 = 0;
    state->_value7CC = 0x40000;
    state->_value7C4 = 0x40000;
    state->_flags7E0 |= 1;
    smallest = pool->_smallestChunkSize > 0x4B ? pool->_smallestChunkSize : 0x48;
    state->_word000 = (state->_word000 & 3) | smallest;
    if (pool->_size != 0) {
        unsigned int raw = (unsigned int)pool->vfunc60();
        if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && raw == 0) {
            if (pool->_messageLevel > 0) {
                func_00159590(0, pool);
                IG_REPORT_WARNING(D_0046E848, D_0042B2C0);
            }
        }
        if ((raw & 7) != 4) {
            unsigned int old = raw;
            raw = ((raw + 7) & ~7) + 4;
            pool->_size -= (int)(raw - old);
        }
        if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && pool->_size <= pool->_smallestChunkSize) {
            if (pool->_messageLevel > 0) {
                func_00159590(0, pool);
                IG_REPORT_WARNING(D_0046E84C, D_0042B300, pool->_smallestChunkSize);
            }
        }
        state->_top2C = (igArenaChunk*)raw;
        state->_top2C->init(pool->_size, pool->_poolIndex, 0);
        state->_top2C->_prevInUse = 1;
    } else {
        state->_top2C = &state->_bins[1]._chunk;
    }
    state->_pageSize7DC = D_00470B60->vfunc38();
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016E4E0);
#endif

extern "C" void func_0016E9D0(igArenaMemoryPool* pool, igArenaChunk* chunk) {
    igArenaState* state = pool->_arenaState;
    igArenaChunk* end;
    igArenaChunk* start;
    unsigned int total;
    unsigned int size = chunk->_size;
    if (chunk->_isLarge == 1) {
        size += chunk->_sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    total = size + (chunk->_extraWords + 1) * 4;
    end = (igArenaChunk*)pool->vfunc19C();
    start = (igArenaChunk*)pool->vfunc198();
    if (!(chunk->_isLarge == 1 ? chunk->_isFree : 0)) {
        if (chunk != state->_top2C) {
            if (state->_flags7E0 & 1) {
                if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && chunk < start) {
                    if (pool->_messageLevel > 0) {
                        func_00159590(0, pool);
                        IG_REPORT_WARNING(D_0046E850, D_0042B360, chunk, D_0042B3B0, start);
                    }
                }
                if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && end < (igArenaChunk*)((char*)chunk + total)) {
                    if (pool->_messageLevel > 0) {
                        func_00159590(0, pool);
                        IG_REPORT_WARNING(D_0046E854, D_0042B360, chunk, D_0042B3D0, state->_top2C);
                    }
                }
            }
        } else {
            if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && total < ((pool->_smallestChunkSize + 7) & ~7)) {
                if (pool->_messageLevel > 0) {
                    func_00159590(0, pool);
                    IG_REPORT_WARNING(D_0046E858, D_0042B360, chunk, D_0042B3F0, (pool->_smallestChunkSize + 7) & ~7);
                }
            }
            if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && !chunk->_prevInUse) {
                if (pool->_messageLevel > 0) {
                    func_00159590(0, pool);
                    IG_REPORT_WARNING(D_0046E85C, D_0042B410, chunk, D_0042B450);
                }
            }
        }
    } else {
        if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && (chunk->_isLarge == 1 ? chunk->_isFree : 0)) {
            if (pool->_messageLevel > 0) {
                func_00159590(0, pool);
                IG_REPORT_WARNING(D_0046E860, D_0042B410, chunk, D_0042B470);
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016ED50);

extern "C" void func_0016F400(igArenaMemoryPool* pool, igArenaChunk* chunk) {
    igArenaState* state = pool->_arenaState;
    igArenaChunk* prev;
    igArenaChunk* next;
    func_0016E9D0(pool, chunk);
    if (chunk->isFree()) {
        return;
    }
    if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && !chunk->next()->_prevInUse) {
        if (pool->_messageLevel > 0) {
            func_00159590(0, pool);
            IG_REPORT_WARNING(D_0046E88C, D_0042B410, chunk, D_0042B690);
        }
    }
    next = chunk->next();
    if (!chunk->_prevInUse) {
        prev = chunk->prev();
        if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && prev->next() != chunk) {
            if (pool->_messageLevel > 0) {
                func_00159590(0, pool);
                IG_REPORT_WARNING(D_0046E890, D_0042B410, chunk, D_0042B6D0);
            }
        }
        func_0016ED50(pool, prev);
    }
    if (next == state->_top2C) {
        if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && !next->_prevInUse) {
            if (pool->_messageLevel > 0) {
                func_00159590(0, pool);
                IG_REPORT_WARNING(D_0046E894, D_0042B410, chunk, D_0042B6F0);
            }
        }
        if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && next->total() < ((pool->_smallestChunkSize + 7) & ~7)) {
            if (pool->_messageLevel > 0) {
                func_00159590(0, pool);
                IG_REPORT_WARNING(D_0046E898, D_0042B360, chunk, D_0042B730, next->total());
            }
        }
    } else if (!next->next()->_prevInUse) {
        func_0016ED50(pool, next);
    }
}

#ifdef NON_MATCHING
extern "C" bool D_0046E89C;
extern "C" bool D_0046E8A0;
extern "C" bool D_0046E8A4;
extern "C" bool D_0046E8A8;
extern "C" bool D_0046E8AC;
extern "C" bool D_0046E8B0;
extern "C" bool D_0046E8B4;
extern "C" bool D_0046E8B8;
extern "C" bool D_0046E8BC;
extern "C" char D_0042B760[];
extern "C" char D_0042B780[];
extern "C" char D_0042B7A0[];
extern "C" char D_0042B7C0[];
extern "C" char D_0042B7E0[];
extern "C" char D_0042B800[];
extern "C" char D_0042B840[];
extern "C" char D_0042B870[];
extern "C" char D_0042B8A0[];
extern "C" void func_0016F880(igArenaMemoryPool* pool, igArenaChunk* chunk, unsigned int request) {
    igArenaState* state = pool->_arenaState;
    igArenaChunk* end;
    igArenaChunk* start;
    unsigned int total;
    unsigned int size = chunk->_size;
    if (chunk->_isLarge == 1) {
        size += chunk->_sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    total = size + (chunk->_extraWords + 1) * 4;
    end = (igArenaChunk*)pool->vfunc19C();
    start = (igArenaChunk*)pool->vfunc198();
    if (!(chunk->_isLarge == 1 ? chunk->_isFree : 0)) {
        if (chunk != state->_top2C) {
            if (state->_flags7E0 & 1) {
                if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && chunk < start) {
                    if (pool->_messageLevel > 0) {
                        func_00159590(0, pool);
                        IG_REPORT_WARNING(D_0046E89C, D_0042B360, chunk, D_0042B760, start);
                    }
                }
                if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && end < (igArenaChunk*)((char*)chunk + total)) {
                    if (pool->_messageLevel > 0) {
                        func_00159590(0, pool);
                        IG_REPORT_WARNING(D_0046E8A0, D_0042B360, chunk, D_0042B780, end);
                    }
                }
            }
        } else {
            if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && total < ((pool->_smallestChunkSize + 7) & ~7)) {
                if (pool->_messageLevel > 0) {
                    func_00159590(0, pool);
                    IG_REPORT_WARNING(D_0046E8A4, D_0042B360, chunk, D_0042B7A0, (pool->_smallestChunkSize + 7) & ~7);
                }
            }
            if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && !chunk->_prevInUse) {
                if (pool->_messageLevel > 0) {
                    func_00159590(0, pool);
                    IG_REPORT_WARNING(D_0046E8A8, D_0042B410, chunk, D_0042B7C0);
                }
            }
        }
    } else {
        if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && (chunk->_isLarge == 1 ? chunk->_isFree : 0)) {
            if (pool->_messageLevel > 0) {
                func_00159590(0, pool);
                IG_REPORT_WARNING(D_0046E8AC, D_0042B410, chunk, D_0042B7E0);
            }
        }
    }
    if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && total < ((pool->_smallestChunkSize + 7) & ~7)) {
        if (pool->_messageLevel > 0) {
            func_00159590(0, pool);
            IG_REPORT_WARNING(D_0046E8B0, D_0042B360, chunk, D_0042B800, total);
        }
    }
    if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && ((unsigned int)chunk->links() & 7) != 0) {
        if (pool->_messageLevel > 0) {
            func_00159590(0, pool);
            IG_REPORT_WARNING(D_0046E8B4, D_0042B410, chunk, D_0042B840);
        }
    }
    if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && (int)total - (int)request < 0) {
        if (pool->_messageLevel > 0) {
            func_00159590(0, pool);
            IG_REPORT_WARNING(D_0046E8B8, D_0042B360, chunk, D_0042B870, total);
        }
    }
    if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && (int)total - (int)(request + ((pool->_smallestChunkSize + 7) & ~7)) >= 0) {
        if (pool->_messageLevel > 0) {
            func_00159590(0, pool);
            IG_REPORT_WARNING(D_0046E8BC, D_0042B360, chunk, D_0042B8A0, total);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016F880);
#endif

extern "C" void func_0016FE20(igArenaMemoryPool* pool, unsigned char* chunk, unsigned int request) {
    func_0016F880(pool, (igArenaChunk*)chunk, request);
    if (pool->_heapIntegrityCheckLevel > 0 && pool->_messageLevel > 0 && !(chunk[0] & 1)) {
        if (pool->_messageLevel > 0) {
            func_00159590(0, pool);
            IG_REPORT_WARNING(D_0046E8C0, D_0042B410, chunk, D_0042B8D0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0016FEC0);

extern "C" bool D_0046E8F4;
extern "C" bool D_0046E8F8;
extern "C" char D_0042BC90[];
extern "C" char D_0042BCC0[];

/* Adds the range [address, address + size] to the arena's range list, merging it into a
   range that holds address; a negative size cuts a range back to address (or removes it). */
void igArenaMemoryPool::vfunc1A0(void* address, int size) {
    igArenaState* state = _arenaState;
    bool found = false;
    igArenaChunk* start = (igArenaChunk*)address;
    igArenaChunk* end = size < 0 ? start : (igArenaChunk*)((char*)address + size);
    for (int i = state->_count7EC - 2; i >= 0; i -= 2) {
        if (start >= state->_ranges7E4[i] && start <= state->_ranges7E4[i + 1]) {
            if (found) {
                if (_messageLevel >= 2) {
                    IG_REPORT_WARNING(D_0046E8F4, D_0042BC90);
                }
                return;
            }
            if (size < 0 && state->_ranges7E4[i] == end) {
                if (i + 2 < state->_count7EC) {
                    memcpy(&state->_ranges7E4[i], &state->_ranges7E4[i + 2], (state->_count7EC - (i + 2)) * 4);
                }
                state->_count7EC -= 2;
            } else if (size < 0 || state->_ranges7E4[i + 1] < end) {
                state->_ranges7E4[i + 1] = end;
            }
            found = true;
            if (_heapIntegrityCheckLevel < 2) {
                break;
            }
        }
        if (size > 0) {
            break;
        }
    }
    if (found) {
        return;
    }
    if (size < 0) {
        return;
    }
    if (state->_count7EC >= state->_capacity7E8) {
        int capacity = state->_capacity7E8 + 2;
        if (capacity == 0) {
            capacity = 0x200;
        }
        void* ranges = D_00470B60->vfunc18(state->_ranges7E4, capacity * 4);
        if (ranges) {
            state->_ranges7E4 = (igArenaChunk**)ranges;
            state->_capacity7E8 = capacity;
        } else {
            if (_messageLevel > 0) {
                func_00159590(0, this);
                IG_REPORT_WARNING(D_0046E8F8, D_0042BCC0);
            }
            return;
        }
    }
    state->_ranges7E4[state->_count7EC] = start;
    state->_ranges7E4[state->_count7EC + 1] = (igArenaChunk*)((char*)address + size);
    state->_count7EC += 2;
    int half = state->_count7EC / 2;
    if (state->_value7F0 < half) {
        state->_value7F0 = half;
    }
}

extern "C" void func_00170FC0(igArenaMemoryPool* pool, int index, igArenaChunk* start, igArenaChunk* end);
extern "C" void func_00170EE0(igArenaMemoryPool* pool) {
    igArenaState* state = pool->_arenaState;
    if (state->_count7EC == 0 || state->_ranges7E4 == NULL || state->_capacity7E8 == 0) {
        return;
    }
    if (state->_count7EC < 0 || state->_capacity7E8 < 0 || state->_count7EC > state->_capacity7E8) {
        return;
    }
    for (int i = 0; i < state->_count7EC; i += 2) {
        func_00170FC0(pool, i, state->_ranges7E4[i], state->_ranges7E4[i + 1]);
    }
    func_00164010(D_00429A10);
    func_00164260();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00170FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001712D0);

extern "C" char* func_001713F0(char* buffer, int size, int value, igMetaEnum* metaEnum) {
    igStringRef name = func_0015BE60(metaEnum, value);
    strncpy(buffer, name._string, size - 1);
    buffer[size - 1] = 0;
    return buffer;
}

void igArenaMemoryPool::vfunc148(const char* title) {
    char flags[256];
    char checkLevel[64];
    char messageLevel[64];
    if (title && *title) {
        func_00164010(D_004294F0, title);
        func_00164260();
    }
    int netAllocsHigh = _netAllocsHigh;
    int nFrees = _nFrees;
    int nAllocs = _nAllocs;
    func_00164010(D_0042BFD0, (int)vfuncB4(), (int)vfuncB8(), (int)vfunc170(), (int)vfunc174(),
                  (long)nAllocs, (long)nFrees, (long)(nAllocs - nFrees), (long)netAllocsHigh, (int)vfuncA0(),
                  vfuncA8(), (int)vfunc88(), vfunc60(), vfunc198(), vfunc19C(),
                  func_0017C320(this), func_0017C340(this), vfunc154(),
                  func_001712D0(flags, sizeof(flags), _poolOptionFlags, func_00130A90()),
                  func_001713F0(checkLevel, sizeof(checkLevel), _heapIntegrityCheckLevel, func_00130B50()),
                  func_001713F0(messageLevel, sizeof(messageLevel), _messageLevel, func_00130AF0()));
    func_00164260();
}

extern "C" void func_0017C3A0(igArenaMemoryPool* pool);
extern "C" void func_0017C3E0(igArenaMemoryPool* pool);
igResult igArenaMemoryPool::vfunc17C() {
    func_0017C3A0(this);
    igResult result = vfunc180();
    func_0017C3E0(this);
    return result;
}

extern "C" igResult func_001717B0(igArenaMemoryPool* pool);
extern "C" void func_0016FEC0(igArenaMemoryPool* pool);
igResult igArenaMemoryPool::vfunc180() {
    igResult result = func_001717B0(this);
    func_0016FEC0(this);
    return result;
}

extern "C" igResult func_001717B0(igArenaMemoryPool* pool) {
    igArenaState* state = pool->_arenaState;
    igResult result;
    result = D_0042B270;
    if (state->_count7EC == 0) {
        return D_0042B270;
    }
    if (state->_ranges7E4 == NULL || state->_capacity7E8 == 0) {
        if (pool->_messageLevel > 0) {
            func_00159590(0, pool);
            IG_REPORT_WARNING(D_0046E8FC, D_0042C370);
        }
        result = D_0042B278;
    }
    if (state->_count7EC < 0 || state->_capacity7E8 < 0 || state->_count7EC > state->_capacity7E8) {
        if (pool->_messageLevel >= 3) {
            IG_REPORT_WARNING(D_0046E900, D_0042C3B0);
        }
        return D_0042B278;
    }
    for (int i = 0; i < state->_count7EC; i += 2) {
        if (func_00171970(pool, i, state->_ranges7E4[i], state->_ranges7E4[i + 1]) == D_0042B278) {
            result = D_0042B278;
            break;
        }
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00171970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00171D80);

#ifdef NON_MATCHING
extern "C" void func_0016FEC0(igArenaMemoryPool* pool);

/* Trims the top chunk: gives back the whole pages above pad bytes (keeping _preSize bytes of the
   system allocation) through slot 0x18C, rewrites the top's header and removes the range. */
extern "C" int func_00173680(igArenaMemoryPool* pool, int pad) {
    igArenaState* state = pool->_arenaState;
    igArenaChunk* top = state->_top2C;
    int pageSize = state->_pageSize7DC;
    if (top != (igArenaChunk*)&state->_bins[1]) {
        if (pool->_size == 0) {
            unsigned int total;
            unsigned int size = top->_size;
            int extra;
            if (top->_isLarge == 1) {
                size += top->_sizeHigh << 19;
            }
            size = (size + 3) & ~3;
            total = size + (top->_extraWords + 1) * 4;
            extra = pageSize * ((pageSize - 1 + (total - pad - ((pool->_smallestChunkSize + 7) & ~7))) / pageSize - 1);
            if (pool->_preSize != 0) {
                if (pool->_systemAllocated - extra < pool->_preSize) {
                    extra = pageSize * (((int)pool->_systemAllocated - pool->_preSize + (pageSize - 1)) / pageSize - 1);
                }
            }
            if (extra > 0) {
                char* address = (char*)top + total - extra;
                pool->vfunc18C(address, extra);
                state->_size7FC -= extra;
                state->_top2C->init(total - extra, pool->_poolIndex, 0);
                state->_top2C->_prevInUse = 1;
                pool->vfunc1A0(address, -extra);
                if (pool->_heapIntegrityCheckLevel >= 2) {
                    func_0016FEC0(pool);
                }
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00173680);
#endif

bool igArenaMemoryPool::vfunc64() {
    igArenaState* state = _arenaState;
    int i;
    bool freed = false;
    func_00177EE0(this);
    if (_size != 0) {
        return 0;
    }
    if (state->_count7EC < 0 || state->_capacity7E8 < 0 || state->_count7EC > state->_capacity7E8) {
        if (_messageLevel >= 3) {
            IG_REPORT_WARNING(D_0046E92C, D_0042CA80);
        }
        return 0;
    }
    for (i = state->_count7EC - 2; i >= 0; i -= 2) {
        if (func_00173C80(this, i, state->_ranges7E4[i], state->_ranges7E4[i + 1]) == D_0042B270) {
            if (i < state->_count7EC - 2) {
                memcpy(&state->_ranges7E4[i], &state->_ranges7E4[i + 2], (state->_count7EC - (i + 2)) * sizeof(igArenaChunk*));
            }
            freed = true;
            state->_ranges7E4[state->_count7EC - 1] = NULL;
            state->_ranges7E4[state->_count7EC - 2] = NULL;
            state->_count7EC -= 2;
        }
    }
    return freed;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00173C80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00174180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001742A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00177130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00177EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00178860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0017A600);

extern "C" void func_00177EE0(igArenaMemoryPool* pool);
extern "C" int func_00173680(igArenaMemoryPool* pool, int pad);
extern "C" void func_0017BA70(igArenaMemoryPool* pool, int arg) {
    func_00177EE0(pool);
    func_00173680(pool, arg);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncAC__17igArenaMemoryPoolFP16igMemoryPoolInfo);

void igArenaMemoryPool::vfunc70() {
    if (!_isActive) {
        _allocedBytes = 0;
        _allocedBytesWithOverhead = 0;
        _allocedBytesHigh = 0;
        _allocedBytesHighWithOverhead = 0;
        _nAllocs = 0;
        _nFrees = 0;
        _netAllocsHigh = 0;
        _isActive = true;
        _poolPreSized = 0;
        if (_poolOptionFlags & 8) {
            vfunc80(true);
        }
        if (_preSize) {
            vfuncF4(vfuncC4(16));
        }
    }
}

void igArenaMemoryPool::vfunc74() {
    if (_size != 0) {
        _allocedBytes = 0;
        _allocedBytesWithOverhead = 0;
        _allocedBytesHigh = 0;
        _allocedBytesHighWithOverhead = 0;
        _systemAllocated = 0;
        _nAllocs = 0;
        _nFrees = 0;
        _netAllocsHigh = 0;
        if (_arenaState != NULL) {
            memset(_arenaState, 0, 0x814);
        }
    } else {
        func_0017BA70(this, 0);
    }
}

void igArenaMemoryPool::vfunc78() {
    if (_isActive) {
        _isActive = false;
        vfunc74();
    }
}

bool igArenaMemoryPool::vfunc7C() {
    return _isActive;
}

void* igArenaMemoryPool::vfunc60() {
    return _rawMemory;
}

igResult igArenaMemoryPool::init(void* block, unsigned long size, bool arg) {
    if (!_isActive) {
        _rawMemory = block;
        size &= ~3;
        _arenaState->_block7F4 = block;
        _size = size;
        _isAlchemyMemory = arg;
        _arenaState->_size7FC = size;
        _arenaState->_size800 = size;
        _arenaState->_size808 = size;
        _allocedBytes = 0;
        _allocedBytesWithOverhead = 0;
        _allocedBytesHigh = 0;
        _allocedBytesHighWithOverhead = 0;
        _systemAllocated = 0;
        _nAllocs = 0;
        _nFrees = 0;
        _netAllocsHigh = 0;
        return D_0042B270;
    }
    return D_0042B278;
}

bool igArenaMemoryPool::vfunc5C() {
    return _isAlchemyMemory;
}

int igArenaMemoryPool::vfunc6C() {
    return 0;
}

extern "C" void func_0017DC50(igArenaMemoryPool* pool, int flags);

/* Enables or disables the allocation lock, as igAliasMemoryPool::vfunc80, after setting or
   clearing pool option 8 through func_0017DC50. */
igResult igArenaMemoryPool::vfunc80(bool enable) {
    func_0017DC50(this, enable ? _poolOptionFlags | 8 : _poolOptionFlags & ~8);
    if (enable == false) {
        igRef<igSemaphore> lock = _allocationLock;
        _allocationLock = NULL;
        if (lock) {
            lock->vfunc7C(true);
            lock->vfunc58();
        }
    } else if (enable == true) { /* the game tests the masked flag a second time */
        if (_allocationLock) {
            return D_0042B270;
        }
        igRef<igSemaphore> lock(igSemaphore::instantiateFromPool(func_00160E30(this)), igTakeOver);
        lock->vfunc54();
        _allocationLock = lock;
    }
    return D_0042B270;
}

igResult igArenaMemoryPool::vfunc84(unsigned long size) {
    return D_0042B278;
}

unsigned long igArenaMemoryPool::vfunc88() {
    return _arenaState->_size808;
}

igResult igArenaMemoryPool::vfunc9C(unsigned long size) {
    if (_size == 0 || size <= _size) {
        _maxSize = size;
        return D_0042B270;
    }
    return D_0042B278;
}

unsigned long igArenaMemoryPool::vfuncA0() {
    return _maxSize;
}

igResult igArenaMemoryPool::vfuncA4(unsigned int size) {
    _preSize = size;
    _poolPreSized = 0;
    if (vfunc7C()) {
        vfuncF4(vfuncC4(0x10));
    }
    return D_0042B270;
}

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

extern "C" int func_0017C320(igArenaMemoryPool* pool) {
    return pool->_arenaState->_count7EC / 2;
}

extern "C" int func_0017C340(igArenaMemoryPool* pool) {
    return pool->_arenaState->_value7F0;
}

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

extern "C" void func_0017C3A0(igArenaMemoryPool* pool) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc7C(true);
    }
}

extern "C" void func_0017C3E0(igArenaMemoryPool* pool) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc74();
    }
}

extern "C" void* func_0017C410(igArenaMemoryPool* pool, void* result) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc74();
    }
    return result;
}

void* igArenaMemoryPool::vfuncC4(unsigned int size) {
    return vfunc184(0, size, _alignment);
}

void* igArenaMemoryPool::alloc(unsigned int size, unsigned short align) {
    return vfunc184(0, size, align);
}

void* igArenaMemoryPool::vfuncCC(unsigned int count, unsigned int size) {
    unsigned int total = count * size;
    void* block = vfunc184(NULL, total, _alignment);
    if (block != NULL && total != 0) {
        if (isPoolOptionSet(2) || !isPoolOptionSet(4)) {
            memset(block, 0, total);
        }
    }
    return block;
}

void* igArenaMemoryPool::vfuncD0(unsigned int count, unsigned int size, unsigned short alignment) {
    unsigned int total = count * size;
    void* block = vfunc184(NULL, total, alignment);
    if (block != NULL && total != 0) {
        if (isPoolOptionSet(2) || !isPoolOptionSet(4)) {
            memset(block, 0, total);
        }
    }
    return block;
}

void* igArenaMemoryPool::vfuncD4(void* block, unsigned int size) {
    return vfunc184(block, size, _alignment);
}

void* igArenaMemoryPool::vfuncD8(void* block, unsigned int size, unsigned short alignment) {
    return vfunc184(block, size, alignment);
}

#ifdef NON_MATCHING
extern "C" bool D_0046E960;
extern "C" bool D_0046E964;
extern "C" char D_0042D200[];
extern "C" char D_0042D270[];
/* The record in front of each block of a vfuncE4 group: the offset back to the first record and,
   in the first one only, the block count (as igMallocMemoryPool's). */
struct UnkArenaGroupRecord {
    unsigned short _offset;
    unsigned short _count;
};
/* Allocates count blocks as one arena block: a word with the total, then for each block a group
   record (the offset back to the first record and, in the first, the count) and a block header.
   With pool option 1 each block carries a 12-byte guard (an offset word and a 0xAAAAAAAF marker
   in front, a 0xBBBBBBBF word at the end). */
igResult igArenaMemoryPool::vfuncE4(unsigned short count, unsigned int* sizes, void** blocks) {
    char* raw;
    char* p;
    unsigned int guard;
    igArenaChunk* header;
    unsigned int total;
    unsigned int i;
    guard = 0;
    if (isPoolOptionSet(1)) {
        guard = 12;
    }
    total = guard + 4;
    if (_alignment > 8) {
        unsigned short* alignments = (unsigned short*)vfuncC4(count * 2);
        for (unsigned int j = 0; j < count; j++) {
            alignments[j] = _alignment;
        }
        igResult result = vfuncE8(count, sizes, blocks, alignments);
        vfuncF4(alignments);
        return result;
    }
    for (i = 0; i < count; i++) {
        unsigned int size = guard + sizes[i];
        bool fits = ((unsigned int)_poolIndex >> 1) < 0x20;
        unsigned int extra;
        if (size >= 0x80000 || !fits) {
            extra = 12;
        } else {
            extra = 4;
        }
        unsigned int n = (size + extra + 3) & ~3;
        if (n < 4) {
            n = 4;
        }
        int chunk = n + 12;
        total += (chunk + 7) & ~7;
    }
    raw = NULL;
    while (true) {
        if (_allocedBytes + total <= _maxSize) {
            raw = (char*)vfuncC4(total);
            if (raw != NULL) {
                _nAllocs += count;
                raw += 4;
                UnkArenaGroupRecord* first = (UnkArenaGroupRecord*)(raw + 4);
                p = raw + 12;
                header = (igArenaChunk*)p;
                *(unsigned int*)raw = total;
                first->_offset = 0;
                first->_count = count;
                unsigned int size = sizes[0] + guard;
                header->initBlock(size, vfunc154() >> 1, 0);
                blocks[0] = header->data();
                p += header->total();
                if (guard != 0) {
                    ((unsigned int*)blocks[0])[1] = 0xAAAAAAAF;
                    ((unsigned int*)blocks[0])[0] = 8;
                    blocks[0] = (char*)blocks[0] + 8;
                    ((unsigned int*)((char*)header + header->total()))[-1] = 0xBBBBBBBF;
                    p += guard;
                }
                for (i = 1; i < count; i++) {
                    if ((unsigned int)p & 7) {
                        p += 4;
                    }
                    UnkArenaGroupRecord* record = (UnkArenaGroupRecord*)p;
                    record->_offset = p - (char*)first;
                    record->_count = 0;
                    size = guard + sizes[i];
                    p += 8;
                    header = (igArenaChunk*)p;
                    header->initBlock(size, vfunc154() >> 1, 0);
                    blocks[i] = header->data();
                    p += header->total();
                    if (guard != 0) {
                        ((unsigned int*)blocks[i])[1] = 0xAAAAAAAF;
                        ((unsigned int*)blocks[i])[0] = 8;
                        blocks[i] = (char*)blocks[i] + 8;
                        ((unsigned int*)((char*)header + header->total()))[-1] = 0xBBBBBBBF;
                        p += guard;
                    }
                }
            }
            break;
        }
        if (!vfunc54(total, 1)) {
            if (isPoolOptionSet(0x20)) {
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && _allocedBytes + total > _maxSize) {
                    if (_messageLevel > 0) {
                        func_00159590(0, this);
                        IG_REPORT_WARNING(D_0046E960, D_0042D200, (int)_maxSize, (int)_allocedBytes);
                    }
                }
            } else if (_messageLevel >= 3) {
                IG_REPORT_WARNING(D_0046E964, D_0042D270, _poolIndex, sizes, (int)_allocedBytes, (int)_maxSize);
            }
            break;
        }
    }
    if (raw == NULL) {
        for (i = 0; i < count; i++) {
            blocks[i] = NULL;
        }
        return D_0042B278;
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncE4__17igArenaMemoryPoolFUsPUiPPv);
#endif

igResult igArenaMemoryPool::vfuncE8(unsigned short count, unsigned int* sizes, void** blocks,
                                     unsigned short* alignments) {
    return D_0042B278;
}

void igArenaMemoryPool::vfuncEC(unsigned int count, void** blocks) {
    void* block = blocks[0];
    igMallocBlockHeader* header = (igMallocBlockHeader*)((char*)block - 4);
    if (header->_isLarge == 1) {
        header = (igMallocBlockHeader*)((char*)block - 12);
    }
    char* record;
    if (header->_recordShifted) {
        record = (char*)header - 10;
    } else {
        record = (char*)header - 8;
    }
    unsigned int* raw = (unsigned int*)(record - 4);
    _nFrees += *(unsigned short*)(record + 2);
    vfuncF4((void*)((int)raw - 4));
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncF0__17igArenaMemoryPoolFUi);

extern "C" bool D_0046E974;
extern "C" bool D_0046E978;
extern "C" char D_0042D430[];
extern "C" int D_00470B48;
/* Resets the pool: a fresh count word, a cleared 0x814-byte arena state, the statistics and
   options at their defaults, and the arena's range table (0x200 entries) on first use. */
void igArenaMemoryPool::vfunc168() {
    _refCount = 0;
    _countBits._count = 1;
    _countBytes._poolIndex = 0;
    _arenaState = (igArenaState*)D_00470B60->vfunc10(0x814);
    if (!_arenaState) {
        IG_REPORT_ERROR(D_0046E974, D_0042D430);
    }
    memset(_arenaState, 0, 0x814);
    _rawMemory = NULL;
    _isAlchemyMemory = false;
    _allocedBytes = 0;
    _allocedBytesWithOverhead = 0;
    _systemAllocated = 0;
    _elementSize = 0;
    _nAllocs = 0;
    _nFrees = 0;
    _netAllocsHigh = 0;
    _maxSize = (unsigned long)-1;
    _size = 0;
    _preSize = 0;
    _alignment = 1;
    _eventTracker = NULL;
    _isActive = false;
    D_00470B48++;
    _allocationLock = NULL;
    _poolIndex = 0;
    _heapIntegrityCheckLevel = kNoChecking;
    _messageLevel = kErrorMessages;
    _poolOptionFlags = D_003F0428 & ~8;
    _poolPreSized = 0;
    _smallestChunkSize = 0x10;
    if (!_arenaState->_ranges7E4) {
        _arenaState->_ranges7E4 = (igArenaChunk**)D_00470B60->vfunc14(0x200, 4);
        if (!_arenaState->_ranges7E4) {
            IG_REPORT_ERROR(D_0046E978, D_0042D430);
        }
        _arenaState->_capacity7E8 = 0x200;
        _arenaState->_count7EC = 0;
        _arenaState->_value7F0 = 0;
        _arenaState->_start80C = (void*)-1;
        _arenaState->_end810 = NULL;
    }
}

extern "C" bool D_0046E97C;
extern "C" bool D_0046E980;
extern "C" char D_0042D460[];
extern "C" char D_0042D4C0[];
extern "C" int D_00470B48;
extern "C" unsigned int D_00470B50;
extern "C" unsigned int D_00470B58;
extern "C" void func_00170EE0(igArenaMemoryPool* pool);
void igArenaMemoryPool::vfunc16C() {
    if (_size == 0) {
        func_00177EE0(this);
    }
    if (_allocedBytes != 0) {
        if (_messageLevel >= 3) {
            IG_REPORT_WARNING(D_0046E97C, D_0042D460, _poolIndex, (int)_allocedBytes);
        }
        func_00170EE0(this);
    } else if (_nAllocs != _nFrees) {
        if (_messageLevel >= 3) {
            IG_REPORT_WARNING(D_0046E980, D_0042D4C0, _poolIndex, _nAllocs, _nFrees);
        }
        func_00170EE0(this);
    }
    D_00470B50 += _allocedBytes;
    D_00470B58 += _allocedBytesWithOverhead;
    if (_size == 0) {
        vfunc64();
    }
    if (_arenaState != NULL) {
        if (_arenaState->_ranges7E4 != NULL) {
            D_00470B60->vfunc20(_arenaState->_ranges7E4);
            _arenaState->_capacity7E8 = 0;
            _arenaState->_count7EC = 0;
            _arenaState->_value7F0 = 0;
        }
        D_00470B60->vfunc20(_arenaState);
        _arenaState = NULL;
    }
    _arenaState = NULL;
    D_00470B48--;
}

void igArenaMemoryPool::vfuncF4(void* block) {
    vfunc184(block, -1, _alignment);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc140__17igArenaMemoryPoolFPv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc13C__17igArenaMemoryPoolFPv);

extern "C" void func_0017DC50(igArenaMemoryPool* pool, int flags) {
    if ((flags & 1) != (pool->_poolOptionFlags & 1) && pool->vfunc7C()) {
        if (pool->_messageLevel > 0) {
            func_00159590(0, pool);
            IG_REPORT_WARNING(D_0046E984, D_0042D510);
        }
        return;
    }
    pool->_poolOptionFlags = flags;
}

igEventTracker* igArenaMemoryPool::vfunc14C() {
    return _eventTracker;
}

void igArenaMemoryPool::vfunc150(igEventTracker* tracker) {
    if (tracker && func_00160E30(tracker) == this) {
        return;
    }
    _eventTracker = tracker;
}

void igArenaMemoryPool::vfunc144(unsigned int a, int b, int c, const char* fileName) {
    func_0017C3A0(this);
    const char* text = D_0042D590;
    if (fileName) {
        igRef<igFile> file = igRef<igFile>(igFile::instantiateFromPool(func_00160E30(this)), igTakeOver);
        if (!file->vfunc5C(fileName, D_00429710)) {
            if (_messageLevel >= kWarningMessages) {
                IG_REPORT_WARNING(D_0046E988, D_0042D5D0, fileName);
            }
            func_0017C3E0(this);
            return;
        }
        file->vfunc74(text);
        file->vfunc60();
    } else {
        printf(text);
    }
    func_0017C3E0(this);
}

int igArenaMemoryPool::vfunc154() {
    return _poolIndex;
}

void igArenaMemoryPool::vfunc158(int arg) {
    _poolIndex = arg;
    if (_poolIndex >= 0x40) {
        _smallestChunkSize = 0x18;
    } else {
        _smallestChunkSize = 0x10;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc15C__17igArenaMemoryPoolFPvP12igMemoryPool);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc160__17igArenaMemoryPoolFP12igMemoryPool);

/* The pool index of a block from its chunk header (index bits times 2), -1 for none; an
   aligned block (0xAAAAAAAF marker) first steps back by the offset stored before it. */
int igArenaMemoryPool::vfunc164(void* block) {
    igArenaChunk* chunk;
    if (block == NULL) {
        return -1;
    }
    if (((unsigned int*)block)[-1] == 0xAAAAAAAF) {
        unsigned int offset = ((unsigned int*)block)[-2];
        if (offset < 0x100011) {
            block = (char*)block - offset;
        } else {
            return -1;
        }
    }
    chunk = (igArenaChunk*)((char*)block - 4);
    if (chunk->_isLarge == 1) {
        chunk = (igArenaChunk*)((char*)block - 12);
    }
    if (chunk == NULL) {
        return -1;
    }
    if (chunk->_isLarge == 0) {
        return chunk->_poolIndex << 1;
    }
    return (chunk->_poolIndex + (chunk->_poolIndexHigh << 5)) << 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc08__17igArenaMemoryPoolFi);

void igArenaMemoryPool::vfunc0C() {
    vfunc16C();
    igObject::vfunc0C();
}

void igArenaMemoryPool::vfunc30(bool reset) {
    igObject::vfunc30(reset);
    _poolOptionFlags = D_003F0428;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc184__17igArenaMemoryPoolFPvUiUs);

void* igArenaMemoryPool::vfunc188(void* address, int size) {
    void* result;
    if (_size != 0) {
        return (void*)-1;
    }
    result = D_00470B60->vfunc28(address, size);
    if (result != (void*)-1) {
        _systemAllocated += size;
        if (result < _arenaState->_start80C) {
            _arenaState->_start80C = result;
        }
        if (_arenaState->_end810 < (char*)result + size) {
            _arenaState->_end810 = (char*)result + size;
        }
    }
    return result;
}

igResult igArenaMemoryPool::vfunc18C(void* address, int size) {
    if (_size != 0) {
        return D_0042B278;
    }
    if (size < _systemAllocated) {
        _systemAllocated -= size;
    } else {
        _systemAllocated = 0;
    }
    return D_00470B60->vfunc2C(address, size);
}

void igArenaMemoryPool::vfunc190() {
    D_00470B60->vfunc30();
}

void igArenaMemoryPool::vfunc194() {
}

void* igArenaMemoryPool::vfunc198() {
    if (_rawMemory) {
        return _rawMemory;
    }
    return _arenaState->_start80C;
}

void* igArenaMemoryPool::vfunc19C() {
    if (_rawMemory) {
        return (char*)_rawMemory + _size;
    }
    return _arenaState->_end810;
}

/* The byte swaps are static: their callers keep the pointer in a1/a2 across the calls, which
   MWCC does only for a static callee defined earlier in the file (tools/cc.py exports them). */
static void func_0017F5E0(unsigned short* value) {
    unsigned short swapped;
    unsigned char* src = (unsigned char*)value;
    ((unsigned char*)&swapped)[0] = src[1];
    ((unsigned char*)&swapped)[1] = src[0];
    *value = swapped;
}

static void func_0017F610(unsigned int* value) {
    union {
        unsigned int word;
        unsigned char bytes[4];
    } swap;
    unsigned char* src = (unsigned char*)value;
    swap.bytes[0] = src[3];
    swap.bytes[1] = src[2];
    swap.bytes[2] = src[1];
    swap.bytes[3] = src[0];
    *value = swap.word;
}

/* ELF32 section header and symbol (the standard layouts, 40 and 16 bytes). */
struct igElfSectionHeader {
    unsigned int sh_name;
    unsigned int sh_type;
    unsigned int sh_flags;
    unsigned int sh_addr;
    unsigned int sh_offset;
    unsigned int sh_size;
    unsigned int sh_link;
    unsigned int sh_info;
    unsigned int sh_addralign;
    unsigned int sh_entsize;
};

struct igElfSymbol {
    unsigned int st_name;
    unsigned int st_value;
    unsigned int st_size;
    unsigned char st_info;
    unsigned char st_other;
    unsigned short st_shndx;
};

extern "C" void func_0017F650(igElfHeader* header) {
    func_0017F5E0(&header->e_type);
    func_0017F5E0(&header->e_machine);
    func_0017F610(&header->e_version);
    func_0017F610(&header->e_entry);
    func_0017F610(&header->e_phoff);
    func_0017F610(&header->e_shoff);
    func_0017F610(&header->e_flags);
    func_0017F5E0(&header->e_ehsize);
    func_0017F5E0(&header->e_phentsize);
    func_0017F5E0(&header->e_phnum);
    func_0017F5E0(&header->e_shentsize);
    func_0017F5E0(&header->e_shnum);
    func_0017F5E0(&header->e_shstrndx);
}

extern "C" void func_0017F6D0(igElfSectionHeader* s, int count) {
    while (count > 0) {
        func_0017F610(&s->sh_name);
        func_0017F610(&s->sh_type);
        func_0017F610(&s->sh_flags);
        func_0017F610(&s->sh_addr);
        func_0017F610(&s->sh_offset);
        func_0017F610(&s->sh_size);
        func_0017F610(&s->sh_link);
        func_0017F610(&s->sh_info);
        func_0017F610(&s->sh_addralign);
        func_0017F610(&s->sh_entsize);
        s++;
        count--;
    }
}

extern "C" void func_0017F750(igElfSymbol* s, int count) {
    while (count > 0) {
        func_0017F610(&s->st_name);
        func_0017F610(&s->st_value);
        func_0017F610(&s->st_size);
        func_0017F5E0(&s->st_shndx);
        s++;
        count--;
    }
}

void igElfFile::vfunc54() {
    igProgramFile::vfunc54();
    memset(&_header, 0, sizeof(_header));
    _sectionHeaderStringTableSize = 0;
    _sectionHeaderStringTable = NULL;
    _sectionHeaderCount = 0;
    _sectionHeaders = NULL;
    _symbolStringTableSize = 0;
    _symbolStringTable = NULL;
    _symbolCount = 0;
    _symbols = NULL;
}

extern "C" char D_0042DAE0[];
extern "C" char D_0042DB00[];
extern "C" char D_0042DB20[];
extern "C" char D_0046E798;
extern "C" unsigned char* func_0017FB50(igElfFile* file, int index);

/* Opens the file and reads the ELF header (byte-swapped when the file's byte order is not the
   platform's), the section headers and the section-name string table. */
igResult igElfFile::vfunc58(const char* fileName) {
    if (igProgramFile::vfunc58(fileName) == D_0042B278) {
        return D_0042B278;
    }
    if (_file->vfunc64(&_header, sizeof(igElfHeader), 1) != 1) {
        func_00164010(D_0042DAE0, _fileName._string);
        func_00164260();
        vfunc5C();
        return D_0042B278;
    }
    if (_header.e_ident[5] != (D_0046E798 == 0x12 ? 2 : 1)) {
        func_0017F650(&_header);
    }
    if (_header.e_ident[0] != 0x7F || _header.e_ident[1] != 'E' || _header.e_ident[2] != 'L' ||
        _header.e_ident[3] != 'F') {
        func_00164010(D_0042DB00, _fileName._string);
        func_00164260();
        vfunc5C();
        return D_0042B278;
    }
    if (_header.e_shoff == 0) {
        func_00164010(D_0042DB20, _fileName._string);
        func_00164260();
        vfunc5C();
        return D_0042B278;
    }
    if (vfunc60(_header.e_shoff, _header.e_shnum * _header.e_shentsize, (void**)&_sectionHeaders) ==
        D_0042B278) {
        return D_0042B278;
    }
    if (_header.e_ident[5] != (D_0046E798 == 0x12 ? 2 : 1)) {
        func_0017F6D0((igElfSectionHeader*)_sectionHeaders, _header.e_shnum);
    }
    _sectionHeaderCount = _header.e_shnum;
    int nameIndex = _header.e_shstrndx;
    if (nameIndex) {
        igElfSectionHeader* section = (igElfSectionHeader*)func_0017FB50(this, nameIndex);
        if (section && section->sh_type == 3) {
            _sectionHeaderStringTableSize = section->sh_size;
            if (vfunc60(section->sh_offset, section->sh_size, (void**)&_sectionHeaderStringTable) ==
                D_0042B278) {
                return D_0042B278;
            }
        }
    }
    return D_0042B270;
}

igResult igElfFile::vfunc5C() {
    if (_sectionHeaders) {
        func_00160D80(this, _sectionHeaders);
    }
    if (_sectionHeaderStringTable) {
        func_00160D80(this, _sectionHeaderStringTable);
    }
    if (_symbolStringTable) {
        func_00160D80(this, _symbolStringTable);
    }
    if (_symbols) {
        func_00160D80(this, _symbols);
    }
    return igProgramFile::vfunc5C();
}

extern "C" unsigned char* func_0017FB50(igElfFile* file, int index) {
    if (file->_sectionHeaders != NULL && index >= 0 && index <= file->_sectionHeaderCount) {
        return file->_sectionHeaders + index * file->_header.e_shentsize;
    }
    return NULL;
}

/* Index of the n-th section of the given type, -1 when there are fewer. */
extern "C" int func_0017FB90(igElfFile* file, unsigned int type, int n) {
    for (int i = 0; i < file->_sectionHeaderCount; i++) {
        igElfSectionHeader* header = (igElfSectionHeader*)func_0017FB50(file, i);
        if (header->sh_type == type) {
            if (n-- == 0) {
                return i;
            }
        }
    }
    return -1;
}

extern "C" unsigned char* func_0017FC20(igElfFile* file, int index) {
    unsigned char* symbol;
    if (file->_symbols != NULL && index >= 0 && index <= file->_symbolCount) {
        symbol = file->_symbols + index * 16;
    } else {
        symbol = NULL;
    }
    return symbol;
}

extern "C" char D_0042DB40[];
extern "C" char D_0042DB60[];
extern "C" int func_0017FB90(igElfFile* file, unsigned int type, int n);

/* Reads the symbol table and its string table (the string-table section next to it, after or
   before, whose size differs from the section-name table's), byte-swapped when needed. */
igResult igElfFile::vfunc64() {
    int index = func_0017FB90(this, 2, 0);
    if (index == -1) {
        func_00164010(D_0042DB40, _fileName._string);
        func_00164260();
        vfunc5C();
        return D_0042B278;
    }
    igElfSectionHeader* symbols = (igElfSectionHeader*)func_0017FB50(this, index);
    igElfSectionHeader* before = (igElfSectionHeader*)func_0017FB50(this, index - 1);
    igElfSectionHeader* after = (igElfSectionHeader*)func_0017FB50(this, index + 1);
    igElfSectionHeader* next = (igElfSectionHeader*)func_0017FB50(this, index + 2);
    if (after && after->sh_type == 3 && after->sh_size != _sectionHeaderStringTableSize) {
        _symbolStringTableSize = after->sh_size;
        if (vfunc60(after->sh_offset, after->sh_size, (void**)&_symbolStringTable) == D_0042B278) {
            return D_0042B278;
        }
    } else if (before && before->sh_type == 3 && before->sh_size != _sectionHeaderStringTableSize) {
        _symbolStringTableSize = before->sh_size;
        if (vfunc60(before->sh_offset, before->sh_size, (void**)&_symbolStringTable) == D_0042B278) {
            return D_0042B278;
        }
    } else if (next && next->sh_type == 3 && next->sh_size != _sectionHeaderStringTableSize) {
        _symbolStringTableSize = next->sh_size;
        if (vfunc60(next->sh_offset, next->sh_size, (void**)&_symbolStringTable) == D_0042B278) {
            return D_0042B278;
        }
    } else {
        func_00164010(D_0042DB60, _fileName._string);
        func_00164260();
        vfunc5C();
        return D_0042B278;
    }
    _symbolCount = symbols->sh_size / sizeof(igElfSymbol);
    if (vfunc60(symbols->sh_offset, symbols->sh_size, (void**)&_symbols) == D_0042B278) {
        return D_0042B278;
    }
    if (_header.e_ident[5] != (D_0046E798 == 0x12 ? 2 : 1)) {
        func_0017F750((igElfSymbol*)_symbols, _symbolCount);
    }
    return D_0042B270;
}

extern "C" char D_0042DB90[];

/* Fills a symbol table from the ELF symbols (with flag set, only local, global and weak
   functions): sizes it from the count and the address range, then adds each symbol. */
igResult igElfFile::vfunc68(igSymbolTable* table, int flag) {
    igElfSymbol* symbol;
    unsigned int low;
    unsigned int high;
    int i;
    int count;
    high = 0;
    low = 0xFFFFFFFF;
    count = 0;
    if (_symbolCount == 0) {
        if (vfunc64() == D_0042B278) {
            return D_0042B278;
        }
    }
    if (_symbolCount == 0) {
        func_00164010(D_0042DB90, _fileName._string);
        func_00164260();
        return D_0042B278;
    }
    if (!flag) {
        count = _symbolCount;
    }
    for (i = 0; i < _symbolCount; i++) {
        symbol = (igElfSymbol*)func_0017FC20(this, i);
        unsigned int value = symbol->st_value;
        if (value != 0 && value != 0xFFFFFFFF) {
            if (flag) {
                unsigned char info = symbol->st_info;
                if (!((info >> 4 == 1 || info >> 4 == 2 || info >> 4 == 0) && (info & 0xF) == 2)) {
                    continue;
                }
                count++;
            }
            if (value < low) {
                low = value;
            }
            if (value > high) {
                high = value;
            }
        }
    }
    high = (high & ~0x3FF) + 0x400;
    func_0016CE90(table, count);
    func_0016CEA0(table, count * 4);
    func_0016CEB0(table, low & ~0x3FF, high);
    func_0016CF30(table);
    for (i = 0; i < _symbolCount; i++) {
        symbol = (igElfSymbol*)func_0017FC20(this, i);
        if (flag) {
            unsigned char info = symbol->st_info;
            if (info >> 4 != 1 && info >> 4 != 2 && info >> 4 != 0) {
                continue;
            }
            if ((info & 0xF) != 2) {
                continue;
            }
        }
        char name[256];
        vfunc6C((const char*)(_symbolStringTable + symbol->st_name), name, 0xFF, 0);
        table->vfunc6C(name, symbol->st_value, symbol->st_size, NULL);
    }
    return D_0042B270;
}

/* Demangles a type name: each 'P' adds a '*' after the next qualified name, "Q<n>" joins n
   length-prefixed parts with "::", a part's template arguments after '<' demangled in turn. */
extern "C" void func_001801E0(const char* mangled, char* out, int size) {
    int pointers;
    const char* p;
    int n;
    int parts;
    int len;
    pointers = 0;
    p = mangled;
    while (*p) {
        char c = *p;
        if (c == 'P') {
            p++;
            pointers++;
        } else if (c == 'Q') {
            p++;
            parts = *p - '0';
            if (parts > 0 && parts < 10) {
                p++;
                while (parts--) {
                    len = 0;
                    while (*p >= '0' && *p <= '9') {
                        len = len * 10 + (*p++ - '0');
                    }
                    n = len;
                    if (len > size - 1) {
                        n = size - 1;
                    }
                    strncpy(out, p, n);
                    out[n] = 0;
                    char* open = strchr(out, '<');
                    if (open) {
                        char inner[256];
                        int pre = open - out;
                        memcpy(inner, open + 1, n + 1 - pre);
                        int skip = pre + 1;
                        if (skip > 0xFE) {
                            skip = 0xFE;
                        }
                        if (skip > size) {
                            skip = size;
                        }
                        out += skip;
                        size -= skip;
                        *out = 0;
                        func_001801E0(inner, out, size);
                        int length = strlen(out);
                        size -= length;
                        out += length;
                        if (size > 1) {
                            size--;
                            *out++ = '>';
                        }
                        if (size > 1) {
                            *out = 0;
                            size--;
                            out++;
                        }
                    } else {
                        p += len;
                        out += n;
                        size -= n;
                    }
                    if (parts && size > 2) {
                        size -= 2;
                        out[0] = ':';
                        out[1] = ':';
                        out += 2;
                    }
                }
            }
            while (pointers && size > 1) {
                size--;
                *out = '*';
                pointers--;
                out++;
                *out = 0;
            }
        } else {
            p++;
        }
    }
    *out = 0;
}

extern "C" const char D_0042DCC0[];
extern "C" const char D_0042DBA8[];
extern "C" const char D_0042DBB0[];

/* The operator codes the demangler knows ("__ct", "__dt", ...) and their names; a null code ends it. */
struct UnkElfOperatorName {
    const char* code;
    const char* name;
};
extern "C" UnkElfOperatorName D_003F0430[];

/* Demangles a CodeWarrior symbol name into buffer: the plain name before "__", the "Q<n>" qualified
   parts joined with "::" (template arguments through func_001801E0), constructor and destructor
   names from the class name, operator names from D_003F0430. */
igResult igElfFile::vfunc6C(const char* name, char* buffer, int bufferSize, int arg3) {
    const char* p;
    int length;
    char* start;
    int parts;
    p = strstr(*name ? name + 1 : name, D_0042DCC0);
    start = buffer;
    if (p) {
        length = p - name;
    } else {
        length = strlen(name);
        if (length > bufferSize - 1) {
            length = bufferSize - 1;
        }
        strncpy(buffer, name, length);
        buffer[length] = 0;
        return D_0042B270;
    }
    if (p[2] == 'Q') {
        parts = *(p += 3) - '0';
        if (parts > 0 && parts <= 9) {
            p++;
            while (parts--) {
                int n = 0;
                while (*p >= '0' && *p <= '9') {
                    n = n * 10 + (*p - '0');
                    p++;
                }
                int copy = n;
                if (n > bufferSize - 1) {
                    copy = bufferSize - 1;
                }
                strncpy(buffer, p, copy);
                buffer[copy] = 0;
                char* open = strchr(buffer, '<');
                if (open) {
                    char inner[256];
                    int at = open - buffer;
                    memcpy(inner, open + 1, copy + 1 - at);
                    int skip = at + 1;
                    if (skip > 0xFE) {
                        skip = 0xFE;
                    }
                    if (skip > bufferSize) {
                        skip = bufferSize;
                    }
                    buffer += skip;
                    bufferSize -= skip;
                    *buffer = 0;
                    func_001801E0(inner, buffer, bufferSize);
                    int used = strlen(buffer);
                    bufferSize -= used;
                    buffer += used;
                    if (bufferSize > 1) {
                        *buffer++ = '>';
                        bufferSize--;
                    }
                    if (bufferSize > 1) {
                        *buffer++ = 0;
                        bufferSize--;
                    }
                } else {
                    p += n;
                    buffer += copy;
                    bufferSize -= copy;
                }
                if (bufferSize > 2) {
                    buffer[0] = ':';
                    buffer[1] = ':';
                    bufferSize -= 2;
                    buffer += 2;
                }
            }
        }
    }
    *buffer = 0;
    p = buffer - 1;
    if (strncmp(name, D_0042DCC0, 2) == 0) {
        while (start < p && *p == ':') {
            p--;
        }
        const char* first = p;
        if (*p) {
            p++;
        }
        while (start < first && *first != ':') {
            first--;
        }
        if (*first == ':') {
            first++;
        }
        if (strncmp(name, D_0042DBA8, length) == 0) {
            length = p - first;
            if (length > bufferSize - 1) {
                length = bufferSize - 1;
            }
            strncpy(buffer, first, length);
            buffer[length] = 0;
            return D_0042B270;
        }
        if (strncmp(name, D_0042DBB0, length) == 0) {
            length = p - first;
            if (bufferSize > 0) {
                *buffer++ = '~';
                bufferSize--;
            }
            if (length > bufferSize - 1) {
                length = bufferSize - 1;
            }
            strncpy(buffer, first, length);
            buffer[length] = 0;
            return D_0042B270;
        }
        for (int i = 0; D_003F0430[i].code; i++) {
            if (strncmp(D_003F0430[i].code, name, length) == 0 && D_003F0430[i].name) {
                length = strlen(D_003F0430[i].name);
                if (length > bufferSize - 1) {
                    length = bufferSize - 1;
                }
                strncpy(buffer, D_003F0430[i].name, length);
                buffer[length] = 0;
                return D_0042B270;
            }
        }
    }
    if (length > bufferSize - 1) {
        length = bufferSize - 1;
    }
    strncpy(buffer, name, length);
    buffer[length] = 0;
    return D_0042B270;
}

struct igElfName {
    int value;
    const char* name;
};
extern "C" const char* func_001808C0(int value, igElfName* names) {
    for (; names->name; names++) {
        if (names->value == value) {
            return names->name;
        }
    }
    return D_00427ED0;
}

extern "C" char D_0042DDC0[];
extern "C" char D_0042DDC8[];

/* Writes the names of the set bits of flags (looked up in names) into buffer, separated by
   D_0042DDC0 after the first; returns buffer. */
extern "C" char* func_00180900(int flags, igElfName* names, char* buffer) {
    int i;
    *buffer = 0;
    for (i = 0; i < 32; i++) {
        int bit = flags & (1 << i);
        if (bit) {
            const char* name = func_001808C0(bit, names);
            if (*name) {
                const char* separator = *buffer ? D_00427ED0 : D_0042DDC0;
                sprintf(buffer + strlen(buffer), D_0042DDC8, separator, name);
            }
        }
    }
    return buffer;
}

extern "C" char D_0042DDD0[];
extern "C" char D_0042DDF0[];
extern "C" char D_0042DE10[];
extern "C" char D_0042DE30[];
extern "C" char D_0042DE50[];
extern "C" char D_0042DE70[];
extern "C" char D_0042DE90[];
extern "C" char D_0042DEB0[];
extern "C" char D_0042DED0[];
extern "C" char D_0042DEF0[];
extern "C" char D_0042DF10[];
extern "C" char D_0042DF30[];
extern "C" char D_0042DF50[];
extern "C" char D_0042DF70[];
extern "C" char D_0042DF90[];
extern "C" char D_0042DFB0[];
extern "C" char D_0042DFD0[];
extern "C" char D_0042DFF0[];
extern "C" char D_0042E010[];
extern "C" char D_0042E030[];
extern "C" char D_0042E050[];
extern "C" char D_0042E070[];
extern "C" char D_0042E090[];
extern "C" igElfName D_003F04A0[];
extern "C" igElfName D_003F04C0[];
extern "C" igElfName D_003F04E0[];
extern "C" igElfName D_003F0520[];

/* Prints the ELF file header, one line per field: the identification bytes, the class, data
   encoding, type and machine by name (func_001808C0 over the name tables), then the remaining
   fields as numbers. */
void igElfFile::vfunc70() {
    func_00164010(D_0042DDD0);
    func_00164260();
    func_00164010(D_0042DDF0);
    func_00164260();
    func_00164010(D_0042DE10, _header.e_ident[0]);
    func_00164260();
    func_00164010(D_0042DE30, _header.e_ident[1]);
    func_00164260();
    func_00164010(D_0042DE50, _header.e_ident[2]);
    func_00164260();
    func_00164010(D_0042DE70, _header.e_ident[3]);
    func_00164260();
    func_00164010(D_0042DE90, func_001808C0(_header.e_ident[4], D_003F04A0));
    func_00164260();
    func_00164010(D_0042DEB0, func_001808C0(_header.e_ident[5], D_003F04C0));
    func_00164260();
    func_00164010(D_0042DED0, _header.e_ident[6]);
    func_00164260();
    func_00164010(D_0042DEF0);
    func_00164260();
    func_00164010(D_0042DF10, func_001808C0(_header.e_type, D_003F04E0));
    func_00164260();
    func_00164010(D_0042DF30, func_001808C0(_header.e_machine, D_003F0520));
    func_00164260();
    func_00164010(D_0042DF50, _header.e_version);
    func_00164260();
    func_00164010(D_0042DF70, _header.e_entry);
    func_00164260();
    func_00164010(D_0042DF90, _header.e_phoff);
    func_00164260();
    func_00164010(D_0042DFB0, _header.e_shoff);
    func_00164260();
    func_00164010(D_0042DFD0, _header.e_flags);
    func_00164260();
    func_00164010(D_0042DFF0, _header.e_ehsize);
    func_00164260();
    func_00164010(D_0042E010, _header.e_phentsize);
    func_00164260();
    func_00164010(D_0042E030, _header.e_phnum);
    func_00164260();
    func_00164010(D_0042E050, _header.e_shentsize);
    func_00164260();
    func_00164010(D_0042E070, _header.e_shnum);
    func_00164260();
    func_00164010(D_0042E090, _header.e_shstrndx);
    func_00164260();
    func_00164010(D_00429A10);
    func_00164260();
}

void igElfFile::vfunc74() {
    func_00164010(D_0042E0B0, _sectionHeaderCount, _sectionHeaderCount);
    func_00164260();
    for (int i = 0; i < _sectionHeaderCount; i++) {
        func_00180CF0(this, i, func_0017FB50(this, i));
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00180CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc78__9igElfFileFv);

extern "C" igElfName D_003F0630[];
extern "C" igElfName D_003F0660[];
extern "C" char D_0042E4E0[];
extern "C" char D_0042E500[];
extern "C" char D_0042E530[];
extern "C" char D_0042E560[];
extern "C" char D_0042E590[];
extern "C" char D_0042E5C0[];
extern "C" char D_0042E5F0[];
extern "C" char D_0042E620[];
extern "C" char D_0042E650[];
/* Prints symbol index of the file: name, value, size, info (binding and type), other and section. */
extern "C" void func_00180EF0(igElfFile* file, int index, igElfSymbol* symbol) {
    unsigned char* section = func_0017FB50(file, symbol->st_shndx);
    const char* sectionName;
    if (section) {
        sectionName = (char*)file->_sectionHeaderStringTable + *(int*)section;
    } else {
        sectionName = D_00427ED0;
    }
    func_00164010(D_0042E4E0, index);
    func_00164260();
    func_00164010(D_0042E500, symbol->st_name, file->_symbolStringTable + symbol->st_name);
    func_00164260();
    func_00164010(D_0042E530, symbol->st_value);
    func_00164260();
    func_00164010(D_0042E560, symbol->st_size);
    func_00164260();
    func_00164010(D_0042E590, symbol->st_info);
    func_00164260();
    func_00164010(D_0042E5C0, func_001808C0(symbol->st_info >> 4, D_003F0630));
    func_00164260();
    func_00164010(D_0042E5F0, func_001808C0(symbol->st_info & 0xF, D_003F0660));
    func_00164260();
    func_00164010(D_0042E620, symbol->st_other);
    func_00164260();
    func_00164010(D_0042E650, symbol->st_shndx, sectionName);
    func_00164260();
    func_00164010(D_00429A10);
    func_00164260();
}

#ifdef NON_MATCHING
/* Registers: the original copies the base result out of its temporary into a saved register at
   once, and swaps s1/s2 between the string and the level (hard-functions.md). */
igResult igMallocMemoryPool::vfuncAC(igMemoryPoolInfo* info) {
    igResult result = igMemoryPool::vfuncAC(info);
    const char* messages = info->_releaseMessages._string;
    if (messages) {
        MessageLevel level = _messageLevel;
        if (strstr(messages, "NoMessages")) {
            level = kNoMessages;
        } else if (strstr(messages, "ErrorMessages")) {
            level = kErrorMessages;
        } else if (strstr(messages, "WarningMessages")) {
            level = kWarningMessages;
        } else if (strstr(messages, "Notifications")) {
            level = kNotifications;
        }
        _messageLevel = level;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncAC__18igMallocMemoryPoolFP16igMemoryPoolInfo);
#endif

void igMallocMemoryPool::vfunc70() {
    _allocedBytes = 0;
    _allocedBytesWithOverhead = 0;
    _allocedBytesHigh = 0;
    _allocedBytesHighWithOverhead = 0;
    _nAllocs = 0;
    _nFrees = 0;
    _netAllocsHigh = 0;
    _size = 0;
    _isActive = true;
}

/* Enables or disables the allocation lock, as igAliasMemoryPool::vfunc80; the disable path
   clears the reference a second time after the lock's calls (its load, release and store are in
   the game's code; ruling codekept1). */
igResult igMallocMemoryPool::vfunc80(bool enable) {
    if (enable == false) {
        igRef<igSemaphore> lock = _allocationLock;
        _allocationLock = NULL;
        if (lock) {
            lock->vfunc7C(true);
            lock->vfunc58();
        }
        _allocationLock = NULL; /* the game clears the reference a second time */
    } else if (enable == true) { /* the game tests the masked flag a second time */
        if (_allocationLock) {
            return D_0042B270;
        }
        igRef<igSemaphore> lock(igSemaphore::instantiateFromPool(func_00160E30(this)), igTakeOver);
        lock->vfunc54();
        _allocationLock = lock;
    }
    return D_0042B270;
}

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

extern "C" void func_001814F0(igMallocMemoryPool* pool) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc7C(true);
    }
}

extern "C" void func_00181530(igMallocMemoryPool* pool) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc7C(true);
    }
}

extern "C" void func_00181570(igMallocMemoryPool* pool) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc74();
    }
}

extern "C" void* func_001815A0(igMallocMemoryPool* pool, void* result) {
    if (pool->_allocationLock) {
        pool->_allocationLock->vfunc74();
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncC4__18igMallocMemoryPoolFUi);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", alloc__18igMallocMemoryPoolFUiUs);

void* igMallocMemoryPool::vfuncCC(unsigned int count, unsigned int size) {
    void* block = vfuncC4(count * size);
    if (block != NULL) {
        memset(block, 0, count * size);
    }
    return block;
}

void* igMallocMemoryPool::vfuncD0(unsigned int count, unsigned int size, unsigned short alignment) {
    void* block = alloc(count * size, alignment);
    if (block != NULL) {
        memset(block, 0, count * size);
    }
    return block;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncD4__18igMallocMemoryPoolFPvUi);

void* igMallocMemoryPool::vfuncD8(void* block, unsigned int size, unsigned short alignment) {
    func_001814F0(this);
    func_00181570(this);
    void* newBlock = alloc(size, alignment);
    func_00181530(this);
    if (block == NULL || newBlock == NULL) {
        return func_001815A0(this, newBlock);
    }
    unsigned int copySize = func_0014F670(block);
    if (size < copySize) {
        copySize = size;
    }
    memcpy(newBlock, block, copySize);
    func_00181570(this);
    vfuncF4(block);
    return newBlock;
}

#ifdef NON_MATCHING
/* The record in front of each block of a vfuncE4 group: the offset back to the first record and,
   in the first one only, the block count. */
struct UnkMallocGroupRecord {
    unsigned short _offset;
    unsigned short _count;
};

igResult igMallocMemoryPool::vfuncE4(unsigned short count, unsigned int* sizes, void** blocks) {
    unsigned int i;
    char* raw;
    unsigned int total;
    func_001814F0(this);
    total = 0;
    if (_alignment > 8) {
        unsigned short* alignments = (unsigned short*)vfuncC4(count * 2);
        for (unsigned int j = 0; j < count; j++) {
            alignments[j] = _alignment;
        }
        func_00181570(this);
        igResult result = vfuncE8(count, sizes, blocks, alignments);
        vfuncF4(alignments);
        return result;
    }
    for (i = 0; i < count; i++) {
        unsigned int size = sizes[i];
        bool fits = ((unsigned int)_poolIndex >> 1) < 0x20;
        unsigned int extra;
        if (size >= 0x80000 || !fits) {
            extra = 12;
        } else {
            extra = 4;
        }
        unsigned int n = (size + extra + 3) & ~3;
        if (n < 4) {
            n = 4;
        }
        total += n + 12;
    }
    raw = NULL;
    if (_allocedBytes + total <= _maxSize) {
        raw = (char*)D_00470B60->vfunc10(total);
        if (raw != NULL) {
            _nAllocs += count;
            _allocedBytes += total;
            _allocedBytesWithOverhead += total + D_00470B60->vfunc4C(raw);
            if (_allocedBytesHigh < _allocedBytes) {
                _allocedBytesHigh = _allocedBytes;
            }
            if (_allocedBytesHighWithOverhead < _allocedBytesWithOverhead) {
                _allocedBytesHighWithOverhead = _allocedBytesWithOverhead;
            }
            if (_netAllocsHigh < _nAllocs - _nFrees) {
                _netAllocsHigh = _nAllocs - _nFrees;
            }
            *(unsigned int*)raw = total;
            UnkMallocGroupRecord* first = (UnkMallocGroupRecord*)(raw + 4);
            first->_offset = 0;
            first->_count = count;
            unsigned int size = sizes[0];
            igMallocBlockHeader* header = (igMallocBlockHeader*)(raw + 12);
            header->init(size, vfunc154() >> 1, 0);
            blocks[0] = header->block();
            char* p = (char*)header + header->span();
            for (i = 1; i < count; i++) {
                UnkMallocGroupRecord* record = (UnkMallocGroupRecord*)p;
                record->_offset = p - (char*)first;
                record->_count = 0;
                size = sizes[i];
                p += 8;
                header = (igMallocBlockHeader*)p;
                header->init(size, vfunc154() >> 1, 0);
                blocks[i] = header->block();
                p += header->span();
            }
        }
    }
    if (raw == NULL) {
        for (i = 0; i < count; i++) {
            blocks[i] = NULL;
        }
        func_00181570(this);
        return D_0042B278;
    }
    func_00181570(this);
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncE4__18igMallocMemoryPoolFUsPUiPPv);
#endif

igResult igMallocMemoryPool::vfuncE8(unsigned short count, unsigned int* sizes, void** blocks,
                                     unsigned short* alignments) {
    return D_0042B278;
}

void igMallocMemoryPool::vfuncEC(unsigned int count, void** blocks) {
    func_001814F0(this);
    void* block = blocks[0];
    igMallocBlockHeader* header = (igMallocBlockHeader*)((char*)block - 4);
    if (header->_isLarge == 1) {
        header = (igMallocBlockHeader*)((char*)block - 12);
    }
    char* record = (char*)header - 8;
    if (header->_recordShifted) {
        record = (char*)header - 10;
    }
    unsigned int* raw = (unsigned int*)(record - 4);
    _allocedBytes -= *raw;
    _allocedBytesWithOverhead -= *raw + D_00470B60->vfunc4C(record);
    _nFrees += *(unsigned short*)(record + 2);
    D_00470B60->vfunc20(raw);
    func_00181570(this);
}

/* Resets the pool: a fresh count word and the statistics and options at their defaults. */
void igMallocMemoryPool::vfunc168() {
    _refCount = 0;
    _countBits._count = 1;
    _countBytes._poolIndex = 0;
    _allocedBytes = 0;
    _allocedBytesWithOverhead = 0;
    _allocedBytesHigh = 0;
    _allocedBytesHighWithOverhead = 0;
    _elementSize = 0;
    _nAllocs = 0;
    _nFrees = 0;
    _netAllocsHigh = 0;
    _maxSize = (unsigned long)-1;
    _size = 0;
    _alignment = 1;
    _eventTracker = NULL;
    _isActive = false;
    D_0046E9C4++;
    _allocationLock = NULL;
    _messageLevel = kErrorMessages;
}

extern "C" void func_00183590(igMallocMemoryPool* pool, void* block);
extern "C" void func_00183430(igMallocMemoryPool* pool, void* block);
/* Frees a block: blocks of another pool (when the pools are ready) are left alone; the two
   flagged kinds go to func_00183590 and func_00183430; the rest updates the statistics and goes
   back to the system. */
void igMallocMemoryPool::vfuncF4(void* block) {
    if (!block) {
        return;
    }
    func_001814F0(this);
    igMallocBlockHeader* header = (igMallocBlockHeader*)((char*)block - 4);
    if (header->_isLarge == 1) {
        header = (igMallocBlockHeader*)((char*)block - 12);
    }
    if (!header) {
        func_00181570(this);
        return;
    }
    if (D_00470908->_poolsReady) {
        if (func_00152790(header->_isLarge == 0 ? header->_poolIndex << 1
                                                : (header->_poolIndex + (header->_poolIndexHigh << 5)) << 1) != this) {
            return;
        }
    }
    if (header->_bit29) {
        func_00181570(this);
        func_00183590(this, block);
        return;
    }
    if (header->_recordShifted) {
        func_00181570(this);
        func_00183430(this, block);
        return;
    }
    unsigned int size;
    if (header->_isLarge == 0) {
        size = header->_size;
    } else {
        size = header->_size + (header->_sizeHigh << 19);
    }
    _allocedBytes -= size;
    unsigned int bytes = header->_size;
    if (header->_isLarge == 1) {
        bytes += header->_sizeHigh << 19;
    }
    bytes = (bytes + 3) & ~3;
    _allocedBytesWithOverhead -= bytes + (header->_padWords + 1) * 4 + D_00470B60->vfunc4C(header);
    _allocedBytesWithOverhead -= 4;
    D_00470B60->vfunc20((char*)header - 4);
    _nFrees++;
    func_00181570(this);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00183590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc140__18igMallocMemoryPoolFPv);

unsigned int igMallocMemoryPool::vfunc13C(void* block) {
    igMallocBlockHeader* header = (igMallocBlockHeader*)((char*)block - 4);
    if (header->_isLarge == 1) {
        header = (igMallocBlockHeader*)((char*)block - 12);
    }
    if (header == NULL) {
        return 0;
    }
    if (header->_isLarge == 0) {
        return header->_size;
    }
    return header->_size + (header->_sizeHigh << 19);
}

void igMallocMemoryPool::vfunc148(const char* title) {
    char buffer[64];
    if (title && *title) {
        func_00164010(D_004294F0, title);
        func_00164260();
    }
    int netAllocsHigh = _netAllocsHigh;
    int nFrees = _nFrees;
    int nAllocs = _nAllocs;
    func_00164010(D_0042E820, (int)vfuncB4(), (int)vfuncB8(), (int)vfunc170(), (int)vfunc174(),
                  (long)nAllocs, (long)nFrees, (long)(nAllocs - nFrees), (long)netAllocsHigh, (int)vfuncA0(),
                  func_001713F0(buffer, sizeof(buffer), _messageLevel, func_00131A60()));
    func_00164260();
}

igEventTracker* igMallocMemoryPool::vfunc14C() {
    return _eventTracker;
}

void igMallocMemoryPool::vfunc150(igEventTracker* tracker) {
    if (tracker && func_00160E30(tracker) == this) {
        return;
    }
    _eventTracker = tracker;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc144__18igMallocMemoryPoolFUiiiPCc);

int igMallocMemoryPool::vfunc154() {
    return _poolIndex;
}

void igMallocMemoryPool::vfunc158(int arg) {
    _poolIndex = arg;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc15C__18igMallocMemoryPoolFPvP12igMemoryPool);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc160__18igMallocMemoryPoolFP12igMemoryPool);

/* The pool index of a block from its header (index bits times 2), -1 for none. */
int igMallocMemoryPool::vfunc164(void* block) {
    if (block == NULL) {
        return -1;
    }
    igMallocBlockHeader* header = (igMallocBlockHeader*)((char*)block - 4);
    if (header->_isLarge == 1) {
        header = (igMallocBlockHeader*)((char*)block - 12);
    }
    if (header == NULL) {
        return -1;
    }
    if (header->_isLarge == 0) {
        return header->_poolIndex << 1;
    }
    return (header->_poolIndex + (header->_poolIndexHigh << 5)) << 1;
}

void igProgramFile::vfunc54() {
    _fileName = (const char*)NULL;
    _file = NULL;
}

extern "C" char D_0042EA70[];

/* Opens fileName: closes what was open, keeps the name, opens a new file from this object's pool
   for binary reading; on failure reports it and fails. */
igResult igProgramFile::vfunc58(const char* fileName) {
    vfunc54();
    _fileName = fileName;
    _file.instantiate(func_00160E30(this));
    func_00145E90(_file, _fileName._string);
    if (_file->vfunc54(igFile::kReadBinary) == D_0042B278) {
        func_00164010(D_0042EA70, _fileName._string);
        func_00164260();
        return D_0042B278;
    }
    return D_0042B270;
}

igResult igProgramFile::vfunc5C() {
    _file->vfunc58();
    vfunc54();
    return D_0042B270;
}

extern "C" char D_0042EA90[];
extern "C" char D_0042EAC0[];
extern "C" char D_0042DAE0[];

/* Reads size bytes at offset of the file into *buffer (allocated when NULL, cleared first); on a
   failed seek, allocation or read, reports it, closes the file and fails. */
igResult igProgramFile::vfunc60(int offset, int size, void** buffer) {
    if (_file->vfunc90(offset, 0) == -1) {
        func_00164010(D_0042EA90, offset, _fileName._string);
        func_00164260();
        vfunc5C();
        return D_0042B278;
    }
    if (!*buffer) {
        *buffer = func_00160BA0(this, size);
        if (!*buffer) {
            func_00164010(D_0042EAC0, size, _fileName._string);
            func_00164260();
            vfunc5C();
            return D_0042B278;
        }
    }
    memset(*buffer, 0, size);
    if (_file->vfunc64(*buffer, size, 1) != 1) {
        func_00164010(D_0042DAE0, _fileName._string);
        func_00164260();
        vfunc5C();
        return D_0042B278;
    }
    return D_0042B270;
}

igResult igProgramFile::vfunc64() {
    return D_0042B278;
}

igResult igProgramFile::vfunc68(igSymbolTable* table, int flag) {
    return D_0042B278;
}

igResult igProgramFile::vfunc6C(const char* name, char* buffer, int bufferSize, int arg3) {
    return D_0042B278;
}

void igProgramFile::vfunc70() {
}

void igProgramFile::vfunc74() {
}

void igProgramFile::vfunc78() {
}

igResult igStackMemoryPool::vfuncAC(igMemoryPoolInfo* info) {
    igResult result(igMemoryPool::vfuncAC(info));
    return result;
}

void igStackMemoryPool::vfunc70() {
    if (_rawMemory) {
        _stackPtr = (unsigned int)_rawMemory;
        _nextInt = _stackPtr + _totalSize - 4;
        _nextInt -= _nextInt & 3;
        _isActive = true;
    }
}

void igStackMemoryPool::vfunc74() {
    _stackPtr = (unsigned int)_rawMemory;
    _nextInt = _stackPtr + _totalSize - 4;
    _nextInt -= _nextInt & 3;
}

void igStackMemoryPool::vfunc78() {
    vfunc74();
    _isActive = false;
}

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

igResult igStackMemoryPool::init(void* block, unsigned long size, bool arg) {
    if (!_isActive) {
        _rawMemory = block;
        _totalSize = size;
        _isAlchemyMemory = arg;
        return D_0042B270;
    }
    return D_0042B278;
}

void* igStackMemoryPool::vfunc60() {
    return _rawMemory;
}

unsigned long igStackMemoryPool::vfuncA0() {
    return _totalSize;
}

unsigned long igStackMemoryPool::vfuncB0() {
    long remaining = (long)_nextInt - (long)_stackPtr;
    if (remaining > 0) {
        return remaining;
    }
    return 0;
}

unsigned long igStackMemoryPool::vfuncB4() {
    unsigned long total = 0;
    if (!_isActive) {
        return total;
    }
    unsigned int ptr;
    unsigned int* entry = (unsigned int*)_nextInt + 1;
    ptr = _stackPtr;
    while (ptr != (unsigned int)_rawMemory) {
        unsigned int size = *entry++ & 0x7FFFFFFF;
        total += size;
        ptr -= size;
    }
    return total;
}

unsigned long igStackMemoryPool::vfuncB8() {
    return _totalSize - vfuncBC();
}

unsigned long igStackMemoryPool::vfuncBC() {
    long remaining = (long)_nextInt - (long)_stackPtr;
    if (remaining > 0) {
        return remaining;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncC0__17igStackMemoryPoolFv);

void* igStackMemoryPool::vfuncC4(unsigned int size) {
    if (size == 0) {
        return NULL;
    }
    unsigned int alignment = _alignment;
    unsigned int mask = alignment - 1;
    unsigned int stackPtr = _stackPtr;
    unsigned int nextInt = _nextInt;
    unsigned int padding = (alignment - (stackPtr & mask)) & mask;
    size += padding;
    if ((int)(nextInt - stackPtr) < (int)size) {
        return NULL;
    }
    _stackPtr = stackPtr + size;
    *(unsigned int*)_nextInt = size;
    _nextInt -= 4;
    return (void*)(stackPtr + padding);
}

void* igStackMemoryPool::alloc(unsigned int size, unsigned short align) {
    if (size == 0) {
        size = 1;
    }
    unsigned short poolAlignment = _alignment;
    if (size == 0) {
        return NULL;
    }
    align = align > poolAlignment ? align : poolAlignment;
    unsigned int mask;
    unsigned int alignment = align;
    mask = alignment - 1;
    unsigned int nextInt = _nextInt;
    unsigned int stackPtr = _stackPtr;
    unsigned int padding = (alignment - (stackPtr & mask)) & mask;
    size += padding;
    if ((int)(nextInt - stackPtr) < (int)size) {
        return NULL;
    }
    _stackPtr = stackPtr + size;
    *(unsigned int*)_nextInt = size;
    _nextInt -= 4;
    return (void*)(stackPtr + padding);
}

void* igStackMemoryPool::vfuncCC(unsigned int count, unsigned int size) {
    unsigned int total = count * size;
    if (total == 0) {
        total = 1;
    }
    if (total == 0) {
        return NULL;
    }
    unsigned int alignment = _alignment;
    unsigned int mask = alignment - 1;
    unsigned int stackPtr = _stackPtr;
    unsigned int nextInt = _nextInt;
    unsigned int padding = (alignment - (stackPtr & mask)) & mask;
    unsigned int padded = total + padding;
    if ((int)(nextInt - stackPtr) < (int)padded) {
        return NULL;
    }
    void* block = (void*)(stackPtr + padding);
    _stackPtr = stackPtr + padded;
    *(unsigned int*)_nextInt = padded;
    _nextInt -= 4;
    memset(block, 0, total);
    return block;
}

void* igStackMemoryPool::vfuncD0(unsigned int count, unsigned int size, unsigned short align) {
    unsigned int total = count * size;
    if (total == 0) {
        total = 1;
    }
    unsigned short poolAlignment = _alignment;
    if (total == 0) {
        return NULL;
    }
    unsigned int padding;
    unsigned int mask;
    unsigned int alignment = align > poolAlignment ? align : poolAlignment;
    mask = alignment - 1;
    unsigned int nextInt = _nextInt;
    unsigned int stackPtr = _stackPtr;
    padding = (alignment - (stackPtr & mask)) & mask;
    unsigned int padded = total + padding;
    if ((int)(nextInt - stackPtr) < (int)padded) {
        return NULL;
    }
    void* block = (void*)(stackPtr + padding);
    _stackPtr = stackPtr + padded;
    *(unsigned int*)_nextInt = padded;
    _nextInt -= 4;
    memset(block, 0, total);
    return block;
}

void* igStackMemoryPool::vfuncD4(void* block, unsigned int size) {
    void* newBlock = size != 0 ? vfuncC4(size) : NULL;
    if (block != NULL) {
        if (newBlock != NULL) {
            unsigned int oldSize = vfunc13C(block);
            unsigned int copySize = oldSize < size ? oldSize : size;
            if (newBlock != NULL) {
                memcpy(newBlock, block, copySize);
            }
        }
        vfuncF4(block);
    }
    return newBlock;
}

void* igStackMemoryPool::vfuncD8(void* block, unsigned int size, unsigned short alignment) {
    void* newBlock = size != 0 ? alloc(size, alignment) : NULL;
    if (block != NULL) {
        if (newBlock != NULL) {
            unsigned int oldSize = vfunc13C(block);
            unsigned int copySize = oldSize < size ? oldSize : size;
            if (newBlock != NULL) {
                memcpy(newBlock, block, copySize);
            }
        }
        vfuncF4(block);
    }
    return newBlock;
}

#ifdef NON_MATCHING
igResult igStackMemoryPool::vfuncE4(unsigned short count, unsigned int* sizes, void** blocks) {
    unsigned int total = 0;
    unsigned int i;
    for (i = 0; i < count; i++) {
        total += sizes[i];
    }
    unsigned int mask = _alignment - 1;
    total += (mask + 4) * count;
    unsigned int nextInt = _nextInt;
    unsigned int stackPtr = _stackPtr;
    if (total <= nextInt - stackPtr + 4) {
        for (i = 0; i < count; i++) {
            unsigned int padding = mask & (_alignment - (_stackPtr & mask));
            unsigned int size = padding + sizes[i];
            blocks[i] = (void*)(_stackPtr + padding);
            _stackPtr += size;
            *(unsigned int*)nextInt = size;
            nextInt -= 4;
        }
        _nextInt = nextInt;
        return D_0042B270;
    }
    if (total - mask * count <= nextInt - stackPtr + 4) {
        for (i = 0; i < count; i++) {
            unsigned int padding = mask & (_alignment - (_stackPtr & mask));
            unsigned int size = padding + sizes[i];
            if (nextInt - stackPtr < size) {
                break;
            }
            blocks[i] = (void*)(_stackPtr + padding);
            stackPtr += size;
            *(unsigned int*)nextInt = size;
            nextInt -= 4;
        }
        if (i == count) {
            _stackPtr = stackPtr;
            _nextInt = nextInt;
            return D_0042B270;
        }
    }
    for (i = 0; i < count; i++) {
        blocks[i] = NULL;
    }
    return D_0042B278;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncE4__17igStackMemoryPoolFUsPUiPPv);
#endif

#ifdef NON_MATCHING
igResult igStackMemoryPool::vfuncE8(unsigned short count, unsigned int* sizes, void** blocks, unsigned short* alignments) {
    unsigned int total = 0;
    unsigned int padSum = 0;
    unsigned int i;
    for (i = 0; i < count; i++) {
        total += sizes[i];
        padSum += (unsigned short)(_alignment < alignments[i] ? alignments[i] : _alignment);
    }
    padSum -= count;
    total += padSum + count * 4;
    unsigned int nextInt;
    unsigned int stackPtr;
    stackPtr = _stackPtr;
    nextInt = _nextInt;
    if (total <= nextInt + 4 - stackPtr) {
        for (i = 0; i < count; i++) {
            unsigned short align = _alignment < alignments[i] ? alignments[i] : _alignment;
            unsigned int padding = (align - 1) & (align - (_stackPtr & (align - 1)));
            unsigned int size = padding + sizes[i];
            blocks[i] = (void*)(_stackPtr + padding);
            _stackPtr += size;
            *(unsigned int*)nextInt = size;
            nextInt -= 4;
        }
        _nextInt = nextInt;
        return D_0042B270;
    }
    if (total - padSum <= nextInt + 4 - stackPtr) {
        for (i = 0; i < count; i++) {
            unsigned short align = _alignment < alignments[i] ? alignments[i] : _alignment;
            unsigned int padding = (align - 1) & (align - (_stackPtr & (align - 1)));
            unsigned int size = padding + sizes[i];
            if (nextInt - stackPtr < size) {
                break;
            }
            blocks[i] = (void*)(_stackPtr + padding);
            stackPtr += size;
            *(unsigned int*)nextInt = size;
            nextInt -= 4;
        }
        if (i == count) {
            _stackPtr = stackPtr;
            _nextInt = nextInt;
            return D_0042B270;
        }
    }
    for (i = 0; i < count; i++) {
        blocks[i] = NULL;
    }
    return D_0042B278;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncE8__17igStackMemoryPoolFUsPUiPPvPUs);
#endif

unsigned int igStackMemoryPool::vfunc13C(void* block) {
    if (!vfunc140(block)) {
        return 0;
    }
    unsigned int* header = (unsigned int*)_nextInt + 1;
    unsigned int start;
    unsigned int size;
    size = *header & 0x7FFFFFFF;
    start = _stackPtr - size;
    while (start > (unsigned int)block) {
        header++;
        size = *header & 0x7FFFFFFF;
        start -= size;
    }
    return size - ((unsigned int)block - start);
}

bool igStackMemoryPool::vfunc140(void* block) {
    return block >= _rawMemory && (unsigned long)block < (unsigned long)_rawMemory + _totalSize;
}

void igStackMemoryPool::vfuncEC(unsigned int count, void** blocks) {
    unsigned int* header = (unsigned int*)_nextInt + 1;
    unsigned int last = (unsigned int)blocks[count - 1];
    unsigned int start = _stackPtr - *header;
    if (start <= last) {
        _stackPtr = start;
        for (unsigned int i = 0; i < count - 1; i++) {
            header++;
            _stackPtr -= *header & 0x7FFFFFFF;
        }
        while (_stackPtr != (unsigned int)_rawMemory && (*header & 0x80000000)) {
            _stackPtr -= *header & 0x7FFFFFFF;
            header++;
        }
        _nextInt = (unsigned int)(header - 1);
    } else {
        header++;
        start -= *header & 0x7FFFFFFF;
        while (start > last) {
            header++;
            start -= *header & 0x7FFFFFFF;
        }
        for (unsigned int i = 0; i < count; i++) {
            *header |= 0x80000000;
            header++;
        }
    }
}

void igStackMemoryPool::vfuncF4(void* block) {
    if (block != NULL && vfunc140(block)) {
        unsigned int* header = (unsigned int*)_nextInt + 1;
        unsigned int start = _stackPtr - *header;
        if (start <= (unsigned int)block) {
            _stackPtr -= *header & 0x7FFFFFFF;
            header++;
            while (_stackPtr != (unsigned int)_rawMemory && (*header & 0x80000000)) {
                _stackPtr -= *header & 0x7FFFFFFF;
                header++;
            }
            _nextInt = (unsigned int)(header - 1);
        } else {
            header++;
            start -= *header & 0x7FFFFFFF;
            while (start > (unsigned int)block) {
                header++;
                start -= *header & 0x7FFFFFFF;
            }
            *header |= 0x80000000;
        }
    }
}

igEventTracker* igStackMemoryPool::vfunc14C() {
    return _eventTracker;
}

void igStackMemoryPool::vfunc150(igEventTracker* tracker) {
    if (tracker && func_00160E30(tracker) == this) {
        return;
    }
    _eventTracker = tracker;
}

extern "C" void func_0014F7D0(unsigned int width, unsigned int perLine, unsigned int digits, void* memory,
                              unsigned long long size, const char* fileName);

void igStackMemoryPool::vfunc144(unsigned int a, int b, int c, const char* fileName) {
    func_0014F7D0(a, b, c, _rawMemory, _stackPtr - (unsigned int)_rawMemory, fileName);
}

int igStackMemoryPool::vfunc154() {
    return _poolIndex;
}

void igStackMemoryPool::vfunc158(int arg) {
    _poolIndex = arg;
}

void igStandardQueue::vfunc28() {
    _insertLock->vfunc54();
    _removeLock->vfunc54();
    _queueSema->vfunc60(0);
    _queueSema->vfunc68(0x7FFFFFFF);
    _queueSema->vfunc54();
}

void igStandardQueue::vfunc2C() {
    if (vfunc5C()) {
        vfunc58();
    }
    igQueue::vfunc2C();
}

void igStandardQueue::vfunc54() {
    _data = (void**)func_00160BA0(this, _capacity * sizeof(void*));
}

void igStandardQueue::vfunc58() {
    func_00160D80(this, _data);
    _data = 0;
}

bool igStandardQueue::vfunc5C() {
    return _data != 0;
}

extern "C" void func_001855F0(igStandardQueue* queue, unsigned int capacity);

igResult igStandardQueue::vfunc60(void* item, bool wait) {
    if (vfunc6C() && vfunc68() > _maxCapacity && !wait) {
        return D_0042B278;
    }
    while (vfunc6C() && vfunc68() > _maxCapacity) {
        ((igThread**)D_00470B30->_threadList->_data)[0]->vfunc5C(100000000);
    }
    if (_insertLock->vfunc7C(wait) != D_0042B270) {
        return D_0042B278;
    }
    if (vfunc6C()) {
        if (_removeLock->vfunc7C(wait) != D_0042B270) {
            return D_0042B278;
        }
        if (vfunc6C()) {
            unsigned int size = _capacity * 2;
            func_001855F0(this, _maxCapacity < size ? _maxCapacity : size);
        }
        _removeLock->vfunc74();
    }
    _data[_insertElement] = item;
    _insertElement = (_insertElement + 1) % _capacity;
    _insertLock->vfunc74();
    _queueSema->vfunc74();
    return D_0042B270;
}

bool igStandardQueue::vfunc6C() {
    return _capacity == _queueSema->vfunc70();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc64__15igStandardQueueFPPvb);

unsigned int igStandardQueue::vfunc68() {
    return _queueSema->vfunc70();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001855F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc70__15igStandardQueueFv);

unsigned int igStandardQueue::vfunc74() {
    return _capacity;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc78__15igStandardQueueFv);

unsigned int igStandardQueue::vfunc7C() {
    return _maxCapacity;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185940);

extern "C" void* D_00470B70[];
extern "C" void func_00185990(igOsServices* self) {
    for (unsigned int i = 0; i < 64; i++) {
        if (D_00470B70[i]) {
            self->vfunc84(D_00470B70[i]);
            D_00470B70[i] = NULL;
        }
    }
}

extern "C" void* func_00185A10(void* self, size_t size) {
    return malloc(size);
}

extern "C" void* func_00185A20(void* self, size_t count, size_t size) {
    return calloc(count, size);
}

extern "C" void* func_00185A30(void* self, void* block, size_t size) {
    return realloc(block, size);
}

/* igOsServices string copy: allocates through slot 0x10 (a null string copies the empty one). */
extern "C" char* func_00185A40(igOsServices* self, const char* string) {
    if (string == NULL) {
        string = D_00427ED0;
    }
    char* copy = (char*)self->vfunc10(strlen(string) + 1);
    if (copy != NULL) {
        strcpy(copy, string);
    }
    return copy;
}

extern "C" void func_00185AB0(void* self, void* block) {
    free(block);
}

/* Grows (size > 0, through slot 0x28, retrying at address 0 when the top fails) or shrinks
   (size < 0, through slot 0x2C) the region ending at slot 0x30's top; returns the new block or top. */
extern "C" void* func_00185AC0(igOsServices* services, int size) {
    if (size > 0) {
        void* result = services->vfunc28((void*)services->vfunc30(), size);
        if (result == (void*)-1) {
            result = services->vfunc28(NULL, size);
        }
        return result;
    } else if (size < 0) {
        services->vfunc2C((char*)services->vfunc30() + size, -size);
        return (void*)services->vfunc30();
    }
    return (void*)services->vfunc30();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00185BA0);

/* Releases address..address + size: when the range ends at slot 0x30's top, slot 0x78 with -size
   then slot 0x50 mode 0 over what it returns; otherwise slot 0x7C. */
extern "C" igResult func_00185D60(igOsServices* services, void* address, int size) {
    int top = services->vfunc30();
    if (top == (int)address + size) {
        int result = services->vfunc78(-size);
        if (result != -1) {
            services->vfunc50(0, (void*)result, size);
            return D_0042B270;
        }
    } else {
        return services->vfunc7C(address, size);
    }
    return D_0042B278;
}

/* igOsServices slot 0x30: slot 0x78 with 0, and -1 when that gives 0. */
int igOsServices::vfunc30() {
    int result = vfunc78(0);
    if (!result) {
        result = -1;
    }
    return result;
}

extern "C" int D_003F06A0;

extern "C" int func_00185E70() {
    int value = D_003F06A0;
    if (value == -1) {
        return 0;
    }
    return value;
}

extern "C" int func_00185E90() {
    return 0x1000;
}

extern "C" int func_00185EA0() {
    return 0x10000;
}

extern "C" int func_00185EB0() {
    return D_003F06A0;
}

extern "C" unsigned int D_00470C70;

extern "C" unsigned int func_00185EC0() {
    return D_00470C70;
}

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

/* igOsServices slot 0x68: sets both outputs to -1 and succeeds. */
int igOsServices::vfunc68(int arg, int* first, int* second) {
    *first = -1;
    *second = -1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00186460);

extern "C" char D_0042EAF0[];
extern "C" unsigned int func_00186A60(unsigned int* bits, unsigned int index);
/* Prints the two-bit page states of an address range, 64 pages (of 0x1000 bytes) a line, each
   line led by its address; one packed table per 64 MB in D_00470B70. */
extern "C" void func_001865A0(igOsServices* self, unsigned int address, int size) {
    unsigned int table;
    unsigned int entry;
    unsigned int count;
    int length;
    unsigned int* bits;
    unsigned int firstTable;
    unsigned int lastTable;
    unsigned int stop;
    unsigned int firstEntry;
    unsigned int lastEntry;
    unsigned int end;
    char line[256];
    firstEntry = (address & 0x3FFFFFF) >> 12;
    end = address + size;
    lastTable = end >> 26;
    firstTable = address >> 26;
    table = firstTable;
    count = 0;
    length = 0;
    lastEntry = (end & 0x3FFFFFF) >> 12;
    if (size == 0) {
        return;
    }
    for (; table <= lastTable; table++) {
        bits = (unsigned int*)D_00470B70[table];
        if (bits) {
            entry = firstTable < table ? 0 : firstEntry;
            stop = table < lastTable ? 0x4000 : lastEntry;
            for (; entry < stop; entry++, count++, address += 0x1000) {
                func_00186A60(bits, entry);
                int column = count & 0x3F;
                if (column == 0) {
                    sprintf(line, D_0042EAF0, address);
                    length = 11;
                }
                line[length++] = func_00186A60(bits, count) + '0';
                if (column == 0x3F) {
                    strcpy(line + length, D_00429A10);
                    func_00164010(line);
                    func_00164260();
                    length = 0;
                }
            }
        }
    }
    if ((count & 0x3F) == 0) {
        strcpy(line + length, D_00429A10);
        func_00164010(line);
        func_00164260();
    }
}

extern "C" char D_0042EB10[];
extern "C" char D_0042EB30[];
extern "C" char D_0042EB60[];
extern "C" char D_0042EB90[];
extern "C" char D_0042EBC0[];
extern "C" char D_0042EBF0[];
extern "C" char D_0042EC20[];
extern "C" char D_0042EC50[];
extern "C" char D_0042EC80[];
extern "C" char D_0042ECB0[];
extern "C" char D_0042ECE0[];
extern "C" char D_0042ED10[];
extern "C" char D_0042ED40[];
extern "C" char D_0042ED70[];
extern "C" char D_0042EDA0[];
extern "C" char D_0042EDD0[];
extern "C" char D_0042EE00[];
extern "C" char D_0042EE30[];
extern "C" char D_0042EE60[];
extern "C" char D_0042EE90[];
extern "C" char D_0042EEC0[];

/* igOsServices slot 0x74: prints the system memory statistics slot 0x48 fills, each value in
   decimal and hex. */
extern "C" void func_00186770(igOsServices* self) {
    int stats[20];
    self->vfunc48(stats);
    func_00164010(D_0042EB10);
    func_00164260();
    func_00164010(D_0042EB30, stats[0], stats[0]);
    func_00164260();
    func_00164010(D_0042EB60, stats[1], stats[1]);
    func_00164260();
    func_00164010(D_0042EB90, stats[2], stats[2]);
    func_00164260();
    func_00164010(D_0042EBC0, stats[3], stats[3]);
    func_00164260();
    func_00164010(D_0042EBF0, stats[4], stats[4]);
    func_00164260();
    func_00164010(D_0042EC20, stats[5], stats[5]);
    func_00164260();
    func_00164010(D_0042EC50, stats[6], stats[6]);
    func_00164260();
    func_00164010(D_0042EC80, stats[7], stats[7]);
    func_00164260();
    func_00164010(D_0042ECB0, stats[8], stats[8]);
    func_00164260();
    func_00164010(D_0042ECE0, stats[9], stats[9]);
    func_00164260();
    func_00164010(D_0042ED10, stats[10], stats[10]);
    func_00164260();
    func_00164010(D_0042ED40, stats[11], stats[11]);
    func_00164260();
    func_00164010(D_0042ED70, stats[12], stats[12]);
    func_00164260();
    func_00164010(D_0042EDA0, stats[13], stats[13]);
    func_00164260();
    func_00164010(D_0042EDD0, stats[14], stats[14]);
    func_00164260();
    func_00164010(D_0042EE00, stats[15], stats[15]);
    func_00164260();
    func_00164010(D_0042EE30, stats[16], stats[16]);
    func_00164260();
    func_00164010(D_0042EE60, stats[17], stats[17]);
    func_00164260();
    func_00164010(D_0042EE90, stats[18], stats[18]);
    func_00164260();
    func_00164010(D_0042EEC0, stats[19], stats[19]);
    func_00164260();
}

extern "C" int func_001869E0() {
    return -1;
}

igResult igOsServices::vfunc7C(void* address, int size) {
    vfunc50(1, address, size);
    return D_0042B270;
}

/* igOsServices slot 0x80: forwards to the allocator, slot 0x10. */
void* igOsServices::vfunc80(unsigned int size) {
    return vfunc10(size);
}

/* igOsServices slot 0x84: forwards to the free, slot 0x20. */
void igOsServices::vfunc84(void* block) {
    vfunc20(block);
}

extern "C" unsigned int func_00186A60(unsigned int* bits, unsigned int index) {
    return (bits[index >> 4] >> ((index & 0xF) * 2)) & 3;
}

/* Sets the two-bit entry index of a packed array (func_00186A60 reads it). */
extern "C" void func_00186A90(unsigned int* bits, unsigned int index, unsigned int value) {
    unsigned int shift = (index & 0xF) * 2;
    unsigned int* word = &bits[index >> 4];
    *word = (~(3 << shift) & *word) | (value << shift);
}

/* Sets count consecutive two-bit entries of a packed array to value. */
extern "C" void func_00186AD0(unsigned int* bits, unsigned int index, unsigned int count, unsigned int value) {
    while (count--) {
        func_00186A90(bits, index, value);
        index++;
    }
}

/* Counts the two-bit entries from index on (at most count, within the 0x4000) whose value under mask is value. */
extern "C" unsigned int func_00186B40(unsigned int* bits, unsigned int index, unsigned int count, unsigned int value, unsigned int mask) {
    unsigned int found = 0;
    while (index < 0x4000) {
        if (!count--) {
            return found;
        }
        if ((func_00186A60(bits, index) & mask) != value) {
            return found;
        }
        found++;
        index++;
    }
    return found;
}

/* Counts the 0x4000 two-bit entries of a packed array by value. */
extern "C" void func_00186BF0(unsigned int* bits, int* counts) {
    for (int i = 0; i < 0x4000; i++) {
        counts[func_00186A60(bits, i)]++;
    }
}

extern "C" void func_0018ACA0();

/* Sets up the OS services object if it is not there yet. */
extern "C" void func_00186C60() {
    if (!D_00470B60) {
        func_0018ACA0();
    }
}

extern "C" void func_0018ACD0();

/* Shuts the OS services object down if it is there. */
extern "C" void func_00186C90() {
    if (D_00470B60) {
        func_0018ACD0();
    }
}

unsigned int* igPsx2CallStackTracer::vfunc58(int x, int depth) {
    int index = getCount();
    if (index < getCapacity()) {
        _count++;
    } else {
        func_0013A480(this, index + 1, sizeof(unsigned int));
    }
    ((unsigned int*)_data)[index] = D_003F06A8;
    return (unsigned int*)_data;
}

bool igPsx2CallStackTracer::vfunc5C() {
    return igCallStackTracer::vfunc5C();
}

unsigned int* igPsx2CallStackTracer::vfunc74() {
    int index = getCount();
    if (index < getCapacity()) {
        _count++;
    } else {
        func_0013A480(this, index + 1, sizeof(unsigned int));
    }
    ((unsigned int*)_data)[index] = D_003F06B0;
    return (unsigned int*)_data;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc54__10igPsx2FileFQ26igFile8OpenMode);

void igPsx2File::vfunc58() {
    if ((int)_fileHandle >= 0) {
        vfunc78();
        fioClose((int)_fileHandle);
        _fileHandle = (void*)-1;
        if (_fBuf != NULL) {
            func_00160D80(this, _fBuf);
        }
        _fBuf = NULL;
        _bufSize = 0;
        _bufPos = 0;
        _isOpen = 0;
    }
}

igFile* igPsx2File::vfunc5C(const char* name, const char* mode) {
    igResult result;
    func_00145E90(this, name);
    if (strcmp(mode, D_00429AE8) == 0) {
        result = vfunc54(kRead);
    } else if (strcmp(mode, D_0042A038) == 0) {
        result = vfunc54(kReadBinary);
    } else if (strcmp(mode, D_00429710) == 0) {
        result = vfunc54(kWrite);
    } else if (strcmp(mode, D_0042A040) == 0) {
        result = vfunc54(kWriteBinary);
    } else if (strcmp(mode, D_0042A048) == 0 || strcmp(mode, D_0042A050) == 0) {
        result = vfunc54(kReadWrite);
    } else if (strcmp(mode, D_0042A058) == 0 || strcmp(mode, D_0042A060) == 0) {
        result = vfunc54(kReadWriteBinary);
    } else if (strcmp(mode, D_0042A068) == 0 || strcmp(mode, D_0042A070) == 0) {
        result = vfunc54(kAppend);
    } else if (strcmp(mode, D_0042A078) == 0 || strcmp(mode, D_0042A080) == 0) {
        result = vfunc54(kAppendBinary);
    } else {
        return NULL;
    }
    return result == D_0042B278 ? NULL : this;
}

void igPsx2File::vfunc60() {
    vfunc58();
}

extern "C" void func_001873A0(igPsx2File* file, int size) {
    if (file->_bufSize < size) {
        int bufSize;
        if (size > 0x100000) {
            bufSize = size + 0x100000;
        } else {
            bufSize = size * 2;
        }
        if (file->_fBuf) {
            file->_fBuf = (unsigned char*)func_00160C80(file, file->_fBuf, bufSize);
        } else {
            file->_fBuf = (unsigned char*)func_00160BA0(file, bufSize);
        }
        file->_bufSize = bufSize;
    }
    file->_fileSize = size;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc64__10igPsx2FileFPvii);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc6C__10igPsx2FileFPCvii);

extern "C" int fioWrite(int fd, const void* buffer, int size);
int igPsx2File::vfunc78() {
    if (_isBinary) {
        return 0;
    }
    fioLseek((int)_fileHandle, 0, 0);
    fioWrite((int)_fileHandle, _fBuf, _fileSize);
    return 0;
}

/* Reads from the text buffer at _bufPos like vscanf: each conversion of the format is run
   through sscanf on its own with a %n appended (D_0042A088), and _bufPos is moved past what it
   read. Returns the number of fields assigned, or -1 for a binary file. */
int igPsx2File::vfunc70(const char* format, ...) {
    if (_isBinary) {
        return -1;
    }
    va_list args;
    va_start(args, format);
    if (!format) {
        return 0;
    }
    int length = strlen(format);
    int pos = 0;
    int count = 0;
    while (pos < length) {
        char spec[520];
        int state = 0;
        int n = 0;
        while (!state) {
            if (pos == length) {
                state = 1;
            } else {
                char c = format[pos];
                if (c != '%') {
                    spec[n++] = c;
                    pos++;
                } else if (c == '%' && format[pos + 1] == '%') {
                    spec[n] = c;
                    spec[n + 1] = format[pos + 1];
                    n += 2;
                    pos += 2;
                } else if (c == '%') {
                    spec[n++] = c;
                    pos++;
                    while (!isspace(format[pos]) && format[pos] != 'u' && format[pos] != 'x' &&
                           format[pos] != 'i' && format[pos] != 's' && format[pos] != 'S' &&
                           (unsigned int)(format[pos] - 'c') > 4 && format[pos] != 'C' &&
                           format[pos] != ']' && (unsigned int)(format[pos] - 'n') > 2 &&
                           pos != length) {
                        spec[n++] = format[pos++];
                    }
                    if (!isspace(format[pos])) {
                        spec[n++] = format[pos++];
                    }
                    state = 2;
                }
            }
        }
        spec[n] = 0;
        strcat(spec, D_0042A088);
        if (state == 1) {
            int read = 0;
            sscanf((char*)_fBuf + _bufPos, spec, &read);
            _bufPos += read;
        } else {
            void* field = va_arg(args, void*);
            int read = 0;
            int result = sscanf((char*)_fBuf + _bufPos, spec, field, &read);
            if (result == -1) {
                break;
            }
            count += result;
            _bufPos += read;
        }
    }
    return count;
}

/* Writes like vprintf into the text buffer at _bufPos (func_001873A0 grows the buffer first
   when the text would reach the end); returns the length written, or -1 for a binary file. */
int igPsx2File::vfunc74(const char* format, ...) {
    if (_isBinary) {
        return -1;
    }
    char buffer[0x4000];
    va_list args;
    va_start(args, format);
    int length = vsprintf(buffer, format, args);
    if (_bufPos + length >= _fileSize) {
        func_001873A0(this, _bufPos + length);
    }
    memcpy(_fBuf + _bufPos, buffer, length);
    _bufPos += length;
    return length;
}

extern "C" int fioRead(int fd, void* buffer, int size);
int igPsx2File::vfunc7C() {
    if (_isBinary) {
        int c;
        fioRead((int)_fileHandle, &c, 1);
        return c;
    }
    if (_bufPos >= _fileSize) {
        return -1;
    }
    _bufPos++;
    return _fBuf[_bufPos - 1];
}

int igPsx2File::vfunc80(int c) {
    if (_isBinary) {
        return -1;
    }
    if (_bufPos == 0) {
        return -1;
    }
    _bufPos--;
    if ((unsigned char)c != _fBuf[_bufPos]) {
        c = -1;
    }
    return c;
}

int igPsx2File::putc(int c) {
    if (_isBinary) {
        return -1;
    }
    if (_bufPos + 1 >= _fileSize) {
        func_001873A0(this, _bufPos + 1);
    }
    _fBuf[_bufPos] = c;
    _bufPos++;
    return (unsigned char)c;
}

/* Reads a line, as igMediaFile's. */
char* igPsx2File::gets(char* buffer, int size) {
    if (buffer == NULL) {
        return NULL;
    }
    if (_isBinary) {
        return NULL;
    }
    if (_bufPos >= _fileSize) {
        return NULL;
    }
    size--;
    int i = 0;
    if (size + _bufPos >= _fileSize) {
        size = _fileSize - _bufPos;
    }
    while (i < size) {
        unsigned char c = _fBuf[_bufPos];
        buffer[i++] = c;
        _bufPos++;
        if (c == '\n') {
            break;
        }
    }
    buffer[i] = 0;
    return buffer;
}

int igPsx2File::puts(const char* s) {
    if (s == NULL) {
        return -1;
    }
    if (_isBinary) {
        return -1;
    }
    int length = strlen(s);
    if (_bufPos + length >= _fileSize) {
        func_001873A0(this, _bufPos + length);
    }
    memcpy(_fBuf + _bufPos, s, length);
    _bufPos += length;
    return length;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc90__10igPsx2FileFii);

int igPsx2File::vfunc94() {
    if (_isBinary) {
        return fioLseek((int)_fileHandle, 0, 1);
    }
    return _bufPos;
}

extern "C" char D_0042EF48[];
extern "C" char D_0042EF50[];
extern "C" char* D_00470C78;
extern "C" void func_00187EB0() {
    if (D_00470C80 == 0) {
        if (D_00470C78 == NULL) {
            D_00470C78 = D_0042EF48;
        }
    } else {
        D_00470C78 = D_0042EF50;
    }
}

extern "C" igStringRef func_00188020(const char* prefix, const char* name);
extern "C" char* func_00187F00(const char* name) {
    igStringRef path = func_00188020(D_00470C78, name);
    return func_0014F730(path._string);
}

extern "C" igStringRef func_00188020(const char* prefix, const char* name);
const char* igPsx2File::vfunc9C(const char* name) {
    igStringRef path = func_00188020(_prefix._string, name);
    _completeFilename = path;
    return path._string;
}

#ifdef NON_MATCHING
extern "C" char D_0042EF58[];
extern "C" char D_0042EF60[];
extern "C" int toupper(int c);

/* Joins a device prefix and a file name into a counted path. A "cdrom0:" prefix gets a
   separator when the name has none, a version suffix, and the part after the device
   upper-cased with '/' turned into '\\'. Draft (colour1): one function-level `length` for
   every append (one variable live at all four sites) gives 16 -> 4 diffs: only the first
   append, inside the separator test, still swaps the string and length registers. */
extern "C" igStringRef func_00188020(const char* prefix, const char* name) {
    igRef<igStringObj> string(igStringObj::instantiateFromPool(NULL), igTakeReference());
    int length;
    if (prefix == NULL) {
        func_0016ACE0(string, name);
    } else if (prefix[0] == 'c') {
        func_0016ACE0(string, prefix);
        if (name[0] != '\\' && name[0] != '/') {
            length = string->_length;
            func_0016AD80(string, D_0042EF58, length, strlen(D_0042EF58));
        }
        length = string->_length;
        func_0016AD80(string, name, length, strlen(name));
        length = string->_length;
        func_0016AD80(string, D_0042EF60, length, strlen(D_0042EF60));
        int end = strlen(name) + 8;
        for (int i = 7; i < end; i++) {
            char* p = string->_buffer + i;
            if (*p == '/') {
                *p = '\\';
            } else {
                *p = toupper(*p);
            }
        }
    } else {
        func_0016ACE0(string, prefix);
        length = string->_length;
        func_0016AD80(string, name, length, strlen(name));
    }
    const char* text = string->_buffer;
    igStringRef path(text == NULL ? D_003F0408 : text);
    return path;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188020);
#endif

#ifdef NON_MATCHING
igRef<igStringRefList> igPsx2Folder::vfunc58() {
    int fd = fioDopen(_folderName._string);
    if (fd < 0) {
        return NULL;
    }
    igRef<igStringRefList> list(igStringRefList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    igRef<igStringObj> path(igStringObj::instantiateFromPool(func_00160E30(this)), igTakeOver);
    fio_dirent_t entry;
    fio_stat_t stat;
    while (fioDread(fd, &entry)) {
        func_0016B0C0(path, D_00429EB8, _folderName._string, entry.name);
        const char* name = path->_buffer;
        if (!name) {
            name = D_003F0408;
        }
        if (fioGetstat(name, &stat) == 0 && (stat.mode & 0xF000) != 0x1000) {
            igStringRef file(entry.name);
            func_0013ADA0(list, &file);
        }
    }
    fioDclose(fd);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc58__12igPsx2FolderFv);
#endif

#ifdef NON_MATCHING
igRef<igStringRefList> igPsx2Folder::vfunc5C() {
    int fd = fioDopen(_folderName._string);
    if (fd < 0) {
        return NULL;
    }
    igRef<igStringRefList> list(igStringRefList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    igRef<igStringObj> path(igStringObj::instantiateFromPool(func_00160E30(this)), igTakeOver);
    fio_dirent_t entry;
    fio_stat_t stat;
    while (fioDread(fd, &entry)) {
        func_0016B0C0(path, D_00429EB8, _folderName._string, entry.name);
        const char* name = path->_buffer;
        if (!name) {
            name = D_003F0408;
        }
        if (fioGetstat(name, &stat) == 0 && (stat.mode & 0xF000) == 0x1000) {
            igStringRef file(entry.name);
            func_0013ADA0(list, &file);
        }
    }
    fioDclose(fd);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc5C__12igPsx2FolderFv);
#endif

igRef<igStringRefList> igPsx2Folder::vfunc60() {
    int fd = fioDopen(_folderName._string);
    if (fd < 0) {
        return NULL;
    }
    igRef<igStringRefList> list(igStringRefList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    fio_dirent_t entry;
    while (fioDread(fd, &entry)) {
        igStringRef name(entry.name);
        func_0013ADA0(list, &name);
    }
    fioDclose(fd);
    return list;
}

extern "C" void func_001888A0(igStringObj* path) {
    char* string = path->_buffer;
    if (!string) {
        string = (char*)D_003F0408;
    }
    int i = strlen(string) - 1;
    while (string[i] == ' ' || string[i] == '\t') {
        i--;
    }
    if (string[i] != '\\' && string[i] != '/') {
        i++;
    }
    string[i] = '\0';
}

extern "C" char D_0042EF68[];
extern "C" char D_0042EF80[];
extern "C" char D_0042EF98[];
extern "C" char D_0042EFB0[];
extern "C" char D_0042EFD0[];
extern "C" char D_0042EFF0[];
extern "C" char D_0042F020[];
extern "C" char D_0042F040[];
extern "C" int fioOpen(const char* name, int mode, ...);

/* Finds an IOP module file: kind 0 takes the name as it is; otherwise the module path from the
   registry (kind 1 the Sony modules, else the Alchemy ones), "\\MODULES\\" on CD, or the first of
   the default folders where the file opens. Returns a device path (func_00187F00) the caller
   frees, or NULL when none is found or the path is too long. */
extern "C" char* func_00188930(const char* name, int kind) {
    char* path = NULL;
    char* found = NULL;
    if (kind == 0) {
        path = func_0014F730(name);
    } else {
        igRef<igStringObj> value(igStringObj::instantiateFromPool(NULL), igTakeReference());
        if (func_001661C0(D_00470908->_registry, 2, kind == 1 ? D_0042EF68 : D_0042EF80, &value, D_00427ED0, 0)) {
            func_001888A0(value);
            const char* text = value->_buffer;
            const char* folder = text == NULL ? D_003F0408 : text;
            path = (char*)func_0014F420(strlen(folder) + strlen(name) + 2);
            sprintf(path, D_00429EB8, folder, name);
        } else if (D_00470C80) {
            path = (char*)func_0014F420(strlen(name) + 10);
            sprintf(path, D_0042EF98, name);
        } else {
            char* buffer = (char*)func_0014F420(strlen(name) + 0x28);
            const char* folders[3];
            if (kind == 1) {
                folders[0] = D_0042EFB0;
                folders[1] = D_0042EFD0;
                folders[2] = D_0042EFF0;
            } else {
                folders[2] = NULL;
                folders[0] = D_0042F020;
                folders[1] = D_0042F040;
            }
            int i;
            for (i = 0; i < 3; i++) {
                if (folders[i]) {
                    sprintf(buffer, D_00429EB8, folders[i], name);
                    found = func_00187F00(buffer);
                    int fd = fioOpen(found, 1);
                    if (fd < 0) {
                        func_0014F660(found);
                    } else {
                        fioClose(fd);
                        break;
                    }
                }
            }
            func_0014F660(buffer);
            if (i == 3) {
                return NULL;
            }
        }
    }
    if (found == NULL) {
        found = func_00187F00(path);
        func_0014F660(path);
    }
    if (strlen(found) > 0xFB) {
        func_0014F660(found);
        return NULL;
    }
    return found;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00188C40);

extern "C" void func_00279F08(int flag);
extern "C" void sceSifInitRpc(unsigned int mode);
extern "C" int sceCdInit(int mode);
extern "C" int sceCdMmode(int media);
extern "C" int SifLoadModule(const char* path, int argLength, const char* args);
extern "C" int SifIopReboot(const char* image);
extern "C" int SifIopSync();
extern "C" void SifLoadFileExit();
extern "C" void fioExit();
extern "C" void sceSifInitCmd();
extern "C" void func_00285090(void* buffer, int count);
extern "C" const char* D_00470C88;
extern "C" const char* D_00470C90;
extern "C" bool D_0046E79C;
extern "C" int D_003F06B8;

/* Resets the IOP: when an IOP image is set, reboots the IOP with it (loading the module
   D_00470C90 first, retrying until each step succeeds); after a reboot, restarts the RPC,
   file and CD services for the device mode and gives the command layer a new buffer. */
extern "C" void func_00188D50() {
    int count;

    func_00279F08(1);
    if (D_00470C88) {
        sceSifInitRpc(0);
        if (D_00470C80) {
            sceCdInit(0);
        }
        if (D_00470C90) {
            while (SifLoadModule(D_00470C90, 0, NULL) < 0);
        }
        while (!SifIopReboot(D_00470C88));
        while (!SifIopSync());
        D_0046E79C = true;
    }
    if (D_0046E79C) {
        sceSifInitRpc(0);
        if (D_00470C90) {
            SifLoadFileExit();
        }
        fioExit();
        if (D_00470C80 == 1 || D_00470C80 == 0) {
            sceCdInit(0);
            sceCdMmode(1);
        } else if (D_00470C80 == 2) {
            sceCdInit(0);
            sceCdMmode(2);
        }
        sceSifInitCmd();
        count = D_003F06B8;
        func_00285090(func_001505C0(count * 12), count);
    }
}

extern "C" void func_002B27F0();
extern "C" void func_00188D50();

extern "C" void func_00188EC0() {
    func_002B27F0();
    func_00188D50();
}

extern "C" char D_0042F060[];
extern "C" char D_0042F078[];
extern "C" char D_0042F088[];
extern "C" const char* D_00470CA0;

/* When the registry flag D_0042F060 is set, makes two igPsx2File (prefixed with D_00470CA0 when
   D_00470C80 is set) and installs each as a default file (func_00163F30, func_00163FA0) when its
   slot 0x5C accepts the names D_0042F078 and D_0042F088. */
extern "C" void func_00188EF0() {
    bool enabled;
    func_001668A0(D_00470908->_registry, 2, D_0042F060, &enabled, true, 0);
    if (enabled) {
        func_00163F30(NULL);
        func_00163FA0(NULL);
        igRef<igPsx2File> first(igPsx2File::instantiateFromPool(NULL), igTakeReference());
        igRef<igPsx2File> second(igPsx2File::instantiateFromPool(NULL), igTakeReference());
        if (D_00470C80) {
            first->setPrefix(D_00470CA0);
            second->setPrefix(D_00470CA0);
        }
        if (first->vfunc5C(D_0042F078, D_0042A040)) {
            func_00163F30(first);
        }
        if (second->vfunc5C(D_0042F088, D_0042A040)) {
            func_00163FA0(second);
        }
    }
}

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};
extern "C" SemaParam D_003F06C0;
extern "C" int CreateSema(SemaParam* param);

void igPsx2IopRpcConnection::vfunc28() {
    _sifData = func_00160BA0(this, 0x28);
    SemaParam param = D_003F06C0;
    _sema = CreateSema(&param);
}

void igPsx2IopRpcConnection::vfunc2C() {
    if (_dataMemory) {
        WaitSema(_sema);
        func_00160D80(this, _dataMemory);
    }
    func_00160D80(this, _sifData);
    DeleteSema(_sema);
}

/* The SDK's client record for sceSifBindRpc (sifrpc.h); serve is set once the IOP side is bound. */
struct sceSifClientData {
    unsigned int rpcd[4];
    unsigned int command;
    void* buff;
    void* cbuff;
    void* func;
    void* para;
    void* serve;
};
extern "C" int sceSifBindRpc(sceSifClientData* client, unsigned int rpcId, unsigned int mode);

extern "C" igResult func_001891E0(igPsx2IopRpcConnection* connection, int rpcId) {
    do {
        if (sceSifBindRpc((sceSifClientData*)connection->_sifData, rpcId, 0) < 0) {
            return D_0042B278;
        }
    } while (((sceSifClientData*)connection->_sifData)->serve == NULL);
    connection->_dataMemory = func_00160BE0(connection, 0x20, 0x10);
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001893F0);

extern "C" void func_00189550(int semaId) {
    iSignalSema(semaId);
}

long igPsx2LongTimer::vfunc8C() {
    long value;
    func_00260E70(&value);
    return value;
}

long igPsx2LongTimer::vfunc58() {
    return 108;
}

extern "C" unsigned char D_0046E9C8;
extern "C" void func_00260800();

extern "C" void func_00189590() {
    D_0046E9C8 = 1;
    func_00260800();
}

extern "C" void func_001895A0() {
    func_00189590();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_001895B0);

/* Handle pool of igPsx2Media (_handlePool): u16 capacity, u16 free-list capacity, u16 free count,
   the free-index list and the 12-byte entries; word 0x8 of an entry is the IOP-side file
   descriptor. vfunc58 puts an index back on the free list (alch107). */
struct igPsx2MediaHandle {
    igStringRef _path; /* counted copy of the converted path (alch116) */
    int _mode;
    int _fd;
};
struct igPsx2MediaHandlePool {
    unsigned short _capacity;
    unsigned short _freeCapacity;
    unsigned short _freeCount;
    unsigned short* _free;
    igPsx2MediaHandle* _handles;
    igPsx2MediaHandle* get(int index) { return &_handles[index]; }
};

extern "C" void SyncDCache(void* start, void* end);
extern "C" igPsx2Media* D_00470CA8;
void igPsx2Media::vfunc08(int arg) {
    igObject::vfunc08(arg);
    _headAndTailBuffer = (unsigned char*)func_00160BE0(this, 0x80, 0x40);
    _commandBuffer = (unsigned char*)func_00160BE0(this, 0x90, 0x10);
    SyncDCache(_headAndTailBuffer, _headAndTailBuffer + 0x80);
    igPsx2MediaHandlePool* pool = (igPsx2MediaHandlePool*)func_0014F420(sizeof(igPsx2MediaHandlePool));
    if (pool != NULL) {
        pool->_capacity = 8;
        pool->_freeCount = 8;
        pool->_freeCapacity = 8;
        pool->_handles = (igPsx2MediaHandle*)func_0014F490(pool->_capacity, sizeof(igPsx2MediaHandle));
        pool->_free = (unsigned short*)func_0014F490(pool->_freeCapacity, sizeof(unsigned short));
        for (int i = 0; i < pool->_freeCount; i++) {
            pool->_free[i] = i;
        }
    }
    _handlePool = pool;
}

void igPsx2Media::vfunc0C() {
    igPsx2MediaHandlePool* pool = (igPsx2MediaHandlePool*)_handlePool;
    if (pool != NULL) {
        func_0014F610(pool->_handles);
        func_0014F610(pool->_free);
        func_0014F780(pool);
    }
    _handlePool = NULL;
    D_00470CA8 = NULL;
    igObject::vfunc0C();
}

void igPsx2Media::vfunc20(int arg) {
    igObject::vfunc20(arg);
    func_0014DFB0(this);
}

extern "C" igResult func_00188C40(const char* name, int a, int b, int c);
extern "C" igResult func_001891E0(igPsx2IopRpcConnection* connection, int rpcId);
extern "C" igResult func_001893F0(igPsx2IopRpcConnection* connection, int command, int value, int* receive, int wait);
extern "C" int DIntr(void);
extern "C" int EIntr(void);
extern "C" void* sceSifAddCmdHandler(int cid, void (*handler)(void*, void*), void* data);
extern "C" void func_001895B0(void* packet, void* data);
extern "C" char D_0042F098[]; /* "libsd.irx" (alch116) */
extern "C" char D_0042F0A8[];
extern "C" char D_0042EF48[]; /* "host0:" (alch116) */
extern "C" char D_0042EF50[]; /* "cdrom0:" (alch116) */
extern "C" char* D_00470CB0;
extern "C" unsigned char D_0046E9CC;
extern "C" igPsx2Media* D_00470CA8;
void igPsx2Media::vfunc30(bool reset) {
    igObject::vfunc30(reset);
    if (func_00188C40(D_0042F098, 1, 0, 0) == D_0042B270 && func_00188C40(D_0042F0A8, 2, 0, 0) == D_0042B270) {
        _initialized = true;
        func_001891E0(_connection, 0x12114);
        func_001893F0(_connection, 0x13, (int)_headAndTailBuffer, NULL, 0);
        DIntr();
        sceSifAddCmdHandler(4, func_001895B0, NULL);
        EIntr();
        D_00470CA8 = this;
        _sema->vfunc54();
        if (D_00470C80 == 0) {
            D_0046E9CC = 0;
            if (D_00470CB0 == NULL) {
                D_00470CB0 = D_0042EF48;
            }
        } else {
            D_0046E9CC = 1;
            D_00470CB0 = D_0042EF50;
        }
    }
}

int igPsx2Media::vfunc54() {
    _sema->vfunc7C(true);
    igPsx2MediaHandlePool* pool = (igPsx2MediaHandlePool*)_handlePool;
    if (pool->_freeCount == 0) {
        pool->_handles = (igPsx2MediaHandle*)func_0014F600(pool->_handles, (pool->_capacity + 4) * sizeof(igPsx2MediaHandle));
        memset(pool->get(pool->_capacity), 0, 4 * sizeof(igPsx2MediaHandle));
        if (pool->_freeCapacity < 4) {
            pool->_free = (unsigned short*)func_0014F4F0(pool->_free, 4 * sizeof(unsigned short));
            pool->_freeCapacity = 4;
        }
        for (int i = 0; i < 4; i++) {
            pool->_free[i] = pool->_capacity + i;
        }
        pool->_freeCount = 4;
        pool->_capacity += 4;
    }
    int index = pool->_free[pool->_freeCount - 1];
    pool->_freeCount--;
    _sema->vfunc74();
    return index;
}

void igPsx2Media::vfunc58(int index) {
    _sema->vfunc7C(true);
    igPsx2MediaHandlePool* pool = (igPsx2MediaHandlePool*)_handlePool;
    if (index < pool->_capacity && index >= 0) {
        if (pool->_freeCount >= pool->_freeCapacity) {
            pool->_freeCapacity += 8;
            pool->_free = (unsigned short*)func_0014F4F0(pool->_free, pool->_freeCapacity * sizeof(unsigned short));
        }
        pool->_free[pool->_freeCount] = index;
        pool->_freeCount++;
    }
    _sema->vfunc74();
}

#ifdef NON_MATCHING
extern "C" char D_0042EF58[];
extern "C" char D_0042EF60[];
extern "C" const char* D_003F06E0[];
extern "C" int toupper(int c);

/* Converts name into the device path a media handle opens: a name without a known device
   prefix (D_003F06E0, the first two being cdrom devices) gets the current device (D_00470CB0);
   a cdrom path gets the part after the device upper-cased with '/' turned into '\\' and a
   version suffix (unless it has one). The result goes to handle index's counted path.
   Draft (colour2): one function-level `length` (also the device prefix length) for the
   written-out appends, `text` reused for the name: 20 -> 4 diffs; only the last name append
   (appendText) has string and length in swapped registers. */
extern "C" void func_00189B90(igPsx2Media* media, int index, igStringRef name) {
    bool plain = true;
    unsigned char cdrom = D_0046E9CC;
    const char* path;
    const char* text;
    int end;
    int i;
    int length;
    char* colon = strchr(name._string, ':');
    if (colon) {
        length = colon - name._string;
        for (int j = 0; j < 5; j++) {
            if (length == strlen(D_003F06E0[j]) && !strncasecmp(name._string, D_003F06E0[j], length)) {
                if (j < 2) {
                    cdrom = 1;
                } else {
                    cdrom = 0;
                }
                plain = false;
                break;
            }
        }
    }
    if (plain) {
        if (cdrom) {
            func_0016ACE0(media->_conversionString, D_00470CB0);
            if (name._string[0] != '\\' && name._string[0] != '/') {
                length = media->_conversionString->_length;
                func_0016AD80(media->_conversionString, D_0042EF58, length, strlen(D_0042EF58));
            }
            text = name._string;
            length = media->_conversionString->_length;
            func_0016AD80(media->_conversionString, text, length, strlen(text));
            end = strlen(name._string) + 6;
            for (i = 6; i < end; i++) {
                char* p = media->_conversionString->_buffer + i;
                if (*p == '/') {
                    *p = '\\';
                } else {
                    *p = toupper(*p);
                }
            }
            length = media->_conversionString->_length;
            func_0016AD80(media->_conversionString, D_0042EF60, length, strlen(D_0042EF60));
        } else {
            func_0016ACE0(media->_conversionString, D_00470CB0);
            appendText(media->_conversionString, name._string);
        }
        text = media->_conversionString->_buffer;
        path = text == NULL ? D_003F0408 : text;
    } else if (cdrom && !strchr(name._string, ';')) {
        func_0016ACE0(media->_conversionString, name._string);
        end = strlen(name._string);
        for (i = 6; i < end; i++) {
            char* p = media->_conversionString->_buffer + i;
            if (*p == '/') {
                *p = '\\';
            } else {
                *p = toupper(*p);
            }
        }
        length = media->_conversionString->_length;
        func_0016AD80(media->_conversionString, D_0042EF60, length, strlen(D_0042EF60));
        text = media->_conversionString->_buffer;
        path = text == NULL ? D_003F0408 : text;
    } else {
        path = name._string;
    }
    ((igPsx2MediaHandlePool*)media->_handlePool)->get(index)->_path = path;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_00189B90);
#endif

#ifdef NON_MATCHING
extern "C" void func_00189B90(igPsx2Media* media, int index, igStringRef name);
extern "C" igResult func_00189270(igPsx2IopRpcConnection* connection, int command, void* send, int sendSize, void* receive, int receiveSize, int wait);
igResult igPsx2Media::vfunc5C(int index, const igStringRef& name, int mode) {
    _sema->vfunc7C(true);
    igPsx2MediaHandle* entry = ((igPsx2MediaHandlePool*)_handlePool)->get(index);
    func_00189B90(this, index, name);
    entry->_mode = mode;
    char* path = entry->_path._string;
    int sendSize = strlen(path) + 5;
    sendSize = (sendSize + 15) & ~15;
    int* send = (int*)(_commandBuffer + 16);
    int flags = 1;
    switch (entry->_mode) {
    case 1:
    case 5:
        flags = 0x602;
        break;
    case 2:
    case 6:
        flags = 0x302;
        break;
    case 3:
    case 7:
        flags = 0x203;
        break;
    case 0:
    case 4:
    case 8:
        break;
    }
    send[0] = flags;
    strcpy((char*)(send + 1), path);
    int* receive = (int*)_commandBuffer;
    func_00189270(_connection, 2, send, sendSize, receive, 16, 1);
    int fd = *receive;
    entry->_fd = fd;
    _sema->vfunc74();
    return fd < 0 ? D_0042B278 : D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc5C__11igPsx2MediaFiRC11igStringRefi);
#endif

extern "C" igResult func_001893F0(igPsx2IopRpcConnection* connection, int command, int value, int* receive, int wait);
void igPsx2Media::vfunc60(void* handle) {
    int receive;
    _sema->vfunc7C(true);
    func_001893F0(_connection, 3, ((igPsx2MediaHandlePool*)_handlePool)->get((int)handle)->_fd, &receive, 1);
    _sema->vfunc74();
}

extern "C" void SyncDCache(void* start, void* end);
extern "C" igResult func_00189270(igPsx2IopRpcConnection* connection, int command, void* send, int sendSize, void* receive, int receiveSize, int wait);
int igPsx2Media::vfunc64(void* handle, const void* buffer, int size) {
    _sema->vfunc7C(true);
    unsigned int* command = (unsigned int*)_commandBuffer;
    int* receive = (int*)(_commandBuffer + 16);
    if ((unsigned int)buffer & 0x3F) {
        if (_writeBuffer == NULL) {
            _writeBuffer = (unsigned char*)func_00160BE0(this, 0x8000, 0x40);
        }
        int remaining = size;
        while (remaining != 0) {
            int chunk = remaining < 0x8001 ? remaining : 0x8000;
            memcpy(_writeBuffer, buffer, chunk);
            command[0] = ((igPsx2MediaHandlePool*)_handlePool)->get((int)handle)->_fd;
            command[1] = (unsigned int)_writeBuffer;
            command[2] = chunk;
            command[3] = 0;
            SyncDCache(_writeBuffer, _writeBuffer + chunk);
            func_00189270(_connection, 7, command, 16, receive, 16, 1);
            if (*receive != chunk) {
                if (*receive < 0) {
                    _sema->vfunc74();
                    return *receive;
                }
                _sema->vfunc74();
                return *receive + (size - remaining);
            }
            remaining -= chunk;
            buffer = (const unsigned char*)buffer + chunk;
        }
        _sema->vfunc74();
        return size;
    }
    command[0] = ((igPsx2MediaHandlePool*)_handlePool)->get((int)handle)->_fd;
    command[1] = (unsigned int)buffer;
    command[2] = size;
    command[3] = 0;
    SyncDCache((void*)buffer, (unsigned char*)buffer + size);
    func_00189270(_connection, 7, command, 16, receive, 16, 1);
    int result = *receive;
    _sema->vfunc74();
    return result;
}

extern "C" igResult func_00189270(igPsx2IopRpcConnection* connection, int command, void* send, int sendSize, void* receive, int receiveSize, int wait);
extern "C" int func_0018A3B0(igPsx2Media* media, void* handle, void* buffer, int size, void* callback, int command, int data, int* result) {
    unsigned int* send = (unsigned int*)media->_commandBuffer;
    int* receive = (int*)(media->_commandBuffer + 32);
    send[0] = ((igPsx2MediaHandlePool*)media->_handlePool)->get((int)handle)->_fd;
    send[1] = (unsigned int)buffer;
    send[2] = size;
    send[3] = 0;
    send[4] = command;
    send[5] = (unsigned int)callback;
    send[6] = data;
    send[7] = (unsigned int)result;
    SyncDCache(buffer, (unsigned char*)buffer + size);
    SyncDCache(media->_headAndTailBuffer, media->_headAndTailBuffer + 0x80);
    func_00189270(media->_connection, 6, send, 32, receive, 16, 1);
    return *receive;
}

extern "C" int func_0018A3B0(igPsx2Media* media, void* handle, void* buffer, int size, void* callback, int command, int data, int* result);
int igPsx2Media::vfunc68(void* handle, void* buffer, int size) {
    int result;
    _sema->vfunc7C(true);
    result = 0;
    func_0018A3B0(this, handle, buffer, size, NULL, 3, GetThreadId(), &result);
    _sema->vfunc74();
    SleepThread();
    return result;
}

void igPsx2Media::vfunc6C(void* handle, void* buffer, int size, void* callback, int data) {
    _sema->vfunc7C(true);
    func_0018A3B0(this, handle, buffer, size, callback, 3, data, NULL);
    _sema->vfunc74();
}

int igPsx2Media::vfunc70(void* handle, int offset, int whence) {
    _sema->vfunc7C(true);
    unsigned int* command = (unsigned int*)_commandBuffer;
    int* receive = (int*)(_commandBuffer + 16);
    command[0] = ((igPsx2MediaHandlePool*)_handlePool)->get((int)handle)->_fd;
    command[1] = offset;
    command[2] = whence;
    func_00189270(_connection, 4, command, 16, receive, 16, 1);
    int result = *receive;
    _sema->vfunc74();
    return result < 0 ? -1 : 0;
}

extern "C" igResult func_00189270(igPsx2IopRpcConnection* connection, int command, void* send, int sendSize, void* receive, int receiveSize, int wait);
int igPsx2Media::vfunc74(void* handle) {
    _sema->vfunc7C(true);
    unsigned int* command = (unsigned int*)_commandBuffer;
    int* receive = (int*)(_commandBuffer + 16);
    command[0] = ((igPsx2MediaHandlePool*)_handlePool)->get((int)handle)->_fd;
    command[1] = 0;
    command[2] = 1;
    func_00189270(_connection, 4, command, 16, receive, 16, 1);
    int result = *receive;
    _sema->vfunc74();
    return result;
}

int igPsx2Media::vfunc78(const char* name, int length) {
    return 1;
}

igResult igPsx2Semaphore::vfunc60(unsigned int initCount) {
    if (_semaID == -1) {
        _initCount = initCount;
        return D_0042B270;
    }
    return D_0042B278;
}

unsigned int igPsx2Semaphore::vfunc64() {
    return _initCount;
}

igResult igPsx2Semaphore::vfunc68(unsigned int maxCount) {
    if (_semaID == -1) {
        _maxCount = maxCount;
        return D_0042B270;
    }
    return D_0042B278;
}

unsigned int igPsx2Semaphore::vfunc6C() {
    return _maxCount;
}

unsigned int igPsx2Semaphore::vfunc70() {
    if (_semaID < 0) {
        return _initCount;
    }
    igPsx2SemaStatus status;
    ReferSemaStatus(_semaID, &status);
    return status.count;
}

/* Creates the kernel semaphore from _maxCount and _initCount (fails when one already exists). */
igResult igPsx2Semaphore::vfunc54() {
    if (_semaID != -1) {
        return D_0042B278;
    }
    SemaParam param;
    new (&param) SemaParam[1]();
    param.max_count = _maxCount;
    param.init_count = _initCount;
    _semaID = CreateSema(&param);
    if (_semaID < 0) {
        _semaID = -1;
        return D_0042B278;
    }
    return D_0042B270;
}

igResult igPsx2Semaphore::vfunc58() {
    if (_semaID == -1) {
        return D_0042B278;
    }
    int result = DeleteSema(_semaID);
    _semaID = -1;
    return result >= 0 ? D_0042B270 : D_0042B278;
}

igResult igPsx2Semaphore::vfunc74() {
    if (_semaID == -1) {
        return D_0042B278;
    }
    return SignalSema(_semaID) >= 0 ? D_0042B270 : D_0042B278;
}

igResult igPsx2Semaphore::vfunc78() {
    if (_semaID == -1) {
        return D_0042B278;
    }
    return iSignalSema(_semaID) >= 0 ? D_0042B270 : D_0042B278;
}

igResult igPsx2Semaphore::vfunc7C(bool wait) {
    if (_semaID == -1) {
        return D_0042B278;
    }
    int result;
    if (wait) {
        igPsx2Thread* thread = (igPsx2Thread*)D_00470B30->vfunc54();
        func_0018BA60(thread);
        result = WaitSema(_semaID);
        func_0018BAA0(thread);
    } else {
        result = PollSema(_semaID);
    }
    return result >= 0 ? D_0042B270 : D_0042B278;
}

igResult igPsx2Semaphore::vfunc84() {
    if (_semaID == -1) {
        return D_0042B278;
    }
    return WaitSema(_semaID) >= 0 ? D_0042B270 : D_0042B278;
}

igResult igPsx2Semaphore::vfunc80() {
    if (_semaID == -1) {
        return D_0042B278;
    }
    return iPollSema(_semaID) >= 0 ? D_0042B270 : D_0042B278;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __ct__17UnkPsx2OsServicesFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", __dt__17UnkPsx2OsServicesFv);

/* The static OS services object (vtable 0x45E430): constructor 0x18AC00 runs igOsServices's
   (0x185920, vtable 0x45E850), destructor 0x18AC40 runs 0x185940. The name is invented. */
class UnkPsx2OsServices : public igOsServices {
public:
    UnkPsx2OsServices();
    ~UnkPsx2OsServices();
};

UnkPsx2OsServices D_00470CC8;

/* Points D_00470B60 at the static OS services object the first time. */
extern "C" void func_0018ACA0() {
    if (!D_00470B60) {
        D_00470B60 = &D_00470CC8;
    }
}

/* Shuts the OS services object down through its slot 0x0C. */
extern "C" void func_0018ACD0() {
    if (D_00470B60) {
        D_00470B60->vfunc0C();
    }
}

extern "C" int func_0018AD10() {
    return 6;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AD20);

extern "C" void* _sbrk(int size);
/* Grows the heap by size, then pads the break up to the next 0x1000 boundary; -1 on failure. */
extern "C" void* func_0018ADF0(void* self, int size) {
    char* block = (char*)_sbrk(size);
    if (block != (char*)-1) {
        unsigned int offset = (unsigned int)block & 0xFFF;
        if (offset != 0) {
            int pad = 0x1000 - offset;
            if (_sbrk(pad) == (void*)-1) {
                return (void*)-1;
            }
            block += pad;
        }
    }
    return block;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018AE60);

bool igPsx2Thread::vfunc54(igThread* other) {
    return _threadID == ((igPsx2Thread*)other)->_threadID;
}

void igPsx2Thread::vfunc28() {
    unsigned short align = vfuncA0();
    _stack = func_00160BE0(this, _stackSize, align);
    _threadDoneSema->vfunc60(0);
}

void igPsx2Thread::vfuncD4() {
    _threadID = GetThreadId();
    func_00160D80(this, _stack);
    _stack = 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc58__12igPsx2ThreadFP8igThread);

extern "C" unsigned char D_0046E9C8; /* set once the kernel thread layer is up (hand: alch68) */
extern "C" void func_00260F10(int usec);

igResult igPsx2Thread::vfunc5C(unsigned long long usec) {
    if (D_0046E9C8) {
        func_00260F10((int)(usec / 1000000));
        return D_0042B270;
    }
    return D_0042B278;
}

void igPsx2Thread::vfunc60(void* result) {
    if (!_isMaster) {
        func_0018BAB0(this, result);
    }
}

igResult igPsx2Thread::vfunc6C() {
    SleepThread();
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncA8__12igPsx2ThreadFv);

igResult igPsx2Thread::vfunc64() {
    return WakeupThread(_threadID) < 0 ? D_0042B278 : D_0042B270;
}

igResult igPsx2Thread::vfuncB0() {
    return SuspendThread(_threadID) < 0 ? D_0042B278 : D_0042B270;
}

igResult igPsx2Thread::vfuncB8() {
    return ResumeThread(_threadID) < 0 ? D_0042B278 : D_0042B270;
}

igResult igPsx2Thread::vfuncC0(Priority priority) {
    if (!(igThread::vfuncC0(priority) == D_0042B270)) {
        return D_0042B278;
    }
    if (_threadID != -1) {
        return ChangeThreadPriority(_threadID, _priority / 2) < 0 ? D_0042B278 : D_0042B270;
    }
    return D_0042B270;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfuncAC__12igPsx2ThreadFv);

igResult igPsx2Thread::vfunc68() {
    return iWakeupThread(_threadID) < 0 ? D_0042B278 : D_0042B270;
}

igResult igPsx2Thread::vfuncB4() {
    return iSuspendThread(_threadID) < 0 ? D_0042B278 : D_0042B270;
}

igResult igPsx2Thread::vfuncBC() {
    return iResumeThread(_threadID) < 0 ? D_0042B278 : D_0042B270;
}

igResult igPsx2Thread::vfuncC4(Priority priority) {
    if (!(igThread::vfuncC0(priority) == D_0042B270)) {
        return D_0042B278;
    }
    if (_threadID != -1) {
        return iChangeThreadPriority(_threadID, _priority / 2) < 0 ? D_0042B278 : D_0042B270;
    }
    return D_0042B270;
}

/* The EE kernel's thread parameter block (CreateThread). */
struct Ps2ThreadParam {
    int status;
    void* entry;
    void* stack;
    int stackSize;
    void* gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};
extern "C" int CreateThread(Ps2ThreadParam* param);
extern "C" int StartThread(int id, void* arg);
extern "C" void func_0018AE60(void* arg);
extern "C" char D_00476670[];

/* Starts the thread: fails without a function or while running; creates the kernel thread at
   half the priority, registers it with the thread manager and starts it with this as argument. */
igResult igPsx2Thread::vfunc70() {
    if (!_function) {
        return D_0042B278;
    }
    if (vfunc78()) {
        return D_0042B278;
    }
    _isDeferred = true;
    _stopRequested = false;
    Ps2ThreadParam param;
    memset(&param, 0, sizeof(param));
    param.entry = (void*)func_0018AE60;
    param.stack = _stack;
    param.stackSize = _stackSize;
    param.initPriority = _priority / 2;
    param.gpReg = D_00476670;
    D_00470B30->vfunc58(this);
    _threadID = CreateThread(&param);
    if (_threadID < 0) {
        _threadID = -1;
        return D_0042B278;
    }
    if (_threadDoneSema->vfunc5C()) {
        _threadDoneSema->vfunc58();
    }
    _threadDoneSema->vfunc54();
    _threadID = StartThread(_threadID, this);
    if (_threadID == -1) {
        D_00470B30->vfunc5C(this);
        _threadDoneSema->vfunc58();
        return D_0042B278;
    }
    return D_0042B270;
}

bool igPsx2Thread::vfunc78() {
    bool running = false;
    if (_threadID != -1 && (ReferThreadStatus(_threadID, NULL) & 0xF)) {
        running = true;
    }
    return running;
}

igResult igPsx2Thread::vfunc74() {
    if (!_isMaster && vfunc78()) {
        return vfuncA8();
    }
    return D_0042B278;
}

/* Join: waits on _threadDoneSema and hands back the thread's result. */
igResult igPsx2Thread::vfunc9C(bool wait, void** result) {
    if (!_threadDoneSema->vfunc5C()) {
        return D_0042B278;
    }
    igResult status = _threadDoneSema->vfunc7C(wait);
    if (status != D_0042B278) {
        _threadDoneSema->vfunc74();
        *result = _result;
    }
    return status;
}

igResult igPsx2Thread::vfuncD8(int deferred) {
    if (!_isMaster) {
        _isDeferred = deferred == 1;
        return D_0042B270;
    }
    return D_0042B278;
}

void igPsx2Thread::vfuncDC() {
    if (_stopRequested) {
        func_0018BAB0(this, 0);
    }
}

extern "C" void func_0018BA60(igPsx2Thread* thread) {
    if (thread->_stopRequested) {
        func_0018BAB0(thread, NULL);
    }
    thread->_atStoppingPoint = true;
}

extern "C" void func_0018BAA0(igPsx2Thread* thread) {
    thread->_atStoppingPoint = false;
}

extern "C" void func_0018BAB0(igPsx2Thread* thread, void* result) {
    thread->_result = result;
    func_0018BB50(D_00470B30, thread);
}

igThread* igPsx2ThreadManager::vfunc54() {
    int priority;
    igThread* thread;
    int id;
    id = GetThreadId();
    priority = ChangeThreadPriority(id, 1);
    thread = (igThread*)func_0015ECA0(_threadList, igPsx2Thread_k_threadID, GetThreadId());
    ChangeThreadPriority(id, priority);
    return thread;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", func_0018BB50);

#ifdef NON_MATCHING
/* 10 diffs: registers (id s1 and index s0; the target has id s0 and index s1). See
   docs/hard-functions.md (alch136). */
void igPsx2ThreadManager::vfunc58(igThread* thread) {
    int priority;
    igNonRefCountedThreadList* list;
    int id;
    int index;
    thread->_refCount++;
    id = GetThreadId();
    priority = ChangeThreadPriority(id, 1);
    list = _threadList;
    index = list->getCount();
    if (index < list->getCapacity()) {
        list->_count++;
    } else {
        func_0013A480(list, index + 1, sizeof(igThread*));
    }
    ((igThread**)list->_data)[index] = thread;
    ChangeThreadPriority(id, priority);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", vfunc58__19igPsx2ThreadManagerFP8igThread);
#endif

/* Removes a thread from the manager's list, at raised thread priority. */
void igPsx2ThreadManager::vfunc5C(igThread* thread) {
    int priority;
    int id;
    int index;
    id = GetThreadId();
    priority = ChangeThreadPriority(id, 1);
    index = _threadList->find(thread);
    if (index >= 0) {
        func_0013AA20(_threadList, index);
    }
    ChangeThreadPriority(id, priority);
}

extern "C" igMemoryPool* func_0018BD60(int tag) {
    igMemoryPool* pool = func_00159600(tag);
    if (pool) {
        return pool;
    }
    return D_00470AA0;
}

extern "C" void* func_0018BD90(int size, int tag) {
    return func_0018BD60(tag)->alloc(size, 0x10);
}

extern "C" void func_0018BDD0(void* block, int tag) {
    func_0018BD60(tag)->vfuncF4(block);
}

/* Reallocates a block in the memory pool for tag. */
extern "C" void* func_0018BE10(void* block, unsigned int size, int tag) {
    return func_0018BD60(tag)->vfuncD8(block, size, 0x10);
}

igMetaObject* igPsx2ThreadManager::getMeta() {
    return _Meta;
}

igMetaObject* igPsx2Thread::getMeta() {
    return _Meta;
}

int igPsx2Thread::vfuncA0() {
    return 16;
}

int igPsx2Thread::vfuncA4() {
    return 16;
}

void igThread::vfunc2C() {
    if (!_userStack && _stack) {
        func_00160D80(this, _stack);
    }
}

void* igThread::vfunc80() {
    return _function;
}

void* igThread::vfunc88() {
    return _arg;
}

/* Sets a caller-owned stack (16-byte aligned) unless the thread is running; frees the old
   stack when the thread allocated it. */
igResult igThread::vfunc8C(void* stack, unsigned int stackSize) {
    if (!vfunc78()) {
        if ((unsigned int)stack & 0xF) {
            return D_0042B278;
        }
        if (!_userStack && _stack) {
            func_00160D80(this, _stack);
        }
        _stack = stack;
        _userStack = true;
        _stackSize = stackSize;
        return D_0042B270;
    }
    return D_0042B278;
}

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

igMetaObject* igPsx2Semaphore::getMeta() {
    return _Meta;
}

bool igPsx2Semaphore::vfunc5C() {
    return _semaID != -1;
}

void igPsx2Semaphore::vfunc2C() {
    if (vfunc5C()) {
        vfunc58();
    }
    igObject::vfunc2C();
}

igMetaObject* igPsx2Media::getMeta() {
    return _Meta;
}

igMetaObject* igPsx2LongTimer::getMeta() {
    return _Meta;
}

double igLongTimer::vfunc54() {
    long ticks = vfunc58();
    return (double)(ticks / 1000000000) + (double)(ticks % 1000000000) / 1000000000;
}

long igLongTimer::vfunc60() {
    if (_isStopped) {
        return _additionalTime;
    }
    return _additionalTime + vfunc8C() - _startTime;
}

double igLongTimer::vfunc5C() {
    long ticks = vfunc60();
    return (double)(ticks / 1000000000) + (double)(ticks % 1000000000) / 1000000000;
}

void igLongTimer::vfunc64() {
    if (_isStopped) {
        _isStopped = false;
        _startTime = vfunc8C();
    }
}

void igLongTimer::vfunc68() {
    if (!_isStopped) {
        _additionalTime += vfunc8C() - _startTime;
        _isStopped = true;
    }
}

void igLongTimer::vfunc6C() {
    _additionalTime = _resetTime;
    if (!_isStopped) {
        _startTime = vfunc8C();
    }
}

void igLongTimer::vfunc70() {
    _isStopped = true;
    _additionalTime = _resetTime;
}

void igLongTimer::vfunc74() {
    _isStopped = false;
    _additionalTime = _resetTime;
    _startTime = vfunc8C();
}

void igLongTimer::vfunc78(double seconds) {
    vfunc7C(1000000000 * seconds);
}

void igLongTimer::vfunc7C(long value) {
    _resetTime = value;
}

long igLongTimer::vfunc84() {
    return _resetTime;
}

double igLongTimer::vfunc80() {
    long ticks = vfunc84();
    return (double)(ticks / 1000000000) + (double)(ticks % 1000000000) / 1000000000;
}

bool igLongTimer::vfunc88() {
    return _isStopped;
}

igMetaObject* igPsx2IopRpcConnection::getMeta() {
    return _Meta;
}

igMetaObject* igPsx2Folder::getMeta() {
    return _Meta;
}

igMetaObject* igPsx2File::getMeta() {
    return _Meta;
}

void igPsx2File::vfunc28() {
    _prefix = D_00470C78;
}

igMetaObject* igPsx2CallStackTracer::getMeta() {
    return _Meta;
}

void igUnsignedIntListNoClean::vfunc44() {
}

igMetaObject* igStandardQueue::getMeta() {
    return _Meta;
}

igMetaObject* igStackMemoryPool::getMeta() {
    return _Meta;
}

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

igMetaObject* igProgramFile::getMeta() {
    return _Meta;
}

igMetaObject* igMallocMemoryPool::getMeta() {
    return _Meta;
}

void igMallocMemoryPool::vfunc28() {
    D_0046E9C4++;
    igMemoryPool::vfunc28();
}

void igMallocMemoryPool::vfunc2C() {
    D_0046E9C4--;
    igMemoryPool::vfunc2C();
}

void igMallocMemoryPool::vfunc74() {
}

void igMallocMemoryPool::vfunc78() {
    _isActive = false;
}

bool igMallocMemoryPool::vfunc7C() {
    return _isActive;
}

igResult igMallocMemoryPool::init(void* block, unsigned long size, bool arg) {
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

igMetaObject* igElfFile::getMeta() {
    return _Meta;
}

igMetaObject* igArenaMemoryPool::getMeta() {
    return _Meta;
}

int igArenaMemoryPool::vfunc138() {
    return 1;
}

igMetaObject* igVirtualCFuncMetaField::getMeta() {
    return _Meta;
}

igMetaField* igVirtualCFuncMetaField::vfunc54() {
    return D_0046F368;
}

igMetaObject* igUnsignedShortMetaField::getMeta() {
    return _Meta;
}

igMetaField* igUnsignedShortMetaField::vfunc54() {
    return D_0046F378;
}

igMetaObject* igUnsignedShortArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igUnsignedShortArrayMetaField::vfunc54() {
    return D_0046F388;
}

igMetaObject* igUnsignedLongMetaField::getMeta() {
    return _Meta;
}

igMetaField* igUnsignedLongMetaField::vfunc54() {
    return D_0046F3A0;
}

igMetaObject* igUnsignedLongArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igUnsignedLongArrayMetaField::vfunc54() {
    return D_0046F3B0;
}

igMetaObject* igUnsignedIntMetaField::getMeta() {
    return _Meta;
}

igMetaField* igUnsignedIntMetaField::vfunc54() {
    return D_0046F3C8;
}

igMetaObject* igUnsignedIntArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igUnsignedIntArrayMetaField::vfunc54() {
    return D_0046F3D8;
}

igMetaObject* igUnsignedCharMetaField::getMeta() {
    return _Meta;
}

igMetaField* igUnsignedCharMetaField::vfunc54() {
    return D_0046F3F0;
}

igMetaObject* igUnsignedCharArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igUnsignedCharArrayMetaField::vfunc54() {
    return D_0046F400;
}

igMetaObject* igThreadManager::getMeta() {
    return _Meta;
}

igMetaObject* igThread::getMeta() {
    return _Meta;
}

void igThread::vfunc28() {
    unsigned short align = vfuncA0();
    _stack = func_00160BE0(this, _stackSize, align);
}

igMetaObject* igSymbolTable::getMeta() {
    return _Meta;
}

igMetaObject* igStructMetaField::getMeta() {
    return _Meta;
}

igMetaField* igStructMetaField::vfunc54() {
    return D_0046F510;
}

igMetaObject* igStringTable::getMeta() {
    return _Meta;
}

igMetaObject* igStringRefList::getMeta() {
    return _Meta;
}

void igStringRefList::vfunc34() {
    vfunc44();
}

igMetaObject* igStringMetaField::getMeta() {
    return _Meta;
}

igMetaField* igStringMetaField::vfunc54() {
    return D_0046F588;
}

igMetaObject* igStringArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igStringArrayMetaField::vfunc54() {
    return D_0046F5B0;
}

igMetaObject* igShortMetaField::getMeta() {
    return _Meta;
}

igMetaField* igShortMetaField::vfunc54() {
    return D_0046F5C8;
}

igMetaObject* igShortArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igShortArrayMetaField::vfunc54() {
    return D_0046F5D8;
}

igMetaObject* igResource::getMeta() {
    return _Meta;
}

igMetaObject* igRegistry::getMeta() {
    return _Meta;
}

igMetaField* igRefMetaField::vfunc54() {
    return D_0046F6D8;
}

igMetaObject* igRawRefMetaField::getMeta() {
    return _Meta;
}

igMetaField* igRawRefMetaField::vfunc54() {
    return D_0046F6F8;
}

igMetaObject* igRawRefArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igRawRefArrayMetaField::vfunc54() {
    return D_0046F708;
}

igMetaObject* igQueue::getMeta() {
    return _Meta;
}

igMetaObject* igPluginHelper::getMeta() {
    return _Meta;
}

igMetaObject* igObjectRefMetaField::getMeta() {
    return _Meta;
}

igMetaField* igObjectRefMetaField::vfunc54() {
    return D_0046F798;
}

igMetaObject* igObjectRefArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igObjectRefArrayMetaField::vfunc54() {
    return D_0046F7C0;
}

igMetaObject* igMetaObject::getMeta() {
    return _Meta;
}

igMetaObject* igMemoryRefMetaField::getMeta() {
    return _Meta;
}

igMetaField* igMemoryRefMetaField::vfunc54() {
    return D_0046F9E0;
}

igMetaObject* igMemoryRefArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igMemoryRefArrayMetaField::vfunc54() {
    return D_0046FA40;
}

igMetaObject* igMemoryPoolInfo::getMeta() {
    return _Meta;
}

igMetaObject* igMemoryPoolContextInfo::getMeta() {
    return _Meta;
}

extern "C" igMetaObject* D_0046FAE8;

/* igNamedPoolTable's getMeta (vtable 0x460A00 slot 0x50): the class has no registered meta. */
igMetaObject* igNamedPoolTable::getMeta() {
    return D_0046FAE8;
}

#ifdef NON_MATCHING
igMetaObject* igMemoryFile::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__12igMemoryFileFv);
#endif

igMetaObject* igMemoryDictionary::getMeta() {
    return _Meta;
}

igMetaObject* igMediaFile::getMeta() {
    return _Meta;
}

igMetaObject* igLongMetaField::getMeta() {
    return _Meta;
}

igMetaField* igLongMetaField::vfunc54() {
    return D_0046FC30;
}

igMetaObject* igLongArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igLongArrayMetaField::vfunc54() {
    return D_0046FC40;
}

igMetaObject* igLocationTable::getMeta() {
    return _Meta;
}

igMetaObject* __internalObjectList::getMeta() {
    return _Meta;
}

igMetaObject* igIntMetaField::getMeta() {
    return _Meta;
}

igMetaObject* igIntArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igIntArrayMetaField::vfunc54() {
    return D_0046FCD8;
}

igMetaObject* igIGBFile::getMeta() {
    return _Meta;
}

igMetaObject* igFolder::getMeta() {
    return _Meta;
}

igRef<igStringRefList> igFolder::vfunc5C() {
    return NULL;
}

igRef<igStringRefList> igFolder::vfunc60() {
    return NULL;
}

igMetaObject* igFloatMetaField::getMeta() {
    return _Meta;
}

igMetaField* igFloatMetaField::vfunc54() {
    return D_0046FF28;
}

igMetaObject* igFloatArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igFloatArrayMetaField::vfunc54() {
    return D_0046FF38;
}

#ifdef NON_MATCHING
igMetaObject* igFile::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1169E0", getMeta__6igFileFv);
#endif

igMetaObject* igExternalInfoEntry::getMeta() {
    return _Meta;
}

igMetaObject* igExternalIndexedEntry::getMeta() {
    return _Meta;
}

igMetaObject* igExternalDirEntry::getMeta() {
    return _Meta;
}

igMetaObject* igEventTracker::getMeta() {
    return _Meta;
}

igMetaObject* igEnumMetaField::getMeta() {
    return _Meta;
}

igMetaField* igEnumMetaField::vfunc54() {
    return D_00470140;
}

igMetaObject* igEnumArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igEnumArrayMetaField::vfunc54() {
    return D_00470158;
}

igMetaObject* igDriverDatabase::getMeta() {
    return _Meta;
}

igMetaObject* igDoubleMetaField::getMeta() {
    return _Meta;
}

igMetaField* igDoubleMetaField::vfunc54() {
    return D_004701E0;
}

igMetaObject* igDoubleArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igDoubleArrayMetaField::vfunc54() {
    return D_004701F0;
}

igMetaObject* igDirectory::getMeta() {
    return _Meta;
}

igMetaObject* igCharMetaField::getMeta() {
    return _Meta;
}

igMetaField* igCharMetaField::vfunc54() {
    return D_00470450;
}

igMetaObject* igCharArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igCharArrayMetaField::vfunc54() {
    return D_00470460;
}

igMetaObject* igCallStackTracer::getMeta() {
    return _Meta;
}

igMetaObject* igCallStackTable::getMeta() {
    return _Meta;
}

igMetaObject* igBoolMetaField::getMeta() {
    return _Meta;
}

igMetaField* igBoolMetaField::vfunc54() {
    return D_004704A8;
}

igMetaObject* igBoolArrayMetaField::getMeta() {
    return _Meta;
}

igMetaField* igBoolArrayMetaField::vfunc54() {
    return D_004704B8;
}

igMetaObject* igAliasMemoryPool::getMeta() {
    return _Meta;
}

int igAliasMemoryPool::vfunc138() {
    return 1;
}

igMetaObject* igLongTimer::getMeta() {
    return _Meta;
}

igMetaObject* igTimer::getMeta() {
    return _Meta;
}

igMetaObject* igMedia::getMeta() {
    return _Meta;
}

igMetaObject* igSemaphore::getMeta() {
    return _Meta;
}

void igSemaphore::vfunc2C() {
    igObject::vfunc2C();
}

igMetaObject* igMemoryDescriptorMetaField::getMeta() {
    return _Meta;
}

igMetaField* igMemoryDescriptorMetaField::vfunc54() {
    return D_00470788;
}

igMetaObject* igCompoundMetaField::getMeta() {
    return _Meta;
}

igMetaObject* igContextList::getMeta() {
    return _Meta;
}

igMetaObject* igContextExtInfo::getMeta() {
    return _Meta;
}

igMetaObject* igContextExtInfoList::getMeta() {
    return _Meta;
}

igMetaObject* igContextExtList::getMeta() {
    return _Meta;
}

igMetaObject* igCharListNoClean::getMeta() {
    return _Meta;
}

void igCharListNoClean::vfunc44() {
}

igMetaObject* igCharList::getMeta() {
    return _Meta;
}

igMetaObject* igIntListNoClean::getMeta() {
    return _Meta;
}

void igIntListNoClean::vfunc44() {
}

igMetaObject* igIntList::getMeta() {
    return _Meta;
}

igMetaObject* igLongList::getMeta() {
    return _Meta;
}

igMetaObject* igUnsignedIntListNoClean::getMeta() {
    return _Meta;
}

igMetaObject* igUnsignedIntList::getMeta() {
    return _Meta;
}

igMetaObject* igUnsignedShortList::getMeta() {
    return _Meta;
}

igMetaObject* igShortList::getMeta() {
    return _Meta;
}

igMetaObject* igShortListList::getMeta() {
    return _Meta;
}

igMetaObject* igUnsignedCharList::getMeta() {
    return _Meta;
}

igMetaObject* igFloatList::getMeta() {
    return _Meta;
}

igMetaObject* igDoubleList::getMeta() {
    return _Meta;
}

igMetaObject* igPointerList::getMeta() {
    return _Meta;
}

igMetaObject* igMetaObjectList::getMeta() {
    return _Meta;
}

igMetaObject* igMetaFieldList::getMeta() {
    return _Meta;
}

igMetaObject* igIntListList::getMeta() {
    return _Meta;
}

igMetaObject* igStringRefListList::getMeta() {
    return _Meta;
}

igMetaObject* igDependencyMetaField::getMeta() {
    return _Meta;
}

igMetaField* igDependencyMetaField::vfunc54() {
    return D_004702C8;
}

igMetaObject* igDirectoryList::getMeta() {
    return _Meta;
}

igMetaObject* igErrorHandler::getMeta() {
    return _Meta;
}

igMetaObject* igInfoList::getMeta() {
    return _Meta;
}

igMetaObject* igLibraryList::getMeta() {
    return _Meta;
}

igMetaObject* igMediaList::getMeta() {
    return _Meta;
}

igMetaObject* igMemoryFileEntry::getMeta() {
    return _Meta;
}

igMetaObject* igMemoryFileEntryList::getMeta() {
    return _Meta;
}

igMetaObject* igMemoryPoolInfoList::getMeta() {
    return _Meta;
}

igMetaObject* igMetaEnum::getMeta() {
    return _Meta;
}

igMetaObject* igNamedObjectList::getMeta() {
    return _Meta;
}

igMetaObject* igObjectStringMap::getMeta() {
    return _Meta;
}

igMetaObject* igPluginRepository::getMeta() {
    return _Meta;
}

igMetaObject* igPluginRepositoryList::getMeta() {
    return _Meta;
}

igMetaObject* igRegistryValue::getMeta() {
    return _Meta;
}

igMetaObject* igRegistryValueList::getMeta() {
    return _Meta;
}

igMetaObject* igStringObj::getMeta() {
    return _Meta;
}

igMetaObject* igStringObjList::getMeta() {
    return _Meta;
}

igMetaObject* igThreadList::getMeta() {
    return _Meta;
}

igMetaObject* igNonRefCountedThreadList::getMeta() {
    return _Meta;
}
