# worldh1 hand-off (2026-11-19)

Open targets, in order:
1. `func_00365C60` (game_3654B0, 482 asm lines, soft-double calls `func_002A6D00`/`func_002A6A50`/`func_002A7170`): not written.
   Board view there is `UnkBoardView` (include/game/board.h); add `worldHeight` to the unit's view.
2. `func_00395A00` (game_38C400), `func_003AEC20` (game_3AC190): not written, no twins.
3. `func_00328AE0` (game_3239B0, guarded, 165 lines): only the sign extensions of the four cell coordinates left
   (row in hard-functions.md). Blocks `build/worldh1/w1`-`w20.txt`; w9 is the committed one.
4. `func_002C24B0`: the actor position is `UnkActorVec4` (no conversion to `UnkWorldPos`), so the
   conversion-temporary form of `func_002CEAA0` needs a header change (orchestrator).

What worked: a const-reference member inline for every call that takes `UnkWorldPos` by value from a
converted igVec4f (`worldHeight`, and `cellAt` for `func_00328E70`): it gives the game's copy and frame.
Avoid: all-`s16` locals for float-to-cell compares (2.3 drops the x pair's extension: behav_check HIT).

Rows: hard-functions.md `func_00328AE0` (last row); matching-log `## worldh1`.
Scripts: `build/worldh1/guard.py UNIT FUNC TAG [bare]`, `t.sh UNIT TAG`, `putbody.py`.
