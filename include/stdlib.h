/* Minimal C library declarations for the imported C libraries (zlib, libpng). */
#ifndef _STDLIB_H
#define _STDLIB_H

#include <stddef.h>

void *malloc(size_t size);
void *calloc(size_t n, size_t size);
void *realloc(void *p, size_t size);
void free(void *p);
void abort(void);
void exit(int status);
int abs(int x);
long labs(long x);
int atoi(const char *s);
double atof(const char *s);
double strtod(const char *s, char **end);

#endif
