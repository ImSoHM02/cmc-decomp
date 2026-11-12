# rename40 hand-off

Base cbb8761b. Slot batch applied in one split, full build byte-identical.

Applied (symbol_addrs, headers marked `/* hand: rename40 */`):
- `func_00144F90` -> `__ct__13igEventRecordFRC13igEventRecord`, written as a constructor
  (`memcpy(this, &other, sizeof(igEventRecord))`), still exact; declared in igEventRecord.
- igEventTracker 0x70 `igResult vfunc70(int offset, int* size)` (`...FiPi`); 0x60 and 0x90
  return `int` (no symbol change; 0x90 returns the length written, s3).
- igVertexArray2Helper 0x54 `int vfunc54(unsigned int* format, int count)` (`...FPUii`) and
  0xEC `float vfuncEC(int kind, int size, bool isSigned, int shift, int index)` (`...Fiibii`;
  alch411's "unused a1" was wrong: a1 goes to func_001A8930; the result is f21, mov.s f0).

Exact and bare: igVertexArray2Helper `vfunc54` (alchemy_1911B0, 3484 bytes; block
build/rename40/v54a.txt). Lever for bits 20-21: test the `(unsigned char)(...)` expression,
then `int kind = ` the same expression inside the block (asked for a ruling).

Open targets, in order:
1. igVertexArray2Helper `vfuncEC` (988 instructions; m2c draft
   build/tools-shared/m2c/alchemy/alchemy_1AA060/func_001ACBA0.c): four igRef list locals
   (igCharList/igUnsignedCharList/igShortList/igUnsignedShortList by size and isSigned, each
   `instantiate(NULL)`-style with the 3.0b52 zero tag byte), then per source list type
   (igFloatList, igVec2f/3f/4fList via func_00160B00 casts) a convert-and-append loop:
   `q = (int)((1 << shift) * (v + (1 << (bits - isSigned - shift))))`, append q to the one
   non-null list, then the error `v - (*(float*)&(q + ((150 - shift) << 23)) - (float)bias)`
   (an unsigned-to-float of the bias) kept in f21 when its magnitude is larger; the returned
   float is that largest error. Then `_componentSize`-style fields (0x18 = 1..4, 0x20 = shift)
   on the vertex data. Likely an inline or macro per append (16 copies).
2. igEventTracker `vfunc60` (1096; m2c `alchemy_13C170/func_00140370.c`; a function-local
   signed-varint macro, as alch405's READ_SIGNED) and `vfunc90` (1176, the formatter). Both can
   now copy-construct their local record: `igEventRecord copy(*record);`.
3. rename39's open list (igIGBFile vfunc68, igVertexArrayHelper vfunc68 row, ...).

Scripts: build/rename40/ (rename40.py batch, docs40.py, eng40.py, v54a.txt, apply.py,
guard.py, slot.py, cmpfn.py, opdiff.py, mkov.py).
Log: docs/matching-log.md `## rename40`.
