# gamefresh hand-off (gamefresh10, 2026-11-13)

Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh10" and the rows of `func_00385730` (game_385700)
and `func_0039B4A0` (game_38C400).

Scripts (copy from gamefresh7's or gamefresh10's `build/<lane>/`, fix the lane name in `t.sh`
and `blockscan.py`): `t.sh UNIT TAG` (try.sh on `TAG.txt`), `put.py UNIT FUNC BLOCKS [guard]`,
`addrow.py ROWFILE`, `app.py DST SRC`, `ins.py FILE LINE SRC`, `blockscan.py`, `cands.txt`.

What worked (gamefresh10, `func_0039B770` exact):
- Saved-register order: the loop counter declared before `u8 player` takes `s0`; a card id the
  game masks once at entry is an `s32 id = (u16)card;` local, not a `u16` parameter.
- A loop the game runs with both an index and its byte offset: a second index `j = id * 5`
  stepped next to `i` (`parts[j]`), not `parts[id * 5 + i]`.
- `andi v0, s0, 0xFF` at the return: `s32` return type with `return (u8)i;` (a `u8` return type
  gives a plain move). Asked for a ruling.
- A get-or-create global as a call argument whose load comes first: a module-local inline
  (`scriptBuffer()`), since call arguments are evaluated first. Asked for a ruling.

Avoid:
- `func_00385730`'s case 2: arg declared first or at function scope, a `file` local, a code
  pointer inline and a `const s32 &` parameter were all the same or worse.
- The mode-switch family of `func_00388150` (known differences 9 and 24) and more
  declaration-order tries on the colouring rows (`func_0037CAA0`, `func_00389E30`, `func_003A9030`,
  `func_003AA330`).

Open targets, in order:
1. `func_0039B4A0` (120 diff; 32 with an `s32 value`, which breaks its caller): see its row.
2. Untried in cands.txt: `func_00395040`, `func_003916E0`, `func_00396470`, `func_0039A4C0`
   (game_38C400), `func_0037BC20`, `func_00378830`, `func_0037B5F0` (game_378090),
   `func_00386D40`, `func_003875F0` (game_385700), `func_003ABCB0` (game_3A63C0).
3. `func_003A6870` and `func_0038AC50`: whether their extra `nop`s are a known difference
   (4 or 33); `func_003A8B30` (5 diff): an attr test through a byte view `& 0xF`.
