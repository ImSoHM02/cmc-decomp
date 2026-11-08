# Hand-off: game37

New C for small `INCLUDE_ASM` game functions. 28 new exact (all unguarded) in `game_2A7270` (6),
`game_337FF0` (5), `game_3A63C0` (7), `game_3BC880` (6), `game_2E7D50` (1), `game_39B9F0` (1),
`game_2AFC10` (2). Gates clean. Blocks files and scripts are in `build/game37/` (copied to
`build/tools-shared/worker_tools/game37/` by the orchestrator if wanted): `small.sh UNIT [max]`
lists a unit's open functions smallest first, `counts.sh [max]` counts them per unit,
`rungates.sh LOG` runs the gates with an EXIT marker. Read `docs/matching-log.md` "## game37".

## What worked
- Bodies need `extern "C"` on the definition in units whose `extern "C" {` block is closed.
- Deleting destructors with nothing to destroy: `if (obj) { if ((s16)flags > 0) del(obj); }`.
- `bool` return for `sltu; xori 1` (`!(x & mask)`).
- Parameters that the callee never masks are `s32` even when callers pass bytes.
- Float copies: the register order follows the locals' declaration order, the load order the
  statement order (`func_002B2810`).
- Run `try.sh` once without `--keep` to read `build/try/UNIT.chk`, then once with `--keep`.

## Avoid
- Everything in game36's Avoid list; `func_0038C420`/`470`/`4C0`, `func_003915E0`,
  `func_0039BA60` (known differences 9, 20); `func_002F15C0` (data template in asm data).
- Loops in `game_2AB7A0`, `game_31DE60`, `game_32B1C0`, `game_3239B0`, `game_317E20` (rows).
- The worktree guard refuses `for` loops and variables around `sh`/`sed`; use plain commands or
  scripts in `build/game37/`.

## Open targets, in order
1. `func_002AA810`, `func_002B1F30` rows (game37), then game36's open targets (`game_2FC0B0`
   28-word functions, `game_2C3500` `func_002C36D0`/`func_002C7360`, `game_33D360` 28-word).
2. `counts.sh 28` for units with 25-28-word functions not yet looked at (`game_3D6B00` list is
   all rows; `game_300F70` is mostly loops).
3. `func_0033C050` once the class at `D_00470B30` is declared (two vcalls, 0x54 then 0xDC).

## Rows to read
`docs/hard-functions.md`: `func_002AA810`, `func_002B1F30` (game37); game36's rows.
