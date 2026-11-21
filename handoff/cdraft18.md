# cdraft18 hand-off (2026-11-21)

Exact: script_op_4594B0_7 (game_37E970, 800 bytes; proposed script_op_actor_grow_slide_in). Levers: declaration
order op, actor, time; `f32 x, z, y;` loaded x, z, y; the stage entry in a block local before the vector stores.
Guarded (checkers clean, rows written): script_op_part_list_build (sched, 7 diff), func_0037C660 (111 diff with
`s32 found`; the bool form is 35 diff but equiv WARN, see its row).
Not scored: script_op_menu_actor_toggle_pick: false label D_003B3960 inside it (row; draft in build/cdraft18/m1.txt).
Avoid: a `u16 card = id / 5` local in part_list_build (worse); `u32`/`s64 found` in func_0037C660 (merges exits).
Open targets, in order:
1. script_op_424660_12 (game_3B1960; irregular switch, no dead copies), func_002B3B80 (game_2B2C00),
   script_op_actors_remove_by_clip and script_op_4594B0_40 (difference 19: 1 and 2 dead copies),
   file_init / file_decompress (game_2AFC10; difference 19).
2. pick.py from board_mesh_add_top (game_3B8680) on; build/cdraft18/d19.py NAME... counts dead copies after `b`.
3. script_op_cell_side_values: switch as cases 3/2/1 or an if chain (row).
Scripts: build/cdraft18/ (cdraft17's set with R = this worktree, plus d19.py, addrow.py).
Rows: hard-functions `script_op_part_list_build`, `func_0037C660`, `script_op_menu_actor_toggle_pick`.
