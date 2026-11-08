# alch11v hand-off (volume chain on alchemy_1169E0)

Last lane: alch158 (from `1f56be2`). 2 exact and linked, GATES 4/4, 0 WARN/HIT.

## Done this lane
- `__internalObjectList::vfunc44` (capacity written in the loop test), `igResource::vfunc2C`
  (both first try). Forward declarations for `func_0014F670`, `func_00168570` at the unit head.

## Levers that worked
- First bodies straight from the asm with the header's fields; counted refs cleared with `= NULL`.
- A function defined later in the unit needs a file-scope declaration (ruled sig11).

## Avoid / open
- igStackMemoryPool push family: the shared helper is out (0 of 4 in two attempts). Row has the
  next step: plain bodies; alloc/D0 read `_alignment` into an `unsigned short` local, C4/CC no max.
- igArenaMemoryPool CC/D0: 19 diffs, only the bool-materialised flag tests (`sltu`); needs a
  ruling on an inline flag accessor. igInfo::vfunc58: 6 diffs, branch layout. Rows in
  `docs/hard-functions.md`.

## Open targets (smallest first, typed slots; `python build/alch158/cand.py`)
- igAliasMemoryPool 0x140 (144 B), igStackMemoryPool 0xD4/0xD8/0x13C/0xF4,
  igArenaMemoryPool 0x13C, igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x60/0x78,
  igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igObject ctor,
  igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC (0x13C needs a
  block header bitfield struct), igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Excluded while sig13 runs: igFile family, igMetaField family, the string holder, func_00164300.

## Signature lane list
- igPsx2ThreadManager slot 0x54: returns the result of `func_0015ECA0` (declared `void`).
- igLibraryLoader slot 0x58: takes an `igRef<igLibrary>*` (used by igPluginHelper::vfunc24).
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
- `cand.py` `PH` marks (rough): igSymbolTable, igLocationTable, igStandardQueue,
  igMemoryDictionary, igDirectory slots.

## Rows to read
- `docs/hard-functions.md`: igStackMemoryPool push row; igArenaMemoryPool CC/D0; igInfo 0x58.
- `docs/matching-log.md` "## alch158".
