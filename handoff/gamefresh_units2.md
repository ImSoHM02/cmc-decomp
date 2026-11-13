# gamefresh units hand-off 2 (gamefresh11, 2026-11-13)

Units: game_2D2310, game_300F70, game_312140, game_373860, game_3AC190, game_2E7D50.
Read `docs/matching-log.md` "## gamefresh11" and the rows marked `open (gamefresh11)`
(`func_002EEFF0`, `func_002EEC30`) and `open (gamefresh8)` (`func_00317B10`, `func_003747E0`).

Scripts (gamefresh8's, in `build/gamefresh11/`; fix the lane name in `t.sh`):
`t.sh UNIT TAG`, `put.py UNIT FUNC BLOCKS [guard]`, `getblk.py`, `replblk.py`, `bare.py`, `cands.txt`.

What worked:
- game_2E7D50's two table-editor opcodes: `bool changed` (game `daddiu 1`), the flag set after
  each arm's inner `if` (shared `b` at the join), `if (x == 0) ... else x--;` for `bnezl`, locals
  declared in the game's s-register order, the `UnkTextBuf_create` inline for `new`.
- Both stop at a prologue copy of `D_004FDFD0` (`addu v0, v1, zero; lw s0, 0(v0)`): whatever
  expression reads `objs[0]` that way would fix both (and likely other opcodes of the unit).

Avoid (blocked):
- Split problem, report to the orchestrator: `func_002F2710`, `func_002F4CF0` (game_2E7D50),
  `func_002D9240` (game_2D2310) jump through tables in the shared `data_43DB24` piece.
- `func_003747E0`: known difference 10. blockscan flags on most of game_300F70, game_3AC190,
  game_373860.
- `func_002D8DA0` (game_2D2310): bitfield records of `D_0048FDE0` in 8-way unrolled loops; needs
  a struct view of 0x198.. (10-byte records) and 0x2D8.. (4-byte bitfields) first.

Open targets, in order:
1. `func_002D89C0` (248) in game_2D2310; `func_00302C70` (212) in game_300F70;
   `func_003764C0` (236) in game_373860; `func_003ACF90` (204), `func_003B1110` (252) in
   game_3AC190; then `func_002D8DA0` with the view above.
2. game_312140 `jalr` ones: `func_003130B0` (reflection fields through `func_0015DB50`),
   `func_003161F0`.
3. `func_00317B10`: its row's next step.
