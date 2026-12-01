# refit1 hand-off (2026-12-02)

Done: every row that named a closed compiler difference (2, 5, 7, 8, 9, 28, 31, 32) rechecked and re-fitted
with its kind now; `byte_rect_contains` exact and linked (row in hard-functions-done.md); five AI criterion
scores (game_3BC880) down to the cell index colouring. Only `hit_area_list_find_flagged` (assembly) keeps
`compiler 32`.
Open targets, in order:
1. The AI cell index colour (`ai_crit10/11/25/26/38/39/40/49_score`, `script_op_actors_settle`): the game loads
   the grid's `w` into the grid pointer's register and the z cell into a new one. refit4's lead for
   `func_00377B20` (an inline width getter, so `w` is coloured before the z conversion) fits; needs a ruling.
2. `script_op_camera_anim_time`: exact in the objdiff base object, 4 lines in the full build (fprcheck1 shape).
3. Two-line rows: `ai_crit21_score`/`ai_crit48_score` (loop invariant order), `msg_window_center_x`/`_y`
   (`addu` operand order), `script_op_camera_add_distance`, `board_set_grid`, `battle_exp_level_scale`.
4. The game_38C400 table getters: the game keeps the table address in a register (row 561, toolchain 5 notes).
5. `hit_area_list_find_flagged`, `battle_attack_calc_at`, `board_mark_sides_around`: still assembly, not drafted.
Worked: `>=` with the score inside the block for `return 0 / return N` tests; one `&&` chain for range tests.
Avoid: term order, operand order, grid locals and declsweep on the cell index (no effect).
Rows: hard-functions.md lines with `log: refit1`; matching-log "## refit1"; toolchain.md last three bullets.
