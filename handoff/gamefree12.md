# gamefree12 hand-off

Exact (bare, game_2FC0B0): `func_002FF750` (340): `u16 id; s32 i; u8 lo;` with late
initialisation, `(id | 0x8000) == D_0049BB80.slots[i]`, the static command `D_004FD950[16]`,
`(void *)` RPC buffers, `break` to one `return volume`. Its params are `u8`/`u16`.
`func_002FF330`'s params are now `(s32, f32, u8 pan, u16 delay)` so its call keeps no masks
(a `u8 delay` adds an `andi`).

Guarded with rows: `func_002FF370` (game_2FC0B0, 2 lines, sched), `func_00335300`
(game_32E630, 123 lines, colour). Row only: `func_002DC660` (game_2D9980; draft out, equiv_check
WARNs on the game's `__muldi3`).

Open targets, in order:
1. `func_002FF370`: one `andi`/`sw` tie after the clamp (row).
2. `func_00335300`: the float zero kept in `$f3` and the s-register numbering (row).
3. `func_002DC660`: find what makes 2.3 call `__muldi3` for the first `* 1000000000` (row).
4. `func_00364420` (game_35A5E0): not written. It copies a local function-pointer initialiser
   from `.data` `D_00417148` (value `func_00362380`) to the stack and calls it with the actor;
   the data split must own that initialiser first. Rest is `func_002CD190`'s refC0 shape with
   `func_00367E90` (sret igRef) as in game_3A63C0.
5. `func_0038BA40` (game_38B320): constructs a local `UnkActorBase` (0x70) and `UnkIntList`
   (0x280) on the stack; needs those classes in the unit. Not written.
6. `func_003886C0` (game_385700): the `mode & 0x7F` switch of `func_00388150` (known
   differences 9/24); skip until those close.

Avoid: `pos` copies through `igVec4f::set` (no reloads); a shared tail after the if/else in
`func_00335300`.

Rows to read: search `gamefree12` in docs/hard-functions.md.
Scripts: build/gamefree12/ (t.sh, place.py, guard.py, row.py, getblk.py, fixloop.py, fix2.py;
R set to the worktree).
