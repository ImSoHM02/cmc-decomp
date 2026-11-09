# game64 chain hand-off (after game70; volume in game code)

Candidate list: `build/tools-shared/worker_tools/game63/cands.py [MAXLEN]` (copy to your lane
dir; `py -3` from the worktree root). game70 copied it with game68's `asm.sh UNIT FUNC...` and
`guard.py SRC BLOCKS` into `build/game70/` (also in the main checkout's worker_tools if copied).

Done by game70 (exact, unguarded; gates 4/4, 0 WARN/HIT, 7984 -> 7992, build byte-identical):
`func_003048C0`, `func_00304970`, `func_003049C0` (game_300F70); `func_002B02D0`,
`func_002B0360`, `func_002B20A0`, `func_002B2B70` (game_2AFC10); `func_002B4890` (game_2B2C00).

What worked
- Pointer-returning search loops: `UnkEntry *entry = &table[i];` in the loop, `return entry;`
  (cpatch8 closed the old difference-3 rows; check other "known difference 3" loop rows).
- Soft-float operand order: a typed `f64` local for the constant factor, multiplied first.
- Distribution: a `start * 8` local stops MWCC folding `start * 8 + lo * 8` into `(a+b)*8`.
- Struct returned by value (`igVec3f f(...)`, hidden pointer in a0) when the caller keeps the
  fields in callee-saved FPU registers right after the call.
- Split-named data bytes (`D_0040C812`...) as `extern "C" u8 NAME[];` at file scope.

Avoid
- try.sh `@head` lands after the includes: a prototype using a unit's own struct must go in the
  unit's extern "C" block instead (game_2AFC10).

Open, in order
1. Candidate list from 36 instructions: game_2B2C00 `func_002B62B0`, game_2C3500 `func_002C8150`,
   game_2E7D50 `func_002F0D70`/`func_002F2DF0`/`func_002F5310`, game_300F70 `func_00309D50`/
   `func_00309DE0`, game_373860, game_37E970, then 40+.
2. Rows by game70: `func_003059B0` (colouring only; a dump of the inlined body), `func_00309B60`
   (loop-padding nops: compiler), `func_003B9F20` (difference 15).
3. game68's NON_MATCHING rows (func_00324F70, func_00376870, func_00377310/7720, ...).

Skip: game67's skips (func_00340270, func_00377570, game64's list); game71's units this round
(game_337FF0, game_33D360, game_2A7270): check whether they are free again.
