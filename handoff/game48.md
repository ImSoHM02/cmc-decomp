# game48 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game48" and the four game48 rows in `docs/hard-functions.md`.

Done (exact, unguarded): `func_003779B0`, `func_00377CD0` (game_373860), `func_003322F0` (game_32E630).
Guarded NON_MATCHING with rows: `func_00328E70` (13 diff, scheduling), `func_00377A30` (31),
`func_0038B5C0` (14), `func_003323E0` (4, prologue only).

What worked:
- `fast_fptosi`: pass the float straight to an `s32` parameter, or `s32 x = f / 10.0f;`; `(s64)f * K` gives `cvt.w.s` + `mfc1` and the 64-bit multiply (`func_003322F0`).
- Loads then stores: copy a returned vector through `f32 x, y, z` locals (`func_003779B0`).
- Loop-invariant board reads (`cells`, `sizes[size]->w`) are locals before the loop in the game (`func_0038B5C0`); a cell bit read as `dsll32 25; dsrl32 31` is a `u8` bitfield (unit-local `UnkCell38B`).
- `UnkTrack` got a virtual at 0x34 (`setRange(s32, s64, s64)`) and `unk20` now takes two floats (no vtables are emitted by the unit).

Open targets, in order (brief list, from where this lane stopped):
1. `func_003323E0`: only the late `$s0` copy of `track` (row).
2. `func_0038B5C0`: `i`/cells register swap and a `nop` after the `sd` (row).
3. `func_0039A3E0`(56) `func_0038B4C0`(64) `func_003BA0B0`(64) `func_003C5880`(64) `func_003C5980`(64) `func_003B9FA0`(68) `func_00331660`(72) `func_003BA1B0`(72) `func_003AA6C0`(80) `func_002B2DF0`(84) `func_003B9880`(84) `func_002B4710`(96) `func_003BA2D0`(96) `func_003A9A30`(100) `func_00331780`(104) and the rest of the game48 brief list.
4. `func_00328E70`, `func_00377A30`: scheduling, after the rest (rows).

Scripts: `build/game48/t/run.sh UNIT blocks...` (one score line per block file), `build/game48/t/*.txt` (tried blocks), `build/game48/insrows.py`, `build/game48/inseng.py` (one-off doc inserts).
