# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch232 (from `d2da83e`). See matching-log "## alch232".
## Done this lane
- igEventTracker 0x78 retyped (16 arguments, `vfunc78__14igEventTrackerFiiPiPiPiPUiPUiPUiPUiPUiPUiiiPUiii`)
  and exact, unguarded. igEventRecord fields added: `_x04` (record index), `_x14` (marker id).
- Levers that worked on 0x78: list every unused value 0..15 as an empty `case` before one `break;`
  to get the 16-entry jump table (ruling wanted); one `int type;` at the top assigned in both loops;
  `record._x04 > last` gives `slt at`; the positive `&&` form for the type test
  (`record.getType() != 3 && type != 8 && type != 2 && type != 7`) with `type = record._type;` before it.
## Open targets (in order)
- Record constructors 0x144FC0 / 0x145070 (matching-log "## alch228"), then rename `__ct__13igEventRecordF...`.
  0x144FC0: `func_00145170(this)`, then stores a1 at +0, a2 +8, a3 +0xC, t0 +0x10, t1 +0x2C, t2 +0x30,
  t3 +0x34, stack 0x90/0x98/0xA0 at +0x38/+0x40/+0x44; returns this. The argument types need the
  callers (the memory pools' event slots) before the mangled name can be chosen. Not started.
- igArenaMemoryPool / igStackMemoryPool 0xEC; then register work: igEventTracker 0x74, igLocationTable 0x64,
  igMemoryDictionary 0x70/0x78.
## Avoid
- Two reads of one field that MWCC should keep apart: a pointer local `igEventRecord* r = &record` stays in a
  register (worse); an accessor works, a field read twice does not.
- `continue` ifs with `t == 8 || t == 2 || t == 7` on a register local turn into a 7..8 range test; the
  positive `&&` form with `(*n)++` inside does not.
- A second `switch` in the same function (for 2, 7, 8) changed the first switch's code: 165 diffs.
- `char saved = *end;` in one line swaps registers in 0x9C-like loops: declare `char saved;` first.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE` restores the source on exit. After a symbol
  rename, run `ninja -j1 build/expected/alchemy/alchemy_1169E0.o` first (resplit). `--keep` puts an
  exact block back guarded. Rename helper pattern: `build/alch232/ren1.py`; block variant helpers
  `mk.py`, `cat.py`, `var.py` in the same folder (copy them, they are gitignored per lane).
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md` igEventTracker 0x74 row; matching-log "## alch228" for the record constructors.
