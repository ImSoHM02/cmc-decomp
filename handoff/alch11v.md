# alch11v hand-off (volume chain on alchemy_1169E0)

Last lane: alch157 (from `c9d7095`). 4 exact and linked, GATES 4/4, 0 WARN/HIT.

## Owners worked
- igObjectDirEntry / igExternalDirEntry slot 0x54: counted store over igDirEntry's raw `_ref`
  (`addRef` new, `release` old, store), written out with `igRef<igObject>::addRef/release`.
- igEventTracker 0x80 (record walk, `*p++` matters), igArenaMemoryPool 0xA4.

## Levers that worked
- First bodies straight from the asm with the header's fields; struct-returning `igResult`
  slots take `a0` as the hidden return, `a1` as `this` (vfuncA4).
- A pointer walked with `*p++` where the target bumps the pointer between two byte loads.

## Avoid / open
- igStackMemoryPool push family (vfuncC4, alloc, vfuncCC, vfuncD0): row in
  `docs/hard-functions.md`; three probes in `build/alch157/b1.txt`-`b3.txt` (lane-local, gitignored).
  Looks like one inlined helper; needs a ruling before more work.

## Open targets (smallest first, typed slots; `python build/alch157/cand.py`)
- igMallocMemoryPool 0x13C (128 B, block size from header bitfields; see Stack 0x13C too),
  igStackMemoryPool 0x13C/0xD4/0xD8/0xF4, igArenaMemoryPool init/0xCC/0xD0/0x13C,
  igEventTracker 0x74/0x6C/0xA4/0xAC/0x9C, igLocationTable 0x60/0x78, igPsx2Thread 0xC0/0xC4,
  igPsx2Semaphore 0x7C, igResource 0x2C, igPluginHelper 0x24, igMetaObject 0x40/0x2C,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C (igIGBFile*).
- Excluded while sig11 runs: igFile/igMediaFile/igPsx2File/igMemoryFile, igMetaField family,
  the string holder functions.

## Signature lane list
- `cand.py` marks `Fv` names reading `a1`-`a3` before the first call with `PH` (rough;
  instantiateVtable entries are false positives). Many igSymbolTable, igLocationTable,
  igStandardQueue, igMemoryDictionary, igDirectory slots are `PH`.

## Rows to read
- `docs/hard-functions.md`: the igStackMemoryPool push row (alch157).
- `docs/matching-log.md` "## alch157".
