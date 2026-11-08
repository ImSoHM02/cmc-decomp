# Hand-off: game38

New C for small `INCLUDE_ASM` game functions. 6 new exact (all unguarded): `game_33D360` (3),
`game_373860` (1), `game_2B2C00` (1), `game_2A7270` (1). Gates clean. Read `docs/matching-log.md`
"## game38". Scripts in `build/game38/` (copy to `worker_tools/game38/` if wanted): `small.sh`,
`counts.sh`, `rungates.sh` (from game37, paths set to game38), `rows.sh UNIT...` (open functions
up to 28 words with the count of `hard-functions.md` rows naming them), `putnm.py UNIT BLOCKS
[NAME...]` (puts blocks in as NON_MATCHING-guarded bodies), `dropnm.py UNIT NAME...` (takes them
out again).

## What worked
- `rows.sh` first: most small open functions in the top `counts.sh` units already have rows.
- Array-of-structs init with an end pointer and no entry test: `do { ... c++; } while (c != end);`
  with `end` a local (`func_0033E5C0`).
- Float vector copy as four member assignments, not a struct assignment (`func_00377B90`).
- A constant passed four times: a local `f32 zero` (`func_002A8E60`, ruling asked).

## Avoid
- game37's Avoid list; `func_003A4E30`/`func_003A4EA0` (kd3 + mask, row), `func_003BC850` (kd4),
  `func_00377B20` (kd7), `func_002B7870` (MMI callee), `func_00377570` and `func_00340270`
  (loops with the parameter spilled to the stack: `sw a1, 0xC(sp)`; not tried).
- The worktree guard refuses heredocs and `for` loops in commands that also name git; write
  files with the Write tool and run them as scripts.

## Open targets, in order
1. `func_002B1F30` one try with the two-`if` form (brief asked; not reached in game38).
2. `func_002AA810` (game37 row); game36's open targets (`game_2FC0B0` 28-word functions,
   `game_2C3500` `func_002C36D0`/`func_002C7360`).
3. `game_2A7270` 28-word `func_002AA8E0`, `func_002AA950`, `func_002AABC0`, `func_002AAC30`;
   `game_2B2C00` `func_002B5E80`, `func_002B6360`, `func_002B4A40`, `func_002B6520`,
   `func_002B7580` (no rows yet; check for loops first).

## Rows to read
`docs/hard-functions.md`: `func_00340630`, `func_003BC850`, `func_00377B20`, `func_002B76D0`,
`func_003A4E30` (game38), `func_002B1F30` (game37).
