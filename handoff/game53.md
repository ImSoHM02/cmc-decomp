# game53 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game53" and the hard-functions rows of `func_00331780`,
`func_003AA6C0`, `func_002B4710`.

Done (exact in objdiff, still guarded: unguard_loop says "out of address order"): `func_003B0E10`
(game_3AC190, ray probe), `func_002B2DF0` (game_2B2C00, GS
screen offset). Guarded NON_MATCHING: `func_003AA6C0` (39). Back to INCLUDE_ASM after checker
warnings: `func_00331780` (67), `func_002B4710` (27; blocks b1, e2, e7).

What worked:
- `func_003B0E10`: `igRef<igAABox> box(igAABox::instantiateFromPool(NULL), igTakeReference())`
  for the spilled, never-counted local; a discarded `sqrt(...)` statement for the lone `sqrt`
  call (needs a ruling); `igMatrix44f matrix;` then `igMatrix44f world(matrix);` right before
  the call that takes `&world`; the `f32` parameter before the `s32` one (argument copy order).
  The game unit calls `sqrtf` out of line (`include/math.h` gives `jal sqrtf` here).
- `func_002B2DF0`: `UnkVec2f offset = *(UnkVec2f *)&cam->unk160;` (a POD copy stays in memory;
  igVec2f is register-promoted), `func_002B4710` as an out-parameter function
  (`igVec3f shifted; func_002B4710(&shifted, cam);`) and member-wise `offset.x = shifted.x`
  (a struct assignment gives `ld`/`sd`).

Avoid: brace-initialising a struct from non-constants (MWCC goes through a constant template).

Open targets, in order:
1. `func_002C0080` (456, sqrt; m2c draft in tools-shared; not started).
2. The cvt.w.s list from `func_003B9880` on (skip the 3BA group, kd15): `func_003A9A30`
   `func_00393370` `func_00393540` `func_003AB020` `func_003BE380` `func_003CC4C0`
   `func_002AA9C0` `func_003320F0` `func_003A9E90` `func_002B3F50` `func_0033CD70` `func_003C0DB0`.
3. `func_002B0BF0`, `func_003D7470`, `func_00303F90`, `func_00312240`.
4. Rows: `func_00331780` (why the span multiply calls `__muldi3`), `func_003AA6C0`,
   `func_002B4710`.

Scripts (lane worktree `build/game53/`): `run.sh UNIT blocks...`, `guard.py UNIT BLOCKS`,
`addrows.py ROWS` (appends hard-function rows); blocks in `build/game53/t/` (`a6` 3B0E10,
`d8` 2B2DF0, `b1` 331780, `c5` 3AA6C0, `e7` 2B4710).
