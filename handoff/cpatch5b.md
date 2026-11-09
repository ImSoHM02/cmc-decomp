# cpatch5b hand-off (2026-11-09)

Read `docs/matching-log.md` "## cpatch5b". Gates are green (4/4, 0 WARN/HIT); cpatch5 + this lane can merge.

Done: the 16 moved findings (14 refingerprinted, `func_0032F440` exact and `func_002C1500` passing, their entries removed); `func_002DFBE0` at 98.2%.

Lever: with `fast_fptosi`, write float to `s64` directly (`(s64)f`, or pass the float to an `s64` parameter). An `(s32)` step brings back 2.3's `dsll32`/`dsra32 0`.

Open, in order:
1. `func_002DFBE0`: the 0.0f store (`sw zero` against the game's `swc1 $f2`) and float register order in the compares (row in `hard-functions.md`).
2. `func_002E7580`, `func_003C3130`: only a no-op `andi 0xFF` left in the gate; their rows still say "cvt.w.s" and need updating after a look at the diff.
3. Slightly worse float sums: `func_002C1A30`, `func_0032D6F0`, `func_00370D30` (one attempt each, operand order / product local).
4. Sweep INCLUDE_ASM game functions with `adda.s`/`madd.s` or `cvt.w.s` + `mfc1`, smallest first.
5. Other C with `(s64)(s32)` on a float (`func_0036CFD0` has `s64 frames = (s32)seconds;`): try `(s64)` directly.

Scripts: `build/cpatch5b/upd.py` (the gate_known rewrite, one-off), `build/cpatch5b/t/*.txt` (try.sh blocks).
