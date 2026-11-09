# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch235 (from `6e08201`). See matching-log "## alch235".
## Done this lane
- igArenaMemoryPool 0xEC exact and unguarded. Levers: the record offset as if/else (`- 10` / `- 8`;
  the if-only form swaps a1/a2 and puts the record in the argument register), `unsigned int* raw =
  (unsigned int*)(record - 4);` before `_nFrees +=`, then `vfuncF4((void*)((int)raw - 4))`.
  Integer arithmetic keeps the two `addiu`s; every pointer spelling folds them to `- 8`. Needs a ruling.
- No code calls igMemoryPool 0xFC-0x134 (all asm searched with `build/alch235/vcalls.py 0xFC ...`;
  pass offsets with `0x`, a bare `FC` is refused by the guard). x2C..x44 have no caller to name them.
- igMemoryPool 0x68/0x148/0x150 read, not typed (game-engine.md, proposed-names.md):
  - 0x150 `void (igEventTracker* tracker)`: base `if (tracker) igRef<igEventTracker>::release(tracker);`;
    alias `_eventTracker = tracker;`; arena/stack first `if (tracker && func_00160E30(tracker) == this) return;`.
  - 0x148 `void (const char* title)`: title line when `title && *title`, then 0xB4/0xB8/0xA0 values.
  - 0x68 returns bool/int; walks D_00470AB8 then D_00470AB0 backwards, 1 if a pool's 0x7C and 0x64 hold.
## Open targets (in order)
- Type 0x150/0x148/0x68 in igMemoryPool and every override (alias, arena, malloc, stack): one rename
  edit with `build/alch234/ren1.py`'s pattern, full `ninja -j1` (resplit), then write the bodies.
- Register work: igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary 0x70/0x78 (rows).
- game72's `func_002AFEB0`: member-wise `igQuaternionf::operator=` in igTypes.h (not tried; full gates
  must show no exact function lost).
## Avoid
- An `unsigned short` constructor parameter: MWCC re-extends it in the callee (`andi`, 24 diffs).
- `char saved = *end;` in one line swaps registers in 0x9C-like loops: declare `char saved;` first.
- Compound bash commands (heredoc + cd + run) are refused by the worktree guard: write files with
  the editor and run one plain command.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE -v` (one block per function per file; `--keep`).
- `python build/alch235/show.py NAME` (copied from alch234) prints a function's asm on one line.
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md`: igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary 0x70/0x78.
