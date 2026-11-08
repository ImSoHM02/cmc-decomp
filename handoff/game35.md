# Hand-off: game35

New C for small `INCLUDE_ASM` game functions. 20 new exact (all unguarded) in `game_373860` (4),
`game_2E7D50` (3), `game_300F70` (8), `game_33D360` (5); `func_003746D0` NonMatching. Gates clean.
Blocks files in `build/game35/` (`b373a-c.txt`, `b2e7a.txt`, `b300a.txt`, `b33da.txt`); the
worktree's copies go with it, so read `docs/matching-log.md` "## game35" for the forms.

## What worked
- Smallest first; list a unit's open functions with the word-count loop of game34's method.
- Struct fields go straight into the unit's typedef (edit src before `try.sh`; it restores your
  edited copy), `@head` only for new types and declarations; afterwards move `@head` function
  and data declarations into the unit's `extern "C" {` block.
- Callee prototypes from codegen: `slt` on a 16-bit value and no `andi 0xffff` at the call means
  an `s32` parameter; an `andi 0xff` at the call of a byte read means a `u8` parameter fed an `s32`.
- `li 1; andi; movz` before a branch is `if (x & bit ? 1 : 0)`.
- A ternary into one store where an if/else gives a store per arm (`func_003760D0`).

## Avoid
- Float-to-int conversions (difference 7: `cvt.w.s` vs `fptosi`) and `adda.s`/`madd.s` sums
  (difference 2): `func_003779B0`, `func_00377B20`, `func_00377CD0`, `func_00303F10`.
- Loops over `items[i]` with a byte offset (difference 3): `func_00377570`, `func_003775E0`,
  `func_00377310`, `func_00377720` all failed on the loop shape in the first try.
- The `i + base` spelling did not change `addu` order in `func_00377D50`/`func_003746D0`.
- Heredocs in Bash are refused in this worktree setup; write files with the Write tool.

## Open targets, in order
1. `game_300F70` and `game_33D360` next small ones (12-20 words): `func_00300F70`,
   `func_00305E40`, `func_00305E80`, `func_00309C40`, `func_00303F40`; in 33D360 continue after
   `func_0033FF40` with the count loop.
2. `game_2E7D50`: `func_002F52A0` (script byte through `D_004FDFD0` table at 0x150),
   `func_002F0080` (`operator=`-like copy, four calls).
3. `game_373860`: `func_00377DB0` (32 words, `D_004869B0` table), `func_00376870` (qsort
   comparator: bit 0 then byte 6), `func_00377B90`.
4. The addu-order family of game33's list (`func_0037EDB0`, `func_00326C60`, `func_0030F5A0`/`F600`,
   `func_002DE5B0`) was not tried with `i + base`.

## Rows to read
`docs/hard-functions.md`: `func_00377D50` and `func_003746D0` rows (game35).
