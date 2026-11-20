# read40 hand-off (game_3A63C0 naming)

Rows: `config/renames.tsv` block `# read40, 2026-11-20` (44 function rows, 1 data, 2 type).

Functions left unnamed, in order of promise:
- script_op_4243C0_42 (848 bytes, asm): writes bit fields at 0xFE of a struct from actor 0xFE's cell, func_0036AAD0 (board_timer_step) on the board, then D_004933B0 = actor 0xFE, count 1.
- script_op_4243C0_60 (1536, asm): camera move and highlight show around the current actor, flags, sounds; a multi-step wait.
- script_op_4243C0_25 (1648, asm): camera, anims, battle objects with text from msg_get, pad input; a multi-step display.
- script_op_4243C0_29 (2848, asm): battle_attack_calc/roll and actor_effect_start over the attack state D_004FE10C.
- script_op_4243C0_54 (1024, asm): ray_probe_cast and igTransform checks per board cell.
- script_op_4243C0_61 (asm): colour of board entries over 0x303 cells; the exact cell test is not read.
- script_op_4243C0_22, _26, _56, _59: comments only; their callees (func_00364D50, func_00397640, func_002AE8B0, func_0039AEE0) need names first.
- script_op_4243C0_10 (fold5 owns the cell bits), _13/_14/_20 (operand skips), _16/_18/_35/_67/_68 (empty), _36 (bits10.bit6).

Field proposals for shared headers:
- board.h `Board` 0xF4 (f32, unkF4 in m2c): `highlightAlpha` (steps 11/12 fade it 0..255 with the highlight).
- `UnkValueTable` (this unit) and game_39B9F0's `UnkHitArea` are views of the same hit area D_005055C0; unify when game_39B9F0 is named (`values` at 0x08).
- Data: D_005055C0 could be `g_script_hit_area` (board_destroy also frees it); left to game_39B9F0's lane.
