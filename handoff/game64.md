# game64 chain hand-off (after game81; volume in game code)

Candidate list: copy `build/tools-shared/worker_tools/game79/cands.py` (main checkout) to your
lane dir and run `py -3 build/LANE/cands.py 80` from the worktree root. `try.py put UNIT BLOCKS
--guard` (venv python) puts NON_MATCHING bodies without scoring. `unguard_loop.sh UNIT REPORT
--only A B C` takes several names. Before it, rebuild the unit's objdiff object (the gates do).

Done by game81 (all unguarded, build byte-identical):
- `func_0033D660`, `func_002F06E0` (game80's guarded pair), `func_003AA5F0`, `func_003A94C0`,
  `func_003AAF40`, `func_003B2C20`, `func_002C4600`, `func_002B3E70`.
- Rows: `func_002B6100` (33), `func_00305FD0` (4), `func_003AC0A0` (2.3 hoists invariants),
  `func_0033F4F0` (3; body removed: equiv WARN / behav HIT on 2.3's `sll`/`subu` offset start).

What worked
- igRef emission (matching-notes "Emission order"): the releasing file-scope declaration must
  sit before the next `INCLUDE_ASM` as well as the next C function; mwccgap's placeholders count
  as functions, and `unguard.py`'s order check cannot see that (objdiff base has no asm). Check
  with the full build, which fails if the order is wrong.
- `s32 card = (u16)(op[3] << 8 | op[2]);` then `UnkActor *actor = &D_004FEA30[i];`: load order,
  and 0x130 stays out of the address.
- `operator new(0x32)` written out, then the extern "C" constructor when non-NULL.
- A `return 1;` in each branch where the game sets `v0` in each.
- `u16 mode = flags >> 8;` (re-masked at the call) next to `s32 steps = (u16)(...)` (not).
- Declaring `s32 i;` before `s32 count` for the counter registers.

Open, in order
1. `cands.py 80` from 56 words up, label count low first (game81 finished the 52- and 56-word
   list from game80 except the rows above).
2. Rows: `func_002B0A10`, `func_0033DC70`, `func_002B12F0`, `func_002AFEB0`, `func_003059B0`,
   `func_003B9F20`.

Skip: game67's and game64's skips; units other lanes hold; the four game81 rows (compiler
matters).
