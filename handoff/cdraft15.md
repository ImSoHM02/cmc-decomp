# cdraft15 hand-off (2026-11-21)

Done: func_003C6C40 (game_3BC880, 156 instructions) exact in the full build; name row ai_plan_hit_area_walk.
Levers: block-local `actor` and `score` declared at the top in s-register order (i, move, actor, best, score,
bestMove), `hp <= (s16)(threatDamage - threatCount * unk144)` and `best < score` operand order.
Guarded drafts (both checkers clean): ai_eval_criterion, ai_rank_attackers (game_3BC880), camera_state_anim
(game_3654B0). Headers: ai.h `ai_eval_criterion(BattleAI *, u16 criterion, u16 flags)`; ranks.h UnkRanks
attackShare[32] at 0xEE and ranks[32]; game_3654B0's func_0036D0F0 takes (CamNode *, igMatrix44f *).
Open targets, in order:
1. camera_state_anim: one lookup form left (row).
2. func_003A50D0 (game_39B9F0), func_00358AF0 (game_353BD0), func_00396B30 (game_38C400),
   anim2d_key_msg_sound (game_3B8680), then the brief's list 3.
3. ai_eval_criterion: one declsweep (row); ai_rank_attackers waits for unrolling (difference 16).
Avoid: `3.1415925f` for 0x40490FD8 (use `3.141592f`); counter-clearing loops the game unrolls by 8 (no lever).
Scripts: build/cdraft15/ (cdraft14's set with R = this worktree); a4.txt, e1.txt, r1.txt, c3.txt hold the C.
Rows: hard-functions `ai_eval_criterion`, `ai_rank_attackers`, `camera_state_anim`.
