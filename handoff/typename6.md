# typename6 hand-off (unit-local Unk types)

Done (each byte-identical; no guarded score moved by these changes):
- Rows: func_00370EC0/EF0 -> `__ct__11Anim2DGroupFv`/`__dt__11Anim2DGroupFv` (anim2d_load passes both to func_001003A0, a new[] of 0xC-byte elements), func_00370F50/F60 -> `anim2d_group_init`/`anim2d_group_clear` (C names, as intlist_append); `UnkLists337` -> `IntListPair`.
- pad.h declares `pads_hold_controllers(Pads *, igObject *)`: game_init loads a0/a1, the body ignores both (reads g_controller_mgr, stores to g_pads.ref = D_00486808).
- game_32E630 `UnkSceneList` -> `igNodeList` (`_count`, `get(i)`; `get` already existed, alch342); elements cast to the `UnkSceneNode` view.
- game_312140/game_317E20 `UnkMetaFieldView` -> `igMetaField` (`_offset`); 312140's `ig_object_is_of_type` takes `igObject *`.
- stage.h `UnkLists337` now two `IntList`s + 0x10 pad (moved from game_337FF0); `UnkStageObj` -> the four real attr classes (setCachedUnitID/setEnabled).
- game_38C400 `UnkBattleCardBits` -> `BattleCard` (flag4, unk6_5).

Open, in order:
1. Stack actors: `UnkActorTemp34A` (34A070, 5 functions), actor.h `UnkTempActor`, 378090/37E970 `UnkActorTemp`, `UnkSortActor`: one game type `struct X : Actor { ActorInfo infoData; }` looks likely (378090 already derives ActorBase + IntList at 0x210); the explicit `__ct__9ActorBaseFv`/`__ct__7IntListFv` calls would become implicit: try one unit first, watch the scores.
2. game_39B9F0 `UnkBattleCardBits`/`UnkCardWord`: needs BattleCard's 0x6 word as a struct member (pointers to it are taken), so left.
3. Then open.py's list from `UnkFloat12` down (UnkPanel_close etc. are inline-function names, not types).
Note: report_start.json shows `script_op_actor_add` 89.91 -> 94.82 with or without this lane's changes (baseline stale).
Scripts in build/typename6/: check.sh, open.py, retype.py, addrows.py, stageobj.py.
