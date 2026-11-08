# PS2 layer hand-off (alch94; units `alchemy_23DC20` to `alchemy_261EF0`)

No new matches (6889). Read `docs/matching-log.md` "## alch94" and "## alch92". Compiler: 3.0.3-020716,
`-O4,s -sdatathreshold 1`, `-lang c++`. Rerun `configure.py --split` after re-wrapping or flag changes.

## Settled this lane
- `-lang c` was tested and reverted: in C mode the 8-byte struct copies in `func_00251E10` go through FPU registers
  (`lwc1`/`swc1`); the game uses `lw`/`sw`. Keep the units C++ with per-function `extern "C"` and the
  `extern "C" { }` block. Conversion script if anyone retests: `build/alch94/toc.py` (gitignored; recreate from the log).

## Levers that work
- `volatile signed char _state : 7;` on `Ps2Thread` (ruled); re-read a global array element instead of a local pointer.
- A function with a struct assignment goes in an `extern "C" { }` block (emit order; pending ruling).
- Declaration order of locals picks registers; small `switch`es: descending cases, all `break`.
- Run `tools/unguard_loop.sh` with the gates' `build/<lane>/report.json`.

## Open targets, in order (all `INCLUDE_ASM`)
1. `func_0025BAB0`: read its `hard-functions.md` row. `Ps2Alarm* volatile D_0047D518` (global volatile) + the loop
   in the row gives 31 diffs, all in the loop test (`sltu`/`xori` materialised `a == NULL`). Next: an inline helper
   returning the `== NULL` test. Needs `Ps2SemaParam`, `iReferSemaStatus`, `iSignalSema`, `func_002462E0(int)` decls.
2. `func_0024CF30`: `p = D_0047A5A4->_30;` before `D_003F9078._lo = 0x401B;`; left: ours adds `p + 8` early.
3. `func_00240D00`: the 0x180 loop gets an entry branch in ours.
4. `func_0024A260`: `p = (*packet)++; *p = D_003F8FB8;`; left: a `nop` between `c.eq.s` and `bc1t`.
5. `func_00240E00`: our total in `t0`, game `t1`.
6. `func_00261A50` keeps its hard-functions row.
7. Untried: `func_00251EF0`, `func_00251FD0`, `func_00260FB0`, `func_00252090`, `func_0024D430`, `func_00252140`.
8. Unwritten 62-85: `unw.py 90 61` (alch74's copy in `build/tools-shared/worker_tools/alch74/`).

## Skip
- `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0` (hand-written); `func_00259480`,
  `func_00241EB0`, `func_00258D90` (jump tables in asm data); `func_00244BE0`.

## Tooling notes
- The worktree guard refuses compound shell lines (`for` loops over `bash`, `cmd && git ...` chains): run try.sh
  once per call. `try.sh` blocks need `extern "C"` on new prototypes (C++ mode).
