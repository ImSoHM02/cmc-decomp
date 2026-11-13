#include "common.h"
typedef struct ThrowContext {
    const char* type;
    void* object;
    void* destructor;
    void* unkC;
    void* unk10;
    int unk14;
    int unk18;
    char pad1C[0x200 - 0x1C];
    __int128 unk200;
    char pad210[0x10];
    unsigned int unk220;
    unsigned int unk224;
    int unk228;
    int unk22C;
    int unk230;
    unsigned int unk234;
} ThrowContext;
// One entry of the exception index: a code range and its table (inline when bit 0 of size is set).
typedef struct IndexEntry {
    unsigned int start;
    unsigned int size;
    unsigned int table;
} IndexEntry;
typedef struct ExceptionRange {
    char* unk0;
    const unsigned char* table;
    const unsigned char* action;
    IndexEntry* indexBegin;
    IndexEntry* indexEnd;
    int unk14;
} ExceptionRange;
extern "C" int func_00102450(ExceptionRange* range, void* pc);
extern "C" const unsigned char* func_00102400(const unsigned char* p);
extern "C" void func_00102140(void* pc, ExceptionRange* range);
// The catch record a handler finds at its frame offset.
typedef struct CatchInfo {
    void* object;
    const char* type;
    void* destructor;
    void* unkC;
    void* unk10;
} CatchInfo;

extern "C" void func_001009C0(void);
extern "C" void* func_001013D0(ThrowContext* ctx, ExceptionRange* range);
// A handler's record in the exception table: a 32-bit type offset, then two packed numbers.
typedef struct HandlerRecord {
    int typeOffset;
    unsigned int target;
    int catchOffset;
} HandlerRecord;
extern "C" const unsigned char* func_00100E30(ThrowContext* ctx, ExceptionRange* range, long long* adjust);
extern "C" const unsigned char* func_00100BC0(const unsigned char* p, int* out);
extern "C" const unsigned char* func_00100B20(const unsigned char* p, unsigned int* out);
extern "C" void func_001015A0(ThrowContext* ctx, ExceptionRange* range, const unsigned char* handler);
extern "C" void func_00102310(ThrowContext* ctx, ExceptionRange* range, char* target);
extern "C" void func_00102470(ThrowContext* ctx, ExceptionRange* range);
typedef struct RuntimeException { void* vtable; } RuntimeException;
// The thrown classes (type names from the image's strings: std::exception, std::bad_alloc).
namespace std {
class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char* what() const;
};
class bad_alloc : public exception {
public:
    bad_alloc() {}
    virtual ~bad_alloc() {}
    virtual const char* what() const;
};
}
extern "C" char D_00425198[];
extern "C" char D_00425218[];
extern "C" char D_004251B0[];
extern "C" char D_00425230[];
extern "C" char D_0045BC30[];
extern "C" char D_0045BC40[];
extern "C" void (*D_003EC700)(void);
extern "C" signed char D_003EC708;
extern "C" void* malloc(unsigned int size);
extern "C" void __throw(const char* type, void* object, void* destructor);
extern "C" RuntimeException* func_001005F0(RuntimeException* self, int flags);
extern "C" RuntimeException* func_00100530(RuntimeException* self, int flags);
extern "C" const unsigned char* func_00100B20(const unsigned char* p, unsigned int* out);
extern "C" void (*D_003EC718)(void);
extern "C" void (*D_003EC710)(void);
extern "C" void abort(void);
extern "C" void free(void* p);
extern "C" {
int dpcmp(double a, double b);
typedef void (*VoidFunc)(void);
typedef struct GlobalDestructorEntry {
    struct GlobalDestructorEntry* next;
    void (*destructor)(void* object, int flags);
    void* object;
} GlobalDestructorEntry;
extern GlobalDestructorEntry* D_0046EB00;
extern char D_004253F8[];
extern char D_0046E620[];
extern VoidFunc D_0045BBD0[];
extern VoidFunc D_0045BC20[];
void func_00100A40(void);
void func_00100AC0(VoidFunc* begin, VoidFunc* end, void* begin2, void* end2);
}

extern "C" double _d_utod(unsigned int x) {
    unsigned long long v = x;
    double d;
    if ((long long)v > 0) {
        return (double)(long long)v;
    }
    d = (double)(long long)((v >> 1) | (v & 1));
    return d + d;
}

extern "C" int _dpfne(double a, double b) { return dpcmp(a, b) != 0; }

extern "C" int _dpflt(double a, double b) { return dpcmp(a, b) < 0; }

extern "C" int _dpfle(double a, double b) { return dpcmp(a, b) <= 0; }

extern "C" int _dpfgt(double a, double b) { return dpcmp(a, b) > 0; }

extern "C" int _dpfge(double a, double b) { return dpcmp(a, b) >= 0; }

typedef struct ArrayHeader {
    unsigned int size;
    unsigned int count;
    int pad08[2];
} ArrayHeader;
typedef void (*ArrayDestructor)(void* object, int flags);
typedef void (*ArrayDelete)(void* block);
typedef void (*ArraySizedDelete)(void* block, unsigned int size);

#ifdef NON_MATCHING
// docs/hard-functions.md (cw/runtime): the nop after the loop and register order.
extern "C" void func_00100110(void* array, ArrayDestructor destructor, void* dealloc, int sized) {
    unsigned int i;
    char* p;
    unsigned int count;
    unsigned int size;
    ArrayHeader* header;
    if (array != 0) {
        size = ((ArrayHeader*)array - 1)->size;
        count = ((ArrayHeader*)array - 1)->count;
        header = (ArrayHeader*)array - 1;
        if (destructor != 0) {
            p = (char*)array + count * size;
            for (i = 0; i < count; i++) {
                p -= size;
                destructor(p, -1);
            }
        }
        if (dealloc != 0) {
            if (sized) {
                ((ArraySizedDelete)dealloc)(header, (unsigned long long)(count * size) + sizeof(ArrayHeader));
            } else {
                ((ArrayDelete)dealloc)(header);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100110);
#endif

#ifdef NON_MATCHING
// docs/hard-functions.md (cw/runtime): the nop after the loop.
extern "C" void __destroy_arr(void* array, ArrayDestructor destructor, unsigned int size, unsigned int count) {
    char* p;
    for (p = (char*)array + size * count; count != 0; count--) {
        p -= size;
        destructor(p, -1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", __destroy_arr);
#endif

typedef void (*ArrayConstructor)(void* object, int flags);
struct ArrayConstructCleanup {
    char* base;
    unsigned int elemSize;
    unsigned int elemCount;
    void (*elemDestructor)(void*, int);
    unsigned int constructed;
    ArrayConstructCleanup(char* a, unsigned int s, unsigned int n, void (*d)(void*, int))
        : base(a), elemSize(s), elemCount(n), elemDestructor(d), constructed(elemCount) {}
    ~ArrayConstructCleanup() {
        if (constructed < elemCount && elemDestructor != 0) {
            char* p = base + elemSize * constructed;
            while (constructed != 0) {
                p -= elemSize;
                elemDestructor(p, -1);
                constructed--;
            }
        }
    }
};

#ifdef NON_MATCHING
// docs/hard-functions.md (cw/runtime): base/size registers and the loop nops.
extern "C" void __construct_array(void* array, ArrayConstructor constructor, void (*destructor)(void*, int), unsigned int size, unsigned int count) {
    ArrayConstructCleanup cleanup((char*)array, size, count, destructor);
    char* p = (char*)array;
    for (cleanup.constructed = 0; cleanup.constructed < count; cleanup.constructed++) {
        constructor(p, 1);
        p += size;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", __construct_array);
#endif

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001003A0);

#ifdef NON_MATCHING
// docs/hard-functions.md (cw/runtime): landing-pad layout of the exception specification.
void operator delete(void* p) throw() { free(p); }
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", __dl__FPv);
#endif

extern "C" RuntimeException* func_00100530(RuntimeException* self, int flags) {
    if (self != 0) {
        self->vtable = D_0045BC20;
        if ((short)flags > 0) {
            operator delete(self);
        }
    }
    return self;
}

extern "C" const char* func_00100580(void) { return D_00425198; }

#ifdef NON_MATCHING
// docs/hard-functions.md (cw/runtime): landing-pad layout; throws std::bad_alloc.
extern "C" void func_00100590(void) throw(std::bad_alloc) {
    RuntimeException e;
    e.vtable = D_0045BC30;
    __throw(D_004251B0, &e, (void*)func_001005F0);
}
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100590);
#endif

#ifdef NON_MATCHING
extern "C" RuntimeException* func_001005F0(RuntimeException* self, int flags) {
    if (self != 0) {
        self->vtable = D_0045BC30;
        if (self != 0) {
            self->vtable = D_0045BC20;
        }
        if ((short)flags > 0) {
            operator delete(self);
        }
    }
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001005F0);
#endif

extern "C" const char* func_00100650(void) { return D_00425218; }

#ifdef NON_MATCHING
// docs/hard-functions.md (cw/runtime): operator new; loop entry jump and the $fp frame.
extern "C" void* __nw__FUi(unsigned int size) {
    void* p;
    if (size == 0) {
        size = 1;
    }
    for (;;) {
        p = malloc(size);
        if (p != 0) {
            return p;
        }
        if (D_003EC700 != 0) {
            D_003EC700();
        } else if (D_003EC708 != 0) {
            RuntimeException e;
            e.vtable = D_0045BC30;
            __throw(D_00425230, &e, (void*)func_001005F0);
        } else {
            return 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", __nw__FUi);
#endif

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100720);

extern "C" void func_00100990(void) { D_003EC718(); }

extern "C" void func_001009C0(void) { D_003EC710(); }

extern "C" void func_001009F0(void) { D_003EC710(); }

extern "C" void func_00100A20(void) { abort(); }

extern "C" void func_00100A40(void) {
    GlobalDestructorEntry* entry;
    while ((entry = D_0046EB00) != 0) {
        D_0046EB00 = entry->next;
        entry->destructor(entry->object, -1);
    }
}

extern "C" void* __register_global_object(void* object, void (*destructor)(void*, int), GlobalDestructorEntry* entry) {
    entry->next = D_0046EB00;
    entry->destructor = destructor;
    entry->object = object;
    D_0046EB00 = entry;
    return object;
}

extern "C" void func_00100AC0(VoidFunc* begin, VoidFunc* end, void* begin2, void* end2) {
    VoidFunc* p;
    for (p = begin; p < end; p++) {
        (*p)();
    }
}

extern "C" const unsigned char* func_00100B20(const unsigned char* p, unsigned int* out) {
    unsigned int c = p[0];
    unsigned int b1;
    unsigned int b2;
    if (!(c & 1)) {
        *out = c >> 1;
        return p + 1;
    }
    b1 = p[1];
    if (!(c & 2)) {
        *out = ((c >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if (!(c & 4)) {
        *out = ((c >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    *out = ((c >> 3) << 24) | (b1 << 16) | (b2 << 8) | p[3];
    return p + 4;
}

extern "C" const unsigned char* func_00100BC0(const unsigned char* p, int* out) {
    int c = (signed char)p[0];
    unsigned int b1;
    unsigned int b2;
    if (!(c & 1)) {
        *out = c >> 1;
        return p + 1;
    }
    b1 = p[1];
    if (!(c & 2)) {
        *out = ((c >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if (!(c & 4)) {
        *out = ((c >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    *out = ((c >> 3) << 24) | (b1 << 16) | (b2 << 8) | p[3];
    return p + 4;
}

typedef struct DestroyRecord {
    void* object;
    int _4;
    void (*destructor)(void* object, int flags);
} DestroyRecord;
extern "C" void func_00100C60(DestroyRecord* record) {
    if (record->object != 0 && record->destructor != 0) {
        record->destructor(record->object, -1);
    }
}

#ifdef NON_MATCHING
// docs/hard-functions.md (cw/runtime): the handler record's stores and the 8-byte adjustment.
// Called by __throw with the thrown object's context: finds the handler, fills its catch record
// and jumps to it.
extern "C" void func_00100CA0(ThrowContext* ctx) {
    ExceptionRange range;
    HandlerRecord record;
    long long adjust;
    long long offset;
    const unsigned char* handler;
    const unsigned char* p;
    CatchInfo* info;
    func_00102140(ctx->unk10, &range);
    if (range.table == 0) {
        func_001009C0();
    }
    func_00102470(ctx, &range);
    if (ctx->type == 0) {
        ctx->unkC = func_001013D0(ctx, &range);
    } else {
        ctx->unkC = 0;
    }
    handler = func_00100E30(ctx, &range, &adjust);
    record.typeOffset = handler[1] | (handler[2] << 8) | (handler[3] << 16) | (handler[4] << 24);
    p = func_00100B20(handler + 5, &record.target);
    func_00100BC0(p, &record.catchOffset);
    func_001015A0(ctx, &range, handler);
    info = (CatchInfo*)(ctx->unk18 + record.catchOffset);
    info->object = ctx->object;
    info->type = ctx->type;
    info->destructor = ctx->destructor;
    offset = adjust;
    if (*ctx->type == '*') {
        info->unkC = &info->unk10;
        info->unk10 = (void*)(*(int*)ctx->object + (int)offset);
    } else {
        info->unkC = (char*)ctx->object + offset;
    }
    func_00102310(ctx, &range, range.unk0 + record.target);
}
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100CA0);
#endif

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00100E30);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", __unexpected);

#ifdef NON_MATCHING
extern "C" RuntimeException* func_00101370(RuntimeException* self, int flags) {
    if (self != 0) {
        self->vtable = D_0045BC40;
        if (self != 0) {
            self->vtable = D_0045BC20;
        }
        if ((short)flags > 0) {
            operator delete(self);
        }
    }
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00101370);
#endif

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001013D0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_001015A0);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00101E20);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102140);

extern "C" const char* func_00102300(void) { return D_004253F8; }

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102310);

INCLUDE_ASM("asm/nonmatchings/cw/runtime", __throw);

extern "C" const unsigned char* func_00102400(const unsigned char* p) {
    unsigned int value;
    int more = (signed char)p[0] & 0x40;
    p = func_00100B20(p + 1, &value);
    p = func_00100B20(p, &value);
    if (more) {
        p = func_00100B20(p, &value);
    }
    return p;
}

extern "C" int func_00102450(ExceptionRange* range, void* pc) {
    range->indexBegin = (IndexEntry*)D_0046E620;
    range->indexEnd = (IndexEntry*)D_0046E620;
    return 1;
}

extern "C" void func_00102470(ThrowContext* ctx, ExceptionRange* range) {
    const unsigned char* p = range->table;
    int more = (signed char)p[0] & 0x40;
    ctx->unk230 = (signed char)p[0] & 0x20;
    ctx->unk22C = (signed char)p[0] & 0x10;
    ctx->unk228 = (signed char)p[0] & 0xF;
    p = func_00100B20(p + 1, &ctx->unk220);
    p = func_00100B20(p, &ctx->unk224);
    if (ctx->unk230 != 0) {
        ctx->unk18 = (int)ctx->unk200;
    } else {
        ctx->unk18 = ctx->unk14;
    }
    if (more) {
        func_00100B20(p, &ctx->unk234);
    } else {
        ctx->unk234 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/cw/runtime", func_00102520);
