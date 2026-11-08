/* Minimal C library declarations for the imported C libraries (zlib, libpng). */
#ifndef _MATH_H
#define _MATH_H

double floor(double x);
double pow(double x, double y);
double fabs(double x);
double sqrt(double x);
double log(double x);

#ifdef __cplusplus
/* MWCC emits sqrt.s for this declaration (the Alchemy math code, alch75). */
extern "C" float sqrtf(float x);
#endif

#endif
