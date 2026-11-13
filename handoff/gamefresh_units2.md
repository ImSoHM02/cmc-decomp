# gamefresh units hand-off 2 (gamefresh20, 2026-11-13)

Units: game_2D2310, game_300F70, game_312140, game_373860, game_3AC190, game_2E7D50.
Read the rows marked `open (gamefresh20)` (`func_00306490`), `open (gamefresh11)`
(`func_00302C70`), `open (gamefresh16)` (`func_003ACF90`), `open (gamefresh8)` (`func_00317B10`)
and `parked (known 17)` (`func_003161F0`).

Scripts (in `build/gamefresh20/`; fix the lane name in `t.sh`, `gates.sh`, `blockscan.py`):
`t.sh UNIT TAG` (try.sh on `TAG.txt`, diff in `out.txt`), `getblk.py`, `put.py UNIT FUNC BLOCKS
[guard]` (strip the `#nm` line first), `addrow.py ROWFILE`, `blockscan.py UNITS`, `cands.txt`.
Don't `rm c*.txt` there: it takes `cands.txt` with it.

Done: `func_00306490` (game_300F70) guarded at 52 diff; `func_003161F0` parked (no C).

What worked / avoid:
- `func_00306490`: copy the actor position member by member through a pointer (the game keeps
  `&pos.y`, `&pos.z` in saved registers); a struct copy is 131 diff. Left: 1.0f/2.0f colouring.
- `func_003ACF90`: the game reuses 0x11 from `a0` in case 1/3/9; a local is propagated.
- `func_00302C70`: the clamp spelling doesn't move the first call's `a0`/`a1` order.
- blockscan flags: `cnop` (`jal; nop; nop` in a loop) is difference 33, a 7-instruction loop
  with `nop`s is difference 4: skip those (`func_003066B0`, `func_00374520`, `func_003AD2C0`,
  `func_003026B0`, `func_00313AC0`, `func_003738B0`). `mtc` alone is not a blocker (ours makes
  the same `nop` on a direct use).

Open targets, in order:
1. `func_00306490`: one colouring dump of the two float constants.
2. Untried float functions: `func_00303F90` (136, dot products), `func_00312240` (192),
   `func_003AD980` (128, two `div.s` by 10), `func_003AD6D0` (172).
3. `func_003764C0` last (case 2 inlines a sibling's loop); `func_003130B0` with a dump.
