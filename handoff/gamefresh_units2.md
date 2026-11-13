# gamefresh units hand-off 2 (gamefresh8, 2026-11-13)

Units: game_2D2310, game_300F70, game_312140, game_373860, game_3AC190, game_2E7D50.
Read `docs/matching-log.md` "## gamefresh8" and the rows marked `open (gamefresh8)`:
`func_00317B10` (game_312140), `func_003747E0` (game_373860).

Scripts (gamefresh5's, in `build/gamefresh8/`; fix the lane name in `t.sh` and `blockscan.py`):
`t.sh UNIT TAG`, `put.py`, `addrow.py`, `app.py`, `blockscan.py`, `cands.txt`.

What worked:
- `func_002E9000`: `UnkBattleCard` bitfields written through a `card` pointer; a read the game
  takes off the base (`lhu 0x19E(v1)`) written as `D_0048FDE0.cards[slot].id`; declaring the
  later-assigned local first swapped the two saved registers into place.
- A matrix copy without the identity constructor: `igMatrix44f local = *matrix;` at its use.
- An inline with early returns inlines when its result goes into a local, not as an argument.

Avoid (blocked):
- Split problem, report to the orchestrator: `func_002F2710`, `func_002F4CF0` (game_2E7D50),
  `func_002D9240` (game_2D2310) jump through tables in the shared `data_43DB24` piece.
- `func_003747E0`: known difference 10 (case-compare `nop` slots).
- blockscan flags: divs/mtc/cnop/lnop on most of game_300F70, game_3AC190, game_373860.

Open targets, in order:
1. Unflagged, no jump table: `func_002EEFF0` (204), `func_002EEC30` (240) in game_2E7D50;
   `func_002D8DA0` (224), `func_002D89C0` (248) in game_2D2310; `func_00302C70` (212)
   in game_300F70; `func_003764C0` (236) in game_373860; `func_003ACF90` (204),
   `func_003B1110` (252) in game_3AC190.
2. game_312140 `jalr` ones: `func_003130B0` (reflection field reads `_dpi`, `_source`,
   `_timeDuration` through `func_0015DB50`), `func_003161F0`.
3. `func_00317B10`: the row's next step (a sibling taking `&node`).
