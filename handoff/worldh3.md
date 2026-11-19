# worldh3 hand-off (2026-11-20)

Open targets, in order:
1. `func_003AEC20` (game_3AC190; proposed `board_marker_step`): draft b4 (742 diff, 745 vs 762), not committed
   (equiv_check WARN). Its row (last in hard-functions.md) has the levers. To score blocks, first run
   `build/worldh3/srcprep.py` (adds `worldHeight`/`cellAt` in-class to the unit's `BoardView`, cellAt =
   `func_00328E70`, and the `(u8 mode, s8 dir)` prototype); revert the unit afterwards.
   Left: the materialised all-bits test (`xor`/`sltiu`/`beqz`; `!((m & k) ^ k)` gives `xor`/`beqz` only),
   the post-loop `i < 27` re-test after both 27-step loops, frame 0x110 vs 0x120 (game saves s6, f23).
2. `func_00365C60` (game_3654B0): not started; m2c has three goto blocks and soft-double calls.
   `BoardView::worldHeight`/`cellAt` and both callee prototypes now come from `board.h`, so no unit edits are needed for them.
3. `actor_cell_marker_update` (game_38C400) slot order: as worldh2's hand-off.

Done: `board.h` holds the one definition of `worldHeight`/`cellAt` and the one prototype of
`func_002C25C0`/`func_002C2630` (ruling worldh2's clean-up); byte-identical.
Scripts: `build/worldh3/` (t.sh, guard.py, putbody.py, opdiff.py = mnemonic alignment of a .chk, srcprep.py, b1-b7.txt).
