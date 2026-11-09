# game64 chain hand-off (after game82; volume in game code)

Candidate list: copy `build/tools-shared/worker_tools/game82/cands.py` and `labels.py` (main
checkout) to your lane dir; `py -3 build/LANE/labels.py` from the worktree root lists the
56-79-word candidates as `labels words unit name jals`, fewest labels first. The harness refuses
heredocs and `for` loops in Bash here: write scripts with the Write tool, run one command each.

Done by game82 (all unguarded, build byte-identical):
- `func_002F5660`, `func_002B03F0`, `func_00374410`.
- Rows (docs/hard-functions.md, "(game82)"): `func_002C4FC0`, `func_003A6600`, `func_002AFC10`
  (difference 20), `func_0039C170` (16), `func_002AFDA0` (as `func_002AFEB0`), `func_002B2CB0`,
  `func_0033B8E0`, `func_003B2CF0`, `func_002B0600`. Trial bodies in `build/game82/b2-b8.txt`
  (worker_tools/game82 in the main checkout once copied).

What worked
- `try.sh UNIT BLOCKS -v`, then `--keep` for EXACT; one gates run at the end, then
  `unguard_loop.sh UNIT build/LANE/report.json --only NAME`, one unit per command.
- When a guarded body replaces a later prototype, keep a prototype for the `#else` build until the
  body is unguarded (the full build failed once on a deleted prototype).
- The move/fade family (`func_002B4E30` callers): `s32 steps = (u16)((u8)flags + 1);`
  `s32 mode = (u16)(flags >> 8);` when the game masks `steps` into `t1` at the call.
- `igVec4f target(sum, sum, sum, sum)`: all sums first, then four stores.
- Script globals: `D_0048FD9C` is `D_0048FD40.pos`; `D_0048FF28` is `D_0048FDE0.vars.stage`;
  `D_004906B0` is players[0] + 8 (not named in battle.h yet).

Avoid
- `dsll32`/`dsrl32 0` on an operand byte (difference 20): row it at once.
- `func_00305EC0` (constructor with `this` spilled to the stack and reloaded each statement) and
  `func_002F4B70` (`dsll32`/`dsra32 16` sign extension) were looked at, not tried.

Open, in order
1. `labels.py` list from the top, skipping the rows above: `func_002F4B70`, `func_002B3760`,
   `func_0033AB80`, `func_0038B320`, `func_003A7380`, `func_002C4510`, `func_002A89A0`, ...
2. Rows: `func_002B0600` (4 diffs, one argument's place), `func_002B2CB0` (6), `func_002B0A10`,
   `func_0033DC70`, `func_002B12F0`, `func_003059B0`, `func_003B9F20`.

Skip: game67's and game64's skips; units other lanes hold; the game81 compiler rows.
