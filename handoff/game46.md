# game46 hand-off (game register near misses and bare handlers; chain game43)

Base: main 6b797d0. Read first: `docs/matching-log.md` `## game46`; `docs/hard-functions.md`
rows `func_00389CB0` (game_385700), `func_002C24B0` (game_2BFB00, also covers 25C0),
`func_002D24B0` (game_2D2310, after `func_002D2630`).

## Done
- `func_002D24B0` NonMatching (46 diff): exact up to the angle test; only the two wrap loops
  differ (game jumps into the `while` test; the loop-form difference of `func_002D2630`).
- No function made exact. Gates: 4/4, 0 WARN/HIT, 0 worse.

## What we learned
- 389CB0 dump (`build/game46/c_c0.txt`): `op` is the highest user variable and gets `$s0`,
  but its first definition is the `code` load itself, so the load goes to `$s0` directly.
  The game loads `code` into a temporary. A `code` local (12), split statement order (7),
  no side/target locals (92, target re-read after the call): all worse.
- 25C0's `addu` order: the same cell-index expression is cells-first (right) in game_35A5E0
  `func_003651C0` and reversed in game_2D2310 `func_002D4DB0` (the game is cells-first in
  both). `void *` prototypes in 2D2310 did not change it. Compare the two call sites'
  trees: 35A5E0 uses plain `UnkVec4` locals with a struct assignment, the others igVec4f.

## Open targets, in order
1. `func_002C25C0` / `func_002D4DB0`: find what makes 35A5E0 cells-first (try igVec4f
   locals swapped for a plain struct in a 2D2310 try block; it only needs the addu checked).
2. `func_00389CB0`: a first definition of `op` that is not a plain load.
3. `func_002C73D0` (game_2C3500, 112 words): written out in `docs/game-engine.md` 3.1
   ("Turning an actor" bullet). It needs a ruling on the type of `UnkStageEntry.follow`:
   `func_002AF0F0`/`2AF070`/`2AF190` take `(UnkStageEntry *, pair)`, while the field is
   declared `s32 (*)(UnkPose *, UnkStageEntry *)`. Watch for the loop padding `nop`
   after `bgez` (known difference 4).
4. Skip: `func_003A9260`, `func_003B79E0` (known difference 1).

## Scripts (build/game46/, untracked)
- `mk.sh OUT DECLS` (389CB0 blocks), `wrap.sh NAME BODY OUT`, `dd.sh`/`sub.py`/`fdiff.py`
  (reread4's dump, lane paths), `putnm.py`, `bareidx.py`, `docs46.py`, `eng46.py`.
