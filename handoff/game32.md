# Hand-off: game32

All game units (`src/game/`) on cpatch4 (`2.3-991202-ra_sd-k25-ge-hl-df-pl`).
Tools in `build/game32/`: `fdiff.py UNIT FUNC -v` (UNIT is the address part, e.g. `2DF9B0`;
scores a `NON_MATCHING` body in place), `cmprep.py START.json NOW.json` (97%+ game list),
`nmops.py` (guarded bodies with byte-assembled operands), `rows.py` (this lane's row edits; rewrite
it for yours). The worktree guard refuses heredocs and `&&` chains with git: use the Edit tool and
one plain command per call.

## Worked (game32)
- Register swap between two locals: declare the one that should take the other register first,
  without an initialiser, and assign it where it was. `func_002DADA0` (`s32 id;` before
  `s32 i = op[0];`), `func_002E1C80` (`s32 left;` before `op`). Both exact and linked.
- Re-score rows written before cpatch4: `func_002E1C80`'s `nop` and `func_003B1780`'s `mult; nop`
  were gone; the rows still listed them.

## Open targets, in order
1. Other 99%+ register swaps from `cmprep.py` with fewer than 3 tries in their rows; try the
   declaration lever first.
2. `func_003B1780` (1 diff, `sltiu`): exact with `s32 exp = actor->info->exp;`; waiting on a ruling
   (known difference 1 copied into source). Apply only if the ruling accepts it.
3. game31's list: `func_002C1410`, `func_002C1340` (need a dump).

## Avoid (past the cap without new evidence)
- `func_002C1840` (3 diff; 6 spellings of the x sum over game31/32), `func_00389CB0`,
  `func_002E61A0`, `func_002DCDD0`, `func_0031C5A0`, `func_00367350`, `func_00384200`/`func_003842E0`,
  `func_0033BB80`, `func_002F6B20`.
- `func_002C1A30` (known difference 7), the `addu`/`or` operand-order family (`func_0037EDB0`,
  `func_0030F5A0`, `func_0030F600`, `func_00373660`), `func_002CF970`/`func_002CFC50` (0.1f data).

## Rows to read
`docs/hard-functions.md`: `func_003B1780`, `func_002C1840` (the `game_2BFB00` floats row),
`func_00389CB0`, `func_002E61A0`; `docs/matching-log.md` "## game32".
