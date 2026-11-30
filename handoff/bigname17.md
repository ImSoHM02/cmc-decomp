# bigname17 hand-off (big placeholder functions)

Rows: `config/renames.tsv` block `# bigname17, 2026-12-01` (32 functions); handbook lines in 3.2, 5.1, 5.3, 7.3, 7.4, 12.
Settled: StageEntry bytes 0x106-0x109 are the entry's own colour (R, G, B, A) that scales every colour set;
D_004934ED is a list sort key for actor lists too (0 level, 1 element, 2 max HP, 3 cost), its game_38B320 stepper is
now script_op_list_sort_key_cycle; D_004FE9C0 is the marker position copy script_op_board_cursor keeps.
Left, in order, with what each needs:
- `func_003569F0`, `func_00359380` (game_353BD0), `script_op_4243C0_60` (game_3A63C0), `func_00342C40` (game_341B00):
  need game data (the script that calls entry 109; the board; the ring's glyphs), not more reading of the code.
- `script_op_415750_15` (game_2D2310): pad step for the selected actor; func_0032D6E0 is a stub returning -1, so
  the actor always steps to a free cell; cell bits.bit0 (0x0E) is the occupied mark board_cell_nearest_free sets.
- `script_op_4410D0_8`, `script_op_4157B0_35` (actor 0x155 `mode`), `script_op_424660_19` (commented; the
  flag4 / item bit 14 pair needs its meaning first), `func_003174C0` (node_visit_tree variant: exact meta on
  direct children, node_visit_tree below), `script_op_416070_5` (does snd_sound_play restart or set volume?).
- Scene sprite 0x185DC is called `cursor` without evidence; script_op_4162D0_17 (alpha fade) and _20 (z turn) wait on it.
- `script_op_416070_26`/`_27` (kinds 0x18, 0x12/0x16): check what the sound driver does with them before a name.
- Then `build/bigname17/biggest.py` (rows 120 on); `build/bigname17/cmts.py NAME...` prints each one's comment.
