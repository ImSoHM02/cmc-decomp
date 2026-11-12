# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch380)
Scripts: `build/alch380/` (apply.py, guard.py, addrow.py with R set; combine.py, chkdiff.py;
edfe20.py, mkv2.py-mkv4.py variant makers). One try of the unit takes about 60-90 s.
Blocks: d50.txt (func_0016ED50, best), d50c.txt/d50d.txt (variants), f880.txt (func_0016F880,
guarded), f880c.txt (variant). alch377's blocks (e68*, d60*, fc0*) are in its worker_tools dir.

Done in alch380 (matching-log "## alch380")
- func_0016F880 (1440 bytes): guarded at 187 diff with a row. It is func_0016E9D0's body plus four
  checks against a third argument `request`; func_0016FE20 now takes and passes that argument
  (byte-identical). One real difference: the target reloads `_isLarge` for the isFree branch's
  test; ours reuses the first test's value (func_0016E9D0's target does reuse it).
- func_0016ED50 (1712 bytes): 403 diff, left INCLUDE_ASM (draft d50.txt). The s-registers are
  rotated by one (target: size s0, next s1, state s2, chunk s3, pool s4) and the target loads
  `_size`/`_isLarge` for the first check's `chunk->next()` before the level tests. Inline
  `total()`, C89 declarations and the explicit E9D0-style steps give identical code; dropping
  the `next` local is worse (418).

Avoid: `_isLarge == 1 && _isFree` for the isFree test (shorter, worse); more prologue spellings
for func_0016ED50 (they compile the same).

Open targets, in order
1. func_00173C80 (func_00170FC0's igResult twin; fc0 is 160 diff, so match fc0 first).
2. igCallStackTracer vfunc68, func_00154A70, func_00155180 (all large, 430-510 asm lines).
3. igPsx2File vfunc54 (two jump tables), igArenaMemoryPool vfuncF0, igMallocMemoryPool
   vfuncD4/vfuncE4; func_00173680 (dlmalloc trim shape with 64-bit fields, 284 instructions).
4. Rows: igObjectDirEntry vfunc60 (77), func_00160060 (35), func_0016F880 (187, one reload).
Read: hard-functions rows for func_0016F880, igObjectDirEntry vfunc60 and func_00160060.
