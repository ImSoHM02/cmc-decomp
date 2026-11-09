# alch223 hand-off (alchemy_1C9820 small bare and guarded functions)

## Done (exact, unguarded, linked)
- `func_001DA6A0` rotation from three angles: alch221's body with the declaration line
  `float sx, sy, sz, cx, cy, cz, sxsy, cxsz, cxcz;` and `cxcz = cx * cz;` placed just before the
  m20 store (`m20 = cxcz * sy + sx * sz`), m11 keeping `sxsy * sz + cx * cz` inline. defuse_check
  is clean on it.

## Finding (useful for the other add.s/mul.s order puzzles)
MWCC orders the operands of a commutative float op as: plain local first, then a CSE'd temp;
same kind keeps the written order. In DA6A0 the CSE'd `cx * cz` used as `cx * cz * sy` gave
`mula.s sy, cxcz`; with a `cxcz` local it gave `cxcz, sy`; the local used in m11 too flipped
m11's `add.s` to `cxcz, prod`.

## Open, in order (rows in docs/hard-functions.md)
1. `func_001DA530` (9, guarded): the target's `add.s prod, sz` means `sz` was probably not a plain
   local; inline `s * axis->z` costs the CSE (stores alias axis). Declaration orders, igVec3f and
   float[3] locals: no change. Next: dump the m01 add, or an inline scale helper.
2. `func_001DA0F0` (12, guarded): v loaded first, `mul.s m3, v`; reference parameters and casts
   36. Next: same ranking question as above (dump).
3. `func_001DBED0` (23), `func_001D4290` (26), `func_001D71F0` (46), `func_001D6AF0` (76): not
   touched this lane.
4. small.py's other unwritten functions (skip list in handoff/alch221.md).

## Scripts (build/alch223/, gitignored)
- `var.py BASE SPECS PREFIX` (line substitutions, variants split by `---`), `run.sh PREFIX N`
  (scores PREFIX_1..N), `moverow.py` (row to hard-functions-done.md), `addrow.py` (append to row).
- `e_1.txt` DA6A0 exact; `r_0.txt` DA530 current; `gen530*.py`, `gen0f0.py` variant generators.
