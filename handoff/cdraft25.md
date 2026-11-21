# cdraft25 hand-off (2026-11-21)

Guarded drafts (equiv/behav clean on the objdiff object; rows written):
script_op_shop_buy_marked (game_385700, 95 diff: no `BattlePart *p`, every access through
`g_battle_state.parts[part]` gives the game's s4/s5 bases), file_loads_update (game_2AFC10, 223 diff:
the game leaves `nop` in most slots, dslot2's whole-function shape), file_queue_update (game_3B8680,
169 diff; equiv KNOWN through a proposed gate_known entry for difference 25).
Left assembly: script_op_slot_row_first_half (draft build/cdraft25/r4.txt, 69 diff, same size; equiv WARN
only for the game's no-op sign extension of the 9-bit id: proposal in its row), battle_effect_damage_list
(difference 16, unrolled clear). One try each, no change: camera_node_set_points (`mode` first: 8),
script_op_actors_remove_by_clip (block-scoped locals: 37). players_points_init has two `mult1`
(difference 22): compiler, cannot be exact.
Avoid: string literals for strings in data_43DB24 (use `extern char D_ADDR[]`); piping t.sh into head.
Open targets, in order:
1. pick.py from script_op_entry_spawn on (switch with case 1 inside case 0's block, a virtual call).
2. script_op_slot_row_second_half (twin of first_half: same WARN expected; take r4 with it).
3. The Next cells of the rows above.
Scripts: build/cdraft25/ (cdraft24's set with R = this worktree).
