# cdraft6 hand-off (2026-11-20)

Open targets, in order:
1. `func_0030AE40` (game_30A050, 280 instructions, signed number writer): not started. m2c draft in `build/tools-shared/m2c/game/game_309F50/`; the digits come from `__umoddi3`/`__udivdi3` (m2c names them func_002A5950/func_002A53D0) but the range test against -limit/limit (limit = 10^width, s32) is a signed 64-bit `slt`; the overflow branch tests the sign of the limit (v1), not of the value; digit glyphs are 0x80 + digit, 0x7F a sign glyph (flag 0x2000), 0x9B/0x89 overflow fill (flag 0x800), `mark` (s8, a3) written after each glyph when >= 0.
2. `func_00362940` (game_35A5E0): row 1063; the first compare uses the raw `s32 x` in ours (behav HIT). Try a spelling whose compare reads the masked copy, then the frame.
3. game_30A050 number writers: compiler mechanism 1 left (row 334); no more C levers known.
4. From cdraft5: `script_op_416260_0`, `layer2d_draw_wave_unit`, `func_003613E0`.

What worked: putting the refC0 release in `script_op_board_new_ref`'s spelling (34 -> 30); entry-tested `do`/`while` cell loops for 35A5E0 (129 -> 39); an `s8 digit` local for the game's 64-bit extension.
Avoid: `board_highlight_build` for `func_00367E90` (different functions); `(u8)` casts at the step subtraction (refused).

Rows to read: hard-functions rows for `func_00364420` (1062), `func_003651C0` (263), `msg_buf_put_number` (334), `func_00362940` (1063).
Scripts: `build/cdraft6/` (t.sh, ins.py, putbody.py, getblk.py, row.py (row edits), gk.py/gk30.py (gate_known edits), ed30.py; R is this worktree).
