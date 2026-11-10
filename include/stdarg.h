/* Variable arguments for MWCC PS2 (EE, EABI with 64-bit registers).
 * A variadic function spills its unnamed register arguments as 8-byte slots just below the
 * caller's stack arguments, so va_list is a plain pointer into that area. va_start takes the
 * address after the last named argument (__builtin_next_arg) and steps back over the eight
 * argument registers the named ones did not use (__builtin_args_info(2): integer registers
 * used); func_0016B0C0's prologue shows this exact sequence. va_arg steps over one
 * 8-byte slot and reads from its start (igPsx2File::vfunc70 loads the argument at -8). */
#ifndef _STDARG_H
#define _STDARG_H

typedef char* va_list;

#define va_start(ap, last) \
    ((ap) = (char*)__builtin_next_arg(last) - \
            (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_arg(ap, type) (*(type*)(((ap) += 8) - 8))
#define va_end(ap) ((void)0)

#endif
