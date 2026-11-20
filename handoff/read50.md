# read50 hand-off (naming: game_312140, game_2D2310, game_37E970)

Rows: `config/renames.tsv` block `# read50, 2026-11-20` (17 functions). Handbook: the `(read50)` lines.

Functions left under placeholder names, in order of how close they are:
- game_37E970: `script_op_4594B0_7` (scales the 0x1E/0x1F actor from 0.1 to full and moves it; read the rest of the m2c draft), `script_op_4594B0_8`, `script_op_4594B0_2`/`_3` (player records from the operands and flag 0x445), `script_op_4174A0_29`, `_33` (menus), dispatcher `func_00381930`.
- game_2D2310: `script_op_4157B0_10` (puts actors on the board surface through board_point_at and xform_move_to; m2c draft read halfway), `script_op_415750_2` (cursor or saved cell against the current actor's cell, two different tests), `_3`, `_6`, `_7`, `_15`, `script_op_4157B0_11`, `_14`, `_21`; dispatchers `func_002D2A80` and `func_002D57C0` (script_op_actor is taken by 4155F0's; no name with evidence yet).
- game_312140: `func_00314330` (copies an igActor's skin, appearance and animation combiner, calls func_003147C0 on its geometry), `func_003147C0` (scene_build's material and shader pass), `func_003133E0`, `func_00313CF0` ("_isTransparent"), `func_00312540` (effect_update), `func_00316A20` (textured quad vertices, comment exists), `func_003174C0` (comment written, no name), and the one-line helpers `func_00312140`, `func_00316530`, `func_003174A0`/`B0`, `func_00317880` (likely inline members emitted out of line; their mangled names are unknown).

Field proposals for shared headers (rows, not hand edits):
- `battle.h` `vars.unk14E` -> `bonusTile` (the tile actor_add_tile_bonus takes; set by script_op_4594B0_1, shown by game_2E7D50).
- `board.h` Board `unkF4` -> `highlightAlpha` only if confirmed in game (faded 0..255 by the move range and battle steps).
- Cell byte 0x0E bit 0: used as an occupied mark by script_op_4594B0_26 (see fold5's handbook line).

In-unit change: `UnkSourceView::unkFC` is now `getAnimationDuration` (igTransformSequence vtable 0xFC).
