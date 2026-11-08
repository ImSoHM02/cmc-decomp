# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch95 (2 exact: `func_001D7510`, `func_001D70A0`). alch75's hand-off is in git history.

## Helpers available
- `igFabs(float)` in `include/alchemy/igMath.h`; `sqrtf` from `<math.h>` (emits `sqrt.s`).
- `igVec3f::dot(const igVec3f&)` in `igTypes.h` (pending a ruling).

## Open targets, in order
1. `0x1D6E20` sphere transform: only FP register colouring of rows 1-2 left (13 diffs). Next: row terms as locals declared y first, or a `const float* row` local per row. Row in `hard-functions.md`.
2. `0x1D7830` sphere extend by point: C in the alch95 report; the else branch keeps the first `_radius` load, the target reloads it after the centre loads. Next: an early `return` in the empty branch, or another inline for the empty test. Row in `hard-functions.md`.
3. `0x1DC2B0`: not looked at.
4. `0x1D6A40` (C in alch75 `b3.c`): exact but for the `5e-07f` literal pooling with `func_001D62A0`'s `D_0046E6A4` instead of the target's `D_0046E714`; check `tools/cc.py` pooled-literal handling first.
5. `0x1DB640` 4x4 determinant: `mula`/`msub` 2x2 minors of rows 2-3 first, then rows 1 and 0; not tried.
6. alch70's list: `0x1D81A0`, `0x1D41C0`/`0x1D4290`, `0x1D73B0` with `0x1D4C60`, `0x1D7F90`, `0x1D4B70`, `0x1DBE00`; then by size.

## What worked
- Register colouring of written-out vector maths follows the order locals are declared: `0x1D7510` matched once `dy` was declared before `dx` (the target subtracts y first).
- Reusing a variable for a result (`disc = sqrtf(disc);`) put the root in the target's register (`0x1D70A0`).
- `tools/lane/try.sh alchemy/alchemy_1C9820 BLOCKS [--keep]`; blocks need a `//== @head` block for undeclared callees (`func_001DC690` is not declared in the unit). Then `bash build/alch95/gates.sh`, then `tools/unguard_loop.sh alchemy/alchemy_1C9820 build/<lane>/report.json`.
- `a > b` on floats gives `c.le`/`bc1t`; `eps < x` gives `c.lt eps, x`/`bc1f`.

## Avoid
- The worktree guard refuses compound shell commands with loops or `python` one-liners; write block files with the Write tool and run one `try.sh` per command.

## Half-done
Nothing uncommitted.
