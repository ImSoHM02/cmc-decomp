# cdraft26 hand-off (2026-11-22)

Guarded drafts (equiv/behav clean; rows in hard-functions.md): script_op_slot_row_first_half (69,
gate_known fp fe677805cfd5), script_op_entry_spawn (34, colour), script_op_entry_track_setup (150),
script_op_tile_side_bonuses (130, slot), script_op_actors_move_to_solid_cells (230, behav SOFT maddu).
file_queue_update now has FILE_CALLBACKS_PER_FRAME (same code). Names: D_004877E0/E8 (renames.tsv).
Left assembly: script_op_slot_row_second_half (draft build/cdraft26/r5.txt, WARN: ours folds +5 into
offsets), ai_rate_damage_effect (draft build/cdraft26/d1.txt, WARN for leftover args at func_00395040;
its sum is never initialised in the game, keep that).
What worked: twins in the same unit (entry_copy, cell_side_values) as the starting C; s32 locals with
(s16) reads; one `return` after if/else.
Open targets, in order:
1. pick.py (build/cdraft26/pick.py) from script_op_pick_least_owned_cards on (skip FOLD11).
2. ai_rate_damage_effect: stop the loop hoisting, then a gate_known entry for func_00395040's registers.
3. The Next cells of rows 1125-1131 (slot_row's induction offset fixes both halves).
Scripts: build/cdraft26/ (t.sh, ins.py, putbody.py, getblk.py, row.py, setline.py; R = this worktree).
