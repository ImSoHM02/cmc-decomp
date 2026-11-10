# game64 chain hand-off (after game94; volume in game code, compiler cpatch9)

Candidate list: `build/tools-shared/worker_tools/game94/labels.py` and `cands.py` (if the
orchestrator copies them; else game93's) to `build/LANE/`, point `labels.py` at your `cands.py`;
`py -3 build/LANE/labels.py` lists `labels words unit name jals`, fewest first. Write blocks and
scripts with the Write tool; the harness refuses long chained `sed` lines. `tools/lane/try.sh`
scores one block per run; `build/game94/guard.py UNIT BLOCKS` puts a non-exact block in guarded.

Done by game94 (build byte-identical, gates 4/4):
- Exact and unguarded: `func_00393B60` (game_38C400; prototype `(u16 id, u8 side)`),
  `func_0033CB50` (game_337FF0; `UnkTexBinding` moved above it).
- Guarded with rows: `func_003060A0` (21), `func_00306210` (48), `func_002A9BB0` (6).
- Row only: `func_0033FAA0` (twin of `func_0031C6E0`, its `||` value blocks it).

What worked
- Byte views `((u8 *)ptr)[0xF08 + off]` with `off` stepped in the `for` header; the global
  pointer read inside the loop (hoisted by the compiler, as the game) beat a local before it.
- A second loop with its own pair declared `off2` before `j` swapped its registers as the game.
- A deleting destructor written out with explicit `member.~igRef();` calls (game_2AB7A0 form).
- Address pointers: `u32 *bits = &big->field;` then the sub-block pointer inside the `if`.

Avoid
- `func_002F5560`, `func_002A9900`, `func_002A96B0`, `func_002A97E0`, `func_0033A910`,
  `func_002AA630` (earlier notes); `func_0033FAA0` until `func_0031C6E0` is solved.
- `func_00306210` until `func_002FB620`'s scaled-index step works.

Open, in order
1. `func_002A9BB0` (6 diffs, a2/a3 swap): the inline-member idea in its row.
2. `func_003060A0` (21): an inline unit test shared with `func_00309B60` (row).
3. Re-run labels.py and take the smallest not listed above (`func_00338C80`, `func_0033BD50`,
   `func_002F2E80`, `func_003B8C70` were next).
4. `func_002F4170` (slot-filler idea, one try), then `func_00393A40`, `func_002F28F0`,
   `func_003BAAB0` next steps in their rows (not reached by game93 or game94).

Rows to read: `docs/hard-functions.md` the game89-game94 rows (end of the main table).
