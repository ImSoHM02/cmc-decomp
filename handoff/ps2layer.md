# PS2 layer hand-off (alch27; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 90 exact under the configured 3.0b52 (73 from alch26, 17 from alch27), 26 behind `NON_MATCHING`, 3 back to `INCLUDE_ASM`.
Read `docs/matching-log.md` "## alch26" and "## alch27", and the alch26/alch27 rows in `docs/hard-functions.md`.

## The compiler (waiting on the orchestrator's ruling)
- No ee-gcc exists in the project, so the GCC idea for the loops is untested.
- Same sources, 116 bodies written: 3.0.3-020716 gives 100 exact, 3.0b52 89 (now 90). 3.0.3 wins 12 (all single-`nop`
  or delay-slot differences) and loses `func_00241250` (89.5%). 3.0b50 = b52; 3.0.1 b44-b103 give about 20 of 85.
- If the ruling gives 3.0.3: run `bash build/alch27/alt.sh 3.0.3-020716` after the config change, unwrap every
  `NON_MATCHING` body that scores 100, and give `func_00241250` a row (or a new spelling).

## Open targets, in order
1. Bodies of 27-40 instructions: `python build/alch27/surv.py 40 17` (lists unwritten functions; includes wrapped ones).
   Not yet written, non-loop: `func_0025BED0`, `func_00244120`, `func_00241AD0`, `func_00260E70`, `func_00261340`,
   `func_0024E480`, `func_00260840`, `func_00261B10`, `func_0023DFE0` (two counted loops).
2. Loops (`b` to a bottom test): `func_00246040`, `func_002418C0`, `func_00241930`, `func_002419A0`, `func_00241840`,
   `func_00241F60`, `func_00245ED0`, `func_00246400`, `func_00257D30`, `func_00258290`. Wait for the compiler ruling.
3. gp-relative data (`%gp_rel(D_0046EA94)` etc.): `func_0024E610`, `func_0024E660`. The units build with
   `-sdatathreshold 0`, so a plain extern is not gp-relative; find out how the original placed these first.
4. `func_002454F0` has `sync`/`ei`: hand-written or inline asm in the original; leave it.

## Method that worked
- `bN.c` with `//@ func_X` and `//@decl alchemy_UNIT` blocks; `put.py bN.c` puts them in place of `INCLUDE_ASM`.
  A `//@decl` block goes right after `#include`, so a struct it names must be above it: `hoist.py UNIT STRUCT` moves it.
- `redo.py FIX.c` replaces an already-written body. `wrap.py` wraps misses; `unwrap.py` restores plain `INCLUDE_ASM`
  (it drops the C, so re-`put` a body that became exact inside `NON_MATCHING`).
- A wrapped function called from C needs a prototype in the unit (gates failed on `func_00244CB0`).
- behav_check catches missing call arguments: `printf(fmt, mode)` in `func_00242000`.

## Avoid
- Rotated `while` loops (equiv_check WARN). Don't leave `alt.sh` objects behind (it deletes them itself).
