/* tools/clang_shim.h: passed to clang by tools/clangast.py with -include, never by the build.
 * clang parses the units for the readability tools only (field references, record layouts);
 * this header defines away what CodeWarrior accepts and clang does not. The game's headers and
 * sources stay as MWCC wants them (docs/toolchain.md, "Parsing CodeWarrior code with clang"). */
#ifndef CLANG_SHIM_H
#define CLANG_SHIM_H

/* MWCC's integer abs intrinsic (include/stdlib.h's inline abs calls it). */
#ifdef __cplusplus
static inline int __abs(int x) { return x < 0 ? -x : x; }
#endif

/* INCLUDE_ASM / INCLUDE_RODATA are already empty for the compiler (include/common.h); the units
 * are parsed with -DNON_MATCHING so the guarded C bodies are seen, not their asm stubs.
 * CodeWarrior pragmas (#pragma optimization_level and the like) are unknown to clang, which only
 * warns (-w hides it). */

#endif
