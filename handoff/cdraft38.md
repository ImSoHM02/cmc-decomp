# cdraft38 hand-off (2026-12-01)

Done: game_frame's callees have header prototypes (actors_update and card_update take the argument the game
passes); script_op_attack_pair_place and cam_anim_base_matrix are guarded drafts (equiv NOTE, behav SOFT).
Open targets, in order:
1. pick.py: stage_lights_build_scene (game_3239B0), ai_decide_queued_order (game_3BC880): not tried.
2. game_frame (game_2B2C00): draft written (row has its spelling); kept out because 2.3 inlines
   anim_update_in_range (defined earlier in the unit). Settle that file-order question first.
3. cam_anim_base_matrix: the six angle-wrap loops (game jumps to a bottom test; shared with
   xform_turn_to_angles_wrapped).
4. script_op_attack_pair_place: frame order and the z-first conversion.
Worked: `s32` locals for byte or halfword ids (no `andi`); one `f32` local stored to three axes (writing the
expression three times is not CSE'd); scalar `f32` locals instead of a struct with a constructor (FPRs);
a data float (D_004171A0) where the game loads a constant with `lwc1`.
Avoid: `for (;;) { if (!(x < k)) break; }` for the wrap loops (further off than `while`).
Rows: hard-functions.md (game_frame, script_op_attack_pair_place, cam_anim_base_matrix); soft-triage.md;
toolchain.md 5.8 (two lines); log: matching-log "## cdraft38".
