/* Hand-written (lane alch1): the ark core is not a registered class. Its fields are named from
   their uses; the rest of the layout is unknown. */
#ifndef ALCHEMY_IGARKCORE_H
#define ALCHEMY_IGARKCORE_H

#include "alchemy/igMetaObject.h"

class igArkCore {
public:
    unsigned char _unknown00[0x34];
    igMemoryPool* _metaObjectPool; /* 0x34 func_00120590 makes placeholder metas in it */
    unsigned char _unknown38[0x390 - 0x38];
    int _vTablePointerOffset; /* 0x390 where an instance keeps its vtable pointer */
};

/* The ark core (0x470908, in alchemy_1169E0's .bss). */
extern "C" igArkCore* D_00470908;

/* Makes a placeholder igMetaObject for a class not registered yet (0x120590). */
extern "C" igMetaObject* func_00120590(igMemoryPool* pool);

#endif
