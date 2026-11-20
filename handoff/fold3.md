fold3 (2026-11-20): struct-view folds after fold2, each byte-identical.
Done: new include/game/light.h `Light` (0x48; game_3239B0's UnkLight + game_337FF0's UnkLight337;
0x2C-0x34 igRef<igObject> transform/group/time, 0x44 `u16 tag`); game_32E630's 0x40-byte light is
`EntryLight` and its g_light_set/func_00325530 take `Light`. game_36DCC0 uses camera.h's CamAnim
(`(s32)(clips[i] & 0xFFFFFFFFLL)`, the game's ld+mask; 0x90 is `pos`). battle.h: UnkBattleObj and
UnkBattleMgr are `BattleObj` (fullest layout, game_300F70's fields in) and `BattleMgr` (tail 0x250-0x3880
added); 8 units renamed only. Row 474 updated.
Open, in order:
- game_300F70 still has its own BattleMgr/BattleObj/UnkObj306310/UnkObj306490/UnkKeyList views. Blocker:
  its `sides[64]` (`delete mgr->sides[n]; new UnkSide300` with `~UnkSide300() {}`) against battle.h's
  names for records 3/4/7/13 (`cursor`, `side160`, `cursor2`, `side184`; 25 uses in 2A7270, 2D9980,
  2E7D50, 341B00, 378090, 3B1960). An anonymous struct in an anonymous union does not compile under 2.3
  ("undefined identifier"). Next: one `UnkBattleSide *sides[64]`, UnkBattleCursor's 0x0A union moved into
  UnkBattleSide, and those 25 uses read `sides[3]` etc. (needs those units; and test whether giving
  UnkBattleSide the empty destructor keeps every unit byte-identical). Script build/fold3/fold_battle.py
  is the full attempt (it also folds 300F70: `obj + 1` for anim_stop_in_range, `text.data`, `o->` drafts).
- gate_known.txt rows 128-130 (game_36DCC0 cam_anim_get_view equiv/behav, cam_anim_find_camera equiv)
  need new fingerprints (cc605e9d3c2b, 6fc7c6258992, 3a1acb893da2): same findings, code changed by the fold.
- Anim2D (handoff/fold2.md) not started.
