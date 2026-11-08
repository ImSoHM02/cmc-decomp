# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch187 (from `66cfbd0`). No new exact functions; one slot renamed and typed, two guarded bodies.
## Done this lane
- igLocationTable 0x5C renamed: `vfunc5C__15igLocationTableFiPUiPciPiPciPi`, `igResult (int index,
  unsigned int* key, char* symbol, int symbolSize, int* line, char* file, int fileSize, int* x)`.
  After a rename run `python configure.py --split` before the gates (the plain configure kept the
  old split and the build failed on the missing `.s`).
- Its body is guarded (32 diffs, `build/alch187/l1.txt`): only the two `func_0016C770` calls differ
  (argument load order; the result copied to a1 before the null test instead of testing v0).
- igMallocMemoryPool 0x13C guarded (12 diffs, `m1`-`m5.txt`): `struct igMallocBlockHeader` in
  `include/alchemy/igMallocMemoryPool.h` matches every access (also fits 0x140 and the arena 0x13C).
  Only the last test's arm order is off, and five spellings all give the same layout.
## Avoid / open
- 0x13C: don't retry if/else, ternary or result-local spellings of the last test; next is an inline
  helper shared with 0x140 / arena 0x13C (see the hard-functions row).
- Dump: `bash build/alch187/t.sh UNIT MANGLED BODY` (alch184's, paths changed); the short name
  repeats, so find the index with `bash build/alch187/findf.sh build/alch187/d_NAME 'PATTERN'`
  (a pattern from after-code-selection, e.g. `r11$` for an eight-argument function).
## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igMallocMemoryPool 0x140 (now has the header struct), igArenaMemoryPool 0x13C/0x140,
  igLocationTable 0x64 (same `func_0016C770` call shape as 0x5C), igSymbolTable 0x5C (same),
  igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x78,
  igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igObject ctor,
  igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Excluded while sig15 runs: igObject slot 0x48, the igFile family (slots 0x64/0x6C).
- Leave `func_0014AD20` and the shared cast template to the dcast lanes.
## Signature lane list
- `PH` slots not reached: igStandardQueue, igMemoryDictionary 0x64/0x70/0x74/0x78, igDirectory 0x5C.
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58 (sig15 has them).
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
- igLocationTable 0x64 and igSymbolTable 0x5C: placeholders, both copy entries out like 0x5C.
## Rows to read
- `docs/hard-functions.md`: the igLocationTable 0x5C and igMallocMemoryPool 0x13C rows (alch187),
  after the SymbolTable 0x60 row. `docs/matching-log.md` "## alch187".
