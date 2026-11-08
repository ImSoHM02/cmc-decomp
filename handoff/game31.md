# Hand-off: game31

All game units (`src/game/`) on cpatch4 (`2.3-991202-ra_sd-k25-ge-hl-df-pl`).
Quick per-function diff: `build/game31/fdiff.py UNIT FUNC -v` (game25's, copied from
`build/tools-shared/worker_tools/game30/`); edit the `#ifdef NON_MATCHING` body in place and re-run.
Left column is ours, right the game. The worktree guard refuses heredocs piped into `python -c`
and multi-step shells: use the Edit tool for source changes, one plain command per call.

## Worked (game31)
- Call operands read into locals before the body that builds a vector:
  `u16 time = (op[7] << 8) | op[6]; u16 mode = (op[9] << 8) | op[8];` then the floats, then
  `func_002B2810(cam, &pos, time, mode)`. Made `func_002C0920`, `func_002C2B50`, `func_002C1B50`.
  Look for the same in any opcode handler whose game code loads the trailing operand bytes early.
- `add.s` operand order follows a float local on the left: `f32 x = (s16)(...); pos.x = x + a->b;`
  declared next to its use (declared all together they are hoisted, worse).
- `pos.y = 0.4f + pos.y;` put the constant in `$f1` where `+=` swapped them (ruling asked).

## Open targets, in order
1. `func_002C1840` (3 diff): only `pos.x += D_004877F8->cur.pos.x` (game: pos.x in `$f1`, cam x
   in `$f0`, `add.s $f0,$f1,$f0`). `cam.x + pos.x` gives the order but swaps the loads. Try an
   `f32` local for the scaled x (`f32 x = 0.1f * (s16)...; pos.x = x;`) or a dump.
2. `func_002C1410`, `func_002C1340`: register colouring of the three conversions; rows list what
   failed. Likely needs a dump.
3. `func_002DCDD0`, `func_0031C5A0`, `func_00367350`: rows updated, 2-3 spellings each this lane;
   all register ties now past the attempt cap without a dump.
4. game30's items 4-5 (`func_003255E0`, `func_0038FBE0`) and game29's list.

## Avoid
- `func_002C1A30`: known difference 7 (`trunc.w.s` vs `fptosi`), no C spelling.
- The `addu` operand-order family (see `handoff/game30.md`).

## Rows to read
`docs/hard-functions.md`: the `game_2BFB00` rows (two), `func_002DCDD0`, `func_0031C5A0`,
`func_00367350`; `docs/matching-log.md` "## game31".
