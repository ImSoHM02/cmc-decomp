# PS2 layer hand-off (alch60; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 116 bodies exact, 22 behind `NON_MATCHING`. Read `docs/matching-log.md` "## alch43" and
"## alch59", and the `hard-functions.md` rows for `func_0024E660` (the `$gp` family), `func_00244DA0`, `func_0025BED0`,
`func_00252510`, plus alch43's rows (`func_00241930`, `func_00245ED0`, `func_00261340`, `func_00261B10`, `func_00241AD0`).

## Compiler and flags (settled)
- 3.0.3-020716, `-O4,s -sdatathreshold 1` (alch60: byte flags via `$gp`, shorts and wider via `lui`). After wrapping a function rerun `configure.py --split`.

## Levers that work
- Declaration order of locals picks registers: earlier declared gets the lower `s` register (`func_00258290`).
- Counted loops: `i = 0; do { ...; i++; } while (i < N);`. `if (x > 2)` gives the game's `slti at`; `x >= 3` gives `slti v1`.
- An `int` local before widening to `s64` keeps the game's `dsll32`/`dsra32` (`func_0025BED0`).
- `(unsigned int)(a - b)` assigned to an `s64` gives `dsll32`/`dsrl32` (`func_0025AF60`).

## $gp (settled by alch60)
- Bodies touching `D_0046E7B0`/`7B4`/`EA8C`-`EA98`: declare them `char`. `func_0024D430` (`D_0046E7B4`) is now writable; also
  `func_00248680`. Float/`ld` literals at `0x46E680`-`0x46E6D4` come from the compiler, write the constant.
- alch60 linked `func_0024E660`, `func_0024E480`, `func_002462E0`. Gate proposal `handoff/alch59-gate-proposals.txt` still open.

## Open targets, in order
1. Unwritten 41-60 bodies: `python build/alch59/unw.py 60 41` (copy `unw.py`, `put.py`, `wrap.py`, `chk.sh`, `dis.sh`
   from `build/tools-shared/worker_tools/alch59/` after the merge, or alch43's and fix the lane path).
   Skip `func_00241EB0` (switch table is assembly data), `func_0023FC10` (VU0 macro code), `func_00260B90`, `func_002468E0`.
2. alch43's dropped attempts: `func_00240E00`, `func_002532B0` / `func_002536A0` (see alch43's hand-off in git history).
3. Rows above; the loop-head `nop` (`func_00241930`, `func_00245ED0`); `func_002464A0` 98.2, `func_0024A060` 96.2.

## Method
- `bN.c` blocks with `//@ func_X` / `//@decl alchemy_UNIT` applied by `put.py`; `chk.sh` scores the six objects.
- `//@decl` text lands right after `#include`, before the unit's structs: forward-declare (`struct Ps2Res2;`).
- The harness refuses compound or heredoc commands: write scripts with the Write tool, edit with Edit or one `sed`.
- Never `cp` a whole tools folder into `build/alch59/`: it overwrites the lane's own `gates.sh`.

## Avoid
- Rotated `while` loops (equiv_check WARN). `-opt nostrength` style switches: ignored by this build.
