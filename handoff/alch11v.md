# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: sig19 (signatures, from `6b797d0`). Seven slots typed, no new exact functions.
## Done this lane
- Typed (provisional, bodies only): igLocationTable 0x64 `FUiPciPiPciPi`, igSymbolTable 0x5C
  `FiPciPUiPUiPci`, igDirectory 0x5C `bool (igExternalDirEntry*)`, igMemoryDictionary 0x70
  `FUiPUi`, 0x74 `FUiUi`, 0x78 `FUi`, 0x80 `Fi` (all `igResult` except igDirectory's bool).
  After a rename run `python configure.py --split` before the gates or try.sh.
- `bash build/sig19/try.sh TAG BLOCKS` does split + try in one step; `run.sh TAG` split + gates.
## Avoid / open
- igDirectory 0x5C: index local and `else if` on the field both give 22 diffs (delay slot
  `move v0, zero`); next a result local or the index test first (row).
- igMemoryDictionary 0x70: do-while with the wrap as the then arm is 13 diffs, registers only
  (b5.txt); next declaration order from a dump. 0x78 55 diffs (b4.txt, loop shape off).
- 0x13C (igMallocMemoryPool): don't retry if/else, ternary or result-local spellings of the last
  test; next is an inline helper shared with 0x140 / arena 0x13C (row).
- Dump: `bash build/alch187/t.sh UNIT MANGLED BODY`; find the index with `findf.sh`.
## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igMemoryDictionary 0x70 (13 diffs), igDirectory 0x5C, igMemoryDictionary 0x74/0x78/0x80/0x64,
  igMallocMemoryPool 0x140 (header struct), igArenaMemoryPool 0x13C/0x140,
  igLocationTable 0x64 and igSymbolTable 0x5C (same `func_0016C770` call shape as 0x5C),
  igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x78,
  igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igObject ctor,
  igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Excluded while sig15 runs: igObject slot 0x48, the igFile family (slots 0x64/0x6C).
- Leave `func_0014AD20` and the shared cast template to the dcast lanes.
## Signature lane list
- `PH` slots not reached: igStandardQueue 0x60/0x64/0x6C/0x70/0x78 (still asm; the slots come
  from igQueue, so rename the igQueue base and any other override with them).
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58 (sig15 has them).
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
- `D_003F02A8` (the empty key igMemoryDictionary 0x64 writes) is not declared yet.
## Rows to read
- `docs/hard-functions.md`: the sig19 rows after igMallocMemoryPool 0x13C (alch187).
  `docs/matching-log.md` "## sig19" and "## alch187".
