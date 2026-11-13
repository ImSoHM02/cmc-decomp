# gamefresh units hand-off (gamefresh28, 2026-11-14)

Units touched: game_3AC190 (`func_003AD6D0` bare), game_312140 (`func_00312240` guarded),
game_2B7750 (`func_002B7FB0` guarded), game_2A7270 (`func_002A73B0` guarded).
Read `docs/matching-log.md` "## gamefresh28" and the rows `func_00312240`, `func_002B7FB0`,
`func_002A73B0`.
Scripts in `build/gamefresh28/` (copy, fix the lane name and `R`): `t.sh game/UNIT TAG`,
`getblk.py`, `putblk.py UNIT NAME FILE` (replace a guarded body), `place.py` (bare, no @head),
`guard.py UNIT TAG FUNC` (new guarded body with its @head), `pick.py` (untried cands, smallest
first, units no gamefresh lane named), `addrow.py`, `replrow.py`, `moverow.py`.

Done (gamefresh28): `func_003AD6D0` exact (684 bytes); `func_0038D180` takes three arguments.

What worked: where the game masks a byte again at a compare on both sides, s32 locals with `(u8)`
casts at the compare; `(u8)(u32)(f)` gives the `andi` after `fptoui` that `(u8)(f)` drops (ruling
asked). A second reload of a vector element came from a shared inline `dot3(const igVec4f &, ...)`.
`__int128` pointers give `lq`/`sq` copies (a `u32[4]` struct copies through FP registers).
Avoid: u8-parameter inlines for a re-mask (no mask); named float locals for constant colouring in
`func_002A73B0` (propagated, no change).

Open targets, in order:
1. `func_002B7FB0`: decide if the search loop's join `nop` is known difference 33; else the
   row's next step (`to` as its own local, `&slot->size` kept).
2. `func_00312240`, `func_002A73B0`: colouring only (a dump, or leave them).
3. Fresh candidates from `pick.py`: `func_003B4570`, `func_003B2EC0` (game_3B1960),
   `func_003D7980` (game_3D6B00), `func_0033BE70` (game_337FF0), `func_003BA8C0` (game_3B8680).
Skip `func_00339770`, `func_0033B9D0`, `func_002DD020`, `func_0033F5D0`, `func_00331060`,
`func_002DA8E0`, `func_002B0DA0`, `func_00303F90`, `func_002B3540`.
