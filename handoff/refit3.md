# refit3 hand-off (2026-12-02)

Done: gate entries for `script_op_attack_each` (defuse, swapped `addu` operands with the same sum) and
`script_op_actor_move_pad_choice` (refingerprint); `script_op_image2d_fade_color` (57), `board_grid_resize` (65),
six AI criterion score handlers (`w * z`, 2-3 words each) closer; `board_mark_sides_around` guarded C (582).
Rows re-fitted: `image_rect_is_empty`, `entry_chain_set_own_color`, `anim2d_key_msg_color`, `ai_crit21_score`.
Open targets, in order:
1. `battle_attack_calc_at` (still assembly, 628 words): draft from the typed m2c draft; `AttackSideState` is in battle.h.
2. The AI criterion w/z register pair (8 functions, 2 words each): no C spelling found; a register dump next.
3. `board_mark_sides_around`: 2.3 hoists the kind constant out of the wedge loops (toolchain 5.9 small-constant hoist).
4. `layer2d_find_slot_by_model_id`/`_unit_` key union, `board_set_grid`, `board_entry_link`, `script_op_camera_anim_time`: not tried.
Avoid: a shared cell-index inline (no gain over the plain `w * z`); `ai_crit21_score` with the two `return 20` tests merged (worse).
Rows: hard-functions.md lines with `refit3`; matching-log "## refit3"; toolchain 5.13's last two bullets.
