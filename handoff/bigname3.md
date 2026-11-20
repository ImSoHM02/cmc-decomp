# bigname3 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname3, 2026-11-20` (17 functions and the turn-order
game's 4 globals); handbook lines `(bigname3)` in 5.1, 6 (game_378090), 7.2, 7.4 and 9.4.
Commented, partly read: `func_00314330` (`node_clone_actor`: its tail after the skin copy and the
pools D_00473B30/D_00473B38), `func_003133E0` (re-makes the data pumps of an old attribute for its
copy; read before naming).
Left, in order:
- `vfunc68__13ParticleArrayFUiUiPif` (game_3D4F40): needs igParticleArray's slot 0x68 named first.
- `func_0035D610` (game_35A5E0), `func_003B0460` (game_3AC190): not started.
- `func_00347920` (game_341B00): compare with `battle_screen_put_card_effect_text`.
- `func_0037C660` (game_378090): the ready check of `script_op_two_player_setup_menu`.
- `script_op_attack_test_menu`: what its second and fourth numbers and four switches mean.
- `script_op_menu_cursor_frames`/`_pos` (game_34A070) belong to the turn-order game (the winner's
  first/second choice and its tile); renaming them waits for a read of their pages.
Scripts: `build/bigname3/append_rows.py WT` appends `build/bigname3/rows.tsv` to the rename table.
