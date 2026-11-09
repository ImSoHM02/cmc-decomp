# game49 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game49" and the rows of `func_0038B5C0`, `func_0039A3E0`, `func_003323E0` in `docs/hard-functions.md`.

Done (exact, unguarded): `func_0038B4C0` (game_38B320).
Guarded NON_MATCHING: `func_0038B5C0` (9 diff, one `nop`), `func_0039A3E0` (41, registers only, new row),
`func_003323E0` (4, unchanged; void* parameter tried).

What worked:
- Loop register for `i`: declare `UnkActor *actor = D_004FEA30; s32 i;` first, the board locals after.
  This put `i` in `v1` like the game in `func_0038B4C0` and `func_0038B5C0`.
- Two-byte script operand compared with a u16 cell field: `s32 id = (u16)((p[1] << 8) | p[0]);`
  and `cell.id == (u16)id` gives the game's two `andi 0xFFFF` (awaiting a ruling, see the log).
- `UnkCell38B` now has `u16 id` at 0x00.
- `func_0039A3E0` returns nothing (`jr ra; nop`): prototype is `void` in game_38C400 and game_3A63C0.

Avoid: declaration-order and `continue`/`&&` shapes for `func_0039A3E0` (all 41-44), and the
`void *` parameter for `func_003323E0`.

Open targets, in order:
1. `func_0038B5C0`: the `nop` at the inner join (row).
2. `func_0039A3E0`: `i` vs the hoisted 0x115 constant registers (row).
3. `func_003BA0B0`(64) `func_003C5880`(64) `func_003C5980`(64) `func_003B9FA0`(68) `func_00331660`(72) `func_003BA1B0`(72) `func_003AA6C0`(80) `func_002B2DF0`(84) `func_003B9880`(84) `func_002B4710`(96) `func_003BA2D0`(96) `func_003A9A30`(100) `func_00331780`(104) and the rest of the game49 brief list.
4. `func_003323E0` (try it as a `UnkTrack` method), then `func_00328E70`, `func_00377A30` (rows).

Scripts: `build/game49/run.sh UNIT blocks...` (worktree-local; game48's `t/run.sh` cds into the
main checkout, don't use it from a worktree), blocks in `build/game49/t/` (`b*` 38B5C0, `d*` 39A3E0,
`e*` 38B4C0, `a` 3323E0).
