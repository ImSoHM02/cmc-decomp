# gamefresh hand-off (gamefresh7, 2026-11-13)

Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh7" and the hard-functions rows marked `open (gamefresh7)`:
`func_003AA330`, `func_003A8B30`, `func_003A6870` (game_3A63C0), `func_0038AC50` (game_385700).

Scripts (copy from gamefresh7's `build/gamefresh7/`, fix the lane name in `t.sh` and
`blockscan.py`): `t.sh UNIT TAG` (try.sh on `TAG.txt`), `put.py UNIT FUNC BLOCKS [guard]`,
`getblk.py game/UNIT FUNC OUT`, `addrow.py ROWFILE`, `app.py DST SRC`, `movrow.py`,
`unguard.py`, `blockscan.py`, `cands.txt`. equiv_check runs with
`build/tools-shared/venv/Scripts/python.exe`; rebuild `build/objdiff/src/game/UNIT.c.o` first.

What worked (gamefresh7):
- A store after an `if`/`else` that the game duplicates into both arms: write it in each arm.
- `D_0041AB90[..].unk07` folds +7 into `%lo` (equiv_check WARN); a `UnkCardDef *def` local
  gives the game's `lbu 7(base)`.
- `x1 > size->w` gives `slt at`, `size->w < x1` gives `slt v0` (variables too).
- An if/else-if chain where the game compares 0, 1, 0xFF, 0xFE in order (a switch reverses it).
- `s32 who` for a byte operand compared several times (a `u8` adds `andi`).

Avoid:
- The mode-switch family of `func_00388150` (`func_003882E0`, `func_003884D0`, `func_003886C0`):
  known differences 9 and 24.
- More declaration-order tries on the colouring rows (`func_0037CAA0`, `func_00389E30`,
  `func_003A9030`, `func_003AA330`): five lanes found nothing.

Open targets, in order:
1. `func_003A6870` and `func_0038AC50`: first check whether their extra `nop`s (loop top; after the
   mask `sd`) are a known difference; if so cite it in the rows and move on.
2. `func_003A8B30` (5 diff): the rows' next step (an attr test through a byte view `& 0xF`).
3. `func_00387B50`: the untried 2-D `items[5][10]` view.
4. The rest of `cands.txt` in game_378090, game_38C400 after `blockscan.py`: untried are
   `func_0037BC20`, `func_00378830`, `func_0037B5F0` (game_378090), `func_0039B770`,
   `func_00395040`, `func_0039B4A0`, `func_003916E0`, `func_00396470`, `func_0039A4C0`
   (game_38C400; check each for a row first), then game_385700's `func_00385730`,
   `func_00386D40`, `func_003875F0`, and game_3A63C0's `func_003ABCB0`.
