# cdraft23 hand-off (2026-11-21)

Exact: script_thread_run (game_2D9980, 884 bytes): sub-block struct copies of g_script_data through
`extern ScriptStackCopy D_0048FD4C;` and two more (a `((T *)&g_script_data)->member` spelling keeps
the address in a saved register). Guarded (checkers clean, rows written): script_op_4594B0_3
(game_37E970, 205 diff, sched), script_op_actors_remove_by_clip (game_37E970, 37 diff, colour).
Left assembly with comment, prototype and row: func_00328FD0 (game_3239B0): the game inlines
board_marker_move_entries; `inline` on that neighbour gives 154 diff (`build/cdraft23/n2.txt`), but it
is extern and called from game_2C3500, so that needs a ruling first.
Avoid: battle.h `unk1E` as u16 (changes a matched function at 0x3B6D87); use `(u16)` in the draft.
Open targets, in order:
1. script_op_4594B0_40, file_init, file_decompress (difference 19; comment the LZ decoder in game-engine.md).
2. pick.py from func_00328FD0 on (skip FOLD11 and the stack/sched-with-inline rows).
3. The Next cells of the rows above.
Rows: hard-functions `script_op_4594B0_3`, `func_00328FD0`, `script_op_actors_remove_by_clip`.
Scripts: build/cdraft23/ (cdraft22's set with R = this worktree); drafts a3 (exact), b1, n1, n2, sw.
