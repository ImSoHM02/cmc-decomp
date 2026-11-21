# cdraft17 hand-off (2026-11-21)

Exact: func_00396B30 (game_38C400, 684 bytes; proposed board_actors_frame_update). Levers: `entries[(u32)i]`,
one `entry` local with `&&` tests, the saved-pose fields read into f32 locals before the stack copy changes.
Guarded (both checkers clean, rows written): anim2d_key_msg_sound (compiler 15), script_op_pad_pick_card
(compiler 19), func_003AE940 (compiler: constant bit-field inserts; proposed board_cursor_pick_actor),
script_op_cell_side_values (colour + 19).
Headers: UnkActorBase 0x16C `f32 unk16C`; StageEntry 0x17E `u8 actor17E`; game_39B9F0 includes game/card.h.
Avoid: more spellings of the `(value >> 16) & 0xFFFF` mask (difference 15); ternary or chained stores for
func_003AE940's bit-fields (both worse). Many 180-200 instruction game functions carry difference 19 (dead
copies after `b`): look for them in the asm before choosing a target for an exact match.
Open targets, in order:
1. file_decompress, file_init (game_2AFC10; no m2c draft; file_init shows difference 19), func_002B3B80
   (game_2B2C00; Alchemy matrix temporaries, see camera_node_aim above it), func_0037C660 (game_378090).
2. pick.py list from script_op_4594B0_40 (game_385700) on: script_op_actors_remove_by_clip,
   script_op_part_list_build, script_op_424660_12, script_op_4594B0_7.
3. script_op_cell_side_values: switch as cases 3/2/1 or an if chain (row).
Scripts: build/cdraft17/ (cdraft16's set with R = this worktree, plus pick.py); a6/s1/p2/m4/c2.txt hold the C.
Rows: hard-functions `anim2d_key_msg_sound`, `script_op_pad_pick_card`, `func_003AE940`, `script_op_cell_side_values`.
