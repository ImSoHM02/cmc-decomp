# game45 hand-off (camera cell height, card-kind jump; chain game43)

Base: main 87cf1b9. Read first: `docs/matching-log.md` `## game45`; `docs/hard-functions.md`
row `func_002C24B0` (game_2BFB00); `docs/matching-notes.md` section 4 (2.3 register rule).

## Done
- `game_2BFB00`: `UnkBoard.cells` at 0x30 (local `UnkCamCell` view; `board.h` clashes with
  `UnkBoardView *D_005033A0`), `func_002C26B0`/`2630`/`25C0` take `igVec4f *`.
  `func_002C25C0` NonMatching, 1 diff (`addu` operand order).
- `game_3A63C0`: `func_003A7EF0` NonMatching, 3 diff, all known difference 1 (`slti` on the
  `u8` level). No gate WARN. `UnkCardDef` view of `D_0041AB90` added in the unit's head.

## What worked
- The tier mapping needs its own `u16 card` with `else card = id;` (11 -> 3 diff).
- igVec4f's copy constructor gives the game's interleaved `lwc1`/`swc1` copy; a plain struct
  copy (UnkCamVec) batches the loads.

## Open targets, in order
1. `func_002C25C0`: dump (`dd.sh`) the pointer form against the by-value-return form (which
   gets the `addu` order right but passes `&ret`): what numbering puts `cells` first.
2. `func_002C24B0` (stays asm): copy needs the lowest slot while stored after `pos.x`; try a
   block scope for the copy.
3. `func_003AA1D0` (game_3A63C0): same tier mapping as 003A7EF0, then the record halfword's
   bits 4-11 (`lhu`, dsll32 20/dsrl32 24) == 5; needs a second field layout of `D_0041AB90`
   in the same unit (game_2D9980's `UnkCardRow.unk0_4` is that view). Known difference 1
   applies to its level compares.
4. `func_003B79E0` (game_3B1960): actor loop (`func_0032E310`/`func_0032E090`), byte 7 of
   the card record +-1 by op[0]; has `slti` on u8 values (known difference 1).
5. Rest of `bareidx.py` (game43): `func_002D24B0`, `func_002C73D0`, `func_003A9CC0`.

## Scripts (build/game45/, untracked)
- `t3.sh UNIT FUNC BLOCK...` (one score line per block), `putnm.py UNIT BLOCKS` (blocks in
  as NON_MATCHING), `row.py`, `docs45.py`; blocks `a1`-`a6`, `b1`, `c1`, `d1`-`d3`.
