# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch231 (from `dec7ec4`). See matching-log "## alch231".
## Done this lane
- Retyped igEventTracker 0x60, 0x7C, 0x8C, 0x98 (symbols renamed; a symbol rename resplits, ~1 min,
  and makes the gates rebuild every unit, ~10 min at -j1: start the gates by minute 10 if you rename).
- igEventRecord fields: `_size` 0x0C, `_name` 0x30, `_x40`, `_x44`, `_callStack` 0x48 (`unsigned int*`).
- igEventTracker 0x8C exact (lever: `if (!record._callStack) continue;` as its own statement after
  the `&&` chain). 0x7C exact (lever: new accessor `igEventRecord::getSize() const`, ruling wanted;
  the plain field in `+=` loads `*size6` first).
## Open targets (in order)
- igEventTracker 0x78 (0x1422A0, 0x3D0 bytes): 12 arguments (a1 first, a2 last with the same -1 rule
  as 0x7C, a3/t1/t2/t3 int*, t0 an optional `int[32]` counter cleared by `memset(.., 0, 0x80)` and
  indexed by `_type` when 0 <= type < 32, four more int* on the stack at 0x170..0x1A0), a 16-case
  jump table on `_type` (`jtbl_00429CD0`), the 0x7C loop shape (vfunc80 skip loop, then the
  vfunc64 != D_0042B270 do-while). Start from 0x7C's body (`build/alch231/b3.txt`).
- Record constructors 0x144FC0 / 0x145070 (matching-log "## alch228"), then rename `__ct__13igEventRecordF...`.
- igArenaMemoryPool / igStackMemoryPool 0xEC; then register work: igEventTracker 0x74, igLocationTable 0x64,
  igMemoryDictionary 0x70/0x78.
## Avoid
- Two reads of one field that MWCC should keep apart: a pointer local `igEventRecord* r = &record` stays in a
  register (worse); an accessor works, a field read twice does not.
- `continue` ifs with `t == 8 || t == 2 || t == 7` turn into a 7..8 range test.
- `char saved = *end;` in one line swaps registers in 0x9C-like loops: declare `char saved;` first.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE` restores the source on exit. After a symbol
  rename, run `ninja -j1 build/expected/alchemy/alchemy_1169E0.o` first (resplit). Put bodies with
  `python tools/lane/try.py put --guard UNIT FILE`. Rename helpers: `build/alch231/ren1.py` pattern.
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md` igEventTracker 0x74 row; matching-log "## alch228" for the record constructors.
