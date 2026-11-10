# game103 hand-off (guarded game functions in warm units)

Base d198082c. try.sh scores warm units warm (objdiff base object via `tools/cc.py --base`, which runs `warm_compile` for units in `config/warm_files.txt`).

Done: `func_002C3530` exact and unguarded (row in `docs/hard-functions-done.md`).

Open targets, in order
1. `func_00326E30` (game_3239B0): one word left, `addu v0,v0,v1` at 0xE8 (cells first in the game). `UnkGridBoard_index` now has `s32 w` (committed). Tried cells local, pointer-plus form, `s32`/`u32` index local: no change. Probably difference 3 (byte-offset form); wait for its ruling.
2. `func_00389900` (game_385700): `s1`/`s2` swap and the game's `li 0xffff; and` mask on the first `func_00341D70` result. `u16` local, `(u16)`, `& 0xFFFF`: no mask. See the game_385700 row.
3. `func_0036CFD0` (game_3654B0): anim address scheduled before the `* 1000000000` chain in the game, plus a `nop` in the `bltz` slot and a duplicated `sll` in the `bnez` slot. Source-order changes do nothing; next is a scheduler dump (check that `tools/mwdump.py` applies the warm-up first).
4. `func_002AF500`: blocked by compiler differences (inline `cvt.w.s`, `div` nops, `bnezl`); row unchanged.
5. `func_002E1860`: not started this lane.

What worked: new locals for call arguments computed before a test, in the order the game computes them (`func_002C3530`: z, y, x).
Avoid: `func_002D2D90` (cold unit), game_2E7D50 card rows, difference-33-only functions.

Rows to read: hard-functions.md rows for game_3654B0 `func_0036CFD0`, game_385700 (`func_00389900` part), game_3239B0 (`func_00326E30` part).
Scripts: `build/game103/` (blocks a*.txt, b*.txt, c*.txt, d*.txt; `rowed.py` edits rows).
