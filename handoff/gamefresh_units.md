# gamefresh units hand-off (gamefresh13, 2026-11-13)

Units: game_37E970, game_39B9F0, game_33D360, game_2AFC10, game_2D9980, game_3239B0, game_337FF0,
game_34A070 (`cands.txt`, 100-256 instructions). Read `docs/matching-log.md` "## gamefresh13" and
"## gamefresh9", and the rows `func_0037FAB0`, `func_0037F900`, `func_003845A0`.
Scripts (copy from `build/gamefresh13/`, fix the lane name in each): `t.sh UNIT TAG` (try.sh on
`TAG.txt`, then read `build/try/UNIT.chk`), `apply2.py UNIT TAG FUNC` (puts a block in guarded with
its @head), `regard.py UNIT TAG FUNC` (replaces a guarded body), `cands.txt`.

What worked (gamefresh13):
- `func_0039D580` and `func_0039BBB0` exact with the real one-parameter `func_00306350`: declaring
  `s32 step = 1;` before `obj` and `side` gave the game's `a0`/`a1` colouring. Declaration order
  moved colouring again in `func_0037FAB0` (`i`, `side`, `min`, `actor`).
- A stack actor (`func_002D77C0` + `func_00341C30` on +0x210, info at +0x240): a unit-local POD
  view (`UnkActorTemp` in game_37E970) gives the game's `sp`-relative stores; `u8 buffer[]` with
  casts keeps a base register, and a real `UnkActor` local calls `func_001D9A20` for its vectors.
- Battle-state globals such as `D_004906B4` and `D_0048FF29` written as `D_0048FDE0` fields make
  the game's reloads after stores (the full build stays byte-identical).

Avoid for now:
- The body-end `nop` before a loop increment (`func_0037FAB0`, `func_0037F900`, `func_0039D3D0`):
  find its cause once before more tries on any of them.
- `func_00383C10`, `func_00381500`, `func_003813A0`: the `memcpy` argument load order.

Open targets, in order:
1. game_37E970 `func_003823D0` (228): needs declarations for `D_00486820` (pad state, +0x102),
   `D_0050323B`, `D_00504138`, and `UnkPlayer.unk06` split out of `pad06` (players' 0x8CE).
2. game_33D360: `func_0033D360` (smart-pointer releases written out, refit3), `func_0033F8A0`,
   `func_00340760`, `func_00340A10`, `func_0033E320`.
3. game_34A070: starting with `func_0034DD40`.
