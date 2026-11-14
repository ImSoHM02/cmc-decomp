# gamebig4 hand-off (2026-11-14)

Chain: untried 256-600-instruction game functions that `nopscan.py` finds clean of difference 33.
Read `docs/matching-log.md` "## gamebig4". Scripts in `build/gamebig4/` (gamemid1's set, `R` set):
`t.sh game/UNIT TAG`, `guard.py UNIT TAG FUNC ANCHOR [bare]`, `row.py`, `nopscan.py`, `docs_gb4.py`.

Done: game_2E7D50 `func_002E85E0` exact (bare). Guarded with rows: `func_002E9A90` (1 word,
known difference 24 plus the prologue manager copy shared with func_002EEFF0/func_002EEC30) and
game_2E2C60 `func_002E4680` (known difference 22 `mult1`, case 4 colouring).

What worked: a `break` out of the switch inside an arm for a fall into a later test; declaration
order of locals for s-register colouring; `if (x != 0) {...} else {...}` swapped for the game's
branch-likely sense; one call result in a local where the game stores twice through it; a
block-local copy of a global pointer for three stores with one load; `s32` (not `u16`) for a
`lhu` value passed on (a `u16` local costs an `andi` and a saved register).

Open targets, in order (nopscan-clean, no rows):
1. game_2D2310 `func_002D7D00` (444): four cases of `D_0048FDE0.cards[i]` byte bitfields
   (unk6_5, flag4, level) and info bits10.bit3/bit4, fields11b.kind from `D_00503120->+0x11`,
   `fields155.mode = 3`; needs a `D_0041AB90` view (u16 at 0, bits 4-11 compared with 1) and a type
   for `D_00503120`. Each case writes its stores in a different order: copy them from the asm.
2. game_2D9980 `func_002D9B10` (424; gamebig1's levers in `handoff/gamebig1.md`).
3. game_2E7D50 `func_002F0110` (368): a stack copy of `D_004FEA30[D_0050323B]` through the inline
   member copies (func_002EFEC0, func_002EFEA0, byte loops) and `func_00341C40(list, -1)`; wait for
   actor2's class model (contributing.md ruling actor2) before trying it.

Avoid: difference 22 (`mult1`) and 24 (constant from a case compare) cost tries without a fix.
