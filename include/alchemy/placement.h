#ifndef ALCHEMY_PLACEMENT_H
#define ALCHEMY_PLACEMENT_H

/* Placement array new. `new (&local) T[n]()` value-initialises the elements in place; MWCC 3.0b52
   clears a POD array that way with a null-tested byte loop (lane clear2), the clear seen before
   the element stores of several Alchemy functions. */
inline void* operator new[](size_t, void* place) {
    return place;
}

#endif
