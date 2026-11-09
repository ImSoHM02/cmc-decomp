# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch213 (from `8f0f79c`). One exact and unguarded, one guarded body added.
## Done this lane
- igMemoryDictionary 0x74 exact first try (do-while probe, list local for the first pair and the
  wrap, early returns inside the loop, `if (i >= half) return vfunc80(capacity * 2);`).
- igMemoryDictionary 0x78: guarded body, 5 diffs. `for (;;)` with the next pair computed at the
  loop top, `break` on the hit to the final `return D_0042B270;`, and
  `if (++i >= capacity) return D_0042B278;` at the bottom: control flow exact.
- Tools: `build/alch213/findfn.sh DUMP NAME PATTERN` finds the right function index in an mwdump
  (alch187's `t.sh` takes the first same-named one, which is wrong in 1169E0: igMemoryDictionary
  0x70 was index 1204 there, pattern `0x7c(`).
## Avoid / open
- igMemoryDictionary 0x70 (6-7 diffs): the dump colours by descending pseudo number (entry v43,
  result v41 = a2, list v40 = a3); eight declaration/accessor orders do nothing (row). Don't
  retry orders; try a list pseudo numbered after result (scope or a second inline).
- igMemoryDictionary 0x78 (5): no list local merges the wrap's `_data` load; with a local the
  registers rotate (12). `z2` (local first, `_memoryEntries->_data` wrap) is also 5.
- 0x13C (igMallocMemoryPool): don't retry if/else, ternary or result-local spellings (row).
## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igMemoryDictionary 0x80/0x64, igLocationTable 0x64 and igSymbolTable 0x5C (same
  `func_0016C770` call shape), igLocationTable 0x78 (try the 0x78 `for (;;)` shape above and
  igCallStackTable 0x70's `for (;;)` + `set`), igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C,
  igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igContext 0x60,
  igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C. Then 0x70/0x78 register work.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`,
  the shared cast template, igMemoryPool slot 0x64 (report5 retypes it).
## Signature lane list
- `PH` slots not reached: igStandardQueue 0x60/0x64/0x6C/0x70/0x78 (still asm; the slots come
  from igQueue, so rename the igQueue base and any other override with them).
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58.
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
- `D_003F02A8` (the empty key igMemoryDictionary 0x64 writes) is not declared yet.
## Rows to read
- `docs/hard-functions.md`: igMemoryDictionary 0x70 and the 0x78 row (alch213 parts).
  `docs/matching-log.md` "## alch213".
