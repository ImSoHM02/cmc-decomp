# cdraft22 hand-off (2026-11-21)

Guarded (checkers clean, rows written): script_op_4157B0_14 (game_2D2310, 24 diff colour; proposed
script_op_actor_place_at_cursor), script_op_parts_list_by_element (cdraft21's m1, 214 diff).
Left assembly with comment and row: camera_node_set_points (full build about 20 diff with
`build/cdraft22/c7.txt`, but the objdiff base object inlines camera_node_free_points, so the checkers
WARN; test full-build codegen with bare.py + ninja on build/src/... + fdiff.py), script_op_415750_6
(180 diff, `w1.txt`: the game's 12-byte target copy). One try each, no gain: entry_copy, board_timer_add_card.
Worked: a byte offset `off` stepped beside `i`; a loop-body `u16 frames = steps` that spills `steps`;
nested if statements where a ternary flips the branch layout.
Avoid: declaration-order sweeps on script_op_4157B0_14 (all 24).
Open targets, in order:
1. script_op_actors_remove_by_clip, script_op_4594B0_40, file_init, file_decompress (difference 19).
2. script_thread_run, script_op_4594B0_3, func_00328FD0 (1 dead copy), then pick.py on.
Rows: hard-functions `camera_node_set_points`, `script_op_4157B0_14`, `script_op_415750_6`.
Scripts: build/cdraft22/ (cdraft21's set, plus bare.py, fdiff.py, fwdcall.py).
