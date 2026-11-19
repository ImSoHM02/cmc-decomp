# read17 hand-off (game_36EB00, game_2BB7A0)

game_36EB00 is the 2D animation player (handbook 3.7, first bullet); the sound/voice/driver names
were wrong. Rows: `config/renames.tsv` block `# read17`. Kept: `key_store_slot` (correct).

Functions left unnamed, in order:
- game_36EB00: func_00371100, func_003711D0 (instance setters, roles unclear); func_00370EC0,
  func_00370EF0, func_00370F50, func_00370F60 (a 0xC-byte buffer owner used by func_00373D60).
- game_2BB7A0: script_op_415250_3 (waits on item 0xF4), _8 (func_00373B40 flags), _12 (anim60
  values), _13, _14, _19 (asm), _22, _27, _28; script_op_415250_0 in game_2B7750 (loads an
  animation, asm); the 4152E0, 4152F0 and 415300 (camera) groups.
- Check what func_003768F0(item, 0x8000) does before settling script_op_anim2d_start.

Field proposals for shared headers (not edited here):
- include/game/keymgr.h UnkKeyItem: `volume` (0x4C) -> `time` (play position; script ops 33/34
  compare it, func_00374A90 advances it); `unkA0` -> `speed` (script_op_415250_20 sets 100/rate).
- game_373860 UnkKeyItem view: unk4C -> time, unkA0 -> speed, recs (0x100) -> res.
- game_3B8680 UnkFileReq: unk0C -> data (passed as the loaded data to layer2d_unit_create).
- D_005056F0 -> g_file_queue (UnkFileQueue; game_3B8680 owns it).
