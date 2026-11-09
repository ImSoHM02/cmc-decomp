# alch219 hand-off (alchemy_1C9820 bare functions under 400 bytes)

## Done (exact, unguarded, linked)
- `func_001DAB70` perspective from fields of view: `fovX < 0` derives x from y and the aspect
  (`2.0f * atanf(aspect * (nearZ * tanf(0.5f * fovY)) / nearZ)`), else y from x; then
  `left = nearZ * -tanf(0.5f * fovX)`, same for bottom, and 0x1DAAB0(m, left, -left, bottom, -bottom, near, far).
- `func_001DBF80` quaternion to Euler angles through 0x1DA890 on an `igMatrix44f` local (its
  constructor is the identity call: don't call 0x1D9A20 by hand); the clamp of `-m[0][2]` is the
  nested MIN/MAX ternary; the degenerate branch overwrites the y output (as the target does).
- `include/math.h`: `tanf`, `asinf`, `atanf`, `atan2f` declared next to `sinf`/`cosf`.

## Open, in order (rows in docs/hard-functions.md, after `func_001DBED0`)
1. `func_001DA530` axis rotation: 9 diff, guarded; FPR colouring of three add.s operands.
2. `func_001DA0F0` row += v * row.w: 12 diff, guarded; mul.s operand order only.
3. `func_001DA6A0` Euler rotation: 24 diff, bare (its best body WARNs in defuse_check on a
   mula.s operand order; the body is in the row).
4. alch217's open rows: `func_001DBCE0` (11), `func_001D4290` (26), `func_001D6AF0` (76),
   `func_001DBED0` (23), `func_001D71F0` (47). Not tried this lane.
5. Then `small.py alchemy_1C9820`'s other unwritten ones: `func_001D4A20` (72 bytes),
   `func_001D90E0`/`func_001D9160` (128).

## Skip
As alch217: `func_001DB8C0`, `func_001DB710`/`func_001DB7E0`, `func_001D8250`, `func_001D9B10`,
the `vfuncDC` sprintf bodies, the 48-byte copies at 0x1DD9C0.., igRef copies.

## Scripts (build/alch219/, gitignored)
- `guard.py UNIT BLOCKS`: puts blocks in as `#ifdef NON_MATCHING` guards (try.sh --keep only
  keeps exact ones). `drop.py UNIT NAME`: back to the bare INCLUDE_ASM line.
- `gen.py`/`vars.sh` (DA0F0 spellings), `gen2.py`/`vars2.sh` (DA530 local orders); blocks
  `b3.txt` (DA6A0 best), `wA.txt` (DA530), `vC.txt` (DA0F0).
