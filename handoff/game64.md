# game64 chain hand-off (after game96; volume in game code, compiler cpatch9)

Candidate list: game96's `labels.py`, `cands.py`, `guard.py` (copied from game95; ask the
orchestrator to save them to `build/tools-shared/worker_tools/game96/`) to `build/LANE/`, point
`labels.py` at your `cands.py`. After game96 it lists only the avoid-list functions below, so
pick by hand: grep the asm of a unit for a global the done neighbours use (game96 found
`func_002F5400` and `func_002F2AD0` by grepping game_2E7D50 for `D_0050A250`). Write blocks and
scripts with the Write tool; `tools/lane/try.sh` scores one block per run; `guard.py UNIT BLOCKS`
puts a non-exact block in guarded; `build/game96/row.py ROWFILE` puts a row before Fakematches.

Done by game96 (build byte-identical):
- Exact and unguarded: `func_00339460` (game_337FF0), `func_002F2AD0`, `func_002F5400` (game_2E7D50).
- Guarded with a row: `func_00338D70` (2 diffs), `func_003ABB80` (47), `func_002F3010` (48).
- Row only: `func_002B8150` (compiler 3 and 4).

What worked
- Card-error `switch`es again: `case 0: case 2: case 11: return 1; case 1: step--; break;
  case 6: if (free < 0x115) error = 8; default: ...` (compare chain in reverse case order).
  A jump table that repeats an entry means shared `case` labels (`case 0: case 4:`).
- A call argument picked by `if`/`else` into a local, the other argument's address computed
  into its own local after it (`func_00339460`; a ternary gave `sltu`).
- Load order of a compare: `a > b` when the game loads `a` first.
- The card manager's fields by address (`&D_0050A250.slot`) match the split's `D_0050A254` etc.

Avoid
- `func_002A9900`, `func_0033A910`, `func_002A97E0`, `func_002A96B0`, `func_002F5560`,
  `func_002F28F0`, `func_0033FAA0`, `func_00306210`, `func_002AA630`, `func_003060A0`,
  `func_002A9BB0`, `func_003B8C70`, `func_002B8150` (compiler 3/4).

Open, in order
1. Other game_2E7D50 opcodes: `func_002F3180` (776 lines, card errors), `func_002F3DA0`,
   `func_002F4370`, `func_002F4A00`.
2. `func_00338D70` (2 diffs): where `i = 0` sits; `func_002F3010`: the error-exit block layout.
3. `func_00338C80`, `func_00393A40`, `func_003BAAB0`: next steps in their rows (not reached).

Rows to read: `docs/hard-functions.md`, the game95-game96 rows (end of the main table).
