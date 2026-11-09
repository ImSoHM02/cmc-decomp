# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch209 (from `925b651`). Two exact and unguarded, one slot retyped.
## Done this lane
- igDirectory 0x5C exact: `int index = entry->_entryIndex; int count = _count;` before the
  `index >= 0 && index < count` test (the count load fills the `bltz` delay slot).
- igCallStackTable 0x6C exact first try: `unsigned int count = _hashIndex ? _hashIndex->_count : 0;`
  then `if (stack && _hashIndex && count) { while (*stack) hash += *stack++ ...; return hash % count; }`.
- igCallStackTable 0x70 retyped `void` -> `bool` (header only; returns 1/0 in v0). Body 23 diffs
  (`build/alch209/f0.txt`), row in hard-functions.md.
- Scripts: `build/alch209/dis.sh SYMBOL [BYTES]` (target disassembly from the ELF),
  `perm.py SRC PREFIX ORDER...` (line-order variants), `runv.sh FILES...` (try.sh score each).
## Avoid / open
- igMemoryDictionary 0x70: declaration-order variants are worse (18/19 vs 13); next a dump.
- igCallStackTable 0x70: registers right with `int i` first and the single-exit
  `if (capacity != 0) {...} return true;`; left is the store re-reading `_data` (inline setter?).
- 0x13C (igMallocMemoryPool): don't retry if/else, ternary or result-local spellings (row).
- Dump: `bash build/alch187/t.sh UNIT MANGLED BODY`; find the index with `findf.sh`.
## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igCallStackTable 0x70 (23 diffs), igMemoryDictionary 0x70 (13 diffs), 0x74/0x78/0x80/0x64,
  igLocationTable 0x64 and igSymbolTable 0x5C (same `func_0016C770` call shape),
  igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x78 (probably the same probe as
  igCallStackTable 0x70), igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C,
  igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`
  and the shared cast template.
## Signature lane list
- `PH` slots not reached: igStandardQueue 0x60/0x64/0x6C/0x70/0x78 (still asm; the slots come
  from igQueue, so rename the igQueue base and any other override with them).
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58.
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
- `D_003F02A8` (the empty key igMemoryDictionary 0x64 writes) is not declared yet.
## Rows to read
- `docs/hard-functions.md`: igCallStackTable 0x60/0x70, igMemoryDictionary 0x70, the sig19 rows.
  `docs/matching-log.md` "## alch209".
