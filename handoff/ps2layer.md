# PS2 layer hand-off (alch74; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 132 bodies exact, 22 behind `NON_MATCHING`. Read `docs/matching-log.md` "## alch71" and "## alch74", and
the `hard-functions.md` rows for `func_0024E660` (`$gp` family), `func_00241930`/`func_00245ED0` (the extra `nop`).

## Compiler and flags (settled)
- 3.0.3-020716, `-O4,s -sdatathreshold 1`. After wrapping a function rerun `configure.py --split`.

## Levers that work
- Declaration order of locals picks registers (`int pos = 0;` before `int result = -1;` in `func_002613E0`).
- `x == 0 ? dflt : x * k` keeps the game's branch order where `x ? x * k : dflt` flips it (`func_00241B60`).
- Small `switch`es compare cases in descending order; every case ending in `break` (no early `return`).
- `/` and `%` locals in `mflo`/`mfhi` order; one `p += term;` each; `for (i = start; i <= n; i++)` hoists constants.

## Open targets, in order (all `INCLUDE_ASM`; the C forms below)
1. `func_00261A50` 99.9: `Ps2SemaParam lock = D_003FCB80; Ps2SemaParam done = D_003FCBA0;` (initialised, not
   assigned: assigned copies go word by word, 13-44%), loop `for (p = D_0047D900; p < &D_0047D900[64]; p++)` (the
   relocation comes out as `D_0047DC00`, both loads match). Only the two stack slots swap (game: lock at sp+0x30).
   Declaring `done` first reorders the copies (98.6). Next: a block scope for one copy, or ask for a ruling.
2. `func_00240E00` 97.6: `D_00474410[which] = 0; n = D_0047A420; for (i = 0; i <= n; i++) if ((s._28 & 1) ==
   which) { if (!(s._28 & 4)) s._0C &= ~1; else D_00474410[which] += s._08; }`. Registers only: the game has the
   element pointer `t0`, total pointer `t1`, `n` `t2`, `i` `t3` (the reverse of ours). Explicit `s`/`total`/`flags`
   locals: 96.8.
3. `func_00251EF0` 94.8 (sibling of `func_00251FD0`): params `(on, want, check)`, two `if (want == bit && (check ?
   ... : ...) && on/!on) { on = X; break; }`. Left: the extra `nop` after `lw n`, register pairs, and the game's
   `andi 0xFF` after `!((f >> 10) & 1)` (a `bool` cast does not give it; maybe an inline `bool` helper).
4. `func_00251FD0` 97.0 / `func_00260FB0` 95.8: same extra-`nop` family; if/else for `n` is worse (96.4).
5. `func_0024A260` 90.9: `(int** packet, int force, float value)`, `if (!force && value == func_00261F00()) return;`
   then five `*(*packet)++` stores. Ours has hazard `nop`s after `c.eq.s` and `mtc1` that the game scheduled away,
   and loads `D_003F8FB8` before the pointer bump. Wrapping the body in `if (force || ...)` changes nothing.
6. `func_00252090` 91.2, `func_0024D430` (see alch71 log).
7. Unwritten 54-70 bodies: `python build/alch74/unw.py 70 54`. `func_0024CF30`/`func_0024D050` (GS packet template,
   halfword store then word copy: a union) are untried.

## Skip
- `func_00245F70` (`mfc0 $12`, hand-written), `func_00259480` and `func_00241EB0` (jump tables in asm data),
  `func_0023FC10`, `func_00260B90`, `func_002468E0`, `func_00244BE0`.

## Method
- Edit the unit directly or `put.py bN.c`; `chk.sh` scores; `cmp.py UNIT FUNC` lines up the game asm with
  `build/alch74/d.txt` (write it with `bash build/alch74/dis.sh UNIT FUNC | grep -v R_MIPS > ...`). Fix the
  worktree path inside `cmp.py` when copying it.
