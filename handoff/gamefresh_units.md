# gamefresh units hand-off (gamefresh6, 2026-11-13)

Units: game_37E970, game_39B9F0, then game_33D360, game_2AFC10, game_2D9980, game_3239B0, game_337FF0,
game_34A070 (gamefresh4's `cands.txt`, 100-256 instructions). Read `docs/matching-log.md` "## gamefresh6"
and the rows marked `open (gamefresh6)` (`func_0037F900`, `func_003845A0`).

Scripts (copy from gamefresh6's `build/gamefresh6/`, fix the lane name): `t.sh UNIT TAG`, `put.py`,
`addrow.py`, `blockscan.py`, `midnop.py [UNIT...]` (counts `nop`s outside delay slots: a non-zero count
often means a body-end `nop` 2.3 doesn't give).

What worked:
- `func_0039C6A0` exact: a `static inline` create helper (written-out `new`) assigned to a local, then stored.
- `UnkActor *actor = &D_00502FF0;` first, where the game keeps the address in `s0` across a switch.
- Block-scoped locals per branch change the colouring of each branch's loop.

Avoid for now:
- `func_00383C10`, `func_00381500`, `func_003813A0`: the `memcpy` argument load order (as `func_003845A0`).
- `func_0039D3D0`: the body-end `nop` before the loop increment (as `func_0037F900`).
- `func_003A3430`: byte locals on the stack, long.

Open targets, in order:
1. game_39B9F0: `func_0039FAE0`, `func_0039D580`, `func_0039BBB0` (no flags from either scan).
2. game_37E970: `func_00383C10` once the `memcpy` order opens; `func_003823D0`, `func_0037FAB0`.
3. game_33D360: `func_0033D360` (smart-pointer releases written out, refit3), `func_0033F8A0`,
   `func_00340760`, `func_00340A10`, `func_0033E320`.
4. game_34A070: all eight show no mid-body `nop`s (`func_0034DD40` first).
