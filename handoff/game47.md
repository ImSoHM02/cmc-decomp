# game47 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game47" and the hard-functions rows of `func_002B7750`, `func_002A9350`, `func_002A93F0`.

Done (exact, unguarded): `func_00303F10` (dot product), `func_003D7420` (`dot(n, a - b)`), `func_00312150` (vector by the angles' matrix, normalised; uses `igVec4f`/`igMatrix44f` from `alchemy/igTypes.h`).

Lever: `usefloatacc` follows the source's operand order exactly (`mula.s`/`adda.s` take the first product or sum first), so write the sum in the order the `adda`/`mula` operands appear. `a*b + c*d + e*f + g*h` gives `mula; madd; mul; adda; madd` (the igQuaternionf `length()` shape).

Open, in order:
1. `func_002B7750` (guarded, 7 words): 0.0f/`c.x` register swap and the `b.x`/`d.x` load order (row).
2. `func_002A9350` (guarded, body exact): every `sqrt` declaration is called as `sqrt__Fd`, even `extern "C"`. Solving that unblocks the other `sqrt` callers: `func_002A8F20`, `func_002A9150`, `func_002C3530`, `func_003B0E10`, `func_002C0080` (row).
3. `func_002A93F0` (left INCLUDE_ASM): quaternion product; the x/y sums are not fused in the game (row). The guarded body drew an equiv/behav WARN/HIT on the static counter compare, so it is not in the source.
4. The rest of the brief's list, smallest first: `func_002C3530`(76, sqrt) `func_002B0BF0`(108) `func_003D7470`(124) `func_00303F90`(136) `func_002A8F20`(140) `func_003B0E10`(140) `func_00312240`(192) `func_003041B0`(404) `func_003AFC80`(408) `func_00395310`(444) `func_002C0080`(456).
5. `func_002DFBE0` (98.2%, its row), then one attempt each on `func_002C1A30`, `func_0032D6F0`, `func_00370D30` (sum spelling for the fusion rule).

Notes: function-local statics get the game's guard byte (`static s32 count = 0;` gives `lb guard; bnez; sw zero; sb 1`). Two-float structs passed by value are stored with `sd` into the frame and read back with `lwc1`.
