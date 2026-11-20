fold1 (2026-11-20): first struct-view folds from handoff/viewclust1.md, each byte-identical.
Done:
- MsgWindow: game_300F70 includes game/message.h; UnkMsgWindow300, UnkMsgTable300, UnkList300 are
  MsgWindow, MsgTable, MsgBuf. func_00309F50/func_0030A030's prototypes moved from message.h to
  battle.h (300F70 defines them with its UnkMgrObj); the unit's duplicate prototypes dropped.
- New include/game/card.h: CardData (7 views plus game_2D9980's `u8 g_card_data[][0x1C]`, which
  viewclust missed) and CardForm (the 8 D_0041AB90 views; one split at 0x0: type 0-3, sub 4-11,
  kind 12-14; game_34A070's byte read `& 0xF` is `.type` with the same lbu). Renamed: 3A63C0
  attr/value -> type/sub, 2D2310 kind -> sub, 2D9980 unk0_4 -> sub, 35A5E0 0x6 type -> unk06_0,
  38C400 unk02 -> flags02.
Open, in order:
- game_300F70's UnkMgrObj / UnkMgr3A88 = battle.h's UnkBattleObj / UnkBattleMgr (g_battle_mgr);
  fold them and the two moved prototypes can take one type.
- viewclust1's other folds: g_board, g_scene (new scene.h), StageEntry, CamNode, Anim2D, the
  image bank, the g_light_set light.
- Including a header can clash with a unit's extern "C" prototypes and with views viewclust does
  not see (plain byte arrays): build once early. game_2E7D50 and game_385700 still declare
  `u8 g_card_data[][0x1C]`: fold them into CardData next.
Scripts: build/fold1/fold_msg.py, fold_card.py, fold_form.py (one-shot edits).
