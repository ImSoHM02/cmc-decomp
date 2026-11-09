# game51 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game51" and the hard-functions rows of `func_003BA0B0` and
`func_003C5880`/`func_003C5980`.

Done: nothing exact. `func_003BA0B0` guarded NON_MATCHING (37 of 64, known difference 15);
`game/layer2d.h` now included in game_3B8680 and its prototype is the real one.

Findings:
- `func_003B9FA0`, `func_003BA0B0`, `func_003BA1B0` (and probably `func_003BA2D0`) open with
  `ori 0xFFFF; and` on the colour's high half: known difference 15. Don't spend time on them
  until 15 is closed; the `x4` spelling in `build/game51/t/x4.txt` is the best one so far.
- `func_003C5880`/`func_003C5980` are not twins of the 3BA group: they are the AI's
  tile-distance pair. With an `s32` return and `return (s16)(...)` they reach 10 of 61 (only
  the two `abs` register blocks), but the matched callers then re-extend, so the bodies cannot
  go in while the return type is `s32`. Blocks: `build/game51/t/w1.txt`.
- `func_00331660` (UnkTimedTrack, frame to nanoseconds `(s64)(s32)frame * 1000000000 / 60`):
  blocks `m1.txt`, `m2.txt` drafted, needs `pad88` turned into `s64 unk88` and an extern "C"
  prototype in game_32E630's block (see the log for its score, if any).

Open targets, in order:
1. `func_00331660` (blocks above), then `func_00331780`.
2. `func_003B0E10`, `func_002C0080` (sqrt callers, game50's notes).
3. The rest of the cvt.w.s list from `func_003AA6C0` on (skip the 3BA group: kd15).
4. `func_002B0BF0`, `func_003D7470`, `func_00303F90`, `func_00312240`.
5. Near misses: `func_0038B5C0`, `func_0039A3E0`, `func_002C3530`.

Scripts: `build/game51/run.sh UNIT blocks...`, `build/game51/guard.py UNIT BLOCKS` (puts blocks
in as NON_MATCHING), generators `gen_a.py`, `gen_c.py`.
