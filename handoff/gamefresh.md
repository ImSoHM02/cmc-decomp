# gamefresh hand-off (gamefresh3, 2026-11-12)

Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh3" and the hard-functions rows for `func_0039F910`,
`func_003A9CC0` and `func_0037B9E0` (all `open (gamefresh3)`).

Scripts (copy from gamefresh3's `build/gamefresh3/`): `cands.py`, `put.py UNIT FUNC BLOCKS [guard]`,
`addrow.py ROWFILE`, `replblk.py`, `shift.py` (as gamefresh2); new: `blockscan.py [UNIT...]` flags
cands.txt functions with `lnop` (a `nop` after a backward branch slot: difference 33), `cnop`,
`mtc` (over-broad: the plain `mtc1; nop; cvt.s.w` hazard counts too), `divs`, `jalr`.

What worked:
- Step opcodes in game_378090: `switch (D_0048FD40.step)` with `default:` and `case 3:` together,
  `return 0x80;` after the switch; `u8 *op` declared before the cursor local for the load order;
  `if (index > 0) index--; else index = 4;` gives the game's `blezl`.
- `Actor_cardRecordId(actor)` (include/game/actor.h) inlines into game_3A63C0 as the game's tier
  chain; a ternary around it stops the inlining.
- New fields: `UnkPlayer.unk18` is an `f32` timer, `unk15` a count (battle.h); game_3A63C0's
  `UnkCardDef` first halfword is `attr:4`, `value:8`, `kind:3`.
- A function with no `extern "C"` prototype in the unit scores "not found (base)": add one in @head.

Avoid / check:
- 24 (`on = 1` / tier 1 from a compare register): `func_003882E0`, `func_003884D0`, `func_003A8B30`.
- 33 (`nop` after a loop branch): `func_0039BF80`; `func_0037F900` has a `nop` before a loop's
  increment (33-like).
- `func_0039F910`: dslot2 (no fall-through slot fills anywhere); five structures gave one code.

Open targets, in order:
1. `func_0037B9E0`: one `movz` (the right-move wrap); then its siblings in game_378090
   (`func_0037CDC0` 140, `func_0037B2B0`, `func_0037CAA0`).
2. `func_003A9CC0`: the second `andi 0xFF` at the join.
3. game_3A63C0 `func_003A9030`, `func_003AA330` (136); game_385700 `func_00387B50`,
   `func_00389E30` (132); game_38C400 `func_00393150` (136).
4. game_3BC880 has no m2c drafts (`build/tools-shared/m2c/game/game_3BC880` missing).
