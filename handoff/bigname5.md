# bigname5 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname5, 2026-11-20` (15 functions); handbook lines `(bigname5)`
in sections 6 (shop stock flags) and 7.4 (cell flag 0x80, grid models, highlights, board split, camera views).
Left, in order:
- `func_003C8560`, `func_003C45C0` (game_3BC880): bigname2's open points still stand (kind-20 attack
  rating terms, the 0x2000 band test; 45C0 is mixed, ruling read45).
- `func_003B0460` (game_3AC190, 2.4 KB): a traversal callback over igTransform/igGeometry that calls
  `geom_tri_push_sphere` per triangle and reads g_ray_probe, g_stage and g_board; read its 8 `jalr` slots.
- `vfunc68__13ParticleArrayFUiUiPif`, `func_0035C240` (comment exists, marker fades), `func_00300FB0`,
  `func_00334030`, `script_op_424660_45`, `script_op_4171B0_7`, `func_00300430`, `func_00344590`.
- Partly read, named: `script_op_points_edit_rows` (which stat each row raises), `board_split_entry`
  (the two mode-0xC0000000 calls), `script_op_parts_reset_starting_set` (what flags 0x461/0x46B mean).
- Proposed field names (not applied): Board refC4 / refBC = move / attack range template models,
  refC0 / refB8 = their built highlights, 0x6C/0x70/0x74/0xE4 = groups from `board_split_entry`.
Method: the m2c drafts under `build/tools-shared/m2c/game/<unit>/` use the old unit names
(game_35A270 holds game_35A5E0's functions); map `func_` callees through `config/symbol_addrs.txt`.
Scripts: `build/bigname5/append_rows.py WT FILE` appends a rows file to the rename table.
