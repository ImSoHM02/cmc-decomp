# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch211 (from `15b783f`). Two exact and unguarded, one guarded body added.
## Done this lane
- `igIntList::set(int index, int value)` by value (igIntList.h; the template keeps `const T&`
  for igCallStackTracer::vfunc58). igCallStackTable 0x70 exact: `for (;;)` probe reading
  `((int*)_hashIndex->_data)[slot]` and `_hashIndex->set(slot, index); break;`, then
  `if (++i >= probes) { vfunc74(capacity * 2); return false; }`, `return true;` at the end.
- 1DDC30 `func_001FE350` exact with the same set (`combiner->_boneInfoListBase->set(bone, 0)`).
- Lever worth reusing: the target re-reads `_data` when the second read goes through a
  different base expression (`this->_field->_data` vs a local list pointer); one base for
  both reads lets the compiler merge them.
- igMemoryDictionary 0x70: guarded body in the source, 7 diffs (result/entries swapped).
## Avoid / open
- igMemoryDictionary 0x70: `result` declared before `entries` 12, at the top 76; next a dump
  (`bash build/alch187/t.sh alchemy_1169E0 vfunc70__18igMemoryDictionaryFUiPUi BODY`).
- 0x13C (igMallocMemoryPool): don't retry if/else, ternary or result-local spellings (row).
## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igMemoryDictionary 0x70 (7 diffs), 0x74/0x78/0x80/0x64 (try the base-expression lever),
  igLocationTable 0x64 and igSymbolTable 0x5C (same `func_0016C770` call shape),
  igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x78 (probably the same probe as
  igCallStackTable 0x70: try the for(;;) + set shape), igPsx2Thread 0xC0/0xC4,
  igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igContext 0x60, igMemoryPoolContextInfo 0x64,
  igMallocMemoryPool 0xD8/0xEC, igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`
  and the shared cast template.
## Signature lane list
- `PH` slots not reached: igStandardQueue 0x60/0x64/0x6C/0x70/0x78 (still asm; the slots come
  from igQueue, so rename the igQueue base and any other override with them).
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58.
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
- `D_003F02A8` (the empty key igMemoryDictionary 0x64 writes) is not declared yet.
## Rows to read
- `docs/hard-functions.md`: igMemoryDictionary 0x70, igCallStackTable 0x60, the sig19 rows.
  `docs/matching-log.md` "## alch211".
