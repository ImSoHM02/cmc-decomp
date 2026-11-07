# views hand-off (after views3)

## Done in views3
- `UnkScriptReg` is in `include/game/script.h`; `regs` is `UnkScriptReg regs[8]` (`.regs[n].w`
  for words, `.b`/`.hu`/`.h` for the narrow reads). All narrow register labels are folded except
  `game_2CB350` (reverted: `func_002CE5B0` 93.68 -> 92.63 under the union).
- Exact: `func_002BE520`, `func_002BFDC0` (local for the call argument; `(s32)step <= 0`);
  `func_002F6D40` 100% but behind `NON_MATCHING` until `jtbl_00441450` is C data.
- `UnkPlayer` fields at 0x04-0x14 and 0x2C; `D_004906A8`..`D_0049070D` folded (neutral).
  `D_0048FF29/2E/2F` (u8) are `vars.unk149/unk14E/round` (neutral). `D_0048FD4C` extern gone.
- Gate proposal: `handoff/views3-gate-proposals.txt` (remove line 110, `func_002BFDC0` exact).

## Open, in order
1. `game_2CB350` `func_002CE5B0`: the game re-masks `id` (`andi v1,s3,0xffff`) and `arg` before
   the compares; try the union with `id`/`arg` declared wider (s32/u32 locals) before folding.
2. `func_002BE5A0` 89.02%: `cur` kept in `s0`, the product recomputed per row (row in
   hard-functions.md, game_2BB7A0).
3. The rest of the battle labels `D_0048FF24`..`D_0048FFF6`: types disagree between units
   (`D_0048FF28` s8/u8, `D_0048FF2E` u8/u16[], `D_0048FF78` four types); unify the types first,
   then add `vars` fields. `D_004900B8`, `D_00490680`, `D_004906B9` in `game_353BD0` (pointer
   arithmetic: `D_004906B9 + who * 0x54` and `+ who`, read the assembly first).
4. The 0x2E-stride group `D_00490728`..`D_00490755` (`game_2E2C60`).
5. Shop state `D_004934B0`..`BC`, `D_004934C8`, `D_004934ED`: unify per-unit types first.
6. `D_00493350`..`D_004933B0` near options: untested.

## What worked
- `build/views3/regfold.py` (script regs), `plfold.py` (player records: `LABEL[i][0]` ->
  `players[i].f`), `scfold.py` (scalar label -> member only where the extern type matches),
  `unwrap.py FILE FUNC` (drop a `NON_MATCHING` wrapper), `sc.sh`, `odiff.py`.
- **`sc.sh` scores stale objects when a unit fails to compile**: `grep FAILED build/views3/sc.log`
  after every run (a fold needs `game/battle.h` in units that only had the label).
- A local read before a call (`s32 index = reg; f(a, index);`) gave the game's second-argument-
  first load twice; it is open for a ruling.
- Unwrapping an exact function with a switch breaks the image while its table is assembly data.

## Near misses (rows in docs/hard-functions.md)
- `func_002FB520` 98.78%, `func_002D8550` 95.23% (known difference 9), `func_0039DAE0` 91.38%,
  `func_002E3300` 84.89%, `func_002D57F0` 97.87% (register colouring).
