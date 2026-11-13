# gamefresh units hand-off (gamefresh27, 2026-11-13)

Units touched: game_2B2C00 (`func_002B2CB0` bare), game_312140 (`func_00312240` guarded).
Read `docs/matching-log.md` "## gamefresh27" and the rows `func_00312240`, `func_003AD6D0`,
`func_002B3540`, `func_0031FF90` (game_31DE60 setters).
Scripts in `build/gamefresh27/` (copy them, fix the lane name): `t.sh game/UNIT TAG` (try.sh on
`TAG.txt`), `getblk.py`, `addrow.py ROWFILE`, `moverow.py`, `note.py`, `bare.py`; write docs with
`encoding='utf-8'` on both open calls (a cp1252 write mangles game-engine.md's dashes).

Done (gamefresh27): `func_002B2CB0` exact and bare (224 bytes).

What worked: an in-place re-mask of a `u16` value before a call is a block-local narrowing copy
(`u16 count = steps;` with `s32 steps = (u16)(...)`) whose register coalesces with the source.
For igVec4f code: `igVec4f t(D); *out = t;` loads all four then stores; `igVec4f a(*v); a.w = 0;`
with `a.dot(a)` keeps the `0 +` add.
Avoid: the copy lever on `func_002B3540` (masks once into `s1`); the setters' set as an else-block
local (reloads the global).

Open targets, in order:
1. `func_00312240` (game_312140, guarded, 1 word short): find why the game reloads `flat[0]`
   between `d = axis . flat` and `flat[0] *= d` (`--sched` dump, or an inline taking a reference).
2. `func_003AD6D0` (game_3AC190): first make the unit's `func_0038D180` prototype three
   parameters and check `func_003ADD90` stays exact; then write it from `func_003ADD90`'s pattern.
3. game_31DE60 setters (`func_00320530` 7 diff): colouring only, low priority.
4. Fresh `cands.txt` units (gamefresh1's list), smallest first.
Skip `func_00339770`, `func_0033B9D0`, `func_002DD020`, `func_0033F5D0`, `func_00331060`,
`func_002DA8E0`, `func_002B0DA0`, `func_00303F90`.
