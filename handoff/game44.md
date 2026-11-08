# game44 hand-off (2.3 register dumps, game code, chain game42)

Base: main b8b1722. Read first: `docs/matching-notes.md` section 4 ("2.3 register rule",
"2.3 numbering"), log `## game44`, and the rows of the five targets below.

## Done
- No new exact function. `func_00389CB0` from 7 to 2 words (guarded body updated).
- `D_0048F810`/`D_0048F82C` declared as one `UnkTrackHeap` (game_2B2C00); relocations unchanged.

## What the dumps showed
- FPRs are coloured highest virtual number first, like GPRs. In `func_00367350` and
  `func_003255E0` the game colours the variable (`left`, the first u32 conversion) before the float
  constant temporary; ours colours the temporary first. A float constant local is propagated.
- `op` in `func_00389CB0` stays a user variable only with two definitions (`op = code; op += pos;`);
  every single-definition spelling is propagated and re-created as the lowest CSE variable.

## Open targets, in order
1. `func_00389CB0`: 2 words; the `code` load goes into `$s0` directly (game `$v1`, then `addu`).
   Find a single-definition `op` that is not propagated (a dump of `build/game44/c3.c` vs `c4.c`).
2. `func_002E0A80`: the game's `slt $at; bnez` is the `blt` pseudo; find a C shape that lowers
   to a branch on `p < m` (`ge_vreg` keeps `$at` for `<`; `!(p < m)` folds to `>=`, 13 diff).
3. `func_002B5E80`: dump the struct form; the count is still hoisted (10 diff).
4. `func_00367350`, `func_003255E0`: need the constant numbered below the variable.
5. Not reached: `func_003842E0`/`func_00384200`, the rest of `build/game44/list97.txt`.

## Avoid
- try.sh blocks: copy the body up to the closing brace only (no `#else`), or the build fails.
- Changing an extern's type: also update the guarded `NON_MATCHING` body, try.sh restores the source.

## Scripts (build/game44/, untracked)
- `dd.sh UNIT SIG FUNC NAME...` (body file = signature to closing brace), `sub.py`, `fdiff.py`,
  `docs44.py` (row appends + log insert), blocks `c1.c`-`c7.c`, `m0.c`, `m5.c`, `p0.c`, `p1.c`, `q0.c`.
