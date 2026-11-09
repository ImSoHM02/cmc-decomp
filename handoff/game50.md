# game50 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game50" and the hard-functions row of `func_002C3530`.

Done (exact, unguarded): the trackball in game_2A7270, `func_002A8F20` (trackball), `func_002A9150`
(axis to quaternion), `func_002A9350` (project onto the sphere). Each takes the cursor first.

`sqrt` solved: `include/math.h` now declares its functions inside `extern "C" { }` under
`__cplusplus` (plus `asin`, `sin`, `cos`). The old C++-linkage declaration came in through
`game/actor.h` -> `alchemy/igTypes.h` and won over every later `extern "C"` one.

Levers: double sums are `(f64)a * a + ...` (two `fptodp` per square); a `vlength` result
used in float math is a float local (`len = sqrt(...); t = len / 1.6f`); `sin(phi / 2.0f)`
repeated is CSE'd, a `half` local is not the same; zero stores one per line, not chained.

Open, in order:
1. `func_002C3530` (guarded, 39 of 75): the products are computed before `if (light)` into the
   argument registers, and the opening loads use a2/a3/t0/t1 (row).
2. `func_003B0E10` (140, game_3AC190): igAABox `instantiateFromPool`, a discarded `sqrt` of the
   direction length, two `sqrtf` *calls* (not `sqrt.s`), matrix ctor `func_001D9A20`, copy
   `func_001D9F90`, `func_00317B10`; the global `D_00505628` is re-read after each store.
3. `func_002C0080` (456, sqrt).
4. The unwritten fused-multiply functions, smallest first: `func_002B0BF0`(108) `func_003D7470`(124)
   `func_00303F90`(136) `func_00312240`(192) `func_003041B0`(404) `func_003AFC80`(408)
   `func_00395310`(444).
5. `func_002B7750` (7 diff; row), `func_002DFBE0` (98.2%; row), one attempt each on
   `func_002C1A30`, `func_0032D6F0`, `func_00370D30`.

Blocks: `build/game50/a2.txt`, `a3.txt` (trackball), `b1.txt` (func_002C3530, second form) in
the lane worktree.
