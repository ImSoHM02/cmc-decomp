# gametwin1 hand-off

Lane: guarded drafts that `tools/similar.py` pairs with a matched twin. Branch
`worktree-agent-gametwin1`.

Made exact (bare): `func_0034A070`, `func_0034A210` (game_34A070), `func_0039DAE0`
(game_39B9F0), `func_002BABB0` (game_2B7750). Levers in `docs/hard-functions-done.md`.

Open, in order (rows in `docs/hard-functions.md`):
1. `func_0034A4F0` (game_34A070), 7 diffs: msg and width1/width swap `s0`/`s2`. The code
   is otherwise exact. Try `width1`'s declaration in each slot after `msg`, or a colouring
   dump of the two webs.
2. `func_00376870` (game_373860), 7 diffs: `ra`/`fa` (or `rb`/`fa`) a-register swap. A
   colouring dump (refit4).
3. `func_00373130` (game_36EB00), 6 words: `req`/`sound` s0/s1. Declaration order of
   `info`, `sound`, `id` tried; refit4's note on parameter sweep order is the next step.
4. `func_00321D60` (game_31DE60), 8 diffs: leaf a-registers; the twin's form is worse (13).
5. `func_002E7CA0` (game_2E2C60): materialised `xor; sltiu` bool; needs a ruling, not a try.
6. `func_00318810` (game_317E20): byte-mask miss of its row, unchanged.
Skipped (known difference 1 in their rows): `func_002CE980`, `func_002D9120`.

What worked: copy the twin's shape, then move one declaration at a time. In
game_34A070, `s32 msg;` declared before the initialised `actor` swapped two whole webs.
A `return 1;` after an if/else join (not inside each arm) keeps the `li v0, 1` in its own
block so the scheduler can't lift it (`func_0039DAE0`).

Avoid: folding `mem`/`font` into one local in game_34A070 (106 diffs).

For the orchestrator: `config/gate_known.txt:96` (equiv, `func_0034A4F0`) now passes;
equiv_check says to remove the entry.

Scripts: `build/gametwin1/` (`t.sh`, `inst.py`, `docs.py`, the gamemid1 set).
