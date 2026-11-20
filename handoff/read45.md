# read45 hand-off (game_2E7D50 naming, second pass)

Rows: `config/renames.tsv` block `# read45, 2026-11-20` (18 functions). Handbook line `(read45)` before game34's in `docs/game-engine.md`.

Still unnamed, in the order worth doing:
- `script_op_415F10_20` (0x2F07D0): pad-driven, entry_chain_track_setup / entry_chain_set_speed / track_check_end, battle object texts; looks like a track viewer, not read.
- `script_op_415F10_0` (0x2E9200): a 0..99 number editor; op[0] set stores it in g_board->unk44 (board number) after clearing the fog, else in D_0049B938 (unknown). Commented, not named.
- `script_op_415F80_21`, `script_op_415F80_30`: branch opcodes whose conditions (round 0xFE; number 0x445 == 3 with the saved copy's unk158 equal to D_0048FF38) have no known meaning.
- Dispatchers `func_002E7D50` (0xF3), `func_002F15C0` (0xFE): handlers do nothing useful; `func_002E91D0` (0xFC, editors plus displays) and `func_002F2AA0` (opcode 27, card commands plus play time, round, context) have mixed tables; a subject name for each needs a ruling (`script_op_debug_board`? `script_op_card`?).
- Stubs keep namefill's `script_op_nop_*`/`script_op_stall_*` names.

Field proposals for shared headers (rows, not hand edits):
- `Board.unk44` -> `boardNumber` (board.h): script_op_415F10_12 loads board unk44 when op[0] is 0xFF; script_op_415F80_21 sets it from the battle state.
- `Board.unk24` -> `gridIndex`? the current grid (`grids[unk24]` in every grid editor; board_set_grid likely sets it, check).
- battle state `vars.unk146` -> `boardNumber` (D_0048FF26, written by script_op_415F10_12).

Scripts: `build/read45/addcomments*.py` (insert comments at INCLUDE_ASM anchors), `build/read45/handbook.py`.
