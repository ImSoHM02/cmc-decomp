# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch228 (from `09ba400`). See matching-log "## alch228".
## Done this lane
- igEventTracker slot 0x84 retyped `int vfunc84()` (counts live records: not type 3, 8, 2, 7, under `_lock`);
  guarded body, 34 diffs. It defines a proposed scoped-lock struct `igSemaphoreLock` (ctor `vfunc7C(true)`
  if set, dtor `vfunc74()` if set) inside the `NON_MATCHING` block, ruling wanted: with it every lock
  instruction of 0x84 matches (stack copy of `_lock`, doubled `move v0,s0`). 0x9C has the same lock shape.
## Open targets (in order)
- The type-test puzzle shared by 0x84 and 0xA4 (rows): the target reloads `_type` into a0 in the delay slot
  after the test against 3. A getter for the 3 test only (`recType(record) != 3`, then `record._type` for
  8, 2, 7) does reload, but into v1 after a nop (36 diffs). Next: the getter as an `igEventRecord` member
  in the header (`this` pointer), or a dump of the getter variant.
- igEventTracker 0x9C with the scoped lock once ruled (if refused, explicit `if (lock) lock->vfunc7C(true)`
  will not give the stack copy), then 0x78, 0x7C, 0x88, 0x8C (all build a record).
- The record constructors 0x144FC0 (this, type, then words 0x08, 0x0C, 0x10, 0x2C, 0x30, 0x34, 0x38,
  0x40, 0x44: ten ints/pointers) and 0x145070 (type 13; words 0x14, 0x18, 0x1C, 0x2C, 0x30, 0x34, 0x38,
  0x40, 0x44): both call `func_00145170(this)` first; argument types from the memory-pool callers.
- igArenaMemoryPool / igStackMemoryPool 0xEC bodies; then register work: igEventTracker 0x74,
  igLocationTable 0x64, igMemoryDictionary 0x70/0x78.
- Skip: as in alch226's list.
## Avoid
- 0x84/0xA4 type tests: `&&` chain, nested ifs, `continue`s, joined to the vfunc64 test (34-35); bool
  helpers (36-38); `switch` (36-37). `int i;` must be declared first.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE`; diff in `build/try/alchemy_1169E0.chk`.
  alch228's generators `build/alch228/gen*.py` and `runv.sh` (copied to worker_tools if kept).
## Rows to read
- `docs/hard-functions.md` igEventTracker 0x84, 0xA4 and 0x74 rows, igLocationTable 0x64, igMemoryDictionary.
