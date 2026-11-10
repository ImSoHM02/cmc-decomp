# ind1 hand-off (rename6 update)

Branch head: see `git log`; rename6 base `7feadc45`.

## What works
- Unsigned index at the use stops 2.3's strength reduction in call loops (`UnkStage::entryAt(u32)`,
  `&stage->clips[(u32)i]` in `UnkStage::~UnkStage()`, exact). Declaration order then fixes the pair.

## What does not work (skip these)
- Byte-offset loops (game `addu base, off`), the actor-code handlers, and `func_002ADF00`,
  `func_002CE3F0`, `func_00322340`, `func_00393370` (see ind1 in `docs/matching-log.md`).
- `new UnkStage` in `func_002AB7A0`: our compiler keeps the `new` result in `$s0`, the game
  stores the constructor's return. Written as an explicit call of `__ct__8UnkStageFv` (ruling open).

## Open, in order
1. Score the guarded `UnkStage::UnkStage()` (game_2AB7A0) with `tools/lane/try.sh` (`#nm` block);
   the row expects `this` in a stack slot and an 8-way unrolled clear.
2. The destructor's clip loop without the `(u32)` was not tried in rename6 (it is exact with it).
3. `func_002ADD50`, `func_002ADE70`, `func_002C4510`: only the difference-33 `nop`.
4. `func_002AC3B0`: clip loops start with 2.3's `sll v0, zero, 2` chain.
5. kdsurvey1's sr2 list: `func_002D42D0`, `func_002D64C0`, `func_002DC920`, `func_0035E1D0`,
   `func_0035F770`, `func_002AEBA0`, `func_002AF500`, and game_32E630, game_317E20, game_337FF0.

## Rows
`docs/hard-functions.md`: the game_2AB7A0 rows; `docs/matching-log.md` "## ind1", "## rename6".
