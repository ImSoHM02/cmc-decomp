# read46 hand-off (naming: game_35A5E0 board, game_341B00 battle-screen ops)

Rows: `config/renames.tsv` block `# read46, 2026-11-20` (20 rows: 12 board functions, 7 screen ops, 1 data).

Functions left under placeholder names, in the order to try:
- game_35A5E0: `func_00363BD0` and `func_00364D60` (cell flag 0x80, record kind 3: what the second effect mark means), `func_00362940` (move pattern, writes bits 0/1 through a pointer for `script_op_415750_3`), `func_0035C240` (igRay from the camera to the marker, sets entry alpha; looks like fading what hides the cursor, unconfirmed), `func_0035D610` (board entry/board load), `func_0035F950`/`func_0035FE40`/`func_00360360`/`func_00360860` (geometry builders of `script_op_board_load`), `func_00361BA0`, `func_0035EA20` (needs `func_0033A450` read first), `func_00364D50` (wrapper of `func_00364820` mode 0).
- game_341B00: the message fields `func_00341DC0`, `func_00342740`, `func_003427A0`, `func_00342AD0`-`func_00342ED0`, `func_00343050`, `func_00343610`; the screen ops `func_00343AF0`, `func_00343C40`-`func_00344110`, `func_003444D0`-`func_00344510`, `func_00344590` (stats on the cursor cell?), `func_00345340`, `func_003453C0`/`func_003455E0`, `func_00345820`, `func_003471F0`/`func_00347920`/`func_00347F70` (card info from `D_0041AB90`), `func_00349090`, `func_00349300`.
- The player record offsets disagree between the handbook (points +0, bound +2, gain +4 from `D_004906A8`) and the C views (`players[].unk04`/`unk06` in game_37E970): settle the base of `g_battle_state.players` before naming `unk02`/`unk04`/`unk06`.

Field proposals for shared headers (not applied):
- `BoardCell.threatCount` (0x04, include/game/board.h): the reach walks reset it to 0xFF and write the step value (`& 0x3F`) for each reached cell, 0 on the actor's own cell; it reads as a step or distance, not a threat count. Proposed `reachStep` after a lane reads `func_00362380` fully.
- `UnkActor.unk152`/`unk153` (include/game/actor.h): `movePattern`/`attackPattern` (indexes into `g_range_patterns`, handbook read13).

MsgBuf stays `MsgBuf` (read8's evidence holds; no general byte-stream reader found in game_341B00).
