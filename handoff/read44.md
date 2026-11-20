# read44 hand-off (game_38C400, game_39B9F0 names, second pass)

Rows: config/renames.tsv block `# read44, 2026-11-20` (42). Every placeholder left has a comment.
Left in game_38C400, in order: func_003919D0, func_00393C50, func_00396FC0 (tests shared by the
command menu and the AI; build/read44/stores.sh lists store offsets), func_00396B30 with
func_00395310, func_0039A810, func_00396840 (empty), func_00397640, func_00398200, func_00398D90,
func_0039AEE0 (the 0x11 counter of script_op_side_tile_effects).
Left in game_39B9F0: dispatchers func_0039BAB0 / func_003A55B0 (no object name fits their mixed
tables), script_op_424320_17, _19, _21, func_0039FDD0, func_0039FF70, func_003A2460,
func_003A3430, func_003A3680, func_003A3C30, func_003A4260, func_003A5010, func_003A50D0,
script_op_4243C0_0, _1.
Guarded-draft bug: func_00396940 lacks the `return` after the grey fade (m2c and asm have it).
Shared-header field proposals: UnkActorInfo bits11.bit0 -> acted (actor_can_act, func_003916E0);
UnkActor.unk158 -> value (price base, func_0039B000, func_00393A40). HitArea.unk01 (local view)
is the key func_003A4EA0 searches.
The handbook's "sound id" for func_00393710..func_00393950 is unproven; named variant ids.
Scripts: build/read44/addcomments.py (comments above anchors), build/read44/stores.sh.
