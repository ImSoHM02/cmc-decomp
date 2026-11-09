# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch234 (from `e31d0b0`). See matching-log "## alch234".
## Done this lane
- igMemoryPool 0xF8 typed `vfuncF8(igEventRecord* record, unsigned int mask, int depth)`; tracked slots
  0xFC-0x134 typed (plain slot's arguments, then `unsigned int mask, int x2C, int x38, int x40, int x44,
  int depth`); 0xE4 `igResult vfuncE4(unsigned short count, unsigned int* sizes, void** blocks)` and 0xE8
  (+ `unsigned short* alignments`) in the base and the alias/arena/malloc/stack pools. 24 symbols renamed.
- All 16 slots 0xF8-0x134 exact from C and unguarded (base class only; no pool overrides them).
- Lever for 0x120/0x124: `if (count && sizes && blocks && result == D_0042B270)`. With `count != 0` MWCC
  zero-extends the `unsigned short` before the test and shares it with the loop bound.
## Open targets (in order)
- igArenaMemoryPool 0xEC: 16 diffs, hard-functions row (alch233 `s1.txt` second block; alch234 `b4.txt`).
  `record -= 4; vfuncF4(record - 4);` still folds to `- 8`. Next: a typed record pointer.
- Register work: igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary 0x70/0x78 (rows).
- Placeholder slots still left in igMemoryPool: 0x68, 0x148, 0x150 (and pure 0x70-0x78).
- Callers of the tracked slots are in game code (assembly); their argument meanings (x2C..x44) are
  still placeholders: look at a caller to name them (file/line words are likely).
## Avoid
- An `unsigned short` constructor parameter: MWCC re-extends it in the callee (`andi`, 24 diffs).
- A pointer local `igEventRecord* r = &record` stays in a register (worse).
- `continue` ifs with `t == 8 || t == 2 || t == 7` on a register local turn into a 7..8 range test.
- `char saved = *end;` in one line swaps registers in 0x9C-like loops: declare `char saved;` first.
- Bash `for f in ...; sed $f` loops are refused by the worktree guard: use `build/alch234/show.py NAME`.
## Tools
- `bash tools/lane/try.sh alchemy/alchemy_1169E0 FILE` restores the source on exit; `--keep` puts exact blocks
  back guarded. After a symbol rename run a full `ninja -j1` (resplit, about 5 minutes).
- `python build/alch234/show.py [-f] NAME` prints a function's asm on one line (gitignored; copy it).
- Rename helper pattern: `build/alch234/ren1.py`.
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md`: igArenaMemoryPool 0xEC row, igEventTracker 0x74 row.
