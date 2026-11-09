# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch222 (from `f72a588`). See matching-log "## alch222".
## Done this lane
- Renamed igLocationTable 0x74 to `vfunc74__15igLocationTableFUii`, header slot
  `bool vfunc74(unsigned int key, int index)` (every return is 0/1); byte-identical, own commit.
- igLocationTable 0x78 (`build/alch222/a2.txt`, a1.txt's head + 0x78), igMetaObject 0x40
  (alch220's `e1.txt` as drafted) and igMetaObject 0x2C (`c1.txt`) exact and unguarded.
  0x2C: release each field not shared with `_parent`'s list, then an inline setCount(0)
  spelled `if (0 >= (list->_data == NULL ? 0 : (int)(func_0014F670(list->_data) / sizeof(igObject*))))
  func_0014CC20(list, 0); list->_count = 0;`, then release `_children`.
- igLocationTable 0x74: guarded, 24 diffs, block placement only (row; `b5.txt` kept).
## Open targets (in order)
- igLocationTable 0x74 placement (row: next is a flag/`break` shape or a `while (!= -1)` loop).
- igContext 0x60 (`vfunc60__9igContextFPCc`): needs igContextExt slots 0x68/0x6C taking the
  context: func_0013A0B0(this, name) gives a meta, func_0013A2D0(this, meta) a found extension,
  else func_0015D620(meta, func_00160E30(this)), `ext->vfunc68(this)` (release + NULL on 0),
  func_00161B00(_pExtInstances, ext), release, `ext->vfunc6C(this)`. 0x6C takes igVisualContext*
  in the header: a signature question for the orchestrator before writing it.
- igMemoryPoolContextInfo 0x64 (loop over func_001596C0(this) items through func_001596D0,
  prints with func_00164010/func_00164260, calls item vfunc64), igMallocMemoryPool 0xD8/0xEC,
  igObjectDirEntry/igExternalDirEntry/igExternalInfoEntry 0x6C (not looked at).
- igEventTracker 0xA4/0xAC/0x9C: need the stack record class (ctor func_00144F60, dtor
  func_00145120(obj, -1)) with C++ symbols; not done.
- igEventTracker 0x74 colouring (row), then igLocationTable 0x64 and igMemoryDictionary 0x70/0x78.
- Skip: functions calling `func_00167BD0` (report3), igArenaMemoryPool slots, `func_0014AD20`,
  the shared cast template, igMemoryPool slot 0x64, igMallocMemoryPool init/alloc/check and
  slots 0x188/0x18C.
## Avoid
- igLocationTable 0x74: early `return true` forms (50-63 diffs), `data`/`hash` locals.
- igEventTracker 0x74: declaration orders, `for`, `break` (row).
- 0x64: result/table declaration orders, `name` placement and assignment orders (alch216 row).
- igMemoryDictionary 0x70/0x78: orders already tried (alch213 rows).
## Tools
- `build/alch222/keep.sh FILE...` (try.sh --keep per file), `runv.sh`, `showasm.sh`.
  Guarded put: `python tools/lane/try.py put alchemy/alchemy_1169E0 FILE` with `#nm` after `//==`.
## Rows to read
- `docs/hard-functions.md` igLocationTable 0x74 row (alch222), igEventTracker 0x74 row.
