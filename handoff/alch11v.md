# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch220 (from `916a99a`). Renames done; igEventTracker 0x74 guarded.
## Done this lane (matching-log "## alch220")
- Renamed igLocationTable 0x78 to `vfunc78__15igLocationTableFi` and igEventTracker 0x74 to
  `vfunc74__14igEventTrackerFi` (byte-identical, own commit).
- igLocationTable 0x78: EXACT in `tools/lane/try.sh` (`build/alch220/a1.txt`, with its @head:
  `extern "C" int D_003F02A0;` and a five-word `struct igLocation`), but NOT in the source: it
  calls 0x74 as `int vfunc74(unsigned int key, int index)`, and declaring that changes
  igLocationTable's C-emitted vtable to `vfunc74__15igLocationTableFUii`, which does not link
  while 0x74 is asm as `...Fv`. Needs the rename of 0x74 to `...FUii` (orchestrator), then
  put a1.txt's 0x78 block in with `--keep`.
- igEventTracker 0x74: guarded, 7 diffs (i/offset swap s0/s2; row in hard-functions.md).
## Open targets (in order)
- igMetaObject 0x40: draft in `build/alch220/e1.txt` (not tried): addRef `_children`, then if
  `_metaFields`, addRef it and each field i < func_0015E070(this) whose `_parentMetaObject` is
  this (two func_0015DB30 calls).
- igMetaObject 0x2C, igContext 0x60, igMemoryPoolContextInfo 0x64, igMallocMemoryPool
  0xD8/0xEC, igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C (not looked at).
- igEventTracker 0xA4/0xAC/0x9C: need the stack record class (ctor func_00144F60, dtor
  func_00145120(obj, -1)) with C++ symbols; not done.
- igEventTracker 0x74 colouring (row), then igLocationTable 0x64 and igMemoryDictionary 0x70/0x78.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`,
  the shared cast template, igMemoryPool slot 0x64, igMallocMemoryPool init/alloc/check and
  slots 0x188/0x18C.
## Avoid
- igEventTracker 0x74: declaration orders, `for`, `break` (row).
- 0x64: result/table declaration orders, `name` placement and assignment orders (alch216 row).
- igMemoryDictionary 0x70/0x78: orders already tried (alch213 rows).
## Signature lane list
- `PH` slots not reached: igStandardQueue 0x60/0x64/0x6C/0x70/0x78 (still asm).
- igPsx2ThreadManager slot 0x54, igLibraryLoader slot 0x58.
- igArenaState: fields at 0x7F4, 0x7FC, 0x800 (stored by igArenaMemoryPool::init).
## Rows to read
- `docs/hard-functions.md` igEventTracker 0x74 row, sig19 row (0x78/0x64); matching-log "## alch220".
