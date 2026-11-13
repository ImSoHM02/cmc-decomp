# gamefresh units hand-off (gamefresh9, 2026-11-13)

Units: game_37E970, game_39B9F0, game_33D360, game_2AFC10, game_2D9980, game_3239B0, game_337FF0,
game_34A070 (`cands.txt`, 100-256 instructions). Read `docs/matching-log.md` "## gamefresh9" and
"## gamefresh6", and the rows marked `open (gamefresh6)` (`func_0037F900`, `func_003845A0`).
Scripts (copy from `build/gamefresh9/`, fix the lane name in each): `t.sh UNIT TAG` (try.sh on
`TAG.txt`), `put.py UNIT FUNC BLOCKS [guard]`, `addrow.py`, `blockscan.py`, `midnop.py`, `cands.txt`.

What worked (gamefresh9, two exact in game_39B9F0; `func_0039D580` uses a two-argument
`func_00306350` that is really one-argument: see the `func_0039BBB0` row):
- A reload after a store to a neighbouring global means one object: a unit-local view
  (`UnkFlags21` at `D_00505221`) made `func_0039FAE0` exact. A shared header view from `D_00505220`
  (game_34A070, game_353BD0, game_378090, game_39B9F0) is still to do.
- `+= (step & 0xFF)` where the game masks an `s32` before adding to a byte (`(u8)` is dropped).
- `u8 changed` for `daddiu 1` (notes: unsigned narrow locals).
- Compare spelling sets both load order and `v0`/`$at`: `a > b` and `b < a` differ.
- Unit-local declarations go in the `extern "C"` block near line 150 (`@head` precedes typedefs).

Avoid for now:
- `func_00383C10`, `func_00381500`, `func_003813A0`: the `memcpy` argument load order (as `func_003845A0`).
- `func_0039D3D0`: the body-end `nop` before the loop increment (as `func_0037F900`).
- `func_003A3430`: byte locals on the stack, long.

Open targets, in order (also the `func_0039BBB0` row: its body is in `build/gamefresh9/c1.txt`):
1. game_37E970: `func_003823D0`, `func_0037FAB0`; then `func_003845A0`'s defuse WARN (its `memcpy`
   arguments must be the game's) and one dump of the call block's schedule.
2. game_33D360: `func_0033D360` (smart-pointer releases written out, refit3), `func_0033F8A0`,
   `func_00340760`, `func_00340A10`, `func_0033E320`.
3. game_34A070: starting with `func_0034DD40` (no mid-body `nop`s in any of its eight).
