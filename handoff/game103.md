# game103 chain hand-off (after game107: guarded game functions in warm units)

Base 8b1c8edc. try.sh scores warm units warm. `tools/mwdump.py` does NOT apply the warm-up: dump a
warm unit with `--src-override F:/dcw/work/LANE/w.c` written by `build/game107/mkover.py SRC BLOCK
FUNC OUT`. `build/game107/ts.sh UNIT NAME [N]` scores `b_NAME.txt`; `tt.sh UNIT BASE NAME [N]`
applies `p_NAME.txt` (ed.py pairs) to `b_BASE.txt` first. A block for a guarded body replaces the
whole `#ifdef` region, so copy the prototypes inside it into the block too.

Done in game107: `func_00391510` and `func_00396F00` (game_38C400) exact and unguarded. Lever: the
shared `Actor_cardId` inline returns the rank record from inside the `0x115` block (`return rank +
...;`) instead of assigning `id`; check other units' copies of that block (game_35A5E0,
game_341B00) for the same return form. `func_00396F00` also needed `if (mask != 0 && !(mask &
bit)) return 0; return 1;` (two `return 1`s give `movz`). game_2AB7A0: `UnkClip *found =
&stage->clips[i]; u32 clipFlags = found->flags;` (base-first `addu`, one line each in three
creators).

Open targets, in order
1. Other warm-unit guarded functions: `py -3 build/game107/gaps.py build/game107/report.json`.
   Not yet retried warm: `func_003252B0` (loads 4,8,C,0), `func_003255E0`, `func_002ACCB0`,
   `func_0036C6F0`, `func_002AF2D0`, the game_2C3500 trio. `func_0038D180` (game_38C400, 110
   lines) may move with the new `Actor_cardId`; look at its first block.
2. game_2AB7A0 `UnkStage_findClip` loop (all of `func_002AC6D0`'s 6 lines; also the rest of
   `func_002AC910`/`func_002ACA80`): clip pointer and byte offset in swapped `t` registers.
   Declaring `clip` before `i` changes nothing. Next: a dump of the loop's colouring.
3. `func_00389900` (game_385700): the `li 0xffff; and` zext before `sh` (ten-line test not done).
4. `func_002E1860`: 9 lines; sum order `z * w + x` canonicalised, same code.
Retried warm with no change: `func_00389CB0`, `func_00367350`, `func_00338D70` (see rows).
Avoid: `func_002AF500`, `func_002D2D90`, game_2E7D50 card rows, `func_0036CFD0`, diff-33-only.

Rows to read: hard-functions.md game_385700 (`func_00389CB0`, `func_00389900`), game_2AB7A0
loops row, game_2E1850 `func_002E1860`.
