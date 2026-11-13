# gamefresh units hand-off (gamefresh23, 2026-11-13)

Units: game_2AFC10, game_2D2310, game_37E970, game_300F70, game_312140, game_3AC190, game_33D360
(`cands.txt`, 100-256 instructions). Read `docs/matching-log.md` "## gamefresh23" and the rows
`func_002B0BF0`, `func_002B0AE0`, `func_002B1080`, `func_003823D0`, `func_0033FC60`.
Scripts in `build/gamefresh23/` (copy them, fix the lane name): `t.sh game/UNIT TAG` (try.sh on
`TAG.txt`), `bare.py UNIT TAG FUNC`, `apply2.py UNIT TAG FUNC` (guarded; the block needs a
`//== @head` line first, even an empty one), `addrow.py ROWFILE`, `getblk.py`, `cmprep.py A B`.

Done (gamefresh23): `func_002D9240` exact and bare (`jtbl_00441090` sized 0x34);
`func_002B0BF0` guarded at 33 diff with a row.

What worked: `D_004869B0->entryAt(i)` (stage.h) where the game keeps `stage + 0x6E00` in a
register for two entry loads; a module-local inline copy of a same-unit function the game
inlined (func_002B0730 in func_002B0BF0: the dead `beqz` after `bnez`).
Avoid: `u16` locals or `u16`-parameter inlines for func_002B0BF0's mode (all 33, ours CSEs
the mask). Three calls of `func_002B4E30` (func_002B0AE0, func_002B0BF0, func_003823D0) share
one open problem: the game sets `a1 = 0` after `a2`/`a3`; one fix may serve all three.

Open targets, in order:
1. The `func_002B4E30` argument order (rows above): a `--sched` dump of one call.
2. `func_002B0BF0`: what keeps the game's two `andi 0xFFFF` of mode apart.
3. `func_00303F90` (game_300F70; igVec4f copies through `&v.y`/`&v.z` pointers, as alch366),
   `func_003AD6D0` (game_3AC190, nested search loop), `func_00312240` (game_312140, four sqrtf).
4. `func_0033FC60` (one colouring dump of case 0xFE's first compare), `func_002B1080` (colouring).
Skip `func_00339770` (known 22), `func_0033B9D0`, `func_002DD020` (known 3), `func_0033F5D0`.
