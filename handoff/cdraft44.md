# cdraft44 hand-off (2026-12-02)

Guarded drafts (equiv_check and behav_check pass): script_op_side_level_sum_transfer (game_3B1960),
anim2d_key_msg_battle_objs_move (game_3B8680), script_op_turn_order_choose (game_378090). No new exact.
Open targets, in order:
1. script_op_turn_order_choose: everything matches but page 0's `randomBelow(2) + 2` (the game keeps
   the `% 2` result in its own register and adds 2 after the join). Closest target left.
2. anim2d_key_msg_battle_objs_move: 22 diff (argument setup order, one float pair, movz flag numbering).
3. pick.py from ai_decide_exchange_move down; the game_35A5E0 quad builders need an igRef template.
4. anim2d_texture_bytes and board_cell_nearest_free (from the cdraft43 list) not started.
Worked: locals in the saved-register order; callee prototypes from their definitions (s32 times);
`p != NULL ? 1 : 0` with a pointer local for the `li 1`/`movz` test.
Avoid: writing `randomBelow` out by hand in game_378090 (worse); swapping its operands (no change).
Rows: hard-functions.md (last three of Open), soft-triage.md (script_op_turn_order_choose),
matching-log "## cdraft44", game-engine.md (turn-order computer choice), renames.tsv block cdraft44.
