/* Minimal C library declarations for the imported C libraries (zlib, libpng).
 * The game links Sony's newlib: stderr is a field of the reentrancy structure that
 * _impure_ptr points to (offset 0xC), as libpng's error handlers read it. */
#ifndef _STDIO_H
#define _STDIO_H

#include <stddef.h>

typedef struct __sFILE FILE;

struct _reent {
    int _errno;
    FILE *_stdin, *_stdout, *_stderr;
};

#ifdef __cplusplus
extern "C" {
#endif

extern struct _reent *_impure_ptr;

#define stdin (_impure_ptr->_stdin)
#define stdout (_impure_ptr->_stdout)
#define stderr (_impure_ptr->_stderr)

#define EOF (-1)

FILE *fopen(const char *path, const char *mode);
int fclose(FILE *fp);
size_t fread(void *buf, size_t size, size_t n, FILE *fp);
size_t fwrite(const void *buf, size_t size, size_t n, FILE *fp);
int fflush(FILE *fp);
int ferror(FILE *fp);
int fprintf(FILE *fp, const char *fmt, ...);
int printf(const char *fmt, ...);
int sprintf(char *buf, const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif
