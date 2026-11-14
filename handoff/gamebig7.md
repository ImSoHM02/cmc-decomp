# gamebig7 hand-off (2026-11-14)

Chain: the game's untried 256-600-instruction functions that `nopscan.py` finds clean of
difference 33. Read `docs/matching-log.md` "## gamebig7" and the `func_00390F30` row in
`docs/hard-functions.md`. Scripts in `build/gamebig7/` (gamemid1's set, `R` set): `t.sh game/UNIT
TAG`, `guard.py UNIT TAG FUNC ANCHOR [bare]` (also places the `@head` before ANCHOR), `row.py`,
`nopscan.py`, plus `eng_add.py` (one-off doc append, done).

Done: game_37E970 `func_00382FD0` exact, bare (1128 bytes). game_38C400 `func_00390F30` guarded
at 270 diff (block `build/gamebig7/a6.txt`; `a7.txt` adds a `u16` union view of 0x140/0x142).

What worked on `func_00382FD0`: split-name externs for the reads with the `D_0048FDE0.players`
fields for call arguments, `s32` for the script byte, a block-local `s32` or `s16` sum where the
game loads the gain with `lh`, the compare written `global > bound` to put the bound in v0.
Avoid on `func_00390F30`: `u16 v` (the load narrows to `lhu`), `x = x - v` (no change).

Open targets, in order:
1. game_37E970 `func_003835B0` (312) and `func_00384FC0` (396): nopscan clean, not read. This
   unit is in `config/stable_units.txt`: run the full build after each bare body (it took
   about 3.5 minutes here). `func_003835B0` is a sibling of `func_00382FD0` and `func_003823D0`
   (display value `D_00504148`, the `D_004906A8` points, actor `D_0050323B`, the same panel
   close and `func_002B4E30`/`func_002B6100` counting): start from `func_00382FD0`'s body.
2. `func_00390F30` (row): a module-local inline helper per clamp so each store converts the
   amount itself, with the `u16` view of 0x140/0x142.
3. `func_00359380` (game_353BD0, row) and handoff/gamebig2.md items 2-6.
