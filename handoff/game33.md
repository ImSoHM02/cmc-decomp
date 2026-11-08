# Hand-off: game33

All game units (`src/game/`) on cpatch4 (`2.3-991202-ra_sd-k25-ge-hl-df-pl`).
Tools in `build/game33/`: `fdiff.py UNIT FUNC -v` (UNIT is the address part, e.g. `2DF9B0`;
scores a `NON_MATCHING` body in place, left column ours, right the game), `cmprep.py START.json
NOW.json` (97%+ game list), `rows.py` (this lane's row edits; rewrite it for yours). The worktree
guard refuses `&&` chains and `$(...)` values with git or sed: one plain command per call.

## Result (game33)
- No new exact function. The declaration lever (game32) only moves two named locals; it did
  nothing where one side is a compiler temporary (`func_0035F250`), a parameter copy
  (`func_0038FBE0`) or a single operand load (`func_002D1B50`, `func_002D1530`).
- `func_0038FBE0` now takes `UnkActor *` (the callers' type); same 2 diff.

## Open targets, in order
1. 97-99% functions whose rows show no cpatch4 lane yet (from `cmprep.py`): `func_003200A0`
   and `func_0031FF90` (game_31DE60 row), `func_00331F40` (probe temp slot order with named
   locals), `func_0036E150`, `func_0035E540`, `func_0035E910`, `func_0036F370`, `func_003182B0`,
   `func_00333900`, `func_0032BFF0`, `func_003168A0`, `func_0031EA60`, `func_00371840`,
   `func_00341E40`, `func_0032B350` (read each row first; several are multi-function rows).
2. `func_003B1780`: still waiting on the ruling (see game32).

## Avoid (past the cap without new evidence)
- All of game32's Avoid list, plus `func_002D1B50`, `func_002D1530`, `func_002E0A80`,
  `func_002DE5B0`, `func_0035F250`, `func_0038FBE0`, `func_003255E0`, `func_002CD190`.
- `func_00343AF0`: the row's next step (an inline `u16` helper) would be an invented wrapper.
- `func_003D7EB0` (parked: block-scoped array slots, loop padding).

## Rows to read
`docs/hard-functions.md`: the `game_2CF6A0` 1530/1B50 row, `func_002E0A80`, `func_002DE5B0`,
`func_0038FBE0`, the `game_35A5E0` DFA0..F250 row; `docs/matching-log.md` "## game33".
