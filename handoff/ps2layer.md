# PS2 layer hand-off (alch43; units `alchemy_23DC20` to `alchemy_261EF0`)

Done: 109 bodies exact under 3.0.3-020716 -O4,s, 19 behind `NON_MATCHING`. Read `docs/matching-log.md` "## alch29" and
"## alch43", and the `hard-functions.md` rows for `func_00241930`, `func_00245ED0`, `func_00261340`, `func_00261B10`,
`func_00241AD0`.

## Compiler and flags (settled)
- 3.0.3-020716, `-O4,s` (the six units' lines in `config/cflags.txt`). After wrapping a function rerun `configure.py --split`.

## Levers that work
- Declaration order of locals picks register order and stack slots (`int end; int start;` put `start` at sp+0x2C).
- Counted loops with constant bounds: `i = 0; do { ...; i++; } while (i < N);` (a `for` gives a top test).
- `bne` operand order follows the compare (`id == slot->_00`); boolean of a call: `x ? 1 : 0`.

## Open targets, in order
1. Unwritten 27-40 bodies: `python build/alch43/unw.py 45 20` (lists functions with no C body).
2. Dropped attempts to restart from:
   - `func_00240E00` 47.2: loop `i <= D_0047A420` over `D_00474420[i]` (`Ps2Slot64` now has `_08`, `_0C`, `_28`);
     `f = s->_28; if (ch == (f & 1)) { if (!(f & 4)) s->_0C &= ~1; else D_00474410[ch] += s->_08; }`.
     The game reads `D_0047A420` once before the loop (try `int n = D_0047A420;`) and puts the `&= ~1` path on the
     fall-through (try the `!(f & 4)` order).
   - `func_002532B0` / `func_002536A0` 76.4 (copy two floats to/from `a->_10 + 12 + (i / a->_24) * a->_20 + a->_2C
     + (i % a->_24) * a->_0C * 8` when `a->_0C == 1`; `Ps2Attr` is declared in `alchemy_251940`). The game's
     `beq` to the copy plus `b` to the end; `switch` with one case did not give it: diff the `div`/`mflo` order first.
3. Rows above: `func_00261340` (pointer local), `func_00261B10` (double load of `D_0047DC10`), `func_00241AD0`.
4. The loop-head `nop` (`func_00241930`, `func_00245ED0`), `func_002464A0` 98.2, `func_0024A060` 96.2.
5. `func_00260B90`, `func_002454F0` end in `sync`/`ei` (hand-written instructions): leave.

## Method
- `bN.c` blocks with `//@ func_X` / `//@decl alchemy_UNIT`; `put.py`, `wrap.py`, `unwrap.py`, `chk.sh`,
  `dis.sh UNIT FUNC`, `unw.py` in `build/alch43/` (copied from alch29, paths changed).
- The harness refuses `sed -i 'Nc'`/`'Nr'` edits and multi-step commands: use the Edit tool.

## Avoid
- Rotated `while` loops (equiv_check WARN). `-opt nostrength` style switches: ignored by this build.
