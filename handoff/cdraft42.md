# cdraft42 hand-off (2026-12-02)

Done: guarded drafts view_input_update (game_2A7270, sched), entry_chain_set_own_color and
entry_chain_set_rgb (game_337FF0, compiler 22), script_op_4152E0_2 (game_2BB7A0, colour; soft-triage entry).
Headers: StageEntry.ownColor (0x106), IntListPair.color (0x10) in stage.h. game_2A7270: ViewInput.view matrix,
the rotate helpers' (matrix, axis, degrees) parameters, func_002A9540 on Trackball (renames.tsv: trackball_set_rot).
Open targets, in order:
1. pick.py from anim2d_draw down (220+), script_op_cam_load_clips, script_op_card_image_load (script_op_4152E0_2's twin
   shape: use its draft as the template, with the `Actor *` local per branch).
2. script_op_4152E0_2: `owner`/`entry` as `s32` locals to drop the masked saved-register copies.
3. view_input_update: a stick-test spelling 2.3 does not carry across the vec3_set call (one load CSE left).
4. snd_load_queue_update, board_cell_nearest_free, battle_obj_apply_position: not retried here.
Worked: an `Actor *actor = &g_board_actors[i]` local keeps 0x130 on the load (direct `g_board_actors[i].info` lands on a split
label); aggregate locals declared in the game's stack order; `igVec4f(member).w` keeps the copy's loads.
Avoid: `ColorRGBA` struct copy for entry_chain_set_own_color's shown bytes (sp-relative, no gain).
Rows: hard-functions.md (end of Open, `log: cdraft42`), soft-triage.md, toolchain.md 5 (three bullets), matching-log "## cdraft42".
