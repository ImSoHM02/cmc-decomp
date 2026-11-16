# gamefree13 hand-off

Exact (bare): `func_003AD2C0` (game_3AC190, 516), the board timers opcode.

Guarded with rows: `func_0039BF80` (game_39B9F0, colour, 20 lines), `func_00381500`
(game_37E970, sched, 41), `func_00383EE0` (game_37E970, colour, 5).
Row only: `func_003AB870` (game_3A63C0, 118 vs 126; equiv_check WARN, kept out).

Open targets, in order:
1. `func_00383EE0`: only the first of three `(u32)(u16)` conversions colours differently (row).
2. `func_003AB870`: the game re-reads `ids[i]` and zero-extends op[3] (row has the full body).
3. `func_0039BF80`: a2/a3 swap between `D_00504054` and its copy (row).
4. `func_00381500`: bit-field constants hoisted out of the part-record loop (row).
5. Not tried: `func_003B8F60` (game_3B8680, compiler-unrolled x8 loop and uninitialised saved
   registers; likely hard), `func_003D6D90` (no m2c draft), `func_00313AC0` (refcounted Alchemy
   list walk, recursive), `func_003A5350` (copies the 36-byte table D_00424390 to the stack with
   lq/sq: a local initialised array, which needs the table's data owned; not ruled).

What worked
- game_3AC190 and game_3A63C0 are C++: new functions need `extern "C"`, and prototypes using
  unit-local types go in the function's block (try.sh puts `@head` before the unit's typedefs).
- `slti at` tests: write `x <= K - 1` / `x > K - 1` (`count > 1`, `D_00505620 <= 0x7F`).
- A pointer local for a record read three times cost 55 lines; the repeated full expression
  matched.
- `s32 x = (u16)(op[a] | op[b] << 8)` where the game masks once (u16 locals re-mask at calls).

Rows: search `gamefree13` in docs/hard-functions.md. Scripts: build/gamefree13/ (t.sh, place.py,
guard.py, row.py, getblk.py; R set to the worktree).
