# gamefresh units hand-off 2 (gamefresh16, 2026-11-13)

Units: game_2D2310, game_300F70, game_312140, game_373860, game_3AC190, game_2E7D50.
Read the rows marked `open (gamefresh16)` (`func_002D89C0`, `func_003ACF90`) and
`open (gamefresh11)` (`func_002EEFF0`, `func_002EEC30`, `func_00302C70`).

Scripts (in `build/gamefresh16/`; fix the lane name in `t.sh`): `t.sh UNIT TAG` (try.sh on
`TAG.txt`, diff in `out.txt`), `put.py UNIT FUNC BLOCKS [guard]`, `getblk.py`, `replblk.py`,
`bare.py`, `cands.txt`. Equivalence: rebuild `build/objdiff/src/game/UNIT.c.o`, then
`tools/equiv_check.py --unit game/UNIT --function NAME`.

Done: `UnkTextBuf_create` is one inline in `include/game/message.h` (both units use it).

What worked:
- game_3AC190 `func_003ACF90`: an `&&` chain of `!=` tests gives the game's compare order
  where `switch` orders the cases the other way; a byte read through a `form` pointer keeps
  the offset in the load (a direct global member folds it into `%lo`, which equiv_check WARNs).
- game_2D2310's stack actor (`u8 buffer[0x268]`, `func_002D77C0`, list `func_00341C30`,
  `func_00341C40(list, -1)` at every exit) is a C++ local with an inline constructor and
  destructor in the original (the game's frame and saved registers); a struct with them
  gets the shape but merges the destructor calls (equiv_check WARN). Needs a ruling.

Avoid: `func_002F2710`, `func_002F4CF0`, `func_002D9240` (jump tables in `data_43DB24`);
`func_003747E0` (known difference 10); `func_003764C0` (game_373860) inlines a sibling's loop
in its case 2 (looks like known difference 13), so leave it for last.

Open targets, in order:
1. `func_003B1110` (252, game_3AC190): untried; `Actor_cardId` is in that unit now only as
   part of the guarded `func_003ACF90` head, move it out if you need it bare.
2. `func_002D8DA0` (game_2D2310): `UnkBattleItem`/`UnkBattleCard` views exist in `battle.h`.
3. game_312140 `func_003130B0`, `func_003161F0`; then `func_00317B10`, `func_00302C70`.
4. `func_002D89C0` and `func_003ACF90` per their rows.
