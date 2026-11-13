# gamefresh units hand-off (gamefresh24, 2026-11-13)

Units: game_2AFC10, game_37E970, game_317E20, game_300F70 (`cands.txt`, 100-256 instructions).
Read `docs/matching-log.md` "## gamefresh24" and the rows `func_002B0BF0`, `func_003823D0`,
`func_002B0DA0`, `func_00303F90`, `func_002B1080`, `func_0033FC60`.
Scripts in `build/gamefresh24/` (copy them, fix the lane name): `t.sh game/UNIT TAG` (try.sh on
`TAG.txt`), `getblk.py UNIT FUNC OUT` (a guarded body as a block), `bare.py`, `apply2.py`,
`addrow.py ROWFILE`, `moverow.py FUNC TEXT` (row to hard-functions-done), `replrow.py FUNC FILE`.

Done (gamefresh24): `func_002B0AE0`, `func_002B0600` (game_2AFC10), `func_0031D0B0`
(game_317E20), all exact and bare.

What worked: `func_002B4E30`'s value, base and target parameters as `u32` with `(u32)` casts at
the call (game_2B2C00 and game_300F70 already had it). With `void *` 2.3 sets `a1 = 0` before
`a2 = a0`. Any other guarded caller with a `void *` prototype: try this first.
Avoid: func_002B0BF0's mode with `s32` + two `(u16)mode` (30, CSE'd), `u16` locals (33).
func_00303F90: member-wise copies and copy constructors are propagated away (131).

Open targets, in order:
1. `func_003823D0` (game_37E970, 5 diff): the `2.0f` arm builds `a3` before `$f12`/`a0`;
   a `--sched` dump of that arm.
2. `func_002B0BF0` (30): what keeps the two `andi 0xFFFF` of mode apart (CSE dump).
3. `func_00303F90` (game_300F70): what keeps the two vector copies on the stack.
4. `func_003AD6D0` (game_3AC190, nested search loop), `func_00312240` (game_312140, four sqrtf):
   untried.
5. `func_002B0DA0`: check its loops against known difference 33 before any work.
6. `func_0033FC60` (one colouring dump), `func_002B1080` (colouring only).
Skip `func_00339770` (known 22), `func_0033B9D0`, `func_002DD020` (known 3), `func_0033F5D0`,
`func_00331060` (home slot; the u32 prototype fixes only its argument order).
