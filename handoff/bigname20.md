# bigname20 hand-off (big placeholder functions)
Rows: `config/renames.tsv` block `# bigname20, 2026-12-01` (28 functions). Handbook: cameras (8), battle objects
(jtbl_00416280 handler 3), sound queue opcodes, 2D key messages (10.2), image bank stages.
Settled: `D_00503440`/`D_00503450` are `g_cam_anims` + 0x90/0xA0 (CamAnim pos and end; `UnkClock` in game_2BB7A0 is a
private view of CamAnim); ns * 3 / 12500 / 4000 is 60 Hz frames. Battle object flag 2 rebuilds the units, flag 4 refreshes.
Left, in order, with what each needs:
- My list's big ones all still need game data or a field meaning: `func_003569F0`, `func_00359380`,
  `script_op_4243C0_60`, `func_00342C40`/`func_00342ED0` (bigname18, read8); `script_op_4152E0_2`/`_3` (second D_FACE set).
- `func_0032B480`: D_00437420 is the zero vector, so the actor's y rotation does not move it; the result is the angle of
  the camera node's own transformed origin. Re-read before trusting the caller's "actor heading" comment.
- `script_op_415750_2`: two unrelated tests (cursor cell vs actor, AI cell vs actor); no single name.
- `func_00357A50` needs players[].unk0C/unk0E; `script_op_4157B0_32`/`_53` need what the 20-29 row move shows.
- `func_002FDCB0` (sound unit's own master-volume setter, unrolled, value & 0xFFFF) and `func_003186D0` (second copy of
  scene_node_clear_bound): both are copies of named functions; need a ruling on names for copies before a row.
- Camera states 7, 8, 9/10, 13, 16 (`func_0036DF30`-`func_0036E140`) only return 0 or 5: a `camera_state_nop_<n>`
  form needs a ruling (read18 covers opcode handlers only).
- `func_0035A270`: box around message 0x400 of group 6; needs the message text's role.
Scripts: `build/bigname20/cmts.py NAME...` (comment above each function), `peek.py ADDR N` (data words), `addrows2.py`.
