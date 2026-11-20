# cdraft14 hand-off (2026-11-20)

Done: script_op_4171B0_10 (game_378090) exact in the full build (written-out function statics, if/else
for the two waits, `count > 6` for `slti at`); name row script_op_side_script_voice_wait.
Open targets, in order:
1. pick.py's list from 156 instructions up (func_003C6C40, func_00358AF0, camera_state_anim,
   func_003A50D0, ...): nothing small is left; each needs a full lane slot.
2. file_queue_compact (game_3B8680): row; compiler-side (count hoisted, unroll), check the nested-loop
   hoisting idea on other functions before more C.
3. ai_pick_enemy: left at 23 (row has both cdraft14 tries). debugfont_create_texture: a 2.3 caller
   difference (the callee masks its u16 itself); leave until a compiler lane looks at it.
Avoid: `>= 7` where the game shows `slti at` (use `> 6`); a ternary for a two-store if/else.
Scripts: build/cdraft14/ (cdraft13's set, R = this worktree); fq1.txt holds the file_queue_compact C.
Rows: hard-functions `file_queue_compact`, `ai_pick_enemy`, `debugfont_create_texture`.
