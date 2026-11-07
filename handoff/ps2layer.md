# PS2 layer hand-off (alch28; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 102 bodies exact under 3.0.3-020716 -O4,s (the six units' own lines in `config/cflags.txt`), 16 behind `NON_MATCHING`.
Read `docs/matching-log.md` "## alch28" and the alch28 rows in `docs/hard-functions.md` (`func_00241250`, `func_002418C0`).

## Compiler and flags (settled)
- 3.0.3-020716, `-O4,s -sdatathreshold 0 -str readonly -lang c++ -Cpp_exceptions off -RTTI off`.
- -O4,s gives the counted loop shape (`b` to the bottom test, `sll` index in its delay slot); -O4,p strength-reduces.
- After editing `config/cflags.txt` rerun `configure.py`; after wrapping a function rerun `configure.py --split`
  (its asm must move to `asm/nonmatchings/`, or the build fails on the missing `.s`).

## Open targets, in order
1. Loops, now possible: `func_00241930`, `func_002419A0`, `func_00241840` (neighbours of `func_002418C0`, same
   64-byte slots `D_00474420` and bound `D_0047A420`, `Ps2Slot64q`), then `func_00246040`, `func_00241F60`,
   `func_00245ED0`, `func_00246400`, `func_00257D30`, `func_00258290`. Use `for (i = 0; i <= N; i++)`.
2. `func_002418C0` (98.2%): `t0`/`t1` swapped (slot pointer vs `i`); see its row.
3. Bodies of 27-40 instructions: `python build/alch28/surv.py 40 17`; unwritten non-loop ones: `func_0025BED0`,
   `func_00244120`, `func_00241AD0`, `func_00261340`, `func_0024E480`, `func_00260840`, `func_00261B10`.
4. Wrapped and close under 3.0.3: `func_0024E590` 99.2, `func_002464A0` 98.2, `func_00242000` 97.3 (lh/lw WARN,
   proposed as known), `func_0024A060` 96.2, `func_0024A0A0` 83.9.
5. gp-relative data (`func_0024E610`, `func_0024E660`) and `func_002454F0` (`sync`/`ei`): as before, leave.

## Method
- `bN.c` blocks with `//@ func_X` / `//@decl alchemy_UNIT`; `put.py`, `redo.py`, `wrap.py` as before.
- `keep.py FUNC...` drops a `NON_MATCHING` wrapper and keeps the C (unwrap.py drops the C).
- `moved.py START NOW` lists score moves between two objdiff reports; `alt2.sh COMPILER OPT` scores other flags.
- Write the `.c` blocks with the Write tool; the harness refuses `sed -i 'Nr file'` (use `ins.py FILE LINE ROWFILE`).

## Avoid
- Rotated `while` loops (equiv_check WARN). `-opt nostrength` style switches: this build ignores them with a warning.
