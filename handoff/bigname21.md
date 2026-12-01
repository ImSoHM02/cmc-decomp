# bigname21 hand-off (placeholder names, mid-size and small)
Rows: `config/renames.tsv` block `# bigname21, 2026-12-01` (29 functions). Handbook lines in 5.1, 7.3, 8, 9.2, 12.
Every placeholder not named in an earlier hand-off is now read; what is left needs a field or flag meaning:
- `script_op_4410D0_94`/`_103`/`_104`: AttackSideState.bit14_1 and unk12 (0x12, 0x14 bit 1) have no meaning yet.
- `script_op_4410D0_9`/`_10`/`_11`: card byte 0x11 bit 1; `_20`: D_004FEAA8 record bit 0; `_25`/`_34`: attack flag bit 2
  (battle_script_attack sets it); `_57`/`_59`/`_74`: card record 0x12, vars.unk14A, g_attack + 0x6A.
- `script_op_4171B0_5`/`_6`: bits 4/5 of D_00505222 slide battle object 1; name once object 1 is known.
- `script_op_4162C0_0`/`_1`/`_2`, `script_op_4171B0_14`/`_15`: g_script_options bits 1.3-1.7 and byte 2 need names first.
- `script_op_4157B0_39` (Track.unk9C), `script_op_4157B0_42` (info bit 3), `func_0036AA70` (vars.unk14E, a tile number
  the debug tile editors and actor_add_tile_bonus use), `func_00366360`/`func_0036A640`/... (TileDef bits 3 and 4).
- `script_op_415300_16`: board camera mode 9 or 10 with an index; states 9/10 are empty handlers, so the index at
  0x2C0 is what matters (cam_anim_base_matrix reads it as a stage entry for nodes); check g_camera uses it too.
- `func_002F6D40` (entry 30 of the main opcode table): effects off, master volume 0, then sets g_script_data.unk71
  and stalls; name once unk71's reader is found.
- `script_op_4155F0_46`/`_55`/`_62`/`_72` call stubs and only skip their operands: need a ruling on whether read18's
  `script_op_nop_` form covers handlers that call an empty function.
- `func_0038C100` dispatches jtbl_00459710, whose only non-empty entry is script_op_list_sort_key_cycle (read45 applies).
- Possible rename for later: `snd_set_master_volume` (movie stream only) could become `snd_stream_set_master_volume`.
Scripts (in `build/bigname21/`): `cmts.py NAME...`, `peek.py ADDR N`, `addrows2.py FILE`, `hb.py` (handbook inserts).
