# typename23 hand-off (actor head views agree with UnkPlacementEx; ActorStats)

Done (byte-identical): `Vec4 : igVec4f` (worldpos.h), so ActorBase 0xE8/0xF8 are `Vec4` and actor_sync_entry
passes `&actor->unkF8` to func_001DD370 with no cast; ActorBase 0x178 `igMatrix44f`; UnkPlacementEx 0x170
`UnkActorSkill` (Flags8 and UnkActorSkill moved to placement.h; UnkShorts4, UnkWords15 gone); `ActorStats`
(placement.h) is the 0x134-0x16F block, one member `stats` in both views; field uses are `actor->stats.X`.
Watch: the matched script_op_points_add_actor_gain is 98.22 in the objdiff base object only (linked build exact).

Open, in order:
1. The fold itself: the copy constructor 0x2EFEC0 copies 0x000-0x1C3, ActorBase runs to 0x210. Likely ActorBase
   ends at 0x1C4 and 0x1C4-0x20F move to Actor; the local stack classes deriving from ActorBase in game_378090
   and game_38B320 put the list at 0x210 and need that tail. Then the symbol row
   `__ct__14UnkPlacementExFRC14UnkPlacementEx` -> `__ct__9ActorBaseFRC9ActorBase`.
2. game_2A7270 `extern void *g_fog_set` (twice) as FogSet * (game_2CB350 already declares it so; the two
   creators go through `void *fog` from operator_new and the explicit `__ct__6FogSetFv`); UnkEvent.
3. UnkNodeColor (game_38C400), UnkTime37 (game_37E970); camera rotate helper rows (cdraft42); open.py list.
Scripts: build/typename23/fixstats.py (error-driven `stats.` insertion from a ninja log), rxstats.py, check2.sh.
Rows: matching-log "## typename23"; game-structs ActorStats and UnkPlacementEx rows.
