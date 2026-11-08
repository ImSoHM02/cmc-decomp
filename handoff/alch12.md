# alch12 chain hand-off (alchemy_1C9820)

Last lane: alch75 (3 exact: `func_001D62A0`, `func_001DB2E0`, `func_001DA910`). alch70's hand-off is at `8131388`.

## Helpers now available
- `igFabs(float)` in `include/alchemy/igMath.h` (union with a sign bitfield; exact for the stack byte-3 pattern).
- `sqrtf` from `<math.h>` (C++ only, `extern "C"`): emits `sqrt.s`.
- `igVec3f::dot(const igVec3f&)` in `igTypes.h` (pending a ruling): stops MWCC reusing loads across the dot.

## Open targets, in order
1. `sqrt.s` users left (one try each by alch75; C in `build/tools-shared/worker_tools/alch75/b2.c`, `b3miss.c` once merged):
   - `0x1D7510` sphere extend by box: only x/y difference registers swapped (target loads `cx` first). Next: the radius as an inline distance (`(center - max)` through `dot`), or `igVec3f` subtraction inline.
   - `0x1D70A0` sphere against ray: `sqrt` result and `b - s` registers swapped. Next: the `dot` member for `b`, or `if (t >= 0.0f && ...)` spellings.
   - `0x1D6E20` sphere transform: row-length register colouring. Next: a row length through `dot` on the rows.
   - `0x1D7830`, `0x1DC2B0`: not looked at.
2. `0x1D6A40` (back in `INCLUDE_ASM`, C in alch75 `b3.c`): exact but for the `5e-07f` literal, which pools with `func_001D62A0`'s `D_0046E6A4` instead of the target's separate `D_0046E714`; find how the original kept two pool entries.
3. `0x1DB640` 4x4 determinant: `mula`/`msub` 2x2 minors of rows 2-3 first (`m[2][0]*m[3][3] - m[3][0]*m[2][3]` ...), then rows 1 and 0; not tried.
4. alch70's list: `0x1D81A0`, `0x1D41C0`/`0x1D4290`, `0x1D73B0` with `0x1D4C60`, `0x1D7F90`, `0x1D4B70`, `0x1DBE00`; by size `t/targets.py 100000`.

## What worked
- New C goes in `#ifdef NON_MATCHING` (`build/alch75/guard.py NAME`), then gates, then `tools/unguard_loop.sh alchemy/alchemy_1C9820 build/alch75/report.json` (the fresh report, not `report_start.json`) takes the exact ones out.
- `a > b` on floats gives `c.le`/`bc1t`; the target's `c.lt eps, x`/`bc1f` is `eps < x`.
- Local matrices the target never initialises are `float m[4][4]` (an `igMatrix44f` local calls the identity constructor).

## Avoid
- `try1.sh` leaves the tried block in `src/`; copy `src` to `clean.c` only after removing misses (`unput.py NAME`), or a miss reaches the build (alch75 lost a gate run to this).

## Half-done
Nothing uncommitted.
