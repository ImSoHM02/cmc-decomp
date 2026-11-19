# read23 hand-off (game_3654B0 naming)

Rows: `config/renames.tsv` block `# read23, 2026-11-20` (41 functions and 3 data). Comments are above every function in `src/game/game_3654B0.c`.

Functions left unnamed, in order of value:
- `func_00367E90`, `func_003687C0`: highlight builders like `func_003674E0` (same arguments, also use the grey colour); find what the flag mask and colours select (callers `func_00364420`, `script_op_4243C0_64`, `script_op_board_new_ref`).
- `func_003654D0` and its wrappers `func_00366D30`/`func_00366E50` (board ref at 0x5C, scene kind 10), `func_00369FD0` (geometry over TileDef bit 3 cells), `func_00366B80` (cells flagged 0x4000, kind 9).
- `func_0036AAD0` (named `board_timer_step` from its caller only; 5 KB, read the body), `func_0036C1C0`, `func_0036D0F0`; `func_0036C930` (named from the m2c draft only).
- Tile bit getters `func_0036BEC0`/`func_0036BF10`/`func_0036BF60`/`func_0036BFB0`, `func_0036C130`, `func_0036C180` and the cell wrappers `func_00366360`/`func_003663B0`/`func_0036A640`/`func_0036A670`/`func_0036AA70`: name them once the TileDef bits have roles.
- Empty `func_003654B0`, `func_003654C0`, `func_0036D0E0`.

Field proposals for shared headers (not applied):
- `board.h` `TileDef.bit1`/`bit2`: AI step passes (ai_add_walk_moves; bit2 for steps with flag 0x80); `TileDef.sub`: the cell kind 1-4 `actor_cell_marker_update` acts on.
- `board.h` `BoardView.ref5C`: the kind 10 geometry from `func_003654D0`; `ref60`/`ref68`/`ref64`: the debug editor's overlays (flags 0x1000, 0x2000, TileDef bit 3).
- `board.h` `UnkBoardColor` -> `BoardColor` (RGBA bytes, four per quad).
- `UnkCamAnim` should become `CamAnim` (game_2BFB00's name for the same entries); rename.py counts a row for it as already applied because the name exists, so it needs a hand rename. Its `index` could become `playing`; `unkB0`/`unkC0` (3 floats each, zeroed on play) are unread here.
- Data `D_00416570`/`D_00416579`/`D_0041658A`: glyph widths of the digit texture rows (split pieces of one table).
