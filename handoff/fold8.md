fold8 (2026-11-20): more per-unit views folded into shared types, each commit byte-identical.
Done: game_300F70 reads g_board_actors/g_camera as actor.h's UnkActor and stage.h's CamNode, and its BattleObj,
BattleMgr, UnkSide300, UnkObj306310, UnkObj306490, UnkKeyNode/UnkKeyList are battle.h's (UnkBattleSide gained the
game's empty destructor: without it the two `delete mgr->sides[n]` compile 16 bytes shorter); game_373860's
UnkObjMgr373 is BattleMgr; include/game/modelfit.h `CardModelFit` (2D9980, 37E970, 38C400); include/game/hitarea.h
`HitArea`/`HitAreaList` (39B9F0, 3AC190; 0x04/0x06 `u16 value/maxValue` from the lhu reads, 0x0C `u8 *script`).
StageEntry (stage.h): 0xA8-0xE8 are now twelve igRef members (game_32E630's func_00335A00 releases them),
UnkEntryXform is an igObject in stage.h, 0x134 active / 0x138 self. Moved: game_2C3500 script_op_markers_load
98.19% -> 98.09% (objdiff base; row updated).
Open, in order:
- game_32E630's UnkScene/Stage: folding is a text job (fold32e.py, keeping UnkStatus for func_0015B640), but
  stage.h's Stage makes the matched clip_load_data's frame 0x50 instead of 0x60 (its renderer call: stage.h's
  igRef<StageRenderer> + vfunc60 returning igResult against the unit's raw UnkRenderer returning POD UnkStatus).
  Try vfunc60 returning a POD result type in stage.h (check game_337FF0's func_0033BD10 stays matched).
- game_337FF0's UnkActor2/UnkOwned33B into StageEntry (0xB4 scene, 0xC4/0xC8 raw vs igRef, 0xD4/0xD8 igObject**,
  0x10C counter vs lights): coordinate with cdraft8's unit edits.
- battle.h's `sides[3]` is indexed by window number (up to 48) in game_300F70 and five script units: needs a ruling.
Scripts: build/fold8/fold.py FILE 'old@@new[@@N]' (\n allowed), fold300.py, fold32e.py, foldfit.py, foldhit.py,
bindiff.py A B (differing words of two binaries).
