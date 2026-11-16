# nearmiss8 hand-off

Chain: guarded game drafts at 94.0-95.0% under -al3. Each target's row in docs/hard-functions.md
ends with a `nearmiss8` note; `## nearmiss8` in docs/matching-log.md lists what was re-measured.

No new exact functions. Improved (committed, still guarded):
- `func_00388900` (game_385700) 19 -> 3: `if (!found)` arm first (the game's `bnez found`), and
  `s32 i; s32 found = 0;`. Left: kind compiler 33b (slot copy before the 8-aligned call block).
- `func_002FCC80` (game_2FC0B0) 42 -> 40: left only difference 15.

Lever to try on other drafts: match an `if`/`else`'s arm order to the game's branch polarity
(the fall-through arm first), then declsweep.

Open, closest first (rows say what was tried):
1. `func_002FFA10` (18, colour): `p`/`i` registers swapped; next a colouring dump.
2. `func_003D7810` (9): the game forms `stream + 4` before adding `headerFill`.
3. `func_003A9260` (9): the store through `addiu a1,info,16` with no re-read.
4. `func_0033B9D0` (23, colour), `func_003AE2E0` (27, colour only now), `func_002B94D0` (25).
5. `func_0037B090` (51): the game CSEs `i * 4` into `s0` at the top; dump the shift.
6. `func_002BE5A0` (40): the game recomputes `cur * 0x118` after the calls; not retried.
Walls, re-measured only: see the matching-log section.
Not measured: `func_002AFAA0`, `func_0035E1D0`, `func_0035E3E0` (rows say compiler).

Scripts: build/nearmiss8/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py, chk.sh), with R
set to this worktree; rownote.py re-applies all of notes.txt, so overwrite it before each run.
