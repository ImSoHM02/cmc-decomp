# cdraft27 hand-off (2026-11-22)

Exact: board_top_view_leave (game_39B9F0, 247 words; unit prototype now `void`). Lever: the side
range as `i = 0; end = 16; if (side == 1) { i += 16; end += 16; }` (the game adds 16 to both), a
separate `slot` for the stage_find_id loops, declsweep's order, and a second pointer `live` for the
alpha loop.
Left assembly with rows (drafts in build/cdraft27/, not committed):
- ai_rate_damage_effect (d5.txt, 211): if/else mode chain fixed; the game's first loop hoists
  nothing where 2.3 hoists everything; equiv WARN beyond the battle_strength_share registers.
- script_op_pick_least_owned_cards (p6.txt, 102): the game's `andi 0xFFFF` on each shifted bit
  before `or` into a u16; then colour. equiv WARN, behav SOFT.
- slot_row halves: `idx++` index gives 172; difference 3's remainder, no spelling known.
Open targets, in order:
1. pick.py from script_op_board_slot_track_setup on (skip FOLD11; script_threads_run,
   ai_plan_same_card_attacks, msg_buf_put_number_capped, msg_text_height ... follow).
2. board_top_view_enter (twin of the exact leave, same unit): start from the leave's C.
3. Rows 1125-1131 Next cells (entry_spawn s0/s1 swap, entry_track_setup id truncation): not tried.
Scripts: build/cdraft27/ (t.sh, ins.py, unguard.py, getblk.py, row.py, setrow.py; R = this worktree).
