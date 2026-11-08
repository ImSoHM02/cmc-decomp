# game28 hand-off (game units game_2A7270..game_31DE60, compiler 2.3-991202-ra_sd-k25-ge-hl)

Start from `tools/struct_diag.py --out build/LANE/diag` and filter `index.tsv` to `^game/game_(2|30|31)`.
Quick per-function diff: `build/game28/fdiff.py UNIT FUNC -v` (UNIT like `2F5850`; builds the objdiff object).

## Done here
- `func_002C3390`: union word for a by-value colour (a class by value grows the frame by 16).
- `func_002F67F0`: operand bytes in locals, `b` then `a`.
- cpatch2's 14 gains in these units: rows moved to `hard-functions-done.md`.

## Open candidates, best first (all register or order puzzles now)
1. `func_002E0A80` 99.8: compare `$v0` vs the game's `bnez $at`; tried `<=`, `>=`, swapped bodies (4 words). Next: dump.
2. `func_002D1B50`, `func_002D1530` 99.4-99.8: operand byte in `v1` vs `a0` (row: regs1 dump).
3. `func_0031C5A0` 99.7, `func_002DCDD0` 99.7, `func_002E61A0` 99.5, `func_002E1C80` 99.3: register only, rows not read by game28.
4. `func_0030F5A0`/`func_0030F600` 99.5: only `addu start, win` order; tried four address spellings.
5. `func_002F6B20`: the second call's `a0`/`a1` load order; tried three spellings.
6. `func_002AF410`, `func_002E7950`, `func_003168A0` 98-99.6: memory/load order (schedule=2), not tried.
7. `func_002CD190` 99.5 (delay slot), `func_002CE980` 99.2 (73 vs 72 words; `on` masks).
8. Schedule-only list in the diag: `func_00318E30` 99.1, `func_002AE720` 97.6, `func_002DAB00` 97.3.

## Avoid
- Changing `func_0032D660`'s prototype in game_2CB350 alone does not help `func_002CE980`.
- A top-of-function `u8 id = *op` in `func_002F6B20` takes an `$s` register.

Rows to read: `hard-functions.md` for the functions above (grep the name).
