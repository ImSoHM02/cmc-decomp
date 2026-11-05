#ifndef GAME_IGREF_H
#define GAME_IGREF_H

/* Alchemy's reference-counted pointer and its class-registration interface, as the game's
 * module files (game_340C20, game_3D4F40) use them. The count is the low 23 bits of
 * igObject's word at 0x04; when it reaches zero the object goes to func_0015F5D0.
 * The real Alchemy names of these helpers are not in the binary. */

#include "alchemy/igMetaObject.h"
#include "alchemy/igMetaField.h"

#ifndef NULL
#define NULL 0
#endif

extern "C" void func_0015F5D0(igObject *object);

template <class T> class igRef {
public:
    T *_ptr;

    /* Inline helpers that take the object as an argument: MWCC re-reads the pointer of a
     * temporary whose address escaped (func_00340CA0's first release) and keeps the one of a
     * local in a register, which a body reading _ptr directly does not reproduce. */
    static void addRef(igObject *object) { object->_refCount++; }
    static void release(igObject *object) {
        object->_refCount--;
        if ((object->_refCount & 0x7FFFFF) == 0) {
            func_0015F5D0(object);
        }
    }

    /* Takes over a reference the caller already holds (game_32E630's local references). */
    explicit igRef(T *object) : _ptr(object) {}

    igRef(const igRef &other) : _ptr(other._ptr) {
        if (_ptr != NULL) {
            addRef(_ptr);
        }
    }
    ~igRef() {
        if (_ptr != NULL) {
            release(_ptr);
        }
    }

    /* Adds the new reference before releasing the old one (game_32E630's setters). */
    igRef &operator=(const igRef &other) {
        T *object = other._ptr;
        if (object != NULL) {
            addRef(object);
        }
        if (_ptr != NULL) {
            release(_ptr);
        }
        _ptr = object;
        return *this;
    }

    /* Takes over a reference the caller already holds. */
    igRef &operator=(T *object) {
        if (_ptr != NULL) {
            release(_ptr);
        }
        _ptr = object;
        return *this;
    }

    T *operator->() const { return _ptr; }
};

typedef igRef<igMetaObject> igMetaObjectRef;

/* The callbacks a class registration passes to the register routine. */
typedef igMetaObjectRef (*igArkRegisterFunc)(void);
typedef igMetaObject *(*igGetMetaFunc)(void);
typedef void *(*igInstantiateVtableFunc)(void);
typedef void (*igRegisterFieldsFunc)(void);

extern "C" {

/* The register routine: returns the class's meta object and stores it in *meta. */
igMetaObjectRef func_0015E830(int isAbstract, igMetaObject **meta, igArkRegisterFunc parentRegister,
                              igGetMetaFunc parentMeta, igGetMetaFunc getMeta, const char *name,
                              int size, igInstantiateVtableFunc instantiate, void *unk8,
                              igRegisterFieldsFunc registerFields, void (*unk18)(void),
                              igGetMetaFunc *dependencies);
/* Queues a class's registration function for the ark core. */
void func_0015E780(igArkRegisterFunc registerFunc);
/* Field setup: the class's field count so far, then its new fields from their type getters,
 * then each new field's name, index storage and byte offset. */
int func_0015E070(igMetaObject *meta);
void func_0015DB70(igMetaObject *meta, igGetMetaFunc *types, int count);
void func_0015DBF0(igMetaObject *meta, const char **names, int **indices, int *offsets, int base);
igMetaField *func_0015DB30(igMetaObject *meta, int index);

}

#endif
