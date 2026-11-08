# alch11v hand-off (volume chain on alchemy_1169E0)

Last lane: alch160 (from `55cd9a2`). 3 exact and linked, GATES 4/4, 0 WARN/HIT.

## Done this lane
- igArenaMemoryPool `vfuncCC`/`vfuncD0` through the ruled accessor `isPoolOptionSet(int mask)`
  (in `igArenaMemoryPool.h`, shaped as igEventTracker's `isFlagSet`); `igInfo::vfunc58` with a
  ternary `return field == NULL ? NULL : *(igObject**)(...)` (needs a ruling).
- `func_00164300` now uses an inline `igPluginRepository::setLocation` (stays exact).

## Levers that worked
- Bool accessors `(flags & mask) ? true : false` give the target's `andi`/`sltu`/`bnez`.
- A ternary return where the `if` forms move the NULL return to the tail.

## Avoid / open
- igStackMemoryPool push family: plain bodies, C4 at 7 diffs (stackPtr/mask registers swapped
  only; next: compute `mask` before reading `_stackPtr`, one build). alloc/D0 lack the target's
  repeated `size == 0` test (31 diffs); they wait for a ruling. Blocks `build/alch160/b4.txt`.

## Open targets (smallest first, typed slots; `python <shared>/worker_tools/alch158/cand.py`)
- igAliasMemoryPool 0x140 (144 B; slot 0x140 is a placeholder `Fv` that reads a1: signature
  lane), igStackMemoryPool 0xD4/0xD8/0x13C (needs 0x140's signature)/0xF4,
  igArenaMemoryPool 0x13C, igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x60/0x78,
  igPsx2Thread 0xC0/0xC4, igPsx2Semaphore 0x7C, igMetaObject 0x40/0x2C, igObject ctor,
  igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool 0xD8/0xEC (0x13C needs a
  block header bitfield struct), igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C.
- Excluded while sig15 runs: igObject slot 0x48, the igFile family (slots 0x64/0x6C).

## Signature lane list
- igMemoryPool slot 0x140: takes a block pointer, returns bool (igAliasMemoryPool's override;
  igStackMemoryPool::vfunc13C tests it first).
- igPsx2ThreadManager slot 0x54: returns the result of `func_0015ECA0` (declared `void`).
- igLibraryLoader slot 0x58: takes an `igRef<igLibrary>*` (used by igPluginHelper::vfunc24).
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).

## Rows to read
- `docs/hard-functions.md`: igStackMemoryPool push row.
- `docs/matching-log.md` "## alch160".
