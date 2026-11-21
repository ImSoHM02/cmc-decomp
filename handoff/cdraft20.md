# cdraft20 hand-off (2026-11-21)

Guarded (checkers clean, rows written): func_002B3B80 (game_2B2C00, proposed camera_node_orbit; 7 diff,
the 0.0f arguments of the second func_001DBCE0 call and one load order), script_op_entry_place_on_actor
(game_2C3500; 2 diff, the `or` before the `follow` store in case 1).
Left assembly: board_mesh_add_top (game_3B8680; kind compiler: the game inlines the empty igVec3f
constructor loop, 2.3 calls `__construct_array`; board_mesh_add_wall has the same loop, skip it too).
Worked: a local array where the game keeps `&a[1]`, `&a[2]` in saved registers (toolchain 5.5);
plain field stores where an inline constructor or `set` hoists a load; `s32 id = special_id_get(...)`.
Avoid: separate quaternion locals in func_002B3B80; a `u16 id`; a packing inline for entry pairs.
Open targets, in order:
1. pick.py from script_op_entry_copy (game_2C3500, m2c func_002C6720: steps, Track vtable call) on:
   script_op_4594B0_51, script_op_pad_edit_element, script_op_4243C0_42, camera_node_set_points,
   script_op_4157B0_14, script_op_415750_6 (no dead copies); script_op_459650_34 has 5, func_00328FD0 1.
2. script_op_actors_remove_by_clip, script_op_4594B0_40 (difference 19), file_init/file_decompress.
3. One try each: script_op_menu_actor_toggle_pick, func_0037C660 (rows).
Scripts: build/cdraft20/ (cdraft19's set with R = this worktree, plus pick.py).
Rows: hard-functions `func_002B3B80`, `board_mesh_add_top`, `script_op_entry_place_on_actor`.
