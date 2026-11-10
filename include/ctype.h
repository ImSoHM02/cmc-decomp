/* Minimal C library declarations: the character class table and macros (newlib form). */
#ifndef _CTYPE_H
#define _CTYPE_H

#ifdef __cplusplus
extern "C" {
#endif

/* newlib's _ctype_ (to be renamed in a symbol batch): 1 + 256 class bytes, indexed from +1. */
extern const char D_0043F978[];

#ifdef __cplusplus
}
#endif

#define _S 8 /* white space */

#define isspace(c) ((D_0043F978 + 1)[(unsigned)(c)] & _S)

#endif
