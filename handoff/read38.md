# read38 hand-off (naming game_37E970)

Rows: `config/renames.tsv` block `# read38, 2026-11-20` (44 function, 6 data, 3 unit-scoped type rows). Every function has a comment; handbook 9.1 has a (read38) line.

Functions left unnamed, in order (comments say "not read yet" where the body was not read):
- func_00381930: dispatcher of jtbl_004594B0 (entries 0-31 here, 32+ in game_385700); needs a group name once game_385700's half is named.
- script_op_4594B0_15: like game_385700's script_op_script_file_run but through func_0032A8F0; name both together.
- script_op_4174A0_23 (bit 1 of vars.bits18A from D_005051D1 bit 7) and script_op_4594B0_1 (vars.unk14E, clears g_side_bonus): name once bits18A bit 1 and unk14E are known.
- asm, unread: 4174A0_29 (rand_n, msg_get), 4174A0_33 (4064-byte pad menu), 4594B0_2/_3 (player record setup), _7/_8 (actor entry moves and matrices), _26 (board_cell_solid_at), _27/_28 (actor remove and spawn steps), _24 (func_00364420 unnamed).

Field proposals for shared headers (rows, not hand edits):
- `include/game/battle.h` vars: `bits18A` bit 1 is a turn bit (see handbook), `unk149` the stage entry index (script_op_4174A0_31/_41), `unk18B`/`unk18D`/`unk190` per-player settings set by script_op_4174A0_21.
- Player records: D_004906A8 is the points (script_op_4594B0_11/_13), D_004906AA the bound, D_004906AC the gain (script_op_4594B0_10's UnkPlayerGain).
- Data proposals not rowed: D_00419A40 (per-card positions, g_card_positions once its other users are checked), D_005051CC/D_005051CD (menu side and column, per script_op_menu_cursor_frames).

Local fields renamed in source: UnkSavedState `ids` -> `picks`, `unk14` -> `lowestValue` (only this unit; game_353BD0 has its own UnkSavedState).
Scripts: build/read38/addcomments.py (inserts comments above named functions).
