# read49 hand-off (game_378090, game_2BB7A0 naming, second pass)

Rows: `# read49, 2026-11-20` block in `config/renames.tsv` (24 functions, 1 data). Comments added above every placeholder that had none.

Functions still under placeholder names, in order of what looks easiest:
- game_378090: `script_op_4171B0_3`, `_5`, `_6` (bits of D_00505221/D_00505222; bit 4 of D_00505222 slides battle object 1, see battle_mgr_update_turn), `_14`, `_15` (g_script_options.unk2_0/unk2_5, roles unknown), `script_op_4174A0_8` (asm, page select with flags), `script_op_4171B0_10` (asm, timer D_00504100 of 250 or 190 frames around the D_00505380 sub-script), `script_op_4171B0_7`/`_8`, `script_op_417480_5`, `script_op_4174A0_13`/`_16` (shuffled menu, asm), `func_0037C660`, `func_00378830`/`func_00378C20` (compare with battle_side_move_cursor), `func_00378090`; dispatchers `func_003795D0`, `func_0037C950` (mixed tables, no single role yet).
- game_2BB7A0: `script_op_415250_19` (asm, anim2d_rewind/step_keys/set_flags), `script_op_415250_22` (flag 0x1000 and func_00375A80, unknown), `script_op_4152E0_0`..`_3` (layer2d units for the battle and shop; _1.._3 asm), `script_op_415300_5` (waits on two clocks D_00503440/D_00503450), `script_op_415300_8` (asm, 2336 bytes), `script_op_415300_13` (only step += 1), `script_op_415300_16` (camera modes 9/10), dispatchers `func_002BD3B0`, `func_002BE190` (jtbl_004152F0, all four handlers empty).

Field proposals for shared headers (not applied):
- `include/game/keymgr.h` Anim2D: `unkF4` -> `keyPos` (key data position, 0 when stopped: anim2d_start, anim2d_rewind), `anim60` -> `inner` (second transform, script_op_415250_12), `unkA0` -> `speed` (handbook: anim2d_step_keys advances by it; script_op_anim2d_set_speed).
- game_39B9F0's UnkSubScript is the type of D_00505380 (proposed g_side_sub_script); game_378090 and game_300F70 declare it as a char/u8 array.

Scripts: `build/read49/addcomments.py SRC SPEC` (inserts `/* */` comments above named functions from a NAME<TAB>text file).
