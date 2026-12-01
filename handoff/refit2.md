# refit2 hand-off (2026-12-02)

Done: the 23 difference-3 rows rechecked; 9 keep `compiler 3` (the `sll sN, zero, k` start, `image2d_update`,
`script_op_card_find_record`). Exact and linked: `script_op_state_copies_alloc`, `hit_area_list_find_key`,
`msg_window_center_x`/`_y`; rows of `anim2d_mgr_*` and `image2d_free` moved to done.
Open targets, in order:
1. The inline-accessor lever (toolchain 5.13, last bullets): an `addu` with swapped operands came right
   through an inline returning the address (a byte-pair reader inline did not help `script_op_camera_add_distance`).
   Try it on other two-line `addu` order rows.
2. AI criterion cell index inline in `game/board.h` (target 2 of refit2, not started).
3. `board_set_grid`, `board_entry_link`, `ai_crit21_score`/`ai_crit48_score`, `script_op_camera_anim_time`:
   not retried.
4. `layer2d_find_slot_by_model_id`/`_unit_`: the game spills the id (`sw a1, 12(sp)`): try a by-value key
   union (header prototype change, callers in game_2B7750/game_2BB7A0).
5. Still assembly: `hit_area_list_find_flagged`, `battle_attack_calc_at`, `board_mark_sides_around`.
Avoid: declsweep on `script_thread_find_owner` and `script_op_board_slots_set_flags` (no change).
Rows: hard-functions.md lines with `log: refit2`; matching-log "## refit2".
