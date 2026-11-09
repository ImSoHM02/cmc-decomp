# game51 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game51" and the hard-functions rows of `func_003BA0B0` and
`func_003C5880`/`func_003C5980`.

Done: `func_00331660` exact and unguarded (game_32E630). `func_003BA0B0` guarded NON_MATCHING
(37 of 64, known difference 15); game_3B8680 now includes `game/layer2d.h` and has its real
prototype.

What worked: a float scaled into a 64-bit value is `(s64)frame * 1000000000 / 60`; going through
`s32` (cast, local, or `LL` constant) adds a `dsll32`/`dsra32 0` the game doesn't have.

Avoid:
- `func_003B9FA0`, `func_003BA0B0`, `func_003BA1B0` (probably `func_003BA2D0` too) open with
  `ori 0xFFFF; and` on the colour's high half: known difference 15. Wait for 15; the `x4`
  spelling in `build/game51/t/x4.txt` is the best so far.
- `func_003C5880`/`func_003C5980` are not twins of the 3BA group: they are the AI's tile
  distance pair. An `s32` return with `return (s16)(...)` reaches 10 of 61 but breaks the
  matched callers, so they stay assembly (blocks `build/game51/t/w1.txt`).

Open targets, in order:
1. `func_00331780` (104, same unit: timed track range set; two virtual calls at 0x20 and 0x14,
   `__muldi3` by 1000000000, the same `(s64)` frame conversion, `0x94` set to -1/-2).
2. `func_003B0E10`, `func_002C0080` (sqrt callers, game50's notes).
3. The rest of the cvt.w.s list from `func_003AA6C0` on (skip the 3BA group: kd15).
4. `func_002B0BF0`, `func_003D7470`, `func_00303F90`, `func_00312240`.
5. Near misses: `func_0038B5C0`, `func_0039A3E0`, `func_002C3530`.

Scripts (lane worktree): `build/game51/run.sh UNIT blocks...`, `build/game51/guard.py UNIT
BLOCKS` (puts blocks in as NON_MATCHING), generators `gen_a.py`, `gen_c.py`; blocks in
`build/game51/t/` (`m4` 331660 exact, `x4` 3BA0B0, `w1` 3C5880/3C5980).
