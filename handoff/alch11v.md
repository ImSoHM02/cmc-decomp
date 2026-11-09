# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch229 (from `993a8ef`). See matching-log "## alch229".
## Done this lane
- `igSemaphoreLock` now lives in `include/alchemy/igSemaphore.h`; 0x84 (guarded) and 0x9C (exact) use it.
- igEventTracker 0x9C exact. 0x88 retyped `int vfunc88(int* index)`, guarded (53 diffs, only the type test).
## Open targets (in order)
- The type-test reload shared by 0x84, 0x88 and 0xA4 (rows): the target loads `_type` for the test against 3,
  then reloads it into a0 in the beq delay slot for 8, 2, 7. Front-end CSE merges every spelling tried so far
  (getter member, inner local, switch). Next: a store or call between the loads (does vfunc64 take the record
  through a reference used again?), or reading the 3 test through a pointer `igEventRecord* r = &record`.
- igEventTracker 0x78, 0x7C, 0x8C (all build a record; 0x8C is likely 0x88's sibling).
- Record constructors 0x144FC0 / 0x145070 (see alch228 notes in matching-log), then rename `__ct__13igEventRecordF...`.
- igArenaMemoryPool / igStackMemoryPool 0xEC; then register work: igEventTracker 0x74, igLocationTable 0x64,
  igMemoryDictionary 0x70/0x78.
## Avoid
- Type tests: `&&` chain, nested ifs, `continue`s, joined to vfunc64 test, bool helpers, getter (free or
  member), inner `type` local, `switch` (cases emit in reverse source order).
- `char saved = *end;` in one line swaps registers in 0x9C-like loops: declare `char saved;` first.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE` restores the source on exit: put bodies for real with
  `python tools/lane/try.py put UNIT FILE`. Dumps: `python tools/mwdump.py SRC FUNC`, then
  `tools/mwdump_read.py DIR --function N` (igEventTracker 0x84 was N=1136).
## Rows to read
- `docs/hard-functions.md` igEventTracker 0x84, 0x88, 0xA4, 0x74 rows.
