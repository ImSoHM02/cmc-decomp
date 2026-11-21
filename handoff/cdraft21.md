# cdraft21 hand-off (2026-11-21)

Guarded (checkers clean, rows written): script_op_entry_copy (game_2C3500, 25 diff, colour: op/entry
swap s0/s1), script_op_4243C0_42 (game_3A63C0, 20 diff, colour; unit-local BoardTimerCard view),
script_op_pad_edit_element (game_39B9F0, 186 diff, sched).
Left assembly with comment and row: script_op_4594B0_51 (game_385700, 214 diff: 2.3 hoists the
global addresses out of the outer loop, the game does not).
One more try each, no change: script_op_entry_place_on_actor (2), camera_node_orbit (7).
Worked: three float locals declared `x, z, y` to get the game's z, x, y order; `u8 code = op[1]` at
function level for the `andi` at a u16 call; `s32 slot = stage_find_id(...)` before `entries[slot]`;
u16 bitfields narrow to bytes as the game's; an `Actor *` stepped beside `i` for actor loops.
Avoid: block-scoped `entry` in script_op_entry_copy (moves the 0.0f registers); a ternary for a
wrap-around step whose game form stores on each arm (behav_check SOFT).
Open targets, in order:
1. pick.py from camera_node_set_points on: script_op_4157B0_14, script_op_415750_6.
2. The Next cells of the rows above (entry_copy op/entry colouring; 4243C0_42 the g_board register).
Rows: hard-functions `script_op_entry_copy`, `script_op_4594B0_51`, `script_op_pad_edit_element`,
`script_op_4243C0_42` (after `script_op_entry_place_on_actor`).
Scripts: build/cdraft21/ (cdraft19's set with R = this worktree); drafts m1.txt (4594B0_51).
