/* Minimal C library declarations for the imported C libraries (zlib, libpng) and the game.
 * C linkage in C++ as well, as in a C library header: the game calls plain `sqrt`. */
#ifndef _MATH_H
#define _MATH_H

#ifdef __cplusplus
extern "C" {
#endif

double floor(double x);
double pow(double x, double y);
double fabs(double x);
double sqrt(double x);
double log(double x);
double asin(double x);
double acos(double x);
double sin(double x);
double cos(double x);

#ifdef __cplusplus
/* MWCC emits sqrt.s for this declaration (the Alchemy math code). */
float sqrtf(float x);
/* Called out of line by the Alchemy math code (0x1DBCE0). */
float sinf(float x);
float cosf(float x);
float tanf(float x);
float asinf(float x);
float atanf(float x);
float atan2f(float y, float x);
#endif

#ifdef __cplusplus
}
#endif

#endif
