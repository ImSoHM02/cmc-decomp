# PS2 layer hand-off (alch29; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 107 bodies exact under 3.0.3-020716 -O4,s (the six units' own lines in `config/cflags.txt`), 16 behind `NON_MATCHING`.
Read `docs/matching-log.md` "## alch29" and the rows for `func_00241930`, `func_00245ED0`, `func_00241250` in `docs/hard-functions.md`.

## Compiler and flags (settled)
- 3.0.3-020716, `-O4,s -sdatathreshold 0 -str readonly -lang c++ -Cpp_exceptions off -RTTI off`.
- After editing `config/cflags.txt` rerun `configure.py`; after wrapping a function rerun `configure.py --split`.

## Lever that works (alch29)
- Register swaps in loops: the declaration order of locals picks the registers. Declare the record pointer before
  the index (`Ps2Slot64q* slot; int i;`), the result before the index (`int found = -1; int i;`), and try the
  reverse order of the game's registers when three locals are involved (`next`, `l`, `c` in `func_00246040`).
- `bne` operand order follows the compare's operand order (`id == slot->_00`).
- Boolean result of a call: `x ? 1 : 0` gives the game's branch form, `!= 0` gives `sltu`.

## Open targets, in order
1. The loop-head `nop`: `func_00241930` (93.9) and `func_00245ED0` (96.9) both miss only (mostly) a `nop` that 3.0.3
   puts after a load that sits just before the loop's head label. Find the shape that drops it; it likely recurs.
2. Other loops: `func_00241F60`, `func_00246400`, `func_00257D30`, `func_00258290`. Use `for (i = 0; i <= N; i++)`
   and the declaration-order lever.
3. Bodies of 27-40 instructions: `python build/alch29/surv.py 40 17`; unwritten non-loop ones: `func_0025BED0`,
   `func_00244120`, `func_00241AD0`, `func_00261340`, `func_0024E480`, `func_00260840`, `func_00261B10`.
4. Wrapped and close: `func_002464A0` 98.2 (declaration order tried, no change), `func_00242000` 97.3 (lh/lw, proposed as known),
   `func_0024A060` 96.2, `func_0024A0A0` 83.9. Retry them with the declaration-order lever.
5. `func_00241250` (89.5): the game's relocations name `D_00474438`/`D_0047443C`/`D_00474448` separately, so one
   struct over 0x474420 is out; only the refused byte-offset spelling matches. Leave unless a new idea.
6. gp-relative data (`func_0024E610`, `func_0024E660`) and `func_002454F0` (`sync`/`ei`): leave.

## Types
- `alchemy_241750`: `Ps2Slot64q { s64 _00; int _pad[9]; char* _2C; int _30[4]; }` over `D_00474420`;
  `Ps2Item { s64 _00; int _08; Ps2Item* _0C; int (*_10)(s64); }`; `D_0047A860` is `Ps2Link*`.
- `alchemy_251940` has its own older `Ps2Slot64q` (`_pad[14]`); keep the two in step if one moves to a header.

## Method
- `bN.c` blocks with `//@ func_X` / `//@decl alchemy_UNIT`; `put.py`, `wrap.py`, `keep.py`, `chk.sh`, `dis.sh UNIT FUNC`
  (in `build/alch29/`, copied from alch28). Write blocks with the Write tool.

## Avoid
- Rotated `while` loops (equiv_check WARN). `-opt nostrength` style switches: ignored by this build.
