# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch396)
Scripts: `build/alch396/` (apply.py, guard.py, addrow.py, addlog.py with R set; opdiff.py CHK
aligns a try.sh `.chk` by instruction text and prints only the differing runs, which shows
where a length difference really sits). One try takes ~50-70 s.

Done in alch396 (matching-log "## alch396")
- igArenaMemoryPool vfuncF0 (0x17D010, 392 instr): new guarded draft, 383 diffs (379 vs 389
  words). New inline members `igArenaChunk::initSystem(size, poolIndex, used)` and
  `igArenaChunk::data()` in `igArenaMemoryPool.h`. Everything outside the header block
  lines up (registers only) after `blockSize = size + extra;` assigned before the `vfunc10`
  call with `extra + (size + 12)` as its argument, C89 `void* result; int extra;
  igArenaChunk* raw; unsigned int blockSize;`. Row in hard-functions.md.

Open targets, in order
1. vfuncF0's header block: the target computes `_extraWords` at run time (aligned, +12,
   difference, >>2, -1); every spelling tried folds to the constant 2 (one expression, a
   separate `total` statement, a fourth inline parameter). Try passing a total the caller
   computes into the inline. Then result's register (target s5 above this/size).
2. igMallocMemoryPool vfuncD4 (444, realloc: header read, `func_00152790` pool check,
   memmove into a new system block, the same header writes) and vfuncE4 (500): not started.
   vfuncD4 probably shares vfuncF0's header writer: solve that first.
3. `igArenaChunk::init` (rows func_0016E4E0, func_00173680).
4. func_00136910 (408), func_00135FF0 (igArkCore fields 0x40-0x68 need types); igMediaFile
   vfunc54 (284, clear2's placement clear); then cands_range 100-500 smallest first.
5. Rows: func_00160060 (31), func_0016F880 (187).
Skip: the brief's skip list (alch396), igPsx2File vfunc54 (colour10).
Avoid: re-trying `_extraWords` spellings inside `initSystem` without a new idea (all fold).
Note: src line ~18601 still has a stray `//== vfunc60__16igObjectDirEntryFP9igIGBFile` line.
