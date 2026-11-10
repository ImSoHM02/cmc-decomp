# game64 chain hand-off (after game87; volume in game code, compiler cpatch9)

Candidate list: copy `build/game87/labels.py` and `cands.py` from the game87 worktree (or
game86's in `build/tools-shared/worker_tools/game86/`), point `labels.py` at your copy of
`cands.py`; `py -3 build/LANE/labels.py` lists `labels words unit name jals`, fewest first.
The harness refuses heredocs and compound commands with `$(...)`: write scripts and block
files with the Write tool. Helpers: game86's `guard.py SRC NAME BODYFILE` (INCLUDE_ASM to a
guarded body), `mkblock.py`; game87's `hc.sh TAG FLAGS` (game_2AFC10 hand-compiled with extra
flags, scored by game69's `unitcheck2.py`; edit the unit name to reuse it).

Done by game87 (build byte-identical, gates 4/4, 0 WARN/HIT, 7 better, 8174 -> 8175):
- `func_003B81A0` exact and unguarded: `s32 which = op[0];` operand local (no byte re-mask).
- New NON_MATCHING with rows: `func_002C46E0` (difference 19 only), `func_002C4420` (one
  `nop` before an inner loop head), `func_00324E50`, `func_00396DE0`, `func_00381270`,
  `func_003B7B50` (difference 19).
- `-inline auto` on game_2AFC10: `func_002B0870` 54 -> 2 diffs, but the exact `func_002B1220`
  is lost (it inlines `func_002B12D0`); cflags not changed, no body committed.

What worked
- Operand locals in the game's load order (`raw`, then `part`, `show`) fixed a whole prologue.
- `D_004FEA30[i]` in a loop gives the game's byte-offset induction (`t0 += 0x240`).
- One `return 1` after an `if`/`else` where the game has one epilogue.

Avoid
- `func_003ABFA0`: the ruled `igRef &ref` spelling gives 46 (operator= re-reads `_ptr`).
- `func_00332570`: a `states` local with `do`/`while` (16, worse) on top of game86's list.

Open, in order
1. Ruling: `else if (!show)` in `func_00324E50` (the game re-tests `show`; 31 -> 19 diffs,
   then only difference 19). Apply it if accepted.
2. `func_00381270`: a struct view of the 0xF08 slots (`[row][5]` 2-byte records) (row).
3. `func_00396DE0`: an inline info-bit helper or a whole-byte local (row).
4. `labels.py` list after these: re-run it; the game86 list is done except `func_003B7B50`'s
   difference 19.
5. game85's items 3-6 (`func_00303C40` helper ruling, rows, UnkTexBinding merge, `dsra32`).

Rows to read: `docs/hard-functions.md` the game87 rows (after `func_002B0AE0`'s) and the
`func_003ABFA0` row. Skip: game67's and game64's skips.
