/* hand: alch4 */
#ifndef ALCHEMY_IGTOBJECTLIST_H
#define ALCHEMY_IGTOBJECTLIST_H

#include "alchemy/igObjectList.h"

/* The typed object list: the unregistered template between igObjectList and each igXList
   of counted references (vtable 0x464D80 for igEventProducer, 0x464C00 for igController,
   0x45E0F0 for igImageMipMap...). The class name is invented (twins1 ruling). Its one slot,
   0x58, returns the element class's meta-object (0x191170, 0x191160); T must be complete
   where the instance's vtable is emitted. */
template <class T> class igTObjectList : public igObjectList {
public:
    igMetaObject* vfunc58() { return T::_Meta; }
};

#endif
