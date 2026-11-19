# read13 hand-off: game_3BC880 (battle AI)
Done (block `# read13` in config/renames.tsv): move search (ai_add_walk_moves, ai_add_attack_moves,
ai_build_moves, ai_build_side1_moves), ai_build_threat_map, ai_reach_map, ai_pick_enemy,
ai_rank_attackers, ai_weigh_walk_criteria, ai_update_setting_kinds; ai_enemy_reach_steps -> ai_enemy_attack_moves;
g_range_patterns/g_range_pattern_counts (also read by game_35A5E0); UnkReachCell -> ReachCell.
Pipeline in script_op_415E80_0: ai_create, ai_reset, func_003BE720(ai, 16), ai_weigh_criteria,
func_003C3BD0, ai_weigh_attack_criteria, func_003C4230, func_003C45C0, then func_003D1660 or the
chain func_003C5A80, func_003CC6A0, func_003C6040, func_003CB3E0, func_003C7610, func_003C7A90, func_003C8560.

Open, in order: func_003C5680 and func_003C52D0 (name game_38C400's func_0039A180/func_00399DE0
first; 3C5680 rates the order list D_004933B0 by value*100/actor 0x13E), func_003C45C0,
func_003BFC60, func_003BD880, func_003BEF40 (rectangle search for script_op_415E80_12-15), the
chain above, func_003CB8F0, func_003CBEB0, func_003CA640, func_003D2CD0, func_003CFEA0.

Proposals: include/game/board.h BoardCell 0x04 threatCount, 0x05 threatActor, 0x06 threatDamage
(script_op_424320_1 also writes byte 0x04, check first). UnkActor 0x142 reads as attack, 0x144 as
defense (survival test); info 0x08 vs 0x138 look like current vs max HP (func_003C6040 tests
info 0x08 * 100 / 0x138 < 71; func_003CB120 caps damage at 0x138), unproven. func_003C6040 next:
wounded own actors (that test) and D_0041AB90 records of kind 2, likely healing.
