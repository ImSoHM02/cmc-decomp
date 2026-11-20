# cdraft5 hand-off (2026-11-20)

Open targets, in order:
1. `script_op_416260_0` (game_2F9AF0, 177; proposed `script_op_choice`): row has the body shape (loop with the choice inside, `return 0x80` after). Left: the game's `lh g_pad_held` + `andi` before the `or` (equiv WARN in ours), then colouring. Not kept.
2. `layer2d_draw_wave_unit` (game_31DE60, 224): row has the full C; behav HIT on the vertex counter store. Next: the counter update in place (no `UnkScene_takeVertices`) and the game's statement order.
3. Next by size (`build/cdraft5/lsasm.py`): `__dt__8UnkSceneFv` (296, row: loop-unrolling wall, one try), `func_003613E0` (304, grid parser: two `@hi`/`@ss` scans, hex digits), `func_0035F950` (316), `func_00360360` (320).
4. `func_003651C0`, `func_00362940`, `func_00364420`: wait on the game_35A5E0 local-template question (`D_005033A8`, rows).

What worked: tracing a guarded score change by putting a neighbour back to `INCLUDE_ASM` in a scratch copy (track_play_cues: the drop comes from `track_apply_colors`'s draft, not from a header type). `build/cdraft5/fn.sh UNIT FUNC` diffs a function in the full-build object against expected (put the body in bare first, restore after).
Avoid: judging a guarded body's regression from the objdiff base score alone; check the full-build object.

Rows to read: hard-functions rows for `track_play_cues` (game_32E630, cdraft5 note), `script_op_416260_0`, `layer2d_draw_wave_unit`, `func_003651C0`.
Scripts: `build/cdraft5/` (t.sh, ins.py, lsasm.py, unguard.py, putbody.py, getblk.py, fn.sh, norm.py; R is this worktree).
