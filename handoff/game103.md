# game103 chain hand-off (after game106: guarded game functions in warm units)

Base 0b1a5eb7. try.sh scores warm units warm. `tools/mwdump.py` does NOT apply the warm-up: dump a
warm unit with `--src-override F:/dcw/work/LANE/w.c` written by `build/game106/mkover.py SRC BLOCK
FUNC OUT`. `mwdump_read.py DIR --sim --k 25 --target v57=v1,v61=a2` lists single renumberings.

Done in game106: `func_002CB100` (game_2C3500) exact and unguarded: a cell pointer local plus
`mask & cell->flags`. Cold tries of the same pointer local had failed, so retry the warm units'
cold "pointer local / operand order" rows: `build/game106/gaps.py build/game106/report.json`
lists the warm units' guarded functions by percent (start at `func_00389CB0`, `func_003252B0`,
`func_00338D70`, `func_00367350`, `func_00391510`, `func_002ACA80`, checking each row first).

Open targets, in order
1. Other warm-unit guarded functions (above), smallest gap first, one or two tries each.
2. `func_002E1860` (game_2E1850, 9 lines): the colouring differs before the scheduler (game:
   width `lbu` in `v1`, `z` conversion in `a2`); `--sim` wants the width read after the `z`
   conversion in code selection. MWCC reads the width first in `z * w` and `w * z` and folds
   single-use locals and inline arguments (five shapes, same registers). The `mov.s` order may
   follow once the colouring changes. Needs a source where the width read can't be folded ahead.
3. `func_00389900` (game_385700, 30 lines): first call's `li 0xffff; and`. `u16` prototype and a
   `u16` inline wrapper: still dropped. Next: a ten-line test of what keeps a `zext` before `sh`.
4. `func_0036CFD0` (game_3654B0): split index tests worse; see the row.

What worked: a pointer local for one element read (base-first `addu`); operand order in `&` follows
source (`mask & cell->flags`); named locals numbered in reverse declaration order; assignment in
the test for a loop pointer (game105).
Avoid: `func_002AF500`, `func_002D2D90` (cold unit), game_2E7D50 card rows, difference-33-only.

Rows to read: hard-functions.md game_2E1850 `func_002E1860`, game_385700 (`func_00389900`),
game_3654B0 `func_0036CFD0` (game106 notes at the ends).
