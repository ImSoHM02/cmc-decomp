# game64 chain hand-off (after game95; volume in game code, compiler cpatch9)

Candidate list: `build/tools-shared/worker_tools/game94/labels.py` and `cands.py` (or game95's
copies, if the orchestrator saves them) to `build/LANE/`, point `labels.py` at your `cands.py`;
`py -3 build/LANE/labels.py` lists `labels words unit name jals`, fewest first. Write blocks and
scripts with the Write tool; the harness refuses long chained `sed` lines and `for` loops that
run computed `sed`. `tools/lane/try.sh` scores one block per run; `guard.py UNIT BLOCKS` puts a
non-exact block in guarded.

Done by game95 (build byte-identical):
- Exact and unguarded: `func_0033BD50` (game_337FF0), `func_002F2E80` and `func_002F4170`
  (game_2E7D50).
- Guarded with a row: `func_00338C80` (1 diff, `slti` against `slt ...,zero`).
- Row only: `func_003B8C70` (compiler 3 and 4; a guarded body draws an equiv_check WARN).

What worked
- Card-error tests in the battle opcodes are `switch`es, even with one case:
  `switch (D_0050A250.error) { case 6: ...; break; } return 1;` and
  `case 0: error = 1; case 1: case 10: default: return 1; case 7: ...` (compare chain in reverse
  case order, bodies in source order). Try this on the other game_2E7D50 opcodes.
- An owned object deleted written out: explicit `obj->ref140.~igRef(); obj->ref13C.~igRef();`
  then the base's deleting destructor `func_00335A00(obj, 0)` and `func_0014F780(obj)`.

Avoid
- `func_002F5560`, `func_002A9900`, `func_002A96B0`, `func_002A97E0`, `func_0033A910`,
  `func_002AA630`; `func_0033FAA0` until `func_0031C6E0`; `func_00306210` until `func_002FB620`.
- `func_003060A0` (compiler 4), `func_002A9BB0` (member inlines tried; needs a register dump),
  `func_002F28F0` (second-loop pair tried).

Open, in order
1. labels.py after `func_003B8C70`: `func_00339460`, `func_003ABB80`, `func_00338D70`,
   `func_002B8150`, then the smallest new ones.
2. `func_00338C80`: a compare spelling that keeps register zero (row).
3. `func_00393A40`, `func_003BAAB0`: next steps in their rows (not reached by game93-95).

Rows to read: `docs/hard-functions.md` the game94-game95 rows (end of the main table).
