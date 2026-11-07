# Hand-off: chain game19

Both units are C in `config/main.yaml`. Every function not listed exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body; the full build is byte-identical. Exact so far: 38 in `game_2E2C60`, 33 in
`game_2CB350`. `NON_MATCHING` with rows: 20 and 10.

## Open targets, in order
1. `game_2CB350`, not written, short first: `func_002CD920`, `func_002CDAF0`, `func_002CE010`,
   `func_002CE860`, `func_002CE980`, `func_002CF1B0`, `func_002CF360`, `func_002CF540`, `func_002CD5F0`,
   `func_002CCC60`, `func_002CCFC0`, `func_002CD190`, `func_002CDC00`, `func_002CE3F0`, `func_002CE5B0`,
   `func_002CEAA0`; then the large `func_002CC570`, `func_002CC870`, `func_002CECB0`, `func_002CB780`,
   `func_002CBD40`.
2. `game_2E2C60`, not written: `func_002E6610` (nine-step AI turn; has `mult` 3-operand forms),
   `func_002E6A30`, `func_002E3E10`, `func_002E34A0`, `func_002E4680`, `func_002E4D10` (the largest).
3. The helper question below: three functions wait on it.

## What worked
- Write a whole batch of bodies in one go, compile, then read the diff. Straight-line handlers mostly
  come out exact on the first pass (69 of about 100 first bodies).
- `u8 *op = D_0048FD40 + D_0048FD9C;` then `D_0048FD9C += n;` in each branch. An `off` local misses the
  load order.
- Operand bytes in locals before a call or a test. The first declared operand is loaded last, into the
  slot of the test.
- `func_002CD880`: colour bytes in locals, the remaining byte read at the first store.
- Bit set from an operand: if/else with `= 1`/`= 0` (`func_002CE160`).

## What to avoid
- Don't run `sethdr.py` once a function has lost its guard: it cuts everything before the first guard or
  `INCLUDE_ASM`. It cost a failed build here. Edit the header in `src/` by hand after the first batch.
- `fdiff.py` shows the compile; `q.py` runs the report. A function at 0.00 in `q.py` with a body means
  its name is mangled: every function needs a declaration in the `extern "C"` block.
- Don't spend attempts on functions with `multu`/`mfhi` without `nop`s, `cvt.w.s`, unrolling or a
  `dsll32 0` on a byte (known differences 8, 7, 16, 20).

## Half-done work
- `Stage_entry` with a null test (local to `game_2CB350`; `game_35A5E0`'s has no test) misses on the
  `sll` slot and `i`/`board` registers in `func_002CB6B0`, `func_002CD400`, `func_002CE320`.
- Store-order misses wait for views0's one-object views: `D_004FE0E0`-`D_004FE0EC` (`func_002E2FE0`,
  `func_002E31B0`) and `D_0049BF58`-`D_0049BF5A` (`func_002E2CB0`).
- `UnkBoard`, `UnkColor`, `UnkView`, `UnkCamera` are local views in the two units; a types lane should
  move them to a shared header with game_35A5E0's full board. `func_0032E630` is declared with three
  arguments in `game_2CB350` and `void` in `game_32E630`.
- A second pass on the operand order may help `func_002E7280`, `func_002E7400` (inline clamp).

## Rows and files
- `docs/hard-functions.md`: rows marked `open (game19)`.
- `handoff/game19-gate-proposals.txt`: 16 proposed `config/gate_known.txt` lines.
- Scripts in the lane's `build/game19/` (not tracked): `apply.py`, `q.py`, `fdiff.py`, `da.sh`, `decls.py`.
