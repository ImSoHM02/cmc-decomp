fold18 (2026-11-20): g_battle_state's split labels folded into fields; one label left.
Done: D_0048FE7E (vars.flags[0x9A]), D_0048FF26 (vars.unk146), D_0048FF2E (vars.unk14E; game_2F9AF0's
u16 array is vars.unk16E[page - 0x10], guarded), D_004900B8 (items), D_00490CE8 (parts), D_00490680
(unk8A0), D_004906A8/AA/AC (players[].points/pointsBound/gain), D_004906D4 (players[0].unk2C), the AI
labels D_00490731-D_00490755 (ai.params[i].condCounts/conds/condArgs/needA/needB/modeA/modeB). 544 reloc
lines (`// fold18` block). Comments name the fields (ruling tools4). UnkPlayer +4/+6 renamed gain/gainBound
(u16; script_op_points_add_gain reads it as `(s16)` = lh).
Kept: D_004906B9 (players[0].unk11): script_op_side_colour_name (game_353BD0) adds a premultiplied side to
it and the field spelling folds 0x8D9 into the lbu (6 bytes differ). g_side_bonus stays its own object:
board_tile_side_bonus reads `la g_side_bonus; addu; lb 0` (docs/toolchain.md fold18 line).
Score moves: guarded script_op_ai_lists_clear 64.1 -> 54.9 (loop folds the field offsets; row updated),
script_op_points_pay_cost 94.04 -> 95.33. Gate entry gate_known.txt:78 fingerprint 1940d2415f5b -> 83f615b14d3b.
Scripts: build/fold18/{relocgen,apply,keep.txt,sub*.py,cmpscores.py} (keep.txt = labels C still names).
Open, in order: g_battle_state_copies (0x493350): three views (game_2E7D50 `BattleState *[2]`,
game_353BD0 UnkSavedState353 with ids/cur, game_37E970 BattleStateCopies with picks) to merge into one
struct in cardman.h first (ruling game97), then fold its labels the same way; D_004906B9's last use if a
spelling that keeps `la +0x8D9; addu; lbu 0` turns up.
