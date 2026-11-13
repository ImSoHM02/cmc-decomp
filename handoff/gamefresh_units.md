# gamefresh units hand-off (gamefresh26, 2026-11-13)

Units touched: game_2AFC10 (`func_002B0BF0` bare; unit prototype `func_002B4E30(..., u32 mode, ...)`).
Read `docs/matching-log.md` "## gamefresh26" and the rows `func_0031FF90` (game_31DE60 setters),
`func_002B2CB0`, `func_002B0DA0`, `func_00303F90`.
Scripts in `build/gamefresh26/` (copy them, fix the lane name): `t.sh game/UNIT TAG` (try.sh on
`TAG.txt`), `getblk.py game/UNIT FUNC OUT`, `moverow.py`, `note.py`, `bare.py`, `apply2.py`.
`c2_keep.txt` is the closest `func_002B2CB0` draft (one word missing).

Done (gamefresh26): `func_002B0BF0` exact and bare (420 bytes).

What worked: when the game masks a `u16` local again at a test and at a call and ours merges the
two masks, make the two conversions different: a `u32` parameter in the unit's prototype (or a
`(u32)` cast at the call) converts `u16`-to-`u32` there and `u16`-to-`int` in the test.
Check every caller of the prototype in the unit (the full build does).
Avoid: game_31DE60 setters by declaration order, assignment inside the light expression, an inner
block for the light, an inline set accessor (all 7 diff in `func_00320530`; dump in the row).

Open targets, in order:
1. `func_002B2CB0` (game_2B2C00, assembly): `c2_keep.txt` lacks only the game's in-place
   `andi s3,s3,0xffff` of `u16 steps` before the first call. Find what masks a local in place.
2. game_31DE60 setters (`func_00320530` 7, `func_0031FF90` 11, `func_003200A0` 12): the set must
   be numbered after the light; the set and its optimiser copy coalesce to the lower number.
3. `func_003AD6D0` (game_3AC190, 0x300-byte frame, local object with `func_00341C30`/`func_00341C40`
   constructor and destructor), `func_00312240` (game_312140: not a normalise; it calls three math
   helpers `func_00297F18/30/78`, `func_001DC880`, clamps to [-1, 1]): both untried, both long.
4. `func_00303F90`, then fresh `cands.txt` units.
Skip `func_00339770`, `func_0033B9D0`, `func_002DD020`, `func_0033F5D0`, `func_00331060`,
`func_002DA8E0`, `func_002B0DA0`.
