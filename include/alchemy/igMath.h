/* Alchemy math helpers seen inlined in the math code (alch75). */
#ifndef ALCHEMY_IGMATH_H
#define ALCHEMY_IGMATH_H

/* Absolute value of a float: the sign bit is cleared through memory
   (byte 3 of a stack slot: and ~0x80, or (0 & 1) << 7). */
union igFloatBits {
    float f;
    struct {
        unsigned int mantissa : 23;
        unsigned int exponent : 8;
        unsigned int sign : 1;
    } bits;
};

inline float igFabs(float x) {
    igFloatBits u;
    u.f = x;
    u.bits.sign = 0;
    return u.f;
}

#endif
