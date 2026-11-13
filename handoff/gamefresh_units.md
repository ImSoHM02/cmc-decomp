# gamefresh units hand-off (gamefresh25, 2026-11-13)

Units touched: game_2D9980, game_31DE60, game_3239B0 (`func_002B4E30` prototypes), game_37E970.
Read `docs/matching-log.md` "## gamefresh25" and the rows `func_002B0BF0`, `func_0031FF90`,
`func_002DA8E0`, `func_00303F90`, `func_002B0DA0`.
Scripts in `build/gamefresh25/` (copy them, fix the lane name): `t.sh game/UNIT TAG` (try.sh on
`TAG.txt`), `getblk.py UNIT FUNC OUT`, `moverow.py FUNC TEXT` (row to hard-functions-done; its
TEXT must not end in a status cell, the script adds ` |`), `note.py FUNC TEXT` (appends to a
row's next-step cell), `bare.py`, `apply2.py`, `addrow.py`, `replrow.py`.

Done (gamefresh25): `func_003823D0` exact and bare. Every unit now declares `func_002B4E30` with
u32 value/base/target (game_3239B0 keeps `s32 count, u32 mode`; `u16 count` breaks its exact caller).

What worked: a scheduling tie between two ready nodes goes by creation order (`--sched` dump).
A block-local `f32 time = 2.0f;` passed to the call made the constant's node first (ruling asked).
Try the same on other "argument built in the wrong order" rows when the inputs are constants.
Avoid: game_31DE60 setters' set/light swap by declaration order, no set local, light before set.

Open targets, in order:
1. `func_002B0BF0` (game_2AFC10, 30): the two `andi 0xFFFF` of mode; game re-masks at the test
   and at the call (like `steps` at the call). Untried: a CSE dump (`mwdump_read --stage`).
2. game_31DE60 setters `func_00320530` (7), `func_0031FF90` (11), `func_003200A0` (12):
   colouring only (set `s0`, light `s1` in the game); one `--sim --target` dump.
3. `func_003AD6D0` (game_3AC190, nested search loop), `func_00312240` (game_312140, fused
   multiply-adds and four sqrtf, an inlined normalise): untried.
4. `func_00303F90` (131, stack copies propagated), then fresh `cands.txt` units.
Skip `func_00339770`, `func_0033B9D0`, `func_002DD020`, `func_0033F5D0`, `func_00331060`,
`func_002B0DA0` (likely known difference 33).
