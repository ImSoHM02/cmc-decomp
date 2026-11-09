# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch218 (from `b2c8bdb`). Five exact and unguarded.
## Done this lane (matching-log "## alch218")
- igSymbolTable 0x5C: igLocationTable 0x5C's spelling (`int* symbol`, `const char* text;` once,
  `if ((text = func_0016C770(...)) != NULL)`), plus the out-of-range else zeroing the outputs.
- igEventTracker 0x6C: two packed-int loops, a second pointer `q = p + 1` after the length byte,
  `if (flags & 1) { *value = (b[3] << 24) | (b[2] << 16) | (b[1] << 8) | b[0]; } else return
  D_0042B278; return D_0042B270;` (an early-return form: 22 diffs).
- igPsx2Thread 0xC0/0xC4: `if (!(igThread::vfuncC0(priority) == D_0042B270)) return D_0042B278;`
  then `ChangeThreadPriority(_threadID, _priority / 2) < 0 ? D_0042B278 : D_0042B270` (the `>= 0`
  ternary or a result local: 5-43 diffs). igResult has only `operator==`.
- igPsx2Semaphore 0x7C: `int result;` assigned in the wait/poll branches, `>= 0 ? 270 : 278`.
## Need a rename first (not done; orchestrator)
- igLocationTable 0x78 is a rehash taking `int capacity` (symbol is `...Fv`).
- igEventTracker 0x74 takes an argument (hash lookup returning an index, -1 when empty).
- igEventTracker 0xA4 (and likely 0xAC/0x9C) use a stack record with ctor `func_00144F60` and
  dtor `func_00145120(obj, -1)`; they need the record class with C++ ctor/dtor symbols.
## Open targets (in order)
- igMetaObject 0x40/0x2C, igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool
  0xD8/0xEC, igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C (not looked at).
- Then igLocationTable 0x64 and igMemoryDictionary 0x70/0x78 register work (rows).
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`,
  the shared cast template, igMemoryPool slot 0x64, igMallocMemoryPool init/alloc/check and
  slots 0x188/0x18C.
## Avoid
- 0x64: result/table declaration orders, `name` placement and assignment orders (alch216 row).
- igMemoryDictionary 0x70/0x78: orders already tried (alch213 rows).
## Signature lane list
- `PH` slots not reached: igStandardQueue 0x60/0x64/0x6C/0x70/0x78 (still asm).
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58.
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
## Rows to read
- `docs/hard-functions.md` sig19 row (0x78/0x64), `docs/matching-log.md` "## alch218".
