# alch217 hand-off (alchemy_1C9820 bare functions under 400 bytes)

## Done (exact, unguarded, linked)
- `func_001DB9E0` frustum planes of a perspective matrix (first try).
- `func_001DC3C0` quaternion product, Graphics Gems form: eight named products A..H in the
  Gems order (A, B, C, D single-use and fused by MWCC), then `out->x = A - 0.5f * (E + F + G + H)`.
- `func_001D5FB0` plane transform: the length is `sqrtf(_norm.dot(_norm))` (gives the target's
  reload of `x` after the divide), the offset is `_norm.dot(point)` (stops MWCC keeping
  `&point.y`/`&point.z` in s-registers across the calls).
- `func_001D8400` creates the twelve volume function tables (`T::instantiateFromPool(func_001523F0())`).
- `include/math.h`: `sinf`/`cosf` declared next to `sqrtf` (no body uses them yet).

## Open, in order (rows in docs/hard-functions.md, after `func_001DBE00`)
1. `func_001DBCE0` quaternion from angles: 11 diff, body in the row. Only the place of the `x`
   store against the four shared products is left.
2. `func_001D71F0` sphere contains box: 47 diff, register colouring; body in the row.
3. `func_001D4290` box corner by octant: 26 diff, y/z FPR swap in cases 1-6.
4. `func_001D6AF0` ray transform: 76 diff, the `&end.y` address CSE; see the dot() lever above.
5. `func_001DBED0`: same puzzle as `func_001DBE00`.
6. Not looked at: `func_001DA0F0` (292), `func_001DBF80` (288), `func_001DAB70`, `func_001DA530`,
   `func_001DA6A0`; then alchemy_1027D0 (its sub-400 bare list is mostly igRef destructor copies
   and 8-12-byte stubs, skip those: lane recut1).
7. `func_00111640` (1027D0) already uses `dot()`; its fused-sum problem is a different one.

## Skip
`func_001DB8C0`, `func_001DB710`/`func_001DB7E0`, `func_001D8250`, `func_001D9B10` (VU0 or
hand-written), the `vfuncDC` sprintf bodies, the 128-byte `__dt__igRef<...>` copies.

## Scripts (build/alch217/, gitignored)
- `small.py UNIT...`: sub-400-byte bare functions of any units (alch206's, with unit arguments).
- `rows.py`: how the rows were inserted. Blocks tried: `k5.txt` (DBCE0), `g4.txt` (D71F0),
  `f4.txt` (D4290), `f8.txt` (D6AF0), `q1.txt` (DBED0).
