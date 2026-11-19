# read14 hand-off (naming game_2F8650, game_2F9AF0)

Rows: `config/renames.tsv` block `# read14, 2026-11-20` (40 functions, 5 globals).

Functions left unnamed, in order of payoff:
- `script_op_416100_2` (func_003060A0(obj, op[1]); probably a stop), `_4` (func_00309BE0), `_5` (func_00309C80), `_10` (func_00309C40 + func_003066B0), `_6`/`script_op_416280_3` (set object flags bit 2 / bit 1): name them once game_300F70's func_003060A0, func_00309BE0, func_00309C40, func_00309C80 and the object flags have names.
- `script_op_416240_1` (func_003782D0, side x, y and colour), `script_op_416240_2` (pad-driven side value), `script_op_416240_7` (D_00486672/76/78): need game_378090's side functions named.
- `script_op_416260_0` (asm only, pad-driven), `script_op_4162C0_0`/`_1`/`_2` (option bits 3-6 of byte 1; give `g_script_options` bit names first), `script_op_4162D0_6` (two on/off pairs in game_337FF0/game_36EB00).
- `func_002FB5F0` (dispatcher of the text-buffer group) and `script_op_416280_1`/`_2` (identical bodies: func_00306350 reloads object text); pick names that tell the two apart only with evidence.
- The 47 return-1 entries of jtbl_00416100 (15-45, 47-61, 63) and the empty msg/text entries: left as table names.

Field proposals for shared headers (battle.h, script.h), not applied:
- UnkBattleObj: `kind` (0x13B0) is the actor index it follows (`actorIndex`), `sub` (0x13B4) its animation node (`anim`), flags 0x10 = follow actor.
- MsgWindow 0x1A20/0x1A22: `x`/`y` are the panel position (script_op_416200_6 writes them).
- `UnkVec4` (local in game_2F8650) is an x, y, z, w position for func_002B03F0: a `Vec4f` type row once a shared one exists.
