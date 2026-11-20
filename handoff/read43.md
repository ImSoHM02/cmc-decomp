# read43 hand-off (game_3BC880 naming, second pass)

Named (rows in config/renames.tsv, block `# read43`): ai_add_effect_moves, ai_test_area_condition,
ai_rate_damage_effect, ai_rate_heal_effect, ai_decide_retreat_move, ai_decide_queued_order,
ai_decide_target_attack, ai_decide_actor_action, ai_choose_attack_move, ai_choose_walk_move,
ai_choose_effect_targets, ai_pick_effect_move, ai_count_conds_met. Every other placeholder function of the unit now has a comment.
AISettings fields renamed in ai.h (targetMode, target, condCounts, conds, condArgs, needA/B, modeA/B).

Left, in order (comment says what is still unread):
1. func_003C45C0 (stage 5); func_003BFC60's condition tests 2-20 (jtbl_00459C10).
2. func_003CB3E0/func_003CB8F0 (stage 3, keeps an actor in D_005098EE across turns).
3. func_003C8560 (last stage, 8 KB), func_003CDF50/func_003CFEA0/func_003D2CD0 (walk choice and maps).
4. The battle planners func_003C6690, func_003C6C40/func_003C6A80, func_003C6F30: check in game
   which battles D_0048FF29 0, 4 and 20 are before naming them.
5. func_003CA640, func_003CBEB0.
BattleAI 0xDC0 (pad0DC0): four halfword-pair action scores per actor, 16 bytes each (sh at 0xDC0/0xDC2
in func_003CC6A0); give it a type once the pair's halves are read.
Proposals for other headers: none.
Tool: build/read43/addcomments.py (inserts comment blocks above INCLUDE_ASM lines).
