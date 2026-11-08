# alch11v hand-off (volume chain on alchemy_1169E0)

Last lane: sig16 (from `aee093d`). Signatures plus 1 exact and linked, GATES 4/4, 0 WARN/HIT.

## Done this lane
- igMemoryPool slot 0x140 is `bool vfunc140(void* block)` (base and the alias, arena, malloc and
  stack overrides renamed `...FPv`); igLocationTable/igSymbolTable 0x60 are `int vfunc60(unsigned
  int)` (provisional, bodies only). vtfix 456 same.
- `igStackMemoryPool::vfunc140` exact (range test with the 64-bit `_totalSize`).

## Avoid / open
- igStackMemoryPool 0x13C (10, registers) and igLocationTable 0x60 (16, registers): two attempts
  each, rows in `docs/hard-functions.md`. 0x13C needs a header bitfield struct
  (`size : 31; freed : 1;`): proposed, waits for a ruling; it would also serve 0xF4.
- igAliasMemoryPool 0x140 (35): the target keeps `_poolIndex` in `s1` across the slot 0x164 call;
  check slot 0x164's real signature before another try.
- igStackMemoryPool push family: C4 at 7 diffs (next: compute `mask` before reading
  `_stackPtr`); alloc/D0 wait for a ruling. Blocks `build/alch160/b4.txt`.

## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igStackMemoryPool 0xD4/0xD8/0xF4 (0x140 now typed), igArenaMemoryPool 0x13C/0x140,
  igMallocMemoryPool 0x140 (needs the same block header struct as its 0x13C), igSymbolTable 0x60,
  igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x78, igPsx2Thread 0xC0/0xC4,
  igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igObject ctor, igContext 0x60,
  igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Excluded while sig15 runs: igObject slot 0x48, the igFile family (slots 0x64/0x6C).

## Signature lane list
- igLocationTable 0x5C: `igResult (int index, unsigned int* key, char* file, int fileSize,
  int* line, char* function, int functionSize, int* x)` from the body (two stack arguments).
- `PH` slots not reached: igStandardQueue, igMemoryDictionary 0x64/0x70/0x74/0x78, igDirectory 0x5C.
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58 (sig15 has them).
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).

## Rows to read
- `docs/hard-functions.md`: igStackMemoryPool push row and the three sig16 rows after it.
- `docs/matching-log.md` "## sig16".
