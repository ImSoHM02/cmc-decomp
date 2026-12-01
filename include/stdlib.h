/* Minimal C library declarations for the imported C libraries (zlib, libpng) and the game. */
#ifndef _STDLIB_H
#define _STDLIB_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void *malloc(size_t size);
void *calloc(size_t n, size_t size);
void *realloc(void *p, size_t size);
void free(void *p);
void abort(void);
void exit(int status);
#ifdef __cplusplus
/* MSL's C++ form: abs() is an inline over the compiler intrinsic (inline neg/movz). */
inline int abs(int x) { return __abs(x); }
#else
int abs(int x);
#endif
long labs(long x);
int atoi(const char *s);
double atof(const char *s);
double strtod(const char *s, char **end);
int rand(void);
void srand(unsigned int seed);

#ifdef __cplusplus
}
#endif

#endif
