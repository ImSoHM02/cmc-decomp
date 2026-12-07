# cdraft46 hand-off (2026-12-02)

Guarded (equiv NOTE, behav OK): script_op_actor_remove_effect (game_2E2C60, 95 diff, 356 vs 358 words).
Open targets, in order:
1. script_op_actor_remove_effect: a ruling on the field-by-field colour copy with its overwritten `a` store
   (gives the game's bytes, 57 diff); then step 12's sprite test (the game addresses g_scene 0x185DC like an
   array element: try a `Sprite *sprites[2]` view, scene_sprite_delete indexes them) and the scale store order.
2. script_op_edit_board_entry_anim (game_2E7D50): first move `Board_isValid` and a null-checking stage-entry
   inline (unit-static copies in game_2CB350 and game_35A5E0; the two `Stage_entry` differ) into board.h/stage.h.
3. pick.py from script_op_add_marked_actor_parts down; brief item 2 (element_choice_list_rows,
   ai_decide_exchange_move, script_op_turn_order_choose, anim2d_key_msg_battle_objs_move) not tried.
Worked: `slot` declared before `op` and assigned after; one function-scope loop counter for two loops; the
step body inside `if (scene_is_built(...))` for the shared 0x80 return; `u16 leader = actor->entry` read before
the `follow` store; `g_stage->entryAt(i)` against strength reduction; `CamPose *saved` for `&saved->target`.
Avoid: `memcpy` for the colour (a real call); an `igVec4f(...)` temporary or by-value argument for the scale
(same order as a named local).
Rows: hard-functions.md (last of Open), matching-log "## cdraft46", toolchain.md 5.13 (last bullet),
renames.tsv block cdraft46 (two data names).
