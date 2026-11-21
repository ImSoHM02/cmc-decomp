# cdraft24 hand-off (2026-11-21)

Guarded drafts (checkers clean on the linked object via tools/lane/trycheck.sh; rows written):
camera_node_set_points (game_2B2C00, 6 diff linked, linkcheck.txt line; index loop `&node->points[i]`
closed the loop), script_op_edit_board_grid (game_2E7D50, 145 diff), file_decompress (game_2AFC10,
139 diff; LZ format in game-engine.md section 13), file_init (game_2AFC10, 84 diff; unrolled clear,
compiler, parked; FileLoader now has `unk000`, `lsn[32]`, `sizes[32]`).
Left assembly with comment, name row and hard-functions row: script_op_4594B0_40 (proposed
script_op_shop_buy_marked; draft build/cdraft24/s1_draft.txt gives a behav HIT on the 0xF09 base).
Skipped: ai_weigh_walk_criteria (18 `sh zero`: unrolled clears, compiler difference like its twin).
Avoid: ternaries on globals where the game stores in each arm; 2.3 hoists 0xFF/7 constants the game
rematerialises (toolchain.md 5.9, no lever found).
Open targets, in order:
1. pick.py from script_op_459650_34 on (dead 5), then file_loads_update, script_op_slot_row_first_half,
   battle_effect_damage_list, file_queue_update (d19.py counts in build/cdraft24/).
2. The Next cells of the rows above (camera_node_set_points: the prologue `steps`; 4594B0_40: p taken
   before the present test).
Scripts: build/cdraft24/ (cdraft23's set with R = this worktree, plus ft.sh = full-build diff of a
bare draft, setrow.py = replace or add a hard-functions row from a file).
