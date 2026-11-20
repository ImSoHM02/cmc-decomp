# read33 hand-off (game_378090 naming)

Rows: `config/renames.tsv` block `# read33, 2026-11-20` (35 functions, 2 local types).

Left unnamed, in order of value:
- `func_00378830`, `func_00378C20` (list cursor movers picked by mask bits 0x20 / 0x800 in `script_op_416240_2`); read the asm to tell the layouts apart (grid wrap, page scroll), then name them next to `battle_side_move_cursor`.
- `func_003795D0` and `func_0037C950` (dispatchers; their tables mix several jobs, so a family name needs the asm handlers `script_op_4171B0_7/_8/_10`, `script_op_4174A0_8/_13/_16`, `script_op_417480_5` read first).
- `func_00378090` (waits on the stage entry's track, then `func_00377E30`): name after `func_00377E30`.
- `script_op_4171B0_1/2/3/5/6/9/14/15/17/18`, `script_op_417480_3`, `script_op_4174A0_14/15`: operands and bits known, purpose not (D_00505221/D_00505222 flag bits, option byte 2, D_00505386).
- `func_0037C660` (asm, called from game_37E970 and game_385700).
- Data: D_005051B0..D_005051CF is one menu block (game_34A070 draws it; read32 called it "menu D_005051C0"); name it with the asm handlers.

Field proposals for `include/game/battle.h` `UnkBattleSide` (rows, not hand edits):
- `unk00` pageCount (count / rows rounded up), `unk02` count, `unk04` rows, `unk06` columns, `unk07` rowsPerColumn (rows / columns rounded up), `unk0A` cursor, `unk0E` scroll, `unk18`/`unk1A` x/y, `unk1C` color, `unk6C` sounds.
- `UnkBattleObj.unk1464` shown (func_00378140 sets, func_00378280 clears); 0x1465/0x1466 unclear.
- `g_battle_state.vars.unk149` -> stageEntry (five entries per page `vars.stage`).
