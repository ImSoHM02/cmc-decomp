# gamefresh units hand-off (gamefresh14, 2026-11-13)

Units: game_37E970, game_39B9F0, game_33D360, game_2AFC10, game_2D9980, game_3239B0, game_337FF0,
game_34A070 (`cands.txt`, 100-256 instructions). Read `docs/matching-log.md` "## gamefresh14" and
the rows `func_003823D0`, `func_0033F8A0`, `func_0037FAB0`.
Scripts (copy from `build/gamefresh14/`, fix the lane name in each): `t.sh UNIT TAG` (try.sh on
`TAG.txt`), `apply2.py UNIT TAG FUNC` (puts a block in guarded, its @head before it),
`regard.py`, `addrow.py ROWFILE`, `cands.txt`. A @head goes right after the includes, so a type
defined later in the unit must go in the function's block instead.

Settled (gamefresh14):
- The body-end `nop` (`func_0037FAB0`, `func_0037F900`, `func_0039D3D0`) is known difference 33:
  the block falling through into a join whose head a `beql` copies. Don't spend tries on it.
- `func_003823D0` at 12 diff: a step `switch (D_0048FD40.step)` with `case 0: ... break;` and
  `default:`, `break` on the path that shares `return 0x80`; `u8 owner` tested `if (owner)`;
  declaration order fixes the `s0`-`s2` colouring.

Avoid for now:
- `func_00383C10`, `func_00381500`, `func_003813A0`: the `memcpy` argument load order.
- `func_0033F8A0` until `func_0033F5D0` (its caller) is C: it is a recursive inline.

Open targets, in order:
1. `func_003823D0`: the `a3`/`a2` argument order (a `--sched` dump of the case-0 call).
2. game_33D360: `func_0033D360` (smart-pointer releases written out, refit3), `func_00340760`,
   `func_00340A10`, `func_0033E320`; `func_0033F5D0` then `func_0033F8A0` (row).
3. game_34A070: starting with `func_0034DD40`.
