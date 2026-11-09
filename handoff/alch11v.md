# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch227 (from `59e54cc`). See matching-log "## alch227".
## Done this lane
- Event record class `igEventRecord` (0x90 bytes, `_type` at 0) in `include/alchemy/igEventTracker.h`, with a
  static inline `operator delete` calling `func_0014F780`. `__ct__13igEventRecordFv` (0x144F60, calls
  `func_00145170(this)`) and `__dt__13igEventRecordFv` (0x145120, empty body; exact from C).
- igEventTracker slot 0x64 is `igResult vfunc64(int offset, igEventRecord* record)`, slot 0x90
  `void vfunc90(igEventRecord* record, char* buffer, int size)` (return type unknown). New
  `igResult::operator!=` in igObject.h (ruling wanted; drop it and write `!(a == b)` if refused).
## Open targets (in order)
- igEventTracker 0xA4: 30 diffs, block `build/alch227/a2.txt` (in the alch227 worktree's build dir; the
  text is also in the hard-functions row). Only the `_type` load grouping differs (row).
- igEventTracker 0x9C (body uses a stack copy of `_lock` at sp+0xFC: maybe a scoped-lock local; vfunc7C(1)
  before, vfunc74 after the 0x80-byte print loop of `_formatBuffer` via func_00164010/func_00164260),
  then 0x78-0x8C (all build a record). 0xAC does not use the record.
- The other two record constructors 0x144FC0 (memory events) and 0x145070 (markers, type 13) are
  still `func_` asm: name them as `igEventRecord` constructors once their argument types are known
  (memory pool slots 0x100-0x134 call 0x144FC0).
- igArenaMemoryPool / igStackMemoryPool 0xEC bodies; then register work: igEventTracker 0x74,
  igLocationTable 0x64, igMemoryDictionary 0x70/0x78.
- Skip: as in alch226's list (report-call functions outside the covered site-flag pattern, arena slots,
  `func_0014AD20`, the shared cast template, igMemoryPool 0x64, malloc init/alloc/check, 0x188/0x18C).
## Avoid
- 0xA4: one `&&` chain (33), two `continue` ifs (30), `switch` (34). `int i;` must be declared first.
- igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary: the orders in their rows.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE [--keep]`; diff in `build/try/alchemy_1169E0.chk`.
## Rows to read
- `docs/hard-functions.md` igEventTracker 0xA4 and 0x74 rows, igLocationTable 0x64, igMemoryDictionary rows.
