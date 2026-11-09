# game58 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game58" and the hard-functions rows of `func_00393370`,
`func_003A9A30`, `func_003AB020` and `func_003CC4C0`.

Done (all guarded, none exact): `func_00393370`, `func_00393540` (game_38C400, new `UnkCellRule`
table type for `D_00423CA0`), `func_003A9A30`, `func_003AB020` (game_3A63C0, which now includes
board.h: `D_005033A0` is `UnkBoardView *`, the bit-15 opcode uses `->flags`, `func_0035E500`/
`func_0035EFE0` take `UnkBoardView *`), `func_003CC4C0` (game_3BC880, new `UnkReachCell`,
prototypes of `func_0014F460`, `func_0014F610`, `func_003D2490`).

What blocks them: `00393370`/`00393540` are known difference 3 (base + byte offset).
`003AB020` and `003CC4C0`: the game does not hoist a loop-invariant expression that 2.3 hoists
(a `u8` bound's mask; an `s8` cell index) - same as `func_003C1980`'s row. Worth a compiler
look: if the hoisting rule is found, several rows move. `003A9A30` is register-only in the head
(56 diffs), the closest of the five.

Open, in order:
1. `func_003A9A30`: head coloring (see its row: operand pointer order, a dump).
2. The rest of the cvt.w.s list: `func_002AA9C0` (game_2A7270: stick to 0..255 bytes at 0x134/0x136
   of a 0x158-byte `UnkTimedObj`, index from a virtual at slot 0x78 of `a1`; `a0` passes through to
   `func_002A7560`; needs the struct's pad split and the class), `func_003320F0`, `func_003A9E90`,
   `func_002B3F50`, `func_0033CD70`, `func_003C0DB0`; `func_003BE380` (game_3BC880) keeps a `u16`
   list offset in `fp` (base + offset, difference 3) and spills `i`: probably parked; `func_003B9880`.
3. Fused multiply: `func_002B0BF0`, `func_003D7470`, `func_00303F90`, `func_00312240`.
4. `func_002C0080` (see game57's hand-off).

Scripts (`build/game58/`): `put.py UNIT BLOCKS` (guarded insert), `vary.py` (one text swap of a
blocks file), the blocks files `b3370.txt`, `b9A30.txt`, `bB020.txt`, `bC4C0v.txt`.
