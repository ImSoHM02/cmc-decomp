#ifndef ALCHEMY_IGOSSERVICES_H
#define ALCHEMY_IGOSSERVICES_H

#include "alchemy/igObject.h"

/* hand: sig30. The OS services object D_00470B60 points to: the static 8-byte object at 0x470CC8
   (vtable 0x45E430, base vtable 0x45E850, constructor 0x18AC00, destructor 0x18AC40), set lazily by
   func_0018ACA0. The name is invented. Slots are typed from their callers only; the placeholders
   keep the vtable layout and have no known caller. */
class igOsServices {
public:
    virtual void vfunc08();                                         /* 0x08 placeholder */
    virtual void vfunc0C();                                         /* 0x0C shutdown (func_0018ACD0) */
    virtual void* vfunc10(unsigned int size);                       /* 0x10 allocate (func_001505C0 falls back to malloc) */
    virtual void* vfunc14(unsigned int size, unsigned int alignment); /* 0x14 aligned allocate (igArenaMemoryPool 0x08: 0x200, 4) */
    virtual void* vfunc18(void* block, unsigned int size);         /* 0x18 reallocate (igMallocMemoryPool 0xD4, igArenaMemoryPool 0x1A0) */
    virtual void vfunc1C();                                         /* 0x1C placeholder */
    virtual void vfunc20(void* block);                              /* 0x20 free (func_00150630 falls back to free) */
    virtual void vfunc24();                                         /* 0x24 placeholder */
    virtual void* vfunc28(void* address, int size);                 /* 0x28 map pages; -1 on failure (igArenaMemoryPool 0x188, func_00156F10) */
    virtual igResult vfunc2C(void* address, int size);              /* 0x2C unmap pages (igArenaMemoryPool 0x18C, func_001575E0) */
    virtual int vfunc30();                                          /* 0x30 slot 0x78 with 0, -1 when that gives 0; igArenaMemoryPool 0x190's tail call; avname6: read as the heap's current top (break): 0x78 acts like sbrk (func_00185D60 shrinks the top with 0x78(-size)), but 0x78's body is not in C yet, so unnamed */
    virtual void vfunc34();                                         /* 0x34 placeholder */
    virtual int vfunc38();                                          /* 0x38 page size: callers mask with ~(size - 1) */
    virtual void vfunc3C();                                         /* 0x3C placeholder */
    virtual void vfunc40();                                         /* 0x40 placeholder */
    virtual void vfunc44();                                         /* 0x44 placeholder */
    virtual void vfunc48(void* out);                                /* 0x48 fills a caller's stack record (func_00171D80, func_00178860) */
    virtual unsigned int vfunc4C(void* block);                      /* 0x4C usable size of a block (igMallocMemoryPool alloc, 0xC4, 0xE4, 0xEC) */
    virtual igResult vfunc50(int mode, void* address, int size);   /* 0x50 per-page work over an address range (func_00185FE0); slot 0x7C calls it with 1 */
    virtual bool vfunc54(unsigned int address, int size);           /* 0x54 range test before mapping (func_00185BA0, alch341) */
    virtual int vfunc58(int size);                                  /* 0x58 maps size bytes anywhere, -1 on failure (func_00185BA0, alch341) */
    virtual void vfunc5C();                                         /* 0x5C placeholder */
    virtual void vfunc60();                                         /* 0x60 placeholder */
    virtual void vfunc64();                                         /* 0x64 placeholder */
    virtual int vfunc68(int arg, int* first, int* second);         /* 0x68 sets both outputs to -1 and returns 1 */
    virtual void vfunc6C();                                         /* 0x6C placeholder */
    virtual void vfunc70();                                         /* 0x70 placeholder */
    virtual void vfunc74();                                         /* 0x74 (func_001592A0, after func_00164260) */
    virtual int vfunc78(int arg);                                   /* 0x78 slot 0x30 calls it with 0; 0 there means -1 (alch240) */
    virtual igResult vfunc7C(void* address, int size);             /* 0x7C slot 0x50 with mode 1 (func_001869F0, alch254) */
    virtual void* vfunc80(unsigned int size);                       /* 0x80 forwards to slot 0x10 */
    virtual void vfunc84(void* block);                              /* 0x84 forwards to slot 0x20 */
};

extern igOsServices* D_00470B60;

#endif
