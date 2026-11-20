# cdraft16 hand-off (2026-11-21)

Guarded drafts (both checkers clean, rows written): func_003A50D0 (game_39B9F0, proposed hit_grid_flood),
func_00358AF0 (game_353BD0, proposed script_op_part_count_percent; its prototype on line 97 now takes
(MsgBuf *pkt, MsgBuf *num)). Nothing made exact.
What worked: BoardCell copied field by field (board_grid_resize's form), `s32 w` for the grid width.
Avoid: struct assignment of BoardCell (4-pass halfword loop); trying more early-return spellings on
func_003A50D0 (three forms give identical code); a ternary for func_00358AF0's two stores.
Open targets, in order:
1. func_00396B30 (game_38C400, 172; actor per-frame update loop, not started: its callees are named in
   the asm (actor_effect_mark_update, actor_cell_marker_update, actor_attached_node_update, xform_move_to,
   xform_scale_to, stage_entry_stop_chain, func_003174C0 with actor_node_pulse_color), anim2d_key_msg_sound (game_3B8680).
2. The brief's list 2: script_op_pad_pick_card, func_003AE940, file_decompress, file_init, func_002B3B80, func_0037C660.
3. pick.py refresh; camera_state_anim lookup form; ai_eval_criterion declsweep.
Scripts: build/cdraft16/ (cdraft15's set, R = this worktree; tern.py); h5.txt and p1.txt hold the C.
Rows: hard-functions `func_003A50D0`, `func_00358AF0`.
