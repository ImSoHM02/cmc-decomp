/* hand: alch4 */
#ifndef ALCHEMY_IGTDATALIST_H
#define ALCHEMY_IGTDATALIST_H

#include "alchemy/igDataList.h"

/* The typed data list: the unregistered template between igDataList and each typed list
   (igIntList, igVec3fList...; igObjectList and igNonRefCountedObjectList share the
   igObject* instance, vtable 0x45E210). The class name is invented (twins1 ruling); the
   vtables show one instance per element type: slot 0x44 grows the list by one element when
   there is room (0x10FC20 for igObject*), slot 0x54 returns the element size (0x116480).
   MWCC emits an instance's vtable and members, weak, in every file that needs them; the
   original linker kept the first copy (docs/game-engine.md 2.1). */

extern "C" void func_0013A370(igDataList* list, int index, int size);

template <class T> class igTDataList : public igDataList {
public:
    void vfunc44() {
        if (_count < _capacity) {
            func_0013A370(this, _count, sizeof(T));
        }
    }
    int vfunc54() { return sizeof(T); }
};

#endif
