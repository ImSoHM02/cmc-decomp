# read10 hand-off: game_3BC880 (battle AI)

Done: the 128 criterion handlers (func_003C12F0-func_003C39C0) have `ai_critNN_value`/`ai_critNN_score`
rows (NN = slot in g_ai_value_funcs/g_ai_score_funcs, decimal) and a comment each; rows for
func_003BC880/920/960/9A0, func_003BE560, func_003C4080, func_003C5880/5980, func_003CC4C0; types
UnkAI -> BattleAI, UnkAIMove -> AIMove, UnkAIParam -> AISettings; BattleAI fields 0x2FC4-0x2FCC
named. Handbook line after "The AI file's entry points" (read10).

Open targets, bottom-up: func_003BC9F0 (called with 0x12/0x15 before scoring), func_003BE380 and
its callees func_003BCB90/func_003BD170, func_003D2490 (reach map; args 8, 0 unknown),
func_003C3BD0, ai_eval_criterion's BattleAI 0x00 halfword (`unk00`, still unknown), func_003C0DB0,
then the entry points func_003BE720, func_003BEF40, func_003BFC60, func_003C4230, func_003C45C0,
func_003C5A80 ... func_003D1660 (see the handbook's units4 line), and func_003CB120 (also called from
actor_resolve_special).

Field proposals for other headers (include/game/actor.h, UnkActor): 0x136 `element` (the handbook
and Element_affinity), 0x140 `cost` (handbook, script_op_4594B0_13). 0x13E/0x142/0x144/0x15A and
UnkActorInfo 0x0E are rated by the AI but their roles are not proven here (0x0E against 0x13E reads
like current against max HP; 0x13E is the divisor in criterion 32's percentage).
Data: D_00509844-D_0050984A (four u16 set to 100, shown /100 and %100 in game_353BD0) not named.
