/* Minimal C library declarations: the character class table and macros (newlib form). */
#ifndef _CTYPE_H
#define _CTYPE_H

#ifdef __cplusplus
extern "C" {
#endif

/* newlib's _ctype_: 1 + 256 class bytes, indexed from +1. */
extern const char _ctype_[];

#ifdef __cplusplus
}
#endif

#define _N 4 /* digit */
#define _S 8 /* white space */

#define isdigit(c) ((_ctype_ + 1)[(unsigned)(c)] & _N)
#define isspace(c) ((_ctype_ + 1)[(unsigned)(c)] & _S)

#endif
