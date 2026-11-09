# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch216 (from `b5d15f2`). One exact and unguarded, one new guarded body.
## Done this lane
- igLocationTable 0x5C exact (matching-log "## alch216"). Lever: `int* location` instead of
  `unsigned int* location` (the first `func_0016C770` call then loads the offset before the
  table); a five-int struct pointer is also exact.
- igLocationTable 0x64: guarded body, 6 diffs. `int* location`, alch215's assignment-in-test
  spelling, and the locals split as `int count; int i; igResult result; int* table;` assigned
  result, i, count, table. Declaring `count` first is the lever (13 -> 6).
## Avoid / open
- 0x64: result/table are a0/a1 against the target's a1/a0. Declaration orders of result/table,
  `name` placement and assignment orders are all 6 (`build/alch216/gen64.py` e1-e9, f1-f3,
  g1-g2 in the lane worktree); don't retry them. Next: a dump of the coloring order, or a found
  flag with `return D_0042B278;` on the empty slot.
- igMemoryDictionary 0x70 (6-7) and 0x78 (5): see alch213's notes in the rows; don't retry orders.
- 0x13C (igMallocMemoryPool): don't retry if/else, ternary or result-local spellings (row).
## Open targets (in order)
- igSymbolTable 0x5C (same assignment spelling as igLocationTable 0x5C; try `int*` for its
  table pointer first), igLocationTable 0x78 (try igMemoryDictionary 0x78's `for (;;)` shape and
  igCallStackTable 0x70's `for (;;)` + `set`), igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C,
  igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igContext 0x60,
  igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C. Then igLocationTable 0x64 and
  igMemoryDictionary 0x70/0x78 register work.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`,
  the shared cast template, igMemoryPool slot 0x64 (report5 retypes it), igMallocMemoryPool
  init/alloc/check and slots 0x188/0x18C.
## Signature lane list
- `PH` slots not reached: igStandardQueue 0x60/0x64/0x6C/0x70/0x78 (still asm; the slots come
  from igQueue, so rename the igQueue base and any other override with them).
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58.
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
- `D_003F02A8`/`D_003F02B0` declared in the unit as `unsigned int` (8-byte objects in .data).
## Rows to read
- `docs/hard-functions.md`: the igLocationTable 0x5C row (done) and the sig19 row
  (0x78/0x64/igSymbolTable 0x5C, alch216 part). `docs/matching-log.md` "## alch216".
