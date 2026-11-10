# game64 chain hand-off (after game89; volume in game code, compiler cpatch9)

Candidate list: `build/tools-shared/worker_tools/game89/labels.py` and `cands.py` (copy both to
`build/LANE/`, point `labels.py` at your `cands.py`); `py -3 build/LANE/labels.py` lists
`labels words unit name jals`, fewest first. Write blocks with the Write tool; the harness
refuses heredocs. `tools/lane/try.sh` scores one block per run.

Done by game89 (build byte-identical):
- `func_003B8290` exact and unguarded (game_3B1960; the same search as game_32B1C0's
  `func_0032E100` code 0xDF, which is still NON_MATCHING: try the levers below there).
- `func_00309E70` now calls `func_00309D50` (inlined); still the padding `nop` (46).
- `func_00373B40`: game_2BB7A0 prototype aligned; its callers there are real (handbook says so).
- New NON_MATCHING with rows: `func_002F28F0` (19, registers), `func_003BAAB0` (61, a shared
  0xFFFF register).

What worked
- Search loops over actors: `actor = D_004FEC70; for (i = 1; i < 16; i++, actor++)` (the game's
  relocation names `D_004FEC70`), locals declared `found, actor, i, best`, the test written
  `best > ranks[i]` (the operand order picks the registers), `return 1;` per branch.
- `actor = &D_004FEA30[found]; actor->info` keeps the 0x130 offset in the `lw`.
- equiv_check WARN "compares differ": match the game's masking per compare (a u16 local gives a
  re-mask `andi`, `(u16)msg` does not).

Avoid
- `func_002A9900`: a `new` of a big object with an array of empty constructors (nop loop); skip.
- `func_0033A910`: Alchemy matrix calls plus a virtual call; needs the Alchemy types.

Open, in order
1. `func_0032E100` (game_32B1C0) code 0xDF: apply the `func_003B8290` levers.
2. labels.py rows not tried: `func_002A97E0`, `func_002C70E0`, `func_002A96B0` (game_2A7270
   ones may be constructors like `func_002A9900`; check first).
3. `func_00381270` registers (row): a dump of the register order, else difference 3.
4. `func_002F28F0`, `func_003BAAB0` rows' next steps.
5. `func_00396DE0`, `func_00324E50`: rows only, need a new idea or a ruling.
6. Move `UnkRanks` (in game_32B1C0 and game_3B1960) to a shared header (orchestrator call).

Rows to read: `docs/hard-functions.md` the game88/game89 rows (end of the main table).
