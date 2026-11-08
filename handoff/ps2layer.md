# PS2 layer hand-off (alch71; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 126 bodies exact, 22 behind `NON_MATCHING`. Read `docs/matching-log.md` "## alch67" and "## alch71", and
the `hard-functions.md` rows for `func_0024E660` (`$gp` family), `func_00241930`/`func_00245ED0` (the extra `nop`).

## Compiler and flags (settled)
- 3.0.3-020716, `-O4,s -sdatathreshold 1`. After wrapping a function rerun `configure.py --split`.

## Levers that work
- Declaration order of locals picks registers; `/` and `%` locals in `mflo`/`mfhi` order; one `p += term;` each.
- `for (i = start; i <= n; i++)` with a separate `i` (not the parameter) hoists the loop constants into a preheader
  the way the game does (`func_00252090`); `int result = 0; ... result = 1; break;` gives the game's `v0` set early.
- Declarations that need a unit's own structs go inside the `//@ func_X` block, not `//@decl` (inserted at the top).

## Open targets, in order (C drafts in `build/alch71/b2.c`, `b3.c`, `b4.c`, `b6.c` of this lane)
1. `func_002621D0` (watchdog): exact with `extern volatile int` for `D_003FCC40`, `D_0047EC40`, `D_0047EC48`,
   `D_0047EC50`; waiting on a ruling (shared with other threads, not hardware). Plain `int` is 86.4.
2. `func_00251FD0` 97.0: `int bit; int i; int n = cond ? D_0047C6F8 : 0;`, two `if (...) { on = X; break; }`.
   Left: counter `t2` vs ours `t0` (offset temp swapped) and an extra `nop` after `lw t1` before the loop preheader.
3. `func_00260FB0` 96.4 (delta list insert, `while (p)` + `break`, tail append after): `sum`/`p` registers swapped and
   the known extra `nop` between `lw p, 8(p)` and the loop's `bnez p`. Declaring `p, prev, sum` first: 95.8.
4. `func_00261A50` 94.4: two `Ps2SemaParam` copies (game: first at sp+0x30) and a `link`/`p` free-list loop ending at
   `(Ps2FreeNode*)&D_0047DC00`; the game materialises `&D_0047DC00` twice (head and bound). Splitting declaration from
   initialisation drops to 13.3. Next: an end pointer local, or `D_0047D900 + 64` (check the relocation name).
5. `func_00252090` 91.2: registers (`n` in `t3`) and the game computes `f >> 10` before testing bit 1.
6. `func_0024D430`: the `volatile unsigned short*` local changes nothing; next, a non-volatile read in the then-branch.
7. Unwritten 41-60 bodies: `python build/alch71/unw.py 60 41`. Skip `func_00241EB0`, `func_0023FC10`,
   `func_00260B90`, `func_002468E0`, `func_00244BE0` (nested list/array loop, likely the `nop` family).

## Method
- `bN.c` blocks applied by `put.py` onto a saved copy of the unit; `chk.sh` scores; `cmp.py UNIT FUNC` lines up the
  game asm with `build/alch71/d.txt` (write it with `bash build/alch71/dis.sh UNIT FUNC | grep -v R_MIPS > ...`).

## Avoid
- Loops that end in `lw x; bnez x` (the extra-`nop` family) unless trying the `nop` itself.
- Rotated `while` loops (equiv_check WARN). `-opt nostrength` style switches: ignored by this build.
