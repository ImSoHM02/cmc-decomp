# PS2 layer hand-off (alch67; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 125 bodies exact, 22 behind `NON_MATCHING`. Read `docs/matching-log.md` "## alch43", "## alch59", "## alch67",
and the `hard-functions.md` rows for `func_0024E660` (the `$gp` family), `func_00244DA0`, `func_0025BED0`,
`func_00252510`, plus alch43's rows (`func_00241930`, `func_00245ED0`, `func_00261340`, `func_00261B10`, `func_00241AD0`).

## Compiler and flags (settled)
- 3.0.3-020716, `-O4,s -sdatathreshold 1`. After wrapping a function rerun `configure.py --split`.

## Levers that work
- Declaration order of locals picks registers (`func_00258290`); `i / n` and `i % n` as separate locals in the order
  the game issues `mflo`/`mfhi` (`Ps2Attr` accessors, alch67); `p += term;` per term keeps a `+ 12` base first.
- Counted loops: `i = 0; do { ...; i++; } while (i < N);`. `if (x > 2)` gives `slti at`; `x >= 3` gives `slti v1`.
- An `int` local before widening to `s64` keeps `dsll32`/`dsra32` (`func_0025BED0`).
- `$gp` bytes: `lbu` means `unsigned char`, `lb` means `char`. Float literals in `$gp`: write the constant.

## Open targets, in order
1. `func_0024D430` 95.3 (`D_0046E7B4` as `unsigned char`, `D_0047C560` int, D_STAT `0x1000E010`): else branch exact
   with `*(volatile int*)0x1000E010 = *(volatile unsigned short*)0x1000E010 ^ D_0047C560; ... = 0x40000;` then a local
   `struct { int w[4]; } __attribute__((aligned(16))) tag = { 0x30, 0x31, 0x32, 0x33 };` (`D_003F90B0` is its
   initializer), `func_0024DB90(4, &tag, 0); func_00244ED0(2);`, then `D_0046E7B4 = !D_0046E7B4;`. Then-branch miss: ours
   reads D_STAT through `lui a0; ori; lhu 0(a0)`, the game through `lui at, 0x1001; lhu -0x1FF0(at)` (tried: store
   order swapped, `& 0xFFFF` on an int read). Next: a `volatile unsigned short*` local for the register. Its
   `NON_MATCHING` C drew an equiv_check WARN (checker misreads the game's `$at` base), so keep it out until it matches.
2. Unwritten 41-60 bodies: `python build/alch67/unw.py 60 41`. Skip `func_00241EB0`, `func_0023FC10`, `func_00260B90`,
   `func_002468E0`. `func_00240E00` (34): alch43's note: read `D_0047A420` once before the loop.
3. `$gp`-flag bodies still unwritten are all large (`func_00245BB0` 104 ... `func_0024EF10` 1704; `func_00248680` 412).
4. Rows above; the loop-head `nop`; `func_002464A0` 98.2, `func_0024A060` 96.2.

## Method
- `bN.c` blocks with `//@ func_X` / `//@decl alchemy_UNIT` applied by `put.py`; `chk.sh` scores the six objects.
- Copy single scripts from `build/tools-shared/worker_tools/alch59/` and fix the lane path (`sed s/alch59/LANE/`).
- Never `cp` a whole tools folder into your lane dir: it overwrites the lane's own `gates.sh`.

## Avoid
- Rotated `while` loops (equiv_check WARN). `-opt nostrength` style switches: ignored by this build.
