# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch226 (from `3a126d8`). See matching-log "## alch226".
## Done this lane
- igExternalDirEntry 0x6C exact: `func_00167D20` is Alchemy's level-2 report (same handler
  `func_00167ED0`/`D_003F0400` and answers as `func_00167BD0`); `include/alchemy/igReport.h` now
  declares it `(const char* format, ...)` and has the sibling macro `IG_REPORT_FAILURE`.
  Body: `if (!_ref) { IG_REPORT_FAILURE(D_0046E81C, D_00429E30, name, path); }`. Row moved to done.
- Renamed slot 0xEC of igMemoryPool and its four overrides (alias/arena/malloc/stack) to
  `vfuncEC(unsigned int count, void** blocks)` (`...FUiPPv`); byte-identical (commit `eff5daf`).
  Arena uses `blocks[0]`, stack walks `count` blocks, malloc frees `blocks[0]`.
- igMallocMemoryPool 0xEC exact (`build/alch226/b2.txt`): needs `raw = record - 4` read as `*raw`
  twice (one `-=` from `*(unsigned int*)(record - 4)` then a local: 3 diffs). Header bit 30 is now
  the bit-field `_recordShifted` (record 10 bytes below the header instead of 8).
- igMallocMemoryPool 0xD8 (realloc) exact (`c5.txt`): lock, unlock, `alloc`, lock (0x181530);
  `if (!block || !newBlock) return func_001815A0(this, newBlock);` then
  `copySize = func_0014F670(block); if (size < copySize) copySize = size;` (a ternary or a separate
  `oldSize`: 13-25 diffs), memcpy, unlock, `vfuncF4(block)`.
## Open targets (in order)
- igEventTracker 0xA4/0xAC/0x9C: need the stack record class (ctor func_00144F60, dtor
  func_00145120(obj, -1)) with C++ symbols; not done.
- igEventTracker 0x74 colouring (row), then igLocationTable 0x64 and igMemoryDictionary 0x70/0x78.
- Arena and stack 0xEC now have real parameters (arena: adds the record's u16 to +0x40 and
  tail-calls 0xF4; stack: a loop over `count`), if a lane wants them.
- Skip: functions calling report functions outside a site flag pattern already covered,
  igArenaMemoryPool slots, `func_0014AD20`, the shared cast template, igMemoryPool slot 0x64,
  igMallocMemoryPool init/alloc/check and slots 0x188/0x18C; ctor10's instantiateVtables.
## Avoid
- igEventTracker 0x74: declaration orders, `for`, `break` (row).
- igLocationTable 0x64: result/table declaration orders, `name` placement and assignment orders.
- igMemoryDictionary 0x70/0x78: orders already tried (alch213 rows).
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE [--keep]`; side-by-side diff in
  `build/try/alchemy_1169E0.chk`. Scripts in `build/alch226/` (`strs.py ELF ADDR..` prints strings,
  `ren_ec.py` the 0xEC rename).
## Rows to read
- `docs/hard-functions.md` igEventTracker 0x74 row, igLocationTable 0x64 row, igMemoryDictionary rows.
