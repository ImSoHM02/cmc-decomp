# gametwin4 hand-off

Branch `worktree-agent-gametwin4`, from `5e02b04c`.

## Done (exact, bare)
- `func_002BA5B0`, `func_002B8BC0` (game_2B7750), `func_002E7950` (game_2E2C60),
  `func_00373660` (game_36EB00). Levers in `docs/hard-functions-done.md`.

## What worked
- Script-opcode twins: copy the twin's local order, then read each `or` in the game: the shifted
  byte as the first operand means `(op[n+1] << 8) | op[n]`. A value masked again across a null
  test wants a `u16` local, not `s32 x = (u16)...`.
- One `s32 n;` for both arms of an if/else where the game gives the arms different registers.
- `or` operand order follows when the operand's code is created: write a flag inline after the
  other operand (`func_00373660`) rather than as a local assigned first.

## Open, in order (rows in `docs/hard-functions.md`)
1. game_2B7750 row "`func_002B8930`, `func_002B89D0`, ...": try the lever above on the four left.
2. `func_002E7280`/`func_002E7400` (game_2E2C60): the call arguments `op[0..2]` load before the
   clamps; next is `board` first and `x`/`z` assigned from loaded locals.
3. `func_002E4C00`: base pointer folded on its first read; a C++ reference next.
4. Flag colouring row (`func_002B9280`, `func_002BB730`, `func_002B9580`, `func_002B8B50`):
   `(bool)` and `== NULL ? false : true` are worse; needs a dump.
5. Table-copy tail (`func_002BB350`, `func_002F57F0`, `func_002C36D0`): candidate compiler
   difference; struct copy of an extern table gives the same 4 diffs.

## Avoid
- `func_003B2B00`, `func_002DF330` (difference 3), `func_002CD750` (20), `func_003771E0`
  (unrolled stores), `func_002F3010` (many tries in its row).

Scripts: `build/gametwin4/` (`t.sh`, `bare.py` replaces a guarded region with a bare block,
`docs4.py`, the gamemid1 set).
