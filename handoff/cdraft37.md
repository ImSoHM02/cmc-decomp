# cdraft37 hand-off (2026-12-01)

Done: script_op_points_panel exact (game_341B00); cam_anim_load_clips guarded draft (193, compiler 19);
game_frame read, row only (prototype blockers).
Open targets, in order:
1. pick.py: script_op_attack_pair_place (game_37E970), cam_anim_base_matrix, stage_lights_build_scene,
   ai_decide_queued_order (not tried).
2. game_frame (game_2B2C00): needs a ruling on calls that pass arguments the callees' drafts do not take
   (actors_update, card_update) and header prototypes for pads_update, board_update, g_light_set.
3. cam_anim_load_clips: four dead copies (difference 19), the `bltzl` clamp of `entry`, `group & 0xFF`.
4. board_grid_build_mesh, script_op_stage_entry_menu: rows unchanged.
Worked: a byte field held in an `s32` local instead of `u8` (one register, not two); then declsweep twice
(about 90 builds) and one manual swap for the last colour pair.
Avoid: `bool` for the clip-ready test in game_3654B0 (gives `beqz`, the game has `beqzl`).
Rows: hard-functions.md (cam_anim_load_clips, game_frame); done: script_op_points_panel; log: matching-log
"## cdraft37".
