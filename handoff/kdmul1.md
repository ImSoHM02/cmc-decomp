# kdmul1 hand-off (2026-12-07)

Read `docs/compiler-study-kdmul1.md`.

Done (study only, nothing adopted):
- The `a * b / 205` order is the scheduler's multiply latency: 2.3's default latency table gives the three-operand `mult` 1;
  2.3.3 and later use the unit occupancy routine (multiplies 4, divides 37) and also give `addiu`/`addu`/`slti` 2.
- Study build `lat4` (default call at `0x4a3f61` pointed at `0x4a3f70`, 4 bytes): the game's order in every probe,
  `colornode_get_color` identical, `image_rect_is_empty` left with colouring; over all game and runtime base objects
  0 of 2,188 identical functions moved, 11 newly identical, 37 closer, 9 further. 2.3.3's ALU cases as well: 62 of 193 lost.

Open:
- A scoring lane: adopt `lat4` as a patch (full build, `try.sh` on the 11, gates, 100+ runs over image bases, profile copy),
  refit the 9 that move further, declsweep `image_rect_is_empty`.

Scripts (`build/kdmul1/`, gitignored): `pr.sh`, `summ.py` (probes), `xd.py`, `refs.py`, `calls.py`, `sig.py`, `lat.py`,
`cmpmod.py` (x86 reading), `optab.py`, `trace.py` (GDB), `mkcc.py` (study builds), `allbase.py`, `fcmp.py`, `fdist.py`,
`fshow.py`, `cmpf.py` (scoring), `shape.py` (count). Probes `p1.c`, `p2.c`.
