# cdraft45 hand-off (2026-12-02)

Exact: script_op_ring_text_ids_two_before (game_353BD0). Guarded (equiv NOTE, behav OK):
ai_decide_exchange_move (game_3BC880, 169 diff), script_op_element_choice_list_rows (game_34A070, 249 diff).
Open targets, in order:
1. script_op_element_choice_list_rows: colouring (pkt s0 against s5) and the game keeping `entries[row] * 6`;
   run declsweep on its locals first.
2. ai_decide_exchange_move: the first pick loop's invariants (g_board, &g_ai_orders, 0x115, moveCount) that 2.3
   hoists and the game reloads; try the ranks read once into a local.
3. script_op_turn_order_choose: six spellings of `randomBelow(2) + 2` now tried, none moves it (row).
4. pick.py from script_op_actor_remove_effect down; skip the igRef ones (game_35A5E0, script_op_board_load_number)
   and script_op_jump_by_move_stat_change (local Actor objects).
Worked: a twin's body with one sum named as a local (`shifted = pos + count`) for the game's spill; `s32` locals and
an if/else clamp to drop `andi`s; `s32 prev` returned unmasked (ai.h prototypes changed, caller still exact).
Avoid: a `u16` return type to drop a return `andi` (2.3 then drops the game's other `andi` too).
Rows: hard-functions.md (last two of Open, and script_op_turn_order_choose), matching-log "## cdraft45",
toolchain.md section 5 (last two bullets).
