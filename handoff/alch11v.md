# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch215 (from `28b9918`). Two exact and unguarded, one guarded body improved.
## Done this lane
- igMemoryDictionary 0x64 and 0x80 exact (matching-log "## alch215"). Lever in both: an `entries`
  local for `_data`/`_count` after a read through `_memoryEntries` keeps the second `_count` load;
  0x80's pair loop is `while (i < oldCount) { ...; i += 2; oldEntry += 2; }` (step order).
- igLocationTable 0x5C: 32 -> 2 with `const char* name;` once and
  `if ((name = func_0016C770(table, location[1])) != NULL)` (needs a ruling: assignment in the
  null test). Left: the first call's table/offset load order.
## Avoid / open
- igLocationTable 0x64 (`build/alch215/d1.txt` in the lane worktree, 13 diffs, not committed):
  the same first-call swap plus result/i/count/table registers rotated (ours a0/a3/a2/a1, target
  a1/a2/a3/a0). Start with declaration orders of those four (<= 10 builds), then igSymbolTable 0x5C
  with the same assignment spelling.
- igMemoryDictionary 0x70 (6-7) and 0x78 (5): see alch213's notes in the rows; don't retry orders.
- 0x13C (igMallocMemoryPool): don't retry if/else, ternary or result-local spellings (row).
## Open targets (in order)
- igLocationTable 0x64, igSymbolTable 0x5C, igLocationTable 0x78 (try igMemoryDictionary 0x78's
  `for (;;)` shape and igCallStackTable 0x70's `for (;;)` + `set`), igEventTracker
  0x74/0x6C/0xA4/0xAC/0x9C, igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C,
  igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C. Then 0x70/0x78 register work.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`,
  the shared cast template, igMemoryPool slot 0x64 (report5 retypes it), igMallocMemoryPool
  init/alloc/check and slots 0x188/0x18C.
## Signature lane list
- `PH` slots not reached: igStandardQueue 0x60/0x64/0x6C/0x70/0x78 (still asm; the slots come
  from igQueue, so rename the igQueue base and any other override with them).
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58.
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
- `D_003F02A8`/`D_003F02B0` now declared in the unit as `unsigned int` (8-byte objects in .data;
  a better name or type needs the data unit).
## Rows to read
- `docs/hard-functions.md`: the igLocationTable 0x5C row (alch215 part), igMemoryDictionary 0x70
  and the 0x78 row. `docs/matching-log.md` "## alch215".
