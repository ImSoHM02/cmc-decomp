# cdraft35 hand-off (2026-12-01)

Done: new guarded drafts script_op_stage_entry_menu (13, colour), script_op_entry_rotate (218, sched) and
script_op_points_panel (259, stack); script_op_duelists_setup has a row but stays assembly (equiv WARN, unroll).
Open targets, in order:
1. script_op_stage_entry_menu (game_378090): only `op` (s3) and `dir` (s0) swapped; everything else matches.
2. script_op_points_panel (game_341B00): frame 0x10 too big; try a shared `width + 0x28` local, `element` once.
3. script_op_entry_rotate (game_2C3500): the axis step as a unit-local inline; operand reads in the game's order.
4. From cdraft34: script_op_actors_move_onto_board (13), script_op_ai_pick_actor (82), script_op_part_list_page
   (48) were not tried this lane.
5. `python tools/pick.py`: script_op_element_choice_apply (game_385700, switch on 0x11C-0x123), board_grid_build_mesh.
Worked: declarations without initialisers, set in statements in the game's load order (schedule right, colours by
declaration order); an if/else `slot` for `g_board_actors[...]` indexed once.
Avoid: `u16` for BattlePlayer unk1E-unk22 in battle.h (changes matched script_op_points_store_player).
New script op prototypes went into the units' own prototype lists (no script-op header exists yet).
Rows: hard-functions.md (search the names); log: matching-log.md "## cdraft35".
