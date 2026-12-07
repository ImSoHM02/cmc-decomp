/* Alchemy math helpers seen inlined in the math code, and Alchemy math functions the game calls (hand). */
#ifndef ALCHEMY_IGMATH_H
#define ALCHEMY_IGMATH_H

#include "alchemy/igTypes.h"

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

/* Determinants in the form of Richard Carling's "Matrix Inversion", Graphics Gems I (1990); see CREDITS.md: the 4x4 determinant 0x1DB640 expands
   row 0 through 3x3 determinants of columns, each through 2x2 ones (a * d - b * c). */
inline float igDet2x2(float a, float b, float c, float d) {
    return a * d - b * c;
}

inline float igDet3x3(float a1, float a2, float a3, float b1, float b2, float b3,
                      float c1, float c2, float c3) {
    return a1 * igDet2x2(b2, b3, c2, c3) - b1 * igDet2x2(a2, a3, c2, c3)
         + c1 * igDet2x2(a2, a3, b2, b3);
}

/* hand. Squared length of three components passed by value (the sphere transform
   0x1D6E20 takes the three row lengths through it: the by-value parameters number the row
   elements in the original's order). */
inline float igLengthSquared(float x, float y, float z) {
    return x * x + y * y + z * z;
}

extern "C" {
/* A rotation matrix from three angles, with the constant last row and column (alchemy_1C9820). */
void ig_matrix44f_make_rotation_angles(igMatrix44f* matrix, float x, float y, float z);
/* A perspective projection from fields of view (alchemy_1C9820). */
void ig_matrix44f_make_perspective(igMatrix44f* matrix, float fovX, float fovY, float aspect, float nearZ, float farZ);
}

#endif
