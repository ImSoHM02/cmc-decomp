# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch224 (from `a5ddf30`). See matching-log "## alch224".
## Done this lane
- Retyped igContext slots 0x68/0x6C (and every override: igContextExt, igVisualContext,
  igPointSpriteExt, igPsx2*Ext) to take `igContext* context`; symbols renamed to `...FP9igContext`.
  Byte-identical, own commit `9800fd9`. igPointSpriteExt 0x6C now casts `(igVisualContext*)context`.
- igContext 0x60 exact first try (`build/alch224/a1.txt`; release + `ext = NULL` when vfunc68 is 0).
- igLocationTable 0x74 exact (`b1.txt`): `for (;;)` with `set(bucket, index); break;` on an empty
  bucket and `if (++i >= probes) { vfunc78(capacity * 2); return false; }`, then `return true;` last.
  The `while (data[bucket] != -1)` form gave 32.
- igMemoryPoolContextInfo 0x64 exact (`c2.txt`): `if ((info = func_001596D0(this, i)) != NULL)`
  (a declaration with initialiser and `if (info)`: 2 diffs, move/beqz order).
- igExternalInfoEntry 0x6C exact first try (`d1.txt`): if/else with two func_0013B360 calls.
## Open targets (in order)
- igExternalDirEntry 0x6C (0x1453C0): `_externalFilePath = file->_basePath` (igStringRef from
  char*), `vfunc9C(file->_userLoadFunction)` (slot 0x9C needs a parameter: rename
  `vfunc9C__18igExternalDirEntryFv` first), then if `_ref == NULL && !D_0046E81C` a
  `func_00167D20(D_00429E30, _entryName, _externalFilePath)` result switch (case 2 sets
  D_0046E81C = 1; case 1 nothing), then `func_0013B360(file, _index, _ref)`.
- igObjectDirEntry 0x6C, igMallocMemoryPool 0xD8/0xEC (not looked at).
- igEventTracker 0xA4/0xAC/0x9C: need the stack record class (ctor func_00144F60, dtor
  func_00145120(obj, -1)) with C++ symbols; not done.
- igEventTracker 0x74 colouring (row), then igLocationTable 0x64 and igMemoryDictionary 0x70/0x78.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`,
  the shared cast template, igMemoryPool slot 0x64, igMallocMemoryPool init/alloc/check and
  slots 0x188/0x18C.
## Avoid
- igEventTracker 0x74: declaration orders, `for`, `break` (row).
- igLocationTable 0x64: result/table declaration orders, `name` placement and assignment orders.
- igMemoryDictionary 0x70/0x78: orders already tried (alch213 rows).
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE [--keep]`; side-by-side diff in
  `build/try/alchemy_1169E0.chk`. alch222's `keep.sh`, `runv.sh`, `showasm.sh` in worker_tools.
## Rows to read
- `docs/hard-functions.md` igEventTracker 0x74 row, igLocationTable 0x64 row, igMemoryDictionary rows.
