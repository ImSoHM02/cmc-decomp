# worldh2 hand-off (2026-11-20)

Open targets, in order:
1. `func_00395A00` (game_38C400, guarded, about 500 of 666 lines): slot order of the five `igVec4f` targets
   (game: conversions and loop copies 0x60-0xE0, targets 0xF0-0x130, inline copies 0x140-0x1A0; frame 0x1C0,
   ours 0x1A0) and the loop's two vector copies, which ours keeps in registers. Blocks `build/worldh2/b1`-`b5.txt`.
2. `func_003AEC20` (game_3AC190, two height calls), then `func_00365C60` (game_3654B0): not written.
   game_3654B0 includes `board.h`, so `BoardView::worldHeight`/`cellAt` are already declared there; define them
   in the unit after its `extern "C"` `func_002C25C0`/`func_002C2630` (as game_38C400 does).
3. `script_op_415300_54` (game_2BFB00): the conversion form gives 19 lines (slots reversed); see the row note.
4. `func_00328AE0`: untouched since worldh1.

What worked: `g_board->cellAt(actor->cur.pos)` (member inline, const ref) for the game's temporary plus copy;
the converting constructor `UnkWorldPos(const UnkActorVec4 &)` (worldpos.h, defined in actor.h).
Avoid: calling `func_002C2630(board, actor->cur.pos)` directly (no copy constructor); targets as `igVec4f(...)`
argument temporaries (b3, interleave with the conversions, 568).
Rows: hard-functions.md last row (`func_00395A00`) and the `script_op_415300_54` row's worldh2 note.
