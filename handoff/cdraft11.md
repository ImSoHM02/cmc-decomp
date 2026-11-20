# cdraft11 hand-off (2026-11-20)

Guarded: func_003A3430 (game_39B9F0, 66 diff; name actor_markers_update_alpha proposed), script_op_4594B0_61
(game_385700, 135; script_op_jump_on_element_part_count proposed). No new exact functions.
Open targets, in order:
1. func_003A3430: the three colour copies (byte by byte, byte 3 stored and reread through a pointer); try a colour
   class with a member-wise copy constructor and an index accessor as a unit-local view (toolchain 4, igVec4f line).
2. script_op_actor_move_forward (7): operands order by kind (local first, memory read second); row has the 3 tries.
3. func_00338EA0: after fold11 folds game_337FF0's views onto StageEntry (unkB0's get = func_00339010).
4. Smallest asm-only functions: build/cdraft11/pick.py lists them (skip camera_node_init: kd11; func_002A8B30
   needs the matrix helpers' prototypes fixed first, math_cos_deg/math_sin_deg/func_002A8D60 pass a0/a1 through).
Avoid: the scene creators' C++ form (2.3 always uses __construct_array for member arrays; toolchain 5.6).
Worked: `g_stage->entryAt(slot)` against strength reduction; a bare `if (mode || ...)` on a u8 local.
Scripts: build/cdraft11/ (cdraft10's set, R = this worktree; swapfn.py swaps a bare function's lines for a
trial, fdiff.sh diffs one function between build/asm and build/objdiff objects, pick.py).
Rows: hard-functions `script_op_actor_move_forward`, `func_003A3430`, `script_op_4594B0_61`, `func_00338EA0`.
