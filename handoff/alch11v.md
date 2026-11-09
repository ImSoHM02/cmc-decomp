# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch225 (from `9d27ceb`). See matching-log "## alch225".
## Done this lane
- Renamed igExternalDirEntry slot 0x9C to `vfunc9C__18igExternalDirEntryFPv`, header
  `void vfunc9C(void* userLoadFunction)` (igIGBFile::_userLoadFunction is `void*`; the body calls it
  with `this` and passes it on to slot 0xA0). No overrides. Byte-identical, own commit `b2374a3`.
- igExternalDirEntry 0x6C: guarded, 16 diffs (row). Everything up to the switch is exact
  (`_externalFilePath = file->_basePath;` uses igStringRef::operator=(const char*)).
  Blocks `build/alch225/a1.txt`-`a6.txt`; `guard.py` puts a non-exact block in as NON_MATCHING.
- igObjectDirEntry 0x6C exact first try (`build/alch225/b1.txt`), unguarded.
## Open targets (in order)
- igExternalDirEntry 0x6C switch layout (row: needs a ruling on an if-chain whose case 1 is empty).
- igMallocMemoryPool 0xD8/0xEC: 0xEC is the free (header bitfields, 64-bit byte counters, D_00470B60 slots 0x4C/0x20) and takes the block in a2, so it needs a rename from `Fv` first; not tried.
- igEventTracker 0xA4/0xAC/0x9C: need the stack record class (ctor func_00144F60, dtor
  func_00145120(obj, -1)) with C++ symbols; not done.
- igEventTracker 0x74 colouring (row), then igLocationTable 0x64 and igMemoryDictionary 0x70/0x78.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`,
  the shared cast template, igMemoryPool slot 0x64, igMallocMemoryPool init/alloc/check and
  slots 0x188/0x18C.
## Avoid
- igExternalDirEntry 0x6C: switch case orders and `default` placements (all 16 or 19; row).
- igEventTracker 0x74: declaration orders, `for`, `break` (row).
- igLocationTable 0x64: result/table declaration orders, `name` placement and assignment orders.
- igMemoryDictionary 0x70/0x78: orders already tried (alch213 rows).
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE [--keep]`; side-by-side diff in
  `build/try/alchemy_1169E0.chk`. `build/alch225/guard.py SRC BLOCKS NOTE` (in the lane folder; copy it to worker_tools).
## Rows to read
- `docs/hard-functions.md` igExternalDirEntry 0x6C row, igEventTracker 0x74 row,
  igLocationTable 0x64 row, igMemoryDictionary rows.
