# read48 hand-off (game_34A070, game_353BD0 names, second pass)

Rows: `config/renames.tsv` block `# read48, 2026-11-20` (13 functions). Handbook: the `(read48)` line after read32's in section 5.3.

Functions still unnamed, in order of how close they are:
- game_34A070: func_0034A6D0 (card manager slot set: 1, else 2), func_0034BA70 / func_0034C5D0 (flags 0x441/0x4A7, 0x43C; meaning unknown), func_0034DF70 / func_0034F110 (level + 2/+3 bytes), func_0034DC10 (actor byte 0x15C), func_0034D600 (D_00504188), func_0034F770 (D_00504180 + 1), func_00350A70 (byte 0), func_0034D4D0 (target side mark and element glyphs; name once D_00505220 is named), func_003525C0 / func_00353100 (part-count line, separator 0x29 or 0x38), func_00351DC0, func_0034A3B0 / func_0034A4F0 (need info->unk16's meaning). Asm-only: func_0034C640, func_0034E800, func_0034F160, func_0034F8D0, func_00350A90, func_00351EA0, func_00352650, func_00353190.
- game_353BD0: side-byte writers func_00353C30, func_00353E80, func_00354F90, func_00355020, func_00358160, func_00358AD0; func_00356930 (mode/flag 0x48B); number menu func_003575E0-func_00357950, func_00357A50, func_00357BF0 (need players[0].unk0C/unk0E meaning); func_00357C50/CE0/D80 (func_0030B290 tags unknown); func_00358010, func_003581B0, func_00358AF0, func_00358D70, func_00359380, func_003597E0, func_003542F0, func_003543B0, func_00353ED0, func_003555E0, func_00355970, func_003563C0, func_003569F0, func_00353BD0.

Field proposals for shared headers (rows, not hand edits):
- battle.h player record (`g_battle_state.players[k]`, 0x54 bytes from 0x4906A8): unk00 -> points, unk02 -> pointsBound, unk04 -> pointsGain (handbook 5.x points opcode; script_op_player_points_bar, actor_can_pay_cost).
- shop.h PartCounts: unk00 -> slotted[8], unk08 -> free[8], unk18 -> slottedTotal, unk1A -> freeTotal, unk1C -> markedCount (script_op_parts_count_by_element, script_op_shop_jump_unless_marked).
- Data: D_00505220 is the attack preview's target actor index (script_op_attack_preview, script_op_target_stat_diff); a `g_` name waits on its writer.

Splitter note: D_00409800 (0x800-step word table) holds 0x358000 five times, emitted as `.word func_00358000`.
